#!/usr/bin/env python3
"""Generates avm1_script_clips_{groups,looks,draw}_{low,high} and avm{1,2}_button_looks_{low,high} (s34 w3-script-clips).
Usage: script_clips.py [output dir]

Clips that a script makes inside a clip of the timeline. A cell is 40 x 40 px on a blue stage with yellow bands. Its holder has a red
ground (depth 1), a translucent green strip (2) and a small blue box (9).
*_groups_*  rows: ROWS, what the holder carries; columns: KINDS, how the clip was made and where it stands.
*_looks_*   columns: LOOKS, what the made clip carries itself; rows: made by createEmptyMovieClip or attachMovie, in a plain holder
            (rows 1, 2) and in one with LAYER at half alpha (3, 4).
*_draw_*    the holders of *_groups_* in a sprite that BitmapData.draw paints; the bitmaps are shown, the sprites stand off the stage.
avm*_button_looks_*  records of buttons with a blend mode (columns: MODES) or filters (last row); rows: see button_looks.
"""
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import group_alpha as g  # noqa: E402  (takes the output directory from the command line)

a1, cs, sp = g.a1, g.cs, g.sp
tag, put, sprite, call, path, var, alpha = g.tag, g.put, g.sprite, g.call, g.path, g.var, g.alpha
HELD = g.GROUNDS + put(9, g.SMALL)
BETWEEN = -16384 + 5
TINT = g.cxform((128, 256, 200, 256), (80, 0, 0, 0))
KINDS = ('created', 'attached', 'duplicated', 'created_between', 'attached_between', 'nested', 'bitmap')
ROWS = ('plain', 'alpha', 'tint', 'layer', 'layer_alpha', 'multiply', 'blur', 'cached', 'clip_depth', 'scroll', 'masked', 'deep', 'covered', 'root')
ROOT = '_root'


def put_member(o, name, *value):
    """o.name = value; value: a constant, or code."""
    v = value[0]
    return a1.set_member(o, name, v if isinstance(v, bytes) else a1.push(v))


def new(cls, *args):
    """new flash.a.B(args)"""
    *pkg, last = cls.split('.')
    return a1.push(*reversed(args), len(args)) + path(*pkg) + a1.push(last) + b'\x53'


def draw(o, rgb, pts):
    r = call(o, 'beginFill', rgb) + call(o, 'moveTo', *pts[-1])
    return r + b''.join(call(o, 'lineTo', x, y) for x, y in pts) + call(o, 'endFill')


SQUARE, TRIANGLE, LAST = g.square(22, 22, 3, 4), ((9, 8), (33, 14), (15, 31)), ((20, 3), (34, 26), (6, 24))


def make(kind, at, name='m', depth=5, between=BETWEEN, k='k'):
    """Code that makes the clip `name` in the clip at the path `at`."""
    o, n = path(*at), path(*at, name)
    if 'between' in kind:
        depth = between
    if kind == 'bitmap':   # a bitmap and a drawing under it
        r = call(o, 'createEmptyMovieClip', name, depth) + draw(n, 0xD23C1E, SQUARE) + a1.push('b')
        r += new('flash.display.BitmapData', 20, 16, True, -0x7F0055AB) + b'\x1d'
        return r + call(var('b'), 'fillRect', new('flash.geom.Rectangle', 3, 2, 9, 8), -0xFF0100) + call(n, 'attachBitmap', var('b'), 1)
    if kind.startswith('created'):
        r = call(o, 'createEmptyMovieClip', name, depth) + draw(n, 0xD23C1E, SQUARE)
        return r + call(n, 'createEmptyMovieClip', 'in', 1) + draw(path(*at, name, 'in'), 0x3CC878, TRIANGLE)
    if kind.startswith('attached'):
        return call(o, 'attachMovie', 'pair', name, depth)
    if kind == 'duplicated':   # of the placed clip `k`
        return call(path(*at, k), 'duplicateMovieClip', name, depth) + put_member(n, '_x', 8) + put_member(n, '_y', 6)
    # nested: a clip with an attached one, which holds a drawn one; the higher sibling is made first
    r = call(o, 'createEmptyMovieClip', name, depth)
    r += call(n, 'createEmptyMovieClip', 'top', 9) + draw(path(*at, name, 'top'), 0x7828A0, LAST) + put_member(path(*at, name, 'top'), '_alpha', 60)
    r += call(n, 'attachMovie', 'pair', 'low', 3)
    return r + call(path(*at, name, 'low'), 'createEmptyMovieClip', 'in', 1) + draw(path(*at, name, 'low', 'in'), 0xF0E040, g.square(9, 9, 12, 12))


def start(w, h):
    m = g.Movie(w, h)
    m.pair = m.sprite(put(1, g.A) + put(2, g.B))
    m.mask = m.sprite(put(1, g.MASK))
    m.t += tag(56, struct.pack('<HH', 1, m.pair) + b'pair\0')
    m.code = b''
    return m


def holder(m, row, kind, at, c, r, target=None):
    """Places the holder of one cell, and adds its script. `target`: collects the tags instead of the stage."""
    name = f'h{c}_{r}'
    x, y = 40 * c + 1, 40 * r + 2
    if row == 'root':   # no holder: the clip stands between two placed ones of the stage
        d = m.depth = m.depth + 4
        tags = put(d - 3, g.GROUND, x, y) + put(d - 2, m.pair, x, y, name='k' + name) + put(d, g.SMALL, x, y)
        m.code += make(kind, at, name, between=d - 1 - 16384, depth=d - 1 - 16384, k='k' + name)
        m.code += put_member(path(*at, name), '_x', x + 4) + put_member(path(*at, name), '_y', y + 2)
        return tags
    body = HELD + (put(4, m.pair, name='k') if kind == 'duplicated' else b'')
    kw = dict(cx=alpha(128) if row in ('alpha', 'layer_alpha') else TINT if row == 'tint' else None,
              blend=2 if row in ('layer', 'layer_alpha', 'deep') else 3 if row == 'multiply' else 0,
              filt=g.BLUR if row == 'blur' else b'', cab=row == 'cached')
    here = at + (name,)
    inside = here
    if row == 'deep':
        body = put(1, m.sprite(body), name='d')
        inside = here + ('d',)
    tags = b''
    if row == 'clip_depth':
        tags += put(m.depth + 1, g.MASK, 40 * c + 1, 40 * r + 2, clip=m.depth + 2)
        m.depth += 1
    m.depth += 1
    tags += put(m.depth, m.sprite(body), 40 * c + 1, 40 * r + 2, name=name, **kw)
    if row == 'covered':   # a later sibling of the holder
        m.depth += 1
        tags += put(m.depth, g.TB, 40 * c + 1, 40 * r + 2)
    if row == 'masked':
        m.depth += 1
        tags += put(m.depth, m.mask, 40 * c + 1, 40 * r + 2, name='q' + name)
        m.code += call(path(*here), 'setMask', path(*at, 'q' + name))
    if row == 'scroll':
        m.code += put_member(path(*here), 'scrollRect', new('flash.geom.Rectangle', 5, 6, 24, 25))
    m.code += make(kind, inside)
    return tags


def groups(name, quality):
    m = start(40 * len(KINDS), 40 * len(ROWS))
    for r, row in enumerate(ROWS):
        for c, kind in enumerate(KINDS):
            m.stage += holder(m, row, kind, (ROOT,), c, r)
    m.write(name, 1, quality, 8, m.code)


def look(m, what, at, name='m'):
    n, o = path(*at, name), path(*at)
    if isinstance(what, int):
        return put_member(n, 'blendMode', what)
    if what == 'layer_alpha':
        return put_member(n, 'blendMode', 2) + put_member(n, '_alpha', 50)
    if what == 'blur':
        return put_member(n, 'filters', new('flash.filters.BlurFilter', 4, 4, 1) + a1.push(1) + b'\x42')
    if what == 'cached':
        return put_member(n, 'cacheAsBitmap', True)
    if what == 'scroll':
        return put_member(n, 'scrollRect', new('flash.geom.Rectangle', 5, 6, 24, 25))
    if what == 'made_mask':       # both sides made
        q = path(*at, 'q')
        return call(o, 'createEmptyMovieClip', 'q', 8) + draw(q, 0, ((4, 3), (35, 12), (14, 33))) + call(n, 'setMask', q)
    if what == 'placed_mask':     # a placed clip masks a made one
        return call(n, 'setMask', path(*at, 'z'))
    # a made clip masks a placed one
    return call(path(*at, 'k'), 'setMask', n)


LOOKS = (3, 6, 11, 'layer_alpha', 'blur', 'cached', 'scroll', 'made_mask', 'placed_mask', 'masks')


def looks(name, quality):
    m = start(40 * len(LOOKS), 160)
    for r in range(4):
        for c, what in enumerate(LOOKS):
            body = HELD + (put(4, m.mask, name='z') if what == 'placed_mask' else put(4, m.pair, 6, 5, name='k') if what == 'masks' else b'')
            m.cell(c, r, m.sprite(body), name=f'h{c}_{r}', **(dict(blend=2, cx=alpha(128)) if r > 1 else {}))
            at = (ROOT, f'h{c}_{r}')
            m.code += make('attached' if r & 1 else 'created', at) + look(m, what, at)
    m.write(name, 1, quality, 8, m.code)


DRAWN = ('plain', 'alpha', 'layer', 'layer_alpha', 'multiply', 'masked')


def drawn(name, quality):
    m = start(40 * len(KINDS), 40 * len(DRAWN))
    tags = b''
    for r, row in enumerate(DRAWN):
        for c, kind in enumerate(KINDS):
            tags += holder(m, row, kind, (ROOT, 'all'), c, r)
    m.t += sprite(199, tags)
    m.stage += put(9000, 199, 0, 1000, name='all')
    m.code += a1.push('b') + new('flash.display.BitmapData', m.w, m.h, True, 0x60FFFFFF) + b'\x1d'
    m.code += call(var('b'), 'draw', path(ROOT, 'all')) + call(var(ROOT), 'createEmptyMovieClip', 'shown', 5)
    m.code += call(path(ROOT, 'shown'), 'attachBitmap', var('b'), 1)
    m.write(name, 1, quality, 8, m.code)


# ---------------------------------------------------------------- buttons
MODES = (2, 3, 4, 5, 6, 8, 11, 12, 13, 14)


def rec(depth, cid, x=0, y=0, cx=None, blend=0, filt=b''):
    d = bytes([15 | (16 if filt else 0) | (32 if blend else 0)]) + struct.pack('<HH', cid, depth) + g.move(x, y) + (cx or alpha(256))
    return d + filt + (bytes([blend]) if blend else b'')


def button(m, *records):
    m.cid += 1
    m.t += tag(34, struct.pack('<HBH', m.cid, 0, 0) + b''.join(records) + b'\0')
    return m.cid


FX = lambda v: struct.pack('<i', round(v * 65536))  # noqa: E731
GLOW = b'\x02' + bytes((255, 120, 0, 255)) + FX(6) + FX(6) + struct.pack('<h', 512) + b'\x21'
SHADOW = b'\x00' + bytes((0, 0, 0, 255)) + FX(4) + FX(4) + FX(.785398) + FX(5) + struct.pack('<h', 256) + b'\x21'
MATRIX = b'\x06' + struct.pack('<20f', .2, .9, 0, 0, 10, .8, .1, 0, 0, 0, .1, 0, .7, 0, 0, 0, 0, 0, 1, 0)
FILTERED = (
    dict(filt=g.BLUR), dict(filt=b'\1' + GLOW), dict(filt=b'\1' + SHADOW), dict(filt=b'\1' + MATRIX), dict(filt=b'\2' + g.BLUR[1:] + GLOW),
    dict(filt=g.BLUR, cx=alpha(128)), dict(filt=b'\1' + GLOW, cx=alpha(128)), dict(filt=g.BLUR, blend=2), dict(filt=b'\1' + SHADOW, blend=3),
    dict(filt=b'\1' + GLOW, cx=TINT))


def button_looks(name, vm, quality, version=13):
    m = start(400, 240)
    ground = rec(1, g.GROUND), rec(2, g.STRIP)
    for c, mode in enumerate(MODES):
        m.cell(c, 0, button(m, rec(1, g.A, blend=mode)))                                          # a shape alone, on the stage
        m.cell(c, 1, button(m, *ground, rec(3, m.pair, blend=mode)))                              # over other records
        m.cell(c, 2, button(m, *ground, rec(3, m.pair, blend=mode, cx=alpha(128))))
        m.cell(c, 3, m.sprite(put(1, g.HALF) + put(2, button(m, rec(1, g.SMALL), rec(2, m.pair, blend=mode)))), blend=2)   # in a LAYER
        m.cell(c, 4, button(m, *ground, rec(3, m.pair, **FILTERED[c])))
        m.cell(c, 5, button(m, *ground, rec(3, g.B if c & 1 else g.RAMP, **FILTERED[c])))
    m.write(name, vm, quality, version)


if __name__ == '__main__':
    for q in ('low', 'high'):
        groups(f'avm1_script_clips_groups_{q}', q)
        looks(f'avm1_script_clips_looks_{q}', q)
        drawn(f'avm1_script_clips_draw_{q}', q)
        for vm in (1, 2):
            button_looks(f'avm{vm}_button_looks_{q}', vm, q, 8 if vm == 1 else 13)
