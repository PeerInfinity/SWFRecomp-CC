#!/usr/bin/env python3
"""Which unreachable keys of a weak Dictionary stay: a function (its `prototype` refers back to it), an object in a
two-object cycle and a dispatcher that listens to itself do; a BitmapData and an object whose method was read do not.

This is the probe weak_second_30 of w3-avm2-media, byte for byte, and output.txt is the first 45 lines of its FP32 Linux
capture (two runs, the same): SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/
w3-avm2-media/weak_second_30.r{1,2}.lnx.txt. In frame 45 it adds a last BitmapData, which stays in Flash for longer than
we can explain, so the test ends before. Usage: create_test_swf.py [out.swf]"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "_lib"))
from abcasm import Movie  # noqa: E402


def new(c, cls, *args):
    c.op('findpropstrict', cls)
    for a in args:
        a() if callable(a) else c.push(a)
    return c.op('constructprop', cls, len(args))


def weak_second(rate):
    m = Movie(version=15, base='flash.display.MovieClip')
    f = m.method('count', params=1)                    # count(dictionary)
    f.push(0).set(2).get(1).set(4).push(0).set(3).op('jump', 'test').loop('loop')
    f.get(2).op('increment_i').op('convert_i').set(2)
    f.at('test').op('hasnext2', 4, 3).op('iftrue', 'loop').op('kill', 4).get(2).op('returnvalue')
    m.slot('n', 'int')

    def bitmap(c):
        new(c, 'flash.display.BitmapData', 1, 1)

    def owner(c):                                      # o.hasOwnProperty read, not kept
        c.op('newobject', 0).op('coerce_a').set(9).get(9).op('getproperty', 'AS3:hasOwnProperty').op('pop').get(9)

    def function(c):
        g = m.code()
        g.op('returnvoid')
        c.op('newfunction', g.index)

    def pair(c):
        c.op('newobject', 0).op('coerce_a').set(9).op('newobject', 0).op('coerce_a').set(8)
        c.get(9).push('p').get(8).op('setproperty', None).get(8).push('p').get(9).op('setproperty', None).get(9)

    def self_listener(c):
        new(c, 'flash.events.EventDispatcher').op('coerce_a').set(9).get(9).push('x')
        c.get(9).op('getproperty', 'dispatchEvent').op('callpropvoid', 'addEventListener', 2).get(9)
    kinds = [('BitmapData', bitmap), ("a method's owner", owner), ('function', function),
             ('two objects in a cycle', pair), ('dispatcher that listens to itself', self_listener)]

    def add(c, name, key):
        m.slot(name)
        c.get(0)
        new(c, 'flash.utils.Dictionary', True).op('setproperty', name)
        c.get(0).op('getproperty', name)
        key(c)
        c.push(1).op('setproperty', None)
    c = m.iinit
    c.trace('rate %d; frame: %s, late BitmapData' % (rate, ', '.join(k for k, _ in kinds)))
    for i, (_, k) in enumerate(kinds):
        add(c, 'd%d' % i, k)
    c.get(0).push('enterFrame').get(0).op('getproperty', 'tick').op('callpropvoid', 'addEventListener', 2)
    t = m.method('tick', params=1)
    t.get(0).get(0).op('getproperty', 'n').op('increment_i').op('setproperty', 'n')
    t.get(0).op('getproperty', 'n').push(rate * 3 // 2).op('ifne', 'early')
    add(t, 'late', bitmap)
    t.op('returnvoid').at('early')
    t.get(0).op('getproperty', 'n').push(':').op('add').op('coerce_a').set(2)
    for i in range(len(kinds)):
        t.get(2).push(' ').op('add').get(0).get(0).op('getproperty', 'd%d' % i).op('callproperty', 'count', 1)
        t.op('add').op('coerce_a').set(2)
    t.get(0).op('getproperty', 'late').op('iffalse', 'print')
    t.get(2).push(' ').op('add').get(0).get(0).op('getproperty', 'late').op('callproperty', 'count', 1)
    t.op('add').op('coerce_a').set(2)
    t.at('print').trace(lambda: t.get(2)).op('returnvoid')
    m.save(sys.argv[1] if len(sys.argv) > 1 else HERE / 'test.swf', rate=rate)


weak_second(30)
