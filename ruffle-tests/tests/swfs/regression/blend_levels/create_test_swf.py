#!/usr/bin/env python3
"""Ten blend modes, each blending 256 squares of 4 x 4 px of many colours and alphas.

Upper row: over opaque squares on the stage. Lower row: over translucent ones, both
inside one LAYER sprite. No scale, whole pixels, solid paint, so every square is one
sample of the mode's arithmetic. Usage: create_test_swf.py [out.swf]"""
import random
import struct
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "_lib"))
from avm1asm import Bits, define_sprite, matrix_translate, swf_file, tag  # noqa: E402

N, SIDE = 16, 4
SIZE = N * SIDE
MODES = [3, 4, 5, 6, 7, 8, 9, 10, 13, 14]   # multiply screen lighten darken difference add subtract invert overlay hardlight
LEVELS = [0, 1, 2, 63, 64, 127, 128, 129, 200, 254, 255]
rnd = random.Random(33)


def level():
    """A channel or an alpha: a third of them on an edge value."""
    return rnd.choice(LEVELS) if rnd.random() < 0.33 else rnd.randint(0, 255)


def colours(opaque):
    """RGBA, not premultiplied. No alpha 0: Flash paints that too, but not every mode ignores it."""
    return [(level(), level(), level(), 255 if opaque else max(1, level())) for _ in range(N * N)]


def shape(char_id, rgba):
    """DefineShape3: one square per colour, in reading order."""
    w = SIZE * 20
    nb = w.bit_length() + 1
    rect = Bits().u(nb, 5).s(0, nb).s(w, nb).s(0, nb).s(w, nb).bytes()
    fills = b'\xff' + struct.pack('<H', len(rgba)) + b''.join(b'\x00' + bytes(c) for c in rgba)
    b = Bits().u(9, 4).u(0, 4)
    q = SIDE * 20
    for i in range(len(rgba)):
        b.u(0b000101, 6).u(nb, 5).s(i % N * q, nb).s(i // N * q, nb).u(i + 1, 9)
        for dx, dy in ((q, 0), (0, q), (-q, 0), (0, -q)):
            b.u(0b11, 2).u(nb - 2, 4).u(0, 1).u(0 if dx else 1, 1).s(dx or dy, nb)
    b.u(0, 6)
    return tag(32, struct.pack('<H', char_id) + rect + fills + bytes([0]) + b.bytes())


def place(depth, char_id, x, y, mode=0):
    """PlaceObject3 with a blend mode."""
    data = struct.pack('<BBHH', 0x06, 0x02 if mode else 0, depth, char_id) + matrix_translate(x * 20, y * 20)
    return tag(70, data + (bytes([mode]) if mode else b''))


defs = b''
for i, opaque in enumerate((True, False, False)):   # 1 the stage's, 2 the group's, 3 the source
    defs += shape(20 + i, colours(opaque)) + define_sprite(1 + i, [place(1, 20 + i, 0, 0)])
frame = b''
for i, mode in enumerate(MODES):
    defs += define_sprite(30 + i, [place(1, 2, 0, 0) + place(2, 3, 0, 0, mode)])
    frame += place(3 * i + 1, 1, i * SIZE, 0) + place(3 * i + 2, 3, i * SIZE, 0, mode) + place(3 * i + 3, 30 + i, i * SIZE, SIZE, 2)
swf_file(Path(sys.argv[1]) if len(sys.argv) > 1 else HERE / 'test.swf', [frame], w=SIZE * len(MODES), h=2 * SIZE, prefix=defs)
