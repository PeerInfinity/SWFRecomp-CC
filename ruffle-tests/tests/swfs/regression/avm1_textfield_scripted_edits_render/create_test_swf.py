#!/usr/bin/env python3
"""avm1_textfield_scripted_edits_render: setTextFormat, replaceText and replaceSel must change what is DRAWN.

Until s31 the browser build skipped all three methods, so a script saw the old text and the old format was drawn.
One DefineFont2 glyph "I" (a square, advance 800/1024) keeps the picture free of host fonts. One row per case:
  a  untouched reference
  b  setTextFormat(fmt): whole field red and larger
  c  setTextFormat(1, 3, fmt): characters 1-2 blue
  d  the same range on an html field
  e  replaceText(1, 2, "III"): two characters longer
  f  replaceSel("III") over the selection 1-3 of a focused input field
  g  setTextFormat(3, fmt): one character green
Usage: create_test_swf.py <out.swf> [swf version, default 8]
"""
import os
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import avm1asm as A  # noqa


def font2(fid, name):
    # square glyph, 100..400 x -700..0
    bits = '0001' '0000' '0' '0' '0' '1' '0' '1'
    nb = 11
    f = lambda v, n: format(v & ((1 << n) - 1), '0%db' % n)
    bits += f(nb, 5) + f(100, nb) + f(-700, nb) + '1'
    for dx, dy in ((300, 0), (0, 700), (-300, 0), (0, -700)):
        bits += '11' + f(nb - 2, 4) + '0' + ('0' + f(dx, nb) if dx else '1' + f(dy, nb))
    bits += '000000'
    bits += '0' * (-len(bits) % 8)
    glyph = int(bits, 2).to_bytes(len(bits) // 8, 'big')
    b = struct.pack('<HBBB', fid, 0x80, 1, len(name)) + name.encode()
    b += struct.pack('<HHH', 1, 4, 4 + len(glyph)) + glyph + b'I'
    b += struct.pack('<HHhh', 800, 200, 0, 800) + A.rect(100, 400, -700, 0) + struct.pack('<H', 0)
    return A.tag(48, b)


def setm(t, k, v): return A.get(t) + A.push(k, v) + A.SETMEM


def fmt(**kw):
    """new TextFormat() with the given properties, left on the stack."""
    c = A.push(0, 'TextFormat') + A.NEWOBJ
    for k, v in kw.items():
        c += A.op(0x4c) + A.push(k, v) + A.SETMEM
    return c


def with_fmt(t, meth, f, *pre):
    return f + (A.push(*reversed(pre)) if pre else b'') + A.push(len(pre) + 1) + A.get(t) + A.push(meth) + A.CALLM + A.POP


def call(t, meth, *args):
    return (A.push(*reversed(args)) if args else b'') + A.push(len(args)) + A.get(t) + A.push(meth) + A.CALLM + A.POP


y = [-22]


def field(n):
    y[0] += 28
    return (A.push(26, 180, y[0], 10, y[0], n, 6) + A.get('_root') + A.push('createTextField') + A.CALLM + A.POP
            + setm(n, 'embedFonts', True))


def plain(n):
    return field(n) + with_fmt(n, 'setNewTextFormat', fmt(font='Reg', size=20)) + setm(n, 'text', 'IIIII')


def html(n):
    return field(n) + setm(n, 'html', True) + setm(n, 'htmlText', '<font face="Reg" size="20">IIIII</font>')


def show(n):
    return (A.trace_concat(n + ' text: ', A.get(n + '.text')) + A.trace_concat(n + ' length: ', A.get(n + '.length'))
            + A.trace_concat(n + ' textWidth: ', A.get(n + '.textWidth')))


sc = (plain('a') + show('a')
      + plain('b') + with_fmt('b', 'setTextFormat', fmt(color=0xFF0000, size=24)) + show('b')
      + plain('c') + with_fmt('c', 'setTextFormat', fmt(color=0x0000FF), 1, 3) + show('c')
      + html('d') + with_fmt('d', 'setTextFormat', fmt(color=0x0000FF), 1, 3) + show('d')
      + plain('e') + call('e', 'replaceText', 1, 2, 'III') + show('e')
      + plain('f') + setm('f', 'type', 'input') + call('Selection', 'setFocus', 'f')
      + call('Selection', 'setSelection', 1, 3) + call('f', 'replaceSel', 'III') + show('f')
      + call('Selection', 'setFocus', A.NULL)
      + plain('g') + with_fmt('g', 'setTextFormat', fmt(color=0x00AA00), 3) + show('g'))
fr = A.doaction(sc)
open(sys.argv[1], 'wb').write(A.swf(int(sys.argv[2]) if len(sys.argv) > 2 else 8, font2(1, 'Reg'), [fr], 200, 210))
