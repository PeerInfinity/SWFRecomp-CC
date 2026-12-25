#!/usr/bin/env python3
"""Properties of AVM1 clips made by scripts. From the root of SWFRecomp-CC:

    python3 ruffle-tests/tests/swfs/regression/_lib/clip_properties.py ruffle-tests/tests/swfs/regression

avm1_clip_backgrounds_{low,high}   picture: opaqueBackground of clips made by scripts, 9 x 4 cells of 80 px (see backgrounds)
avm1_cached_drawn_snap_{low,high}  picture: cacheAsBitmap of drawn, attached and placed clips on fractions of a px
avm1_clip_blends_{low,high}  picture: blendMode, setMask and a blur of clips made by scripts (see blends)
avm1_clip_readback{,_swf9,_swf11}  trace: blendMode, cacheAsBitmap, opaqueBackground of placed, attached, duplicated, drawn clips
avm1_scrolled_hits      trace: hitTest, getBounds, _width, localToGlobal of clips with a scrollRect
                        (captured with one more line, "shape" of t23 a frame later: Flash "true" 5 times, ours 6)
avm1_scrolled_mouse     trace: buttons, onPress and _droptarget in clips with a scrollRect (plays input.json)
                        (captured with an onMouseMove trace, whose lines "at x y" are left out here)
avm1_fresh_child_bounds trace: getBounds and hitTest of a clip whose child was made in the same frame

With --requests: four probes whose answer from Flash is not known yet, to be written outside the repository.
Goldens: Flash Player 32, Linux: SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-5-captures/w5-clip-properties/
"""
import json
import pathlib
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import avm1asm as A  # noqa: E402
from avm1asm import call_method as call, get_path as path, push, set_member, set_var, trace_expr  # noqa: E402

UNDEF = b"\x96\x01\x00\x03"
VOID = "undefined"
OUT = pathlib.Path(sys.argv[1])


def num(v):
    return float(v) if v != int(v) else int(v)


def new(cls, *args):
    p = cls.split(".")
    c = b"".join(push(num(v)) for v in reversed(args)) + push(len(args))
    return c + path(*p[:-1]) + push(p[-1]) + b"\x53"


def fn(body, params=()):
    """function (params) { body } as a value."""
    head = b"\0" + struct.pack("<H", len(params)) + b"".join(p.encode() + b"\0" for p in params) + struct.pack("<H", len(body))
    return b"\x9b" + struct.pack("<H", len(head)) + head + body


def poly(obj, rgb, pts, line=None):
    c = b""
    if line:
        c += call(obj, "lineStyle", *line)
    if rgb is not None:
        c += call(obj, "beginFill", rgb, 100)
    c += call(obj, "moveTo", *map(num, pts[0]))
    c += b"".join(call(obj, "lineTo", *map(num, p)) for p in (*pts[1:], pts[0]))
    return c + (call(obj, "endFill") if rgb is not None else b"")


def box(x, y, w, h):
    return [(x, y), (x + w, y), (x + w, y + h), (x, y + h)]


def put(c, **kw):
    return b"".join(set_member(c, k, num(v) if not isinstance(v, (bytes, str, bool)) else v) for k, v in kw.items())


def matrix(tx, ty):
    return A.matrix_translate(int(round(tx * 20)), int(round(ty * 20)))


def place3(depth, cid, name=None, tx=0, ty=0, blend=None, cab=None, bg=None, blur=False):
    """PlaceObject3 with blend mode, cache flag and background colour."""
    f1 = 0x02 | 0x04 | (0x20 if name else 0)
    f2 = (1 if blur else 0) | (2 if blend is not None else 0) | (4 if cab is not None else 0) | (0x40 if bg is not None else 0)
    b = bytes([f1, f2]) + struct.pack("<HH", depth, cid) + matrix(tx, ty)
    b += name.encode() + b"\0" if name else b""
    b += bytes([1, 1]) + struct.pack("<iiB", 4 << 16, 4 << 16, 1 << 3) if blur else b""
    b += bytes([blend]) if blend is not None else b""
    b += bytes([cab]) if cab is not None else b""
    b += struct.pack(">I", bg) if bg is not None else b""
    return A.tag(70, b)


def export(cid, name):
    return A.tag(56, struct.pack("<HH", 1, cid) + name.encode() + b"\0")


ATTR = A.tag(69, bytes(4))
# 1 and 2: a yellow square of 40 px and the clip "d" around it, moved by (4, 6)
LIB = (ATTR + A.define_shape_rect(1, 40, 40, (255, 255, 0)) + A.define_sprite(2, [A.place_object2(1, 1, tx=80, ty=120)]) + export(2, "d")
       + A.define_sprite(3, [b""]) + export(3, "empty"))
ROOTV = A.get_var("_root")
R = lambda *p: path("_root", *p)
TRI = [(6, 8.5), (41.3, 20), (12, 47.2)]


# ---------------------------------------------------------------- 1. backgrounds
def attach(p, n, d, lib="d"):
    return call(path(*p), "attachMovie", lib, n, d)


def empty(p, n, d):
    return call(path(*p), "createEmptyMovieClip", n, d)


def backgrounds():
    tl, code = [], b""
    root = ("_root",)
    code += poly(ROOTV, 0x8899AA, box(0, 160, 720, 160))      # the lower two rows stand on grey-blue

    def cell(i, r):
        return "c%d%d" % (r, i), 100 + r * 20 + i, 80 * i + 14, 80 * r + 12

    GREEN = 0x00CC44
    for r in range(4):
        half = .5 if r % 2 else 0                              # rows 1 and 3 stand on fractions
        for i in range(9):
            n, d, x, y = cell(i, r)
            p, c = ("_root", n), R(n)
            x, y = x + half * .7, y + half * .9
            k = r // 2 * 9 + i
            if k == 0:                                        # attached
                code += attach(root, n, d)
            elif k == 1:                                      # drawn, no stroke
                code += empty(root, n, d) + poly(c, 0xFFFF00, TRI)
            elif k == 2:                                      # drawn with a stroke of 5 px
                code += empty(root, n, d) + poly(c, 0xFFFF00, TRI, (5, 0x3344CC, 100))
            elif k == 3:                                      # attached, turned 20 degrees and scaled 120 x 80
                code += attach(root, n, d) + put(c, _rotation=20, _xscale=120, _yscale=80)
            elif k == 4:                                      # attached, alpha 50
                code += attach(root, n, d) + put(c, _alpha=50)
            elif k == 5:                                      # nothing in it but a clip attached into it, and one drawn
                code += empty(root, n, d) + attach(p, "k", 1) + empty(p, "e", 2) + poly(R(n, "e"), 0xCC2200, box(-6, 30, 20, 24))
            elif k == 6:                                      # a hidden child widens the box?
                code += empty(root, n, d) + poly(c, 0xFFFF00, box(4, 4, 16, 16)) + empty(p, "e", 1)
                code += poly(R(n, "e"), 0xCC2200, box(24, 24, 20, 20)) + put(R(n, "e"), _visible=False)
            elif k == 7:                                      # its own scrollRect
                code += attach(root, n, d) + set_member(c, "scrollRect", new("flash.geom.Rectangle", 10, 0, 50, 30))
            elif k == 8:                                      # placed by the timeline, set by the script
                tl.append(A.place_object2(d - 90, 2, n, int(round(x * 20)), int(round(y * 20))))
            elif k == 9:                                      # attached, multiply
                code += attach(root, n, d) + set_member(c, "blendMode", "multiply")
            elif k == 10:                                     # attached, cached
                code += attach(root, n, d) + set_member(c, "cacheAsBitmap", True)
            elif k == 11:                                     # drawn, cached, with a stroke
                code += empty(root, n, d) + poly(c, 0xFFFF00, TRI, (5, 0x3344CC, 100)) + set_member(c, "cacheAsBitmap", True)
            elif k == 12:                                     # a copy of a clip that has one
                code += attach(root, "src", 90) + put(R("src"), _x=-300, opaqueBackground=GREEN)
                code += call(R("src"), "duplicateMovieClip", n, d)
            elif k == 13:                                     # masked by a drawn clip (setMask)
                code += attach(root, n, d) + empty(root, n + "m", d + 50) + poly(R(n + "m"), 0, box(x + 20, y + 2, 50, 30))
                code += call(c, "setMask", R(n + "m"))
            elif k == 14:                                     # a tint on the clip: does it reach the background?
                code += attach(root, n, d) + set_var("cx", new("flash.geom.ColorTransform", .5, 1, 1, 1, 100, 0, 0, 0))
                code += set_member(R(n, "transform"), "colorTransform", A.get_var("cx"))
            elif k == 15:                                     # the background on a child of a turned holder
                code += empty(root, n, d) + attach(p, "k", 1) + put(c, _rotation=15) + put(R(n, "k"), opaqueBackground=GREEN, _x=6)
            elif k == 16:                                     # with a blur (a filter)
                code += attach(root, n, d) + set_member(c, "filters", new("flash.filters.BlurFilter", 4, 4, 1) + push(1) + b"\x42")
            elif k == 17:                                     # an empty clip, and one that was cleared again
                code += empty(root, n, d) + attach(root, "z%d" % r, d + 60) + put(R("z%d" % r), _x=x, _y=y, opaqueBackground=GREEN)
                code += set_member(R("z%d" % r), "opaqueBackground", UNDEF)
            code += put(c, _x=x, _y=y)
            if k != 15 and not (k == 12):
                code += set_member(c, "opaqueBackground", GREEN)
    read = b"".join(trace_expr("%d %d " % (r, i), R("c%d%d" % (r, i), "opaqueBackground")) for r in range(4) for i in range(9))
    return LIB, [b"".join(tl) + A.do_action(code + read + A.trace_str("done") + A.STOP)], 720, 320, None


# ---------------------------------------------------------------- 3. caching on fractions
def snapping():
    code, tl, root = b"", b"", ("_root",)
    fr = [(0, 0), (.25, .25), (.5, .5), (.75, .3), (.3, .75), (.45, .95), (1.55, .05)]
    for r in range(8):
        for i, (fx, fy) in enumerate(fr):
            n, d, x, y = "s%d%d" % (r, i), 20 + 10 * r + i, 80 * i + 10 + fx, 70 * r + 8 + fy
            c = R(n)
            if r in (0, 1, 2, 3):                              # drawn: plain, cached, cached with stroke, cached in a holder
                if r == 3:
                    code += empty(root, n, d) + empty(("_root", n), "k", 1) + poly(R(n, "k"), 0x2266CC, TRI) + put(R(n, "k"), _x=.3, _y=.4)
                else:
                    code += empty(root, n, d) + poly(c, 0x2266CC, TRI, (3, 0xCC2200, 100) if r == 2 else None)
            elif r in (4, 5):                                  # attached, cached; holder cached, clip attached in it
                if r == 4:
                    code += attach(root, n, d)
                else:
                    code += empty(root, n, d) + attach(("_root", n), "k", 1) + put(R(n, "k"), _x=.3, _y=.4)
            elif r == 6:                                       # placed by the timeline, cached by the script
                tl += A.place_object2(1 + i, 2, n, int(round(x * 20)), int(round(y * 20)))
            else:                                              # drawn, cached, turned 10 degrees
                code += empty(root, n, d) + poly(c, 0x2266CC, TRI) + put(c, _rotation=10)
            if r != 6:
                code += put(c, _x=x, _y=y)
            if r:
                code += set_member(c, "cacheAsBitmap", True)
    return LIB, [tl + A.do_action(code + A.trace_str("done") + A.STOP)], 580, 580, None


# ---------------------------------------------------------------- 2. what is read back
def readback():
    prefix = LIB
    tl = A.place_object2(1, 2, "placed", 0, 0)
    tl += place3(2, 2, "tlset", 0, 60, blend=3, cab=1, bg=0xFF336699)
    tl += place3(3, 2, "tlcab0", 0, 60, cab=0) + place3(4, 2, "tlclear", 0, 60, bg=0x00336699) + place3(5, 2, "tlbg80", 0, 60, bg=0x80336699)
    tl += place3(6, 2, "tlblur", 60, 0, blur=True) + place3(7, 2, "tlblend0", 60, 0, blend=0) + place3(8, 2, "tlblend15", 60, 0, blend=15)
    root = ("_root",)
    P = ("blendMode", "cacheAsBitmap", "opaqueBackground")
    TY = lambda c, k: path_of(c, k) + b"\x44"

    def path_of(c, k):
        return c + push(k) + A.GET_MEMBER

    def show(label, c):
        parts = [label + ":"]
        for k in P:
            parts += [" ", path_of(c, k), " (", TY(c, k), ")"]
        return trace_expr(*parts)
    s = attach(root, "at", 20) + empty(root, "em", 21) + empty(root, "dr", 22) + poly(R("dr"), 0xFF0000, box(0, 0, 10, 10))
    s += call(R("placed"), "duplicateMovieClip", "dplaced", 23) + call(R("tlset"), "duplicateMovieClip", "dtlset", 24)
    s += call(R("at"), "duplicateMovieClip", "dat", 25) + empty(root, "holder", 26) + attach(("_root", "holder"), "in", 1)
    s += call(R("tlblur"), "duplicateMovieClip", "dtlblur", 27) + call(R("tlcab0"), "duplicateMovieClip", "dtlcab0", 28)
    clips = ("placed", "tlset", "tlcab0", "tlclear", "tlbg80", "tlblur", "tlblend0", "tlblend15",
             "at", "em", "dr", "dplaced", "dtlset", "dat", "dtlblur", "dtlcab0")
    for n in clips:
        s += show(n, R(n))
    s += show("holder.in", R("holder", "in")) + show("_root", ROOTV)
    s += A.for_in_concat(R("tlset"), "k") + trace_expr("tlset enumerates ", A.get_var("k"))
    # what the timeline set, taken back by a script
    for v in (False, True, UNDEF):
        s += set_member(R("tlset"), "cacheAsBitmap", v) + show("tlset, cache written", R("tlset"))
    s += set_member(R("tlset"), "opaqueBackground", UNDEF) + set_member(R("tlset"), "blendMode", "normal") + show("tlset cleared", R("tlset"))
    s += set_member(R("tlblur"), "cacheAsBitmap", False) + show("tlblur, cache off", R("tlblur"))
    s += set_member(R("tlblur"), "filters", push(0) + b"\x42") + show("tlblur, filters off", R("tlblur"))
    # copies take what a script set?
    for n in ("placed", "at", "em", "dr"):
        s += set_member(R(n), "blendMode", "screen") + set_member(R(n), "cacheAsBitmap", True) + set_member(R(n), "opaqueBackground", 0x112233)
        s += show(n + " set", R(n)) + call(R(n), "duplicateMovieClip", n + "2", 60 + len(n) + ord(n[0]))
        s += show("copy of " + n, R(n + "2"))
    s += set_member(R("holder", "in"), "blendMode", 5) + set_member(R("holder", "in"), "opaqueBackground", 1) + show("holder.in set", R("holder", "in"))
    # the values each property takes, on a placed, an attached and an empty clip
    for n in ("placed", "at", "em"):
        for v in ("multiply", "MULTIPLY", "", "bad", 0, 1, 3, 14, 15, 16, 255, 256, 259, 2.9, -1, "3", None, UNDEF, True):
            s += set_member(R(n), "blendMode", "add") + set_member(R(n), "blendMode", v)
            s += trace_expr(n + ".blendMode = " + (VOID if v is UNDEF else repr(v)) + ": ", R(n, "blendMode"))
        for v in (0, 0xFFFFFF, 0x1000000, 0x7F123456, -1, 1.9, "0x112233", "255", "", "bad", True, False, None, UNDEF):
            s += set_member(R(n), "opaqueBackground", 7) + set_member(R(n), "opaqueBackground", v)
            s += trace_expr(n + ".opaqueBackground = " + (VOID if v is UNDEF else repr(v)) + ": ", R(n, "opaqueBackground"))
        s += b"".join(call(R(n), "hasOwnProperty", k, discard=False) + A.TRACE for k in P)
    # and a frame later
    late = b"".join(show("late " + n, R(n)) for n in ("placed", "at", "em", "placed2", "at2", "tlset", "tlcab0")) + A.trace_str("done") + A.STOP
    return prefix, [tl + A.do_action(s), A.do_action(late)], 200, 200, None


# ---------------------------------------------------------------- 4a. hit tests of scrolled clips
def rect_of(c, target):
    return b"".join([set_var("b", call(c, "getBounds", target, discard=False)),
                     trace_expr("  bounds ", *sum(([path("b", k), " "] for k in ("xMin", "yMin", "xMax", "yMax")), []))])


def scrolled(n, kind, root=("_root",), d=10):
    """A clip 60 x 40: blue (0,0,60,40), red (20,10,12,12), or a triangle. At (100, 100)."""
    if kind == "attached":
        return attach(root, n, d) + put(R(n), _x=100, _y=100)
    s = empty(root, n, d) + put(R(n), _x=100, _y=100)
    p = ("_root", n)
    if kind == "drawn":
        return s + poly(R(n), 0x0066CC, box(0, 0, 60, 40))
    if kind == "tri":
        return s + poly(R(n), 0x0066CC, [(0, 0), (60, 0), (0, 40)])
    if kind == "child":
        return s + empty(p, "k", 1) + poly(R(n, "k"), 0x0066CC, box(0, 0, 60, 40)) + put(R(n, "k"), _x=5, _y=5)
    raise ValueError(kind)


GRID = [(101, 101), (105, 105), (112, 112), (118, 118), (124, 118), (131, 121), (139, 129), (141, 131), (150, 110), (159, 139), (104, 137)]


def hits(c, arities=(False, True)):
    out = b""
    for shape in arities:
        out += trace_expr("  %s" % ("shape " if shape else "bounds"),
                          *sum(([" ", call(c, "hitTest", x, y, shape, discard=False)] for x, y in GRID), []))
    return out


def hit_tests():
    s = b""
    box_at = lambda n, x, y, w, h, d: empty(("_root",), n, d) + poly(R(n), 0, box(0, 0, w, h)) + put(R(n), _x=x, _y=y)
    s += box_at("p1", 101, 101, 4, 4, 1) + box_at("p2", 132, 122, 4, 4, 2) + box_at("p3", 150, 131, 4, 4, 3)
    d = 10
    for kind in ("attached", "drawn", "tri", "child"):
        for label, rect, extra in (("none", None, {}), ("(10, 8, 30, 20)", (10, 8, 30, 20), {}), ("(-8, -6, 30, 20)", (-8, -6, 30, 20), {}),
                                   ("(10, 8, 30, 20) turned and scaled", (10, 8, 30, 20), dict(_rotation=20, _xscale=150)),
                                   ("(0, 0, 0, 0)", (0, 0, 0, 0), {})):
            n = "t%d" % d
            c = R(n)
            s += scrolled(n, kind, d=d) + put(c, **extra)
            if rect:
                s += set_member(c, "scrollRect", new("flash.geom.Rectangle", *rect))
            s += trace_expr("%s, scrollRect %s: " % (kind, label), R(n, "_width"), " x ", R(n, "_height")) + rect_of(c, ROOTV) + rect_of(c, c) + hits(c)
            s += trace_expr("  on clips ", *sum(([" ", call(c, "hitTest", R(q), discard=False), " ", call(R(q), "hitTest", c, discard=False)] for q in ("p1", "p2", "p3")), []))
            s += set_var("pt", new("Object") if False else push(0) + b"\x43") + set_member(A.get_var("pt"), "x", 0) + set_member(A.get_var("pt"), "y", 0)
            s += call(c, "localToGlobal", A.get_var("pt")) + trace_expr("  (0, 0) to global ", path("pt", "x"), " ", path("pt", "y"))
            s += call(c, "globalToLocal", A.get_var("pt")) + trace_expr("  and back ", path("pt", "x"), " ", path("pt", "y"))
            if kind == "child":
                k = R(n, "k")
                s += A.trace_str("  the child") + rect_of(k, ROOTV) + rect_of(k, c) + hits(k)
            d += 1
    late = A.trace_str("a frame later")
    for i in range(10, d):
        late += trace_expr("t%d " % i, R("t%d" % i, "_width")) + rect_of(R("t%d" % i), ROOTV) + hits(R("t%d" % i), (False,) if i == 23 else (False, True))
    return LIB, [A.do_action(s), A.do_action(late + A.trace_str("done") + A.STOP)], 300, 300, None


# ---------------------------------------------------------------- 4b. the mouse in scrolled clips
def button(bid, shape):
    rec = bytes([0x0F]) + struct.pack("<HH", shape, 1) + b"\0\0"
    acts = b""
    conds = [(1, "rollOver"), (2, "rollOut"), (4, "press"), (8, "release")]
    for i, (flag, label) in enumerate(conds):
        body = bytes([flag, 0]) + trace_expr("button in ", A.get_var("this"), " " + label) + b"\0"
        acts += struct.pack("<H", 0 if i == 3 else 2 + len(body)) + body
    recs = rec + b"\0"
    return A.tag(34, struct.pack("<HBH", bid, 0, 2 + len(recs)) + recs + acts)


def mouse():
    lib = LIB + button(10, 1) + A.define_sprite(11, [A.place_object2(1, 10, "b", 0, 0)]) + export(11, "btn")
    root = ("_root",)
    rect = lambda *r: new("flash.geom.Rectangle", *r)
    # five clips in a row, each 40 x 40 with a scrollRect (10, 10, 40, 20): content shown at 0..30 x 0..20 of the clip
    s = A.define_sprite and attach(root, "ba", 10, "btn") + put(R("ba"), _x=20, _y=20) + set_member(R("ba"), "scrollRect", rect(10, 10, 40, 20))
    s += empty(root, "bh", 11) + put(R("bh"), _x=120, _y=20) + attach(("_root", "bh"), "in", 1, "btn") + set_member(R("bh"), "scrollRect", rect(10, 10, 40, 20))
    s += empty(root, "dr", 12) + poly(R("dr"), 0xCC2200, box(0, 0, 40, 40)) + put(R("dr"), _x=220, _y=20) + set_member(R("dr"), "scrollRect", rect(10, 10, 40, 20))
    s += attach(root, "at", 13) + put(R("at"), _x=20, _y=120) + set_member(R("at"), "scrollRect", rect(10, 10, 40, 20))
    s += set_member(R("bt"), "scrollRect", rect(10, 10, 40, 20)) + set_member(R("pl"), "scrollRect", rect(10, 10, 40, 20))
    ev = b""
    for n in ("dr", "at", "pl"):
        for e in ("onRollOver", "onRollOut", "onPress", "onRelease"):
            ev += set_member(R(n), e, fn(trace_expr("%s %s " % (n, e), R(n, "_xmouse"), " ", R(n, "_ymouse"))))
    # clips to drop on, without handlers, and the dragged one
    s += ev + empty(root, "t1", 14) + poly(R("t1"), 0x3366CC, box(0, 0, 40, 40)) + put(R("t1"), _x=20, _y=220) + set_member(R("t1"), "scrollRect", rect(10, 10, 40, 20))
    s += empty(root, "t2", 15) + put(R("t2"), _x=120, _y=220) + empty(("_root", "t2"), "k", 1) + poly(R("t2", "k"), 0x3366CC, box(0, 0, 40, 40)) + set_member(R("t2"), "scrollRect", rect(10, 10, 40, 20))
    s += set_member(R("tp"), "scrollRect", rect(10, 10, 40, 20))
    s += empty(root, "drag", 50) + poly(R("drag"), 0x222222, box(-3, -3, 6, 6)) + put(R("drag"), _x=290, _y=290)
    s += set_member(R("drag"), "onPress", fn(call(R("drag"), "startDrag", True) + A.trace_str("drag")))
    s += set_member(ROOTV, "onMouseDown", fn(trace_expr("down ", ROOTV + push("_xmouse") + A.GET_MEMBER, " ", ROOTV + push("_ymouse") + A.GET_MEMBER)))
    s += set_member(ROOTV, "onMouseUp", fn(trace_expr("up, dropped on '", R("drag", "_droptarget"), "'")))
    tl = A.place_object2(1, 11, "bt", 120 * 20, 120 * 20) + A.place_object2(2, 2, "pl", 220 * 20, 120 * 20) + A.place_object2(3, 2, "tp", 220 * 20, 220 * 20)
    steps = []

    def ev_(t, x, y):
        e = {"type": t, "pos": [x, y]}
        if t != "MouseMove":
            e["btn"] = "Left"
        steps.extend([e, {"type": "Wait"}])
    # shown and hit; shown only unscrolled (cropped away now); outside; shown only by the scroll
    PTS = ((5, 5), (25, 15), (15, 25), (35, 35), (37, 5), (45, 5))
    for cx, cy in ((20, 20), (120, 20), (220, 20), (20, 120), (120, 120), (220, 120)):
        for x, y in PTS:
            ev_("MouseMove", cx + x, cy + y), ev_("MouseDown", cx + x, cy + y), ev_("MouseUp", cx + x, cy + y)
        ev_("MouseMove", 290, 200)
    drag_from = (290, 290)
    for cx, cy in ((20, 220), (120, 220), (220, 220)):
        for x, y in PTS:
            ev_("MouseMove", *drag_from), ev_("MouseDown", *drag_from), ev_("MouseMove", cx + x, cy + y), ev_("MouseUp", cx + x, cy + y)
            drag_from = (cx + x, cy + y)
    return lib, [tl + A.do_action(s + A.trace_str("ready") + A.STOP)], 300, 300, [{"type": "Wait"}, {"type": "Wait"}] + steps


# ---------------------------------------------------------------- 5. a child made in the same frame
def fresh():
    root = ("_root",)
    s, names = b"", []

    def look(n):
        nonlocal s
        c = R(n)
        s += trace_expr(n + ": ", R(n, "_width"), " x ", R(n, "_height")) + rect_of(c, c) + rect_of(c, ROOTV)
        s += trace_expr("  hit ", call(c, "hitTest", 60, 60, discard=False), " ", call(c, "hitTest", 60, 60, True, discard=False), " ", call(c, "hitTest", R("probe"), discard=False),
                        " ", call(R("probe"), "hitTest", c, discard=False))
        names.append(n)
    s += empty(root, "probe", 1) + poly(R("probe"), 0, box(0, 0, 10, 10)) + put(R("probe"), _x=58, _y=58)
    at = dict(_x=50, _y=50)
    s += empty(root, "nothing", 10) + put(R("nothing"), **at)
    look("nothing")
    s += empty(root, "attached", 11) + put(R("attached"), **at) + attach(("_root", "attached"), "k", 1)
    look("attached")
    s += put(R("attached", "k"), _x=3)
    look("attached")
    s += empty(root, "drawn", 12) + put(R("drawn"), **at) + empty(("_root", "drawn"), "k", 1) + poly(R("drawn", "k"), 0, box(0, 0, 20, 20))
    look("drawn")
    s += empty(root, "deep", 13) + put(R("deep"), **at) + empty(("_root", "deep"), "m", 1) + attach(("_root", "deep", "m"), "k", 1)
    look("deep")
    s += put(R("placed"), _x=50) + attach(("_root", "placed"), "k", 9) + put(R("placed", "k"), _x=30)
    look("placed")
    s += attach(("_root", "hollow"), "k", 9)
    look("hollow")
    s += attach(root, "libempty", 14, "empty") + put(R("libempty"), **at) + attach(("_root", "libempty"), "k", 1)
    look("libempty")
    s += empty(root, "twice", 15) + put(R("twice"), **at) + attach(("_root", "twice"), "k", 1) + call(R("twice", "k"), "duplicateMovieClip", "k2", 2) + put(R("twice", "k2"), _x=60, _y=10)
    look("twice")
    s += call(R("twice", "k"), "removeMovieClip")
    look("twice")
    s += empty(root, "field", 16) + put(R("field"), **at) + call(R("field"), "createTextField", "t", 1, 2, 3, 40, 20)
    look("field")
    s += empty(root, "both", 17) + put(R("both"), **at) + poly(R("both"), 0, box(-5, -5, 10, 10)) + attach(("_root", "both"), "k", 1)
    look("both")
    s += empty(root, "turned", 18) + put(R("turned"), _rotation=30, _xscale=200, **at) + attach(("_root", "turned"), "k", 1)
    look("turned")
    first, s = s, A.trace_str("a frame later")
    for n in dict.fromkeys(names):
        look(n)
    tl = A.place_object2(1, 2, "placed", 1000, 1000) + A.place_object2(2, 3, "hollow", 1000, 1000)
    return LIB, [tl + A.do_action(first), A.do_action(s + A.trace_str("done") + A.STOP)], 200, 200, None


# ---------------------------------------------------------------- 6. blend modes, masks and a blur of scripted clips
def blends():
    """7 x 6 cells of 80 px, the right half of each on 0x8899AA. Columns: placed, attached, drawn, a copy of the placed one,
    attached in an attached clip, attached in a drawn holder, a holder of two drawn clips that overlap.
    Rows: multiply, layer at alpha 50, difference, setMask(a drawn clip), setMask(an attached clip), a blur of 4."""
    root, tl = ("_root",), b""
    code = b"".join(poly(ROOTV, 0x8899AA, box(80 * i + 40, 0, 40, 480)) for i in range(7))
    for r in range(6):
        for i in range(7):
            n, d, x, y = "b%d%d" % (r, i), 100 + 10 * r + i, 80 * i + 16, 80 * r + 14
            c, p = R(n), ("_root", n)
            if i == 0:
                tl += A.place_object2(1 + r, 2, n, x * 20, y * 20)
            elif i in (1, 4):
                code += attach(root, n, d) + (attach(p, "k", 1) + put(R(n, "k"), _x=10, _y=8) if i == 4 else b"")
            elif i == 2:
                code += empty(root, n, d) + poly(c, 0xFFFF00, box(4, 6, 40, 40))
            elif i == 3:
                code += call(R("b%d0" % r), "duplicateMovieClip", n, d)
            else:
                code += empty(root, n, d)
                if i == 5:
                    code += attach(p, "k", 1)
                else:
                    for k, (rgb, at) in enumerate(((0xFFFF00, 4), (0x00CCFF, 16))):
                        code += empty(p, "k%d" % k, k + 1) + poly(R(n, "k%d" % k), rgb, box(at, at + 2, 28, 28))
            # the property goes to the inner clip in column 4
            t = R(n, "k") if i == 4 else c
            if r in (0, 2):
                code += set_member(t, "blendMode", ("multiply", 0, "difference")[r])
            elif r == 1:
                code += set_member(t, "blendMode", "layer") + put(t, _alpha=50)
            elif r in (3, 4):
                m = "m%d%d" % (r, i)
                code += (empty(root, m, d + 100) + poly(R(m), 0, TRI) if r == 3 else attach(root, m, d + 100) + put(R(m), _xscale=70, _yscale=70, _rotation=10))
                code += put(R(m), _x=x + 6, _y=y + 3) + call(t, "setMask", R(m))
            else:
                code += set_member(t, "filters", new("flash.filters.BlurFilter", 4, 4, 1) + push(1) + b"\x42")
            code += put(c, _x=x, _y=y)
    return LIB, [tl + A.do_action(code + A.trace_str("done") + A.STOP)], 560, 480, None


# ---------------------------------------------------------------- questions still open (--requests)
def later():
    """A frame after a scrollRect: a grid of shape hits of a turned triangle, and bounds and hits of the clip in a scrolled clip."""
    s = scrolled("t0", "tri", d=10) + put(R("t0"), _rotation=20, _xscale=150) + set_member(R("t0"), "scrollRect", new("flash.geom.Rectangle", 10, 8, 30, 20))
    for i, rect in enumerate(((10, 8, 30, 20), (-8, -6, 30, 20)), 1):
        s += scrolled("t%d" % i, "child", d=10 + i) + set_member(R("t%d" % i), "scrollRect", new("flash.geom.Rectangle", *rect))
    late = b""
    for y in range(100, 134, 2):
        late += trace_expr("y %d:" % y, *sum(([" ", call(R("t0"), "hitTest", x, y, True, discard=False)] for x in range(96, 146, 2)), []))
    for n in ("t1", "t2"):
        k = R(n, "k")
        late += A.trace_str(n + ", its child") + rect_of(k, ROOTV) + rect_of(k, R(n)) + rect_of(k, k) + hits(k)
        late += set_var("pt", push(0) + b"\x43") + set_member(A.get_var("pt"), "x", 0) + set_member(A.get_var("pt"), "y", 0)
        late += call(k, "localToGlobal", A.get_var("pt")) + trace_expr("  (0, 0) to global ", path("pt", "x"), " ", path("pt", "y"))
    return LIB, [A.do_action(s), A.do_action(late + A.trace_str("done") + A.STOP)], 300, 300, None


def nothing():
    """getBounds of an empty clip seen from a scaled and from a turned clip."""
    s = empty(("_root",), "e", 1) + put(R("e"), _x=50, _y=50) + empty(("_root",), "s", 2) + put(R("s"), _x=10, _y=20, _xscale=200, _yscale=50)
    s += empty(("_root",), "r", 3) + put(R("r"), _x=10, _y=20, _rotation=30) + empty(("_root", "s"), "e", 1) + empty(("_root", "r"), "e", 1)
    for c, to in ((R("e"), R("s")), (R("e"), R("r")), (R("s", "e"), ROOTV), (R("r", "e"), ROOTV), (R("s"), ROOTV), (R("r"), ROOTV)):
        s += rect_of(c, to)
    return LIB, [A.do_action(s + A.trace_str("done") + A.STOP)], 300, 300, None


REQUESTS = [("w5_copy_look_swf10", readback, 10), ("w5_scrolled_later", later, 8), ("w5_empty_bounds", nothing, 8)]
TOML = '\n[image_comparisons.output]\ntolerance = {}\nmax_outliers = {}\n\n[player_options]\nwith_renderer = {{ optional = false, quality = "{}" }}\n'
# (tolerance, channels) our picture is from Flash's: turned clips, mask edges
OFF = {"avm1_clip_backgrounds_low": (0, 707), "avm1_clip_backgrounds_high": (1, 1572), "avm1_cached_drawn_snap_low": (0, 237),
       "avm1_cached_drawn_snap_high": (0, 481), "avm1_clip_blends_low": (0, 18), "avm1_clip_blends_high": (1, 46)}
JOBS = [("avm1_clip_backgrounds_low", backgrounds, "low"), ("avm1_clip_backgrounds_high", backgrounds, "high"),
        ("avm1_cached_drawn_snap_low", snapping, "low"), ("avm1_cached_drawn_snap_high", snapping, "high"),
        ("avm1_clip_blends_low", blends, "low"), ("avm1_clip_blends_high", blends, "high"),
        ("avm1_clip_readback", readback, None), ("avm1_clip_readback_swf9", readback, None), ("avm1_clip_readback_swf11", readback, None), ("avm1_scrolled_hits", hit_tests, None), ("avm1_scrolled_mouse", mouse, None),
        ("avm1_fresh_child_bounds", fresh, None)]
if __name__ == "__main__" and "--requests" in sys.argv:
    for name, build, version in REQUESTS:
        (OUT / name).mkdir(parents=True, exist_ok=True)
        prefix, frames, w, h, _ = build()
        A.swf_file(OUT / name / "test.swf", frames, w=w, h=h, prefix=prefix, version=version)
        (OUT / name / "test.toml").write_text("num_ticks = 3\n")
        (OUT / name / "output.txt").touch()
elif __name__ == "__main__":
    for name, build, quality in JOBS:
        d = OUT / name
        d.mkdir(parents=True, exist_ok=True)
        prefix, frames, w, h, steps = build()
        A.swf_file(d / "test.swf", frames, w=w, h=h, prefix=prefix, version=11 if name.endswith("swf11") else 9 if name.endswith("swf9") else 8)
        ticks = 1 if quality else 3
        if steps:
            (d / "input.json").write_text(json.dumps(steps, indent=0) + "\n")
            ticks = 2 + sum(e["type"] == "Wait" for e in steps)
        (d / "test.toml").write_text("num_ticks = %d\n" % ticks + (TOML.format(*OFF[name], quality) if quality else ""))
        if not (d / "output.txt").exists():
            (d / "output.txt").write_text("")
