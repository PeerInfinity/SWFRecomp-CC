#!/usr/bin/env python3
"""When does a weak Dictionary lose an unreachable key? One line per frame, counted before and
after 0, 300 or 3000 allocations: Object key, Sprite key, reachable key, strong dictionary.

A hand-assembled copy of WeakKeys.as (SWFRecomp-CC-history:SWFRecompDocs/plans/
session32-fanout-reports/w1-avm2-small-oracles/). Usage: create_test_swf.py [out.swf]"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from abcasm import Movie  # noqa: E402

DICT = 'flash.utils.Dictionary'


def common(m):
    f = m.method('count', params=1)                    # count(dictionary)
    f.push(0).set(2).push(0).set(3).get(1).op('coerce_a').set(4).op('jump', 'test').loop('loop')
    f.get(4).get(3).op('nextname').op('coerce_a').set(5)
    f.get(2).op('increment_i').op('convert_i').set(2)
    f.at('test').op('hasnext2', 4, 3).op('iftrue', 'loop').op('kill', 4).op('kill', 5).get(2).op('returnvalue')
    s = m.method('alloc', params=1)                    # alloc(n)
    s.push(0).set(2).op('jump', 'test').loop('loop')
    s.op('findpropstrict', 'Object').op('constructprop', 'Object', 0).op('pop')
    s.get(2).op('increment_i').op('convert_i').set(2)
    s.at('test').get(2).get(1).op('iflt', 'loop').op('returnvoid')
    m.slot('n', 'int')
    m.slot('kept')
    c = m.iinit
    c.get(0).op('newobject', 0).op('initproperty', 'kept')
    return c


def listen(m):
    t = m.method('tick', params=1)
    c = m.iinit
    c.get(0).push('enterFrame').get(0).op('getproperty', 'tick').op('callpropvoid', 'addEventListener', 2)
    t.get(0).get(0).op('getproperty', 'n').op('increment_i').op('setproperty', 'n')
    return t


def new_dict(c, name, weak):
    c.get(0).op('findpropstrict', DICT).push(weak).op('constructprop', DICT, 1).op('initproperty', name)


def read(path, heavy):
    m = Movie(version=15, base='flash.display.MovieClip')
    c = common(m)
    for i in range(4):
        m.slot('d%d' % i)
        new_dict(c, 'd%d' % i, i != 3)
    keys = [lambda: c.op('newobject', 0),
            lambda: c.op('findpropstrict', 'flash.display.Sprite').op('constructprop', 'flash.display.Sprite', 0),
            lambda: c.get(0).op('getproperty', 'kept'), lambda: c.op('newobject', 0)]
    for i, k in enumerate(keys):
        c.get(0).op('getproperty', 'd%d' % i)
        k()
        c.push(1).op('setproperty', None)
    t = listen(m)

    def counts(reg):
        for i in range(4):
            if i:
                t.push(',').op('add')
            t.get(0).get(0).op('getproperty', 'd%d' % i).op('callproperty', 'count', 1)
            if i:
                t.op('add')
            else:
                t.op('convert_s')
        t.set(reg)
    counts(2)
    t.push(0).set(4)
    t.get(0).op('getproperty', 'n').push(20).op('iflt', 'go').push(300).set(4)
    t.get(0).op('getproperty', 'n').push(60).op('iflt', 'go').push(heavy).set(4)
    t.at('go').get(0).get(4).op('callpropvoid', 'alloc', 1)
    counts(3)
    t.trace(lambda: t.get(0).op('getproperty', 'n'), lambda: t.get(2), lambda: t.get(3))
    t.get(0).op('getproperty', 'n').push(120).op('ifne', 'end')
    t.get(0).push('enterFrame').get(0).op('getproperty', 'tick').op('callpropvoid', 'removeEventListener', 2)
    t.at('end').op('returnvoid')
    m.save(path)


read(sys.argv[1] if len(sys.argv) > 1 else HERE / 'test.swf', 3000)
