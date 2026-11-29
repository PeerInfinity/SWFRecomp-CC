# AVM2 browser performance vs Ruffle: current status

How fast the five AVM2 demo titles (Seedling, and the Robot Wants Kitty / Puppy / Fishy / Ice Cream games) run in
SWFRecomp's WebAssembly build compared with Ruffle, measured on a real GPU through Windows Chrome/Chromium driven from
WSL (method: [`WINDOWS_PLAYWRIGHT_FROM_WSL.md`](WINDOWS_PLAYWRIGHT_FROM_WSL.md); drivers `pb_ours_win.py`,
`pb_ruffle_win.py`, `pb_analyze.py`). The latest scoreboard is first. The July 2026 optimisation arc that produced most
of these numbers is summarised at the end; its full A/B log is [`RWK_AB_LOG_2026-07.md`](RWK_AB_LOG_2026-07.md).
Seedling's own arc is [`SEEDLING_AB_STATUS.md`](SEEDLING_AB_STATUS.md).

## ★ SCOREBOARD 2026-11-28 — current SWFRecomp vs current Ruffle, 5 titles, real GPU

Measurement only; no runtime code changed. Same protocol as the 2026-07-20
scoreboard (§1 of the 2026-07-20b session in [`RWK_AB_LOG_2026-07.md`](RWK_AB_LOG_2026-07.md)): one rig, one afternoon, 5 strictly
interleaved rounds, every arm state-proven, drain-polled per-frame samples.
Raw data (per-arm JSON, `analysis.txt`, `rounds.log`, `round.sh`; no screenshots, SWFs or wasm):
[`SWFRecomp-CC-history:SWFRecompDocs/perf/scoreboard-2026-11-28/`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/perf/scoreboard-2026-11-28/README.md).
Only Seedling is public; the four Robot Wants games are commercial SWFs and are never published.

**Read this first.** The two engines are timed with **different instruments**: SWFRecomp with its own in-wasm frame
timer, `__swfPerf.cpu`; Ruffle with a profiling build (`CARGO_FEATURES=profiling`) carrying this project's
[`ruffle-perf-shim.patch`](ruffle-perf-shim.patch), which times Ruffle's tick + render. Both measure per-frame tick +
render time, but they are not the same code path, and the FPS columns differ further (see below). **Only the Seedling
result can be reproduced publicly**; the other four titles are commercial SWFs.

**Versions.**
- **SWFRecomp:** code at `d3b142927` (later commits up to `5581e84a9` touch only
  CI, docs and results). Recompiler rebuilt from that source, all five titles
  recompiled and wasm-built FRESH (`build_wasm_avm2.sh`, `FRESH=1`; RWF/RWIC with
  `SWF_URL=http://www.maxgames.com/test.swf`). The deployed docs2 wasm dated from
  2026-07-21, before four months of runtime changes.
- **Ruffle:** `ruffle-rs/ruffle` master `579a2cbbd` (2026-11-28 22:54 +0100),
  a fresh clone at `~/CC/ruffle-perf`, 26 commits past `nightly-2026-11-28`.
  Latest release: v0.8.0 (2026-11-19). The profiling web bundle was built with
  `CARGO_FEATURES=profiling` and wasm-bindgen 0.2.127 + wasm-opt.
- **`ruffle-perf-shim.patch` rebased (committed here).** The tick/render timing
  hunks applied unchanged, but the draw counter had to move:
  Ruffle now issues shape draws from `render/wgpu/src/surface/chunk.rs`
  (batched/instanced), not `surface/commands.rs`. **Draw counts are therefore
  not comparable with July's** (RWK gameplay reads ~56 now vs ~65 then, menus
  ~1 vs ~23). They are used here only as the in-frame state marker.

**Rig.**
- Windows 11 host, **Intel Core Ultra 7 366H, Intel Graphics (WebGPU adapter
  `intel / xe-3lpg`, driver 32.0.101.9028)**. Driven from WSL via `python.exe`
  + Playwright 1.61 with its bundled **Chromium 149.0.7827.55**, headed, WebGPU,
  on both engines.
- **This is different hardware from July's** (`intel / gen-9`), so no
  absolute from July carries over. The ratios below are this afternoon's only.

**Quiet machine.** Before every arm, `round.sh` logged WSL load and Windows total
CPU. Across all 50 arms: WSL 1-min load ≤ 1.31 (16 threads), Windows total CPU
6.9–28.9% (median 11.7%), mostly the user's own open browsers and Process
Explorer. **Two earlier attempts were discarded whole.** A game was running on
the Windows side (an `msedgewebview2` process at ~15% of the machine) and the
user closed it. One attempt also had the Seedling defect described below.
Their numbers agreed with the clean run to within ~1 ms anyway.

### The scoreboard

Frame time in ms (per SWF frame, tick + render). Ours is `__swfPerf.cpu`;
Ruffle's is the shim's tick + render. Five rounds pooled, ~30 s of state-proven
gameplay per arm per round. Paired ratio = Ruffle mean / ours mean in the same
round, so values above 1 mean ours is faster.

| title | ours mean | ours p50 | ours %>33 ms | Ruffle mean | Ruffle p50 | Ruffle %>33 ms | paired ratio (mean), 5 rounds | ours faster |
|---|---|---|---|---|---|---|---|---|
| Seedling | **12.9** | 12.3 | 0.4% | 29.3 | 29.0 | 7.0% | 2.22–2.36, median **2.24x** | 5/5 |
| RWK | **14.1** | 13.3 | 0.7% | 39.2 | 38.9 | 98.0% | 2.50–3.01, median **2.78x** | 5/5 |
| RWP | **14.5** | 14.1 | 0.6% | 30.0 | 29.7 | 10.6% | 2.02–2.10, median **2.07x** | 5/5 |
| RWF | **15.8** | 15.2 | 0.3% | 17.6 | 17.9 | 0.2% | 1.06–1.14, median **1.12x** | 5/5 |
| RWIC | **11.2** | 10.6 | 0.4% | 14.4 | 14.9 | 0.1% | 1.26–1.31, median **1.28x** | 5/5 |

The round-to-round spread is tight: ours' per-round means vary by at most 2.7 ms
(RWK) and Ruffle's by 2.1 ms (Seedling). Ours has zero frames over 250 ms in
any arm. Ruffle has exactly one per RWF/RWIC round, a deterministic ~530–630 ms
level-start hitch 27–30 frames into the window (+~0.4 ms on its mean, nothing on
p50). Ours pays its equivalent 1.3 s level-generation stall before the window
opens, because the driver waits for it.

**Frames per second actually produced in the window** (frames ÷ measured window
seconds, mean of rounds):
- **Ours:** Seedling 56.4, RWK 52.6, RWP 51.7, RWF 48.4, RWIC 62.6.
- **Ruffle:** Seedling 32.9, RWK 24.4, RWP 31.5, RWF 50.3, RWIC 57.8.

These are not the same quantity on the two sides. Ours runs the benchmark
**uncapped** (`perfbench=1` skips the pacing sleep), so its figure is
throughput. Ruffle is paced at the game's frame rate, so its figure is what a
player would see. The pacing ceilings differ by title:
- **RWF and RWIC run at ~60 fps** (Ruffle delivers 50–58). For them full speed
  is 16.7 ms, and the "30 fps = 33 ms" bar is generous. Ours is under 16.7 on
  both. Ruffle is under it on RWIC and just over it on RWF (17.6 ms mean, ~50
  fps delivered).
- **RWK, RWP and Seedling are ~30 fps titles.** Ruffle delivers 24–33 fps on
  them, that is, at or below full speed.

**Verdict.**
- **Every title clears 30 fps on our side**, with ≤0.7% of frames over 33 ms.
- **Ruffle now clears it on RWF and RWIC** (≤0.2% over) and is borderline on
  Seedling (7.0% over) and RWP (10.6%). **RWK is the one title Ruffle cannot
  hold at 30 fps** (98% of frames over 33 ms, ~24 fps delivered).
- **Ours is faster on all five titles, in all 25 paired rounds.**

**Where the margin comes from, honestly.** On RWK and RWP, nearly all of the
~2–2.8x is the **native Flixel collision intrinsic** (lever 7, 2026-07-20c). It
is a fingerprint-gated substitution: a C implementation replaces the game's own
`FlxQuadTree`/`FlxList` AS3, which Ruffle still interprets. July's same-session
A/B measured RWK at 60.8 ms with the game's own quadtree vs 21.6 with the
intrinsic. That is a library-substitution win, not a general compiled-AS3 win.
- **Seedling (no intrinsic) is the cleanest compiled-vs-interpreted read:
  2.24x.**
- **RWF/RWIC are 1.12x / 1.28x** (they run the 2.35 intrinsic too). There the
  quadtree is a smaller share of the frame, and Ruffle is already fast.

### Corrections to the 2026-07-20 scoreboard (it stays, unedited, in `RWK_AB_LOG_2026-07.md`)

1. **"Ruffle renders nothing on RWF/RWIC" was our harness, not Ruffle.** Both
   games site-lock on `LocalConnection.domain` and blank the stage when it is
   `"localhost"`. Our builds have always been compiled with
   `SWF_URL=http://www.maxgames.com/test.swf` to pass that check. Ruffle derives
   the domain from the hosting page (`web/src/lib.rs::load_data`) and was served
   from `localhost`. Serving the same page as `www.maxgames.com` makes current
   Ruffle render and play both titles:
   - Chromium `--host-resolver-rules` maps the name to the local server, and
     `--unsafely-treat-insecure-origin-as-secure` keeps WebGPU.
   - This is `PB_SITE_HOST` in `pb_ruffle_win.py`.

   This run did not test July's Ruffle build under the spoof, so whether July's
   Ruffle would also have rendered is unverified. The claim "we run two titles
   Ruffle cannot" is **withdrawn**; it was never shown.
2. **Ruffle's shim samples every requestAnimationFrame callback, ours samples
   every SWF frame.** When Ruffle keeps up with the game, the RAF callbacks
   between frames run no frame (~0 ms, 0 draws). Counted as frames, they would
   halve Ruffle's mean and p50. `pb_analyze.py` now keeps only the callbacks
   that rendered. A small bias against Ruffle remains: when it falls behind it
   can run up to `clamp(frame_time / avg_cost, 1, 5)` frames in one callback,
   but over budget that is exactly 1. July's numbers are unaffected: Ruffle was
   over budget on every title it rendered, losing 0–6 of ~800 samples per arm.
3. **RWF/RWIC now click "New Game" directly on both engines.** July's six-spot
   sweep opened the Awards screen and reached a level only by accident, ~45 s
   later (the "two cheap intermediate states").
4. **The README's "on RWK and RWP Ruffle was slightly ahead" predates the
   intrinsic.** It quotes the July log's 07-20 §1 (61.1/47.5 ms ours), which was
   measured hours before lever 7 landed. Ruffle was never re-measured against
   the intrinsic until today.

**Driver changes (committed).**
- `pb_ruffle_win.py`:
  - `PB_SITE_HOST`.
  - A wait-for-draws-rise after the clicks, like ours' `WAIT_RISE`, because
    RWF/RWIC dip on the click and rise ~14 s later.
  - A 6th argument `0` for no-transition titles. Without it, Seedling idled
    90 s before its window and was measured ~80 s later in game time than ours,
    at night, a different workload. That run was discarded.
- Both drivers: `play_wall_s`.
- `pb_analyze.py`: directory argument, rendered-callbacks-only for Ruffle,
  delivered fps and per-round paired ratios.
- The round script is `/mnt/c/playwright/pb_2026-11-28/round.sh`.

## The July 2026 arc, in one table

Each row is a session section of [`RWK_AB_LOG_2026-07.md`](RWK_AB_LOG_2026-07.md) (newest first there), with its full
method and A/B numbers. Absolute numbers there come from July's rig and do not compare with the scoreboard above.

| log section | what it did |
|---|---|
| Lever 1 (findpropstrict scope-hit inline cache, `8caf10e4e`) | Inline cache for scope-chain property lookups; rig gameplay 1.33x. |
| Headline — lever 2 | Compile-time resolution of `findpropstrict; getproperty` on `this`. |
| Headline — levers 3+4 | Own-class static reads baked at compile time; specialised slot stores. |
| Headline — GC tier 2 | Collector per-object cost: mark bitmap, epochs, lazy sweep. |
| Headline — lever 5 (`a35afa7b8`) | Typed-value emission: compare-and-branch fusion, inline fast paths. |
| Headline — lever 6 (`93299b884`) | Allocation/constructor cost: slot-default template; inline slots tried and ruled out. |
| ⚠ Native measurement recipe — CORRECTED 2026-07-19 | Why the levers 1–5 native wall-clock recipe was invalid. Read before any native A/B. |
| ⛔ VERDICT 2026-07-20 | The "11x Ruffle gap" was a title-screen measurement; the real same-rig gap was 1.3x. |
| ★ SESSION 2026-07-20b | Five-title scoreboard and the quadtree gate (the quadtree was ~71% of RWK's frame). |
| ★ SESSION 2026-07-20c (lever 7, `2dc6e4fac`) | Native, fingerprint-gated Flixel collision intrinsic; RWK 60.8 → 21.6 ms. |
| ★ SESSION 2026-07-20d (`189285168`) | The same intrinsic extended to the Flixel 2.35 titles (RWF, RWIC), with its bytecode verification table. |
