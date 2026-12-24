#!/usr/bin/env python3
"""Which `"a" + "b"` give one string object? Usage: create_test_swf.py [out.swf]

A hand-assembled copy of ConcatIdentity.as (SWFRecomp-CC-history:SWFRecompDocs/plans/
session32-fanout-reports/w1-avm2-small-oracles/), statement by statement."""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from abcasm import Movie  # noqa: E402

m = Movie(version=15)


def cat(c, *parts):
    """The bound toString of parts[0] + parts[1] + ..."""
    for i, p in enumerate(parts):
        c.get(p) if isinstance(p, int) else c.push(p)
        if i:
            c.op('add')
    return c.op('getproperty', 'AS3:toString')


def same(c, *parts):
    return lambda: (cat(c, *parts), cat(c, *parts), c.op('strictequals'))


s = m.cinit
s.trace('static init', same(s, 'ab', 'c'))
nop = m.method('nop')
nop.op('returnvoid')
g = m.method('getIt')
cat(g, 'ab', 'c').op('returnvalue')
c = m.iinit
F, P, Q, FS, I = 3, 1, 2, 4, 5
c.trace('one block', same(c, 'ab', 'c'))
c.trace('nested', same(c, 'ab', 'c', 'd'))
c.push('ab').op('coerce_s').set(P).push('c').op('coerce_s').set(Q)
c.trace('locals', same(c, P, Q))
cat(c, 'ab', 'c').op('coerce_a').set(F)
c.lex('stage').push(None).op('ifeq', 'nostage')
c.trace('branch')
c.at('nostage')
c.trace('across a label', lambda: (c.get(F), cat(c, 'ab', 'c'), c.op('strictequals')))
c.trace('two calls', lambda: (c.get(0).op('callproperty', 'getIt', 0), c.get(0).op('callproperty', 'getIt', 0), c.op('strictequals')))
c.trace('other method', lambda: (c.get(F), c.get(0).op('callproperty', 'getIt', 0), c.op('strictequals')))
c.op('newarray', 0).op('coerce_a').set(FS).push(0).set(I).op('jump', 'test')
c.loop('loop')
c.get(FS)
cat(c, 'ab', 'c').op('callpropvoid', 'AS3:push', 1)
c.get(I).op('increment_i').op('convert_i').set(I)
c.at('test')
c.get(I).push(2).op('iflt', 'loop')
c.trace('loop', lambda: (c.get(FS).push(0).op('getproperty', None), c.get(FS).push(1).op('getproperty', None), c.op('strictequals')))
c.at('try')
c.trace('in try', same(c, 'ab', 'c'))
c.at('endtry')
c.op('jump', 'after')
c.at('handler')
c.get(0).op('pushscope').op('coerce_a').set(6).trace(lambda: c.get(6))
c.at('after')
c.catch('try', 'endtry', 'handler')
cat(c, 'ab', 'c').op('coerce_a').set(F)
c.get(0).op('callpropvoid', 'nop', 0)
c.trace('across a call', lambda: (c.get(F), cat(c, 'ab', 'c'), c.op('strictequals')))
m.save(sys.argv[1] if len(sys.argv) > 1 else HERE / 'test.swf')
