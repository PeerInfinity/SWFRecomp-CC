"""`eval` of a target path that runs into a string: Flash Player 32's debug player prints
"Parameters of primitive types are no longer coerced..." (SWF 6).

The four paths of the probe `path_probe_swf6` of session 32 that
regression/avm1_target_path_rules leaves out. `output.txt` is the Flash Player 32 for
Linux capture (wave-1-captures/path_probe_swf6.lnx.txt), these four blocks only, so
this exact file was not run in Flash.

Run from anywhere: python3 create_test_swf.py [capture.txt]
"""
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa: E402,F403
from avm1asm import _rec  # noqa: E402

GET_PROPERTY, SET_PROPERTY, SET_TARGET2 = _rec(0x22), _rec(0x23), _rec(0x20)
PATHS = ['a.s.t', 'a:s:t', 'a/s', 'a.s.']

b = set_var('root_var', 5) + set_var('a:s', 'str') + set_var('a:o', 7)
for p in PATHS:
    b += trace_str('path ' + p)
    b += trace_expr('  x:', push(p, 0) + GET_PROPERTY)
    b += trace_expr('  eval:', push(p) + GET_VARIABLE + TYPEOF)
    b += push(p) + SET_TARGET2 + trace_expr('  tell:', push('', 13) + GET_PROPERTY)
    b += push('') + SET_TARGET2
    b += trace_str('  set') + push(p, 0, 3) + SET_PROPERTY
    b += push('a', 0, 2) + SET_PROPERTY + push('/', 0, 0) + SET_PROPERTY

prefix = define_sprite(1, [b'']) + define_sprite(2, [place_object2(1, 1, 'child', 20, 0)])
swf_file(HERE / 'test.swf', [place_object2(1, 2, 'a', 40, 0) + do_action(b)],
         version=6, prefix=prefix)
(HERE / 'test.toml').write_text('num_ticks = 1\n')
if len(sys.argv) > 1:
    out, keep = [], False
    for line in pathlib.Path(sys.argv[1]).read_text().splitlines():
        if line.startswith('path '):
            keep = line[5:] in PATHS
        if keep:
            out.append(line)
    (HERE / 'output.txt').write_text('\n'.join(out) + '\n')
