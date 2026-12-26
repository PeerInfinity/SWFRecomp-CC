"""Scenes that show how Flash steps a curve down the rows: scene('one' | 'circles' | 'curves', version) -> SWF bytes.
one: 16 single quadratics, each closed by straight lines on its left, at 8 offsets in x and 8 in y (0 to 17 twips).
circles: circles of 8 quadratics, radii 10 to 40 px, at 10 offsets in x and 10 in y (0 to 18 twips).
curves: 240 quadratics that only go down, on whole px, from a fixed random sequence (session 33, w5-version-edges).
one and circles are the captured movies of session 34, pre-launch-oracles/circles/make_probes.py; black on white.
"""
import math
import random
import struct
import tempfile
from pathlib import Path

import avm1asm as A
import child_shapes as cs
from avm1asm import call_method as call, get_path as path, set_member

CURVES = [((300, 0), (300, 300)), ((0, 300), (300, 300)), ((200, 100), (300, 300)), ((100, 200), (300, 300)),
          ((400, 150), (0, 300)), ((200, 150), (0, 300)), ((500, 100), (100, 400)), ((50, 200), (0, 400)),
          ((166, 0), (283, 117)), ((166, 283), (0, 400)), ((331, 0), (565, 234)), ((117, 117), (117, 283)),
          ((333, 77), (411, 401)), ((7, 311), (413, 397)), ((250, 200), (250, 400)), ((600, 200), (200, 420))]
OFFSETS = (0, 3, 5, 7, 10, 13, 15, 17)


def px(t):
    v = t / 20
    return int(v) if v == int(v) else v


def clip(n, ops, x, y):
    c = 'c%d' % n
    s = call(path('_root'), 'createEmptyMovieClip', c, n)
    clip_ = path('_root', c)
    s += call(clip_, 'beginFill', 0, 100)
    for o in ops:   # (x, y, 0) = moveTo, (x, y) = lineTo, (cx, cy, x, y) = curveTo
        s += call(clip_, {2: 'lineTo', 3: 'moveTo', 4: 'curveTo'}[len(o)], *(px(v) for v in (o[:2] if len(o) == 3 else o)))
    return s + call(clip_, 'endFill') + set_member(clip_, '_x', px(x)) + set_member(clip_, '_y', px(y))


def circle(r):
    def pt(a, q):
        return round(q * math.cos(a)), round(q * math.sin(a))
    k = r / math.cos(math.pi / 8)
    return [pt(0, r) + (0,)] + [pt((i + .5) * math.pi / 4, k) + pt((i + 1) * math.pi / 4, r) for i in range(8)]


def clips(name):
    if name == 'circles':
        y = 0
        for r in (200, 300, 400, 500, 800):
            for ax in (0, 1):
                y += r + 60
                for i in range(10):
                    yield circle(r), 1000 + 1900 * i + (0 if ax else 2 * i), y + (2 * i if ax else 0)
                y += r + 40
        return
    for i, (c, e) in enumerate(CURVES):
        for j in range(16):
            k = OFFSETS[j % 8]
            yield ([(200, 0, 0), (200 + c[0], c[1], 200 + e[0], e[1]), (0, e[1]), (0, 0)],
                   200 + 1220 * j + (k if j < 8 else 0), 200 + 1200 * i + (k if j >= 8 else 0))


def curves():
    r = random.Random(33)
    for i in range(240):
        h, w = r.randint(3, 57), r.randint(-20, 20)
        yield i % 20 * 40, i // 20 * 50, min(h, 48), w, r.randint(-20, 20), r.randint(0, min(h, 48))


def movie(name, version):
    if name != 'curves':
        s = b''.join(clip(n, *c) for n, c in enumerate(clips(name), 1))
        with tempfile.TemporaryDirectory() as d:
            f = Path(d) / 'test.swf'
            A.swf_file(f, [A.do_action(set_member(path('_root'), '_quality', 'HIGH') + s + A.trace_str('ok') + A.STOP)],
                       w=1000, h=1000, version=version)
            return f.read_bytes()
    paths = []
    for x, y, h, w, cx, cy in curves():
        a, b, left = (x + 20) * 20, y * 20, (x + 1) * 20
        paths.append((1, 0, [(left, b), (a, b), (a + cx * 20, b + cy * 20, a + w * 20, b + h * 20), (left, b + h * 20), (left, b)]))
    b = A.stage_rect(800, 600) + struct.pack('<HH', 24 << 8, 1) + cs.tag(9, b'\xff' * 3)
    for i in range(12):   # one shape a row
        b += cs.shape(i + 1, paths[20 * i:20 * i + 20], [cs.solid(0, 0, 0)]) + cs.place(i + 1, i + 1, cs.matrix(1, 0, 0, 1, 0, 0))
    b += cs.tag(12, A.trace_str('drawn') + A.STOP + b'\0') + cs.tag(1, b'') + cs.tag(0, b'')
    return b'FWS' + bytes([version]) + struct.pack('<I', len(b) + 8) + b
