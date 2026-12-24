#!/usr/bin/env python3
"""avm1_loadvars_root_goto: a stopped root sent to another frame from LoadVars.onData runs that frame's script.

The "load a config, then jump to the menu" pattern: frame 1 stops and loads vars.txt, onData calls
_root.gotoAndStop(3). Frame 3 loads again and the second onData goes BACK to frame 2.
The browser build never fired onData before s31, so the movie stayed on frame 1.
A fourth, empty frame keeps frame 3 from being the movie's last one. With "last" as the second argument it is left
out: frame 3 then ends the movie while its own load is still pending (avm1_loadvars_root_goto_last_frame).
Usage: create_test_swf.py <out.swf> [last]
"""
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import avm1asm as A  # noqa


def load(var, target):
    body = (A.trace_concat('onData: ', A.push('s') + A.GETVAR)
            + A.callm('_root', 'gotoAndStop', target)
            + A.trace_concat('after goto, _currentframe ', A.get('_root._currentframe')))
    return (A.push(var, 0, 'LoadVars') + A.NEWOBJ + A.SETVAR
            + A.get(var) + A.push('onData') + A.deffunc1('', ['s'], body) + A.SETMEM
            + A.callm(var, 'load', 'vars.txt'))


f1 = A.doaction(A.STOP + A.trace_concat('frame 1') + load('a', 3) + A.trace_concat('frame 1 end'))
f2 = A.doaction(A.trace_concat('frame 2'))
f3 = A.doaction(A.trace_concat('frame 3, _currentframe ', A.get('_root._currentframe')) + load('b', 2))
open(sys.argv[1], 'wb').write(A.swf(6, b'', [f1, f2, f3] + ([] if 'last' in sys.argv[2:] else [b'']), 100, 100, fps=12))
