#!/usr/bin/env python3
"""The movies of run.js: python3 make_movies.py OUTDIR (inside the repo, as verify_output.py wants).

avm1_input, avm1_wheel   300 x 200. Four clips of 40 x 40 at y 20: knob (x 20, dragged), off (80,
                         enabled = false), nohand (140, useHandCursor = false), hand (200). Fields at
                         y 100: ten lines in room for two (20), not selectable (140), selectable (210).
                         _wheel also listens to Mouse.onMouseWheel.
avm2_input, avm2_wheel   the same in AVM2, with a frame rectangle that starts at -30,20 px. The place of
                         everything is counted from its top left corner, so run.js uses the same places.
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "ruffle-tests/tests/swfs/regression/_lib"))
import abcasm  # noqa: E402
import avm1asm as A  # noqa: E402

LINES = "\n".join("line %d" % i for i in range(1, 11))
X0, Y0 = -30, 20


def write(out, name, swf):
    d = out / name
    d.mkdir(parents=True, exist_ok=True)
    (d / "test.swf").write_bytes(swf)
    (d / "test.toml").write_text("num_ticks = 3\n")
    (d / "output.txt").write_text("ready\n")


def fn(body, *params):
    head = b"\0" + struct.pack("<H", len(params)) + b"".join(p.encode() + b"\0" for p in params)
    head += struct.pack("<H", len(body))
    return b"\x9b" + struct.pack("<H", len(head)) + head + body


def avm1(out, name, wheel):
    this = A.get_var("this")
    place = A.concat("", A.get_path("_root", "_xmouse"), ",", A.get_path("_root", "_ymouse"))
    say = lambda text: A.trace_expr(text + " ", place)
    on = lambda clip, event, body: A.set_member(A.get_var(clip), event, fn(body))
    flag = lambda obj, prop, v: A.set_member(A.get_var(obj), prop, A.push(v))
    stop = A.call_method(this, "stopDrag") + A.trace_expr("knob at ", A.get_path("_root", "knob", "_x"))
    code = on("knob", "onPress", say("press") + A.call_method(this, "startDrag"))
    code += on("knob", "onRelease", say("release") + stop) + on("knob", "onReleaseOutside", say("releaseOutside") + stop)
    for clip in ("off", "nohand", "hand"):
        code += on(clip, "onPress", A.trace_str("press " + clip))
    code += on("hand", "onReleaseOutside", A.trace_str("releaseOutside hand"))
    code += flag("off", "enabled", False) + flag("nohand", "useHandCursor", False)
    for depth, (field, x, w, text) in enumerate((("lines", 20, 100, LINES), ("label", 140, 60, "label"), ("plain", 210, 60, "plain"))):
        code += A.call_method(A.get_var("_root"), "createTextField", *[A.push(v) for v in (field, 20 + depth, x, 100, w, 36)])
        code += flag(field, "multiline", True) + flag(field, "text", text)
    code += flag("label", "selectable", False)
    code += on("lines", "onScroller", A.trace_expr("scroll ", A.get_path("_root", "lines", "scroll")))
    code += A.set_var("ear", A.push(0) + b"\x43")   # InitObject
    code += on("ear", "onMouseDown", say("down")) + on("ear", "onMouseUp", say("up"))
    if wheel:
        code += A.set_member(A.get_var("ear"), "onMouseWheel", fn(A.trace_expr("wheel ", A.get_var("d")), "d"))
    code += A.call_method(A.get_var("Mouse"), "addListener", A.get_var("ear")) + A.trace_str("ready") + b"\x07"
    lib = A.define_shape_rect(1, 40, 40) + A.define_sprite(2, [A.place_object2(1, 1, tx=0, ty=0)])
    lib += b"".join(A.place_object2(i + 1, 2, name=n, tx=x * 20, ty=400)
                    for i, (n, x) in enumerate((("knob", 20), ("off", 80), ("nohand", 140), ("hand", 200))))
    f = out / "avm1.tmp"
    A.swf_file(f, [lib + A.do_action(code)], w=300, h=200, frame_rate=30)
    write(out, name, f.read_bytes())


def avm2(out, name, wheel):
    m = abcasm.Movie(version=15)
    c = m.iinit
    for s in ("knob", "stage_"):
        m.slot(s)

    def member(obj, prop, v):
        obj(), c.push(v), c.op("setproperty", prop)

    def listen(obj, event, method):
        obj(), c.push(event), c.get(0).op("getproperty", method), c.op("callpropvoid", "addEventListener", 2)

    def sprite(reg, x, y, w=40, h=40):
        c.op("findpropstrict", "flash.display.Sprite").op("constructprop", "flash.display.Sprite", 0).set(reg)
        g = lambda: c.get(reg).op("getproperty", "graphics")
        g(), c.push(0xFF0000).op("callpropvoid", "beginFill", 1)
        g(), c.push(0).push(0).push(w).push(h).op("callpropvoid", "drawRect", 4)
        member(lambda: c.get(reg), "x", x + X0), member(lambda: c.get(reg), "y", y + Y0)
        c.get(0).get(reg).op("callpropvoid", "addChild", 1)

    stage = lambda: c.get(0).op("getproperty", "stage")
    for reg, x in ((2, 20), (3, 80), (4, 140), (5, 200)):
        sprite(reg, x, 20)
        member(lambda: c.get(reg), "buttonMode", True)
    c.get(0).get(2).op("setproperty", "knob")
    member(lambda: c.get(3), "buttonMode", False), member(lambda: c.get(4), "useHandCursor", False)
    listen(lambda: c.get(2), "mouseDown", "press"), listen(stage, "mouseDown", "down"), listen(stage, "mouseUp", "up")
    listen(lambda: c.get(5), "mouseDown", "hand_down"), listen(lambda: c.get(5), "releaseOutside", "hand_let_go")
    if wheel:
        listen(stage, "mouseWheel", "wheel")
    for reg, x, w, text in ((6, 20, 100, LINES), (7, 140, 60, "label"), (8, 210, 60, "plain")):
        c.op("findpropstrict", "flash.text.TextField").op("constructprop", "flash.text.TextField", 0).set(reg)
        for prop, v in (("x", x + X0), ("y", 100 + Y0), ("width", w), ("height", 36), ("multiline", True), ("text", text)):
            member(lambda: c.get(reg), prop, v)
        c.get(0).get(reg).op("callpropvoid", "addChild", 1)
    member(lambda: c.get(7), "selectable", False)
    listen(lambda: c.get(6), "scroll", "scrolled")
    c.trace("ready")

    def say(method, text, more=lambda: None):
        c = m.method(method, params=1)
        place = lambda axis: lambda: c.get(0).op("getproperty", "stage").op("getproperty", axis)
        c.trace(text, place("mouseX"), place("mouseY"))
        more(c) if more.__code__.co_argcount else None
        c.op("returnvoid")

    say("press", "press", lambda c: c.get(0).op("getproperty", "knob").op("callpropvoid", "startDrag", 0))
    say("down", "down")
    say("up", "up", lambda c: (c.get(0).op("getproperty", "knob").op("callpropvoid", "stopDrag", 0),
                               c.trace("knob at", lambda: c.get(0).op("getproperty", "knob").op("getproperty", "x"))))
    for method, text, prop in (("wheel", "wheel", "delta"), ("scrolled", "scroll", None)):
        c2 = m.method(method, params=1)
        if prop:
            c2.trace(text, lambda: c2.get(1).op("getproperty", prop))
        else:
            c2.trace(text, lambda: c2.get(1).op("getproperty", "target").op("getproperty", "scrollV"))
        c2.op("returnvoid")
    for method, text in (("hand_down", "press hand"), ("hand_let_go", "releaseOutside hand")):
        c3 = m.method(method, params=1)
        c3.trace(text).op("returnvoid")
    f = out / "avm2.tmp"
    keep = abcasm.stage_rect
    b = A.Bits().u(16, 5)
    for v in (X0, X0 + 300, Y0, Y0 + 200):
        b.s(v * 20, 16)
    abcasm.stage_rect = lambda w, h: b.bytes()
    m.save(f)
    abcasm.stage_rect = keep
    write(out, name, f.read_bytes())


if __name__ == "__main__":
    out = Path(sys.argv[1])
    out.mkdir(parents=True, exist_ok=True)
    for wheel, tail in ((False, "input"), (True, "wheel")):
        avm1(out, "avm1_" + tail, wheel)
        avm2(out, "avm2_" + tail, wheel)
