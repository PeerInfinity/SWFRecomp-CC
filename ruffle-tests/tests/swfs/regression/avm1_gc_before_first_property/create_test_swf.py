#!/usr/bin/env python3
"""A memory collection that runs before the movie's first property read.

    test.swf (SWF8, 70 frames)
      f1:      places a dynamic text field `tf` ("hello"); no script at all until
      f70:     the first script: reads tf.text, the broadcaster methods that the player gave
               the text field at frame 1, and uses AsBroadcaster on a new object; stop

Our collector runs every 60 frames. The native functions behind addListener /
removeListener / broadcastMessage are made with the text field, and the collector did not
know them until _global was filled at the first property read, so it freed their
properties; frame 70 then read freed memory (AddressSanitizer: heap-use-after-free in
findPropertyRaw from avm1NativeTableApply). The graphics build crashed; the no-graphics build
printed the right text by luck (run it with --asan to see the fault).
"""
import struct
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa


def define_edit_text(char_id, w_px, h_px, text):
    """DefineEditText: HasText | ReadOnly | NoSelect, no font, no variable."""
    flags = 0x80 | 0x08
    return tag(37, struct.pack('<H', char_id) + stage_rect(w_px, h_px) + bytes([flags, 0x10])
               + b'\x00' + text.encode('ascii') + b'\x00')


def main():
    f70 = trace_expr('text ', get_path('tf', 'text'))
    for m in ('addListener', 'removeListener', 'broadcastMessage'):
        f70 += trace_expr('tf.' + m + ' ', get_path('tf', m) + TYPEOF)
    f70 += set_var('o', push(0, 'Object') + NEW_OBJECT)
    f70 += call_method(get_var('AsBroadcaster'), 'initialize', get_var('o'))
    for m in ('addListener', 'removeListener', 'broadcastMessage'):
        f70 += trace_expr('o.' + m + ' ', get_path('o', m) + TYPEOF)
    f70 += trace_expr('add ', call_method(get_var('o'), 'addListener', get_var('o'), discard=False))
    f70 += trace_expr('listeners ', get_path('o', '_listeners', 'length'))
    f70 += trace_expr('inherits ', call_method(get_path('o', 'addListener'), 'hasOwnProperty', 'nope', discard=False))
    f70 += STOP
    frames = [define_edit_text(1, 100, 20, 'hello') + place_object2(1, 1, name='tf', tx=200, ty=200)]
    frames += [b''] * 68 + [do_action(f70)]
    swf_file(HERE / 'test.swf', frames, version=8)


NEW_OBJECT = b'\x40'
if __name__ == '__main__':
    main()
