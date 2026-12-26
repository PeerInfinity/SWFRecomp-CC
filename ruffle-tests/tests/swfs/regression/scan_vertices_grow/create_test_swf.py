"""The dynamic vertex buffer grows inside a frame (render_webgpu.c, dyn_vtx_*).

python3 create_test_swf.py            writes test.swf, output.txt and the expected pictures here
python3 create_test_swf.py --probe F  writes the probe movie F: 1300 x 1030, the combs narrow, side by side
                                      and in many colours (no expected picture; compare two builds)

320 x 240, no scripts but one trace. Frame 1 is small. Frame 2 places 175 shapes, frame 3 250 more, each a comb
of 8 slanted bars 200 px high. The HIGH scan writes about 1,600 rows of band data for each, so frame 2 needs
more than 262,144 vertices (what the buffer starts with) and frame 3 more than twice as many. Frame 4 takes the
last 250 away, frame 5 is the first again.

The picture is known without a player. The combs are red and lie on a red block that is painted first, so they
change nothing unless one is drawn wrong. Left of the block are tiles on whole pixels at depths below the combs,
right of it tiles above them: drawn before the buffer grows, and after it. A few tiles sit between two combs.

The harness draws a frame again to take its picture, so the pictures here are of a buffer that HAS grown. To see
the frame that grows: SWFRECOMP_EXTRA_DEFINES="-DDYN_VTX_REGROW" (render_webgpu.c).
"""
import pathlib
import random
import struct
import sys
import zlib

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent / '_lib'))
from avm1asm import Bits, do_action, remove_object2, stage_rect, tag, trace_str, show_frame, end_tag  # noqa: E402

W, H, COMBS = 320, 240, (175, 250)
BLOCK = (100, 10, 220, 230)      # x0, y0, x1, y1 px
RED = (200, 30, 40)


def need(*v):
    return max(max(x, -x - 1).bit_length() for x in v) + 1


def shape(cid, rings, rgb):
    """DefineShape with one fill; rings = closed outlines in twips."""
    xs = [p[0] for r in rings for p in r]
    ys = [p[1] for r in rings for p in r]
    n = need(min(xs), max(xs), min(ys), max(ys))
    box = Bits().u(n, 5).s(min(xs), n).s(max(xs), n).s(min(ys), n).s(max(ys), n).bytes()
    b = Bits().u(1, 4).u(0, 4)
    for i, r in enumerate(rings):
        x, y = r[0]
        n = need(x, y)
        b.u(0, 1).u(1 if i else 1 | 4, 5).u(n, 5).s(x, n).s(y, n)
        if i == 0:
            b.u(1, 1)
        for (x0, y0), (x1, y1) in zip(r, r[1:] + r[:1]):
            m = max(need(x1 - x0, y1 - y0), 2)
            b.u(3, 2).u(m - 2, 4).u(1, 1).s(x1 - x0, m).s(y1 - y0, m)
    b.u(0, 6)
    return tag(2, struct.pack('<H', cid) + box + b'\x01\x00' + bytes(rgb) + b'\x00' + b.bytes())


def place(depth, cid, x=0, y=0):
    n = need(x, y)
    return tag(26, b'\x06' + struct.pack('<HH', depth, cid) + Bits().u(0, 2).u(n, 5).s(x, n).s(y, n).bytes())


def box(x0, y0, x1, y1):
    return [[(20 * x0, 20 * y0), (20 * x1, 20 * y0), (20 * x1, 20 * y1), (20 * x0, 20 * y1)]]


def comb(rng, pitch=240, wide=70):
    """8 slanted bars, 200 px high, all inside 100 x 200 px (with the pitch and width given, in twips)."""
    rings = []
    for i in range(8):
        x, lean = pitch * i + rng.randrange(pitch // 4), rng.randrange(pitch // 6, pitch // 2 - pitch // 12)
        rings.append([(x, rng.randrange(20)), (x + wide, rng.randrange(20)),
                      (x + wide + lean, 4000 - rng.randrange(20)), (x + lean, 4000 - rng.randrange(20))])
    return rings


def movie(probe):
    rng = random.Random(7)
    tags = tag(9, b'\xff\xff\xff')
    cid, depth, placed, pics = 1, 1, 0, []
    px = [[(255, 255, 255)] * W for _ in range(H)]

    def fill(x0, y0, x1, y1, rgb):
        for y in range(y0, y1):
            px[y][x0:x1] = [rgb] * (x1 - x0)

    def snap():
        pics.append([row[:] for row in px])

    def tile(x0, y0, x1, y1, rgb):
        nonlocal tags, cid, depth
        tags += shape(cid, box(x0, y0, x1, y1), rgb) + place(depth, cid)
        fill(x0, y0, x1, y1, rgb)
        cid, depth = cid + 1, depth + 1

    def combs(n):
        nonlocal tags, cid, depth, placed
        for i in range(n):
            rgb = tuple(rng.randrange(256) for _ in range(3)) if probe else RED
            tags += shape(cid, comb(rng, 40, 22) if probe else comb(rng), rgb)
            at = (340 * (placed % 72) + 900 + rng.randrange(20), 4060 * (placed // 72) + 100) if probe else \
                 (20 * BLOCK[0] + rng.randrange(20, 380), 20 * BLOCK[1] + rng.randrange(20, 380))
            tags += place(depth, cid, *at)
            placed += 1
            cid, depth = cid + 1, depth + 1
            if i % 50 == 25:     # between two combs, beside the block
                j = i // 50 + (6 if n == COMBS[1] else 0)
                tile(4 + 8 * j, 4, 10 + 8 * j, 9, (20 * j, 90, 200 - 15 * j))

    # Frame 1: twenty tiles on the left, the block.
    for i in range(20):
        x, y = 5 + 45 * (i % 2), 14 + 22 * (i // 2)
        tile(x, y, x + 40, y + 18, (12 * i, 200 - 9 * i, 60 + 7 * i))
    tile(*BLOCK, RED)
    tags += do_action(trace_str('frame 1')) + show_frame()
    snap()
    first = depth
    # Frame 2: 175 combs, then tiles on the right.
    combs(COMBS[0])
    for i in range(10):
        tile(228, 14 + 22 * i, 268, 32 + 22 * i, (250 - 20 * i, 25 * i, 128))
    tags += show_frame()
    snap()
    second = depth
    # Frame 3: 250 more, and the last tiles.
    combs(COMBS[1])
    for i in range(10):
        tile(273, 14 + 22 * i, 313, 32 + 22 * i, (25 * i, 128, 250 - 20 * i))
    tags += show_frame()
    snap()
    tags += b''.join(remove_object2(d) for d in range(second, depth)) + show_frame()
    pics.append(pics[1])
    tags += b''.join(remove_object2(d) for d in range(first, second)) + show_frame()
    pics.append(pics[0])
    tags += do_action(b'\x07') + end_tag()     # stop
    body = (stage_rect(1300, 1030) if probe else stage_rect(W, H)) + struct.pack('<HH', 30 << 8, 5) + tags
    return b'FWS\x08' + struct.pack('<I', 8 + len(body)) + body, pics


def png(px):
    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d))
    raw = b''.join(b'\0' + b''.join(bytes(p) + b'\xff' for p in row) for row in px)
    return b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', W, H, 8, 6, 0, 0, 0)) \
        + chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b'')


if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] == '--probe':
        pathlib.Path(sys.argv[2]).write_bytes(movie(True)[0])
    else:
        here = pathlib.Path(__file__).resolve().parent
        swf, pics = movie(False)
        (here / 'test.swf').write_bytes(swf)
        (here / 'output.txt').write_text('frame 1\n')
        for i, p in enumerate(pics):
            (here / f'output.{i + 1:02d}.expected.png').write_bytes(png(p))
