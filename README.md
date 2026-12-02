# SWFRecomp-CC

SWFRecomp-CC is a **static recompiler for Flash**. It translates the bytecode in a SWF file (AVM1 / ActionScript 1–2
and AVM2 / ActionScript 3) into C ahead of time. The generated C is compiled together with a runtime library, either
into a native executable or with Emscripten into WebAssembly that runs in the browser on WebGPU. There is no
interpreter at run time: each ActionScript method becomes a C function.

The idea comes from [N64Recomp](https://github.com/N64Recomp/N64Recomp) by Wiseguy, by way of LittleCube's
[SWFRecomp](https://github.com/SWFRecomp/SWFRecomp), which this project forked in October 2025 (see
[Relationships](#relationships) below).

**AI disclosure.** Almost all of the code and documentation here was written by [Claude Code](https://claude.com/claude-code)
sessions directed by the maintainer, who has reviewed very little of it by hand. Most testing is automated; manual
testing has been mostly on one game, Seedling. Details: [How this project is developed](#how-this-project-is-developed).

**New here?** [`GETTING_STARTED.md`](GETTING_STARTED.md) builds the recompiler and runtime and runs one Ruffle test,
in about five minutes on a stock Ubuntu 24.04 machine.

## The goal: match Flash Player 32

The target is the behaviour of **Adobe Flash Player 32**, the last release, for both trace output and rendered pixels.

- **The instrument is Ruffle's test corpus.** [Ruffle](https://github.com/ruffle-rs/ruffle)'s `tests/tests/swfs/`
  tree (its own tests plus the ones it imported from Gnash, Shumway and Adobe's Tamarin/avmplus) is mirrored by
  `ruffle-tests/download_tests.sh` and run on every CI run. It is the broadest public description of Flash behaviour.
- **The oracle is a real Flash Player 32.** The debug projectors (Linux and Windows) are scripted locally by
  [`tools/flash-oracle/`](tools/flash-oracle/README.md). Where a Ruffle golden disagrees with what FP32 actually does,
  the FP32 capture wins: the corrected golden is stored in [`ruffle-tests/flash_fixes/`](ruffle-tests/flash_fixes/README.md)
  and re-applied after every download, and the difference is written up in
  [`RUFFLE_VS_FLASH_DIFFERENCES.md`](ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md). Each such golden has a
  ready-to-file report in [`ruffle-tests/upstream-reports/`](ruffle-tests/upstream-reports/README.md).
  The Flash binaries themselves are never committed or uploaded anywhere.
- **Speed in the browser is a secondary aim. On one machine, five AVM2 games ran 1.1–2.8x faster than in Ruffle.** The
  two engines were timed with different instruments: ours with its own in-wasm frame timer (`__swfPerf.cpu`), Ruffle
  with a profiling build carrying this project's timing patch
  ([`ruffle-perf-shim.patch`](tools/divergence/perf/ruffle-perf-shim.patch)), both as tick + render time per frame.
  Only the Seedling result can be reproduced by anyone else: the four Robot Wants games are commercial SWFs that are
  never published. Recompiled code skips the
  interpreter's per-instruction dispatch, but almost every optimization in the runtime is one Ruffle's own AVM2
  optimizer already performs (30 of 36 catalogued:
  [`performance-optimizations-vs-ruffle.md`](SWFRecompDocs/reference/performance-optimizations-vs-ruffle.md)). On one
  real-GPU rig (Windows Chromium, 2026-11-28, current Ruffle master, five interleaved rounds;
  [`RWK_AB_STATUS.md`](tools/divergence/perf/RWK_AB_STATUS.md), "SCOREBOARD 2026-11-28"), Seedling's mean frame
  took 12.9 ms against Ruffle's 29.3 ms (2.2x). On Robot Wants Kitty and Puppy the gap is 2.1–2.8x, but most of it
  comes from a fingerprint-gated native replacement of the Flixel collision quadtree, not from compiling the game's
  own code. On Robot Wants Fishy and Ice Cream, where Ruffle already runs near full speed, it is 1.1–1.3x. All five
  titles clear 30 fps here. Ruffle misses it only on Robot Wants Kitty. These are one machine's numbers. An earlier
  "11x slower than Ruffle" figure was measured on a title screen and is retracted. Raw data for all five (no game
  art, SWFs or builds):
  [`scoreboard-2026-11-28`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/perf/scoreboard-2026-11-28/README.md)
  in the history repo.

## Headline results

**The live numbers are in
[`ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md`](ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md)**, which CI
regenerates on every run. The figures below are copied from it (last checked 2026-12-02) and are not updated after
every run; [`check_readme_figures.py`](SWFRecompDocs/scripts/check_readme_figures.py) fails when they disagree with it
(exact row counts, shares within one point).

<!-- readme-figures: checked by SWFRecompDocs/scripts/check_readme_figures.py; keep the bold numbers' wording -->
**Ruffle's corpus** (every upstream suite, `from_shumway/avm1` counted inside `from_shumway`): **4,734 graded trace
rows**. This project's own `regression` suite adds **349** rows, so the results table totals **5,083** rows.
A row is a test, or one
per-version variant of a test: a test whose `[subtests]` differ only by player version or `allow_networking` is graded
once per variant, as `<test>` (the highest version) plus one `<test>__<variant>` row for each other variant
([`variant-grading.md`](SWFRecompDocs/plans/variant-grading.md)). That is why the totals count rows, not tests.

| Upstream corpus (4,734 rows) | Share |
|---|---:|
| Pass: the trace matches the golden exactly (rule below) | about 93% |
| `ruffle_matched`: every remaining diff is one Ruffle also has | about 4% |
| Failing | about 2% |
<!-- /readme-figures -->

"Matches exactly" means line-for-line string equality after `verify_output.py` drops lines that match the runtime's
own banner patterns (`BOILERPLATE_PATTERNS`, such as `[Frame N]`), trims blank lines at the start and end, and
normalizes line endings. Tests whose `test.toml` has an `[approximations]` section (a few dozen Ruffle tests) compare
numbers within that section's epsilon and `number_patterns`, as Ruffle's own runner does.

**This project's own [`regression`](ruffle-tests/tests/swfs/regression/README.md) suite**, kept apart because we
wrote it: 348 of its 349 rows pass.

- `ruffle_matched` is **not** a Flash pass. Most of those rows have Flash-captured goldens and are real gaps.
- Rendered-pixel comparisons (a separate `images=true` run, 2026-11-27): about 80% of ~700 comparisons pass. Many
  of the reference PNGs are Ruffle's own renders, not Flash captures.
- The current state of every track, with what is still worth doing:
  [`SWFRecompDocs/plans/PROJECT_STATE.md`](SWFRecompDocs/plans/PROJECT_STATE.md). Work ruled not worth doing, each
  with its reopen criterion: [`NO_GO_REGISTER.md`](SWFRecompDocs/plans/NO_GO_REGISTER.md).

**Versus Ruffle and Flash Player 32, per test:**
[`ruffle-tests/results/RUFFLE_COMPARISON.md`](ruffle-tests/results/RUFFLE_COMPARISON.md), also regenerated by CI on
every run. For each test it gives our verdict, Ruffle's own `test.toml` state (`known_failure`, `ignore`) and, where a
capture exists, whether the golden is what FP32 prints, with per-suite counts: both pass, we pass where Ruffle is a
known failure, Ruffle passes where we fail, and so on.

## Known limitations

- **Every SWF is recompiled ahead of time.** A movie that `loadMovie`, `MovieClipLoader` or `Loader` fetches must have
  been recompiled into the same build. A SWF that wasn't can't be loaded at run time, so this is not a general Flash
  player for arbitrary content ([ARCHITECTURE §1](SWFRecompDocs/ARCHITECTURE.md#1-the-pipeline)).
- **WebGPU is required** in the browser (current Chrome or Edge). There is no WebGL or canvas fallback.
- **The in-page compile** in the in-browser recompiler needs **Chrome or Chromium 137+**, because the runtime uses
  JSPI (`WebAssembly.Suspending`), which only Chromium ships, and cross-origin isolation. Its first compile downloads
  a **110.7 MB** clang package, which the browser then caches. Recompiling to C and downloading the C with a build
  script work without it. Details:
  [swfrecomp-browser's requirements](https://github.com/PeerInfinity/swfrecomp-browser#requirements).
- **Flixel fast paths.** The runtime replaces a few hot classes of the Flixel game library (`FlxQuadTree`, `FlxList`,
  one `FlxTilemap` method) with C. It does this only when the class bytecode matches a fingerprint exactly
  (`avm2_flixel.c`, [ARCHITECTURE §3](SWFRecompDocs/ARCHITECTURE.md#3-the-runtime-swfmodernruntime-c)). Ruffle has no counterpart. So frame-time
  comparisons with Ruffle on Flixel games (Robot Wants Kitty, for example) are not like for like: run with
  `AVM2_NO_INTRINSICS=1` to measure the game's own compiled code. Test-corpus results don't depend on it.

## Live demos

Served from `docs/` at [peerinfinity.github.io/SWFRecomp-CC](https://peerinfinity.github.io/SWFRecomp-CC/). They
need a browser with WebGPU (current Chrome or Edge).

| Page | What it is |
|---|---|
| [Legacy demo gallery](https://peerinfinity.github.io/SWFRecomp-CC/#legacy) | Small recompiled SWFs from the project's early hand-written test suite (`SWFRecomp/tests/`), running as WebAssembly beside Ruffle. Frozen at their last build and not graded against Flash Player 32 |
| [In-browser recompiler](https://peerinfinity.github.io/SWFRecomp-CC/recompiler/) | Drop in a `.swf`; the recompiler (itself compiled to WebAssembly) turns it into C in the page. Download the C with a build script, or compile and run it there with no toolchain installed |
| [Seedling](https://peerinfinity.github.io/seedling-wasm/seedling_original/game.html) | A complete AS3 Flash game ([Seedling](https://github.com/ConnorUllmann/Seedling)), recompiled. Builds and notes: [seedling-wasm](https://github.com/PeerInfinity/seedling-wasm) |

The in-browser recompiler is also released as a standalone page in
[swfrecomp-browser](https://github.com/PeerInfinity/swfrecomp-browser). Both sibling repos are consumed as submodules
by [Archipelago-CC](https://github.com/PeerInfinity/Archipelago-CC), the maintainer's separate web toolkit for the
[Archipelago](https://archipelago.gg/) multiworld randomizer, which plays recompiled games such as Seedling in the
browser as procedurally generated worlds.

## Code map

| Path | What is there |
|---|---|
| [`SWFRecomp/`](SWFRecomp/README.md) | **The recompiler** (C++). `src/swf.cpp` and `src/tag.cpp` parse the SWF; `src/action/action.cpp` translates AVM1 bytecode to C; `src/abc/` parses, verifies and emits AVM2 (ABC) code; shapes and glyphs are tessellated at recompile time. `scripts/` builds native and WASM targets. |
| [`SWFModernRuntime/`](SWFModernRuntime/README.md) | **The runtime** (C) the generated code links against. `src/actionmodern/` is the AVM1 VM (`action.c` is the core); `src/avm2/` is the AVM2 VM and the flash.* class library; `src/libswf/` is the player loop, display list and tags (`swf.c` with rendering, `swf_core.c` headless); `src/rendering/render_webgpu.c` is the WebGPU renderer (native through Dawn, browser through Emscripten); `src/audio/`. |
| [`ruffle-tests/`](ruffle-tests/README.md) | **The test harness.** `verify_output.py` recompiles, compiles and runs one test and compares it with its golden. `download_tests.sh` fetches the upstream corpus (not stored here). `tests/swfs/regression/` is this project's own fixture suite (tracked). `results/` has the cross-suite tables. |
| [`SWFRecompDocs/`](SWFRecompDocs/README.md) | Docs: [`ARCHITECTURE.md`](SWFRecompDocs/ARCHITECTURE.md) (how it works, and how it differs from Ruffle), `plans/PROJECT_STATE.md` (current state), guides, specs, reference notes. |
| `tools/` | Flash oracle, divergence harnesses (where our run first differs from Ruffle or Flash), browser drivers, SWF analysis, perf rigs. |
| `scripts/` | CI result processing, environment setup, the Dawn build. |
| `docs/` | The GitHub Pages site above (`docs/recompiler/` is the in-browser recompiler). |
| `demos/` | ActionScript sources for some of the demo pages. |
| `.github/workflows/` | CI. `ruffle-tests.yml` runs the corpus (manual dispatch, sharded); `deploy-pages.yml` builds and deploys the site. |

The pipeline in one line: `test.swf` → `SWFRecomp` → `RecompiledScripts/*.c` + `RecompiledTags/*.c` (+
`RecompiledABC/` for AVM2) → `gcc` or `emcc` with `SWFModernRuntime/` → a native binary or a `.wasm` page.
The full walk-through, written for Ruffle developers, is
[`SWFRecompDocs/ARCHITECTURE.md`](SWFRecompDocs/ARCHITECTURE.md).

## Relationships

### Ruffle

[Ruffle](https://ruffle.rs/) is the Flash emulator that actually preserves Flash content today, and this project
leans on it heavily. Its test suite, and the work behind it (including what it imported from Gnash, Shumway and
Tamarin), is how we measure ourselves, and Ruffle's source is our first reference for how a Flash API behaves. The
architecture is different (ahead-of-time C emission plus a C runtime, where Ruffle is an interpreter in Rust;
[ARCHITECTURE §5](SWFRecompDocs/ARCHITECTURE.md#5-main-differences-from-ruffles-design) compares them), but
many behaviours were ported from Ruffle's Rust to C: number formatting, array sorting, ByteArray, BitmapData, timers
and more: 165 functions, tables and shaders in 63 files. Each one names its Ruffle source file in a comment, and they
are all listed in [`SWFModernRuntime/third_party/ruffle/README.md`](SWFModernRuntime/third_party/ruffle/README.md).
That code is used under Ruffle's MIT licence ([`LICENSE-MIT.txt`](SWFModernRuntime/third_party/ruffle/LICENSE-MIT.txt),
listed in [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md)).

Where our results and Ruffle's disagree, we check against real Flash Player 32. When FP32 shows that one of Ruffle's
goldens is wrong, that is recorded in
[`RUFFLE_VS_FLASH_DIFFERENCES.md`](ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md) with the
evidence, and the corrected golden lives in [`ruffle-tests/flash_fixes/`](ruffle-tests/flash_fixes/README.md). Both are
public, for anyone who wants to check them, Ruffle's developers included. The
[upstream reports index](ruffle-tests/upstream-reports/README.md) has one self-contained report per disproved golden
(test, Ruffle's golden, the FP32 capture, the diff and the capture method). None has been filed upstream yet: the
reports are ready to file, and are held for the maintainer to file in person rather than having an automated session
open issues on Ruffle's tracker.

### Upstream SWFRecomp

SWFRecomp-CC forked from LittleCube's [SWFRecomp](https://github.com/SWFRecomp/SWFRecomp) and
[SWFModernRuntime](https://github.com/SWFRecomp/SWFModernRuntime) in October 2025. Since July 2026 the two are a
**permanent friendly fork**: they share the idea and exchange knowledge, but not code, because the architectures have
diverged too far to merge either way. Upstream is the architecture project (thread-safe context, concurrent GC,
string-ID properties, an AS2 prelude standard library, SDL3). This repository is the behavioural-parity project (the
full test corpus, AVM1 and AVM2, native and browser builds, playable games). Decision record:
[`SWFRecompDocs/merge/upstream-relationship-2026-07.md`](SWFRecompDocs/merge/upstream-relationship-2026-07.md); what each
side does better: [`SWFRecompDocs/upstream-comparison/`](SWFRecompDocs/upstream-comparison/). Behavioural findings
about upstream's code are reported as issues there.

The older forks [PeerInfinity/SWFRecomp](https://github.com/PeerInfinity/SWFRecomp) and
[PeerInfinity/SWFModernRuntime](https://github.com/PeerInfinity/SWFModernRuntime) carried the 2025 work before the
repositories were combined here; they are not used any more.

## How this project is developed

SWFRecomp-CC is developed with [Claude Code](https://claude.com/claude-code) sessions, directed by the maintainer.
The sessions write almost all of the code, tests and documentation, and make the commits; the maintainer is the commit
author and takes responsibility for them.

**What has been reviewed and tested, plainly:**
- **Manual review is light.** The maintainer sets goals, makes the rulings recorded in the plans, and reads reports,
  but has read very little of the code line by line. Treat any file here as unreviewed by a person unless a doc says
  otherwise.
- **Most testing is automated.** The main check is the mirrored Ruffle test corpus (about 5,000 rows, see
  [Headline results](#headline-results)), graded in CI against Ruffle's expected output, with corrections from real Flash Player 32
  captures, plus this project's own regression suite. Those tests are also the target the sessions worked towards,
  so a high pass rate says less about Flash content outside the corpus.
- **Manual testing has been mostly on one game, Seedling**. The other demos have had far less
  hands-on play.

The sessions are why the root has a [`CLAUDE.md`](CLAUDE.md) and a `.claude/` directory: `CLAUDE.md` is the agent manual
(workflow rules, test commands, architecture traps). It is written for the agents, so much of it is session
workflow rather than project documentation; this README, [`GETTING_STARTED.md`](GETTING_STARTED.md) and
[`ARCHITECTURE.md`](SWFRecompDocs/ARCHITECTURE.md) are the docs for people, and [`CONTRIBUTING.md`](CONTRIBUTING.md)
is for contributors. The shorthand that plans, commit messages
and session notes use (fan-out, rm, session numbers, "the maintainer's ruling") is decoded in
[`SWFRecompDocs/GLOSSARY.md`](SWFRecompDocs/GLOSSARY.md). The
session-by-session record (about 30 sessions of AI-agent working notes: fan-out reports, session briefs, dated
status logs) lives in a separate public repository,
[SWFRecomp-CC-history](https://github.com/PeerInfinity/SWFRecomp-CC-history), at the same relative paths; citations in
this repo written as `SWFRecomp-CC-history:<path>` point there.

## Licence

MIT, see [`LICENSE`](LICENSE). Vendored third-party code keeps its own licence:
[`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md). The mirrored test corpus is not stored in this repository.
