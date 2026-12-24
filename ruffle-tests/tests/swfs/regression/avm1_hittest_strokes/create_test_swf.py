#!/usr/bin/env python3
"""avm1_hittest_strokes: the captured movie's hitTest scans without the seven that we do not reproduce.

The captured movie is SWFRecomp-CC-history, session32-fanout-reports/pre-launch-oracles/avm1_hittest_strokes/ (Test.as, FP32
answers beside it in avm1_hittest_strokes.lnx.txt, 298 lines). This one makes the same clips and the same scans with
the same arithmetic, in the same order, written as plain bytecode; output.txt is the capture without the lines in OPEN.
So this file itself was not run in Flash. usage: create_test_swf.py [<capture .lnx.txt>] (with it, also writes output.txt)
"""
import pathlib, sys
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa: E402,F403

OPEN = {('slant', 3, 0, 'top'), ('curve', 3, 0, 'top'), ('curve', 5, 0, 'top'), ('slant', 10, 0, 'bottom'),
        ('slant', 2, 1, 'bottom'), ('slant', 10, 2, 'top'), ('curve', 10, 2, 'top')}
POS = [(200.0, 200.0), (200.25, 200.35), (200.5, 200.6)]
ADD, MUL, DIV, LESS, NOT = (bytes([c]) for c in (0x47, 0x0C, 0x0D, 0x48, 0x12))
SQUARE = [(-20, -20), (20, -20), (20, 20), (-20, 20), (-20, -20)]
PATHS = {'line': [(-20, 0), (20, 0)], 'slant': [(-20, -10), (20, 10)], 'square': SQUARE, 'filled': SQUARE}
num = lambda v: '%g' % v


def clip(depth, w, kind, x, y):
    m = get_var('m')
    c = set_var('m', call_method(get_var('_root'), 'createEmptyMovieClip', 'm%d' % (depth - 1), depth, discard=False))
    c += call_method(m, 'lineStyle', w, 0, 100, False, 'normal', 'none', 'miter')
    if kind == 'filled': c += call_method(m, 'beginFill', 255)
    if kind == 'curve': c += call_method(m, 'moveTo', -20, 0) + call_method(m, 'curveTo', 0, 30, 20, 0)
    for i, p in enumerate(PATHS.get(kind, [])): c += call_method(m, 'lineTo' if i else 'moveTo', *p)
    if kind == 'filled': c += call_method(m, 'endFill')
    return c + set_member(m, '_x', push(x)) + set_member(m, '_y', push(y))


def scan(label, target, x, y, dx, dy):
    """h = ""; for (i = -30; i <= 30; i++) h += target.hitTest(x + dx * i / 20, y + dy * i / 20, true) ? "#" : "."; trace"""
    at = lambda o, d: push(float(o), d) + get_var('i') + MUL + push(20) + DIV + ADD
    hit = call_method(target, 'hitTest', at(x, dx), at(y, dy), True, discard=False)
    body = push('h') + get_var('h') + hit + if_(len(push('.')) + 5) + push('.') + jump(len(push('#'))) + push('#')
    body += ADD + SET_VARIABLE + push('i') + get_var('i') + push(1) + ADD + SET_VARIABLE
    test = get_var('i') + push(31) + LESS + NOT
    loop = test + if_(len(body) + 5) + body
    text = '%s (%s,%s) (%d,%d) ' % (label, num(x), num(y), dx, dy)
    return (set_var('h', '') + set_var('i', -30) + loop + jump(-(len(loop) + 5)) + trace_expr(text, get_var('h')))


def main():
    code, open_labels, depth = b'', [], 10
    for p, (x, y) in enumerate(POS):
        for w in (0, 1, 2, 3, 5, 10, 60):
            for kind in ('line', 'slant', 'curve', 'square', 'filled'):
                depth += 1
                hw, side = w / 2, 0 if kind == 'line' else w / 2
                mid = {'line': 200, 'slant': 200, 'curve': 215}.get(kind)
                scans = [('top', 200, mid - hw, 0, 1), ('bottom', 200, mid + hw, 0, 1)] if mid else []
                if kind in ('line', 'square', 'filled'):
                    scans += [('outer left', 180 - side, 200, 1, 0), ('outer right', 220 + side, 200, 1, 0)]
                if kind == 'square':
                    scans += [('inner left', 180 + hw, 200, 1, 0), ('inner bottom', 200, 220 - hw, 0, 1)]
                code += clip(depth, w, kind, x, y)
                for name, *line in scans:
                    label = '%s w%d at %s,%s %s' % (kind, w, num(x), num(y), name)
                    if (kind, w, p, name) in OPEN: open_labels.append(label + ' ')
                    else: code += scan(label, get_var('m'), *line)
                code += call_method(get_var('m'), 'removeMovieClip')
    for name, *line in (('left', 100, 320, 1, 0), ('right', 140, 320, 1, 0), ('top', 120, 300, 0, 1), ('bottom', 120, 340, 0, 1)):
        code += scan('timeline ' + name, get_path('_root', 's'), *line)
    code += trace_str('// Done')
    swf_file(HERE / 'test.swf', [place_object2(1, 2, 's', 2007, 6012) + do_action(code)], w=400, h=400,
             prefix=define_shape_rect(1, 40, 40) + define_sprite(2, [place_object2(1, 1, tx=0, ty=0)]))
    if len(sys.argv) > 1:
        lines = pathlib.Path(sys.argv[1]).read_text().splitlines(True)
        (HERE / 'output.txt').write_text(''.join(l for l in lines if not any(l.startswith(o) for o in open_labels)))


main()
