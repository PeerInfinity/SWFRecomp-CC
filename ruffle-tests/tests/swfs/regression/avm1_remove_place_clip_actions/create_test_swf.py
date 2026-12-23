#!/usr/bin/env python3
"""avm1_remove_place_clip_actions: one ROOT frame removes a clip that was placed
with clip actions and places a different sprite at the same depth.

This is Remove + Place, not a REPLACE tag: the old clip dies and the new sprite
is a fresh clip (no `v`, its own frame scripts, its own clip actions). Arms:

  c1 -> c2   old and new both have clip actions, new name, old has unload
  d  -> d    the same, same name
  e1 -> e2   old has clip actions (no unload), new has none
  g  -> g    old and new have clip actions, no unload, same name

The recompiler collapses the root-timeline pair into one
tagReplaceObject2RatioWithClipActions call when both sides have clip actions.

Golden: Flash Player 32 projector (tools/flash-oracle/run_trace.py, direct).
Hand-assembled SWF 8 (MTASC cannot emit onClipEvent clip actions).
Regenerate:  python3 create_test_swf.py
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa: E402,F403

A, B = 1, 2
nm = get_path('this', '_name')
v = get_path('this', 'v')
defs = define_sprite(A, [do_action(trace_expr('A f1 ', nm))])
defs += define_sprite(B, [do_action(trace_expr('B f1 ', nm, ' v=', v))])
UNL = (EV_UNLOAD, trace_expr('unload ', nm, ' v=', v))
OLD_EF = (EV_ENTER_FRAME, trace_expr('old ef ', nm))
NEW = [(EV_LOAD, trace_expr('new load ', nm)), (EV_ENTER_FRAME, trace_expr('new ef ', nm))]


def row(old, new):
    return trace_expr(old + '=', get_path('_root', old) + TYPEOF,
                      ' ' + new + '=', get_path('_root', new) + TYPEOF,
                      ' name=', get_path('_root', new, '_name'),
                      ' v=', get_path('_root', new, 'v'),
                      ' x=', get_path('_root', new, '_x'))


def rows(n):
    # On the removal tick (f3) Flash still resolves a dying clip with an unload
    # handler by name, "d" included; that is a separate gap, so f3 skips c1 / d.
    if n == 3:
        return do_action(trace_str('root f3') + row('c2', 'c2') + row('e1', 'e2') + row('g', 'g'))
    return do_action(trace_str('root f%d' % n) + row('c1', 'c2') + row('d', 'd')
                     + row('e1', 'e2') + row('g', 'g') + (STOP if n == 6 else b''))


OLDS = [('c1', [UNL, OLD_EF]), ('d', [UNL, OLD_EF]), ('e1', [OLD_EF]), ('g', [OLD_EF])]
NEWS = [('c2', NEW), ('d', NEW), ('e2', None), ('g', NEW)]
f1 = b''.join(place_object2(i + 1, char_id=A, name=n, tx=0, ty=0, clip_actions=ca)
              for i, (n, ca) in enumerate(OLDS))
f1 += do_action(b''.join(set_member(get_path('_root', n), 'v', i + 7)
                         for i, (n, _) in enumerate(OLDS))) + rows(1)
f3 = b''.join(remove_object2(i + 1)
              + place_object2(i + 1, char_id=B, name=n, tx=20, ty=0, clip_actions=ca)
              for i, (n, ca) in enumerate(NEWS)) + rows(3)
swf_file(HERE / 'test.swf', [f1, rows(2), f3, rows(4), rows(5), rows(6)],
         version=8, frame_rate=10, prefix=defs)
