#!/usr/bin/env python3
"""avm1_bitmap_keep: does a shrunk attachBitmap show its BitmapData's new pixels after every kind of write?

The AVM1 half of ../avm2_bitmap_keep (read its docstring). 18 clips, each with its own 64 x 64
BitmapData at 25 %, 20 px apart, 6 per row, flat colours. Frame 1 makes them, frame 3 writes each by
its own method, frame 5 gives the odd cells below 16 a yellow right half, frame 7 stops.

output.expected.png is computed here from the colours the calls ask for: NOT a Flash capture.
Usage: create_test_swf.py   (writes test.swf and output.expected.png)"""
import pathlib, sys
HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import *
NEW_METHOD = bytes([0x53])
RED, GREEN, BLUE, YELLOW = 0xFF0000, 0x00FF00, 0x0000FF, 0xFFFF00
class V(str): pass                                      # a variable's value

def val(v):
    if isinstance(v, V): return push(str(v)) + GET_VARIABLE
    return push(v)
def args(a): return b''.join(val(v) for v in reversed(a)) + push(len(a))
def path(p):
    n = p.split('.'); o = push(n[0]) + GET_VARIABLE
    for m in n[1:]: o += push(m) + GET_MEMBER
    return o
def new(var, cls, *a):
    pkg, name = cls.rsplit('.', 1)
    return push(var) + args(a) + path(pkg) + push(name) + NEW_METHOD + SET_VARIABLE
def call(obj, m, *a): return args(a) + path(obj) + push(m) + CALL_METHOD + POP
def put(obj, m, v): return path(obj) + push(m) + val(v) + SET_MEMBER
def argb(v): return (v | 0xFF000000) - (1 << 32)
def fill(b, x, w, col): return new('r', 'flash.geom.Rectangle', x, 0, w, 64) + call(b, 'fillRect', V('r'), argb(col))
def src3(n, *more): return lambda b: call(b, n, V('src'), V('all'), V('pt'), *more)
def corner(n, col): return lambda b: b''.join(call(b, n, x, y, col) for y in range(4) for x in range(4))
IDENTITY = push('m') + push(*[1 if k % 6 == 0 else 0 for k in reversed(range(20))], 20) + bytes([0x42]) + SET_VARIABLE \
    + new('f', 'flash.filters.ColorMatrixFilter', V('m'))
R, G = (RED, RED), (GREEN, GREEN)
CELLS = [
    ('setPixel', corner('setPixel', GREEN), R, 'corner'),
    ('setPixel32', corner('setPixel32', argb(GREEN)), R, 'corner'),
    ('fillRect', lambda b: fill(b, 0, 32, GREEN), R, (GREEN, RED)),
    ('copyPixels', src3('copyPixels'), R, G),
    ('draw', lambda b: call(b, 'draw', V('src')), R, G),
    ('noise', lambda b: call(b, 'noise', 1, 100, 100, 7, False), R, (0x646464, 0x646464)),
    ('floodFill', lambda b: call(b, 'floodFill', 0, 0, argb(GREEN)), R, G),
    ('scroll', lambda b: call(b, 'scroll', 32, 0), (BLUE, RED), (BLUE, BLUE)),
    ('threshold', src3('threshold', '==', argb(GREEN), argb(BLUE), -1, False), R, (BLUE, BLUE)),
    ('colorTransform', lambda b: new('ct', 'flash.geom.ColorTransform', 0, 0, 0, 1, 10, 20, 30, 0)
        + call(b, 'colorTransform', V('all'), V('ct')), R, (0x0A141E, 0x0A141E)),
    ('copyChannel', src3('copyChannel', 2, 4), R, (0xFF00FF, 0xFF00FF)),
    ('merge', src3('merge', 256, 256, 256, 256), R, G),
    ('paletteMap', src3('paletteMap', None, None, None, None), R, G),
    ('pixelDissolve', src3('pixelDissolve', 0, 4096, 0), R, G),
    ('applyFilter', lambda b: IDENTITY + call(b, 'applyFilter', V('src'), V('all'), V('pt'), V('f')), R, G),
    ('nothing', None, (BLUE, RED), (BLUE, RED)),
    ('attachBitmap again', lambda b: call('_root.c16', 'attachBitmap', V('src'), 1), R, G),
    ('dispose', lambda b: call(b, 'dispose'), R, None),
]

def frames():
    f1 = new('pt', 'flash.geom.Point', 0, 0) + new('all', 'flash.geom.Rectangle', 0, 0, 64, 64)
    f1 += new('src', 'flash.display.BitmapData', 64, 64, True, argb(GREEN))
    for i, (_, _, before, _) in enumerate(CELLS):
        b, c = 'b%d' % i, 'c%d' % i
        f1 += new(b, 'flash.display.BitmapData', 64, 64, True, argb(before[0])) + fill(b, 32, 32, before[1])
        f1 += call('_root', 'createEmptyMovieClip', c, i + 1) + call('_root.' + c, 'attachBitmap', V(b), 1)
        for p, v in (('_x', 2 + i % 6 * 20), ('_y', 2 + i // 6 * 20), ('_xscale', 25), ('_yscale', 25)): f1 += put('_root.' + c, p, v)
    f3 = b''.join(f('b%d' % i) for i, (_, f, _, _) in enumerate(CELLS) if f) + push('written') + TRACE
    f5 = b''.join(fill('b%d' % i, 32, 32, YELLOW) for i in range(1, 16, 2)) + push('written again') + TRACE
    return [do_action(f1), b'', do_action(f3), b'', do_action(f5), b'', do_action(STOP)]

def expected():
    from PIL import Image
    im = Image.new('RGB', (124, 64), (255, 255, 255))
    rgb = lambda v: (v >> 16, v >> 8 & 255, v & 255)
    for i, (_, _, before, after) in enumerate(CELLS):
        x, y = 2 + i % 6 * 20, 2 + i // 6 * 20
        if after is None: continue
        l, r = before if after == 'corner' else after
        if i < 16 and i % 2: r = YELLOW
        im.paste(rgb(l), (x, y, x + 8, y + 16)); im.paste(rgb(r), (x + 8, y, x + 16, y + 16))
        if after == 'corner': im.putpixel((x, y), rgb(GREEN))
    im.save(HERE / 'output.expected.png')

swf_file(HERE / 'test.swf', frames(), version=8, w=124, h=64)
expected()
