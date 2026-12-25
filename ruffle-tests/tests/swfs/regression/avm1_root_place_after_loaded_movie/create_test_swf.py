#!/usr/bin/env python3
"""The root's own placements after a loaded movie has run.

    test.swf (SWF8, 10 frames)
      f1: createEmptyMovieClip h@50 ; h.loadMovie(child.swf)
      f5: PlaceObject2 of sprites box1 at (100, 40) and box2 at (150, 90) on the root
      f6: PlaceObject2 (move) of box1 to (120, 45)
      f5..f7: traces _x, _y of both boxes, getBounds(_root).xMin and a hitTest
      f10: traces _x, _y of the loaded movie's h.s.k; stop
    child.swf (SWF8, 2 frames, stop): 12 rectangles at x = 1..12 px, y = 1..12 px, and a
    sprite `s` whose frame 4 places `k` at (77, 33)

The table of placement matrices is switched to the loaded movie's for its frames and was
never switched back when the root's own had no table of its own (NULL), so what the root
placed later was cached with the CHILD's matrices, or with memory past the end of its table.
The other way round, `s` advances in the root's own pass and needs the child's table there.
output.txt is Flash Player 32's (Linux, run_trace.py, 2026-12-25). In f6 Flash still hits box1 at the place
it had before that frame's move, while _x and getBounds give the new one; that line is ours to fix.
"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa


def boxes(n):
    code = b''
    for b in ('box1', 'box2'):
        code += trace_expr('f%d %s ' % (n, b), get_path(b, '_x'), ' ', get_path(b, '_y'), ' ',
                           call_method(get_var(b), 'getBounds', get_var('_root'), discard=False)
                           + push('xMin') + GET_MEMBER, ' hit ',
                           call_method(get_var(b), 'hitTest', 125 if b == 'box1' else 155, 50 if b == 'box1' else 95,
                                       True, discard=False))
    return do_action(code)


def main():
    defs = define_shape_rect(1, 10, 10) + define_sprite(2, [place_object2(1, 1, tx=0, ty=0)])
    f1 = call_method(get_var('_root'), 'createEmptyMovieClip', 'h', 50)
    f1 += call_method(get_var('h'), 'loadMovie', 'child.swf')
    frames = [do_action(f1), b'', b'', b'',
              place_object2(1, 2, name='box1', tx=2000, ty=800)
              + place_object2(2, 2, name='box2', tx=3000, ty=1800) + boxes(5),
              place_object2(1, move=True, tx=2400, ty=900) + boxes(6), boxes(7), b'', b'',
              do_action(trace_expr('f10 k ', get_path('h', 's', 'k', '_x'), ' ', get_path('h', 's', 'k', '_y')) + STOP)]
    swf_file(HERE / 'test.swf', frames, version=8, prefix=defs)
    child = b''.join(place_object2(i, 1, tx=20 * i, ty=20 * i) for i in range(1, 13))
    child += place_object2(20, 3, name='s', tx=0, ty=0)
    late = [b'', b'', b'', place_object2(1, 2, name='k', tx=1540, ty=660), do_action(STOP)]
    defs = define_shape_rect(1, 5, 5, (0, 0, 255)) + define_sprite(2, [place_object2(1, 1, tx=0, ty=0)])
    swf_file(HERE / 'child.swf', [child, do_action(STOP)], version=8, prefix=defs + define_sprite(3, late))


if __name__ == '__main__':
    main()
