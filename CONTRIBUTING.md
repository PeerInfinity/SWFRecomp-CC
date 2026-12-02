# Contributing

This page is for people working on SWFRecomp-CC itself. To build it and run a test, start with
[`GETTING_STARTED.md`](GETTING_STARTED.md); none of the detail below is needed for that.

## How changes land

- The project is developed almost entirely by Claude Code sessions under the maintainer's direction, with little
  manual review ([README](README.md#how-this-project-is-developed)). [`CLAUDE.md`](CLAUDE.md) at the root is the instruction file
  for those sessions: workflow rules, test commands and architecture traps. It is written for this repo's own agent sessions, not as instructions for
  anyone else's tools.
- Work is committed straight to `master`. CI ([`.github/workflows/ruffle-tests.yml`](.github/workflows/ruffle-tests.yml))
  is dispatched by hand and publishes its results to the `ruffle-test-results` branch, which is merged into `master`.
- Run single tests locally (`verify_output.py --test=NAME`); the full corpus runs in CI.
- **Commit subjects say what changed, in plain words** (for example "docs: README headline figures match the
  2026-12-02 results"). Internal codes (slice names, plan §numbers, D/R/S rulings, session numbers) go in the body,
  not the subject. This applies from 2026-12-02 forward; older history is not rewritten.
- Tracked files never name a person's home directory or the maintainer by name. Write repo-relative paths, and the
  placeholders below for anything outside the repo.

## Paths outside this repo

The project's own machine keeps several checkouts and tools next to this one. Docs, plans and some scripts refer to
them. Tracked files name paths inside the repository relative to its root, and never an absolute home path. Paths
outside it use one of these placeholders; scripts read the environment variable where there is one and fall back to
the default.

| Placeholder | Default | What it is |
|---|---|---|
| `$DAWN_INSTALL` | `../dawn-install` (next to the repo); some docs write `~/CC/dawn-install` | Dawn build for graphics mode ([`GETTING_STARTED.md`](GETTING_STARTED.md) §6) |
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

