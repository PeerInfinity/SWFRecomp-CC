#!/usr/bin/env python3
"""Derive test.swf from the captured probe SWF.

usage: create_test_swf.py <captured test.swf> <output test.swf>

The capture (SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/
w1-local-oracles/w2-prep/avm2_misc/, Test.as beside it) runs independent
sections, each a `t("<name>", function)` call. This test keeps only the
sections not named in DROP; the calls of the others are replaced in
place by three `pop`s, so no offset, pool index or remaining byte changes.
"""
import struct
import sys
import zlib

DROP = ["tri", "dest ", "perlin", "filters", "tf", "hitArea"]


def u30(b, i):
    v = s = 0
    while True:
        c = b[i]
        i += 1
        v |= (c & 0x7F) << s
        s += 7
        if not c & 0x80:
            return v, i


def enc(v):
    out = bytearray()
    while True:
        c = v & 0x7F
        v >>= 7
        out.append(c | (0x80 if v else 0))
        if not v:
            return bytes(out)


def strings(abc):
    i = 4
    for _ in range(2):                      # int, uint pools
        n, i = u30(abc, i)
        for _ in range(max(0, n - 1)):
            _, i = u30(abc, i)
    n, i = u30(abc, i)                      # double pool
    i += 8 * max(0, n - 1)
    n, i = u30(abc, i)
    out = [""]
    for _ in range(max(0, n - 1)):
        ln, i = u30(abc, i)
        out.append(abc[i:i + ln].decode("utf-8", "replace"))
        i += ln
    return out


def main(src, dst):
    raw = open(src, "rb").read()
    body = bytearray(zlib.decompress(raw[8:]) if raw[:3] == b"CWS" else raw[8:])
    i = (5 + 4 * (body[0] >> 3) + 7) // 8 + 4
    while True:
        h = struct.unpack_from("<H", body, i)[0]
        i += 2
        ln = h & 63
        if ln == 63:
            ln = struct.unpack_from("<I", body, i)[0]
            i += 4
        if h >> 6 == 82:
            break
        i += ln
    start = body.index(b"\0", i + 4) + 1    # flags, name
    end = i + ln
    pool = strings(bytes(body[start:end]))
    call = None
    for name in DROP:
        push = b"\x2c" + enc(pool.index(name))
        # pushstring name; [getlocal q; add;] newfunction f; callpropvoid t, 2
        hits = []
        k = body.find(push, start, end)
        while k >= 0:
            c = body.find(b"\x4f", k + len(push), k + len(push) + 12)
            if c >= 0:
                mn, e = u30(body, c + 1)
                if body[e] == 2 and (call is None or call == mn):
                    hits.append((c, e + 1, mn))
            k = body.find(push, k + 1, end)
        assert len(hits) == 1, (name, hits)
        c, e, call = hits[0]
        body[c:e] = b"\x29\x29\x29" + b"\x02" * (e - c - 3)
    open(dst, "wb").write(b"CWS" + raw[3:8] + zlib.compress(bytes(body), 9))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
