#!/usr/bin/env python3
"""avm2_bitmap_keep: does a shrunk Bitmap show its BitmapData's new pixels after every kind of write?

24 Bitmaps of 64 x 64 at scale .25 (so mip levels are read), 20 px apart, 6 per row, all flat
colours. The renderer keeps the uploaded levels of such a bitmap until its pixels change
(render_webgpu.c, "Kept layers"). On enterFrame 3 each cell is written by its own BitmapData method;
on enterFrame 5 the odd cells below 18 get a yellow right half with fillRect. See CELLS.

output.expected.png is computed here from the colours the calls ask for: NOT a Flash capture.
Usage: create_test_swf.py   (writes test.swf and output.expected.png). No mxmlc: the ABC helpers come
from ../avm2_edittext_selection_cxform/create_test_swf.py."""
import importlib.util, os, struct
HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location('sel', os.path.join(HERE, '..', 'avm2_edittext_selection_cxform', 'create_test_swf.py'))
A = importlib.util.module_from_spec(spec); spec.loader.exec_module(A)
A.NS[:] = ['', 'flash.display', 'flash.geom', 'flash.events', 'flash.filters', 'flash.utils', '__AS3__.vec']
u30, Code = A.u30, A.Code
RED, GREEN, BLUE, YELLOW, CYAN = 0xFF0000, 0x00FF00, 0x0000FF, 0xFFFF00, 0x00FFFF
THIS, E, ROOT, SRC, RECT, PT, BD, TMP = 0, 1, 2, 3, 4, 5, 6, 7

def color(c, v, alpha=True): c.push((v | 0xFF000000) - (1 << 32) if alpha else v)
def src3(c, n, *more):                                  # bd.n(src, rect, pt, more...)
    c.get(BD); c.get(SRC); c.get(RECT); c.get(PT)
    for m in more: c.op(0x20) if m is None else c.push(m)
    c.callv(n, 3 + len(more))
def fill(c, x, w, col):
    c.get(BD); c.new('Rectangle', [x, 0, w, 64]); color(c, col); c.callv('fillRect', 2)
def set_pixel(c, n, col, alpha):
    for y in range(4):
        for x in range(4): c.get(BD); c.push(x); c.push(y); color(c, col, alpha); c.callv(n, 3)
def color_transform(c):
    c.get(BD); c.get(RECT); c.new('ColorTransform', [0, 0, 0, 1, 10, 20, 30, 0]); c.callv('colorTransform', 2)
def apply_filter(c):
    c.get(BD); c.get(SRC); c.get(RECT); c.get(PT); c.new('ColorMatrixFilter', []); c.callv('applyFilter', 4)
def set_vector(c):
    c.get(BD); c.get(RECT); c.get(SRC); c.get(RECT); c.mn(0x46, 'getVector', 1); c.callv('setVector', 2)
def set_pixels(c):
    c.get(SRC); c.get(RECT); c.mn(0x46, 'getPixels', 1); c.set(TMP)
    c.get(TMP); c.push(0); c.setp('position')
    c.get(BD); c.get(RECT); c.get(TMP); c.callv('setPixels', 2)
def locked(c): c.get(BD); c.callv('lock', 0); fill(c, 0, 64, GREEN); c.get(BD); c.callv('unlock', 0)
def show(c, i, f):
    c.get(ROOT); c.push(i); c.mn(0x46, 'getChildAt', 1); f(); c.setp('bitmapData')
def renew(c, i):
    c.get(BD); c.callv('dispose', 0)
    show(c, i, lambda: c.new('BitmapData', [64, 64, False, CYAN]))
def call(n, *a):
    def f(c):
        c.get(BD)
        for v in a: color(c, v[0]) if isinstance(v, tuple) else c.push(v)
        c.callv(n, len(a))
    return f
def draw(c): c.get(BD); c.get(SRC); c.callv('draw', 1)
# (writer(c), (left, right) colour before, after)
R, G = (RED, RED), (GREEN, GREEN)
CELLS = [
    ('setPixel', lambda c: set_pixel(c, 'setPixel', GREEN, False), R, 'corner'),
    ('setPixel32', lambda c: set_pixel(c, 'setPixel32', GREEN, True), R, 'corner'),
    ('fillRect', lambda c: fill(c, 0, 32, GREEN), R, (GREEN, RED)),
    ('copyPixels', lambda c: src3(c, 'copyPixels'), R, G),
    ('draw', draw, R, G),
    ('noise', call('noise', 1, 100, 100, 7, False), R, (0x646464, 0x646464)),
    ('floodFill', call('floodFill', 0, 0, (GREEN,)), R, G),
    ('scroll', call('scroll', 32, 0), (BLUE, RED), (BLUE, BLUE)),
    ('threshold', lambda c: src3(c, 'threshold', '==', GREEN - 0x1000000, BLUE - 0x1000000, -1, False), R, (BLUE, BLUE)),
    ('colorTransform', color_transform, R, (0x0A141E, 0x0A141E)),
    ('copyChannel', lambda c: src3(c, 'copyChannel', 2, 4), R, (0xFF00FF, 0xFF00FF)),
    ('merge', lambda c: src3(c, 'merge', 256, 256, 256, 256), R, G),
    ('paletteMap', lambda c: src3(c, 'paletteMap', None, None, None, None), R, G),
    ('pixelDissolve', lambda c: src3(c, 'pixelDissolve', 0, 4096, 0), R, G),
    ('applyFilter', apply_filter, R, G),
    ('setVector', set_vector, R, G),
    ('setPixels', set_pixels, R, G),
    ('lock, unlock', locked, R, G),
    ('nothing', None, (BLUE, RED), (BLUE, RED)),
    ('another BitmapData', lambda c: show(c, 19, lambda: c.get(SRC)), R, G),
    ('dispose', call('dispose'), R, None),
    ('dispose, then a new one', lambda c: renew(c, 21), R, (CYAN, CYAN)),
    ('shows cell 18 again', None, 18, (BLUE, RED)),
    ('nothing', None, R, R),
]

def iinit(abc):
    c = Code(abc); c.op(0xd0, 0x30, 0xd0, 0x49, 0x00)
    for i, (_, _, before, _) in enumerate(CELLS):
        if before == 18:
            c.op(0xd0); c.push(18); c.mn(0x46, 'getChildAt', 1); c.getp('bitmapData'); c.set(1)
        else:
            c.new('BitmapData', [64, 64, True, before[0] - 0x1000000]); c.set(1)
            c.get(1); c.new('Rectangle', [32, 0, 32, 64]); color(c, before[1]); c.callv('fillRect', 2)
        c.mn(0x5d, 'Bitmap'); c.get(1); c.mn(0x4a, 'Bitmap', 1); c.set(2)
        for p, v in (('scaleX', .25), ('scaleY', .25), ('x', 2 + i % 6 * 20), ('y', 2 + i // 6 * 20)):
            c.get(2)
            if v == .25: c.push(1); c.push(4); c.op(0xa3)
            else: c.push(v)
            c.setp(p)
        c.op(0xd0); c.get(2); c.callv('addChild', 1)
    c.op(0xd0); c.push('enterFrame'); c.op(0x40); c.b += u30(3); c.callv('addEventListener', 2)
    c.op(0x47); return bytes(c.b)

def handler(abc):
    c = Code(abc)
    c.get(E); c.getp('currentTarget'); c.set(ROOT)
    c.get(ROOT); c.get(ROOT); c.getp('tabIndex'); c.push(1); c.op(0xa0); c.setp('tabIndex')   # -1, 0, 1, ...
    c.new('BitmapData', [64, 64, True, GREEN - 0x1000000]); c.set(SRC)
    c.new('Rectangle', [0, 0, 64, 64]); c.set(RECT)
    c.new('Point', [0, 0]); c.set(PT)
    c.op(0x20, 0x82); c.set(TMP)
    def pick(i): c.get(ROOT); c.push(i); c.mn(0x46, 'getChildAt', 1); c.getp('bitmapData'); c.set(BD)
    c.op(0x20, 0x82); c.set(BD)
    c.get(ROOT); c.getp('tabIndex'); c.push(2); j = c.jump_fwd(0x14)      # ifne
    for i, (_, f, _, _) in enumerate(CELLS):
        if f: pick(i); f(c)
    c.mn(0x5d, 'trace'); c.push('written'); c.callv('trace', 1)
    c.land(j)
    c.get(ROOT); c.getp('tabIndex'); c.push(4); j = c.jump_fwd(0x14)
    for i in range(1, 18, 2): pick(i); fill(c, 32, 32, YELLOW)
    c.mn(0x5d, 'trace'); c.push('written again'); c.callv('trace', 1)
    c.land(j)
    c.op(0x47); return bytes(c.b)

A.iinit, A.handler = iinit, handler
def expected(path):
    from PIL import Image
    im = Image.new('RGB', (124, 84), (255, 255, 255))
    rgb = lambda v: (v >> 16, v >> 8 & 255, v & 255)
    for i, (_, _, before, after) in enumerate(CELLS):
        x, y = 2 + i % 6 * 20, 2 + i // 6 * 20
        if after is None: continue
        l, r = before if after == 'corner' else after
        if i < 18 and i % 2: r = YELLOW
        im.paste(rgb(l), (x, y, x + 8, y + 16)); im.paste(rgb(r), (x + 8, y, x + 16, y + 16))
        if after == 'corner': im.putpixel((x, y), rgb(GREEN))
    im.save(path)

if __name__ == '__main__':
    # Room for the longer methods.
    src = A.build_abc
    import re, inspect, types
    code = inspect.getsource(src).replace('(2, 4, 1, 8, 9), (3, 10, 7, 9, 10)', '(2, 8, 3, 8, 9), (3, 12, 8, 9, 10)')
    exec(code, A.__dict__)
    w, h = 124 * 20, 84 * 20
    bits = ''.join(format(v, '013b') for v in (0, w, 0, h)); bits = '01101' + bits; bits += '0' * (-len(bits) % 8)
    body = int(bits, 2).to_bytes(len(bits) // 8, 'big') + struct.pack('<HH', 30 << 8, 1)
    body += A.tag(69, struct.pack('<I', 0x08)) + A.tag(9, b'\xff\xff\xff')
    body += A.tag(82, struct.pack('<I', 1) + b'keep\x00' + A.build_abc())
    body += A.tag(76, struct.pack('<HH', 1, 0) + b'Test\x00') + A.tag(1, b'') + A.tag(0, b'')
    open(os.path.join(HERE, 'test.swf'), 'wb').write(b'FWS' + bytes([11]) + struct.pack('<I', 8 + len(body)) + body)
    expected(os.path.join(HERE, 'output.expected.png'))
