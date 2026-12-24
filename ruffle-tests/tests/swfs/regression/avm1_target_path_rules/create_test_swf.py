"""What a target path names, by eval, getProperty, setProperty and setTarget (SWF 6).

The probe `path_probe_swf6` of session 32 (w1-avm1-target-paths-probes/make_probes.py)
without the paths in OPEN. For those Flash Player 32's debug player also prints
"Parameters of primitive types are no longer coerced..." for `eval`; we print it for
the other three only. `output.txt` is the Flash Player 32 for Linux capture
(wave-1-captures/path_probe_swf6.lnx.txt) without the blocks of those paths, so this
exact file was not run in Flash.

Run from anywhere: python3 create_test_swf.py [capture.txt]
"""
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa: E402,F403
from avm1asm import _rec  # noqa: E402

GET_PROPERTY, SET_PROPERTY, SET_TARGET2 = _rec(0x22), _rec(0x23), _rec(0x20)

PATHS = ['a.s', 'a.s.t', 'a:s:t', 'a/s', 'a.s.', 'a..child', 'a...', 'a..', '_level0..a',
         '_level0...a', '_level0.', 'this.a', 'this/a', 'this:a', '/this/a', 'a.this',
         '_root.this', 'a._level0', 'a._root', 'a/_flash0/a', '_level0:/', 'a:/', 'a:/child',
         '/_level0/a/child', '/_flash0:root_var', '_level1', '/_level1', 'a.length']
OPEN = {'a.s.t', 'a:s:t', 'a/s', 'a.s.'}


def body():
    b = set_var('root_var', 5) + set_var('a:s', 'str') + set_var('a:o', 7)
    for p in PATHS:
        if p in OPEN:
            continue
        b += trace_str('path ' + p)
        b += trace_expr('  x:', push(p, 0) + GET_PROPERTY)
        b += trace_expr('  eval:', push(p) + GET_VARIABLE + TYPEOF)
        b += push(p) + SET_TARGET2 + trace_expr('  tell:', push('', 13) + GET_PROPERTY)
        b += push('') + SET_TARGET2
        b += trace_str('  set') + push(p, 0, 3) + SET_PROPERTY
        b += push('a', 0, 2) + SET_PROPERTY + push('/', 0, 0) + SET_PROPERTY
    return b


def golden(capture):
    out, keep = [], True
    for line in capture.splitlines():
        if line.startswith('path '):
            keep = line[5:] not in OPEN
        if keep:
            out.append(line)
    return '\n'.join(out) + '\n'


prefix = define_sprite(1, [b'']) + define_sprite(2, [place_object2(1, 1, 'child', 20, 0)])
swf_file(HERE / 'test.swf', [place_object2(1, 2, 'a', 40, 0) + do_action(body())],
         version=6, prefix=prefix)
(HERE / 'test.toml').write_text('num_ticks = 1\n')
if len(sys.argv) > 1:
    (HERE / 'output.txt').write_text(golden(pathlib.Path(sys.argv[1]).read_text()))
