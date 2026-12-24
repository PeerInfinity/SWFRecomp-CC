#!/usr/bin/env python3
"""avm1_rewind_ratio_instance_number: a rewind over the Place tag of an unnamed
clip uses up an instance number even though the clip on the stage survives.

gnash loop_test10 shows the rule for plain PlaceObject2 tags. Here the tags
carry a ratio, so the recompiler emits tagPlaceObject2Ratio, which has its own
copy of the rewind handling. Frame 1 places two unnamed clips (ratio 0 and 7),
frame 2 a third; frame 3 goes back to frame 1 once. The survivors keep their
names and do not run frame 1 again; the re-created third clip shows how many
numbers the rewind used. A script moves both survivors before the rewind; the
replayed tags must not move them back.

Golden: Flash Player 32 projector (tools/flash-oracle/run_trace.py, direct).
Regenerate:  python3 create_test_swf.py
"""
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa: E402,F403


def place_ratio(depth, char_id, ratio):  # HasCharacter | HasMatrix | HasRatio, no name
    return tag(26, struct.pack('<BHH', 0x02 | 0x04 | 0x10, depth, char_id)
               + matrix_translate(0, 0) + struct.pack('<H', ratio))


defs = b''.join(define_sprite(c, [do_action(trace_expr(n + ' f1 ', get_path('this', '_name')))])
                for c, n in ((1, 'A'), (2, 'B'), (3, 'C')))
back = set_var('went', 1) + goto_frame(0) + PLAY
f1 = place_ratio(1, 1, 0) + place_ratio(2, 2, 7) + do_action(trace_str('root f1'))
f2 = place_ratio(3, 3, 0) + do_action(trace_str('root f2'))
XS = trace_expr('x ', get_path('_root', 'instance1', '_x'), ' ', get_path('_root', 'instance2', '_x'))
f2 += do_action(XS + set_member(get_path('_root', 'instance1'), '_x', 50)
                + set_member(get_path('_root', 'instance2'), '_x', 60))
f3 = do_action(trace_str('root f3') + XS + get_var('went') + if_(len(back)) + back)
f4 = do_action(trace_str('root f4') + STOP)
swf_file(HERE / 'test.swf', [f1, f2, f3, f4], version=8, frame_rate=10, prefix=defs)
