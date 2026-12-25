#!/usr/bin/env python3
"""Generates regression/cached_groups_{low,high}, avm1_draw_colortransform and avm1_script_cached_low (s33 w4-cached-low). Usage: cached_low.py [output dir]

cached_groups: 11 x 2 cells of 100 px, the lower row over 0x203050. Each holds red (10,10,50,40)
 under blue (35,30,50,50), opaque unless named. Timeline only.
 0 alpha .5, not cached      1 cached, alpha .5      2 cached alpha .5, holding a sprite of alpha .5
 3 cached, paints of alpha 200 and 90      4 cached, alpha offset -128      5 cached, alpha .5, red times .5, green plus 60
 6 cached, the blue one placed at alpha .5      7 a plain clip of alpha .5 holding a cached one
 8 a cached clip holding a cached one of alpha .5      9 LAYER and cached, alpha .5      10 cached, alpha 77/256
avm1_draw_colortransform: BitmapData.draw(bitmap | clip, m, colorTransform, mode), read with getPixel32.
avm1_script_cached_low: 6 x 2 discs of radius 50 px at 10.5 + 120 k, the lower row with an opaqueBackground (0x00ff00), all from a script:
 0 attached      1 attached, cacheAsBitmap      2 placed by the timeline, cacheAsBitmap      3 drawn (curveTo)      4 drawn, cacheAsBitmap
 5 attached inside a cached empty clip
 and traces what cacheAsBitmap reads after several writes, with and without a filter.
"""
import pathlib, struct, sys, math, importlib.util
HERE = pathlib.Path(__file__).resolve().parent
REG = HERE.parent
OUT = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else REG
sys.path.insert(0, str(REG / "_lib"))
import avm1asm as A  # noqa: E402
spec = importlib.util.spec_from_file_location("g", REG / "group_alpha_cab/create_test_swf.py")
g = importlib.util.module_from_spec(spec); spec.loader.exec_module(g)


def movie(tags, w, h, bg=(255, 255, 255)):
    t = [g.tag(69, bytes(4)), g.tag(9, bytes(bg))] + tags + [g.tag(1, b""), g.tag(0, b"")]
    body = g.rectrec(0, w * 20, 0, h * 20) + struct.pack("<BBH", 0, 30, 1) + b"".join(t)
    return b"FWS" + bytes([10]) + struct.pack("<I", 8 + len(body)) + body


def cached_groups():
    R, B = (255, 0, 0), (0, 0, 255)
    a, b = [(10, 10, 50, 40)], [(35, 30, 50, 50)]
    cx = lambda al, r=256, go=0, ao=0: g.cxform_alpha(mult=(r, 256, 256, al), add=(0, go, 0, ao) if go or ao else None)
    A50 = cx(128)
    t = [g.shape(1, a, R + (255,)), g.shape(2, b, B + (255,)), g.shape(3, a, R + (200,)), g.shape(4, b, B + (90,)),
         g.shape(5, [(0, 100, 1100, 100)], (0x20, 0x30, 0x50, 255)),
         g.sprite(10, [g.place3(1, 1), g.place3(2, 2)]), g.sprite(11, [g.place3(1, 3), g.place3(2, 4)]),
         g.sprite(12, [g.place3(1, 10, cx=A50)]), g.sprite(13, [g.place3(1, 1), g.place3(2, 2, cx=A50)]),
         g.sprite(14, [g.place3(1, 10, cab=True)]), g.sprite(15, [g.place3(1, 10, cx=A50, cab=True)]), g.place3(1, 5)]
    cells = [(10, A50, 0, 0), (10, A50, 1, 0), (12, A50, 1, 0), (11, None, 1, 0), (10, cx(256, ao=-128), 1, 0), (10, cx(128, 128, 60), 1, 0),
             (13, None, 1, 0), (14, A50, 0, 0), (15, None, 1, 0), (10, A50, 1, 2), (10, cx(77), 1, 0)]
    for r in range(2):
        for i, (cid, c, cab, blend) in enumerate(cells):
            t.append(g.place3(2 + r * 20 + i, cid, 100 * i, 100 * r, cx=c, cab=bool(cab), blend=blend or None))
    return movie(t, 1100, 200)


CTS = {"half": (.5, .5, .5, .5, 0, 0, 0, 0), "rgb": (.7, .3, 1.5, 1, 0, 0, 0, 0), "alpha": (1, 1, 1, .5, 0, 0, 0, 0), "third": (1, 1, 1, .3, 0, 0, 0, 0),
       "add": (1, 1, 1, 1, 40, -30, 200, 0), "aadd": (1, 1, 1, 1, 0, 0, 0, 60), "asub": (1, 1, 1, 1, 0, 0, 0, -60), "tint": (0, 0, 0, 1, 51, 102, 204, 0),
       "a2": (1, 1, 1, 2, 0, 0, 0, 0), "neg": (-1, -1, -1, 1, 255, 255, 255, 0), "mix": (.6, .8, .4, .9, 12.7, -20.6, 30, 17), "id": (1, 1, 1, 1, 0, 0, 0, 0)}
ALPHAS = [0x00, 0x01, 0x55, 0x80, 0xc8, 0xff]


def draw_ct():
    p, NEW, CALL = A.push, A._rec(0x53), A.CALL_METHOD
    geom = lambda n: A.get_var("flash") + p("geom") + A.GET_MEMBER + p(n) + NEW
    out = A.do_action(A.set_var("disp", A.get_var("flash") + p("display") + A.GET_MEMBER) + A.set_var("m", p(0) + geom("Matrix"))
                      + A.set_var("big", b"".join(p(float(v)) for v in (0, 0, 0, 2, 0, 0, 2)[1:]) + p(6) + geom("Matrix"))
                      + A.call_method(A.get_var("_root"), "createEmptyMovieClip", "c", 1))

    def bitmap(var, argb, transparent=True, size=1):
        return A.set_var(var, b"".join(p(v) for v in (float(argb), transparent, size, size)) + p(4) + A.get_var("disp") + p("BitmapData") + NEW)

    def line(label, ct, da, dt=True, st=True, clip=False, mode=None, m="m"):
        n = A.set_var("ct", b"".join(p(float(v)) for v in reversed(CTS[ct])) + p(8) + geom("ColorTransform")) + A.set_var("line", label + ":")
        for sa in ALPHAS if st else [0xff]:
            n += bitmap("d", da << 24 | 0xff4080, dt)
            if clip:
                n += A.call_method(A.get_var("c"), "clear") + A.call_method(A.get_var("c"), "beginFill", 0xeeaa22, sa * 100.0 / 255)
                for i, (x, y) in enumerate(((0, 0), (4, 0), (4, 4), (0, 4), (0, 0))):
                    n += A.call_method(A.get_var("c"), "lineTo" if i else "moveTo", x, y)
                n += A.call_method(A.get_var("c"), "endFill")
            else:
                n += bitmap("s", sa << 24 | 0xeeaa22, st)
            src = A.get_var("c" if clip else "s")
            n += (p(mode) if mode else p(None)) + A.get_var("ct") + A.get_var(m) + src + p(4) + A.get_var("d") + p("draw") + CALL + A.POP
            px = A.call_method(A.get_var("d"), "getPixel32", 0, 0, discard=False)
            n += A.set_var("line", A.concat(A.get_var("line"), " ", p(16, 1) + px + p("toString") + CALL))
        return A.do_action(n + A.trace_expr(A.get_var("line")))
    for ct in CTS:
        for da in (0, 0x80, 0xff):
            out += line(f"{ct} on {da:x}", ct, da)
        out += line(f"{ct} on opaque", ct, 0xff, False) + line(f"{ct} opaque source", ct, 0x80, st=False) + line(f"{ct} clip", ct, 0x80, clip=True)
    for mode in ("layer", "multiply", "add", "alpha", "erase", "hardlight"):
        out += line(f"mix {mode}", "mix", 0x80, mode=mode) + line(f"mix {mode} clip", "mix", 0x80, clip=True, mode=mode)
    return [out + line("mix scaled", "mix", 0x80, m="big") + A.do_action(A.trace_str("done"))]


OCT = math.pi / 8
DISC = []
for k in range(8):
    DISC.append([50 + 50 / math.cos(OCT) * math.cos(2 * OCT * k + OCT), 50 + 50 / math.cos(OCT) * math.sin(2 * OCT * k + OCT),
                 50 + 50 * math.cos(2 * OCT * (k + 1)), 50 + 50 * math.sin(2 * OCT * (k + 1))])
DISC = [[round(v * 20) for v in c] for c in DISC]


def disc(sid):
    b = A.Bits().u(1, 4).u(0, 4)
    for f in (0, 0, 0, 0, 1, 1): b.u(f, 1)
    b.u(15, 5).s(2000, 15).s(1000, 15).u(1, 1)
    x, y = 2000, 1000
    for cx, cy, ax, ay in DISC:
        b.u(1, 1).u(0, 1).u(13, 4)
        for v in (cx - x, cy - y, ax - cx, ay - cy): b.s(v, 15)
        x, y = ax, ay
    b.u(0, 6)
    return g.tag(32, struct.pack("<H", sid) + g.rectrec(0, 2000, 0, 2000) + bytes([1, 0, 0, 0, 255, 255, 0]) + b.bytes())


def script_cached():
    root, code = A.get_var("_root"), b""
    lib = [disc(1), g.sprite(2, [g.place3(1, 1)]), g.tag(56, struct.pack("<HH", 1, 2) + b"d\0")]
    for r in range(2):
        for i in range(6):
            name = f"c{r}{i}"
            c, d = A.get_var(name), 20 + 10 * r + i
            if i == 2: lib.append(A.place_object2(1 + r, 2, name, (120 * i + 10) * 20 + 10, (120 * r + 10) * 20 + 10))
            elif i < 2: code += A.call_method(root, "attachMovie", "d", name, d)
            else: code += A.call_method(root, "createEmptyMovieClip", name, d)
            if i in (3, 4):
                code += A.call_method(c, "beginFill", 0xffff00, 100) + A.call_method(c, "moveTo", 100, 50)
                for q in DISC: code += A.call_method(c, "curveTo", *(v / 20 for v in q))
                code += A.call_method(c, "endFill")
            if i == 5: code += A.call_method(c, "attachMovie", "d", "e", 1)
            code += A.set_member(c, "_x", 120 * i + 10.5) + A.set_member(c, "_y", 120 * r + 10.5)
            if i in (1, 2, 4, 5): code += A.set_member(c, "cacheAsBitmap", True)
            if r: code += A.set_member(c, "opaqueBackground", 0x00ff00)
    c, read = A.get_var("z"), lambda what: A.trace_expr(what + ": ", A.get_path("z", "cacheAsBitmap"), " ", A.get_path("z", "filters", "length"))
    code += A.call_method(root, "createEmptyMovieClip", "z", 99) + read("new")
    for v in (True, "false", 0, 1, "", None, False): code += A.set_member(c, "cacheAsBitmap", v) + read(f"set to {v!r}")
    blur = A.push(4, 4, 2) + A.get_var("flash") + A.push("filters") + A.GET_MEMBER + A.push("BlurFilter") + A._rec(0x53)
    arr = lambda n: (blur if n else b"") + A.push(n) + A._rec(0x42)
    code += A.set_member(c, "filters", arr(1)) + read("a filter") + A.set_member(c, "cacheAsBitmap", False) + read("a filter, set to False")
    code += A.set_member(c, "filters", arr(0)) + read("no filter")
    code += A.set_member(c, "cacheAsBitmap", True) + A.set_member(c, "filters", arr(1)) + A.set_member(c, "filters", arr(0)) + read("True, a filter, no filter")
    code += A.for_in_concat(c, "k") + A.trace_expr("placed: ", A.get_path("c02", "cacheAsBitmap"), " enumerates ", A.get_var("k"))
    return movie(lib + [A.do_action(code + A.trace_str("done"))], 740, 250)


def toml(quality, tol=0):
    return f'num_ticks = 1\n\n[image_comparisons.output]\ntolerance = {tol}\n\n[player_options]\nwith_renderer = {{ optional = false, quality = "{quality}" }}\n'


def put(name, swf, cfg, out):
    d = OUT / name
    d.mkdir(exist_ok=True)
    if not (d / "test.toml").exists(): (d / "test.toml").write_text(cfg)
    if not (d / "output.txt").exists(): (d / "output.txt").write_text(out)
    if isinstance(swf, bytes): (d / "test.swf").write_bytes(swf)
    else: A.swf_file(d / "test.swf", swf, w=100, h=100)


if __name__ == "__main__":
    for q in ("low", "high"): put(f"cached_groups_{q}", cached_groups(), toml(q), "")
    put("avm1_draw_colortransform", draw_ct(), "num_ticks = 1\n", "")
    put("avm1_script_cached_low", script_cached(), toml("low"), "")
