"""The scene of {avm1_root_edges_v05,avm1_root_edges_v08,avm2_root_edges_v15}_low, for a movie of any version and VM.

Each fixture's create_test_swf.py calls movie(). 400 x 300 px; the movie sets quality LOW in its own frame 1.
row 1  slanted fills whose edges cross rows at exactly half a px (slopes 1/2, 3/2, 5/2, both ways), and
       slopes of sixths and tenths, where a tie is one only if the slope is not cut to 16.16
row 2  hairlines and thick lines on the same slopes; curved strokes 1, 3 and 9 px wide
row 3  the fills of row 1 at a place of .5 px
row 4  curved fills; the gradient line of avm1_gradient_after_bitmap (DefineShape4)
"""
import struct

import abcasm
import avm1asm as a1
import child_shapes as cs
import fill_paints as fp

W, H = 400, 300


def px(*p):
    return tuple(round(20 * v) for v in p)


def scene():
    out, d = b'', 1
    slopes = [(10, 20), (30, 20), (50, 20), (-30, 20), (25, 30), (-35, 30), (9, 30), (-21, 30)]

    def put(cid, x, y):
        nonlocal out, d
        out += cs.place(d, cid, cs.matrix(1, 0, 0, 1, *px(x, y)))
        d += 1
    x = 40
    for i, (dx, dy) in enumerate(slopes):
        out += cs.shape(1 + i, [(1, 0, [px(0, 0), px(12, 0), px(12 + dx, dy), px(dx, dy), px(0, 0)])],
                        [cs.solid(200, 0, 40)])
        out += cs.shape(21 + i, [(0, 1, [px(0, 0), px(dx, dy)])], lines=[(20 if i % 2 else 100, (0, 0, 0))])
        put(1 + i, x, 10)
        put(21 + i, x, 70)
        put(1 + i, x + .5, 170.5)
        x += 46
    curves = [[px(0, 0), px(20, 3, 31, 27)], [px(0, 30), px(5, -9, 36, 11)], [px(0, 0), px(44, 14, 2, 30)]]
    x = 20
    for i, w in enumerate((20, 60, 180)):
        for j, c in enumerate(curves):
            cid = 41 + 3 * i + j
            out += cs.shape(cid, [(0, 1, c)], lines=[(w, (0, 90, 60))])
            put(cid, x, 120)
            x += 42
    x = 20
    for j, c in enumerate(curves):
        out += cs.shape(61 + j, [(1, 0, c + [c[0]])], [cs.solid(0, 60, 220)])
        put(61 + j, x, 220)
        x += 50
    line = struct.pack('<H', 300) + b'\x08\x00' + fp.ramp(0x10, (.035, 0, 0, .035, 600, 600), fp.RED_BLUE)
    out += fp.shape4(70, [(0, 0, 1, [(200, 1000), (600, 200), (1000, 1000)])], lines=[line], pad=200)
    put(70, 200, 220)
    return out


def movie(version, vm):
    if vm == 'avm1':
        # SetProperty(_root, 19 = _quality, "LOW"): SWF 4 opcodes
        code = a1.push('_root', 19, 'LOW') + b'\x23' + a1.STOP + b'\0'
        tags, attrs = scene() + cs.tag(12, a1.trace_str('drawn') + code), b''
        if version >= 8:
            attrs = cs.tag(69, struct.pack('<I', 0))
    else:
        attrs = cs.tag(69, struct.pack('<I', 8))
        m = abcasm.Movie(version=version, base='flash.display.MovieClip', name='Test')
        c = m.iinit
        # stage is null in the capture wrapper
        c.get(0).op('getproperty', 'stage').push(None).op('ifeq', 'none')
        c.get(0).op('getproperty', 'stage').push('low').op('setproperty', 'quality').at('none')
        c.trace('drawn')
        tags = scene() + cs.tag(82, struct.pack('<I', 1) + b'\0' + m.abc())
        tags += cs.tag(76, struct.pack('<HH', 1, 0) + b'Test\0')
    b = a1.stage_rect(W, H) + struct.pack('<HH', 24 << 8, 1) + attrs + cs.tag(9, b'\xff' * 3)
    b += tags + cs.tag(1, b'') + cs.tag(0, b'')
    return b'FWS' + bytes([version]) + struct.pack('<I', len(b) + 8) + b
