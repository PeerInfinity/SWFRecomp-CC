# Project state: SWFRecomp-CC

## In brief

SWFRecomp-CC is an ahead-of-time recompiler for Flash: it turns a SWF's ActionScript bytecode (AVM1 and AVM2) into C,
which is compiled with a C runtime into a native program or a WebAssembly + WebGPU page. The target is the behaviour
of Flash Player 32. Ruffle's test corpus is the measuring instrument, and a real Flash Player 32 settles any case
where Ruffle's expected output is wrong. See the [README](../../README.md) and
[`ARCHITECTURE.md`](../ARCHITECTURE.md) for the full picture.

**Where it stands.** On the graphics run of 2026-12-26, about 97% of the upstream corpus rows pass, about 2% fail only
where Ruffle fails too (`ruffle_matched`, not a Flash pass) and under 2% fail; nearly all of this project's own
`regression` rows pass. The exact counts, and what a row is (a test, or one per-version variant of a test), are in the
README's [Headline results](../../README.md#headline-results); the live per-suite tables, which CI regenerates on every
run, are [`RUFFLE_RESULTS_GRAPHICS.md`](../../ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md), and the per-test
comparison with Ruffle's own flags is [`RUFFLE_COMPARISON.md`](../../ruffle-tests/results/RUFFLE_COMPARISON.md). The
denominator moved on 2026-11-28 when per-version variants became their own rows (142 new rows, 66 failing because the
runtime has no player-version knob; [`variant-grading.md`](variant-grading.md)); nothing on the older rows changed
status. The figures in the sections below were recorded at an earlier closeout and are older than those tables.

The rest of this page is the working state kept by and for the agent sessions that develop the project: dense, full
of session numbers and internal terms ([`GLOSSARY.md`](../GLOSSARY.md) decodes them).

---

**As of:** 2026-12-26, after fan-out session 34 (code `a5ba2aa05`). **Maintained by:** each fan-out coordinator at
closeout (update §1–§3), plus any one-task session that changes a track's status (update §4).
**Companion:** [`NO_GO_REGISTER.md`](NO_GO_REGISTER.md) lists everything ruled not worth doing, each entry with a
reopen criterion.

This page replaces the stale headline numbers in [`OVERVIEW.md`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/_investigation/OVERVIEW.md) (history repo) (2026-07)
and `feature-priority-map.md` (2026-07). Per-session detail lives in `polish-sweep-arc.md` (trace, §35 = s34) and
`graphics-fanout-playbook.md` (pixels, §33 = s34).

**The goal** (the maintainer's ruling, 2026-11-24): match **Flash Player 32**, not Ruffle. Ruffle's test corpus is the
instrument. A Ruffle golden that FP32 proves wrong gets corrected in `ruffle-tests/flash_fixes/`, never chased. The
oracle is a real FP32 projector, scripted locally (`tools/flash-oracle/`).

## 1. Corpus state (Ruffle test suites)

Source: the s34 FINAL runs. Graphics `51947942400` (results `93837ee87`); no-graphics `51947957017` (results `0ac21bb58`). The no-graphics run has the same rows except `audio/aac` and `avm2/audio_computespectrum`, which fail there. Never quote these
forward: re-read the newest results (memory `ci-baseline-must-be-read-fresh`).

### Trace (graphics mode)

| suite | rows | pass | ruffle_matched | failing | effective |
|---|---:|---:|---:|---:|---:|
| from_avmplus | 1574 | 1572 | 0 | 2 | 99.9% |
| avm2 | 1392 | 1385 | 4 | 3 | 99.8% |
| avm1 | 882 | 878 | 2 | 2 | 99.8% |
| regression | 819 | 818 | 0 | 1 | 99.9% |
| from_gnash/actionscript.all | 371 | 246 | 66 | 59 | 84.1% |
| from_shumway | 229 | 228 | 0 | 1 | 99.6% |
| visual | 157 | 157 | 0 | 0 | 100% |
| from_gnash/misc-ming.all | 120 | 111 | 5 | 4 | 96.7% |
| from_gnash/misc-swfc.all | 24 | 21 | 2 | 1 | 95.8% |
| from_gnash/misc-swfmill.all | 22 | 20 | 1 | 1 | 95.5% |
| timeline | 21 | 21 | 0 | 0 | 100% |
| mixed_avm | 12 | 11 | 0 | 1 | 91.7% |
| text | 12 | 12 | 0 | 0 | 100% |
| fonts | 11 | 11 | 0 | 0 | 100% |
| from_gnash/misc-mtasc.all | 9 | 8 | 1 | 0 | 100% |
| stage3d | 9 | 9 | 0 | 0 | 100% |
| swf | 9 | 9 | 0 | 0 | 100% |
| audio | 5 | 5 | 0 | 0 | 100% |
| import_assets | 3 | 3 | 0 | 0 | 100% |
| **total** | **5681** | **5525** | **81** | **75** | **98.7%** |

**Read "effective" with care.** `ruffle_matched` (rm) means "our diffs are a subset of Ruffle's diffs". It is not a
Flash pass: most of these rows have Flash goldens and are real gaps (re-derive per row before citing).
- 133 of the 156 rows that do not pass are per-version variants (`__fpN`): they record an older player, and the runtime
  has no player-version setting ([`variant-grading.md`](variant-grading.md)).
- Hidden work on bare rows: 13 rm + 10 failing.
- `regression/` is our own fixture suite, goldens mostly FP32 captures.

**The 10 failing bare rows**, all with a verdict in `NO_GO_REGISTER.md` §1a: `avm1/globals_monkeypatch`, `avm1/movieclip_hittest_shapeflag`, `avm2/avm1_root`, `avm2/bom`, `avm2/loader_load`, `ecma3/Statements/eforin_001`, `ecma3/Statements/eforin_002`, `from_shumway/esc`, `mixed_avm/avm1_loads_avm2`, `regression/avm2_gradient_focal_steps`.

### Pixels (graphics `images=true`)

- **955 pass / 40 fail** (interim runs: arc §35; every named move: the ledger in the history repo).
- s34 Flash models: curve steps of older movies; where text is cut, its colours and the ramps of "advanced" text by font name; groups of ALPHA and ERASE children, of clips made by scripts and of button records (playbook §33).
- s33 Flash models: edges by the SWF version of the root movie; mask edges, morphs, loaded movies and text at HIGH; "advanced" text with alignment zones; gradients and blends in whole levels; cached clips as bitmaps (playbook §32). Browser builds draw these edges too, by default.
- s32 Flash models: HIGH fills and strokes with 16 samples (graded builds); gradients, filters and turned objects by Flash's integer rules; LOW caps, joins, curves and text (playbook §31).
- s31 Flash models: HIGH vertices on the quarter-pixel grid; LOW shapes rasterised from their paths row by row; one
  bitmap sampler (with CPU-built mips) for fills, AVM2 `Bitmap` objects and AVM1 `attachBitmap`. Earlier: drawing-API and
  timeline HIGH curve flatten 0.01 px, LOW field-local pen, HIGH text coverage, the LOW stroke raster, seams.
- 216 entries correct goldens and test settings to FP32 through `ruffle-tests/flash_fixes/fixes.json`.
- Flash-exact HIGH AA: DONE in s32 for fills and strokes, in s33 for masks, text and browser builds (the s29 NO-GO measured 16 samples, not Flash's grid; `NO_GO_REGISTER.md` §1b). The residual convex stroke excess is NO-GO (s30).

### Trajectory

| when | trace effective | pixels pass | note |
|---|---|---|---|
| 2026-07-24 | 3211 / 4463 (71.9%) | n/a | full corpus imported |
| 2026-07-31 | 3999 / 4421 (90.5%) | n/a | feature-priority arcs |
| s25 (2026-11-22) | 4622 / 4662 | 561 / 613 | |
| s27 (2026-11-24) | 4781 / 4819 | 626 / 665 | real Flash oracle arrives |
| s28 (2026-11-26) | 4827 / 4864 | 545 / 685 | Flash over Ruffle: +75 trace by name, −101 priced pixels |
| s29 (2026-11-27) | 4860 / 4893 | 552 / 692 | +34 trace by name, 0 regressions; flash_fixes 62 → 93 |
| s30 (2026-11-27) | 4891 / 4921 | 564 / 701 | +30 trace by name (26 rm→pass), 0 real regressions; pixels +3 / 0; flash_fixes 93 → 100 |
| s31 (2026-12-24) | 5211 / 5294 | 621 / 750 | variant rows and 446 new Ruffle commits in the denominator; trace passes 4802 → 5064, rm 210 → 147; flash_fixes 98 → 104 |
| s32 (2026-12-24) | 5323 / 5397 | 711 / 782 | trace passes 5064 → 5237, rm 147 → 86, 103 new rows; flash_fixes 104 → 188 |
| s33 (2026-12-25) | 5502 / 5577 | 870 / 911 | trace passes 5237 → 5421, rm 86 → 81, 180 new rows; flash_fixes 188 → 213 |
| **s34 (2026-12-26)** | **5606 / 5681** | **955 / 995** | trace passes 5421 → 5525, 104 new rows, no row lost; flash_fixes 213 → 216; a third of a session's size (16 slots) |

## 2. Worth doing: corpus (ranked; detail in arc §35.4 and playbook §33)

The trace axis is done but for rows with a verdict (register §1a, `ruffle-tests/policy/`). What is left is small and in pictures, and in what games do that no test does. A session 35 of the old size has no board; single slots or a local ladder fit better.

**PAUSED: ⚖ the maintainer 2026-12-26, "Pause the test work here".** The list below stays as it is; start nothing on it until the maintainer says so.

1. **Browser speed with Flash's whole picture:** `HIGH_SCENE` and `EXACT_BLEND` are built in and off, because N would fall from 93 to 63 frames a second. Scenes that stand still are free since s34; scenes in which most things move are the rest (arc §35.4).
2. **Browser input leftovers:** keys that stay down after `blur`, `Event.MOUSE_LEAVE`, the hand over a link in a text field, the order of keys and mouse within one frame. (A finger drag plays the game on the game page templates since 2026-12-26, ⚖ the maintainer: `touch-action: none`; the recompiler page and the demo page still scroll.)
3. **Text:** `acid-text-x`; "advanced" letters that overlap (AVM2, LOW); `hscroll` in SWF 8 movies moves by whole letters; the text field in a filtered AVM1 sprite is missing.
4. **Groups:** OVERLAY of a cached child at half alpha (rule known); `BitmapData.draw` at HIGH in a translucent LAYER.
5. **AVM1 names:** fields placed by the timeline with a path as their variable (needs a capture).
6. **Goldens:** root pictures for the three rows left in `ruffle-tests/wrapper_goldens.txt` (`w1-curve-steps` measured two of them: 6,478 and 2,192 channels off).
7. **AVM2 mouse, capture in hand:** in graded builds the start of the frame rectangle is not added to the mouse; in browser builds it is, as in Flash (arc §35.4).
8. **AVM1 movie loaded by an AVM2 one:** a button without methods hides nothing there (needs a capture; `w1-mouse-rest-report.md`, "Not finished").

## 3. Not worth doing (summary; full register in `NO_GO_REGISTER.md`)

- **Trace:**
  - shumway `esc` and other runtime-compiled ABC (AOT ceiling);
  - the `avm2/avm1_root` temporal rule (two gates refuted);
  - `eforin_*`, `bom` and `loader_load` (Flash itself is nondeterministic);
  - rows whose goldens record a Flash crash or hang;
  - platform-split rows with Windows-FP32 goldens (soft: only if we decide to target Windows FP32).
- **Pixels:**
  - recovering the 101 priced Ruffle-golden losses (only an FP32 capture reopens one);
  - the device-text rows from an unreproducible Windows host;
  - AVM1 fields without "use outlines" while `embedFonts` is false (Flash uses the machine's font).
- **Infra/perf:**
  - the AVM2 nursery/generational allocator (ceiling <1.10x), inline slots, quadtree pooling;
  - GC mid-method (use-after-free);
  - ABC_OPT -O2/-O3;
  - linking Ruffle's render crates (user decision 2026-07-29);
  - WSL Chrome perf numbers;
  - frame-rate A/Bs for sub-ms effects.
- **Overturned verdicts:** about 50 standing verdicts fell in s26–s29 alone (register §2). Treat every NO-GO as a
  claim to re-test, not an instruction.

## 4. Beyond the corpus: games, browser, perf, tooling


### 1. N (Metanet ninja): playable in the browser, pixel parity vs Flash

- **State:** The game is playable natively and in the browser. Level completion and death/retry work. Episodes 0–2 (levels 0–4) have routes that are byte-identical across Ruffle exporter, native and browser (s26–s27). Since s28 the work is pixel parity against **Flash 32**: the thin-stroke snap rule (`09b2c9130`), the drawing-API stroke snap (`e81d27317`), and the cap/corner rule for snapped strokes plus signed noScale width (`03527a3f8`, 2026-11-26). N's ep1 pixel diff improves on every tick.
- **Status:** PARKED at its stroke floor (s29). `n-seam-caps` (`faeaaba4b`, 2026-11-26) landed the seam rule — Flash caps a closed seam only when snapping separates its ends, else joins — and it was N-NEUTRAL on ep1 (the expected gain was phase luck). w3 (`2d40d3799`) made wide un-snappable drawing-API seams joins again.
- **Next step:** none funded. The remaining N stroke residue is AA granularity; Flash-exact HIGH edges are the browser's default since s33 and cost N no frames on a real GPU (`NO_GO_REGISTER.md` §1b), so the condition for reopening the ladder is met; whether to is the maintainer's decision.
- **Ruled out:**
  - "A closed stroke seam is a join." Flash caps it (arc `polish-sweep-arc.md` §29.2; n-join-disc).
  - Moving the quad ends to place snapped corners. It cracked corners, and the ledger caught it (n-join-disc §3.1).
  - Removing the W ≥ 2 cap/corner residue per vertex. It comes from AA granularity (4 MSAA samples vs Flash's 16) and needs an analytic-coverage pass (n-join-disc §5, item 3).
  - "The drawing-API snap costs ~0.7 ms/frame." An in-wasm timer measured +0.11 ms (arc §29.2).
  - Fixing the L1 trap-switch 27 px. It is a Ruffle tessellation-cache artifact, so the Flash rule was kept (`SWFRecomp-CC-history:SWFRecompDocs/plans/n-trap-stroke-report.md`, s26).
  - "Coin streaks persist." They are N's authored pickup morphs; one SwiftShader screenshot made it look like a bug (`SWFRecomp-CC-history:SWFRecompDocs/plans/n-gold-residue-report.md`, 2026-11-22).
  - The edge dots on ragdoll limbs. They come from Ruffle's 0.1 px curve flattening; ours draws the exact curve (`SWFRecomp-CC-history:SWFRecompDocs/plans/n-ragdoll-strokes-report.md`, s27).

### 2. N procgen substrate: level generator, portals, JS physics

- **Status: CANCELLED (the maintainer, 2026-11-26).** The whole arc is cancelled: the level-load/detect substrate, the level
  generator (P0–P2 had been done), portals, and the `nPhysics.js` reimplementation. Do not fund any part of it.
- **What stays:** the existing code and docs remain in place; nothing was deleted. The N pixel-parity ladder (§1) is a
  separate track and is NOT affected.
- **Reopen:** only by a new decision from the maintainer (`NO_GO_REGISTER.md` §1d).

### 3. Other AVM1 browser games (Doodle Jump, Pacman, Tetris, Minesweeper) and the DJ level loader

- **State:**
  - DJ level loader: the injected-AS procgen levels render on Ruffle, native and WASM, and the runtime `_alpha` fix landed (2026-06-12).
  - Pacman: the movement, keyboard, ghost and death-resume fixes are from 2026-06-24/25.
  - Minesweeper interactivity is DONE.
  - The newest evidence is a Tetris wasm build break. It turned out to be stale RecompiledScripts, and `build_test.sh` now regenerates stale C (`60877dc63`, 2026-11-25).
- **Status:** PARKED.
- **Next step:** The DJ PLAY freeze is FIXED (s29 `3fd694def`: an infinite same-frame self-goto requeue on 1-frame clips, in every build); DJ plays 3/3 seeds in the browser. The blue bitmap now draws. Still UNCONFIRMED: the brown platform break animation (memory `dj-platform-rendering`).
- **Ruled out:**
  - "The Tetris wasm break is attached-goto code." It was stale generated C (arc §29.2).
  - Wall-clock browser screenshots for fast game moments. Use exact-tick native PNGs or event-driven shots instead (dj-level-loader, 2026-06-12).

### 4. Browser/WASM parity (browser ladder + gate inventory)

- **State:**
  - s27 local ladder ported CI's eager placement init, per-tick advance order, and parked-root frame behaviour into the browser. It also made every browser link fail on any wasm-ld warning (`c8ed0e679`).
  - s28 sent root gotos and attached-clip gotos through the CI arms and deleted `advance_attached_clip_frames` (`dc6c75a64`, `a9fb68b42`, 2026-11-26). Browser audio is now an AudioWorklet (`0cb5464e5`, 2026-10-19).
- **s29 (local ladder, 3 slices):** goto(current frame) = stop/play only in EVERY build, CI was the wrong side (`c91637b7a`); the DJ freeze (`3fd694def`); natural-advance frame scripts as ONE exec list by place_seq across nested/timeline/attached clips, all builds (`078350610`, kill switch `SWF_EXEC_ORDER_MERGED=0`).
- **s30 (local ladder, 5 slices):** attach-child early advance gated + loopback place warning gone (`3944257a4`, browser-only); nested swapDepths/removeMovieClip act on the parent sprite's list, ALL builds (`92f7d5e8a`); timeline-sprite self-goto ported + a sprite's own GotoFrame opcode applies inline in ALL builds (`171b302e4`, `dd2f979a5`, corpus-neutral on CI); clip-event enterFrame order = CI + later-frame child init ungated (`cd519d658`, browser-only); the pending-finalize queue + slot unload events ported (`b8671fd2f`, browser-only). The browser = FP32 on the 3 exec-order fixtures.
- **s31 (local ladder, 5 slices):** REPLACE keeps the clip and `tagSetInstanceName` renames it; onLoad and nested onUnload; the root
  loop wrap; text-field methods and event callbacks; loaded movies, MovieClipLoader events and `call()` (`963ffaea2`). An attached
  clip whose playhead does not move now gets `onEnterFrame` on every tick, in all builds (`363f5cc96`; the native build called it once).
- **s32 (local ladder, slice 1):** the slash-path and variable resolvers, the unload of children a looping sprite drops, and dragging:
  `startDrag` now moves the clip in the browser and `_droptarget` is written. A one-frame movie that only waits for a click no longer goes dead.
- **s34 (cloud slots, played here):** the mouse inside a canvas's border and scaling, the wheel, a release outside the canvas, touch, the cursor (`8bffd1d6b`, `38475b7f0`); a button acts at the mouse event, by a replay of the browser's events (`e2cfdb219`, ⚖ the maintainer 2026-12-26); text and edges scanned on the stage's grid (`a5ba2aa05`). `tools/browser-test/input_probe` plays mouse, wheel and touch in Chrome.
- **Gate inventory:** triaged. 357 sites, 95 flagged: 5 `OPEN`, 72 closed, 18 unprobed. A gate can hide in a macro that the
  browser defines as `0`; the scan does not see those.
- **Status:** ACTIVE. It is a local ladder between sessions.
- **Next steps, in order:** (1) the two memory-safety gates, `dlr_rebase_queue_cb` and `dlr_scrub_queue_cb` (`tag.c`): a display list
  that grows can leave queued constructors with a stale pointer; (2) clicks inside a loaded movie do nothing in the browser (Doodle Jump and
  Snake loaded into a clip; cause unknown, not checked natively); (3) the other 16 `unprobed` gates, one probe movie each.
- **Ruled out:**
  - "Browser gaps are action.c arms." The eager-init, advance-order and parked-frame gaps were in `tag.c`/`swf.c` (arc §28 standing verdicts).
  - The action.c-only `SWF_BROWSER_ARMS_TU` harness as a verdict. Confirm in the real browser via child_probe (memory `browser-wasm-gate-inventory`, s27).
  - "We caught most browser branch bugs." The hit rate did not fall once exposure is accounted for (gate-inventory note, 2026-07-23).

### 5. AVM1 performance (browser games)

- **State:**
  - The property-lookup hash gate and the per-object hash index cut DJ instructions by 49% (June 2026).
  - Browser frame CPU is dominated by per-shape GPU `writeBuffer`, not AVM1 walks.
  - The newest evidence is that the attached-clip pump's O(n²) root sort cost N 1.5 ms/frame; it was fixed back to parity (`10b5dff69`, 2026-11-21).
- **Status:** PARKED.
- **Next step:** String-ID interning (`SWFRecompDocs/plans/string-id-interning-plan.md`; "Planned, not started", 2026-07-04; no size given, but it touches stack value representation and many opcodes). It is only worth doing if a game is CPU-bound, since browser AVM1 cost is mostly writeBuffer.
- **Ruled out:**
  - Adopting upstream's concurrent GC, locks or AS2-prelude stdlib for perf (`wasm-game-performance-profiling` note, June).
  - Thread-safety from upstream: near-zero benefit for 455 globals / 208 signatures of cost (`SWFRecompDocs/upstream-comparison/`).
  - The NO_GRAPHICS native profile as a browser-perf proxy (memory `browser-perf-is-writebuffer-not-avm1-walks`).
  - WSL Chrome numbers. It renders with SwiftShader, so use Windows Chrome via interop (CLAUDE.md).

### 6. AVM2 performance (Flixel / FlashPunk titles)

- **State:**
  - All 5 AVM2 demos clear 30 fps in real-GPU Chromium (2026-11-28 scoreboard, `RWK_AB_STATUS.md` top section).
    - Mean frame, ours vs current Ruffle master: Seedling 12.9 vs 29.3 ms, RWK 14.1 vs 39.2, RWP 14.5 vs 30.0, RWF 15.8 vs 17.6, RWIC 11.2 vs 14.4.
    - Ours was faster in all 25 paired rounds.
    - RWK and RWP owe most of their margin to the fingerprint-gated native Flixel collision intrinsic.
    - Ruffle misses 30 fps only on RWK.
    - It does render RWF/RWIC. July's "renders nothing" was a localhost site-lock in our harness.
  - Later work: the Seedling level-load collide frame got 1.41x from inlining the IC slot hit (`2973513c4`, 2026-09-16), and `s += x` became amortised O(n) (`5367e2b33`, 2026-10-16).
- **Status:** DONE for the 30 fps objective. Further levers are PARKED.
- **Next step (optional):** `add` Number+int and `coerce` to a class are built (s33, `w1-avm2-ops`): Seedling 11.8 to 10.3 ms and Robot Wants Kitty 13.3 to 10.5 ms per frame on a real GPU. Compare→branch fusion is the highest-value item on the upstream-contribution list (`SWFRecompDocs/reference/performance-optimizations-vs-ruffle.md`). No sizes are given.
- **Ruled out:**
  - Nursery/bump allocator + generational GC: the ceiling is under 1.10x (memory `avm2-alloc-arc-ruled-out`, 2026-07-20).
  - Inline slots in one o1heap block: live heap grew 22% because of power-of-2 binning (`avm2-inline-slots-ruled-out-o1heap-binning`, 2026-07-19; the comment is on `avm2_object_alloc`).
  - Pooling FlxQuadTree/FlxList: only 9.21% of the quadtree's cost is allocation (`avm2-quadtree-is-71pct-pooling-dead`, 2026-07-20).
  - An AS3 rewrite of the quadtree: about 37 ms, which misses the bar. The native intrinsic was chosen (same note).
  - Non-this instance-slot GET specialization: gated out below noise (`seedling-instance-slot-lever-gated-out`, 2026-07-15).
  - Call devirtualization (Step 5): the gate closed the arc (`seedling-perf-compile-time-specialization`).
  - Per-title tuning or arena constants: disqualified by the "just works" objective ([`avm2-browser-footprint.md`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/avm2-browser-footprint.md) (history repo) §4).
  - Claiming any `[RC]` lever as an architectural advantage over Ruffle: Ruffle's `type_aware.rs` already does 30 of 36 (`performance-optimizations-vs-ruffle.md`, 2026-07-22).
  - The GC=0 native A/B recipe for wall-clock: runs end on arena exhaustion (memory `avm2-native-ab-recipe-gc0-invalid`).
  - The "11x Ruffle gap on RWK": it was measured on a title screen; the real gap was 1.30x before the intrinsic (`rwk-ruffle-gap-is-1_3x-not-11x`).

### 7. AVM2 browser memory (arena sizing + leaks)

- **State:**
  - A native `arrayToCSV` intrinsic killed the single-tick transient, and the arena went 1984 → 512 MB for AVM2 and 1024 → 256 MB for AVM1. That was implemented and browser-rig validated on 2026-07-21 ([`avm2-browser-footprint.md`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/avm2-browser-footprint.md) (history repo) head).
  - The Seedling wasm room-swap OOM is fixed (`c6be20a88` + `4c450f076`, 2026-10-03), and so is the ~78 KB/frame activation-vtable leak (`c1fa89bc2`, 2026-10-19).
- **Status:** DONE.
- **Next step:** None queued. One open flag: Snailiad's 603 MB live set exceeds the 512 MB arena, which blocks its browser demo (see §10).
- **Ruled out:**
  - A within-tick emergency collection: it breaks the between-tick quiescence invariant ([`avm2-browser-footprint.md`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/avm2-browser-footprint.md) (history repo) §4).
  - o1heap size-class / binning-slack changes (same doc, §3 lever 3 and §4).
  - Freeing closure chains without an ABA-proof id (memory `avm2-raw-heap-leak-hunting`).

### 8. Seedling (FlashPunk, the headline AVM2 title)

- **State:**
  - It plays in the browser (keyboard, real audio, render), beats current Ruffle at 12.9 vs 29.3 ms mean (2026-11-28 scoreboard), and its AP bridge (generic ExternalInterface subset + `__swfBridge` page) has been DONE since 2026-07-16.
  - The newest evidence is the browser SharedObject persistence host hook (`746c39489`, 2026-11-22).
  - Archipelago-CC is actively building on Seedling (its commits from 2026-11-14/15 include region-map hooks and the Seedling lab).
- **Status:** DONE (bring-up). It is maintained on demand for Archipelago-CC.
- **Next step:** Nothing is queued in this repo; the optional perf levers are in §6. UNCONFIRMED: whether Archipelago-CC has pending asks.
- **Ruled out:** Compiled-in AP hooks. The user ruled for the generic AVM2 EI subset instead (memory `seedling-ap-ei-ruling`, 2026-07-16).

### 9. Robot Wants series (RWK, Puppy, Fishy, IceCream; Flixel)

- **State:** All four are DONE, with live browser demos on docs2. RWK-1/2/3 run 2026-07-16..18, and the sequels came up on one runtime fix (LocalConnection) on 2026-07-18. The RWK Archipelago handoff page passes 13/13 livetests (2026-07-18). All titles are at 30 fps via the collision intrinsic (2026-07-20/21).
- **Status:** DONE.
- **Next step:** None recorded. The RWK kitty TAS WinState was "handed to RWK-4" (memory `avm2-rwk3-browser-demo`); whether RWK-4 ran is UNCONFIRMED.
- **Ruled out:** See §6. ~~`rwf_ruffle` / `rwic_ruffle` are dead arms~~. Withdrawn 2026-11-28: Ruffle plays both when the page is served as `www.maxgames.com` (`PB_SITE_HOST` in `pb_ruffle_win.py`); the blank stage was the games' localhost site-lock.

### 10. Other AVM2 bring-ups: Elephant Quest, Snailiad

- **Elephant Quest.**
  - **State:** EQ-0..EQ-4 are DONE (2026-07-22, `6fefd4552`). The goto catch-up walk gate made `init2()` complete (more than 1000 s → 6.2 s). Live scrolling gameplay runs past the point where Ruffle's watchdog freezes it, which makes EQ the first title we play that Ruffle cannot. Native text render (2026-07-22) closed gap #10. Nothing was found after 2026-07-22.
  - **Status:** PARKED.
  - **Next step:** EQ-5: menu render fidelity (MAD 37.1), the black level tile field (a render gap), and 3 non-fatal `#1009 "play"` errors ([`avm2-elephant-quest.md`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/avm2-elephant-quest.md) (history repo); no size given). The AVM2 vector track's next item is T7 masks/blends/filters (memory `avm2-vector-render-track`).
  - **Ruled out:** `getDefinitionByName` as the init2 hotspot (`f252807fb`, EQ-3). A pixel oracle past init2 is VOID because Ruffle ends up in a different game state (plan §4).
- **Snailiad.**
  - **State:** It reached native gameplay with zero code changes (2026-07-22). Its gameplay frame scored MAD 0.261 against Ruffle. It compiles and renders in the in-browser recompiler page after the TU-split mode (28.6 min, 2026-09-02).
  - **Status:** PARKED.
  - **Next step:** From [`avm2-snailiad.md`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/avm2-snailiad.md) (history repo) §7: a `regression/` getPixel/frame-hash gate for the boot chain; a graphics-mode spot check; a browser demo (blocked by the 603 MB live set vs the 512 MB arena); a tick-pacing check at `FlxG.framerate = 120`. No sizes. AP readiness was assessed as all-available (§8), and no apworld exists.
  - **Ruled out:** None recorded.

### 11. In-browser recompiler (`docs/recompiler/`)

- **State:**
  - Stage 1 (recompile to C + downloadable build bundle) and stage 2 (in-browser clang → WASM on a JSPI graphics host) shipped 2026-09-02. The AVM2 host variant and the try-helper, TU-split and dead-payload-skip emission modes followed, taking Seedling's in-page compile from 668.8 to 277.4 s.
  - Then came the walk API, Document-Isolation-Policy, the vendored SDK and a sha256-pinned clang (`048e9b604`, 2026-10-14).
  - The N closure fix was verified on the live page (2026-11-22).
- **Status:** DONE (maintained).
- **Next step:** Only the optional payload blob is left (about 1 day). Memory says its case is now weak: open it only if a title is actually blocked on memory or zip size (memory `avm2-in-browser-recompiler`). There is also an open lead: on the DYNAMIC_HOST path, a 1-frame root repeats its frame-1 trace every tick (memory `n-play-game-click`, 2026-11-22; UNCONFIRMED whether still open). Known limits: AVM1 try/catch (inline setjmp) is unsupported in the page, only one SWF runs per page load, and Chrome 137+ is required.
- **Ruled out:**
  - The PIC side module / MAIN_MODULE route: wasmer's slim clang 16 can't do it (`in-browser-recompiler-refresh-assessment.md` §7.1).
  - ASYNCIFY for the host: it corrupts state when the renderer sleeps mid-frame, so JSPI is required (§7.2).
  - Trace mode: removed in stage 1.
  - Tracking the generated bundle or wasm in git, or a submodule (user decision, 2026-09-02).

### 12. Archipelago (AP) integration

- **State:**
  - AVM1 `Rando` builtin: Phase 1 (native APCpp) and Phase 2 (WASM archipelago.js) are done and live-tested. Phase 3 slices 1 (pluggable transport + toy test) and 2a/2b (APQuest live, native + browser toy SWF) were done on 2026-05-31.
  - AVM2: the EI bridge (2026-07-16) and the RWK handoff (2026-07-18) are done. Seedling's leak fixes (2026-10) and the SharedObject hook (2026-11-22) serve the Archipelago targets.
- **Status:** ACTIVE in Archipelago-CC, which consumes the work (Seedling commits there on 2026-11-15). This repo's side is DONE / on demand.
- **Next step:** Phase 3 Slice 3 (the cross-repo SWF substrate via the existing `iframeAdapter` protocol) lives in Archipelago-CC (`archipelago-phase3-substrate-and-item-application.md` §8). Whether it is complete is UNCONFIRMED from this repo. A Snailiad apworld is possible: readiness is assessed, nothing is built.
- **Ruled out:**
  - The native toy-SWF live test: dropped by decision, because NO_GRAPHICS does no wall-clock pacing (phase-3 plan, Stage 2b).
  - Compiled-in AP hooks for AVM2 (§8).

### 13. Docs site / GitHub Pages (`docs/` public, `docs2/` local)

- **State:** Pages carries the demo gallery and the in-browser recompiler, and is deployed each session. The newest is the REAL deploy `51580933666` (2026-12-24). Pages builds link with `-Wl,--fatal-warnings`, and the runtime snapshot gained `avm1_filter_kernels.c` (`1994a761f`, 2026-11-24). `docs2/` is intentionally local-only, because it holds non-OSS games; since 2026-11-28 it is wholly gitignored, and its old tracked shell is in `SWFRecomp-CC-history:docs2/` (cleanup D1).
- **Status:** ACTIVE (routine maintenance).
- **Next step:** None beyond deploying after `docs/` or recompiler changes. Check that the Deploy step actually ran, because a green `dry_run` deploys nothing (memory `pages-dry-run-is-not-a-deploy`).
- **Ruled out:**
  - Publishing `docs2/` (copyrighted games; `docs-vs-docs2-hosting`).
  - Committing `SWFRecomp.wasm` or the bundle (CLAUDE.md; gitignored).

### 14. Upstream relationship

- **State:** The arrangement is a permanent friendly fork with knowledge exchange only, confirmed by LittleCube on 2026-07-04. The December 2026 review is done (`SWFRecompDocs/upstream-comparison/2026-12-upstream-review.md`): upstream master moved again in November and is building text fields, fonts and `TextFormat`. The warnings doc has new sections on text and scope (§13, §14), not sent yet.
- **Status:** PARKED.
- **Next step:** The maintainer decides whether to send LittleCube the review's defects (§2 there; 2.1, 2.2 and 2.4 are small fixes) and the new warnings sections. The two September issue candidates are settled: one was our misreading, the other changed.
- **Ruled out:** Code-level merges in either direction (`SWFRecompDocs/merge/upstream-relationship-2026-07.md`). Linking Ruffle's render crates (user decision, 2026-07-29, memory `ruffle-code-reuse-ruled-out`).

---

### Summary table

| track | status | last evidence | next step |
|---|---|---|---|
| N: play + Flash pixel parity | PARKED (stroke floor) | 2026-11-26 (`faeaaba4b`) | none funded; reopens on the AA criterion (register §1b) |
| N procgen substrate / portals / physics-js | **CANCELLED** (the maintainer, 2026-11-26) | 2026-06-30 | none |
| Other AVM1 games (DJ, Pacman, Tetris, Minesweeper) | PARKED | 2026-11-26 (`3fd694def` DJ freeze fixed) | DJ brown-platform break anim UNCONFIRMED |
| Browser/WASM parity ladder | ACTIVE (ladder, between sessions) | 2026-12-24 (`963ffaea2`) | `string_paths_other` resolver gates, then looping-sprite child unloads |
| AVM1 perf | PARKED | 2026-11-21 (`10b5dff69`) | string-ID interning (planned, not started) |
| AVM2 perf | DONE (30 fps met); levers PARKED | 2026-10-16 (`5367e2b33`) | optional: `add` Number+int, `coerce Entity` |
| AVM2 browser memory | DONE | 2026-10-19 (`c1fa89bc2`) | none (Snailiad 603 MB flag) |
| Seedling | DONE (maintained for AP) | 2026-11-22 (`746c39489`) | none queued; UNCONFIRMED AP-side asks |
| Robot Wants series | DONE | 2026-07-21 | UNCONFIRMED (RWK-4 TAS handoff) |
| Elephant Quest | PARKED | 2026-07-22 | EQ-5 render fidelity (black tile field, menu) |
| Snailiad | PARKED | 2026-09-02 | regression gate; browser demo needs arena fix |
| In-browser recompiler | DONE (maintained) | 2026-11-22 (live verify); code 2026-10-14 | none (payload blob weak); DYNAMIC_HOST repeat-trace lead UNCONFIRMED |
| Archipelago integration | ACTIVE in Archipelago-CC; this repo DONE / on demand | 2026-11-22 here; 2026-11-15 in Archipelago-CC | Slice 3 status UNCONFIRMED (Archipelago-CC) |
| Docs site / Pages | ACTIVE (maintenance) | 2026-12-24 (`51580933666`) | deploy after `docs/` changes |
| Upstream relationship | PARKED | 2026-12-29 (review) | maintainer: send the review's defects and warnings §13–§14? |
