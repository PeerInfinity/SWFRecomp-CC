#!/usr/bin/env python3
"""AVM1 twin of visual/drawing_api/lines_in_open_fill: the same three cells,
drawn by a SWF 8 frame script with lineStyle() calls inside an open fill.
No endFill(): Flash fills an open fill anyway. Writes test.swf."""
import os
import struct


def tag(code, body=b""):
    if len(body) < 63:
        return struct.pack("<H", code << 6 | len(body)) + body
    return struct.pack("<HI", code << 6 | 63, len(body)) + body


def rect(xmax, ymax):
    n = 16
    bits = format(n, "05b") + "".join(format(v, "016b") for v in (0, xmax, 0, ymax))
    bits += "0" * (-len(bits) % 8)
    return bytes(int(bits[i:i + 8], 2) for i in range(0, len(bits), 8))


def push(*vals):
    out = b""
    for v in vals:
        if isinstance(v, bool):
            out += b"\x05" + bytes([v])
        elif isinstance(v, int):
            out += b"\x07" + struct.pack("<i", v)
        else:
            out += b"\x00" + v.encode() + b"\0"
    return b"\x96" + struct.pack("<H", len(out)) + out


GET_VARIABLE, CALL_METHOD, POP, SET_MEMBER, TRACE = b"\x1c", b"\x52", b"\x17", b"\x4f", b"\x26"


def call(obj, name, *args):
    """obj.name(args) as a statement."""
    return (push(*reversed(args), len(args), obj) + GET_VARIABLE
            + push(name) + CALL_METHOD + POP)


def setprop(obj, name, value):
    return push(obj) + GET_VARIABLE + push(name, value) + SET_MEMBER


def cell(i, ops):
    name = "c%d" % i
    code = call("_root", "createEmptyMovieClip", name, i + 1)
    code += setprop(name, "_x", 10 + i * 105) + setprop(name, "_y", 10)
    code += call(name, "beginFill", 0x3366CC, 100)
    for op, *a in ops:
        if op == "line":
            code += call(name, "lineStyle", 4, a[0], 100, False, "normal", "none", "miter", 3)
        else:
            code += call(name, op, *a)
    return code


RED, GREEN, YELLOW = 0xE04020, 0x40A060, 0xF0C020
script = cell(0, [("line", RED), ("moveTo", 10, 10), ("lineTo", 90, 10),
                  ("line", GREEN), ("lineTo", 90, 90),
                  ("line", YELLOW), ("lineTo", 10, 90)])
script += cell(1, [("line", RED), ("moveTo", 10, 10), ("lineTo", 90, 10),
                   ("lineStyle",), ("lineTo", 90, 90), ("lineTo", 10, 90)])
script += cell(2, [("line", RED), ("moveTo", 10, 10), ("lineTo", 90, 10),
                   ("lineTo", 90, 90), ("lineTo", 10, 10),
                   ("line", GREEN), ("lineTo", 10, 90)])
script += push("done") + TRACE + b"\0"

body = rect(330 * 20, 120 * 20) + struct.pack("<HH", 12 << 8, 1)
body += tag(9, b"\x20\x20\x20") + tag(12, script) + tag(1) + tag(0)
swf = b"FWS\x08" + struct.pack("<I", len(body) + 8) + body
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "test.swf"), "wb") as f:
    f.write(swf)
