#!/usr/bin/env python3
"""Cut sections out of the avm2_misc probe SWF without recompiling it.

    split_probe.py probe.swf out.swf SECTION...

Every section of the probe is one statement of Test's constructor,
    t("name", function...);
compiled to getlocal0/findpropstrict, pushstring, newfunction, callpropvoid.
The per-value section is t("dest " + q, ...) in a loop; name it "dest ".
The statements of the named sections are overwritten with nops, so every other
byte (and every kept section) is what Flash Player 32 ran for the capture.
"""
import re
import struct
import sys
import zlib


def u30(n):
    out = b""
    while n > 127:
        out += bytes([n & 127 | 128])
        n >>= 7
    return out + bytes([n])


def read_u30(d, p):
    v = s = 0
    while True:
        b = d[p]
        p += 1
        v |= (b & 127) << s
        s += 7
        if b < 128:
            return v, p


def strings(d, abc):
    p = abc + 4
    for _ in range(2):                      # int and uint pools
        n, p = read_u30(d, p)
        for _ in range(max(n - 1, 0)):
            _, p = read_u30(d, p)
    n, p = read_u30(d, p)                   # double pool
    p += 8 * max(n - 1, 0)
    n, p = read_u30(d, p)
    out = {}
    for i in range(1, n):
        size, p = read_u30(d, p)
        out[bytes(d[p:p + size])] = i
        p += size
    return out


def main():
    raw = open(sys.argv[1], "rb").read()
    d = bytearray(zlib.decompress(raw[8:]))
    abc = d.index(struct.pack("<HH", 16, 46))
    pool = strings(d, abc)
    for name in sys.argv[3:]:
        push = re.escape(b"\x2c" + u30(pool[name.encode()]))
        pat = rb"(?:\xd0|\x5d[\x80-\xff]?[\x00-\x7f])" + push \
            + rb".{0,12}?\x40[\x00-\x7f]\x4f[\x80-\xff]?[\x00-\x7f]\x02"
        hits = list(re.finditer(pat, bytes(d), re.S))
        assert len(hits) == 1, (name, len(hits))
        a, b = hits[0].span()
        d[a:b] = b"\x02" * (b - a)
    open(sys.argv[2], "wb").write(raw[:8] + zlib.compress(bytes(d), 9))


main()
