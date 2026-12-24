#!/usr/bin/env python3
"""BitmapData.draw with 11 blend modes over 10 x 10 alphas, read with getPixel32.

A hand-assembled copy of BlendAlpha.as (SWFRecomp-CC-history:SWFRecompDocs/plans/
session32-fanout-reports/w1-avm2-small-oracles/). Usage: create_test_swf.py [out.swf]"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "_lib"))
from abcasm import Movie  # noqa: E402

MODES = ['normal', 'multiply', 'screen', 'lighten', 'darken', 'difference', 'add', 'subtract', 'invert', 'overlay', 'hardlight']
ALPHAS = [0x01, 0x33, 0x55, 0x7f, 0x80, 0xaa, 0xc8, 0xdd, 0xfe, 0xff]
BD = 'flash.display.BitmapData'
AL, MODE, DA, LINE, J, D, S, SA = 1, 1, 2, 3, 4, 5, 6, 7
m = Movie(version=15)
r = m.method('row', params=2)                   # row(mode, destination alpha)


def bitmap(c, alpha, color, to):
    c.op('findpropstrict', BD).push(1).push(1).push(True)
    c.get(alpha).push(24).op('lshift').push(color).op('bitor')
    c.op('constructprop', BD, 4).op('coerce_a').set(to)


r.get(MODE).push(' ').op('add').get(DA).push(16).op('callproperty', 'AS3:toString', 1).op('add')
r.push(':').op('add').op('coerce_a').set(LINE)
r.push(0).set(J).op('jump', 'test').loop('loop')
r.get(0).op('getproperty', 'alphas').get(J).op('getproperty', None).op('convert_u').set(SA)
bitmap(r, DA, 0xff4080, D)
bitmap(r, SA, 0xeeaa22, S)
r.get(D).get(S).push(None).push(None).get(MODE).op('callpropvoid', 'draw', 4)
r.get(LINE).push(' ').op('add').get(D).push(0).push(0).op('callproperty', 'getPixel32', 2)
r.push(16).op('callproperty', 'AS3:toString', 1).op('add').op('coerce_a').set(LINE)
r.get(J).op('increment_i').op('convert_i').set(J)
r.at('test').get(J).push(len(ALPHAS)).op('iflt', 'loop')
r.trace(lambda: r.get(LINE)).op('returnvoid')

m.slot('alphas')
c = m.iinit
c.get(0)
for a in ALPHAS:
    c.push(a).op('convert_u')
c.op('newarray', len(ALPHAS)).op('initproperty', 'alphas')
for mode in MODES:
    for a in ALPHAS:
        c.get(0).push(mode).push(a).op('convert_u').op('callpropvoid', 'row', 2)
m.save(sys.argv[1] if len(sys.argv) > 1 else HERE / 'test.swf')
