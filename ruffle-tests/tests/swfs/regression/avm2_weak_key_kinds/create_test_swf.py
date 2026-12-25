#!/usr/bin/env python3
"""When does a weak Dictionary lose an unreachable key, for 14 kinds of key? One line per frame.

Each of 14 weak dictionaries holds one key that nothing else refers to. From frame 30 on the script
allocates 3,000 objects per frame, after it has printed the frame's line. This is `weak_kinds` without its
last kind, and output.txt is the FP32 Linux capture without its last column. That kind, a BitmapData, went in
frame 30 there, but in frame 1 when it was not the last key made (../avm2_weak_key_cycles). The probe is in
SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/w2-avm2-rules-oracles/build_oracles.py.
Usage: create_test_swf.py [out.swf]"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "_lib"))
from abcasm import Movie  # noqa: E402

DICT = 'flash.utils.Dictionary'
m = Movie(version=15, base='flash.display.MovieClip')
f = m.method('count', params=1)                    # count(dictionary)
f.push(0).set(2).push(0).set(3).get(1).op('coerce_a').set(4).op('jump', 'test').loop('loop')
f.get(2).op('increment_i').op('convert_i').set(2)
f.at('test').op('hasnext2', 4, 3).op('iftrue', 'loop').op('kill', 4).get(2).op('returnvalue')
s = m.method('alloc', params=1)                    # alloc(n)
s.push(0).set(2).op('jump', 'test').loop('loop')
s.op('findpropstrict', 'Object').op('constructprop', 'Object', 0).op('pop')
s.get(2).op('increment_i').op('convert_i').set(2)
s.at('test').get(2).get(1).op('iflt', 'loop').op('returnvoid')
m.slot('n', 'int')
t = m.method('tick', params=1)
c = m.iinit
c.get(0).push('enterFrame').get(0).op('getproperty', 'tick').op('callpropvoid', 'addEventListener', 2)
t.get(0).get(0).op('getproperty', 'n').op('increment_i').op('setproperty', 'n')


def new(cls, *args):
    c.op('findpropstrict', cls)
    for a in args:
        c.push(a)
    c.op('constructprop', cls, len(args))


def loose():
    c.op('newobject', 0).op('coerce_a').set(9).get(9).push('p').op('newobject', 0).op('setproperty', None).get(9)


def cyclic():
    c.op('newobject', 0).op('coerce_a').set(9).get(9).push('self').get(9).op('setproperty', None).get(9)


kinds = [('object', lambda: c.op('newobject', 0)), ('object with a child', loose), ('object in a cycle', cyclic),
         ('array', lambda: c.op('newarray', 0))]
kinds += [(x.rpartition('.')[2], lambda x=x: new(x)) for x in (
    'flash.utils.ByteArray', 'flash.geom.Point', 'flash.events.EventDispatcher', DICT, 'flash.display.Shape',
    'flash.display.Sprite', 'flash.display.MovieClip', 'flash.display.Bitmap', 'flash.text.TextField', 'flash.display.Loader')]
for i, (_, key) in enumerate(kinds):
    m.slot('d%d' % i)
    c.get(0)
    new(DICT, True)
    c.op('initproperty', 'd%d' % i)
    c.get(0).op('getproperty', 'd%d' % i)
    key()
    c.push(1).op('setproperty', None)
c.trace('frame: ' + ', '.join(n for n, _ in kinds))
t.get(0).op('getproperty', 'n').op('convert_s').push(':').op('add').op('coerce_a').set(2)
for i in range(len(kinds)):
    t.get(2).push(' ').op('add').get(0).get(0).op('getproperty', 'd%d' % i).op('callproperty', 'count', 1)
    t.op('add').op('coerce_a').set(2)
t.trace(lambda: t.get(2))
t.get(0).op('getproperty', 'n').push(30).op('iflt', 'quiet')
t.get(0).push(3000).op('callpropvoid', 'alloc', 1).at('quiet').op('returnvoid')
m.save(sys.argv[1] if len(sys.argv) > 1 else HERE / 'test.swf')
