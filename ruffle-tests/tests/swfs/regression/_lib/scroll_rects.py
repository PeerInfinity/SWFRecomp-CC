#!/usr/bin/env python3
"""scrollRect in BitmapData.draw() and around text fields. From the root of SWFRecomp-CC:

    python3 ruffle-tests/tests/swfs/regression/_lib/scroll_rects.py ruffle-tests/tests/swfs/regression

writes test.swf of avm1_draw_scrollrect_edges, avm2_draw_scrollrect, avm1_scrollrect_text_{low,high} (one movie)
and avm1_attached_readback.

The two draw movies: cells of 64 x 56 px, 7 sources across for LOW, then MEDIUM; HIGH below; one matrix a row (MATS).
Each cell is an opaque bitmap (0x203050) that draw() painted, copied onto one bitmap on the stage.
Sources: A its own scrollRect (5, 6, 37, 26); B a holder with A at (3.4, 5.6); C with A turned 20 degrees;
D with a scrollRect of its own (2, 3, 40, 30) around A at (4.4, 4.4); E with A scaled by 1.3; F a clip with a
bordered field, scrollRect (3, 4, 25, 12); G a holder with F at (.3, .6). avm2 has an eighth, H: a Bitmap with a scrollRect.
The text movie: fields in clips with a scrollRect (3, 4, 40, 20), columns: embedded, device, device with a box, embedded
with a box; rows: clip on the root, in a holder at (.4, .6), turned 15 degrees, scaled by 1.3, no scrollRect on it but on its parent."""
import struct
import sys
import zlib
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import abcasm  # noqa: E402
import avm1asm as a  # noqa: E402
from avm1asm import call_method as call, get_path as path, get_var as var, push, set_member, set_var, tag  # noqa: E402

BW, BH, NAVY = 64, 56, 0x203050
MATS = [(1, 0, 0, 1, 2, 2), (1, 0, 0, 1, 2.3, 2.6), (1, 0, 0, 1, 2.7, 2.9), (1.3, 0, 0, 1.3, 1, 1),
        (.75, 0, 0, 1.25, 2, 2), (.9, .3, -.3, .9, 14, 2)]
QUALITIES = ('LOW', 'MEDIUM', 'HIGH')
RECT = {'A': (5, 6, 37, 26), 'D': (2, 3, 40, 30), 'F': (3, 4, 25, 12), 'H': (3, 4, 30, 20)}
HOLD = {'B': (3.4, 5.6, 0, 100), 'C': (18.0, 3.0, 20, 100), 'D': (4.4, 4.4, 0, 100), 'E': (2.0, 2.0, 0, 130)}
BLUE, RED, GREEN, YELLOW = 0x0066CC, 0xCC0000, 0x33CC33, 0xFFDD66


def font_tag():
    b = (HERE.parent / 'avm2_text_high/test.swf').read_bytes()
    d = b[8:] if b[:1] == b'F' else zlib.decompress(b[8:])
    p = (5 + 4 * (d[0] >> 3) + 7) // 8 + 4
    while True:
        h, = struct.unpack_from('<H', d, p)
        p += 2
        c, n = h >> 6, h & 63
        if n == 63:
            n, = struct.unpack_from('<I', d, p)
            p += 4
        if c == 75:
            return tag(75, d[p:p + n])
        p += n


def num(v):
    return float(v) if v != int(v) else int(v)


def cells(names):
    for q, quality in enumerate(QUALITIES):
        for r, m in enumerate(MATS):
            for s, name in enumerate(names):
                yield quality, name, m, (q % 2 * len(names) + s) * BW, (q // 2 * len(MATS) + r) * BH


def size(names):
    return 2 * len(names) * BW, 2 * len(MATS) * BH


# ---- AVM1
def new(cls, *args):
    p = cls.split('.')
    c = b''.join(push(v) for v in reversed(args)) + push(len(args))
    return c + path(*p[:-1]) + push(p[-1]) + b'\x53' if len(p) > 1 else c + push(cls) + b'\x40'


def poly(obj, rgb, *pts):
    c = call(obj, 'beginFill', rgb, 100) + call(obj, 'moveTo', *map(num, pts[0]))
    return c + b''.join(call(obj, 'lineTo', *map(num, p)) for p in (*pts[1:], pts[0])) + call(obj, 'endFill')


def box(w, h):
    return (0, 0), (w, 0), (w, h), (0, h)


def clip(parent, name, depth, x=0, y=0, turn=0, scale=100):
    c = call(path(*parent), 'createEmptyMovieClip', name, depth)
    p = path(*parent, name)
    for k, v, d in (('_x', x, 0), ('_y', y, 0), ('_rotation', turn, 0), ('_xscale', scale, 100), ('_yscale', scale, 100)):
        if v != d:
            c += set_member(p, k, num(v))
    return c


def scroll(p, r):
    return set_member(path(*p), 'scrollRect', new('flash.geom.Rectangle', *r))


def scene(p):
    return (poly(path(*p), BLUE, *box(60, 50)) + clip(p, 'red', 1, 20, 12) + poly(path(*p, 'red'), RED, *box(12, 14))
            + clip(p, 'tri', 2, 30.4, 20.7) + poly(path(*p, 'tri'), GREEN, (0, 0), (16, 3), (7, 17)))


def field(p, embed, back, name='t', w=40, h=24):
    f = path(*p, name)
    c = call(path(*p), 'createTextField', name, 9, 0, 0, w, h)
    c += set_var('fmt', new('TextFormat', 'ls' if embed else '_sans', 14, 0)) + set_member(f, 'embedFonts', embed)
    c += set_member(f, 'selectable', False) + call(f, 'setNewTextFormat', var('fmt')) + set_member(f, 'text', 'gOx')
    if back:
        c += set_member(f, 'background', True) + set_member(f, 'backgroundColor', YELLOW) + set_member(f, 'border', True)
    return c


def draw1(out):
    names, root = 'ABCDEFG', ('_root',)
    s = clip(root, 'A', 1) + scene(('_root', 'A')) + scroll(('_root', 'A'), RECT['A'])
    for i, (n, (x, y, turn, sc)) in enumerate(HOLD.items()):
        s += clip(root, n, 2 + i) + clip(('_root', n), 'k', 1, x, y, turn, sc) + scene(('_root', n, 'k'))
        s += scroll(('_root', n, 'k'), RECT['A']) + (scroll(('_root', n), RECT['D']) if n == 'D' else b'')
    s += clip(root, 'F', 10) + field(('_root', 'F'), True, True) + scroll(('_root', 'F'), RECT['F'])
    s += clip(root, 'G', 11) + clip(('_root', 'G'), 'k', 1, .3, .6) + field(('_root', 'G', 'k'), True, True)
    s += scroll(('_root', 'G', 'k'), RECT['F'])
    s += set_var('o', new('flash.display.BitmapData', *size(names), False, 0xFFFFFF))
    s += call(path('_root'), 'createEmptyMovieClip', 'sheet', 999) + call(path('_root', 'sheet'), 'attachBitmap', var('o'), 1)
    for q, n, m, x, y in cells(names):
        s += set_member(path('_root'), '_quality', q) + set_var('b', new('flash.display.BitmapData', BW, BH, False, NAVY))
        s += call(var('b'), 'draw', path('_root', n), new('flash.geom.Matrix', *map(num, m)))
        s += call(var('o'), 'copyPixels', var('b'), new('flash.geom.Rectangle', 0, 0, BW, BH), new('flash.geom.Point', x, y))
    s += b''.join(set_member(path('_root', n), '_visible', False) for n in names)
    s += set_member(path('_root'), '_quality', 'HIGH') + a.STOP
    a.swf_file(out / 'test.swf', [a.do_action(s)], w=size(names)[0], h=size(names)[1], prefix=font_tag())


def text1(out):
    s = b''
    for r in range(5):
        for c, (embed, back) in enumerate(((True, False), (False, False), (False, True), (True, True))):
            n, x, y = 'c%d%d' % (r, c), 20 + 90 * c, 14 + 60 * r
            p = ('_root', n)
            if r == 0:
                s += clip(('_root',), n, 10 * r + c + 1, x, y)
            else:
                s += clip(('_root',), n, 10 * r + c + 1, x + .4 * (r == 1), y + .6 * (r == 1))
                s += clip(p, 'k', 1, 0, 0, 15 * (r == 2), 130 if r == 3 else 100)
                p += ('k',)
            s += poly(path(*p), 0xAACCFF, *box(60, 40)) + field(p, embed, back)
            s += scroll(p[:-1] if r == 4 else p, (3, 4, 40, 20))
    a.swf_file(out / 'test.swf', [a.do_action(s), a.do_action(a.STOP)], w=380, h=320, prefix=font_tag())


def readback1(out):
    pre = a.define_shape_rect(1, 60, 50, (0, 102, 204)) + a.define_sprite(2, [a.place_object2(1, 1, tx=0, ty=0)])
    pre += tag(56, struct.pack('<HH', 1, 2) + b'spr\0')
    s = call(path('_root'), 'attachMovie', 'spr', 'at', 1) + call(path('_root'), 'createEmptyMovieClip', 'em', 2)
    props = [('blendMode', 'multiply'), ('cacheAsBitmap', True), ('opaqueBackground', 0x336699), ('scrollRect', None), ('filters', None)]
    for n in ('tl', 'at', 'em'):
        for k, v in props:
            s += a.trace_expr(n + '.' + k + ' ', path('_root', n, k))
        for k, v in props[:3]:
            s += set_member(path('_root', n), k, v) + a.trace_expr(n + '.' + k + ' set ', path('_root', n, k))
        for k, v in props[:3]:
            s += set_member(path('_root', n), k, b'\x96\x01\x00\x03') + a.trace_expr(n + '.' + k + ' undefined ', path('_root', n, k))
    a.swf_file(out / 'test.swf', [a.place_object2(5, 2, name='tl', tx=0, ty=0) + a.do_action(s + a.STOP)], prefix=pre)


# ---- AVM2
def draw2(out):
    names = 'ABCDEFGH'
    m = abcasm.Movie(version=15, base='flash.display.MovieClip')
    c, TF, FMT, BMP, OUT = m.iinit, 2, 3, 4, 5
    at = {n: 10 + i for i, n in enumerate(names)}

    def make(cls, *args):
        c.op('findpropstrict', cls)
        for v in args:
            c.push(v)
        c.op('constructprop', cls, len(args)).op('coerce_a')

    def poly2(o, rgb, *pts):
        def g(op, *v):
            c.get(o).op('getproperty', 'graphics')
            for k in v:
                c.push(num(k))
            c.op('callpropvoid', op, len(v))
        g('beginFill', rgb), g('moveTo', *pts[0])
        for p in (*pts[1:], pts[0]):
            g('lineTo', *p)
        g('endFill')

    def sprite(reg, parent=None, x=0, y=0, turn=0, sc=100):
        make('flash.display.Sprite')
        c.set(reg)
        for k, v, d in (('x', x, 0), ('y', y, 0), ('rotation', turn, 0), ('scaleX', sc / 100, 1), ('scaleY', sc / 100, 1)):
            if v != d:
                c.get(reg).push(num(v)).op('setproperty', k)
        if parent is not None:
            c.get(parent).get(reg).op('callpropvoid', 'addChild', 1)

    def scroll2(reg, r):
        c.get(reg)
        make('flash.geom.Rectangle', *r)
        c.op('setproperty', 'scrollRect')

    def scene2(reg):
        poly2(reg, BLUE, *box(60, 50))
        sprite(30, reg, 20, 12), poly2(30, RED, *box(12, 14))
        sprite(31, reg, 30.4, 20.7), poly2(31, GREEN, (0, 0), (16, 3), (7, 17))

    def field2(reg):
        make('flash.text.TextField')
        c.set(TF)
        make('flash.text.TextFormat', 'ls', 14, 0)
        c.set(FMT)
        for k, v in (('embedFonts', True), ('selectable', False), ('width', 40), ('height', 24),
                     ('background', True), ('backgroundColor', YELLOW), ('border', True)):
            c.get(TF).push(v).op('setproperty', k)
        c.get(TF).get(FMT).op('setproperty', 'defaultTextFormat').get(TF).push('gOx').op('setproperty', 'text')
        c.get(reg).get(TF).op('callpropvoid', 'addChild', 1)

    sprite(at['A']), scene2(at['A']), scroll2(at['A'], RECT['A'])
    for n, h in HOLD.items():
        sprite(at[n]), sprite(32, at[n], *h), scene2(32), scroll2(32, RECT['A'])
        if n == 'D':
            scroll2(at[n], RECT['D'])
    sprite(at['F']), field2(at['F']), scroll2(at['F'], RECT['F'])
    sprite(at['G']), sprite(32, at['G'], .3, .6), field2(32), scroll2(32, RECT['F'])
    make('flash.display.BitmapData', 50, 40, False, BLUE)
    c.set(BMP).get(BMP)
    make('flash.geom.Rectangle', 12, 10, 12, 14)
    c.push(RED).op('callpropvoid', 'fillRect', 2)
    c.op('findpropstrict', 'flash.display.Bitmap').get(BMP).op('constructprop', 'flash.display.Bitmap', 1).op('coerce_a').set(at['H'])
    scroll2(at['H'], RECT['H'])
    make('flash.display.BitmapData', *size(names), False, 0xFFFFFF)
    c.set(OUT).get(0).op('findpropstrict', 'flash.display.Bitmap').get(OUT).op('constructprop', 'flash.display.Bitmap', 1)
    c.op('callpropvoid', 'addChild', 1)
    for q, n, mat, x, y in cells(names):
        c.get(0).op('getproperty', 'stage').push(q.lower()).op('setproperty', 'quality')
        make('flash.display.BitmapData', BW, BH, False, NAVY)
        c.set(BMP).get(BMP).get(at[n])
        make('flash.geom.Matrix', *map(num, mat))
        c.op('callpropvoid', 'draw', 2).get(OUT).get(BMP)
        make('flash.geom.Rectangle', 0, 0, BW, BH)
        make('flash.geom.Point', x, y)
        c.op('callpropvoid', 'copyPixels', 3)
    c.get(0).op('getproperty', 'stage').push('high').op('setproperty', 'quality')
    b = a.stage_rect(*size(names)) + struct.pack('<HH', 30 << 8, 1) + tag(69, struct.pack('<I', 8)) + tag(9, b'\xff\xff\xff') + font_tag()
    b += tag(82, struct.pack('<I', 1) + b'\0' + m.abc()) + tag(76, struct.pack('<HH', 1, 0) + b'Test\0') + a.show_frame() + a.end_tag()
    (out / 'test.swf').write_bytes(b'FWS' + bytes([15]) + struct.pack('<I', len(b) + 8) + b)


for name, build in (('avm1_draw_scrollrect_edges', draw1), ('avm2_draw_scrollrect', draw2), ('avm1_scrollrect_text_low', text1),
                    ('avm1_scrollrect_text_high', text1), ('avm1_attached_readback', readback1)):
    d = Path(sys.argv[1]) / name
    d.mkdir(exist_ok=True, parents=True)
    build(d)
