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

**SWFRecomp passed it from the follow-up slice on** (§7). At landing (this slice) it failed, printing what Ruffle
prints on those two rows, for two reasons: the s28 emulation had the wrong model (the old bounds gated the live shape),
and its snapshot was taken at a clip's first shape query, so a clip first queried after the move got the new box as its
"old" one. Flash takes the old matrix from the render.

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

- Runtime: DONE in the follow-up slice (§7). `regression/avm1_hittest_shapeflag_stale_matrix` passes, and the other
  rows named here are unchanged.
- Drawing-API edge rule: DONE (§8). It turned out to be part of a stage-space pixel model: the point snaps to a whole
  stage pixel and the fill to 1/4 px before the edge rule applies.
- Open (§8 "Left open"): stroke hit tests under the same model (`regression/avm1_hittest_hairline` line 23); whether
  static shapes snap the point too (needs a DefineShape probe); the 1-in-12.5 rows FP32 misses on a 45° left edge.
- `RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 points here.

## 7. Closeout: the runtime slice (2026-11-29)

**What landed** (`a3f7afda8`):

- `action.c`: `actionHitTestStaleBounds` and its registry are gone. At every tick boundary
  (`actionDrainDpropsReleases`, which runs right after the previous tick's render in no-graphics, graphics and the
  browser loop), `actionRefreshHitTestSnapshots` copies the raw AS transform fields (`_x`, `_y`, scale, rotation, skew,
  `as_set_flags`, the exact `transform.matrix`) of `_root`, the `_levelN` roots and every AVM1 clip in
  `child_mc_cache` that is on stage and visible all the way up. A shape `hitTest` gates on the current bounds, then
  `htPrevWorldMatrix` builds the old world matrix by swapping the saved fields in around `getConcatMatrixForMC`. A clip
  not drawn at the last boundary (created this frame, invisible, off stage) caches its world matrix at its first shape
  query instead, which is p3's rule. The bounds arity, the mask test and `localToGlobal` stay live.
- **Not covered:** timeline (`PlaceObject`) matrices are read live. No capture shows a timeline move followed by a
  same-frame shape query, and snapshotting them would need a display-entry name lookup per clip per tick.
- `shape_hit_test.c` (edge rule, found by this slice): under the old matrix, the upstream line 41 point `(300, 400)`
  lands exactly on the donut's rightmost outer point. Our winding test, ported from Ruffle, counted that as outside, so
  the new model turned a passing line false. Probe **p4** (`2026-11-hittest-shapeflag-probes/p4/`, FP32 + Ruffle
  captured) shows FP32 counts a point on a right or top edge as inside and one on a left or bottom edge as outside,
  for lines and curves alike. Ruffle agrees on the square and differs on the circle (left in, right and top out).
  Static-shape crossings now use `<=` / `>= 0`, which is Flash's x rule; y was already `[y0, y1)`. The Drawing-API
  path still counts every edge in (9 p4 rows differ). That is open in §6. New `RUFFLE_VS_FLASH_DIFFERENCES.md` entry
  "Shape `hitTest(x, y, true)` on an exact edge".

**Cost** (callgrind, `profile_game_native.sh flasharchive/N 300 no-graphics`, inclusive Ir of
`actionRefreshHitTestSnapshots`): the first version cost 20.4M of 7.16B (0.28%), with 12.8M of that in the per-clip
ancestor walk. Stopping the walk at an ancestor already saved this boundary brought it to **14.0M of 7.33B (0.19%,
about 47K Ir per tick)**. That is far below N's ~13% run-to-run noise, so I kept the per-tick snapshot rather than a
writer-hook design. A cost that lands only on hit-tested clips cannot pass the regression row: its clip is first
queried after the move, so its old matrix has to exist before anyone asked. **Seedling: not measured.** It is AVM2,
which never registers clips in `child_mc_cache`, so its refresh saves `_root` only (tens of Ir per tick). That
conclusion comes from reading the code, not from a run.

**Local, both modes** (`--diff`): `regression/avm1_hittest_shapeflag_stale_matrix` passes (it failed before).
`avm1_hittest_shape_stale_matrix` passes. `avm1/movieclip_hittest_shapeflag` differs on the same 4 lines as the
baseline (171/173/175/177, accepted Cat 8), and lines 35/37/39/41 match. gnash `HitTest-v6`/`v7` pass and `v8` is
`ruffle_matched`, all as in the baseline. Probes p1, p2 and p3 now match their FP32 captures exactly.

**CI:** graphics `categories=all` run `46295731366` on `a3f7afda8`, `completed success`, all 30 shards. The results
were merged (`11c6680a7`). `corpus_status_diff.py a3f7afda8 WORKTREE --per-suite` over 5 073 rows: effective 4973 →
4971. There are no gains in the intersection; the new row is outside it because the baseline results (`d3415956c`)
predate the row, and it passes in this run. The two pass → output_mismatch moves are `avm2/swz` and
`avm2/loader_applicationDomain`. Both are the moves `6547eb091` booked when it retired their `flash_fixes`
([`2026-11-swz-signature.md`](2026-11-swz-signature.md) §"Runs"), and neither touches AVM1 hit testing. **No other
regressions, and no new crash statuses.** No no-graphics leg was run, because nothing changed in no-graphics-only code;
the weekly canary covers it.


## 8. Closeout: the Drawing-API edge rule (2026-11-29)

**What the brief assumed, and what the captures showed.** §6 framed this as "apply the static-shape tie-break to the
Drawing-API path". Two things were wrong with that. First, the pending-fill winding test (`drawingWindingLine`) already
gave the p4 tie answer; only the committed fill-triangle test (closed on every edge) differed. Second, a pure tie-break
cannot match p4: with the circle flattened to a polygon, no single nudge puts both its top point and its right point
inside. Four new FP32 probes (`2026-11-hittest-shapeflag-probes/p5`–`p8`, plus `p7v6`/`p7v7`, the p7 source built as
SWF 6 and 7) show a stage-space pixel model:

1. **Point snap.** The point is floored to stage twips, then rounded to a whole stage pixel: half-to-even at SWF 8
   (`20.5` → 20, `131.5` → 132), half-up at SWF 6 and 7 (every switch at `.5`). So `100.54` misses a fill whose left
   edge is at 100, and `200.04` hits one whose right edge is at 200.
2. **Fill quantization.** The vertices are quantized to 1/4 stage px (edges at 20.1 and 20.125 act as 20, 20.15 does
   not, 20.875 does not act as 21, 20.9 does). This is why the circle's top point is inside: its apex row becomes a short
   horizontal edge.
3. **Tie rule in stage space.** A point exactly on an edge takes the answer at the point nudged down, then left. Top and
   right edges are in, bottom and left out, in world coordinates (a 90°-rotated square is in on its world right and
   top edges). A slanted left edge running down-left is in.

A brute-force search over rounding modes (`model.py`, scratch) fitted rules 1–2 to all 44 p6/p7 switch points;
p8 then pinned the edge grid.

**What landed** (`a15ab994e`, `action.c`): `htSnapStagePx` (rule 1), `htQuarterPx` + `drawingTriHitStage`
(committed fill triangles in stage space), and `drawingWindingLineFP` + `drawingCmdWindingHitTestStage` (the pending fill).
`drawingCmdWindingHitTest` keeps its local form for the drop-target pick (`ng_drawing_art_contains_local`, not
probed). The shape arity's bounds gate also accepts the snapped point, with 3 twips of slack for the quantized edge.
All three changed sites are shared by every build (no `#ifdef` arm).

**Probes (native):** p4, p7, p7v6 and p7v7 match FP32 byte-for-byte. p5, p6 and p8 differ only on the rows FP32
misses on a 45° left edge (rows `floor(12.5k)` px below its top, apex included). That looks like FP32's edge-stepping
rounding and is not modelled.

**Local, both modes:** unchanged: `avm1/movieclip_hittest_shapeflag` (the same 4 lines, 171/173/175/177),
`hittest_lockroot`, `hittest_morph`, `hittest_morph_input`, `hittest_winding_rule`, `movieclip_hittest`, gnash
`HitTest-v6`/`v7`, `DrawingApiTest`, `masks_test`, `masks_test2`, `RollOverOutTest`, `MovieClip-v6`/`v7`/`v8`, and
regression `avm1_hittest_shape_stale_matrix` and `avm1_hittest_shapeflag_stale_matrix`. `HitTest-v6` line 75 (stage x 20.5
after `_root._xscale = 50`, FP32 `true`) is what exposed the version split in rule 1. A half-to-even-only first build
broke it.

**Goldens:**
- New `regression/avm1_hittest_drawing_edge_rule` (FP32 golden, 140 lines).
- `regression/avm1_hittest_hairline` had a Ruffle golden. FP32 differs on two lines, so it now carries the FP32
  capture. Line 5 `(150, 99.6)` is now `true` in ours too, through the snapped bounds gate. Line 23 `sq.hitTest(300, 350)` is `false` in FP32
  and `true` in ours. It is a point on a hairline over a fill's left edge, and the stroke test has no FP32 model. The row
  therefore fails, deliberately.

**CI:** graphics `categories=all` run `46306166856` on `a15ab994e`, `completed success`, merged `a07851ea5`.
`corpus_status_diff.py a15ab994e WORKTREE --per-suite` over 5074 rows: effective 4972 → 4971. The one pass →
output_mismatch is `regression/avm1_hittest_hairline`, the golden correction above (27/28). `from_gnash/.../HitTest-v8`
moved ruffle_matched → pass, and the new row passes outside the intersection. **No other moves, and no new crash
statuses.** No no-graphics leg was run: nothing changed in no-graphics-only code, and local no-graphics matched graphics row
for row.

**Left open:**
- ~~Strokes under the same model (hairline line 23)~~ **Closed at stage scale 1 on 2026-12-23** (`c912f2536`). The two existing
  goldens were enough, no new probe was needed: a stroke is hit half a stage pixel to the right and down.
  `regression/avm1_hittest_hairline` passes.
- Static shapes: whether `shape_hit_test.c` should snap the point and quantize too (rules 1–2). It needs a DefineShape
  probe, which MTASC cannot build directly.
- The 45° left-edge misses (rule 4 in the RvF entry).
- Whole-pixel rounding of `hitTest(x, y, true)`. AVM2's `hitTestPoint(x, y, true)` tests a thick closed outline at a whole
  pixel, a half going to the even one (`regression/avm2_hole_ties`, FP32). AVM1 may do the same for outlines; not captured.
- Scaled windows. Every capture ran at stage scale 1, so "stage px" and "device px" could not be told apart.
