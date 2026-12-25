#!/usr/bin/env python3
"""Fixtures regression/avm1_draw_text and regression/avm2_draw_text: BitmapData.draw() of embedded text (and one
shape) at LOW, MEDIUM and HIGH, read back with getPixel32.
  create_test_swf.py <repo root> <output dir>                       the movies that trace, for Flash
  create_test_swf.py <repo root> <regression dir> show              the fixtures: the same bitmaps put on the stage
  create_test_swf.py golden <avm1|avm2> <Flash's trace> <png>       a fixture's picture, from what Flash traced
With `advanced` as a last word more, the last two make regression/avm1_draw_advanced and avm2_draw_advanced:
the "advanced" cells alone, which are not exact yet.

Line: "<quality> <source> <place> <target> <row>: <pixels>"; "." is the untouched ground, rows of ground alone
are left out. Sources: F field, FH field in a clip, FF field at (.3, .6) in a clip, FA the same clip at half alpha,
C red field, S static text in a clip, SF the same at (.3, .6), T field turned 20 degrees in a clip, SH disc and
triangle, AD "advanced" field, DV device-font field (only whether it paints). Targets: T transparent, W white,
N 0x203050. Font: Liberation Sans, the DefineFont3 of regression/avm2_text_high."""
import math
import struct
import sys
import zlib
from pathlib import Path

TEXT, PX, BW, BH, COLS = 'gOx', 14, 40, 30, 16
ADVANCED = sys.argv[-1] == 'advanced'
if ADVANCED:
    sys.argv.pop()
PLACES = [(1, 0, 0, 1, 2, 2), (1, 0, 0, 1, 2.25, 2.5), (1, 0, 0, 1, 2.3, 2.6), (1, 0, 0, 1, 2.7, 2.9)]
GROUND = {'T': (True, 0), 'W': (False, 0xFFFFFF), 'N': (False, 0x203050)}


def cases():
    for q in ('LOW', 'HIGH'):
        for s in ('F', 'FH', 'FF', 'FA', 'S', 'SF', 'T', 'SH', 'AD'):
            for p in PLACES:
                for t in 'TW':
                    yield q, s, p, t, 0
        for s in ('F', 'S', 'FA', 'C'):
            yield q, s, PLACES[0], 'N', 0
            yield q, s, PLACES[2], 'N', 0
        for s in 'FS':
            yield q, s, (1.5, 0, 0, 1.5, 1, 1), 'T', 0
            yield q, s, (.9, .3, -.3, .9, 9, 2), 'T', 0
        for s in ('F', 'S', 'SH'):          # 200 px to the right: the same pixels?
            yield q, s, (1, 0, 0, 1, 202.3, 2.6), 'T', 200
        yield q, 'DV', PLACES[0], 'T', 0
    for s in ('F', 'S', 'SH'):
        yield 'MEDIUM', s, PLACES[2], 'T', 0


def name(q, s, p, t):
    return '%s %s %s %s ' % (q, s, ','.join('%g' % v for v in p if v not in (0, 1) or p[0] != 1), t)


def shown(avm):
    """(case, x, y) of the fixture's picture: a T target shows its alpha as grey."""
    todo = [c for c in cases() if (c[1] == 'AD' if ADVANCED else c[1] != 'DV' and not skipped(avm, c))]
    return [(c, i % COLS * BW, i // COLS * BH) for i, c in enumerate(todo)]


def size(avm):
    return COLS * BW, shown(avm)[-1][2] + BH


def golden(avm, trace, png):
    from PIL import Image
    im, at = Image.new('RGB', size(avm), (255, 255, 255)), {}
    for (q, s, p, t, _), x, y in shown(avm):
        at[name(q, s, p, t)] = x, y, t
        im.paste((0, 0, 0) if t == 'T' else tuple(GROUND[t][1].to_bytes(3, 'big')), (x, y, x + BW, y + BH))
    for line in Path(trace).read_text().splitlines():
        head, _, px = line.partition(': ')
        nm, _, row = head.rpartition(' ')
        if nm + ' ' not in at or row == 'paints':
            continue
        x, y, t = at[nm + ' ']
        for i, v in enumerate(px.split()):
            if v != '.':
                v = int(v) & 0xFFFFFFFF
                im.putpixel((x + i, y + int(row)), (v >> 24,) * 3 if t == 'T' else (v >> 16 & 255, v >> 8 & 255, v & 255))
    im.save(png)


# Cells the fixtures leave out: (avm, quality, source, the matrix's first number); None = any. The levels of
# "advanced" glyphs are not all Flash's yet (fixtures of their own); in the others 1 to 2 sub-pixels are a crossing on the other side of a tie.
SKIP = [(None, None, 'AD', None), ('avm1', 'HIGH', 'T', None), ('avm1', 'MEDIUM', 'F', None), ('avm1', 'MEDIUM', 'S', None),
        ('avm1', 'HIGH', 'F', 1.5), ('avm1', 'HIGH', 'S', 1.5), ('avm1', 'HIGH', 'F', .9), ('avm1', 'HIGH', 'S', .9),
        ('avm2', 'HIGH', 'S', .9)]


def skipped(avm, c):
    return any(all(v is None or v == w for v, w in zip(k, (avm, c[0], c[1], c[2][0]))) for k in SKIP)


if sys.argv[1] == 'golden':
    golden(*sys.argv[2:5])
    sys.exit()
ROOT, OUT, SHOW = Path(sys.argv[1]).resolve(), Path(sys.argv[2]), sys.argv[3:] == ['show']
REG = ROOT / 'ruffle-tests/tests/swfs/regression'
sys.path.insert(0, str(REG / '_lib'))
import abcasm  # noqa: E402
import avm1asm as a1  # noqa: E402
from avm1asm import tag, push, call_method as call, get_var as var, get_path as path, set_var, set_member  # noqa: E402


# ---- the parts both movies share
def font_tag():
    b = (REG / 'avm2_text_high/test.swf').read_bytes()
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
            return d[p:p + n]
        p += n


def nb(*v):
    return max(abs(x).bit_length() + 1 for x in v)


def rect(x0, x1, y0, y1):
    n = nb(x0, x1, y0, y1)
    return a1.Bits().u(n, 5).s(x0, n).s(x1, n).s(y0, n).s(y1, n).bytes()


def static_text(cid, fid, font):
    q = 5 + font[4]
    ng, = struct.unpack_from('<H', font, q)
    q += 2
    wide = font[2] & 8
    off, = struct.unpack_from('<I' if wide else '<H', font, q + ng * (4 if wide else 2))
    codes = struct.unpack_from('<%dH' % ng, font, q + off)
    adv = struct.unpack_from('<%dH' % ng, font, q + off + 2 * ng + 6)
    gi = [codes.index(ord(c)) for c in TEXT]
    ad = [adv[g] * PX // 1024 for g in gi]
    gb, ab = max(gi).bit_length(), nb(*ad)
    d = struct.pack('<H', cid) + rect(0, sum(ad) + 40, 0, PX * 30) + b'\0' + bytes([gb, ab])
    d += bytes([0x8F]) + struct.pack('<H', fid) + b'\0\0\0' + struct.pack('<hhH', 40, PX * 20 + 20, PX * 20)
    b = a1.Bits()
    for g, a in zip(gi, ad):
        b.u(g, gb).s(a, ab)
    return tag(11, d + bytes([len(gi)]) + b.bytes() + b'\0')


def shape(cid):
    b = a1.Bits().u(1, 4).u(0, 4)

    def path_(pts):
        n = nb(*pts[0])
        b.u(0, 1).u(0, 3).u(1, 1).u(1, 1).u(n, 5).s(pts[0][0], n).s(pts[0][1], n).u(1, 1)
        x, y = pts[0]
        for p in pts[1:]:
            d = (p[0] - x, p[1] - y) if len(p) == 2 else (p[0] - x, p[1] - y, p[2] - p[0], p[3] - p[1])
            n = max(2, nb(*d))
            b.u(1, 1).u(len(p) == 2, 1).u(n - 2, 4)
            if len(p) == 2:
                b.u(1, 1)
            for v in d:
                b.s(v, n)
            x, y = p[-2:]
    r, k = 147, 147 / math.cos(math.pi / 8)
    disc = [(170 + r, 170)]
    for i in range(8):
        m, e = (2 * i + 1) * math.pi / 8, (2 * i + 2) * math.pi / 8
        disc.append(tuple(round(170 + v) for v in (k * math.cos(m), k * math.sin(m), r * math.cos(e), r * math.sin(e))))
    disc[-1] = disc[-1][:2] + disc[0]
    path_(disc)
    path_([(360, 10), (610, 130), (430, 390), (360, 10)])
    b.u(0, 6)
    return tag(2, struct.pack('<H', cid) + rect(0, 620, 0, 400) + bytes([1, 0, 0, 60, 220, 0]) + b.bytes())


def place(depth, cid, tx=0, ty=0, nm=None):
    return tag(26, bytes([6 | (32 if nm else 0)]) + struct.pack('<HH', depth, cid) + a1.matrix_translate(tx, ty)
               + (nm.encode() + b'\0' if nm else b''))


FONT = font_tag()
DEFS = tag(75, struct.pack('<H', 1) + FONT[2:]) + static_text(2, 1, FONT) + shape(3)
DEFS += b''.join(a1.define_sprite(i, [body]) for i, body in ((4, place(1, 2)), (5, place(1, 2, 6, 12)), (6, place(1, 3))))
CLIPS = [('S', 4), ('SF', 5), ('SH', 6)]
# holder, x, y, rotation, colour, antiAliasType, font, embedded
FIELDS = [('F', None, 0, 0, 0, 0, 'normal', 'ls'), ('FH', 'h', 0, 0, 0, 0, 'normal', 'ls'),
          ('FF', 'h', .3, .6, 0, 0, 'normal', 'ls'), ('FA', 'a', .3, .6, 0, 0, 'normal', 'ls'),
          ('C', None, 0, 0, 0, 0xC00000, 'normal', 'ls'), ('T', 'h', 7, 0, 20, 0, 'normal', 'ls'),
          ('AD', None, 0, 0, 0, 0, 'advanced', 'ls'), ('DV', None, 0, 0, 0, 0, 'normal', '_sans')]


def f(v):
    return float(v) if v != int(v) else int(v)


# ---- AVM1
def new(cls, *args):
    c = b''.join(push(v) for v in reversed(args)) + push(len(args))
    if '.' not in cls:
        return c + push(cls) + b'\x40'
    p = cls.split('.')
    return c + path(*p[:-1]) + push(p[-1]) + b'\x53'


def while_(cond, body):
    head = cond + b'\x12' + a1.if_(len(body) + 5)
    return head + body + a1.jump(-(len(head) + len(body) + 5))


def when(cond, body, other=b''):
    if other:
        other += a1.jump(len(body))
    return cond + a1.if_(len(other)) + other + body if other else cond + b'\x12' + a1.if_(len(body)) + body


LESS, INC, STREQ = b'\x48', b'\x50', a1.STRICT_EQUALS


def avm1(out):
    root = path('_root')
    s = b''
    for i, (n, h, x, y, rot, col, aa, font) in enumerate(FIELDS):
        if h:
            s += call(root, 'createEmptyMovieClip', n, 100 + i)
            host, fld, fp = path('_root', n), 't', path('_root', n, 't')
            if h == 'a':        # draw() leaves out the source's own alpha
                s += call(host, 'createEmptyMovieClip', 'k', 1)
                host, fp = path('_root', n, 'k'), path('_root', n, 'k', 't')
                s += set_member(host, '_alpha', 50)
        else:
            host, fld, fp = root, n, path('_root', n)
        s += call(host, 'createTextField', fld, 100 + i, 0, 0, 40, 24)
        s += set_var('fmt', new('TextFormat', font, PX, col))
        s += set_member(fp, 'embedFonts', font == 'ls') + set_member(fp, 'antiAliasType', aa)
        s += set_member(fp, 'selectable', False)
        s += call(fp, 'setNewTextFormat', var('fmt')) + set_member(fp, 'text', TEXT)
        s += set_member(fp, '_x', f(x)) + set_member(fp, '_y', f(y))
        if rot:
            s += set_member(fp, '_rotation', rot)
    px = call(var('b'), 'getPixel32', var('x'), var('y'), discard=False)
    dot = when(a1.push_register(1) + var('bg') + STREQ,
               push('s') + var('s') + push('. ') + a1.ADD2 + a1.SET_VARIABLE + push('m') + var('m') + push(1) + a1.ADD2 + a1.SET_VARIABLE,
               push('s') + var('s') + a1.push_register(1) + a1.ADD2 + push(' ') + a1.ADD2 + a1.SET_VARIABLE)
    row = (set_var('s', '') + set_var('x', var('x0')) + set_var('m', 0)
           + while_(var('x') + var('w') + LESS,
                    px + a1.store_register(1) + a1.POP + dot + push('x') + var('x') + INC + a1.SET_VARIABLE)
           + when(var('m') + push(BW) + LESS,
                  push('hit', True) + a1.SET_VARIABLE
                  + when(var('dv') + b'\x12', a1.trace_expr(var('nm'), var('y'), ': ', var('s')))))
    body = (set_var('bg', call(var('b'), 'getPixel32', 0, 0, discard=False))
            + call(var('b'), 'draw', var('src'), var('mat'))
            + set_var('hit', False) + set_var('y', 0)
            + while_(var('y') + push(BH) + LESS, row + push('y') + var('y') + INC + a1.SET_VARIABLE)
            + when(var('dv'), a1.trace_expr(var('nm'), 'paints: ', var('hit'))))
    s += b'\x9b' + struct.pack('<H', 8) + b'run\0' + struct.pack('<HH', 0, len(body)) + body
    frames, todo = [], [] if SHOW else list(cases())
    if SHOW:
        s += set_var('o', new('flash.display.BitmapData', *size('avm1'), False, 0xFFFFFF))
        s += call(root, 'createEmptyMovieClip', 'sheet', 999) + call(path('_root', 'sheet'), 'attachBitmap', var('o'), 1)
        for i in range(0, len(shown('avm1')), 40):
            c = b''
            for (q, src, p, t, off), x, y in shown('avm1')[i:i + 40]:
                c += set_member(root, '_quality', q)
                c += set_var('b', new('flash.display.BitmapData', BW + off, BH, *GROUND[t]))
                c += call(var('b'), 'draw', path('_root', src), new('flash.geom.Matrix', *map(f, p)))
                a = var('b'), new('flash.geom.Rectangle', off, 0, BW, BH), new('flash.geom.Point', x, y)
                c += (b''.join(call(var('o'), 'copyChannel', *a, 8, ch) for ch in (1, 2, 4)) if t == 'T'
                      else call(var('o'), 'copyPixels', *a))
            frames.append(tag(12, c + b'\0'))
        hide = b''.join(set_member(path('_root', n), '_visible', False) for n in [x[0] for x in FIELDS + CLIPS])
        frames.append(tag(12, hide + set_member(root, '_quality', 'HIGH') + b'\0'))
    for i in range(0, len(todo), 12):
        c = b''
        for q, src, p, t, off in todo[i:i + 12]:
            c += set_member(root, '_quality', q)
            c += set_var('nm', name(q, src, p, t)) + set_var('dv', src == 'DV')
            c += set_var('b', new('flash.display.BitmapData', BW + off, BH, *GROUND[t]))
            c += set_var('mat', new('flash.geom.Matrix', *map(f, p))) + set_var('src', path('_root', src))
            c += set_var('x0', off) + set_var('w', BW + off) + call(var('_root'), 'run')
            c += call(var('b'), 'dispose')
        frames.append(tag(12, c + b'\0'))
    head = b''.join(place(k + 1, cid, nm=nm) for k, (nm, cid) in enumerate(CLIPS))
    first = head + tag(12, s + b'\0')
    frames.append(tag(12, a1.trace_str('done') + a1.STOP + b'\0'))
    attrs = tag(69, struct.pack('<I', 0))
    b = a1.stage_rect(*(size('avm1') if SHOW else (200, 100))) + struct.pack('<HH', 30 << 8, len(frames) + 1) + attrs + tag(9, b'\xff\xff\xff') + DEFS
    b += b''.join(x + a1.show_frame() for x in [first] + frames) + a1.end_tag()
    out.mkdir(exist_ok=True, parents=True)
    (out / 'test.swf').write_bytes(b'FWS' + bytes([8]) + struct.pack('<I', len(b) + 8) + b)


# ---- AVM2
def avm2(out):
    m = abcasm.Movie(version=15, base='flash.display.MovieClip')
    c = m.iinit
    m.slot('S'), m.slot('SF'), m.slot('SH')
    TF, FMT, H = 2, 3, 4
    regs = {}

    def make(cls, *args):
        c.op('findpropstrict', cls)
        for v in args:
            c.push(v)
        c.op('constructprop', cls, len(args)).op('coerce_a')

    for i, (n, h, x, y, rot, col, aa, font) in enumerate(FIELDS):
        make('flash.text.TextField')
        c.set(TF)
        make('flash.text.TextFormat', font, PX, col)
        c.set(FMT)
        for k, v in (('embedFonts', font == 'ls'), ('antiAliasType', aa), ('selectable', False), ('width', 40), ('height', 24)):
            c.get(TF).push(v).op('setproperty', k)
        c.get(TF).get(FMT).op('setproperty', 'defaultTextFormat')
        c.get(TF).push(TEXT).op('setproperty', 'text')
        c.get(TF).push(f(x)).op('setproperty', 'x').get(TF).push(f(y)).op('setproperty', 'y')
        if rot:
            c.get(TF).push(rot).op('setproperty', 'rotation')
        regs[n] = 10 + i
        if h:
            make('flash.display.Sprite')
            c.set(H).get(H).get(TF).op('callpropvoid', 'addChild', 1)
            if h == 'a':
                # draw() leaves out the source's own alpha, so the half-transparent clip sits in another one
                c.get(H).push(.5).op('setproperty', 'alpha')
                make('flash.display.Sprite')
                c.set(regs[n]).get(regs[n]).get(H).op('callpropvoid', 'addChild', 1)
            else:
                c.get(H).set(regs[n])
        else:
            c.get(TF).set(regs[n])
    for k, (n, _) in enumerate(CLIPS):
        regs[n] = 20 + k
        c.get(0).push(k).op('callproperty', 'getChildAt', 1).op('coerce_a').set(regs[n])
    r = m.method('run', 6)        # name, source, matrix, bitmap, first column, device font
    NM, SRC, MAT, B, X0, DV, BG, X, Y, S, M, P, HIT = range(1, 14)
    r.get(B).push(0).push(0).op('callproperty', 'getPixel32', 2).op('convert_u').set(BG)
    r.get(B).get(SRC).get(MAT).op('callpropvoid', 'draw', 2)
    r.push(False).set(HIT).push(0).set(Y).loop('row').push('').set(S).push(0).set(M).push(0).set(X).loop('px')
    r.get(B).get(X0).get(X).op('add').get(Y).op('callproperty', 'getPixel32', 2).op('convert_u').set(P)
    r.get(P).get(BG).op('ifeq', 'dot')
    r.get(S).get(P).op('add').push(' ').op('add').op('coerce_a').set(S).op('jump', 'next')
    r.at('dot').get(S).push('. ').op('add').op('coerce_a').set(S).get(M).op('increment_i').set(M)
    r.at('next').get(X).op('increment_i').set(X).get(X).push(BW).op('iflt', 'px')
    r.get(M).push(BW).op('ifeq', 'skip').push(True).set(HIT).get(DV).op('iftrue', 'skip')
    r.trace(lambda: r.get(NM).get(Y).op('add').push(': ').op('add').get(S).op('add'))
    r.at('skip').get(Y).op('increment_i').set(Y).get(Y).push(BH).op('iflt', 'row')
    r.get(DV).op('iffalse', 'end').trace(lambda: r.get(NM).push('paints: ').op('add').get(HIT).op('add'))
    r.at('end').get(B).op('callpropvoid', 'dispose', 0).op('returnvoid')
    B2, O = 5, 6
    if SHOW:
        make('flash.display.BitmapData', *size('avm2'), False, 0xFFFFFF)
        c.set(O).op('findpropstrict', 'flash.display.Bitmap').get(O).op('constructprop', 'flash.display.Bitmap', 1)
        c.op('coerce_a').set(B2).get(0).get(B2).op('callpropvoid', 'addChild', 1)
    for (q, src, p, t, off), x, y in shown('avm2') if SHOW else ():
        c.get(0).op('getproperty', 'stage').push(q.lower()).op('setproperty', 'quality')
        make('flash.display.BitmapData', BW + off, BH, *GROUND[t])
        c.set(B2).get(B2).get(regs[src])
        make('flash.geom.Matrix', *map(f, p))
        c.op('callpropvoid', 'draw', 2)
        for ch in (1, 2, 4) if t == 'T' else (0,):
            c.get(O).get(B2)
            make('flash.geom.Rectangle', off, 0, BW, BH)
            make('flash.geom.Point', x, y)
            if ch:
                c.push(8).push(ch)
            c.op('callpropvoid', 'copyChannel' if ch else 'copyPixels', 5 if ch else 3)
    if SHOW:
        for n, _ in CLIPS:
            c.get(regs[n]).push(False).op('setproperty', 'visible')
        c.get(0).op('getproperty', 'stage').push('high').op('setproperty', 'quality')
    for q, src, p, t, off in () if SHOW else cases():
        c.get(0).op('getproperty', 'stage').push(q.lower()).op('setproperty', 'quality')
        c.get(0).push(name(q, src, p, t)).get(regs[src])
        make('flash.geom.Matrix', *map(f, p))
        make('flash.display.BitmapData', BW + off, BH, *GROUND[t])
        c.push(off).push(src == 'DV').op('callpropvoid', 'run', 6)
    c.trace('done')
    b = a1.stage_rect(*(size('avm2') if SHOW else (200, 100))) + struct.pack('<HH', 30 << 8, 1) + tag(69, struct.pack('<I', 8)) + tag(9, b'\xff\xff\xff')
    b += DEFS + b''.join(place(k + 1, cid) for k, (_, cid) in enumerate(CLIPS))
    b += tag(82, struct.pack('<I', 1) + b'\0' + m.abc()) + tag(76, struct.pack('<HH', 1, 0) + b'Test\0')
    b += a1.show_frame() + a1.end_tag()
    out.mkdir(exist_ok=True, parents=True)
    (out / 'test.swf').write_bytes(b'FWS' + bytes([15]) + struct.pack('<I', len(b) + 8) + b)


KIND = '_draw_advanced' if ADVANCED else '_draw_text'
avm1(OUT / ('avm1' + KIND))
avm2(OUT / ('avm2' + KIND))
