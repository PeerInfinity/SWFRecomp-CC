# Getting started

This page takes a fresh machine to one passing AVM1 test and one passing AVM2 test from Ruffle's test suite, in
about five minutes. See the end of this page for when it was last checked end to end on a fresh clone.

Everything here is for **Linux x86_64**; the commands are for **Ubuntu 24.04**, which is what CI runs. Other
distributions work if they have the same tools. On Windows, use WSL2. If you are root without `sudo` (a container,
for example), drop `sudo` from every command.

## 1. Prerequisites

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake git ca-certificates python3 zlib1g-dev ccache
```

- `gcc`/`g++` 13 or newer, CMake 3.28 or newer, Python 3.10 or newer. The test harness uses only the Python standard
  library. `zlib1g-dev` is needed because the runtime links the system zlib (the recompiler bundles its own).
- `ccache` is optional, but it makes the second and later test runs much faster: every test compiles the runtime
  sources, and ccache caches them.
- Disk: about 350 MB for this page (a shallow clone, the build, and the avm1 + avm2 tests), plus about 1 GB of apt
  packages on a bare system; a few GB more if you download every suite and run many tests.

## 2. Clone

```bash
git clone --depth 1 https://github.com/PeerInfinity/SWFRecomp-CC.git
cd SWFRecomp-CC
```

`--depth 1` skips the history, which is several hundred MB. Drop it if you want `git log`.

All commands below are run from the repository root.

## 3. Build the recompiler

```bash
cmake -S SWFRecomp -B SWFRecomp/build -DCMAKE_BUILD_TYPE=Release
cmake --build SWFRecomp/build -j"$(nproc)"
```

This produces `SWFRecomp/build/SWFRecomp`, which turns a `.swf` into C. It takes under a minute on 4 cores, and should
build with no warnings on GCC 13. Rebuild it after pulling changes to `SWFRecomp/`.

**The runtime is not built separately.** `SWFModernRuntime/` is compiled together with each test's generated C by the
test harness (section 5), so there is nothing to build for it now.

## 4. Download the tests

The upstream tests are not stored in this repository. This script fetches them from
[ruffle-rs/ruffle](https://github.com/ruffle-rs/ruffle) (`tests/tests/swfs/`) with a sparse, blob-less git checkout,
installs them under `ruffle-tests/tests/swfs/<suite>/`, and then applies this project's Flash-verified golden
corrections (`ruffle-tests/flash_fixes/`):

```bash
bash ruffle-tests/download_tests.sh avm1 avm2
```

With no arguments it fetches only `avm1`. The other suites are `from_avmplus`, `from_gnash`, `from_shumway`, `visual`,
`timeline`, `text`, `swf`, `import_assets`, `audio`, `fonts`, `mixed_avm` and `stage3d`. Re-running it refreshes the
tests from Ruffle's current `master`. This project's own suite, `ruffle-tests/tests/swfs/regression/`, is part of the
repository and needs no download.

It prints a line like `avm1: found 766 directories` and then `Installed 792 tests`: the second number is larger
because some test directories hold nested tests. It then prints one `flash-fix APPLIED` line per corrected golden;
those are expected, not errors. The last line is `Done! Total: N tests installed.` It takes about a minute.

## 5. Run one test

`verify_output.py` recompiles the test's `test.swf`, compiles the generated C with the runtime, runs the binary, and
compares its trace output line by line with the test's `output.txt`.

**An AVM1 test** (the default suite is `avm1`):

```bash
python3 ruffle-tests/verify_output.py --test=add --diff --verbose
```

**An AVM2 test** (name the suite directory with `--tests-dir`):

```bash
python3 ruffle-tests/verify_output.py --tests-dir=ruffle-tests/tests/swfs/avm2 --test=hello_world --diff --verbose
```

Each should print (the bracket holds the recompile, compile and run times):

```
[1/1] add... PASS [r=0.01s c=44.89s x=0.01s]

============================================================
Total tests:     1
Pass:            1 (100.0%)
Fail:            0

Failure breakdown:
```

The empty `Failure breakdown:` is normal for a passing run.

The first AVM1 test takes about 40 seconds on 4 cores and the first AVM2 test about a minute, because the runtime
sources are compiled for the first time (AVM2 compiles a different set). With ccache, repeat runs of a test take
about a second.

- Any test directory works the same way: `--tests-dir=ruffle-tests/tests/swfs/<suite>` plus `--test=<directory name>`.
  Nested suites are directories too, for example `--tests-dir=ruffle-tests/tests/swfs/from_gnash/actionscript.all`.
- `--diff` prints expected vs actual lines when they differ, and `--verbose` prints each test's status and phase
  timings as it runs. The generated C stays in the test directory (`RecompiledScripts/`, `RecompiledTags/`, and `RecompiledABC/` for AVM2), so you can read what the recompiler made.
- **Run single tests only.** The full corpus is more than 4,900 tests and takes hours on one machine; CI runs it
  sharded (see section 7).

These runs use the default **no-graphics** build: the headless player loop (`SWFModernRuntime/src/libswf/swf_core.c`)
with no renderer. That is enough for trace output.

## 6. Optional: graphics mode

`--mode=graphics` builds the production player loop (`swf.c`) with the WebGPU renderer, rendering offscreen through
[Dawn](https://dawn.googlesource.com/dawn) on a software Vulkan driver, so no GPU is needed. This is the mode CI grades
in. Trace results are the same as no-graphics apart from a few audio rows.

1. Install software Vulkan and the optional codec libraries:

   ```bash
   sudo apt-get install -y curl pkg-config mesa-vulkan-drivers libvulkan1 libavcodec-dev libavutil-dev libswscale-dev libjxr-dev liblzma-dev
   ```

   `curl` is for the Dawn download below. The codec libraries are optional; without them, the few tests that decode AAC audio or JPEG-XR images fail.

2. Get a Dawn build. The harness looks for it in `dawn-install/` **next to** the repository (`../dawn-install`), or
   wherever the `DAWN_INSTALL` environment variable points. (The tarball's own `MANIFEST.txt` suggests `~/CC`; that
   matches only if you cloned into `~/CC`, so follow the command here or set `DAWN_INSTALL`.) Either:
   - download the prebuilt one that CI uses (Ubuntu 24.04 x86_64, 29 MB, built from the commit pinned in
     `scripts/build_dawn.sh`):

     ```bash
     curl -fL -o /tmp/dawn.tgz https://github.com/PeerInfinity/dawn-prebuilt/releases/download/dawn-620a520f/dawn-prebuilt-620a520f-ubuntu24.04-x64.tar.gz
     echo "6a9f926ceb60b832598cd5f759a244897227cf5d4ebd26677152534879636a7e  /tmp/dawn.tgz" | sha256sum -c
     tar xzf /tmp/dawn.tgz -C ..      # creates ../dawn-install
     ```

   - or build it from source (about 30 minutes; needs `ninja-build`):

     ```bash
     bash scripts/build_dawn.sh ../dawn-install
     ```

3. Run a test in graphics mode:

   ```bash
   python3 ruffle-tests/verify_output.py --test=add --mode=graphics --diff --verbose
   python3 ruffle-tests/verify_output.py --tests-dir=ruffle-tests/tests/swfs/avm2 --test=hello_world --mode=graphics --diff --verbose
   ```

   The first graphics run compiles the renderer too, about 50 seconds.

To compare rendered frames with the tests' expected PNGs as well, install Pillow (`sudo apt-get install -y
python3-pil`; plain `pip install` is refused by Ubuntu's system Python) and add `--images` on a test that has an
`output.expected.png` (`add` and `hello_world` have none). Image comparisons are reported separately and never decide
a test's pass or fail. More detail:
[`HEADLESS_SETUP.md`](ruffle-tests/tests/swfs/_investigation/HEADLESS_SETUP.md).

## 7. Where the results and CI are

- **Result tables:** [`ruffle-tests/results/`](ruffle-tests/results/README.md). `RUFFLE_RESULTS_GRAPHICS.md` is the
  per-suite summary from the most recent graphics-mode CI run. Per-test detail (status, timings, diffs) is in each
  suite's `ruffle-tests/tests/swfs/<suite>/_results/` (for `from_gnash`, in each sub-suite's `_results/`).
- **Project state:** [`SWFRecompDocs/plans/PROJECT_STATE.md`](SWFRecompDocs/plans/PROJECT_STATE.md), with the dated
  headline numbers and what is still worth doing.
- **CI:** [`.github/workflows/ruffle-tests.yml`](.github/workflows/ruffle-tests.yml) ("Ruffle Tests"). It is dispatched
  by hand, downloads the corpus, shards it across runners, and publishes the results to the `ruffle-test-results`
  branch, which is merged into `master`. Inputs: `mode` (`graphics` / `no-graphics`), `categories` (`all` = avm1, avm2,
  from_gnash, from_shumway and regression; `full` adds from_avmplus and the nine small suites), `images`, and
  `single_test`.
- **Known and accepted differences:** `ruffle-tests/ignored_tests.txt`, and the documents in
  [`ruffle-tests/policy/`](ruffle-tests/policy/) (`ACCEPTED_DIFFS.md`, `RUFFLE_VS_FLASH_DIFFERENCES.md`,
  `RUFFLE_COMPAT_TWEAKS.md`, `FLASH_BUGS_REPLICATED.md`).

## Going further

- Building a SWF for the browser (WebAssembly) needs Emscripten: `scripts/setup_build_env.sh` installs it, and
  `SWFRecomp/scripts/` has the build scripts. Guide: [`SWFRecompDocs/guides/`](SWFRecompDocs/guides/).
- How the recompiler, runtime and test harness work, and how they differ from Ruffle:
  [`SWFRecompDocs/ARCHITECTURE.md`](SWFRecompDocs/ARCHITECTURE.md). The current state of every track:
  [`SWFRecompDocs/plans/PROJECT_STATE.md`](SWFRecompDocs/plans/PROJECT_STATE.md).

## Paths outside this repo

Tracked files name paths inside the repository relative to its root, and never an absolute home path. Paths
outside it use one of these placeholders; scripts read the environment variable where there is one and fall back to
the default.

| Placeholder | Default | What it is |
|---|---|---|
| `$DAWN_INSTALL` | `../dawn-install` (next to the repo); some docs write `~/CC/dawn-install` | Dawn build for graphics mode (§6) |
| `$RUFFLE_DIR`, or `~/CC/ruffle` | `~/CC/ruffle` | A local Ruffle checkout (source reading, the exporter oracle, `SWFRecompDocs/reference/ruffle-local-patches.md`) |
| `$ARCHIPELAGO_DIR`, or `~/CC/Archipelago-CC` | `~/CC/Archipelago-CC` | The Archipelago-CC checkout (its Playwright install and presets; `_swfbridge` and Seedling perf tools) |
| `~/CC/SWFRecomp-CC-history` | — | The history repo ([`PeerInfinity/SWFRecomp-CC-history`](https://github.com/PeerInfinity/SWFRecomp-CC-history)) |
| `~/CC/mtasc` | — | The MTASC ActionScript 2 compiler (`~/CC/mtasc/bin/mtasc`) |
| `emsdk/` | in the repo root | Emscripten SDK (`emsdk/emsdk_env.sh`), installed by `scripts/setup_build_env.sh` |
| `C:\playwright\` (`/mnt/c/playwright/` from WSL) | — | Windows-side scratch dir for real-GPU browser runs (`tools/divergence/perf/WINDOWS_PLAYWRIGHT_FROM_WSL.md`) |
| `$SWFRECOMP_DIR` | `~/CC/SWFRecomp-CC` | This repo's checkout, as seen by archived scripts in the history repo that read or write it |
| `$SCRATCH`, `<scratchpad>` | (none, or a `/tmp/...` default) | A session's scratch dir; history-repo notes write `<scratchpad>` for the original session's one |
| `$RUFFLE_N_DIR` | `/tmp/ruffle_n` | Scratch dir with the Ruffle N page for `tools/divergence/perf/cdp_profile.py ruffle` |
| `~/CC/<other>` (for example `~/CC/newgrounds`, `~/CC/seedling_original_src`) | — | Local, untracked game files that some plans and data files name; not needed to build or test |

## Last fresh-clone check

2026-11-28, guide at `d62ed2bd0`, by three Claude Code cloud sessions that followed it word for word from a fresh
`git clone --depth 1`:

| Where | No-graphics `add` / `hello_world` | Graphics `add` / `hello_world` |
|---|---|---|
| Bare `ubuntu:24.04` Docker image (92 packages at start; Dawn downloaded per section 6) | PASS / PASS | PASS / PASS |
| Cloud Ubuntu 24.04 image, default environment (guide at `beb2daeee`) | PASS / PASS | not run |
| Cloud Ubuntu 24.04 image with Dawn preinstalled (guide at `beb2daeee`) | PASS / PASS | PASS / PASS |

The first two image checks found the missing `zlib1g-dev` (their images already had it) and the wording fixes since
`beb2daeee`; the bare run needed no workaround. Their reports are in the
[history repo](https://github.com/PeerInfinity/SWFRecomp-CC-history/tree/master/SWFRecompDocs/plans/repo-cleanup-s4-checks).
Re-run the check whenever the build or the prerequisites change.
