#!/usr/bin/env python3
"""Direct-mode FP32 screenshot: the test SWF runs as the (pinned) projector root, as in
run_trace.py, and the stage is grabbed from the Xvfb screen. Linux only.

Use it where the draw() wrapper of run_image.py cannot reach:
  - SWFs that touch `stage` in their constructor (wrapped AVM2 children see null: #1009),
  - SWFs whose frame RECT has a non-zero origin (the wrapper ignores the origin),
  - AVM1 content that loads children (they never load inside an AS3-hosted AVM1Movie).

The grab fires when MARKER first appears in flashlog (default: the last non-empty line of
output.txt), plus a 1 s settle. A test with an empty golden is grabbed DELAY s after the
window pin releases. There is no tick alignment here: use it for content that is static
by the time of the grab.

    python3 tools/flash-oracle/direct_shot.py <test_dir> -o out.png [--marker TEXT] [--delay 3]
        [--compare expected.png --tolerance T] [--window WxH]

--window: the projector window is resized to this just before the grab, so the test is scaled
(Stage.scaleMode stays showAll). For tests with player_options.viewport_dimensions.
"""
import argparse
import os
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import flashenv  # noqa: E402
import run_image  # noqa: E402
import run_trace  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("test_dir")
    ap.add_argument("-o", "--output", required=True)
    ap.add_argument("--marker")
    ap.add_argument("--quality", help="default: test.toml with_renderer.quality; reaches an AVM1 root only")
    ap.add_argument("--delay", type=float, default=3.0)
    ap.add_argument("--max-duration", type=float, default=12.0)
    ap.add_argument("--window", metavar="WxH", help="window size in px (default: the stage size)")
    ap.add_argument("--compare")
    ap.add_argument("--tolerance", type=int, default=0)
    a = ap.parse_args()
    d = a.test_dir
    gold_path = os.path.join(d, "output.txt")
    gold = [l for l in open(gold_path).read().split("\n") if l.strip()] if os.path.exists(gold_path) else []
    marker = a.marker or (gold[-1] if gold else None)
    swf = os.path.join(d, "test.swf")
    info = flashenv.swf_info(swf)
    w, h = int(round(info["width"])), int(round(info["height"]))
    window = tuple(int(v) for v in a.window.split("x")) if a.window else None
    if window:
        w, h = window
    shots = []

    def grab(denv):
        if window:
            subprocess.run([flashenv.XGRAB, "--resize", a.window], env=denv, check=True, capture_output=True)
        img, tree = run_image.grab_screen(denv, a.output + ".ppm", settle=1.0)
        shots.append({"image": img, "tree": tree})

    if marker is None:
        base = flashenv.PinGate

        class ShotGate(base):
            def poll(self, denv):
                base.poll(self, denv)
                if self.released and not shots and denv is not None:
                    self.shot_t0 = getattr(self, "shot_t0", None) or time.monotonic()
                    if time.monotonic() - self.shot_t0 >= a.delay:
                        grab(denv)

        flashenv.PinGate = ShotGate

    toml = run_trace.load_toml(d)
    frames = toml.get("num_frames") or toml.get("num_ticks") or 1
    _, reason = run_trace.run_direct(d, swf, frames, info["rate"], False, max_duration=a.max_duration,
                                     quality=a.quality or run_image.toml_quality(toml),
                                     triggers=[(marker, grab)] if marker else [])
    try:
        os.remove(a.output + ".ppm")
    except OSError:
        pass
    if not shots:
        sys.exit(f"no grab: marker {marker!r} never appeared (stop={reason})")
    crop, at = run_image.crop_stage(shots[0], w, h)
    if crop is None:
        sys.exit("stage not found in the window tree:\n" + shots[0]["tree"])
    crop.save(a.output)
    print(f"# direct shot: {a.output} {w}x{h} at {at} marker={marker!r} stop={reason}")
    if a.compare:
        print(run_image.compare(crop, a.compare, a.tolerance))


if __name__ == "__main__":
    main()
