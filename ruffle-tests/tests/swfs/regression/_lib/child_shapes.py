#!/usr/bin/env python3
"""Writes regression/avm{1,2}_child_shapes_{high,low}: test.swf and child.swf.

usage: python3 _lib/child_shapes.py                   writes the fixtures
       python3 _lib/child_shapes.py --halves PNG...   compares the halves of pictures

The left half of the 400 x 200 stage holds shapes of the parent, the right half the
same shapes at the same places in a movie it loads and moves 200 px right. In Flash
the two halves are equal by pixel. The child defines three shapes more, which it
never places, so none of its table rows has the number of the parent's.

Shapes: a triangle with a hole (even-odd), a disc of quadratics, a thick stroke with
a curve, hairlines (one axis-aligned, at a fraction of a px), a stroke at half size, a
gradient, a morph half way, a button, a line of static text (the font of
lowq_avm2_text), a turned and translucent copy of the triangle.
"""
import math
import struct
import sys
import zlib
from pathlib import Path

LIB = Path(__file__).resolve().parent
sys.path.insert(0, str(LIB))
import abcasm  # noqa: E402
import avm1asm as a1  # noqa: E402

DIR = LIB.parent
W, H = 400, 200


def tag(code, data):
    return struct.pack('<HI', code << 6 | 63, len(data)) + data


def nb(*v):
    return max(1, max((x if x >= 0 else ~x).bit_length() + 1 for x in v))


def rect(x0, x1, y0, y1):
    n = nb(x0, x1, y0, y1)
    b = a1.Bits().u(n, 5)
    for v in (x0, x1, y0, y1):
        b.s(v, n)
    return b.bytes()


def matrix(a, b, c, d, tx, ty):
    def f(v):
        return int(round(v * 65536))
    o = a1.Bits()
    for p, q in ((a, d), (b, c)):
        n = nb(f(p), f(q))
        o.u(1, 1).u(n, 5).s(f(p), n).s(f(q), n)
    n = nb(tx, ty)
    return o.u(n, 5).s(tx, n).s(ty, n).bytes()


def records(paths, fill_bits, line_bits, side=1):
    """paths: (fill, line, [(x, y) or (cx, cy, x, y), ...]) in twips. side: FillStyle0 or 1."""
    b = a1.Bits().u(fill_bits, 4).u(line_bits, 4)
    for fill, line, pts in paths:
        x, y = pts[0]
        n = nb(x, y)
        b.u(0, 1).u(0, 1).u(1 if line_bits else 0, 1).u(1 if fill_bits and side == 1 else 0, 1)
        b.u(1 if fill_bits and side == 0 else 0, 1).u(1, 1)
        b.u(n, 5).s(x, n).s(y, n)
        if fill_bits:
            b.u(fill, fill_bits)
        if line_bits:
            b.u(line, line_bits)
        for p in pts[1:]:
            d = []
            px, py = x, y
            for i in range(0, len(p), 2):
                d += [p[i] - px, p[i + 1] - py]
                px, py = p[i], p[i + 1]
            n = max(2, nb(*d))
            b.u(1, 1).u(1 if len(p) == 2 else 0, 1).u(n - 2, 4)
            if len(p) == 2:
                b.u(1, 1)
            for v in d:
                b.s(v, n)
            x, y = px, py
    return b.u(0, 6).bytes()


def bounds(paths, pad=0):
    c = [p[i:i + 2] for _, _, pts in paths for p in pts for i in range(0, len(p), 2)]
    return rect(min(p[0] for p in c) - pad, max(p[0] for p in c) + pad,
                min(p[1] for p in c) - pad, max(p[1] for p in c) + pad)


def shape(cid, paths, fills=(), lines=()):
    d = struct.pack('<H', cid) + bounds(paths, max([w for w, _ in lines] or [0]))
    d += bytes([len(fills)]) + b''.join(fills)
    d += bytes([len(lines)]) + b''.join(struct.pack('<H', w) + bytes(c) for w, c in lines)
    return tag(2, d + records(paths, 1 if fills else 0, 1 if lines else 0))


def solid(r, g, b):
    return bytes([0, r, g, b])


def disc(cx, cy, r, n=8):
    k = r / math.cos(math.pi / n)
    p = [(round(cx + r), round(cy))]
    for i in range(n):
        m, e = (2 * i + 1) * math.pi / n, (2 * i + 2) * math.pi / n
        p.append((round(cx + k * math.cos(m)), round(cy + k * math.sin(m)),
                  round(cx + r * math.cos(e)), round(cy + r * math.sin(e))))
    p[-1] = p[-1][:2] + p[0]
    return p


TRIANGLE = [(1, 0, [(0, 0), (1010, 230), (310, 790), (0, 0)]),
            (1, 0, [(300, 230), (610, 310), (390, 490), (300, 230)])]
CURVE = [(0, 1, [(0, 0), (520, -190, 760, 330), (1070, 90)])]
HAIR = [(0, 1, [(0, 0), (830, 0)]), (0, 1, [(0, 90), (830, 407)])]


def morph(cid):
    def quad(x0, y0, x1, y1, s):
        return [(0, 0, [(x0, y0), (x1, y0 + s), (x1 - s, y1), (x0 + s, y1 - s), (x0, y0)])]
    a, b = quad(0, 0, 500, 700, 90), quad(100, 60, 900, 480, 170)
    fs = bytes([1, 0, 0, 130, 60, 255, 200, 90, 0, 255])
    # FillStyle0: Flash Player 32 crashes on a morph that uses only FillStyle1.
    start = records([(1, 0, a[0][2])], 1, 0, side=0)
    end = records([(0, 0, b[0][2])], 0, 0)
    return tag(46, struct.pack('<H', cid) + bounds(a) + bounds(b)
               + struct.pack('<I', len(fs) + 1 + len(start)) + fs + b'\0' + start + end)


def font_tag():
    src = (DIR / 'lowq_avm2_text' / 'test.swf').read_bytes()
    body = zlib.decompress(src[8:]) if src[:3] == b'CWS' else src[8:]
    p = (5 + 4 * (body[0] >> 3) + 7) // 8 + 4
    while True:
        h, = struct.unpack_from('<H', body, p)
        p += 2
        c, n = h >> 6, h & 63
        if n == 63:
            n, = struct.unpack_from('<I', body, p)
            p += 4
        if c == 75:
            return body[p:p + n]
        p += n


def text(cid, fid, font, s, px):
    q = 5 + font[4]
    ng, = struct.unpack_from('<H', font, q)
    q += 2
    wide = font[2] & 8
    off, = struct.unpack_from('<I' if wide else '<H', font, q + ng * (4 if wide else 2))
    codes = struct.unpack_from('<%dH' % ng, font, q + off)
    adv = struct.unpack_from('<%dH' % ng, font, q + off + 2 * ng + 6)
    gi = [codes.index(ord(c)) for c in s]
    ad = [round(adv[g] * px / 1024) for g in gi]
    gb, ab = max(1, max(gi).bit_length()), nb(*ad)
    d = struct.pack('<H', cid) + rect(0, sum(ad) + 40, 0, px * 30) + b'\0' + bytes([gb, ab])
    d += bytes([0x8F]) + struct.pack('<H', fid) + b'\0\0\0' + struct.pack('<hhH', 40, px * 20, px * 20)
    b = a1.Bits()
    for g, a in zip(gi, ad):
        b.u(g, gb).s(a, ab)
    return tag(11, d + bytes([len(gi)]) + b.bytes() + b'\0')


def place(depth, cid, m, ratio=None, alpha=None):
    f = 6 | (16 if ratio is not None else 0) | (8 if alpha is not None else 0)
    d = bytes([f]) + struct.pack('<HH', depth, cid) + m
    if alpha is not None:
        n = nb(256, alpha)
        o = a1.Bits().u(0, 1).u(1, 1).u(n, 4)
        for v in (256, 256, 256, alpha):
            o.s(v, n)
        d += o.bytes()
    return tag(26, d + (struct.pack('<H', ratio) if ratio is not None else b''))


def scene(first_id, decoys):
    """The definitions and placements of one half, in frame 1."""
    ids = iter(range(first_id, first_id + 40))
    out = b''
    for i in range(decoys):
        out += shape(next(ids), [(1, 0, disc(0, 0, 300 + 90 * i))], [solid(9, 9, 9)])
        out += shape(next(ids), [(0, 1, disc(0, 0, 500))], lines=[(140, (9, 9, 9))])
    tri, dsc, crv, hair, grad, mor, btn, txt, fnt = (next(ids) for _ in range(9))
    font = font_tag()
    ramp = (bytes([0x10]) + matrix(.021, .011, -.011, .021, 560, 420)
            + bytes([3, 0, 255, 240, 0, 120, 200, 0, 90, 255, 0, 30, 160]))
    out += shape(tri, TRIANGLE, [solid(200, 0, 40)])
    out += shape(dsc, [(1, 0, disc(0, 0, 547))], [solid(0, 60, 220)])
    out += shape(crv, CURVE, lines=[(187, (0, 120, 60))])
    out += shape(hair, HAIR, lines=[(20, (0, 0, 0))])
    out += shape(grad, [(1, 0, [(0, 210), (560, 0), (1130, 470), (410, 830), (0, 210)])], [ramp])
    out += morph(mor)
    # up, over, down and hit test: the triangle, half as big
    out += tag(7, struct.pack('<H', btn) + bytes([15]) + struct.pack('<HH', tri, 1)
               + matrix(.5, 0, 0, .5, 7, 3) + b'\0' + b'\0')
    out += tag(75, struct.pack('<H', fnt) + font[2:]) + text(txt, fnt, font, 'Flash dog', 21)
    co, si = math.cos(math.radians(33)), math.sin(math.radians(33))
    for i, (cid, m, kw) in enumerate((
            (tri, matrix(1, 0, 0, 1, 107, 113), {}),
            (dsc, matrix(1, 0, 0, 1, 1911, 747), {}),
            (crv, matrix(1, 0, 0, 1, 2670, 290), {}),
            (hair, matrix(1, 0, 0, 1, 2707, 868), {}),
            (crv, matrix(.5, 0, 0, .5, 2707, 1530), {}),
            (grad, matrix(1, 0, 0, 1, 133, 1213), {}),
            (mor, matrix(1, 0, 0, 1, 1450, 1507), {'ratio': 32768}),
            (btn, matrix(1, 0, 0, 1, 3210, 1507), {}),
            (txt, matrix(1, 0, 0, 1, 107, 2707), {}),
            (hair, matrix(.4, .2, -.2, .4, 3010, 2210), {}),
            (tri, matrix(co, si, -si, co, 2907, 2310), {'alpha': 128}))):
        out += place(i + 1, cid, m, **kw)
    return out


def header(version, frames, tags, attrs=b''):
    """attrs: the FileAttributes tag, which Flash reads only when it is the first one."""
    b = a1.stage_rect(W, H) + struct.pack('<HH', 24 << 8, frames) + attrs + tag(9, b'\xff\xff\xff') + tags
    return b'FWS' + bytes([version]) + struct.pack('<I', len(b) + 8) + b


def avm1(d, scene=scene):
    # An mcl is not needed: the child itself says when it is there.
    script = (a1.call_method(a1.get_var('_root'), 'createEmptyMovieClip', 'holder', 100)
              + a1.set_member(a1.get_path('_root', 'holder'), '_x', 200)
              + a1.call_method(a1.get_path('_root', 'holder'), 'loadMovie', 'child.swf'))
    stop = a1.STOP + b'\0'
    (d / 'test.swf').write_bytes(header(8, 1, scene(1, 0) + tag(12, script + stop) + tag(1, b'') + tag(0, b'')))
    (d / 'child.swf').write_bytes(header(8, 1, scene(1, 3) + tag(12, a1.trace_str('child is there') + stop)
                                         + tag(1, b'') + tag(0, b'')))


def avm2(d, quality, scene=scene, compare=True):
    attrs = tag(69, struct.pack('<I', 8))
    m = abcasm.Movie(version=15, base='flash.display.MovieClip', name='Test')
    for s in ('loader', 'ticks'):
        m.slot(s)
    c = m.iinit
    if quality == 'low':
        c.get(0).op('getproperty', 'stage').push('low').op('setproperty', 'quality')
    c.get(0).op('findpropstrict', 'flash.display.Loader').op('constructprop', 'flash.display.Loader', 0)
    c.op('setproperty', 'loader')
    c.get(0).push(0).op('setproperty', 'ticks')
    c.get(0).op('getproperty', 'loader').push(200).op('setproperty', 'x')
    c.get(0).get(0).op('getproperty', 'loader').op('callpropvoid', 'addChild', 1)
    c.get(0).op('getproperty', 'loader').op('findpropstrict', 'flash.net.URLRequest').push('child.swf')
    c.op('constructprop', 'flash.net.URLRequest', 1).op('callpropvoid', 'load', 1)
    c.get(0).push('enterFrame').get(0).op('getproperty', 'tick').op('callpropvoid', 'addEventListener', 2)

    t = m.method('tick', params=1)    # locals: 1 event, 2 all, 3 left, 4 right
    t.get(0).op('getproperty', 'loader').op('getproperty', 'content').push(None).op('ifeq', 'end')
    t.get(0).get(0).op('getproperty', 'ticks').push(1).op('add').op('setproperty', 'ticks')
    t.get(0).op('getproperty', 'ticks').push(3).op('ifne', 'end')

    def bitmap(w, reg):
        t.op('findpropstrict', 'flash.display.BitmapData').push(w).push(H).push(False).push(0xFFFFFF)
        t.op('constructprop', 'flash.display.BitmapData', 4).set(reg)

    def new(name, *args):
        t.op('findpropstrict', name)
        for v in args:
            t.push(v)
        t.op('constructprop', name, len(args))
    t.trace('child is there')
    # At HIGH draw() of one shape at two places 200 px apart is not equal either
    # (a float in the CPU rasteriser, no matter of loading): LOW alone asks.
    # compare: the halves of draw() are equal in Flash (not with bitmap fills).
    if quality == 'low' and compare:
        bitmap(W, 2)
        t.get(2).get(0).op('callpropvoid', 'draw', 1)
        for reg, x in ((3, 0), (4, 200)):
            bitmap(200, reg)
            t.get(reg).get(2)
            new('flash.geom.Rectangle', x, 0, 200, H)
            new('flash.geom.Point', 0, 0)
            t.op('callpropvoid', 'copyPixels', 3)
        t.trace('halves of draw() differ:', lambda: t.get(3).get(4).op('callproperty', 'compare', 1))
    t.at('end').op('returnvoid')
    tags = scene(1, 0) + tag(82, struct.pack('<I', 1) + b'\0' + m.abc())
    tags += tag(76, struct.pack('<HH', 1, 0) + b'Test\0') + tag(1, b'') + tag(0, b'')
    (d / 'test.swf').write_bytes(header(15, 1, tags, attrs))
    child = abcasm.Movie(version=15, base='flash.display.MovieClip', name='Child')
    tags = scene(1, 3) + tag(82, struct.pack('<I', 1) + b'\0' + child.abc())
    tags += tag(76, struct.pack('<HH', 1, 0) + b'Child\0') + tag(1, b'') + tag(0, b'')
    (d / 'child.swf').write_bytes(header(15, 1, tags, attrs))


def halves(path):
    """The channels in which the right half differs from the left one."""
    from PIL import Image
    im = Image.open(path).convert('RGB')
    left, right = (im.crop((x, 0, x + 200, H)).tobytes() for x in (0, 200))
    return sum(a != b for a, b in zip(left, right))


def main():
    if sys.argv[1:2] == ['--halves']:
        counts = [halves(p) for p in sys.argv[2:]]
        for p, n in zip(sys.argv[2:], counts):
            print(p, n)
        sys.exit(any(counts))

    for quality in ('high', 'low'):
        for vm in (1, 2):
            out = DIR / f'avm{vm}_child_shapes_{quality}'
            out.mkdir(exist_ok=True)
            if vm == 1:
                avm1(out)
            else:
                avm2(out, quality)


if __name__ == '__main__':
    main()
