#!/usr/bin/env python3
"""Writes four sets of fixtures under regression/ (usage: python3 _lib/enlarged_bitmap.py):

avm{1,2}_enlarged_bitmap_{high,low}      bitmaps enlarged and turned, 800 x 880 (below)
avm{1,2}_morph_bitmap_stroke_{high,low}  320 x 160. Lines painted with the second of three bitmaps. Column 0: a
                                         DefineShape4; 1 to 3: a DefineMorphShape2 at ratio 0 (the same picture),
                                         32768, 65535. Row 0: a closed path; row 1: an open curve.
avm{1,2}_lossless2_rgb15                 200 x 60. One 8 x 4 bitmap in format 4 (15 bits): DefineBitsLossless,
                                         DefineBitsLossless2 with the top bit clear, with it set, set in every other
                                         pixel. The pixels and `transparent` are traced.
avm1_import_bitmaps                      200 x 120. ImportAssets of a clip with a bitmap fill, before the movie
                                         defines its own two bitmaps. Row 0: the movie's own fills and a morph; row 1:
                                         the imported clip.

avm{1,2}_enlarged_bitmap:

The bitmap shows where it was read: red is 0 or 255 by column, green by row, so between two
texels red and green ARE the weights in u and v; blue is noise.
Cells of 80 x 80 px. Columns 0 to 4: turned by 0, 10, 30, 45, 200 degrees, smoothed; 5 to 9: not smoothed.
Rows 0 to 3: a fill (clipped) enlarged 1.5, 2, 3.7, 8 times by its own matrix.
Rows 4 to 7: a Bitmap object, the same (AVM1: attachBitmap), its matrix set by transform.matrix.
Row 8:       a translucent fill at 2.7, smoothed; a repeating one at 3.7, smoothed.
Row 9:       a fill at 1.0, enlarged and turned by its placement: 3.7, smoothed; 1.5, smoothed.
Row 10:      m0, m1 and the middle of both (DefineShape4), and the bitmap morph from m0 to m1 at
             ratio 0, 65535, 32768, 21845; a morph from m0 to m0 at 0, 21845, 32768.
"""
import math
import struct
import sys
import zlib
from pathlib import Path

LIB = Path(__file__).resolve().parent
sys.path.insert(0, str(LIB))
import avm1asm as a1  # noqa: E402
import child_shapes as cs  # noqa: E402
import fill_paints as fp  # noqa: E402
import morph_scan as ms  # noqa: E402

W, H, CELL = 800, 880, 80
ANGLES = (0, 10, 30, 45, 200)
SCALES = (1.5, 2.0, 3.7, 8.0)
SIZES = (32, 24, 12, 6)      # bitmap i + 1, for SCALES[i]
TRANSLUCENT, SMALL = 5, 6    # 16 x 16
M0, M1 = (31.7, 4.1, -3.3, 27.9, 233, 411), (55.3, -9.7, 13.1, 61.9, 407, 177)


def pixels(n, translucent=False):
    seed, out = 12345 + n, b''
    for y in range(n):
        for x in range(n):
            seed = (seed * 1103515245 + 12345) & 0x7FFFFFFF
            a = (255, 200, 90, 160)[(x + 2 * y) % 4] if translucent else 255
            out += bytes([a, a * (x & 1), a * (y & 1), (seed >> 16) % (a + 1)])
    return out


def bitmaps():
    out = b''
    for cid, n in list(enumerate(SIZES, 1)) + [(TRANSLUCENT, 16), (SMALL, 16)]:
        out += cs.tag(36, struct.pack('<HBHH', cid, 5, n, n) + zlib.compress(pixels(n, cid == TRANSLUCENT), 9))
    return out


def turned(scale, angle, size, cx, cy):
    """(a, b, c, d, tx, ty) that puts the middle of a size x size square at (cx, cy); a to d in 16.16."""
    r = math.radians(angle)
    a, b = (round(scale * f(r) * 65536) / 65536 for f in (math.cos, math.sin))
    return a, b, -b, a, cx - (a - b) * size / 2, cy - (b + a) * size / 2


def centre(row, col):
    """The place of a bitmap's middle in its cell, twips: another fraction of a px in every cell."""
    return 800 + (col * 7 + row * 3) % 20, 800 + (col * 3 + row * 11) % 20


def fill(kind, cid, m):
    return fp.bitmap(kind, cid, m[:4] + (round(m[4]), round(m[5])))


def scene():
    out, cid, depth = bitmaps(), 10, 1
    box = [(1, 0, 0, fp.rect(40, 40, 1520, 1520))]

    def put(tag, row, col, m=(1, 0, 0, 1), ratio=None, at=(0, 0)):
        nonlocal out, cid, depth
        out += tag + cs.place(depth, cid, cs.matrix(*m, 1600 * col + at[0], 1600 * row + at[1]), ratio=ratio)
        cid, depth = cid + 1, depth + 1

    for col in range(10):
        angle = ANGLES[col % 5]
        for row, (s, n) in enumerate(zip(SCALES, SIZES)):
            put(fp.shape4(cid, box, [fill(0x41 if col < 5 else 0x43, row + 1,
                                          turned(20 * s, angle, n, *centre(row, col)))]), row, col)
        kind, b, s = (0x41, TRANSLUCENT, 2.7) if col < 5 else (0x40, SMALL, 3.7)
        put(fp.shape4(cid, box, [fill(kind, b, turned(20 * s, angle, 16, *centre(8, col)))]), 8, col)
        i = 2 if col < 5 else 0
        m = turned(SCALES[i], angle, SIZES[i] * 20, *centre(9, col))
        put(fp.shape4(cid, [(1, 0, 0, fp.rect(0, 0, 20 * SIZES[i], 20 * SIZES[i]))],
                      [bitmap20(i + 1)]), 9, col, m[:4], at=(round(m[4]), round(m[5])))
    mid = tuple((a + b) / 2 for a, b in zip(M0, M1))
    for col, m in enumerate((M0, M1, mid)):
        put(fp.shape4(cid, box, [fill(0x41, SMALL, m)]), 10, col)
    end = [(0, 0, 0, box[0][3])]
    for col, (m, ratio) in enumerate([(M1, 0), (M1, 65535), (M1, 32768), (M1, 21845),
                                      (M0, 0), (M0, 21845), (M0, 32768)], 3):
        put(ms.morph(cid, box, end, [bytes([0x41]) + struct.pack('<H', SMALL) + cs.matrix(*M0) + cs.matrix(*m)]),
            10, col, ratio=ratio)
    return out


def bitmap20(cid):
    return fp.bitmap(0x41, cid, (20, 0, 0, 20, 0, 0))


def objects():
    """(bitmap - 1, smoothed, matrix in px)"""
    for col in range(10):
        for row, (s, n) in enumerate(zip(SCALES, SIZES)):
            m = turned(s, ANGLES[col % 5], n, *(v / 20 for v in centre(row + 4, col)))
            yield row, col < 5, m[:4] + (round(20 * m[4]) / 20 + CELL * col, round(20 * m[5]) / 20 + CELL * (row + 4))


def script1():
    code = b''
    bd = a1.get_path('flash', 'display', 'BitmapData')
    for i in range(4):
        code += a1.set_var('src%d' % i, a1.call_method(bd, 'loadBitmap', 'b%d' % (i + 1), discard=False))
    code += (a1.push('m') + a1.push(0) + a1.get_path('flash', 'geom') + a1.push('Matrix') + b'\x53' + a1.SET_VARIABLE)
    for k, (i, smooth, m) in enumerate(objects()):
        clip = 'c%d' % k
        code += a1.call_method(a1.get_var('_root'), 'createEmptyMovieClip', clip, k)
        code += a1.call_method(a1.get_path('_root', clip), 'attachBitmap', a1.get_var('src%d' % i), 1, 'auto', smooth)
        for name, v in zip(('a', 'b', 'c', 'd', 'tx', 'ty'), m):
            code += a1.set_member(a1.get_var('m'), name, float(v))
        code += a1.set_member(a1.get_path('_root', clip, 'transform'), 'matrix', a1.get_var('m'))
    names = b''.join(struct.pack('<H', i + 1) + b'b%d\0' % (i + 1) for i in range(4))
    return cs.tag(56, struct.pack('<H', 4) + names) + cs.tag(12, code + b'\0')


def script2(m, c):
    def new(name, *args):
        c.op('findpropstrict', name)
        for v in args:
            v() if callable(v) else c.push(v)
        c.op('constructprop', name, len(args))
    for i in range(4):
        new('B%d' % (i + 1), 0, 0)
        c.set(1 + i)
    for i, smooth, mat in objects():
        new('flash.display.Bitmap', lambda: c.get(1 + i), 'auto', smooth)
        c.set(9).get(9).op('getproperty', 'transform')
        new('flash.geom.Matrix', *(float(v) for v in mat))
        c.op('setproperty', 'matrix').get(0).get(9).op('callpropvoid', 'addChild', 1)


# ------------------------------------------------- lines of a morph painted with a bitmap
def flat(cid, rgb, n=4):
    return cs.tag(36, struct.pack('<HBHH', cid, 5, n, n) + zlib.compress((b'\xff' + bytes(rgb)) * (n * n), 9))


def strokes():
    out = flat(1, (0, 160, 0)) + ms.bitmap_tag(2) + flat(3, (0, 0, 250))
    a, b = (70, 12, -12, 70, 113, 71), (110, -9, 9, 60, 60, 40)
    ring = (ms.poly((300, 300), (1200, 380), (1100, 1200), (250, 1000)),
            ms.poly((400, 250), (1250, 500), (900, 1250), (350, 1150)))
    curve = ([(250, 1100), (700, 100, 1200, 1100)], [(250, 300), (900, 1500, 1250, 300)])
    cid, depth = 10, 1
    for row, (start, end) in enumerate((ring, curve)):
        w0, w1 = 220, 330
        line = struct.pack('<H', w0) + b'\x08\x00' + fp.bitmap(0x42, 2, a)
        out += fp.shape4(cid, [(0, 0, 1, start)], lines=[line], pad=200)
        both = struct.pack('<HH', w0, w1) + b'\x08\x00' + bytes([0x42]) + struct.pack('<H', 2)
        out += ms.morph(cid + 1, [(0, 0, 1, start)], [(0, 0, 0, end)],
                        lines=[both + cs.matrix(*a) + cs.matrix(*b)], two=True)
        for col, (c, ratio) in enumerate(((cid, None), (cid + 1, 0), (cid + 1, 32768), (cid + 1, 65535))):
            out += cs.place(depth, c, fp.move(1600 * col, 1600 * row), ratio=ratio)
            depth += 1
        cid += 2
    return out


# ------------------------------------------------- 15-bit pixels in DefineBitsLossless2
def rgb15(top):
    """8 x 4: red, green, blue, grey ramps. top(x): bit 15"""
    out = b''
    for y in range(4):
        for x in range(8):
            v = 31 * x // 7
            out += struct.pack('>H', top(x) << 15 | (v << 10, v << 5, v, v << 10 | v << 5 | v)[y])
    return zlib.compress(out, 9)


def rgb15_scene():
    out = b''
    for i, (code, top) in enumerate(((20, lambda x: 0), (36, lambda x: 0), (36, lambda x: 1), (36, lambda x: x & 1))):
        out += cs.tag(code, struct.pack('<HBHH', i + 1, 4, 8, 4) + rgb15(top))
        out += fp.shape4(10 + i, [(1, 0, 0, fp.rect(0, 0, 800, 400))], [fp.bitmap(0x43, i + 1, (100, 0, 0, 100, 0, 0))])
        out += cs.place(i + 1, 10 + i, fp.move(100 + 1000 * i, 100))
    return out


def rgb15_avm1():
    bd = a1.get_path('flash', 'display', 'BitmapData')
    code = b''
    for i in range(4):
        var = 'src%d' % i
        code += a1.set_var(var, a1.call_method(bd, 'loadBitmap', 'b%d' % (i + 1), discard=False))
        code += a1.trace_expr(f'{var} transparent ', a1.get_path(var, 'transparent'))
        for y in range(4):
            bits = [f'{var} {y}:']
            for x in range(8):
                bits += [' ', a1.call_method(a1.get_var(var), 'getPixel32', x, y, discard=False)]
            code += a1.trace_expr(*bits)
    names = b''.join(struct.pack('<H', i + 1) + b'b%d\0' % (i + 1) for i in range(4))
    return cs.tag(56, struct.pack('<H', 4) + names) + cs.tag(12, code + b'\0')


def rgb15_avm2(m, c):
    for i in range(4):
        c.op('findpropstrict', 'B%d' % (i + 1)).push(0).push(0).op('constructprop', 'B%d' % (i + 1), 2).set(1)
        c.trace(f'src{i} transparent', lambda: c.get(1).op('getproperty', 'transparent'))
        for y in range(4):
            def pixel(x):
                c.get(1).push(x).push(y).op('callproperty', 'getPixel32', 2).push(16).op('callproperty', 'toString', 1)
            c.trace(f'src{i} {y}:', *[lambda x=x: pixel(x) for x in range(8)])


# ------------------------------------------------- bitmaps of an imported movie
def import_lib():
    out = flat(1, (0, 200, 200)) + flat(2, (230, 120, 0)) + flat(3, (120, 0, 120))
    for i in range(3):
        out += fp.shape4(4 + i, [(1, 0, 0, fp.rect(0, 0, 500, 700))], [fp.bitmap(0x42, i + 1, (90, 0, 0, 90, 0, 0))])
    clip = b''.join(cs.place(i + 1, 4 + i, fp.move(600 * i, 0)) for i in range(3)) + cs.tag(1, b'') + cs.tag(0, b'')
    out += cs.tag(39, struct.pack('<HH', 7, 1) + clip) + cs.tag(56, struct.pack('<HH', 1, 7) + b'clip\0')
    return fp.movie1(200, 120, out).replace(b'fills are there', b'this is not run')


def import_root():
    out = cs.tag(71, b'lib.swf\0\x01\0' + struct.pack('<HH', 1, 50) + b'clip\0')
    out += ms.bitmap_tag(1) + flat(2, (0, 0, 250))
    box = [(1, 0, 0, fp.rect(0, 0, 900, 900))]
    for i in range(2):
        out += fp.shape4(3 + i, box, [fp.bitmap(0x42, i + 1, (90, 0, 0, 90, 0, 0))])
        out += cs.place(i + 1, 3 + i, fp.move(100 + 1100 * i, 100))
    out += ms.morph(5, box, [(0, 0, 0, box[0][3])], [
        bytes([0x42]) + struct.pack('<H', 1) + cs.matrix(90, 0, 0, 90, 0, 0) + cs.matrix(50, 0, 0, 90, 0, 0)])
    return out + cs.place(3, 5, fp.move(2300, 100), ratio=0) + cs.place(4, 50, fp.move(100, 1300))


def put(name, swf, text=None, file='test.swf'):
    out = LIB.parent / name
    out.mkdir(exist_ok=True)
    (out / file).write_bytes(swf)
    if text is not None:
        (out / 'output.txt').write_text(text)


def small():
    said = 'fills are there\n'
    for q in ('high', 'low'):
        put(f'avm1_morph_bitmap_stroke_{q}', fp.movie1(320, 160, strokes()), said)
        put(f'avm2_morph_bitmap_stroke_{q}', fp.movie2(320, 160, strokes(), q), said)
    put('avm1_lossless2_rgb15', fp.movie1(200, 60, rgb15_scene() + rgb15_avm1()))
    put('avm2_lossless2_rgb15', fp.movie2(200, 60, rgb15_scene(), 'high', rgb15_avm2, fp.bitmap_classes()))
    put('avm1_import_bitmaps', fp.movie1(200, 120, import_root()), said)
    put('avm1_import_bitmaps', import_lib(), file='lib.swf')


def main():
    small()
    for q in ('high', 'low'):
        for vm in (1, 2):
            out = LIB.parent / f'avm{vm}_enlarged_bitmap_{q}'
            out.mkdir(exist_ok=True)
            (out / 'test.swf').write_bytes(
                fp.movie1(W, H, scene() + script1()) if vm == 1 else
                fp.movie2(W, H, scene(), q, script2, fp.bitmap_classes()))
            (out / 'output.txt').write_text('fills are there\n')


if __name__ == '__main__':
    main()
