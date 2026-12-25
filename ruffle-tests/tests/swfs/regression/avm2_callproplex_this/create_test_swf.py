#!/usr/bin/env python3
"""`callproplex`: a method gets the object it was found on as `this`, a function in a slot gets none.

This is the probe lex_call of w3-avm2-media; output.txt is its FP32 Linux capture: SWFRecomp-CC-history:SWFRecompDocs/
plans/session32-fanout-reports/wave-1-captures/w3-avm2-media/lex_call.lnx.txt. Usage: create_test_swf.py [out.swf]"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "_lib"))
from abcasm import Movie, u30  # noqa: E402


def lex_call():
    m = Movie(version=15, base='flash.display.MovieClip')
    m.slot('f')
    f = m.method('method', params=1)
    f.trace('method', lambda: f.get(1), lambda: f.get(0)).op('returnvoid')
    g = m.code(params=1)
    g.trace('function', lambda: g.get(1), lambda: g.get(0)).op('returnvoid')
    c = m.iinit
    c.get(0).op('newfunction', g.index).op('setproperty', 'f')
    for name in ('method', 'f'):
        c.get(0).push(name)
        c.b.append(0x4C)                               # callproplex
        c.b += m.mn(name) + u30(1)
        c.op('pop')
    c.trace('done')
    m.save(sys.argv[1] if len(sys.argv) > 1 else HERE / 'test.swf')


lex_call()
