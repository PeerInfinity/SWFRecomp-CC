#!/usr/bin/env python3
"""avm1_drag_pick_up_again — a clip dragged with startDrag stays where it was
dropped, and the next press finds it there.

`d` (60x60 at 20,20, over the drop target `t`) has on(press) `startDrag(this,
false)` and on(release) `stopDrag()`. It is grabbed off-centre, dropped, grabbed
again at another point of the clip, and dropped again. A press on the place it
was first picked up from must then do nothing. `k` drags with lockCenter and a
constraint rectangle.
Hand-assembled SWF 8 (MTASC cannot emit on(press) clip actions).
"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa

EV_PRESS, EV_RELEASE, EV_RELEASE_OUTSIDE = 0x400, 0x800, 0x1000
this = get_var('this')


def pos(label):
    return trace_expr(label, get_path('this', '_name'), ' ', get_path('this', '_x'), ',', get_path('this', '_y'),
                      ' drop=[', get_path('this', '_droptarget'), ']')


drop = call_method(this, 'stopDrag') + pos('release ')
free = [(EV_PRESS, pos('press ') + call_method(this, 'startDrag', False)), (EV_RELEASE, drop)]
lock = [(EV_PRESS, pos('press ') + call_method(this, 'startDrag', True, 130, 10, 180, 40)), (EV_RELEASE, drop),
        (EV_RELEASE_OUTSIDE, drop)]
defs = (define_shape_rect(1, 60, 60) + define_sprite(2, [place_object2(1, char_id=1, tx=0, ty=0)])
        + define_shape_rect(3, 80, 80, (0, 0, 255)) + define_sprite(4, [place_object2(1, char_id=3, tx=0, ty=0)])
        + define_shape_rect(5, 15, 15, (0, 255, 0)) + define_sprite(6, [place_object2(1, char_id=5, tx=0, ty=0)]))
f1 = (place_object2(1, char_id=4, name='t', tx=2000, ty=2000)
      + place_object2(2, char_id=2, name='d', tx=400, ty=400, clip_actions=free)
      + place_object2(3, char_id=6, name='k', tx=3000, ty=400, clip_actions=lock)
      + do_action(trace_expr('ready') + STOP))
swf_file(HERE / 'test.swf', [f1], version=8, frame_rate=12, prefix=defs)
