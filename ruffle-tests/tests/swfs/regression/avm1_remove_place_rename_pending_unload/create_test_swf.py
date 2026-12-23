#!/usr/bin/env python3
"""avm1_remove_place_rename_pending_unload: one frame removes a clip that has an
unload handler and places a clip with a NEW name at the same depth.

The old clip lives until its unload has run, so while the new name arrives its
display entry is still there. The new name must go to the new clip, never to
the dying one:

  * the unload handler still sees the OLD name;
  * the new clip is a fresh object (no `v`), and runs its own frame-1 script;
  * after the unload the old name is gone and the new clip stays.

Two arms: root timeline with an onUnload FUNCTION ("a1" -> "a2"), and a sprite
timeline with onClipEvent(unload) ("n1" -> "n2" inside "h").
"s" is the control: removed and re-placed under the SAME name.

Pins the pending-finalize name block of tagSetInstanceName (tag.c), which was
compiled out of the browser build.

Golden: Flash Player 32 projector (tools/flash-oracle/run_trace.py, direct).
Hand-assembled SWF 8 (MTASC cannot emit onClipEvent clip actions).
Regenerate:  python3 create_test_swf.py
"""
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa: E402,F403
from avm1asm import _rec  # noqa: E402


def define_function(body):
    return _rec(0x9B, b'\x00' + struct.pack('<H', 0) + struct.pack('<H', len(body))) + body


A, B, H = 1, 2, 3
nm = get_path('this', '_name')
v = get_path('this', 'v')
unload = trace_expr('unload ', nm, ' v=', v)
defs = define_sprite(A, [do_action(trace_expr('A f1 ', nm))])
defs += define_sprite(B, [do_action(trace_expr('B f1 ', nm, ' v=', v))])
defs += define_sprite(H, [
    place_object2(1, char_id=A, name='n1', tx=0, ty=0, clip_actions=[(EV_UNLOAD, unload)]),
    b'',
    remove_object2(1) + place_object2(1, char_id=B, name='n2', tx=30, ty=0),
    b'',
    do_action(STOP),
])


def row(old, new, *base):
    return trace_expr(old + '=', get_path(*base, old) + TYPEOF,
                      ' ' + new + '=', get_path(*base, new) + TYPEOF,
                      ' name=', get_path(*base, new, '_name'),
                      ' v=', get_path(*base, new, 'v'),
                      ' x=', get_path(*base, new, '_x'))


def rows(n):
    # On the removal tick (f3) Flash still resolves the dying clip by name, "s"
    # included; that is a separate gap, so f3 reads only the new names.
    if n == 3:
        return do_action(trace_str('root f3') + row('a2', 'a2', '_root')
                         + row('n2', 'n2', '_root', 'h'))
    return do_action(trace_str('root f%d' % n) + row('a1', 'a2', '_root')
                     + row('s', 's', '_root') + row('n1', 'n2', '_root', 'h')
                     + (STOP if n == 6 else b''))


def onunload(clip):
    return get_path('_root', clip) + push('onUnload') + define_function(unload) + SET_MEMBER


f1 = (place_object2(1, char_id=A, name='a1', tx=0, ty=0)
      + place_object2(2, char_id=A, name='s', tx=0, ty=0)
      + place_object2(3, char_id=H, name='h', tx=0, ty=0)
      + do_action(onunload('a1') + onunload('s')
                  + set_member(get_path('_root', 'a1'), 'v', 7)
                  + set_member(get_path('_root', 's'), 'v', 8)
                  + set_member(get_path('_root', 'h', 'n1'), 'v', 9))
      + rows(1))
f3 = (remove_object2(1) + place_object2(1, char_id=B, name='a2', tx=10, ty=0)
      + remove_object2(2) + place_object2(2, char_id=B, name='s', tx=20, ty=0) + rows(3))
swf_file(HERE / 'test.swf', [f1, rows(2), f3, rows(4), rows(5), rows(6)],
         version=8, frame_rate=10, prefix=defs)
