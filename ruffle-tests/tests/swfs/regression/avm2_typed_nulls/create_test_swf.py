#!/usr/bin/env python3
"""Which nulls count as a primitive when toString or valueOf returns them?

A hand-assembled copy of TypedNulls.as (SWFRecomp-CC-history:SWFRecompDocs/plans/
session32-fanout-reports/w1-avm2-small-oracles/). The captured variables of its closures are
slots of the document class here. Usage: create_test_swf.py [out.swf]"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "_lib"))
from abcasm import Movie  # noqa: E402

m = Movie(version=15)
for name, type_ in (('st', 'String'), ('o', 'Object'), ('sp', 'flash.display.Sprite'), ('a', None),
                    ('x', 'XML'), ('unsetO', 'Object'), ('unsetS', 'String')):
    m.slot(name, type_)
SPRITE = 'flash.display.Sprite'


def var(n):
    return lambda c: c.get(0).op('getproperty', n)


def as_(c, cls):
    return c.lex(cls).op('astypelate')


def match(c):
    c.push('a').op('findpropstrict', 'RegExp').push('b').op('constructprop', 'RegExp', 1)
    c.op('callproperty', 'AS3:match', 1)


def new_sprite(c, prop):
    c.op('findpropstrict', SPRITE).op('constructprop', SPRITE, 0).op('getproperty', prop)


CASES = [                                       # name, code that pushes the value, return type
    ('literal', lambda c: c.push(None), None),
    ('String local', var('st'), None),
    ('Object local', var('o'), None),
    ('Sprite local', var('sp'), None),
    ('untyped local', var('a'), None),
    ('XML local', var('x'), None),
    ('null as String', lambda c: as_(c.push(None), 'String'), None),
    ('null as Sprite', lambda c: as_(c.push(None), SPRITE), None),
    ('String then Object', lambda c: var('st')(c).op('coerce', 'Object').set(1).get(1), None),
    ('String then Sprite', lambda c: as_(as_(var('st')(c), 'Object'), SPRITE).op('coerce', SPRITE), None),
    ('Object then String', lambda c: as_(var('o')(c), 'String').op('coerce_s'), None),
    ('unset Object var', var('unsetO'), None),
    ('unset String var', var('unsetS'), None),
    ('native object null', lambda c: new_sprite(c, 'parent'), None),
    ('native string null', lambda c: new_sprite(c, 'loaderInfo'), None),   # its type is LoaderInfo
    ('match', match, None),
    ('String result', lambda c: c.push(None), 'String'),
    ('Object result', lambda c: c.push(None), 'Object'),
    ('array element', lambda c: c.push(None).op('newarray', 1).push(0).op('getproperty', None), None),
]
for text in ('valueOf', '7'):
    m.method('give_' + text).push(text).op('returnvalue')
c = m.iinit
for name in ('st', 'o', 'sp', 'a', 'x'):
    c.get(0).push(None).op('initproperty', name)
for i, (name, code, ret) in enumerate(CASES):
    f = m.method('case%d' % i, ret=ret)
    code(f)
    f.op('returnvalue')
    for conv, first, second, other in (('String', 'toString', 'valueOf', 'valueOf'), ('Number', 'valueOf', 'toString', '7')):
        def value():
            c.op('findpropstrict', conv)
            c.push(first).get(0).op('getproperty', 'case%d' % i)
            c.push(second).get(0).op('getproperty', 'give_' + other)
            c.op('newobject', 2).op('callproperty', conv, 1)
        c.trace(name, conv + ':', value)
m.save(sys.argv[1] if len(sys.argv) > 1 else HERE / 'test.swf')
