#!/usr/bin/env python3
"""Generates the group_alpha movies (s34 w2-group-alpha). Usage: group_alpha.py [output dir] [probes]
`probes`: also the *_child_cuts_* and *_v8_* movies, which are no fixtures.
Children in the blend modes ALPHA and ERASE with a colour transform of their own, and all modes in an empty LAYER.

A cell is 40 x 40 px, on a blue stage with a yellow band per row. Its LAYER holds a red ground (left 28 px), a translucent
green strip at the bottom, and the child. What a child holds is KINDS, its colour transforms are CXS.
*_child_alpha_*   columns: ALPHA with every one of CXS, then ERASE with them; rows: KINDS.
*_child_places_*  columns: ALPHA, ERASE with three of CXS (`overlap`), then the same with `text`; rows: PLACES, what is around the child.
*_child_cuts_*    the same without the filters and without a MULTIPLY in the LAYER.
*_child_rest_*    columns: MODES; rows: see child_rest.
*_empty_layer_*   columns: MODES; rows: EMPTY, what the child holds. The ground covers the left 14 px only, there is no strip.
avm1_scripted_child_alpha_*  the same made by script: a placed clip, a created clip in a placed LAYER, a created clip in a created
    LAYER; columns: ALPHA and ERASE at _alpha 100, 50, 30.
"""
import struct
import sys
import zlib
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import avm1asm as a1  # noqa: E402
import child_shapes as cs  # noqa: E402
import small_pixels as sp  # noqa: E402

tag, box, poly, sprite, move, path, var, call = cs.tag, sp.box, sp.poly, sp.sprite, sp.move, a1.get_path, a1.get_var, a1.call_method
sp.OUT = Path(sys.argv[1]) if len(sys.argv) > 1 else HERE.parent
PROBES = 'probes' in sys.argv[2:]


def cxform(mult=(256, 256, 256, 256), add=(0, 0, 0, 0)):
    n = cs.nb(*mult, *add)
    b = a1.Bits().u(1, 1).u(1, 1).u(n, 4)
    for v in (*mult, *add):
        b.s(v, n)
    return b.bytes()


def alpha(m, o=0):
    return cxform((256, 256, 256, m), (0, 0, 0, o))


CXS = (None, alpha(128), alpha(200), alpha(256, -80), alpha(128, 40), cxform((128, 200, 256, 77), (60, 0, -40, 0)), alpha(0), alpha(300))
FX = struct.pack('<i', 4 << 16)
BLUR = b'\x01\x01' + FX + FX + b'\x08'


def put(depth, cid, x=0, y=0, cx=None, name=None, blend=0, filt=b'', cab=False, clip=None):
    d = bytes([6 | (8 if cx else 0) | (32 if name else 0) | (64 if clip else 0), (1 if filt else 0) | (2 if blend else 0) | (4 if cab else 0)])
    d += struct.pack('<HH', depth, cid) + move(x, y) + (cx or b'') + (name.encode() + b'\0' if name else b'')
    d += (struct.pack('<H', clip) if clip else b'') + filt + (bytes([blend]) if blend else b'') + (b'\1' if cab else b'')
    return tag(70, d)


def shape3(cid, fill, *pts):
    """One fill with an alpha (DefineShape3)."""
    p = [tuple(round(20 * v) for v in q) for q in pts]
    q = [(1, 0, p + p[:1])]
    return tag(32, struct.pack('<H', cid) + cs.bounds(q) + b'\1' + fill + b'\0' + cs.records(q, 1, 0))


def rgba(*c):
    return b'\0' + bytes(c)


def square(w, h, x, y):
    return (x, y), (x + w, y), (x + w, y + h), (x, y + h)


A, B, C, TA, TB, BMP, RAMP, TEXT, TWO, MASK, GROUND, STRIP, HALF, SMALL = range(1, 15)
NESTED, INNER, PAIR, ONE = 20, 21, 22, 23


def definitions():
    font = cs.font_tag()
    t = box(A, (210, 60, 30), 22, 22, 3, 4) + poly(B, (60, 200, 120), (9, 8), (33, 14), (15, 31))
    t += poly(C, (120, 40, 160), (20, 3), (34, 26), (6, 24))
    t += shape3(TA, rgba(210, 60, 30, 128), *square(22, 22, 3, 4)) + shape3(TB, rgba(30, 160, 220, 90), (9, 8), (33, 14), (15, 31))
    argb = b''.join(bytes([a, a * 200 // 255, a * (40 + 40 * y) // 255, a // 4]) for y in range(5) for a in (0, 1, 40, 128, 200, 254, 255, 255))
    t += tag(36, struct.pack('<HBHH', 60, 5, 8, 5) + zlib.compress(argb, 9))
    t += shape3(BMP, b'\x43' + struct.pack('<H', 60) + cs.matrix(80, 0, 0, 80, 40, 100), *square(32, 20, 2, 5))
    t += shape3(RAMP, b'\x10' + cs.matrix(.018, .004, -.004, .018, 340, 340) + bytes([2, 0, 255, 240, 0, 0, 255, 0, 30, 160, 255]),
                (3, 4), (34, 6), (30, 31), (6, 27))
    t += tag(75, struct.pack('<H', 50) + font[2:]) + cs.text(TEXT, 50, font, 'lah', 21)
    p = [tuple(20 * v for v in q) for q in square(15, 26, 3, 4)], [tuple(20 * v for v in q) for q in square(15, 26, 18, 6)]
    q = [(1, 0, p[0] + p[0][:1]), (2, 0, p[1] + p[1][:1])]
    t += tag(2, struct.pack('<H', TWO) + cs.bounds(q) + b'\2' + cs.solid(210, 60, 30) + cs.solid(60, 200, 120) + b'\0' + cs.records2(q))
    t += poly(MASK, (0, 0, 0), (4, 3), (35, 12), (14, 33)) + box(GROUND, (200, 40, 90), 28, 36)
    t += shape3(STRIP, rgba(120, 220, 40, 128), *square(38, 8, 0, 28)) + box(HALF, (200, 40, 90), 14, 36) + box(SMALL, (30, 160, 220), 10, 12, 4, 18)
    t += sprite(INNER, put(1, B) + put(2, C)) + sprite(PAIR, put(1, A) + put(2, B)) + sprite(ONE, put(1, A))
    return t + sprite(NESTED, put(1, A) + put(2, INNER, cx=alpha(160)))


def records2(paths):
    """cs.records with two fills."""
    b = a1.Bits().u(2, 4).u(0, 4)
    for fill, _, pts in paths:
        n = cs.nb(*pts[0])
        b.u(0, 1).u(0, 2).u(1, 1).u(0, 1).u(1, 1).u(n, 5).s(pts[0][0], n).s(pts[0][1], n).u(fill, 2)
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            n = max(2, cs.nb(x1 - x0, y1 - y0))
            b.u(1, 1).u(1, 1).u(n - 2, 4).u(1, 1).s(x1 - x0, n).s(y1 - y0, n)
    return b.u(0, 6).bytes()


cs.records2 = records2
KINDS = {
    'one': put(1, A), 'overlap': put(1, A) + put(2, B), 'nested': put(1, NESTED), 'translucent': put(1, TA) + put(2, TB),
    'text': put(1, SMALL) + put(2, TEXT, 1, 2), 'bitmap': put(1, SMALL) + put(2, BMP), 'ramp': put(1, RAMP) + put(2, SMALL),
}
MODES = (3, 4, 5, 6, 7, 8, 9, 10, 13, 14)
EMPTY = (
    (put(1, A), {}), (put(1, A) + put(2, B), {}), (put(1, B) + put(2, A), {}), (put(1, A) + put(2, B) + put(3, C), {}),
    (put(1, ONE) + put(2, B), {}), (put(1, PAIR), {}), (put(1, TWO), {}), (put(1, BMP) + put(2, SMALL), {}), (put(1, A) + put(2, TEXT, 1, 2), {}),
    (put(1, A) + put(2, B), {'cx': alpha(128)}), (put(1, TA) + put(2, TB), {}), (put(1, RAMP) + put(2, SMALL), {}),
    (put(1, SMALL) + put(2, SMALL, 14, 0), {}), (put(1, A) + put(2, A, 6, 6), {}), (put(1, A) + put(2, B), {'cab': True}),
    (put(1, TB) + put(2, A), {}), (put(1, A, cx=alpha(128)) + put(2, B, cx=alpha(200)), {}),
)
PLACES = ('layer', 'layer_alpha', 'layer_cached', 'cached', 'plain', 'multiply', 'layer_plain', 'layer_in_cached', 'layer_multiply',
          'child_cached', 'child_filtered', 'layer_filtered', 'masked_inside', 'masked_outside')

CUTS = tuple(p for p in PLACES if 'filtered' not in p and p != 'layer_multiply')   # a filter anywhere moves edges by one level (scn_break)


class Movie:
    def __init__(self, w, h):
        self.t = box(100, (40, 90, 200), w, h) + box(101, (250, 220, 60), w, 6) + definitions()
        self.stage = put(1, 100) + b''.join(put(2 + r, 101, 0, 40 * r + 14) for r in range(h // 40))
        self.w, self.h, self.cid, self.depth = w, h, 200, 50

    def sprite(self, body):
        self.cid += 1
        self.t += sprite(self.cid, body)
        return self.cid

    def cell(self, c, r, cid, **kw):
        self.depth += 1
        self.stage += put(self.depth, cid, 40 * c + 1, 40 * r + 2, **kw)

    def write(self, name, vm, quality, version=13, script=b''):
        sp.write(name, version, vm, self.w, self.h, self.t + self.stage, quality, script)


GROUNDS = put(1, GROUND) + put(2, STRIP)


def child_alpha(name, vm, quality, version=13):
    m = Movie(80 * len(CXS), 40 * len(KINDS))
    for r, body in enumerate(KINDS.values()):
        child = m.sprite(body)
        for c, (mode, cx) in enumerate((mode, cx) for mode in (11, 12) for cx in CXS):
            m.cell(c, r, m.sprite(GROUNDS + put(3, child, cx=cx, blend=mode)), blend=2)
    m.write(name, vm, quality, version)


def child_places(name, vm, quality, version=13, places=PLACES):
    m = Movie(480, 40 * len(places))
    c = 0
    for kind in ('overlap', 'text'):
        plain = m.sprite(KINDS[kind])
        inside = m.sprite(put(1, MASK, clip=9) + put(2, plain))
        for mode in (11, 12):
            for cx in (None, alpha(128), alpha(200, -60)):
                for r, p in enumerate(places):
                    kid = dict(cx=cx, blend=mode, cab=p == 'child_cached', filt=BLUR if p == 'child_filtered' else b'')
                    body = put(3, inside if p == 'masked_inside' else plain, **kid)
                    if p == 'layer_plain':
                        body = put(3, m.sprite(body), cx=alpha(200))
                    elif p == 'layer_in_cached':
                        body = put(3, m.sprite(body), cab=True)
                    elif p == 'layer_multiply':
                        body = put(3, m.sprite(put(1, HALF, 9, 0) + body), blend=3)
                    elif p == 'masked_outside':
                        body = put(3, MASK, clip=5) + put(4, plain, **kid)
                    out = dict(blend=0 if p in ('cached', 'plain') else 3 if p == 'multiply' else 2, cab=p in ('layer_cached', 'cached'),
                               cx=alpha(128) if p == 'layer_alpha' else None, filt=BLUR if p == 'layer_filtered' else b'')
                    m.cell(c, r, m.sprite(GROUNDS + body), **out)
                c += 1
    m.write(name, vm, quality, version)


def empty_layer(name, vm, quality, version=13):
    m = Movie(40 * len(MODES), 40 * len(EMPTY))
    for r, (body, kw) in enumerate(EMPTY):
        child = m.sprite(body)
        for c, mode in enumerate(MODES):
            m.cell(c, r, m.sprite(put(1, HALF) + put(2, child, blend=mode, **kw)), blend=2)
    m.write(name, vm, quality, version)


def child_rest(name, vm, quality, version=13):
    m = Movie(400, 40 * 9)
    ab, line = m.sprite(KINDS['overlap']), 30
    stroked = square(22, 22, 5, 6)
    p = [tuple(20 * v for v in q) for q in stroked]
    q = [(1, 1, p + p[:1]), (0, 1, [(100, 700), (620, 160)])]
    m.t += tag(32, struct.pack('<H', line) + cs.bounds(q, 80) + b'\1' + rgba(210, 60, 30, 255) + b'\1' + struct.pack('<H', 100) + bytes((60, 200, 120, 255))
               + cs.records(q, 1, 1))
    over = m.sprite(put(1, A) + put(2, B, cx=alpha(0)))
    for c, mode in enumerate(MODES):
        m.cell(c, 0, m.sprite(GROUNDS + put(3, ab, blend=mode)), cab=True)                             # a cached parent, no LAYER
        m.cell(c, 1, m.sprite(GROUNDS + put(3, ab, blend=mode, cx=alpha(128), cab=True)), blend=2)       # a cached child with an alpha
        m.cell(c, 2, m.sprite(put(1, HALF) + put(2, line, blend=mode)), blend=2)                       # fill and stroke of one shape
        m.cell(c, 3, m.sprite(put(1, HALF) + put(2, over, blend=mode)), blend=2)                       # a clear shape over another
        m.cell(c, 4, m.sprite(put(1, HALF) + put(2, m.sprite(put(1, ab, blend=2)), blend=mode)), blend=2)   # a LAYER in the child
        m.cell(c, 5, m.sprite(put(1, HALF) + put(2, ab, blend=mode)), cab=True)                        # an empty cached parent
        m.cell(c, 6, m.sprite(put(1, HALF) + put(2, ab, blend=mode)), blend=3)                         # an empty MULTIPLY parent
    for c, (mode, cx) in enumerate((mode, cx) for mode in (11, 12) for cx in (None, alpha(128), alpha(200, -60), alpha(0), alpha(300))):
        m.cell(c, 7, m.sprite(GROUNDS + put(3, B, blend=mode, cx=cx)), blend=2)                       # a shape placed by itself
        m.cell(c, 8, m.sprite(GROUNDS + put(3, over, blend=mode, cx=cx)), blend=2)                    # with a clear shape in it
    m.write(name, vm, quality, version)


def scripted(name, quality, version=13):
    m = Movie(240, 120)
    pair, code = m.sprite(KINDS['overlap']), b''
    s = lambda o, k, v: a1.set_member(o, k, a1.push(v))

    def draw(o, rgb, pts):
        r = call(o, 'beginFill', rgb) + call(o, 'moveTo', *pts[-1])
        return r + b''.join(call(o, 'lineTo', x, y) for x, y in pts) + call(o, 'endFill')

    def pictures(o):
        """Two overlapping pictures: one of the clip, one of a clip in it."""
        r = draw(o, 0xD23C1E, square(22, 22, 3, 4)) + call(o, 'createEmptyMovieClip', 'in', 1)
        return r + draw(path(*o_names(o), 'in'), 0x3CC878, ((9, 8), (33, 14), (15, 31)))
    names = {}

    def o_names(o):
        return names[o]

    def ref(*p):
        o = path('_root', *p)
        names[o] = ('_root', *p)
        return o
    for c, (mode, al) in enumerate((mode, al) for mode in (11, 12) for al in (100, 50, 30)):
        m.cell(c, 0, m.sprite(GROUNDS + put(3, pair, name='k')), name=f'a{c}', blend=2)
        m.cell(c, 1, m.sprite(GROUNDS), name=f'b{c}', blend=2)
        lay = ref(f'c{c}')
        code += call(var('_root'), 'createEmptyMovieClip', f'c{c}', 1000 + c)
        code += s(lay, '_x', 40 * c + 1) + s(lay, '_y', 82) + s(lay, 'blendMode', 2) + draw(lay, 0xC8285A, square(28, 36, 0, 0))
        for o in (ref(f'b{c}', 'k'), ref(f'c{c}', 'k')):
            code += call(path(*names[o][:-1]), 'createEmptyMovieClip', 'k', 9) + pictures(o)
        for o in 'abc':
            k = ref(f'{o}{c}', 'k')
            code += s(k, 'blendMode', mode) + s(k, '_alpha', al)
    m.write(name, 1, quality, version, code)


if __name__ == '__main__':
    for q in ('low', 'high'):
        for vm in (1, 2):
            child_alpha(f'avm{vm}_child_alpha_{q}', vm, q)
            child_places(f'avm{vm}_child_places_{q}', vm, q)
            empty_layer(f'avm{vm}_empty_layer_{q}', vm, q)
            if PROBES:
                child_places(f'avm{vm}_child_cuts_{q}', vm, q, places=CUTS)
            child_rest(f'avm{vm}_child_rest_{q}', vm, q)
        scripted(f'avm1_scripted_child_alpha_{q}', q)
    if PROBES:
        child_alpha('avm1_child_alpha_v8_high', 1, 'high', 8)
        empty_layer('avm1_empty_layer_v8_high', 1, 'high', 8)
