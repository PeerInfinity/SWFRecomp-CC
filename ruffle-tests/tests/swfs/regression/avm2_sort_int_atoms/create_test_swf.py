#!/usr/bin/env python3
"""Array.sort(NUMERIC) below SWF 11 compares two integer atoms by their 32-bit difference:
which values are integer atoms?

A hand-assembled copy of AtomSort.as (SWFRecomp-CC-history:SWFRecompDocs/plans/
session32-fanout-reports/w1-avm2-small-oracles/). avm2_sort_int_atoms_32bit is the same file.
Usage: create_test_swf.py [out.swf]"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "_lib"))
from abcasm import Movie  # noqa: E402

NUMERIC, DESCENDING = 16, 2
V = [1, 268435455, 268435456, 268435457, 536870911, 536870912, 1073741824, 2147483647, 2147483648,
     4294967296, 4294967297, 1099511627776, 9007199254740991, 9007199254740992, 1.5, -0.0]
m = Movie(version=10)
p = m.method('pair', params=3)


def sorted_(x, y):
    return lambda: p.get(x).get(y).op('newarray', 2).push(NUMERIC).op('callproperty', 'AS3:sort', 1)


for i in (2, 3):
    p.get(i).op('convert_d').set(i)
p.trace(lambda: p.get(1), lambda: p.get(2), lambda: p.get(3), '->', sorted_(2, 3), '|', sorted_(3, 2))
p.op('returnvoid')
c = m.iinit


def pair(name, a, b):
    c.get(0).push(name)
    for x in (a, b):
        x() if callable(x) else c.push(x)
    c.op('callpropvoid', 'pair', 3)


for v in V:
    pair('0', 0, v)
    pair('-1', -1, v)
    pair('neg', v, -v if v else 0.0)
    pair('computed', 0, lambda: c.push(float(v)).push(2.0).op('multiply').push(0.5).op('multiply'))
for vals, flags in (([287000000, -273000000, -270000000, 87000000, -245000000], NUMERIC),
                    ([3000000000, -2000000000, 1, 2000000000, -1], NUMERIC | DESCENDING)):
    c.trace(lambda: ([c.push(v) for v in vals], c.op('newarray', len(vals)).push(flags).op('callproperty', 'AS3:sort', 1)))
KEYS = [3000000000, 1, -2000000000, 268435456]
for k in KEYS:
    c.push('k').push(k).op('newobject', 1)
c.op('newarray', len(KEYS)).op('coerce_a').set(1)
c.get(1).push('k').push(NUMERIC).op('callpropvoid', 'AS3:sortOn', 2)
c.trace(*[(lambda i: lambda: c.get(1).push(i).op('getproperty', None).op('getproperty', 'k'))(i) for i in range(len(KEYS))])
m.save(sys.argv[1] if len(sys.argv) > 1 else HERE / 'test.swf')
