# `movieclip_hittest_shapeflag`: what Flash Player 32 does, and an issue draft (2026-11-29)

Follow-up to [`2026-11-ruffle-issue-search.md`](2026-11-ruffle-issue-search.md), which left this test as the one strong
upstream report still worth filing and named Ruffle issue
[#3244](https://github.com/ruffle-rs/ruffle/issues/3244) as a possible mechanism without checking it. This slice ran
probes in FP32 and in Ruffle and built a minimal regression test. The maintainer will file the issue in person; the
draft is in §5. Nothing has been posted to GitHub.

## 1. The upstream test

`avm1/movieclip_hittest_shapeflag` (SWF 15, 800x800 stage, decompiled with JPEXS). Frame 1 places `clip`: a red donut
(outer radius 50 px, inner radius 20 px) scaled 3x at (400, 400), so the ring runs from 60 px to 150 px out. The frame
script hit-tests nine points, then does this:

```actionscript
trace("// donut, root transformed");
_root._x = 400;
_root._xscale = 50;
doHitTest(400,400); ... doHitTest(300,400);   // clip.hitTest(x, y, true)
_root._x = 0;
_root._xscale = 100;
```

The disputed lines are the four ring points at distance 100: Ruffle's golden says all four are `true`, and FP32 says
only `(300, 400)` is (`ruffle-tests/upstream-reports/avm1/movieclip_hittest_shapeflag.md`, capture-backed on Linux x2,
no-pin and Windows).

**Ruffle** (`origin/master` `ebaaae867`, `core/src/avm1/globals/movie_clip.rs` `hit_test`): "the point is in root
coordinates". It maps the point through `_root`'s matrix to world space, then calls `hit_test_shape` with the clip's
current world bounds and matrix. A `_root` transform moves the point and the clip the same way, so it can never change
the answer, and the transformed block repeats the untransformed one: all four `true`.

## 2. Probes

MTASC, SWF 8, drawing-API shapes, `onEnterFrame` tick counter. Each was captured with
`tools/flash-oracle/run_trace.py` (FP32 32,0,0,465 Linux debug projector, pinned direct) and run in the local Ruffle
exporter (`0ddd12b6a`, 2026-11-20). None of the 10 Ruffle commits from there to `origin/master` touches the hit-test
code. Sources and both outputs: [`2026-11-hittest-shapeflag-probes/`](2026-11-hittest-shapeflag-probes/).

**p1: one square, `_root._x` vs the clip's `_x`, same frame vs next frame.** Square at root-local x 100–200, `_root._x =
200`; points 150 (root-local hit), 350 (hit if the point were stage-global), -50 (hit if the point went through
`_root`'s new matrix but the clip's matrix stayed old). The shape arity is false at all three points in the frame of the
change, and at frame 1, 3 and 4 alike. One frame later it reads the root-local answer. `hitTest(x, y, false)` reads the
root-local answer at once. Moving the clip itself (`sq._x = 300`) behaves the same way. Ruffle differs on the 4
same-frame shape rows (`true` everywhere a root-local hit is).

**p2: two squares in one clip (the discriminating probe).** Local x 0–100 and 200–300, then `c._x = 150` in tick 2, so
the squares are at 150–250 and 350–450 and their bounds are 150–450.

| point (same frame) | now | before the move | FP32 shape | Ruffle shape |
|---|---|---|---|---|
| 225 | left square | right square | true | true |
| 275 | **gap** | right square | **true** | false |
| 325 | gap | gap | false | false |
| 400 | right square | outside the bounds | **false** | true |

The next frame is correct (225 true, 275 false, 400 true). Also in p2:

- Moving the clip away and back in the same frame (`c._x = 500; c._x = 150`) gives the correct answers, so Flash is not
  just returning false for a clip whose matrix changed.
- Reading `c._width` and `c.getBounds()` after a move does not refresh the stale matrix.
- `c._xscale = 50` behaves the same way as a move: x=75 (gap now, the left square before) is true, and x=125 (the
  right square now) is false.

**p3: where the old matrix comes from.**

- A clip created in frame 1, moved to x=200 and then hit-tested sees x=200. So the cached matrix is not the one the clip
  was created with; the first shape hit-test takes it.
- Moved again to x=400 in the same frame, the clip still sees x=200 (450: false).
- Made invisible in frame 2, then moved in frame 3: it sees the move at once. A frame boundary clears the cache, and an
  undrawn clip gets no new one from the render.

## 3. Verdict on #3244: confirmed, and made more precise

#3244 says that in Flash a shape `hitTest` "returns true only when a hit occurs in both the current frame and the
previous frame". The probes confirm that: in the frame the clip's matrix (or an ancestor's) changes, the shape arity
uses the matrix from before the change. They also show exactly how the two frames combine:

> In the frame where the clip's world matrix changed, `hitTest(x, y, true)` maps the point through `_root`'s
> **current** matrix, rejects it against the clip's **current** world bounds, and then tests the shape with the clip's
> **previous** world matrix (the one from the last render, or from the first shape hit-test since then if the clip was
> not drawn). `hitTest(x, y, false)` uses the current matrix only.

"A hit in both frames" (current shape AND old shape) is close, but it is refuted by p2 x=275: that point misses the
current shape and FP32 still says true. The current-bounds gate is what makes p1 x=-50 false.

The model also explains every line of the upstream donut block. After the root transform, the point (300, 400) maps to
world (550, 400). That is inside the current bounds of the squashed donut (x 525–675), and with the old matrix (centre
(400, 400), outer radius 150) it falls exactly on the outer edge: Flash says true. The other three points map to world
(600, 500), (650, 400) and (600, 300), all outside the old ring: false.

**It supersedes our s28 model.** The s28 slot (`2c639b2a0`, `action.c` `actionHitTestStaleBounds`, test
`regression/avm1_hittest_shape_stale_matrix`, `RUFFLE_VS_FLASH_DIFFERENCES.md` §s28) uses old bounds plus the current
shape. For a single filled convex shape that is the same as current bounds plus the old shape: both mean "inside both
the old and the new shape". That is why it fits all 28 of its probe lines, the 3 upstream lines and the gnash
`HitTest.as` assertions; I checked the gnash `_x`/`_xscale`/`a._y` blocks under both models and both fit. Only a shape
with a hole or a gap tells them apart, and FP32 picks the old shape.

## 4. Regression test and our own result

`ruffle-tests/tests/swfs/regression/avm1_hittest_shapeflag_stale_matrix/`: `HitTestStale.as` (source and build line in
its header), `test.swf`, `test.toml` (`num_frames = 5`), and `output.txt` = the FP32 capture (Linux and Windows
byte-identical):

```
moved: c._x = 150
hitTest(400, 50, true)  = false  // inside the moved right square
hitTest(275, 50, true)  = true  // gap now; the right square before the move
hitTest(400, 50, false) = true  // bounds
next frame
hitTest(400, 50, true)  = true
hitTest(275, 50, true)  = false
```

Ruffle prints `true` / `false` on the two "moved" shape rows.

**SWFRecomp fails it** (`verify_output.py --test=avm1_hittest_shapeflag_stale_matrix`, no-graphics, 2026-11-29): it
prints what Ruffle prints on those two rows. There are two reasons:

1. **Wrong model** (§3): the old bounds gate the live shape.
2. **Snapshot timing:** a clip gets a snapshot at its first shape query, and is refreshed at tick boundaries only after
   that. Here the clip is first queried after the move, so the "old" box is the new one. Flash takes the old matrix from
   the render.

I did not change the runtime. Fixing (1) alone means storing a matrix instead of a box (about 30 lines in
`action.c`), but it flips no graded row. Fixing (2) needs the render-time world matrix of every drawn clip, or a hook on
every matrix writer, and that is not small. The upstream test's lines 35/37/39 already pass under the s28 code. No CI run
was needed for this commit; the new row is graded on the next normal run, as an honest failure.

## 5. Issue draft (for the maintainer to post)

> Ruffle's AI Tool Use Policy (`CONTRIBUTING.md`) allows LLM help but says "Do not use LLMs to interface with
> maintainers". The maintainer posts this and answers follow-ups personally. The disclosure line below is part of the
> text. Everything here was learned by running Flash Player and reading its trace output; nothing was decompiled except
> Ruffle's own test SWF.

**Title:** AVM1: `hitTest(x, y, true)` uses the clip's previous matrix in the frame the clip moved
(`movieclip_hittest_shapeflag` golden isn't Flash's output)

**Body:**

In Flash Player, `MovieClip.hitTest(x, y, true)` called in the same frame as a change to the clip's matrix (or an
ancestor's, including `_root`) tests the shape with the matrix from **before** the change. The point is still checked
against the clip's **current** bounds first. From the next frame on, it uses the current matrix. Ruffle always uses the
current matrix. This is a concrete, deterministic case of #3244.

Minimal repro (MTASC, `-version 8 -header 500:100:30`):

```actionscript
class HitTestStale {
    static var tick = 0;
    static function square(m, x0) {
        m.moveTo(x0, 0); m.lineTo(x0 + 100, 0); m.lineTo(x0 + 100, 100);
        m.lineTo(x0, 100); m.lineTo(x0, 0);
    }
    static function main() {
        // Two 100x100 squares in one clip: local x [0,100] and [200,300].
        var clip = _root.createEmptyMovieClip("c", 1);
        clip.beginFill(0xFF0000); square(clip, 0); square(clip, 200); clip.endFill();
        _root.onEnterFrame = function() {
            HitTestStale.tick++;
            var c = _root.c;
            if (HitTestStale.tick == 2) {
                c._x = 150; // squares now at x [150,250] and [350,450]
                trace("moved: c._x = 150");
                trace("hitTest(400, 50, true)  = " + c.hitTest(400, 50, true) + "  // inside the moved right square");
                trace("hitTest(275, 50, true)  = " + c.hitTest(275, 50, true) + "  // gap now; the right square before the move");
                trace("hitTest(400, 50, false) = " + c.hitTest(400, 50, false) + "  // bounds");
            } else if (HitTestStale.tick == 3) {
                trace("next frame");
                trace("hitTest(400, 50, true)  = " + c.hitTest(400, 50, true));
                trace("hitTest(275, 50, true)  = " + c.hitTest(275, 50, true));
                delete _root.onEnterFrame;
            }
        };
    }
}
```

Flash Player 32 (32,0,0,465 debug projector; Linux and Windows give identical output):

```
moved: c._x = 150
hitTest(400, 50, true)  = false  // inside the moved right square
hitTest(275, 50, true)  = true  // gap now; the right square before the move
hitTest(400, 50, false) = true  // bounds
next frame
hitTest(400, 50, true)  = true
hitTest(275, 50, true)  = false
```

Ruffle (exporter built from `0ddd12b6a`; the hit-test code is unchanged on current master):

```
moved: c._x = 150
hitTest(400, 50, true)  = true  // inside the moved right square
hitTest(275, 50, true)  = false  // gap now; the right square before the move
hitTest(400, 50, false) = true  // bounds
next frame
hitTest(400, 50, true)  = true
hitTest(275, 50, true)  = false
```

The `x=275` row shows that this is not "a hit in both frames": the point misses the current shape, but it is inside
the current bounds and inside the old shape, and Flash says `true`. Other probes, also run in FP32:

- The same happens after `_root._x` or `_root._xscale` changes.
- A clip moved away and back within one frame answers correctly.
- Reading `_width` or calling `getBounds()` does not refresh the old matrix.
- For a clip that was never drawn, the "old" matrix is the one at its first shape `hitTest` that frame.

The `// donut, root transformed` block of `tests/swfs/avm1/movieclip_hittest_shapeflag` hits this: it sets
`_root._x = 400; _root._xscale = 50` and hit-tests in the same frame script. Flash Player 32 prints `false` for
`hitTest(400, 500, true)`, `(500, 400, true)` and `(400, 300, true)`, where the golden has `true`. The rest of the file
matches. Under the rule above, `(300, 400)` maps onto the outer edge of the donut at its old position and stays `true`,
and the other three map outside it. So the golden's three `true` lines look like Ruffle's output rather than Flash's.

Checked: Flash Player 32,0,0,465 debug projectors, Linux and Windows. Other Flash versions were not checked.

_This report was prepared with help from an LLM (Claude): it wrote the probe SWFs and ran them in Flash Player and in
Ruffle. I have checked the captures above myself._

> Before posting, the maintainer should confirm that last sentence is true, or reword it; per our own disclosure rule
> (memory `ai-disclosure-honest-review-claims`) it must not imply a review that did not happen. Attaching the
> `test.swf` from the regression test lets Ruffle reproduce without MTASC.

## 6. Next

- Runtime (optional, an M-sized slice): switch `actionHitTestStaleBounds` to a stale-matrix shape test with the
  current-bounds gate, and take the snapshot at render time for drawn clips. The success criterion is that
  `regression/avm1_hittest_shapeflag_stale_matrix` passes with `avm1_hittest_shape_stale_matrix`,
  `avm1/movieclip_hittest_shapeflag` lines 35/37/39 and the gnash `HitTest-v6/v7/v8` rows unchanged. Price the per-tick
  cost on N/Seedling before landing it.
- `RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 now carries a note that points here (2026-11-29).
