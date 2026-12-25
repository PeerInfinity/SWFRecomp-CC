#!/usr/bin/env python3
"""scene_edges_high: which objects share the 16 sub-pixels of a pixel at HIGH
(s33 w4-scene-subpixels).  python3 create_test_swf.py [OUT.swf]

640 x 480, SWF 8, one still picture. Every cell is a coloured shape over a ground, at a
fraction of a pixel, with a second shape that covers part of the first one's edge.
Row 1  ground: nothing, a gradient, a blurred shape, a shape with cacheAsBitmap,
       a gradient with cacheAsBitmap; row 2: the same grounds, translucent shapes
Row 3, 4  the upper shape in a sprite with blend mode 2 to 14 (ALPHA and ERASE inside
       a LAYER are not here: visual/blend_modes and avm2_layer_group_* have them)

Golden: Flash Player 32, tools/flash-oracle/run_image.py, draw().
"""
import math, pathlib, random, struct, sys


class Bits:
    def __init__(s): s.b = []
    def u(s, v, n):
        s.b += [(v >> i) & 1 for i in range(n - 1, -1, -1)]; return s
    def s_(s, v, n): return s.u(v & ((1 << n) - 1), n)
    def bytes(s):
        b = s.b + [0] * (-len(s.b) % 8)
        return bytes(int(''.join(map(str, b[i:i + 8])), 2) for i in range(0, len(b), 8))


def need(*v): return max(max(x, -x - 1).bit_length() for x in v) + 1

def tag(code, d):
    return struct.pack('<HI', code << 6 | 63, len(d)) + d

def rect(x0, x1, y0, y1):
    n = need(x0, x1, y0, y1)
    return Bits().u(n, 5).s_(x0, n).s_(x1, n).s_(y0, n).s_(y1, n).bytes()

def matrix(tx, ty, a=0.0):
    b = Bits()
    if a:
        c, s = round(math.cos(a) * 65536), round(math.sin(a) * 65536)
        n = need(c); b.u(1, 1).u(n, 5).s_(c, n).s_(c, n)
        n = need(s, -s); b.u(1, 1).u(n, 5).s_(s, n).s_(-s, n)
    else: b.u(0, 2)
    n = need(tx, ty)
    return b.u(n, 5).s_(tx, n).s_(ty, n).bytes()

def edges(b, pts, r, curved):
    n = len(pts)
    for i in range(n):
        (x0, y0), (x1, y1) = pts[i], pts[(i + 1) % n]
        if curved:
            mx, my = (x0 + x1) / 2, (y0 + y1) / 2
            cx, cy = round(mx * 1.18), round(my * 1.18)
            v = (cx - x0, cy - y0, x1 - cx, y1 - cy); m = max(need(*v), 2)
            b.u(2, 2).u(m - 2, 4)
            for q in v: b.s_(q, m)
        else:
            v = (x1 - x0, y1 - y0); m = max(need(*v), 2)
            b.u(3, 2).u(m - 2, 4).u(1, 1)
            for q in v: b.s_(q, m)

def shape(cid, rng, r_px, gradient=False):
    r = r_px * 20; stroke = cid % 2 == 0; curved = cid % 3 != 0
    col = bytes(rng.randrange(256) for _ in range(3))
    d = struct.pack('<H', cid) + rect(-r - r // 4, r + r // 4, -r - r // 4, r + r // 4)
    if gradient:   # the ramp spans the shape: 32768 units of the square = 2 r
        n = need(r * 4); g = Bits().u(1, 1).u(n, 5).s_(r * 4, n).s_(r * 4, n).u(0, 1).u(1, 5).s_(0, 1).s_(0, 1).bytes()
        d += b'\x01\x10' + g + b'\x02\x00' + col + b'\xff' + bytes(255 - c for c in col)
    else: d += b'\x01\x00' + col
    d += b'\x01' + struct.pack('<H', 40) + b'\x20\x20\x20' if stroke else b'\x00'
    b = Bits().u(1, 4).u(1 if stroke else 0, 4)
    for hole in range(2 if cid % 6 == 1 else 1):
        rr = r // 3 if hole else r
        # StyleChange: move to, and on the first contour also the styles
        k = rng.randrange(8, 13); pts = []
        for i in range(k):
            q = rr * rng.uniform(0.75, 1.0); t = 2 * math.pi * i / k
            pts.append((round(q * math.cos(t)), round(q * math.sin(t))))
        if hole: pts.reverse()
        x, y = pts[0]; n = need(x, y)
        flags = 1 | (0 if hole else (4 | (8 if stroke else 0)))   # moveTo, fill1, line
        b.u(0, 1).u(flags, 5).u(n, 5).s_(x, n).s_(y, n)
        if not hole:
            b.u(1, 1)
            if stroke: b.u(1, 1)
        edges(b, pts, rr, curved)
    b.u(0, 6)
    return tag(2, d + b.bytes())

def swf(tags, frames, w=640, h=480):
    body = rect(0, w * 20, 0, h * 20) + struct.pack('<HH', 30 << 8, frames) + tags + struct.pack('<H', 0)
    return b'FWS\x08' + struct.pack('<I', 8 + len(body)) + body

rng = random.Random(41)
t = tag(9, b'\xff\xff\xff')
A, B, G = 1, 3, 5                     # odd numbers: no outline
t += shape(A, rng, 40) + shape(B, rng, 34) + shape(G, rng, 58, gradient=True)
t += tag(39, struct.pack('<HHH', 10 + B, 1, 26 << 6 | 6) + b'\x06' + struct.pack('<HH', 1, B) + b'\0'   # B in a sprite
         + struct.pack('<HH', 1 << 6, 0))

def put(depth, cid, x, y, alpha=256, blend=0, cache=0, blur=0):
    f2 = (2 if blend else 0) | (4 if cache else 0) | (1 if blur else 0)
    d = bytes([0x02 | 0x04 | (0x08 if alpha != 256 else 0), f2]) + struct.pack('<HH', depth, cid) + matrix(round(x * 20), round(y * 20))
    if alpha != 256:
        b = Bits().u(0, 1).u(1, 1).u(10, 4)
        for v in (256, 256, 256, alpha): b.s_(v, 10)
        d += b.bytes()
    if blur: d += b'\x01\x01' + struct.pack('<ii', 6 << 16, 6 << 16) + b'\x08'
    if blend: d += bytes([blend])
    if cache: d += b'\x01'
    return tag(70, d)

n = 1
for row in range(2):
    a = 256 if row == 0 else 140
    for col in range(5):
        x, y = 64 + 126 * col + 0.35, 62 + 120 * row + 0.65
        if col: t += put(n, (0, G, B, B, G)[col], x, y, blur=col == 2, cache=col > 2)
        t += put(n + 1, A, x + 17.3, y + 9.45, a) + put(n + 2, B, x - 14.7, y - 6.2, a)
        n += 3
for i, mode in enumerate(m for m in range(2, 15) if m not in (11, 12)):
    x, y = 58 + 104 * (i % 6) + 0.2, 300 + 118 * (i // 6) + 0.55
    t += put(n, A, x, y) + put(n + 1, 10 + B, x + 21.4, y + 11.7, blend=mode)
    n += 2
t += tag(1, b'') * 2
out = sys.argv[1] if len(sys.argv) > 1 else pathlib.Path(__file__).resolve().parent / 'test.swf'
open(out, 'wb').write(swf(t, 2))
