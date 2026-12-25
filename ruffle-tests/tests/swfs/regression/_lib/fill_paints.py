#!/usr/bin/env python3
"""Writes regression/avm{1,2}_{gradient_after_bitmap,translucent_bitmap,child_bitmap_fill,
morph_gradient_spread,invisible_paint}_{high,low} and avm{1,2}_bitmap_above_alpha.

usage: python3 _lib/fill_paints.py                       writes the fixtures
       python3 _lib/fill_paints.py --same KIND PNG...     compares the parts of pictures that must be equal

gradient_after_bitmap   360 x 240. Row 1: a linear, a radial, a line and a morph gradient, defined
                        before every bitmap fill. Row 2: bitmap fills, a morph with one, a shape
                        with a bitmap and a gradient, a gradient drawn by script. Row 3: row 1
                        again, defined after the bitmap fills: equal to row 1 by pixel.
translucent_bitmap      300 x 270. Four bitmaps of 8 x 5 px at scale 8: DefineBitsLossless2 formats 5
                        and 3, DefineBitsJPEG3, a PNG in DefineBitsJPEG2. Columns: alpha 0, 1, 16, 51,
                        90, 128, 200, 255. The colours are stored multiplied by alpha; in the last
                        row red is stored above alpha: bitmap_above_alpha, the same scene, traces
                        its pixels. Rows: the fill on white; on blue; smoothed; as Bitmap
                        (attachBitmap); through draw(); through copyPixels with mergeAlpha.
child_bitmap_fill       400 x 200. Left half: bitmap fills of the parent (repeated, clipped, smoothed,
                        translucent, morph, a gradient beside them); right half: the same in a loaded
                        movie. The halves are equal by pixel.
morph_gradient_spread   480 x 400. DefineMorphShape2 gradients. Rows: pad, reflect, repeat, then the same
                        in linear RGB; the last row is reflect + linear RGB in DefineMorphShape.
                        Columns, for linear, radial and focal: the static gradient of a DefineShape4,
                        the morph at ratio 0 (the same picture), the morph at ratio 1/2.
invisible_paint         300 x 70, blue ground. Four squares that must not show: a yellow fill at alpha 0,
                        a gradient at alpha 0, the bitmap of translucent_bitmap and a yellow fill placed
                        at alpha 0. The fifth, green, shows.
"""
import base64
import struct
import sys
import zlib
from pathlib import Path

LIB = Path(__file__).resolve().parent
sys.path.insert(0, str(LIB))
import abcasm  # noqa: E402
import avm1asm as a1  # noqa: E402
import child_shapes as cs  # noqa: E402
import morph_scan as ms  # noqa: E402

DIR = LIB.parent
WHITE, BLUE = (255, 255, 255, 255), (20, 40, 160, 255)
# 8 x 5 px, all (200, 100, 40)
JPEG = base64.b64decode('/9j/4AAQSkZJRgABAQAAAQABAAD/2wBDAAEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEB'
                        'AQEBAQEBAQEBAQEBAQEBAQH/2wBDAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEBAQEB'
                        'AQEBAQEBAQEBAQEBAQH/wAARCAAFAAgDAREAAhEBAxEB/8QAFAABAAAAAAAAAAAAAAAAAAAABv/EABQQAQAAAAAAAAAAAAAA'
                        'AAAAAAD/xAAUAQEAAAAAAAAAAAAAAAAAAAAJ/8QAFBEBAAAAAAAAAAAAAAAAAAAAAP/aAAwDAQACEQMRAD8ALiHNw//Z')
ALPHAS = (0, 1, 16, 51, 90, 128, 200, 255)


def rect(x, y, w, h):
    return ms.poly((x, y), (x + w, y), (x + w, y + h), (x, y + h))


def shape4(cid, paths, fills=(), lines=(), pad=0):
    """DefineShape4; paths as in morph_scan.records; lines: LINESTYLE2 records."""
    box = [(0, 0, p[3]) for p in paths]
    d = struct.pack('<H', cid) + cs.bounds(box, pad) + cs.bounds(box) + b'\x01'
    d += bytes([len(fills)]) + b''.join(fills) + bytes([len(lines)]) + b''.join(lines)
    return cs.tag(83, d + ms.records(paths))


def ramp(kind, m, stops, focal=None, bits=0):
    d = bytes([kind]) + cs.matrix(*m) + bytes([bits | len(stops)])
    for r, c in stops:
        d += bytes([r]) + bytes(c)
    return d + (struct.pack('<h', focal) if focal is not None else b'')


def morph_ramp(kind, m0, m1, stops0, stops1, focal=None, bits=0):
    d = bytes([kind]) + cs.matrix(*m0) + cs.matrix(*m1) + bytes([bits | len(stops0)])
    for (r0, c0), (r1, c1) in zip(stops0, stops1):
        d += bytes([r0]) + bytes(c0) + bytes([r1]) + bytes(c1)
    return d + (struct.pack('<hh', *focal) if focal else b'')


def bitmap(kind, cid, m):
    return bytes([kind]) + struct.pack('<H', cid) + cs.matrix(*m)


def move(x, y):
    return cs.matrix(1, 0, 0, 1, x, y)


# ------------------------------------------------- 1: a gradient defined after a bitmap fill
RED_BLUE = [(0, (250, 20, 0, 255)), (120, (255, 230, 0, 255)), (255, (0, 40, 200, 255))]
GREEN = [(0, (255, 255, 255, 255)), (255, (0, 110, 50, 255))]


def four_gradients(cid):
    box = [(1, 0, 0, rect(0, 0, 1200, 1200))]
    out = shape4(cid, box, [ramp(0x10, (.03, .012, -.012, .03, 600, 600), RED_BLUE)])
    out += shape4(cid + 1, box, [ramp(0x12, (.034, 0, 0, .025, 500, 640), GREEN)])
    # LINESTYLE2: HasFill, round joins and caps
    line = struct.pack('<H', 300) + b'\x08\x00' + ramp(0x10, (.035, 0, 0, .035, 600, 600), RED_BLUE)
    out += shape4(cid + 2, [(0, 0, 1, [(200, 1000), (600, 200), (1000, 1000)])], lines=[line], pad=200)
    out += ms.morph(cid + 3, box, [(0, 0, 0, box[0][3])], [morph_ramp(
        0x10, (.03, 0, 0, .03, 600, 600), (.02, .02, -.02, .02, 600, 600), RED_BLUE, RED_BLUE)])
    return out


def gradient_after_bitmap():
    out = four_gradients(1) + ms.bitmap_tag(9)
    box = [(1, 0, 0, rect(0, 0, 1200, 1200))]
    out += shape4(10, box, [bitmap(0x42, 9, (60, 0, 0, 60, 100, 40))])
    out += ms.morph(11, box, [(0, 0, 0, box[0][3])], [
        bytes([0x42]) + struct.pack('<H', 9) + cs.matrix(50, 9, -9, 50, 70, 0) + cs.matrix(90, 0, 0, 90, 0, 0)])
    out += shape4(12, [(1, 0, 0, rect(0, 0, 1200, 600)), (2, 0, 0, rect(0, 600, 1200, 600))],
                  [bitmap(0x43, 9, (90, 0, 0, 50, 60, 40)), ramp(0x10, (.036, 0, 0, .036, 600, 0), RED_BLUE)])
    out += four_gradients(20)
    for d, (cid, x, y) in enumerate([(i + 1, 300 + 1500 * i, 200) for i in range(4)]
                                    + [(10 + i, 300 + 1500 * i, 1800) for i in range(3)]
                                    + [(20 + i, 300 + 1500 * i, 3400) for i in range(4)]):
        morph = cid in (4, 11, 23)
        out += cs.place(d + 1, cid, move(x, y), ratio=21845 if morph else None)
    return out


def matrix_box_avm1():
    return a1.push('matrixType', 'box', 'x', 240, 'y', 0, 'w', 60, 'h', 60, 'r', 0, 6) + b'\x43'


def array(*v):
    return a1.push(*reversed(v), len(v)) + b'\x42'


def gradient_script_avm1():
    root = a1.get_var('_root')
    clip = a1.get_path('_root', 'g')
    code = a1.call_method(root, 'createEmptyMovieClip', 'g', 50)
    code += a1.call_method(clip, 'beginGradientFill', 'linear', array(0xFA1400, 0x0028C8), array(100, 100),
                           array(0, 255), matrix_box_avm1())
    code += a1.set_member(clip, '_y', 90)
    code += a1.call_method(clip, 'moveTo', 240, 0)
    for x, y in ((300, 0), (300, 60), (240, 60), (240, 0)):
        code += a1.call_method(clip, 'lineTo', x, y)
    return code + a1.call_method(clip, 'endFill')


def gradient_script_avm2(m, c):
    """A child Shape, so that the timeline of the root stays as it is."""
    def new(name, *args):
        c.op('findpropstrict', name)
        for v in args:
            c.push(v)
        c.op('constructprop', name, len(args))
    new('flash.geom.Matrix')
    c.set(1).get(1)
    for v in (60, 60, 0, 240, 90):
        c.push(v)
    c.op('callpropvoid', 'createGradientBox', 5)
    new('flash.display.Shape')
    c.set(2).get(2).op('getproperty', 'graphics').push('linear')
    for arr in ((0xFA1400, 0x0028C8), (1, 1), (0, 255)):
        for v in arr:
            c.push(v)
        c.op('newarray', len(arr))
    c.get(1).op('callpropvoid', 'beginGradientFill', 5)
    c.get(2).op('getproperty', 'graphics')
    for v in (240, 90, 60, 60):
        c.push(v)
    c.op('callpropvoid', 'drawRect', 4)
    c.get(0).get(2).op('callpropvoid', 'addChild', 1)


# ------------------------------------------------- 2: translucent bitmaps
def levels():
    """40 pixels (r, g, b, a), colours stored multiplied by alpha."""
    out = [(a, 0, 0, a) for a in ALPHAS]
    out += [(a // 2, a, a // 3, a) for a in ALPHAS]
    out += [(a, a, a, a) for a in ALPHAS]
    out += [(a // 5, a // 7, a, a) for a in ALPHAS]
    return out + [(min(255, a + 60), a, 0, a) for a in ALPHAS]


def png():
    def chunk(k, d):
        return struct.pack('>I', len(d)) + k + d + struct.pack('>I', zlib.crc32(k + d))
    rows = b''
    for y in range(5):
        rows += b'\0' + b''.join(bytes([200, 100 + 30 * y, 40, a]) for a in ALPHAS)
    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', 8, 5, 8, 6, 0, 0, 0))
            + chunk(b'IDAT', zlib.compress(rows, 9)) + chunk(b'IEND', b''))


def translucent_bitmaps():
    px = levels()
    argb = b''.join(bytes([a, r, g, b]) for r, g, b, a in px)
    out = cs.tag(36, struct.pack('<HBHH', 1, 5, 8, 5) + zlib.compress(argb, 9))
    table = b''.join(map(bytes, px))
    out += cs.tag(36, struct.pack('<HBHHB', 2, 3, 8, 5, 39) + zlib.compress(table + bytes(range(40)), 9))
    out += cs.tag(35, struct.pack('<HI', 3, len(JPEG)) + JPEG + zlib.compress(bytes(ALPHAS) * 5, 9))
    return out + cs.tag(21, struct.pack('<H', 4) + png())


def translucent_bitmap():
    out = translucent_bitmaps()
    # A blue ground under every row but the first.
    out += shape4(10, [(1, 0, 0, rect(0, 900, 6000, 4500))], [b'\0' + bytes(BLUE)])
    out += cs.place(1, 10, move(0, 0))
    d = 2
    for i in range(4):
        box = [(1, 0, 0, rect(0, 0, 1280, 800))]
        out += shape4(11 + 2 * i, box, [bitmap(0x43, i + 1, (160, 0, 0, 160, 0, 0))])
        out += shape4(12 + 2 * i, box, [bitmap(0x41, i + 1, (160, 0, 0, 160, 0, 0))])
        for cid, y in ((11 + 2 * i, 50), (11 + 2 * i, 950), (12 + 2 * i, 1850)):
            out += cs.place(d, cid, move(100 + 1450 * i, y))
            d += 1
    return out


def translucent_avm1(traced=range(4)):
    """Rows 4 to 6 and the pixels, by script."""
    names = b''.join(struct.pack('<H', i + 1) + b'b%d\0' % (i + 1) for i in range(4))
    code = b''
    bd = a1.get_path('flash', 'display', 'BitmapData')

    def new(var, *args):
        return (a1.push(var) + a1.push(*reversed(args), len(args)) + a1.get_path('flash', 'display')
                + a1.push('BitmapData') + b'\x53' + a1.SET_VARIABLE)

    def point(var):
        return (a1.push(var, 0, 0, 2) + a1.get_path('flash', 'geom') + a1.push('Point') + b'\x53' + a1.SET_VARIABLE)

    def show(i, row, var):
        clip = 'c%d%d' % (row, i)
        c = a1.call_method(a1.get_var('_root'), 'createEmptyMovieClip', clip, 10 * row + i)
        c += a1.call_method(a1.get_path('_root', clip), 'attachBitmap', a1.get_var(var), 1)
        for k, v in (('_x', 5 + 72 * i), ('_y', 47 + 45 * row), ('_xscale', 800), ('_yscale', 800)):
            c += a1.set_member(a1.get_path('_root', clip), k, float(v) + .5 if k == '_y' else v)
        return c
    code += point('at')
    for i in range(4):
        src = 'src%d' % i
        code += a1.set_var(src, a1.call_method(bd, 'loadBitmap', 'b%d' % (i + 1), discard=False))
        code += show(i, 2, src)
        code += new('drawn%d' % i, 8, 5, True, 0)
        code += a1.call_method(a1.get_var('drawn%d' % i), 'draw', a1.get_var(src))
        code += show(i, 3, 'drawn%d' % i)
        code += new('merged%d' % i, 8, 5, True, -0xEBD760)   # 0xFF1428A0
        code += a1.call_method(a1.get_var('merged%d' % i), 'copyPixels', a1.get_var(src),
                               a1.get_path(src, 'rectangle'), a1.get_var('at'), None, None, True)
        code += show(i, 4, 'merged%d' % i)
        for var in (src, 'drawn%d' % i, 'merged%d' % i):
            for y in traced:
                bits = [f'{var} {y}:']
                for x in range(8):
                    bits += [' ', a1.call_method(a1.get_var(var), 'getPixel32', x, y, discard=False)]
                code += a1.trace_expr(*bits)
    return cs.tag(56, struct.pack('<H', 4) + names) + cs.tag(12, code + a1.STOP + b'\0')


def translucent_avm2(m, c, traced=range(4)):
    def new(name, *args):
        c.op('findpropstrict', name)
        for v in args:
            v() if callable(v) else c.push(v)
        c.op('constructprop', name, len(args))

    def show(i, row, reg):
        new('flash.display.Bitmap', lambda: c.get(reg))
        c.set(9)
        for k, v in (('x', 5 + 72 * i), ('y', 47.5 + 45 * row), ('scaleX', 8), ('scaleY', 8)):
            c.get(9).push(v).op('setproperty', k)
        c.get(0).get(9).op('callpropvoid', 'addChild', 1)
    for i in range(4):
        new('B%d' % (i + 1), 0, 0)
        c.set(1)
        show(i, 2, 1)
        new('flash.display.BitmapData', 8, 5, True, 0)
        c.set(2).get(2).get(1).op('callpropvoid', 'draw', 1)
        show(i, 3, 2)
        new('flash.display.BitmapData', 8, 5, True, 0xFF1428A0)
        c.set(3).get(3).get(1).get(1).op('getproperty', 'rect')
        new('flash.geom.Point', 0, 0)
        c.push(None).push(None).push(True).op('callpropvoid', 'copyPixels', 6)
        show(i, 4, 3)
        for reg, var in ((1, 'src'), (2, 'drawn'), (3, 'merged')):
            for y in traced:
                def pixel(x, y=y, reg=reg):
                    c.get(reg).push(x).push(y).op('callproperty', 'getPixel32', 2)
                    c.push(16).op('callproperty', 'toString', 1)
                c.trace(f'{var}{i} {y}:', *[lambda x=x, p=pixel: p(x) for x in range(8)])


def bitmap_classes():
    """One class per bitmap, each in a DoABC tag of its own, and the SymbolClass entries."""
    abc, names = b'', b''
    for i in range(4):
        m = abcasm.Movie(version=15, base='flash.display.BitmapData', name='B%d' % (i + 1))
        c = m.iinit
        c.b.clear()
        c.params = 2
        c.get(0).op('pushscope').get(0).get(1).get(2).op('constructsuper', 2)
        abc += cs.tag(82, struct.pack('<I', 1) + b'\0' + m.abc())
        names += struct.pack('<H', i + 1) + m.name.encode() + b'\0'
    return abc, names


# ------------------------------------------------- 3: bitmap fills of a loaded movie
def child_scene(first_id, decoys):
    ids = iter(range(first_id, first_id + 60))
    out = b''
    if decoys:   # rows of the child's tables that the parent does not have
        spare = next(ids)
        out += cs.tag(36, struct.pack('<HBHH', spare, 5, 3, 2) + zlib.compress(b'\xff\x09\x09\x09' * 6))
        for i in range(decoys):
            out += shape4(next(ids), [(1, 0, 0, rect(0, 0, 900, 500))], [bitmap(0x41, spare, (70, 0, 0, 70, 10 * i, 0))])
            out += shape4(next(ids), [(1, 0, 0, rect(0, 0, 900, 500))], [ramp(0x10, (.01, 0, 0, .01, 0, 0), GREEN)])
    a, b = next(ids), next(ids)
    out += ms.bitmap_tag(a)
    argb = b''.join(bytes([p[3], p[0], p[1], p[2]]) for p in levels()[:32])
    out += cs.tag(36, struct.pack('<HBHH', b, 5, 8, 4) + zlib.compress(argb, 9))
    box = [(1, 0, 0, ms.poly((0, 60), (1050, 0), (1110, 1090), (90, 1010)))]
    grad = [ramp(0x10, (.03, .012, -.012, .03, 600, 600), RED_BLUE)]
    cells = [(box, [bitmap(kind, a, (67.3, 9.1, -9.1, 67.3, 113, 71))]) for kind in (0x40, 0x41, 0x42, 0x43)]
    cells += [([(1, 0, 0, rect(0, 0, 1200, 600))], [bitmap(0x43, b, (150, 0, 0, 150, 0, 0))]), (box, grad)]
    for i, (paths, fills) in enumerate(cells):
        cid = next(ids)
        out += shape4(cid, paths, fills)
        out += cs.place(i + 1, cid, move(100 + 1300 * (i % 3), 80 + 1300 * (i // 3)))
    # FillStyle0: Flash Player 32 crashes on a morph that uses only FillStyle1.
    cid = next(ids)
    end = [(0, 0, 0, ms.poly((90, 0), (3500, 200), (3300, 900), (0, 1000)))]
    out += ms.morph(cid, [(1, 0, 0, rect(0, 0, 2400, 900))], end, [
        bytes([0x42]) + struct.pack('<H', a) + cs.matrix(50, 9, -9, 50, 70, 0) + cs.matrix(90, 0, 0, 90, 0, 0)])
    return out + cs.place(20, cid, move(100, 2700), ratio=21845)


# ------------------------------------------------- 4: spread and interpolation of a morph gradient
def morph_gradient_spread():
    box = [(1, 0, 0, rect(0, 0, 1000, 1000))]
    end = [(0, 0, 0, box[0][3])]
    stops0 = [(20, (255, 30, 0, 255)), (235, (0, 60, 250, 255))]
    stops1 = [(0, (255, 255, 0, 255)), (200, (0, 90, 30, 255))]
    m0, m1 = (.013, .004, -.004, .013, 480, 510), (.009, 0, 0, .02, 390, 520)
    out, cid, depth = b'', 0, 0
    for row, (spread, linear) in enumerate([(s, k) for k in (0, 1) for s in (0, 1, 2)] + [(1, 1)]):
        bits = spread << 6 | linear << 4
        two = row < 6
        for kind in (0x10, 0x12, 0x13)[:3 if two else 2]:
            focal = 120 if kind == 0x13 else None
            out += shape4(cid + 1, box, [ramp(kind, m0, stops0, focal, bits)])
            out += ms.morph(cid + 2, box, end, [morph_ramp(
                kind, m0, m1, stops0, stops1, (focal, -60) if focal else None, bits)], two=two, pad=0)
            x = 60 + 3200 * (kind - 0x10 - (kind > 0x10))
            for i, (c, ratio) in enumerate(((cid + 1, None), (cid + 2, 0), (cid + 2, 32768))):
                depth += 1
                out += cs.place(depth, c, move(x + 1040 * i, 40 + 1120 * row), ratio=ratio)
            cid += 2
    return out


# ------------------------------------------------- paint at alpha 0
def invisible_paint():
    box = [(1, 0, 0, rect(0, 0, 1000, 1000))]
    clear = [(0, (255, 204, 0, 0)), (255, (255, 0, 0, 0))]
    yellow, green = bytes([0, 255, 204, 0]), bytes([0, 0, 160, 40, 255])
    out = translucent_bitmaps()
    out += shape4(10, [(1, 0, 0, rect(0, 0, 6000, 1400))], [b'\0' + bytes(BLUE)]) + cs.place(1, 10, move(0, 0))
    fills = [yellow + b'\0', ramp(0x10, (.03, 0, 0, .03, 500, 500), clear),
             bitmap(0x43, 1, (125, 0, 0, 200, 0, 0)), yellow + b'\xff', green]
    for i, f in enumerate(fills):
        out += shape4(11 + i, box, [f]) + cs.place(2 + i, 11 + i, move(100 + 1160 * i, 200),
                                                   alpha=0 if i in (2, 3) else None)
    return out


# ------------------------------------------------- the movies
def movie1(w, h, tags):
    b = a1.stage_rect(w, h) + struct.pack('<HH', 24 << 8, 1) + cs.tag(9, b'\xff\xff\xff') + tags
    b += cs.tag(12, a1.trace_str('fills are there') + a1.STOP + b'\0') + cs.tag(1, b'') + cs.tag(0, b'')
    return b'FWS\x08' + struct.pack('<I', len(b) + 8) + b


def movie2(w, h, tags, quality, script=None, classes=(b'', b'')):
    m = abcasm.Movie(version=15, base='flash.display.MovieClip', name='Test')
    c = m.iinit
    c.get(0).op('getproperty', 'stage').push(quality).op('setproperty', 'quality')
    if script:
        script(m, c)
    c.trace('fills are there')
    names = classes[1] + struct.pack('<H', 0) + b'Test\0'
    b = a1.stage_rect(w, h) + struct.pack('<HH', 24 << 8, 1) + cs.tag(69, struct.pack('<I', 8))
    b += cs.tag(9, b'\xff\xff\xff') + tags + classes[0] + cs.tag(82, struct.pack('<I', 1) + b'\0' + m.abc())
    b += cs.tag(76, struct.pack('<H', 5 if classes[1] else 1) + names)
    b += cs.tag(1, b'') + cs.tag(0, b'')
    return b'FWS\x0f' + struct.pack('<I', len(b) + 8) + b


# The parts of a picture that must be equal: (x, y, w, h, x', y')
SAME = {'gradient_after_bitmap': [(0, 0, 360, 80, 0, 160)],
        'child_bitmap_fill': [(0, 0, 200, 200, 200, 0)],
        'morph_gradient_spread': [(2 + 160 * k, 0, 52, 392, 54 + 160 * k, 0) for k in range(3)]}


def same(kind, path):
    """The number of channels that differ between those parts."""
    from PIL import Image
    im = Image.open(path).convert('RGB')
    n = 0
    for x, y, w, h, x2, y2 in SAME[kind]:
        p, q = (im.crop((i, j, i + w, j + h)).tobytes() for i, j in ((x, y), (x2, y2)))
        n += sum(a != b for a, b in zip(p, q))
    return n


def main():
    if sys.argv[1:2] == ['--same']:
        counts = [same(sys.argv[2], p) for p in sys.argv[3:]]
        for p, n in zip(sys.argv[3:], counts):
            print(p, n)
        sys.exit(any(counts))

    def put(name, swf):
        (DIR / name).mkdir(exist_ok=True)
        (DIR / name / 'test.swf').write_bytes(swf)
    put('avm1_bitmap_above_alpha', movie1(300, 270, translucent_bitmap() + translucent_avm1((4,))))
    put('avm2_bitmap_above_alpha', movie2(
        300, 270, translucent_bitmap(), 'high', lambda m, c: translucent_avm2(m, c, (4,)), bitmap_classes()))
    for q in ('high', 'low'):
        put(f'avm1_gradient_after_bitmap_{q}', movie1(
            360, 240, gradient_after_bitmap() + cs.tag(12, gradient_script_avm1() + b'\0')))
        put(f'avm2_gradient_after_bitmap_{q}', movie2(360, 240, gradient_after_bitmap(), q, gradient_script_avm2))
        put(f'avm1_translucent_bitmap_{q}', movie1(300, 270, translucent_bitmap() + translucent_avm1()))
        put(f'avm2_translucent_bitmap_{q}', movie2(
            300, 270, translucent_bitmap(), q, translucent_avm2, bitmap_classes()))
        put(f'avm1_morph_gradient_spread_{q}', movie1(480, 400, morph_gradient_spread()))
        put(f'avm2_morph_gradient_spread_{q}', movie2(480, 400, morph_gradient_spread(), q))
        put(f'avm1_invisible_paint_{q}', movie1(300, 70, invisible_paint()))
        put(f'avm2_invisible_paint_{q}', movie2(300, 70, invisible_paint(), q))
        for vm in (1, 2):
            out = DIR / f'avm{vm}_child_bitmap_fill_{q}'
            out.mkdir(exist_ok=True)
            cs.avm1(out, child_scene) if vm == 1 else cs.avm2(out, q, child_scene, compare=False)


if __name__ == '__main__':
    main()
