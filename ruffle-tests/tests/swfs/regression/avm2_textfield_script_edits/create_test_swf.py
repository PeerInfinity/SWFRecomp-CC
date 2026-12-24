#!/usr/bin/env python3
"""Cut the TextField section out of a Flash Player 32 capture.

Source SWF, source code (Test.as, function "tf") and trace: SWFRecomp-CC-history
SWFRecompDocs/plans/session31-fanout-reports/w1-local-oracles/w2-prep/avm2_misc/.
That movie runs a dozen unrelated sections, each as `t(name, function)`. This
script replaces every `t` call except t("tf", ...) with three `pop`s, so the
code of the kept section is the captured code, byte for byte. output.txt is
that section of the capture (lnx.txt, the "off" / "on" lines) plus "// Done",
with one change: the capture is from the Linux player, whose default face is
"Times"; it is written as "Times New Roman", the Windows player's default face
and the one every upstream golden has.

Regenerate: python3 create_test_swf.py <capture dir>
"""
import pathlib
import struct
import sys
import zlib

HERE = pathlib.Path(__file__).resolve().parent
CAPTURE = pathlib.Path(sys.argv[1])

raw = (CAPTURE / "test.swf").read_bytes()
assert raw[:3] == b"CWS"
body = bytearray(zlib.decompress(raw[8:]))

# --- find DoABC -------------------------------------------------------------
pos = (5 + 4 * (body[0] >> 3) + 7) // 8 + 4
while True:
    code_len = struct.unpack_from("<H", body, pos)[0]
    pos += 2
    size = code_len & 63
    if size == 63:
        size = struct.unpack_from("<I", body, pos)[0]
        pos += 4
    if code_len >> 6 == 82:
        break
    pos += size
end = pos + size
p = body.index(0, pos + 4) + 1 + 4          # flags, name, minor/major version


def u30():
    global p
    value = shift = 0
    while True:
        byte = body[p]
        p += 1
        value |= (byte & 127) << shift
        shift += 7
        if byte < 128:
            return value


# --- constant pool: strings and the multiname index of `t` ------------------
for _ in range(2):                          # int, uint
    for _ in range(max(u30() - 1, 0)):
        u30()
doubles = max(u30() - 1, 0)                 # double
p += 8 * doubles
strings = [""]
for _ in range(max(u30() - 1, 0)):
    n = u30()
    strings.append(body[p:p + n].decode("utf-8"))
    p += n
for _ in range(max(u30() - 1, 0)):          # namespace
    p += 1
    u30()
for _ in range(max(u30() - 1, 0)):          # namespace set
    for _ in range(u30()):
        u30()
t_names = set()
for i in range(1, max(u30(), 1)):           # multiname
    kind = body[p]
    p += 1
    if kind in (0x07, 0x0D):                # QName
        u30()
        if strings[u30()] == "t":
            t_names.add(i)
    elif kind in (0x0F, 0x10):
        u30()
    elif kind in (0x09, 0x0E):
        if strings[u30()] == "t":
            t_names.add(i)
        u30()
    elif kind in (0x1B, 0x1C):
        u30()
    elif kind == 0x1D:
        u30()
        for _ in range(u30()):
            u30()


def enc(value):
    out = b""
    while value > 127:
        out += bytes([value & 127 | 128])
        value >>= 7
    return out + bytes([value])


# --- newfunction M; callpropvoid t, 2 ---------------------------------------
keep = b"\x2c" + enc(strings.index("tf"))   # pushstring "tf"
kept = cut = 0
for name in t_names:
    call = b"\x4f" + enc(name) + b"\x02"
    at = body.find(call, p, end)
    while at >= 0:
        for back in (2, 3):                 # newfunction with a 1- or 2-byte index
            if body[at - back] == 0x40:
                break
        else:
            raise SystemExit("callpropvoid t without a newfunction before it")
        if body[at - back - len(keep):at - back] == keep:
            kept += 1
        else:
            body[at:at + len(call)] = b"\x29\x29\x29" + b"\x02" * (len(call) - 3)
            cut += 1
        at = body.find(call, at + 1, end)
assert kept == 1, kept
print("kept 1 section, cut", cut)

(HERE / "test.swf").write_bytes(raw[:8] + zlib.compress(bytes(body), 9))
lines = (CAPTURE / "lnx.txt").read_text().splitlines()
lines = [x for x in lines if x.startswith(("off ", "on ", "   html=", "// Done"))]
text = "\n".join(lines) + "\n"
text = text.replace('FACE="Times"', 'FACE="Times New Roman"')
(HERE / "output.txt").write_text(text)
