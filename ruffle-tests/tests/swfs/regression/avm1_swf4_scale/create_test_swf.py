"""SWF 4: `_xscale`, `_yscale` and `_rotation` are read from the clip's matrix, and
which strings count as numbers.

The probe `scale_probe_swf4` of session 32 (w1-avm1-target-paths-probes/make_probes.py)
without the `_rotation` reads that are not a multiple of 45 degrees: Flash's own
arctangent is not known, and ours differs from it by up to 8/65536 degree there.
`output.txt` is the Flash Player 32 for Linux capture
(wave-1-captures/scale_probe_swf4.lnx.txt) without those reads, so this exact file was
not run in Flash.

Run from anywhere: python3 create_test_swf.py [capture.txt]
"""
import pathlib
import re
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa: E402,F403
from avm1asm import _rec  # noqa: E402

GET_PROPERTY, SET_PROPERTY, STRING_ADD = _rec(0x22), _rec(0x23), _rec(0x21)
XSCALE, YSCALE, ROTATION = 2, 3, 10


def exact(degrees):
    return float(degrees) % 45 == 0


def tr(label, prop):
    return push(label, '/a', prop) + GET_PROPERTY + STRING_ADD + TRACE


def st(prop, v):
    return push('/a', prop, v) + SET_PROPERTY


def body():
    b = b''
    for rot in (30, 45, 90, 135, -30, 180, 270, 400):
        b += st(XSCALE, 100) + st(YSCALE, 100) + st(ROTATION, rot)
        b += tr('rot %d r=' % rot, ROTATION) if exact(rot) else push('rot %d' % rot) + TRACE
        b += tr('  xs=', XSCALE) + tr('  ys=', YSCALE)
    for xs, ys in ((50, 100), (-50, 100), (100, -50), (0, 100), (100, 0)):
        turned = xs == 0  # the one whose angle becomes a multiple of 45
        b += st(XSCALE, 100) + st(YSCALE, 100) + st(ROTATION, 30) + st(XSCALE, xs) + st(YSCALE, ys)
        name = 'scale %d,%d' % (xs, ys)
        b += tr(name + ' r=', ROTATION) if turned else push(name) + TRACE
        b += tr('  xs=', XSCALE) + tr('  ys=', YSCALE)
        b += st(XSCALE, 100) + tr('  again xs=', XSCALE)
        if turned:
            b += tr('  r=', ROTATION)
    b += st(YSCALE, 100) + st(ROTATION, 0)
    for s in (' 10', '10 ', '+10', '1e1', '.5', '5.', '0x10', '010', '-', '1e', '10,5'):
        b += st(0, 1) + st(0, s) + tr('"%s" x=' % s, 0)
    return b


def golden(capture):
    out = []
    for line in capture.splitlines():
        m = re.match(r'(.*?) ?r=(\S+)$', line)
        if m and not exact(m.group(2)):
            line = m.group(1)
            if not line.strip():
                continue
        out.append(line)
    return '\n'.join(out) + '\n'


prefix = define_sprite(1, [b'']) + define_sprite(2, [place_object2(1, 1, 'child', 20, 0)])
swf_file(HERE / 'test.swf', [place_object2(1, 2, 'a', 40, 0) + do_action(body())],
         version=4, prefix=prefix)
(HERE / 'test.toml').write_text('num_ticks = 1\n')
if len(sys.argv) > 1:
    (HERE / 'output.txt').write_text(golden(pathlib.Path(sys.argv[1]).read_text()))
