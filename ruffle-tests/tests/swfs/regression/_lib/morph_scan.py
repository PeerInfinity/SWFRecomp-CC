#!/usr/bin/env python3
"""Writes regression/avm1_morph_{shapes,masks,ties}_{high,low} and avm{1,2}_morph_paints_{high,low}.

usage: python3 _lib/morph_scan.py

Morph shapes at the ratios 0, 21845 (1/3), 32768 (1/2) and 65535, one column each,
480 x 400 px. What they ask of Flash Player 32:

shapes, row 1  two fills that share an edge, all coordinates odd twips; one edge is
               straight at one end and a curve at the other; colour and alpha change
        row 2  a shape of about 50 twips at scale 12: is a point between the two ends
               a whole twip or not?
        row 3  a round stroke whose width changes, and one of 3 to 11 twips at scale
               20: is the width a whole twip?
        row 4  DefineMorphShape2: a mitred stroke without caps; one square at 12
               ratios: how is a colour rounded?
paints, row 1  a linear gradient: matrix, stops and colours change
        row 2  a radial gradient with alpha
        row 3  a focal gradient (DefineMorphShape2)
        row 4  a repeated bitmap and a clipped one
masks          the same morphs as clip masks on the root; one has a stroke, which must
               not clip
ties           squares whose left and top edge end up 50 + k twips from the origin,
               k = -3 .. 3 from left to right: 50 is a tie at LOW. Rows: the ratios 1/3,
               1/2, 2/3 with the contour starting at the upper left corner, then the same
               three with it starting at the lower right one. Flash rounds both ends to
               whole px before it interpolates (morph_paths.h MorphGrid), so the row of
               the ratio 1/2 is at 3 px throughout.
"""
import struct
import sys
import zlib
from pathlib import Path

LIB = Path(__file__).resolve().parent
sys.path.insert(0, str(LIB))
import abcasm  # noqa: E402
import avm1asm as a1  # noqa: E402
import child_shapes as cs  # noqa: E402

DIR = LIB.parent
W, H = 480, 400
RATIOS = (0, 21845, 32768, 65535)


def records(paths, end=False):
    """paths: (fill0, fill1, line, points); a point is (x, y) or (cx, cy, x, y), twips."""
    b = a1.Bits().u(0 if end else 2, 4).u(0 if end else 1, 4)
    for f0, f1, line, pts in paths:
        x, y = pts[0]
        n = cs.nb(x, y)
        k = 0 if end else 1
        b.u(0, 1).u(0, 1).u(k, 1).u(k, 1).u(k, 1).u(1, 1).u(n, 5).s(x, n).s(y, n)
        if not end:
            b.u(f0, 2).u(f1, 2).u(line, 1)
        for p in pts[1:]:
            d, px, py = [], x, y
            for i in range(0, len(p), 2):
                d += [p[i] - px, p[i + 1] - py]
                px, py = p[i], p[i + 1]
            n = max(2, cs.nb(*d))
            b.u(1, 1).u(1 if len(p) == 2 else 0, 1).u(n - 2, 4)
            if len(p) == 2:
                b.u(1, 1)
            for v in d:
                b.s(v, n)
            x, y = px, py
    return b.u(0, 6).bytes()


def morph(cid, start, end, fills=(), lines=(), two=False, pad=200):
    def box(paths, by):
        return cs.bounds([(0, 0, p[3]) for p in paths], by)
    d = struct.pack('<H', cid) + box(start, pad) + box(end, pad)
    if two:
        d += box(start, 0) + box(end, 0) + b'\x01'   # UsesScalingStrokes
    s = bytes([len(fills)]) + b''.join(fills) + bytes([len(lines)]) + b''.join(lines)
    a = records(start)
    return cs.tag(84 if two else 46, d + struct.pack('<I', len(s) + len(a)) + s + a + records(end, True))


def solid(c0, c1):
    return b'\0' + bytes(c0) + bytes(c1)


def line(w0, w1, c0, c1):
    return struct.pack('<HH', w0, w1) + bytes(c0) + bytes(c1)


def line2(w0, w1, c0, c1, cap, join, miter):
    f = bytes([cap << 6 | join << 4, cap])
    return struct.pack('<HH', w0, w1) + f + (struct.pack('<H', miter * 256) if join == 2 else b'') + bytes(c0) + bytes(c1)


def gradient(kind, m0, m1, stops, focal=None):
    d = bytes([kind]) + cs.matrix(*m0) + cs.matrix(*m1) + bytes([len(stops)])
    for r0, c0, r1, c1 in stops:
        d += bytes([r0]) + bytes(c0) + bytes([r1]) + bytes(c1)
    return d + (struct.pack('<hh', *focal) if focal else b'')


def bitmap_tag(cid):
    """12 x 10 px, every pixel its own colour."""
    px = b''.join(bytes([255, 20 * x, 25 * y, 255 if (x + y) % 3 else 0]) for y in range(10) for x in range(12))
    return cs.tag(36, struct.pack('<HBHH', cid, 5, 12, 10) + zlib.compress(px, 9))


def poly(*pts):
    return list(pts) + [pts[0]]


def back(pts):
    """The same edges, walked from the other end."""
    ends = [p[-2:] for p in pts]
    return [ends[-1]] + [pts[i][:-2] + ends[i - 1] for i in range(len(pts) - 1, 0, -1)]


def shapes():
    out = b''
    edge0, edge1 = [(711, 33), (903, 1207)], [(1009, 107), (1307, 611, 677, 1501)]
    left0 = [(33, 111), (711, 33), (903, 1207), (207, 1103), (33, 111)]
    left1 = [(203, 9), (1009, 107), (1307, 611, 677, 1501), (51, 1007), (203, 9)]
    right0 = [edge0[1], (1601, 977), (1553, 1201 - 900, 1301, 77), edge0[0]]
    right1 = [edge1[1][2:], (2003, 1333), (1777, 205), edge1[0]]
    # The common edge has a fill on both sides; the other edges are drawn once, with
    # FillStyle0: Flash Player crashes on a morph edge that has FillStyle1 only.
    start = [(1, 2, 0, edge0), (1, 0, 0, left0[2:]), (1, 0, 0, left0[:2]), (2, 0, 0, back(right0))]
    end = [(0, 0, 0, edge1), (0, 0, 0, [left1[2][2:]] + left1[3:]), (0, 0, 0, left1[:2]), (0, 0, 0, back(right1))]
    out += morph(1, start, end, [solid((250, 31, 7, 255), (9, 200, 113, 255)),
                                 solid((20, 60, 230, 255), (240, 170, 11, 101))])
    out += morph(2, [(1, 0, 0, [(0, 3), (40, 0), (47, 31, 30, 44), (7, 38), (0, 3)]),
                     (1, 0, 0, poly((13, 11), (29, 14), (22, 30)))],
                 [(0, 0, 0, [(5, 0), (55, 8), (60, 40, 41, 65), (0, 53), (5, 0)]),
                  (0, 0, 0, poly((11, 16), (43, 12), (27, 47)))],
                 [solid((0, 90, 160, 255), (0, 90, 160, 255))])
    out += morph(3, [(0, 0, 1, [(107, 311), (811, 57, 1009, 903), (1303, 211)])],
                 [(0, 0, 1, [(311, 1101), (607, 1303, 1211, 407), (1409, 1207)])],
                 lines=[line(20, 167, (0, 0, 0, 255), (200, 0, 90, 255))])
    out += morph(4, [(0, 0, 1, [(5, 9), (22, 12)])], [(0, 0, 1, [(8, 31), (23, 20)])],
                 lines=[line(3, 11, (0, 120, 60, 255), (0, 120, 60, 128))], pad=20)
    out += morph(5, [(0, 0, 1, [(107, 107), (1003, 203), (301, 709), (411, 1101)])],
                 [(0, 0, 1, [(203, 301), (1301, 101), (707, 611), (1211, 1207)])],
                 lines=[line2(61, 203, (90, 90, 200, 255), (10, 200, 90, 255), 1, 2, 3)], two=True, pad=700)
    out += morph(6, [(1, 0, 0, poly((0, 0), (300, 0), (300, 300), (0, 300)))],
                 [(0, 0, 0, poly((0, 0), (300, 0), (300, 300), (0, 300)))],
                 [solid((0, 37, 255, 255), (255, 200, 4, 255))])
    d = 0
    for i, r in enumerate(RATIOS):
        x = 2400 * i
        for cid, m in ((1, (1, 0, 0, 1, x + 107, 53)), (2, (12, 0, 0, 12, x + 151, 2011)),
                       (3, (1, 0, 0, 1, x + 33, 3703)), (4, (20, 0, 0, 20, x + 1753, 3907)),
                       (5, (1, 0, 0, 1, x + 203, 5507))):
            d += 1
            out += cs.place(d, cid, cs.matrix(*m), ratio=r)
    for i, r in enumerate((1, 127, 128, 129, 257, 13107, 21845, 32767, 32768, 43691, 65407, 65534)):
        d += 1
        out += cs.place(d, 6, cs.matrix(1, 0, 0, 1, 400 * i + 4000, 7620), ratio=r)
    return out


def paints():
    box0 = [(1, 0, 0, poly((33, 47), (1901, 211), (1703, 1609), (207, 1407)))]
    box1 = [(0, 0, 0, poly((203, 9), (2009, 107), (2101, 1501), (51, 1711)))]
    k = 1 / 16.384   # a gradient of 100 px at scale 1
    out = morph(1, box0, box1, [gradient(
        0x10, (.9 * k, .13 * k, -.2 * k, .7 * k, 903, 811), (.4 * k, -.3 * k, .35 * k, .5 * k, 1211, 707),
        [(0, (255, 9, 7, 255), 30, (0, 40, 255, 255)), (101, (20, 250, 33, 255), 183, (255, 255, 0, 255)),
         (255, (3, 7, 240, 255), 240, (90, 0, 91, 255))])])
    out += morph(2, box0, box1, [gradient(
        0x12, (.9 * k, 0, 0, .7 * k, 903, 811), (.5 * k, .2 * k, -.2 * k, 1.1 * k, 1211, 707),
        [(7, (255, 200, 7, 255), 0, (0, 40, 255, 60)), (180, (20, 50, 233, 100), 255, (255, 0, 0, 255))])])
    out += morph(3, box0, box1, [gradient(
        0x13, (.9 * k, 0, 0, .7 * k, 903, 811), (.7 * k, .2 * k, -.2 * k, .8 * k, 1211, 707),
        [(0, (255, 255, 255, 255), 20, (255, 240, 0, 255)), (255, (0, 0, 130, 255), 230, (120, 0, 0, 255))],
        focal=(-90, 201))], two=True)
    out += bitmap_tag(9)
    half0 = [(1, 0, 0, poly((33, 47), (901, 111), (903, 1609), (107, 1407)))]
    half1 = [(0, 0, 0, poly((103, 9), (1009, 107), (951, 1501), (51, 1711)))]
    m0, m1 = (31.7, 4.1, -3.3, 27.9, 233, 411), (55.3, -9.7, 13.1, 61.9, 407, 177)
    for cid, kind in ((4, 0x40), (5, 0x43)):
        out += morph(cid, half0, half1, [bytes([kind]) + struct.pack('<H', 9) + cs.matrix(*m0) + cs.matrix(*m1)])
    d = 0
    for i, r in enumerate(RATIOS):
        x = 2400 * i
        for cid, tx, ty in ((1, 107, 107), (2, 107, 2107), (3, 107, 4107), (4, 107, 6107), (5, 1207, 6107)):
            d += 1
            out += cs.place(d, cid, cs.matrix(1, 0, 0, 1, x + tx, ty), ratio=r)
    return out


def masks():
    out = morph(1, [(1, 0, 0, poly((711, 33), (903, 1207), (207, 1103), (33, 111)))],
                [(0, 0, 0, [(1009, 107), (1307, 611, 677, 1501), (51, 1007), (203, 9), (1009, 107)])],
                [solid((1, 2, 3, 255), (9, 200, 113, 100))])
    out += morph(2, [(1, 0, 1, poly((101, 33), (903, 157), (207, 1103)))],
                 [(0, 0, 0, poly((509, 107), (1307, 611), (203, 909)))],
                 [solid((1, 2, 3, 255), (9, 200, 113, 255))], [line(60, 300, (0, 0, 0, 255), (0, 0, 0, 255))])
    square = [(1, 0, 0, poly((0, 0), (2300, 0), (2300, 2300), (0, 2300)))]
    out += cs.tag(32, struct.pack('<H', 3) + cs.bounds([(0, 0, square[0][3])], 0)
                  + b'\x01\0\x20\x90\xd0\xff\0' + records(square))
    d = 0
    for i, r in enumerate(RATIOS):
        for y, cid in ((0, 1), (3000, 2)):
            m = cs.matrix(1, 0, 0, 1, 2400 * i + 107, y + 53)
            out += cs.tag(26, struct.pack('<BHH', 0x56, d + 1, cid) + m + struct.pack('<HH', r, d + 2))
            out += cs.place(d + 2, 3, cs.matrix(1, 0, 0, 1, 2400 * i, y))
            d += 2
    return out


def ties():
    out, cid = b'', 0
    for row in range(6):
        r, a, b = ((21845, 20, 40), (32768, 30, 30), (43691, 40, 20))[row % 3]
        for k in range(-3, 4):
            def square(o):
                c = [(o, o), (o + 400, o), (o + 400, o + 400), (o, o + 400)]
                return [(1, 0, 0, poly(*(c if row < 3 else c[2:] + c[:2])))]
            cid += 1
            out += morph(cid, square(50 + k - a), square(50 + k + b), [solid((0, 60, 140, 255), (0, 60, 140, 255))])
            out += cs.place(cid, cid, cs.matrix(1, 0, 0, 1, 800 * (k + 4), 1000 * row + 400), ratio=r)
    return out


def header(version, tags, attrs=b''):
    b = a1.stage_rect(W, H) + struct.pack('<HH', 24 << 8, 1) + attrs + cs.tag(9, b'\xff\xff\xff') + tags
    return b'FWS' + bytes([version]) + struct.pack('<I', len(b) + 8) + b


def avm1(tags):
    act = a1.trace_str('morphs are there') + a1.STOP + b'\0'
    return header(8, tags + cs.tag(12, act) + cs.tag(1, b'') + cs.tag(0, b''))


def avm2(tags, quality):
    m = abcasm.Movie(version=15, base='flash.display.MovieClip', name='Test')
    c = m.iinit
    c.get(0).op('getproperty', 'stage').push(quality).op('setproperty', 'quality')
    c.trace('morphs are there')
    tags += cs.tag(82, struct.pack('<I', 1) + b'\0' + m.abc())
    tags += cs.tag(76, struct.pack('<HH', 1, 0) + b'Test\0') + cs.tag(1, b'') + cs.tag(0, b'')
    return header(15, tags, cs.tag(69, struct.pack('<I', 8)))


def main():
    for quality in ('high', 'low'):
        for name, swf in ((f'avm1_morph_shapes_{quality}', avm1(shapes())),
                          (f'avm1_morph_paints_{quality}', avm1(paints())),
                          (f'avm1_morph_masks_{quality}', avm1(masks())),
                          (f'avm1_morph_ties_{quality}', avm1(ties())),
                          (f'avm2_morph_paints_{quality}', avm2(paints(), quality))):
            out = DIR / name
            out.mkdir(exist_ok=True)
            (out / 'test.swf').write_bytes(swf)


if __name__ == '__main__':
    main()
