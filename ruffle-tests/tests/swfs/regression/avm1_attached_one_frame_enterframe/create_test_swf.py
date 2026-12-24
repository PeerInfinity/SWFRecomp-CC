#!/usr/bin/env python3
r"""onEnterFrame of clips made by attachMovie, one row per clip and tick.

  a  one-frame symbol whose own frame script sets this onEnterFrame
  b  one-frame symbol without a script; the root sets b.onEnterFrame
  c  two-frame symbol stopped on frame 1; the root sets c.onEnterFrame
  d  like b, attached inside a (not on the root)
  k  one-frame timeline child of an attached clip e; the root sets e.k.onEnterFrame

Flash calls each handler on every tick after the one that attached the clip.
"""
import struct
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *  # noqa


def export(*pairs):
    body = struct.pack('<H', len(pairs))
    for cid, name in pairs:
        body += struct.pack('<H', cid) + name.encode() + b'\0'
    return tag(56, body)


def function(code):
    """An anonymous DefineFunction without parameters, left on the stack."""
    return bytes([0x9B]) + struct.pack('<HBHH', 5, 0, 0, len(code)) + code


def row(name):
    return function(trace_expr('t', get_path('_root', '_currentframe'), ' ' + name + ' ',
                               get_var('this')))


def attach(owner, symbol, name, depth):
    return call_method(owner, 'attachMovie', symbol, name, depth)


def main():
    own = do_action(push('onEnterFrame') + row('a') + bytes([0x1D]))
    defs = define_sprite(1, [own]) + define_sprite(2, [b''])
    defs += define_sprite(3, [do_action(STOP), b''])
    defs += define_sprite(4, [place_object2(1, char_id=2, name='k', tx=0, ty=0)])
    defs += export((1, 'own'), (2, 'plain'), (3, 'two'), (4, 'parent'))
    f1 = attach(get_var('_root'), 'own', 'a', 1)
    f1 += attach(get_var('_root'), 'plain', 'b', 2)
    f1 += attach(get_var('_root'), 'two', 'c', 3)
    f1 += attach(get_var('a'), 'plain', 'd', 4)
    f1 += attach(get_var('_root'), 'parent', 'e', 5)
    f1 += set_member(get_var('b'), 'onEnterFrame', row('b'))
    f1 += set_member(get_var('c'), 'onEnterFrame', row('c'))
    f1 += set_member(get_path('a', 'd'), 'onEnterFrame', row('d'))
    f1 += set_member(get_path('e', 'k'), 'onEnterFrame', row('k'))
    frames = [do_action(f1)] + [b''] * 3 + [do_action(STOP + trace_str('end'))]
    swf_file(HERE / 'test.swf', frames, version=8, prefix=defs)


if __name__ == '__main__':
    main()
