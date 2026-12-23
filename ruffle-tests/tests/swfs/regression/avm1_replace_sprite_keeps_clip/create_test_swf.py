#!/usr/bin/env python3
"""avm1_replace_sprite_keeps_clip: a PlaceObject2 REPLACE tag (Move +
HasCharacter) that names a DIFFERENT sprite at a depth a sprite already holds.

Flash keeps the existing clip: only the matrix / color transform / ratio of the
tag apply. The old clip keeps its name, its variables, its handlers and its
playhead; the new character is never instantiated, so its frame scripts, clip
actions and name are all ignored.

  A (4 frames): traces `A <name> f<n>` each frame, stops on f4.
  B (1 frame):  traces `B ran`                   -- must never print.
  root f1: A at depth 1 as "p" (plain tag), at depth 2 as "r" (tag with ratio),
           and H at depth 3 as "h"; sets p.v / r.v.
  root f3: REPLACE depth 1 with B (name "p2", clip actions), depth 2 with B
           (name "r2", ratio).
  H f1/f3: the same thing inside a sprite timeline (child "n" -> "n2").

Pins the cross-frame sprite REPLACE blocks of tagPlaceObject2 and
tagPlaceObject2Ratio (tag.c). They were compiled out of the browser build,
which built B in place of A.

Golden: Flash Player 32 projector (tools/flash-oracle/run_trace.py, direct).
Hand-assembled SWF 8 (MTASC cannot emit REPLACE tags).
Regenerate:  python3 create_test_swf.py
"""
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa: E402,F403


def place_ratio(depth, char_id, name, tx, ratio, move=False):
    """PlaceObject2 with HasRatio (the shared helper has no ratio argument)."""
    flags = 0x02 | 0x04 | 0x10 | 0x20 | (0x01 if move else 0)
    return tag(26, struct.pack('<BHH', flags, depth, char_id)
               + matrix_translate(tx, 0) + struct.pack('<H', ratio)
               + name.encode() + b'\x00')


A, B, H = 1, 2, 3
nm = get_path('this', '_name')
defs = define_sprite(A, [do_action(trace_expr('A ', nm, ' f%d' % n) + (STOP if n == 4 else b''))
                         for n in range(1, 5)])
defs += define_sprite(B, [do_action(trace_expr('B ran ', nm))])
defs += define_sprite(H, [
    place_object2(1, char_id=A, name='n', tx=5, ty=0),
    b'',
    place_object2(1, char_id=B, name='n2', tx=55, ty=0, move=True),
    b'',
    do_action(STOP),
])

b_actions = [(EV_LOAD, trace_str('B load')), (EV_ENTER_FRAME, trace_str('B ef'))]


def row(label, new, *path):
    clip = get_path(*path)
    return trace_expr(label + ' type=', clip + TYPEOF,
                      ' name=', get_path(*path, '_name'),
                      ' v=', get_path(*path, 'v'),
                      ' x=', get_path(*path, '_x'),
                      ' cf=', get_path(*path, '_currentframe'),
                      ' new=', get_path(*path[:-1], new) + TYPEOF)


def rows(n):
    return do_action(trace_str('root f%d' % n) + row('p', 'p2', '_root', 'p')
                     + row('r', 'r2', '_root', 'r') + row('n', 'n2', '_root', 'h', 'n')
                     + (STOP if n == 6 else b''))


root = get_var('_root')
f1 = (place_object2(1, char_id=A, name='p', tx=10, ty=0)
      + place_ratio(2, A, 'r', 20, 5)
      + place_object2(3, char_id=H, name='h', tx=0, ty=0)
      + do_action(set_member(get_path('_root', 'p'), 'v', 7)
                  + set_member(get_path('_root', 'r'), 'v', 8)
                  + set_member(get_path('_root', 'h', 'n'), 'v', 9))
      + rows(1))
f3 = (place_object2(1, char_id=B, name='p2', tx=60, ty=0, move=True, clip_actions=b_actions)
      + place_ratio(2, B, 'r2', 70, 9, move=True) + rows(3))
swf_file(HERE / 'test.swf', [f1, rows(2), f3, rows(4), rows(5), rows(6)],
         version=8, frame_rate=10, prefix=defs)
