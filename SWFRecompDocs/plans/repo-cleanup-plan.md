# Repo cleanup plan: make SWFRecomp-CC presentable to the Ruffle team

**Agreed:** 2026-11-28, discussion session with the maintainer (launched by `s30-coordinator`). Base commit `3e60edbaf`.
**Rules for every slice:** forward-only (no history rewrite, no force-push). Commit straight to `master`. Stage
files by name. One slice per session. A slice that moves paths runs only while no fan-out or ladder session is using
the shared tree. Never run full suites locally; CI is needed only for slices that touch CI or the runtime.

## 1. Inventory at agreement time (facts the decisions rest on)

- The repo is **public**: 14.6k tracked files, 323 MB pack. Slicing the history won't shrink the clone (history
  stays), and that's accepted.
- The GitHub root has 32 tracked entries, 14 of them loose generated or dead files:
  - `RUFFLE_*.md` ×6 is rewritten by CI on every run (`scripts/ci/publish_results.sh`,
    `scripts/generate_results_index.py`, `ruffle-tests.yml`);
  - `opcode-index{.md,.json,-plain.md}` and `feature-index{,-plain}.md` were last regenerated 2026-02 by `test.yml`,
    whose last run failed 2026-02-24;
  - `demo-list.md` dates from 2026-02 (`scripts/generate_demo_list.py`);
  - `md-files.json` and `repository-data.json` date from 2025-11 and nothing reads them (`md-files.json` is only
    read by `CC/scripts`);
  - `CC/` holds 2025 prompt-generation scripts;
  - `local_swf_batch/` holds `Snake.swf` and a README.
- `README.md` describes the project and its upstream relationship well. It opens by apologising for broken links and
  has **no quickstart** (build, run one test, headline results).
- `SWFRecompDocs/` has 5,317 tracked files:
  - 4,477 (4 MB) are `plans/session{7..30}-fanout-reports/`;
  - `SWFRecompDocs/README.md` is from 2025 (it links a dead `swfrecomp.github.io` demo and doesn't mention
    `PROJECT_STATE.md`);
  - its root holds 2025 parallel-opcode guides and a `.patch` file;
  - `prompts/` has 211 session briefs; `status/` (114 files) and `deprecated/` (29) are dated logs.
- References into the fan-out reports from outside them:
  - 148 tracked files, of which 113 are provenance docstrings in `regression/*/create_test_swf.py`;
  - the rest are code comments and docs; the only functional one is `ruffle-tests/recompiler_ab_sweep.sh`;
  - 14 memories.
  - The coordinator tooling (`coord-tools/`: `land_branch.sh`, `allrows.py`, `watch_reports.sh`,
    `status_moves*.py`) is **copied into each session's report dir** instead of living at a stable path.
- Dead code inside components: `SWFModernRuntime/test_*.c` and `Makefile.test*` (2025-11),
  `SWFRecomp/tests-wip/` (2025-11).
- Data dumps: `tools/divergence/perf/` holds 19.8 MB of profiler dumps. The vendored SDL3 test assets are third-party
  and stay.
- Branches and worktrees:
  - 293 local branches, **290 already merged into master**;
  - 9 remote branches besides `master` and `ruffle-test-results`;
  - 8 old worktrees beside the repo, plus 1 prunable one in the scratchpad.
- No Flash binaries are tracked. `docs2/` holds only the OSS mp3 demo (the non-OSS games are untracked).

## 2. Decisions (the maintainer, 2026-11-28)

| # | Decision | Ruling |
|---|---|---|
| D1 | Audience | **Browse the code and run one test.** README: what the project is, headline results against Flash/Ruffle, a code map. `GETTING_STARTED.md`: build the recompiler and runtime and run one Ruffle test, checked on a fresh clone. |
| D2 | Internal history | **Move it to a new public sibling repo, `SWFRecomp-CC-history`** (working name). Old locations get a one-line pointer stub. Citations get rewritten mechanically to links or `SWFRecomp-CC-history:<path>`. |
| D3 | Future fan-out reports | **Written to the history repo.** The main repo gets code plus the durable state docs only (`PROJECT_STATE.md`, `NO_GO_REGISTER.md`, playbooks, arcs). |
| D4 | Agent files (`CLAUDE.md`, `.claude/`) | **Keep them at the root and say so in the README:** the project is developed with Claude Code sessions, and `CLAUDE.md` is the agent manual. |
| D5 | Dead files | **Delete them.** The plan lists each one (§3, S3). The slice re-checks references before each delete. Git history keeps them. |
| D6 | Branches and worktrees | **Prune the merged local branches and the old worktrees** (check each worktree for uncommitted work first). Review the remote branches one at a time with the maintainer. |
| D7 | Rename `master` → `main` | **No.** Ruffle itself uses `master` (`ruffle-rs/ruffle`, checked 2026-11-28). A rename touches 43 workflows and scripts, `CLAUDE.md`, the pipeline handoff, memories, every worktree and cloud env, and the Pages config, and gives the audience nothing. Recorded in `NO_GO_REGISTER.md` by S1. |
| D8 | Side projects | **Decided in S2** (2026-11-28): per-path rulings D8a–D8l below. Finished-game one-offs, reports and provenance captures go to the history repo; the perf dumps are deleted; everything that tests or drives code still here stays. Executed by S2b. |
| D9 | Order | Structural moves first, so the docs written later point at final paths. The prune is independent. |
| D10 | SWF files in git (S2, 2026-11-28) | **The SWFs already tracked stay in both repos** (no history purge, and the history repo is not deleted and re-created). **No more `git add -f`:** a SWF is tracked only when a `.gitignore` allow rule covers it. The maintainer wants to review the tracked SWFs in detail first (slice S7). Until S7 rules, `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md:80` ("`git add -f` the `.swf` fixtures") is left unchanged; no fan-out is planned before then. The history repo got a `.gitignore` (`*.swf`, build outputs, Flash binaries; `7879606`). |
| D11 | Sibling repos `seedling-wasm` and `swfrecomp-browser` (the maintainer, 2026-11-28) | **Both join the cleanup.** Rulings and slices are in §10. In short: rebuild the vanilla Seedling now; swfrecomp-browser release 4 waits for Archipelago-CC's p4h; one docs discussion covers both repos; no history shed; protect p4h's worktrees and branches; leave the old `PeerInfinity/SWFRecomp` and `SWFModernRuntime` forks as they are. |

### D8 side-project rulings (S2, the maintainer, 2026-11-28)

The inventory was taken at `d81f64081`. Counts are tracked files. "Refs" are other tracked files naming the path. Rule
behind every ruling: **anything that tests or drives code still in this repo stays**; finished-game one-offs, reports
and provenance captures go to the history repo (as S1 did); raw data dumps are deleted (git history keeps them).

| # | Path | Size | Ruling |
|---|---|---|---|
| D8a | `ruffle-tests/_eq_tas/`, `ruffle-tests/_rwk_tas/` (TAS scripts, EQ/RWK bring-ups DONE) | 20 files, 62 KB | **History repo.** No CI or test consumer; 5 refs, 2 memories. |
| D8b | `tools/divergence/game_drive/`: the 15 `minesweeper_*` and 3 `pacman_*` probes (finished games) | 18 files | **History repo.** The harness (`tetris_compare.py`, `n_drive_compare.py`, `n_click_probe.py`, `smoke_demo.py`, `dbg_capture.py`, `death_verify.py`, `dj_smoke.py`, `ready_probe.py`, `tetris_*`, README) **stays**: it is live and the game-debugging guide names it. Re-word the README's file list. |
| D8c | `SWFRecompDocs/games/` (flasharchive build results, game search; 2026-05 snapshot) | 2 files, 26 KB | **History repo.** Re-cite in `guides/wasm-game-debugging-session-guide.md`. |
| D8d | N work: `SWFRecompDocs/plans/n-*.md` (18 ladder reports + the 3 CANCELLED procgen plans `n-level-generator-plan.md`, `n-portals-plan.md`, `n-physics-js-reimplementation-plan.md`), `n-stroke-snap-captures/`, `n-join-disc-captures/`, `n-exec-order-sibling-fixture/`, `n-levels-5plus-hairline-fixture/` | 140 files, 1.35 MB | **History repo, all of it.** The captures are provenance only: the regression fixtures built from them carry their own goldens. Live N state stays in memory `n-play-game` (the pixel ladder is PARKED, not cancelled). Edit `NO_GO_REGISTER.md`'s procgen row ("existing code and docs stay in place" → the docs moved to the history repo; code stays). |
| D8e | `SWFRecompDocs/plans/flash-oracle-captures/` | 12 files, 103 KB | **History repo.** Provenance for regression goldens (cited by a `tag.c` comment and 2 regression `test.toml`/`create_test_swf.py`). New oracle captures belong with the fixture they grade, not here. |
| D8f | `tools/divergence/perf/` raw dumps: 5 `seedling_profile_*.json`, 4 `*.cpuprofile`, `seedling_static_type_scout.csv`, `inst_slot_census_2026-07-15.txt`, 2 `ti_2026-07-20_*.png` | 13 files, 19.5 MB | **Delete** (not moved: they would add 19.5 MB to a second public repo, and they are stale; `NO_GO_REGISTER` already requires a fresh profile of HEAD to reopen anything). Their conclusions live in `SEEDLING_AB_STATUS.md` / `RWK_AB_STATUS.md` and memories. Citations become "deleted in `<sha>`; recover with `git checkout <sha>^ -- <path>`". The rig (`*_win.py`, `*.mjs`, the small A/B CSVs and `results.txt`), the status docs and `WINDOWS_PLAYWRIGHT_FROM_WSL.md` (cited by `CLAUDE.md`) **stay**. |
| D8g | `tools/divergence/ARCHIVE.md` (125 KB session log) | 1 file | **History repo.** `PROGRESS.md` (169 KB) **stays** while sessions still append to it. |
| D8h | `ruffle-tests/tests/swfs/_rando/` (Archipelago `Rando` builtin tests) | 35 files, 70 KB | **Stays.** It tests runtime code that stays (`WITH_AP`); Archipelago-CC consumes it. |
| D8i | `ruffle-tests/tests/swfs/_swfbridge/livetest/` (10 harnesses: DJ, N, RWK, Seedling, SharedObject hook, toy browser) | 113 files, 755 KB | **Stays.** Live; `run_image_tests.py` excludes it by name. |
| D8j | `docs/injector/` + `demos/{ruffle-inject,ruffle-editor,runtime-swf}/` | 57 files, 2.9 MB | **Stays.** A live Pages demo (`docs/index.html` links it); `demos/` is its source. If S4 finds it broken, it becomes an S3-style delete plus link removal. |
| D8k | `docs/examples.staging/` | 5 files, 55 KB | **Delete in S3** (dead since 2026-02, no refs). |
| D8l | `SWFRecomp/wasm_recompiler_demo` | 0 tracked | **Nothing to do.** Only old `PHASE{1,2}_*.md` plans mention it. |

Arc docs for Seedling, EQ, Snailiad, Archipelago and DJ in `plans/` stay (S1 ruling: arcs stay).

### What moves to the history repo (S1)

- **Moves:**
  - `SWFRecompDocs/plans/session*-fanout-reports/` and `session9-graphics-setup-reports/`
  - `SWFRecompDocs/plans/completed/`
  - `SWFRecompDocs/prompts/`
  - `SWFRecompDocs/deprecated/`
  - the dated logs in `SWFRecompDocs/status/` (S1 decides file by file whether one is a log or current reference)
- **Stays:**
  - `PROJECT_STATE.md`, `NO_GO_REGISTER.md`
  - the playbooks and arcs in `plans/` (`polish-sweep-arc.md`, `graphics-fanout-playbook.md`, …)
  - `guides/`, `specs/`, `reference/`, `merge/`, `upstream-comparison/`
- **Waits for S2:** the N capture and fixture dirs under `plans/` (`n-*-captures`, `n-*-fixture`), `flash-oracle-captures`
  and `tools/divergence/perf/`. Each is either a side project or history.

## 3. Slices (one per session; run in order unless noted)

**S1: history repo split.**
- Create the public `SWFRecomp-CC-history` repo and clone it at `~/CC/SWFRecomp-CC-history`.
- Copy the §2 "moves" set into it at the **same relative paths**, so citations stay greppable, and commit it there.
- In the main repo, remove the set and leave a `README.md` stub in each top-level moved dir that links the new location.
- Promote the coordinator tooling to `tools/coord/` (newest copy from `SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/coord-tools/`) and
  repoint `recompiler_ab_sweep.sh`.
- Rewrite the citations in tracked files with a mechanical sed to `SWFRecomp-CC-history:<path>`, and do the same in
  the 14 memories.
- Update the fan-out machinery for D3: the coordinator brief template, `graphics-fanout-playbook.md` /
  `polish-sweep-arc.md` §"reports", `scripts/fanout_cloud_worker.sh`, and memories `session-launch-protocol`,
  `parallel-fanout-wave-pattern`, `cloud-session-launch-cli`.
- Add D7 to `NO_GO_REGISTER.md`.
- **Done:** both repos pushed. `git grep 'fanout-reports'` in the main repo hits only `SWFRecomp-CC-history:` citations
  and the stubs. `tools/coord/land_branch.sh --help` runs. A dry-read of the coordinator brief template points only at
  history-repo paths.
- CI: one `graphics`/`all` run. No functional change is expected; it proves the stubs and moves broke nothing in the
  build.

**S2: side-project inventory and decision (discussion session).**
- Inventory every candidate side project with size, references, liveness and dependencies:
  - game drivers and TAS plans: `ruffle-tests/_eq_tas`, `ruffle-tests/_rwk_tas`, `tools/divergence/game_drive`;
  - the Archipelago randomizer: `ruffle-tests/tests/swfs/_rando`;
  - N game work: captures, fixtures, docs. The procgen arc is CANCELLED, so it is inventoried only, never resumed;
  - the Seedling and perf data and tooling: `tools/divergence/perf`;
  - `_swfbridge`, `docs/injector`, `docs/examples.staging`, `SWFRecomp/wasm_recompiler_demo`, and anything else the maintainer
    names.
- For each, the maintainer chooses: stays, its own repo, or the history repo.
- Append the rulings to this plan as §2 D8a… and add an execution slice (S2b) if anything moves.
- **Done:** the rulings and the S2b slice line are committed to this file.

**S2b: side-project extraction (ruled in S2, §2 D8a–D8l).** Same mechanics as S1. Copy the D8a–D8e and D8g paths into
`SWFRecomp-CC-history` at the same relative paths and commit there. `git rm` them here, with one stub per moved
top-level dir (or a single `SWFRecompDocs/plans/n-work.md` stub for the D8d set, as S1 did for the report dirs).
`git rm` the 13 D8f dumps; no copy. Rewrite citations in tracked files and memories (`SWFRecomp-CC-history:<path>`, or
the D8f recovery-sha form), and edit the `NO_GO_REGISTER.md` procgen row. Trim the `game_drive` README. Check the
worktrees for untracked copies before calling it done (memory `fanout-worktree-residue-self-archives`). Run it only
while the tree is quiet. CI isn't needed: no CI, test or Pages path moves (comments only), but run `apply_flash_fixes.py
--check` and one `regression` test whose docstring was rewritten. **Done:** both repos pushed; `git grep` for each
moved path hits only stubs and `SWFRecomp-CC-history:` citations; `git grep` for each D8f filename hits only recovery
citations; `du -sh tools/divergence/perf` is under 1 MB.

`.gitignore` checks (S2, 2026-11-28):
- No root `.gitignore` rule names a moved or deleted path, so none needs editing.
- `SWFRecomp-CC-history` has no `.gitignore`, so copy with `git ls-files`, never `cp -r`. The moved dirs hold 26
  ignored, untracked files: 25 probe-generated `test.swf`/`.pyc` in `n-stroke-snap-captures` and `n-join-disc-captures`,
  and `_rwk_tas/__pycache__`. Like S1's residue, they go to `~/CC/SWFRecomp-CC-local-residue/s2b-moved-untracked/` and
  never into the history repo.
- `n-exec-order-sibling-fixture/test.swf` is tracked despite the global `*.swf` rule (force-added in `4e66127cc`). The
  history repo now ignores `*.swf` (`7879606`), so per D10 S2b adds an allow rule for that path to the history repo's
  `.gitignore` instead of `git add -f`, and the `cmp` check includes it.
- `game_drive` stays, along with its local-only, ignored `Minesweeper.swf`, `Tetris.swf` and `compare_out/`. Those are
  non-OSS game binaries and outputs, and they must never be copied out with the minesweeper probes.

**S3: root declutter and dead files.**
- Move `RUFFLE_*.md` to `ruffle-tests/results/`, changing `publish_results.sh`, `generate_results_index.py` and
  `ruffle-tests.yml`. Check the results-branch merge flow and the memories that name those files.
- Delete, after a fresh `git grep` for each:
  - `md-files.json`, `repository-data.json`, `CC/`, `local_swf_batch/`;
  - `SWFModernRuntime/test_string_id_optimization.c`, `test_string_id_simple.c`, `test_string_variables.c`,
    `test_string_vars.c`, `test_variables_simple.c`, `Makefile.test*`;
  - `SWFRecomp/tests-wip/`;
  - `.github/workflows/test.yml`, plus the opcode and feature index files and their generators
    (`scripts/generate_opcode_markdown.py`, `scripts/test-and-document.py`, `scripts/build_opcode_index.py`) unless
    the grep shows a live consumer. `docs/opcode-index.json` is checked too.
- Decide `demo-list.md` (regenerate into `docs/`, or delete) and `all-tests.yml` / `deploy-pages-build.yml` (no runs
  since 2026-02 and 2026-04).
- Move the 2025 guides at the `SWFRecompDocs/` root (`parallel-opcode-*`, `opcode-instance-prompt-template.md`,
  `probing-trace-log.patch`, …) to the history repo.
- **Done:** the GitHub root lists only real directories plus `README.md`, `LICENSE`, `THIRD_PARTY_NOTICES.md`,
  `CLAUDE.md`, `.claude`, `.github`, `.gitignore` (plus `GETTING_STARTED.md` after S4). A full CI run publishes the
  result tables at the new path, and the results-branch merge is clean.

**S4: README and GETTING_STARTED.**
- Rewrite `README.md`: what it is (no broken-links apology), headline results with the date and a link to
  `PROJECT_STATE.md`, a code map, the Flash-oracle goal, how the project relates to Ruffle, live demos, and D4's note
  about agent files.
- Write `GETTING_STARTED.md`: prerequisites, build the recompiler and runtime, `download_tests.sh`, run one test with
  `verify_output.py --test=…` in each mode, and where results and CI live.
- Check it by following it **on a fresh clone in a cloud session**, word for word. Fix every step that fails.
- Refresh the component READMEs (`SWFRecomp/README.md`, `SWFModernRuntime/README.md`, `ruffle-tests/README.md`) so
  they agree.
- **Done:** a cloud session following GETTING_STARTED passes one AVM1 and one AVM2 test from a fresh clone. Its log is
  linked from the commit.

**S5: docs entry point and ARCHITECTURE.**
- Rewrite `SWFRecompDocs/README.md` as an index: current docs (state, guides, specs, reference) and a link to the
  history repo.
- Write `SWFRecompDocs/ARCHITECTURE.md` for Ruffle developers: the pipeline (SWF → C → native/WASM), the runtime
  layout (`action.c`, the AVM2 tree, `swf.c` vs `swf_core.c`, render), the test harness and oracle, and the main
  differences from Ruffle's design.
- Mark the stale `ruffle-tests/tests/swfs/_investigation/OVERVIEW.md` headline numbers as superseded by
  `PROJECT_STATE.md`.
- **Done:** every link in both docs resolves (checked with a link script). The README links ARCHITECTURE.

**S6: branch and worktree prune (independent; any time no session is running).**
- For each of the 8 worktrees, check `git -C <wt> status` and check for commits not reachable from master. Report
  anything unlanded before removing it, then `git worktree remove` and `git worktree prune`.
- Delete the 290 merged local branches with `git branch -d`. `-d` refuses unmerged branches, so it is safe; the 3
  unmerged ones (`seedling-wasm-leak` and the rest) are listed for the maintainer.
- **D11 exception:** leave `SWFRecomp-CC-p4h` and `SWFRecomp-CC-p4h-rc1` (Archipelago-CC's p4h build trees) and `seedling-wasm-leak` alone until an Archipelago-CC session says which ones it still needs.
- Review the remote branches with the maintainer one at a time (`claude/*` cloud-worker branches, `lowq-fixes`, `t5-iso-v1`).
  Keep `ruffle-test-results` and `ruffle-image-results`.
- **Done:** `git worktree list` shows only the main tree, plus any worktree Archipelago-CC still needs (D11). `git branch` lists master plus the branches the maintainer chose to
  keep. The remote branch list matches his rulings.

**S7: SWF review and whitelist (discussion with the maintainer, then execution; ruled in D10).**
- The maintainer reviews the tracked SWFs path by path. At S2 (2026-11-28) there were 586 in the main repo:
  - 389 in `regression/` (322 of 347 dirs have a generator);
  - the rest in `docs/examples`, `_rando`, the divergence gates and tracer, `demos/`, `docs/injector` and `docs/recompiler`.
  - 5 of them were force-added outside any allow rule: `tools/flash-oracle/capture/{PinStub,CaptureWrapper}.swf`,
    `tools/flash-oracle/probes/tick_avm{1,2}/`, `SWFRecompDocs/plans/n-exec-order-sibling-fixture/test.swf` (the last
    one moves in S2b).
  - The history repo has 190, all fan-out fixture and probe SWFs (2026-11-21..27, 43 commits; the largest is 174 KB,
    910 KB in total).
  - No game SWFs and no Flash binaries are tracked.
- Origin, for the record: the 8 allow rules were each added by an agent session inside a feature commit, with a stated
  reason (2026-02-06 … 2026-09-02). The force-adds are a fan-out habit: seen in s27 worker reports, written into the s30
  coordinator brief (`638d02461`), and carried into `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md:80` by S1.
- Then: give every SWF that is kept an allow rule. Untrack (forward-only `git rm --cached`) any that the maintainer rules out.
  Replace the template's `git add -f` line with the ruled procedure.
- **Done:** `git ls-files -ci --exclude-standard` is empty in both repos, and no brief, template or playbook tells a
  session to `git add -f` a SWF.

## 4. Risks

- **Peer collisions.** Moves in the shared tree during a fan-out repeat the s29 index-sweep hazard (memory
  `shared-index-commit-sweeps-peer-hunks`). S1, S2b and S3 run only while the tree is quiet.
- **Stale paths in briefs and memories.** Old briefs keep citing moved paths. Mitigations: the same relative layout
  in the history repo, the stubs, and the `SWFRecomp-CC-history:` citation prefix. Memories naming moved paths are
  updated in the same slice.
- **The fan-out machinery breaks silently.** If S1 misses a template or worker script, the next fan-out writes reports
  into the main repo again. The S1 done-line includes the dry-read of the brief template, and the next coordinator
  brief must cite `tools/coord/`.
- **CI publish path (S3).** Moving `RUFFLE_*.md` changes the results-branch merge. The memory
  `ci-results-branch-checkout-clobbers-unbacked-stems` shows how that flow fails. Verify with a full run and read
  the published files fresh.
- **GETTING_STARTED rots.** It is only as good as its last fresh-clone check. Re-run S4's check when the build
  changes.
- **Deleting by accident.** Each delete re-greps first. History keeps everything, so a mistaken delete is recoverable
  with `git checkout <sha> -- <path>`.
- **Clone size is unchanged.** The 323 MB pack stays, because no history rewrite is allowed. Accepted.

## 5. Out of scope

Rewriting history, shrinking the pack, renaming `master` (D7), vendored third-party libraries (SDL3 and the rest), and
the CANCELLED N procgen arc (S2 inventories its files only).

## 6. S1 closeout (2026-11-28, session `cleanup-s1-history-split`)

**Done.** History repo **`PeerInfinity/SWFRecomp-CC-history`** (public, default branch `master`, checkout
`~/CC/SWFRecomp-CC-history`), import commit `65eca06`. Main repo: `b2151adb1` (tools/coord), `49a663a5b` (removal +
stubs), `d81f64081` (citations + D3 machinery + D7), and this closeout commit. The tree was quiet: no SWFRecomp peer
session busy, no commits after `f92da554c`.

### What moved (4,861 tracked files, `git ls-files -s` byte-identical in both repos before the `git rm`)

| Path | Files |
|---|---|
| `plans/session{7..30}-fanout-reports/` + `session9-graphics-setup-reports/` | 4,477 |
| `prompts/` | 211 |
| `status/` | 114 |
| `plans/completed/` | 30 |
| `deprecated/` | 29 |

No binaries other than images, `.swf` fixtures and 2 `.ttf` (no ELF/PE, no Flash projector; everything was already
public in the main repo). 55 untracked/ignored files that sat in the moved dirs (50 built `.swf`, `__pycache__`) are in
neither repo: they were moved to `~/CC/SWFRecomp-CC-local-residue/s1-moved-untracked/` (same relative paths).

### The `status/` split: all 114 are logs, so the whole directory moved

Read file by file. None is current reference: every file is a dated record of one session or slice.
- 77 `YYYY-MM-DD-*.md` session logs (2025-11 heap/string work, the 2026-05/06 Doodle Jump, Snake, Tetris,
  Minesweeper, Riddle School and glaiel game-debugging logs, `2026-09-02-bitmap-texture-pools.md`).
- 26 undated slice closeouts, each with a `Date`/`Baseline`/`Brief` header: the multi-SWF arc slices
  (`child-*`, `per-movie-*`, `avm2-child-*`, `avm1-mcl-holder-totalframes`), the emission-mode slices
  (`avm2-try-helper-emission`, `avm2-tu-split-emission`, `avm2-dead-payload-skip`, `emission-mode-residuals`), the
  browser slices (`browser-*`), `bitmap-pool-layer-cap`, `seedling-collide-hotloop`, `avm2-observation-hooks`,
  `worktree-unlanded-work-audit-2026-09-04` + `worktree-rescue-2026-09-04/`.
- 2025 snapshots: `project-status.md` (last updated 2025-10), `OPCODE_CORRECTIONS_SUMMARY.md`,
  `o1heap-integration-investigation.md`, the four `experiment-0N-*-results.md`, and the old `README.md`.

Their current content already lives in the state docs and memories. Code comments and fixtures cite them as
provenance, and those citations were rewritten.

### Deviations from §3 S1

1. **One stub for the 24 report dirs**, `SWFRecompDocs/plans/fanout-reports.md`, not a `README.md` in each. 24
   placeholder dirs in `plans/` would undo the declutter. `prompts/`, `status/`, `deprecated/` and `plans/completed/`
   each got a `README.md` stub. `plans/README.md` now says finished plans go to the history repo.
2. **Memories: 87, not about 14.** The §1 count covered only fan-out-report citations. All 87 were rewritten with the
   same script (plus 4 bare `status/`/`prompts/` cites and one `[[../../…]]` link), after a backup copy was made.
3. **No functional dependency on a moved path.** `ruffle-tests/recompiler_ab_sweep.sh` only cites reports in comments,
   so "repoint" was a citation rewrite. The only code that reads a moved dir is the dead
   `scripts/build_opcode_index.py` (reads `SWFRecompDocs/prompts`, prints an error and continues if it is missing);
   S3 deletes it. `ruffle-tests/flash_fixes/fixes.json` `evidence` strings are free text with no consumer.
   `apply_flash_fixes.py --check` was run after the rewrite.
4. **Rewrite scope.** `d81f64081` touches 226 files: 221 from the main rewrite pass, a second pass for bare
   `status/x.md` / `prompts/x.md` mentions, and the D3/D7 edits. The changes are comments, docstrings, README/toml prose and markdown links only, with
   no code (every changed non-markdown line was checked to be a comment or docstring). Markdown links that resolved
   into a moved dir became `https://github.com/PeerInfinity/SWFRecomp-CC-history/{blob,tree}/master/…` URLs; local
   absolute paths became `~/CC/SWFRecomp-CC-history/…`. These were skipped, because S3 deletes them: `CC/`,
   `md-files.json`, `repository-data.json`, `opcode-index.json`, `docs/opcode-index.json` and
   `scripts/build_opcode_index.py`.
5. **The done-line grep.** `git grep 'fanout-reports'` also hits text that is not a moved path: the plan's own §1/§2
   descriptions (globs), and the D3 procedure text that names the generic `sessionN-fanout-reports/` path (playbook
   §5a, arc §31.5, `tools/coord/`, `fanout_cloud_worker.sh`). No concrete moved path is cited without the
   `SWFRecomp-CC-history` prefix.
6. **coord-tools.** The s30 copy is a superset of s26–s29 (allrows/status_moves* are blob-identical across copies;
   `land_branch.sh` exists only in s29/s30, identical); no tool existed only in an older copy. Changes:
   - `watch_reports.sh` takes `REPORT_DIR` instead of the hardcoded `session30` path;
   - `land_branch.sh` got `--help`, argument checks and a scratch-dir guard;
   - **new** `archive_branch.sh` copies a fanout branch's NEW/CHANGED report blobs into the history checkout, and is
     the closeout "cmp every blob" check before pruning;
   - **new** `COORDINATOR_BRIEF_TEMPLATE.md` (from the s30 brief) and `templates/_w{1,2}_header.txt`.
7. **D3 delivery shape (a design call; the plan didn't specify it).** A cloud session can push only to the repo it was
   launched on. Workers therefore clone the history repo read-only (`git clone --depth 1`), and they still deliver on
   `fanout/<slug>` in the MAIN repo, at the history-repo path. That branch is never merged. The coordinator lands the
   code with `land_branch.sh` and copies the report 1:1 with `archive_branch.sh`. `fanout_cloud_worker.sh` now warns
   when a prompt cites a session dir without naming the history repo, or when the history checkout is unpushed.
   **Untested end to end**: no fan-out ran in S1, so the first s31 worker is its proof. Check its first `get_run_log`
   for the clone.
8. **Ladder prompts and status closeouts go to the history repo too** (`SWFRecompDocs/prompts/`, `status/` there).
   This follows from D2 moving those dirs. Memory `session-launch-protocol` says so.
9. D7 is in `NO_GO_REGISTER.md` §1c.

### CI

`gh workflow run ruffle-tests.yml -f mode=graphics -f categories=all` at `d81f64081`: run `46165163125`.
**Green, results `97df6c0d2`.** Against the previous graphics results `a72b5c8a8` (run `46111106971`), graded with
`tools/coord/status_moves.py` / `allrows.py`, which is also their first smoke run from the new path: **0 status moves** on the
4,922-row intersection, so no pass→fail. 4,926 rows: 4,763 pass + 131 rm + 32 mm. The 4 new rows are upstream drift.
Ruffle migrated its SharedObject tests to the SWF runner on 2026-11-28 (`76660b186`, `d9d7154f0`, `624119354`):
`avm1/shared_object_self_ref` passes, while `avm1/shared_object`, `avm1/shared_object_localhost_network` and
`avm2/shared_object` are output_mismatch. These three are new rows for the next corpus session's drift slot.

### Next slice

**S2: side-project inventory and decision** (a discussion session with the maintainer; see §3 S2). Nothing in S1 blocks it. The
N capture/fixture dirs under `plans/`, `flash-oracle-captures` and `tools/divergence/perf/` are untouched and wait for
S2. S6 (prune) is independent and can run any time no session is active. The 8 worktrees may hold untracked copies of
moved paths; check them against the history checkout, not master (memory `fanout-worktree-residue-self-archives`).

## 7. S2 closeout (2026-11-28, discussion session `cleanup-s2-side-projects`)

**Done:** the maintainer ruled on every candidate (§2 D8a–D8l) and on the SWF question (§2 D10). This session moved and deleted
nothing in the main repo. It made one change in the history repo, the `.gitignore` (`7879606`).
- **Brief deltas:**
  - The perf dumps are **deleted**, not moved (D8f). There are 13 of them, 19.5 MB; S2's first estimate was 17.9 MB.
  - "Keep SWFs out of the repos" became D10, which is about how SWFs get tracked rather than which ones are tracked.
  - New slice S7.
  - The N procgen row in `NO_GO_REGISTER.md` ("docs stay in place") needs an edit in S2b.
- **Next slice: S2b** (execution; run it only while the tree is quiet). S3–S6 are unchanged. S7 (SWF review) needs
  the maintainer, and must run before the next fan-out or the template line in D10 must be changed first.

## 8. S2b closeout (2026-11-28, session `cleanup-s2b-extraction`)

**Done.** History repo import `bd3f5f8`. Main repo: `db8023b5e` (moves, stubs, D8f deletes, path citations) and this
commit (D8f recovery citations + closeout). The tree was quiet: no commits after `dc0915012`, no fan-out, ladder or
cleanup session committing here (the busy peers were the launcher and non-SWFRecomp sessions).

### What moved (193 tracked files; `git ls-files -s` mode+blob+path identical in both repos, plus `cmp` of every file, before the `git rm`)

| Ruling | Path | Files |
|---|---|---|
| D8a | `ruffle-tests/_eq_tas/`, `ruffle-tests/_rwk_tas/` | 5 + 15 |
| D8b | `tools/divergence/game_drive/{minesweeper_*,pacman_*}` (15 + 3) | 18 |
| D8c | `SWFRecompDocs/games/` | 2 |
| D8d | `SWFRecompDocs/plans/n-*` (21 docs + 4 capture/fixture dirs) | 140 |
| D8e | `SWFRecompDocs/plans/flash-oracle-captures/` | 12 |
| D8g | `tools/divergence/ARCHIVE.md` | 1 |

- The history repo's `.gitignore` got a D10 allow rule for `SWFRecompDocs/plans/n-exec-order-sibling-fixture/test.swf`
  (no `git add -f`). The copy was made with `git ls-files | tar`, so the 26 ignored probe `test.swf`/`.pyc` files and
  `game_drive`'s `Minesweeper.swf`, `Tetris.swf` and `compare_out/` never left this machine.
- Stubs: `ruffle-tests/{_eq_tas,_rwk_tas}/README.md`, `SWFRecompDocs/games/README.md`,
  `plans/flash-oracle-captures/README.md`, `plans/n-work.md` (the whole D8d set) and a pointer at
  `tools/divergence/ARCHIVE.md`. The `game_drive` README got a "Files" list of what stays plus a moved-probes line.
- Untracked residue: 27 files (the 26 above plus `game_drive/__pycache__/minesweeper_capture.cpython-312.pyc`) went to
  `~/CC/SWFRecomp-CC-local-residue/s2b-moved-untracked/`.

### Deleted (D8f, not copied)

The 13 dumps in `tools/divergence/perf` (19.5 MB): 5 `seedling_profile_*.json`, 4 `*.cpuprofile`
(`seedling_c4_2026-09-14/{demo-load,p4d-boot}`, `seedling_hotloop_2026-09-16/{on,off}-k544`),
`seedling_static_type_scout.csv`, `inst_slot_census_2026-07-15.txt`, 2 `ti_2026-07-20_*.png`. Recover any one with
`git checkout db8023b5e^ -- <path>`. `du -sh tools/divergence/perf` = 392 KB.

### Citations

- 37 tracked files rewritten to `SWFRecomp-CC-history:<path>` (comments, docstrings and prose only; the 7 code files
  changed comment lines only): bare forms like `n-stroke-snap-report.md`, `_eq_tas/…`, `flash-oracle-captures/…` and
  the probe filenames in `PROGRESS.md` were expanded to the full path. `plans/README.md`'s three procgen links became
  GitHub URLs. `NO_GO_REGISTER.md`'s procgen row now reads "code stays; the docs moved to the history repo".
  `guides/wasm-game-debugging-session-guide.md` cites the history copy of `FLASHARCHIVE_BUILD_RESULTS.md` as a 2026-05
  snapshot.
- D8f: 4 tracked files and 3 memories carry `deleted in db8023b5e; recover with git checkout db8023b5e^ -- <path>`.
- Memories: 21 changed in all (moved-path citations via the same script, plus the 3 D8f ones; backup taken first). One command line in
  `avm2-eq-init2-gotoframe-hotspot` got a local path (`~/CC/SWFRecomp-CC-history/…`) instead of the citation prefix,
  so the command still runs.

### Deviations and notes

1. **No live consumer of a moved path.** Every hit outside the moved set was a comment, docstring or doc. The perf rig
   (`analyze.mjs`, `probe.mjs`, `qtbucket.py`) reads `.cpuprofile` files by argument, not the deleted ones, so it still
   works on a fresh profile.
2. **`ARCHIVE.md` got a file stub at its own path** rather than a directory stub (it is a single file).
3. **Worktrees:** none of the 7 live worktrees holds untracked files under a moved or deleted path. The 8th
   (`…/wt-browser`) is gone and marked prunable; S6 prunes it.
4. **Done-line greps:** moved paths hit only stubs, `SWFRecomp-CC-history:` citations, history-repo URLs and this plan's
   own §1/§2/§3 text. D8f filenames hit only recovery citations and this plan.
5. **Checks:** `apply_flash_fixes.py --check` exit 0, no STALE rows. `regression/avm1_exec_order_sibling_interleave`
   (docstring rewritten) passes. No CI: comments only.
6. `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md:80` left unchanged (S7, D10).

### Next slice

**S3: root declutter and dead files** (§3 S3; run it only while the tree is quiet; it needs a full CI run). S6 is
independent. S7 (SWF review with the maintainer) still has to precede the next fan-out.

## 9. S3 closeout (2026-11-28, session `cleanup-s3-root-declutter`)

**Done.** Main repo `7393244a4` (moves, deletes, CI publish path, citations) and `d387fcee5` (recovery citations for
the deleted files), plus this closeout. History repo import `2d2f63f`. The tree was quiet: no commits after
`825773464`; the busy peers were the launcher and non-SWFRecomp sessions. The GitHub root is now `.claude`, `.github`,
`.gitignore`, `CLAUDE.md`, `LICENSE`, `README.md`, `THIRD_PARTY_NOTICES.md` and the real directories (`SWFModernRuntime`,
`SWFRecomp`, `SWFRecompDocs`, `demos`, `docs`, `docs2`, `ruffle-tests`, `scripts`, `tools`).

### Result tables moved to `ruffle-tests/results/`

- `RUFFLE_RESULTS{,_FILTERED,_GRAPHICS,_GRAPHICS_FILTERED}.md` and `RUFFLE_COMPARISON{,_FILTERED}.md` were `git mv`'d
  there. `generate_results_index.py` and `generate_ruffle_comparison.py` write there; links are now relative to that
  dir (`../ignored_tests.txt`, `../tests/swfs/<suite>/_results/…`). `publish_results.sh` stages the new path, and the
  upload-artifact path in `ruffle-tests.yml` changed. `weekly-no-graphics.yml` calls `ruffle-tests.yml`, so it needed
  no edit. New `ruffle-tests/results/README.md`. The pipeline handoff's merge step now says root `RUFFLE_*.md` must not
  come back.
- **The merge flow (a brief delta for §3 S3 and §4).** The first design (master deletes the root copies and CI writes
  the new path) **conflicted**. It was replayed in a scratch worktree with a sed'd `publish_results.sh` (fetch and
  push stubbed) and a plain `git merge`. Git's rename detection reads the branch's "delete root + add new path" as a
  rename (71–75 % similar), so the merge hit rename/delete. `git merge -X no-renames` (ort, git 2.43) did not avoid
  it; only `-s recursive -X no-renames` did. The landed design needs no special merge:
  - master makes a pure rename (content unchanged);
  - `publish_results.sh` `git rm`s the four CI-generated root copies on the branch, so the branch's first publish is
    the same rename;
  - `RUFFLE_COMPARISON*` are deliberately left alone on the branch. CI never regenerates them, and deleting them there
    made master's rename of them a rename/delete conflict. The branch keeps two stale, untouched root copies, which is
    harmless: they never change, so a merge never brings them back.
  Two rounds of publish → plain merge in the replay were clean, with 0 root `RUFFLE_*` files. Residual risk: a publish
  from a run dispatched at a pre-S3 ref would re-add root copies, and a plain merge would bring them back silently.
  The handoff's post-merge check covers it, and the next current-layout publish deletes them from the branch.
- `RUFFLE_COMPARISON*.md` is a 2026-05-09 snapshot, run by hand, and the README says so. It was moved, not
  regenerated: regenerating it needs a synced local corpus with the Ruffle `output.ruffle.txt` sidecars.

### Deleted (git history keeps them; recover with `git checkout 7393244a4^ -- <path>`)

| Path | Grep result |
|---|---|
| `md-files.json`, `repository-data.json`, `CC/` (2025 prompt scripts + `CC/docs`) | Only read by `CC/scripts` |
| `local_swf_batch/{README.md,.gitkeep}` | **Live dir, tracked files dead.** It is `build_swf_batch.sh`'s default input (also in `guides/building-docs2-demos.md`). The directory stays as an untracked local working dir: `.gitignore` now ignores all of `/local_swf_batch/`, and the README's two facts moved into the script header. The maintainer's local `Snake.swf` there is untouched. |
| `SWFModernRuntime/test_*.c` (5), `Makefile.test*` (4) | Only the component README (rewritten) |
| `SWFRecomp/tests-wip/` (8) | none |
| `docs/examples.staging/` (5, D8k) | none. Pages redeployed: see CI. |
| `.github/workflows/test.yml` **and `all-tests.yml`** | `all-tests.yml` was `test.yml`'s only caller (no runs since 2026-02). Without `test.yml` it cannot run, so it went too. The `ruffle-tests.yml` comment that names it was updated. |
| root `opcode-index{.json,.md,-plain.md}`, `feature-index{,-plain}.md`, `scripts/{build_opcode_index,generate_opcode_markdown,test-and-document}.py` | Only `test.yml`, `CC/`, and the `guides/adding-graphics-tests.md` steps (rewritten as "retired"). **Kept:** `docs/opcode-index.json`, because `docs/index.html` and `docs2/index.html` fetch it. It is now a frozen 2026-03 snapshot. The copy step in `generate_examples_index.sh` is left in place (it no-ops) with a comment. |
| `demo-list.md` + `scripts/generate_demo_list.py` | Nothing read it. It duplicated the Pages catalog, so it was deleted rather than regenerated. |
| `SWFRecompDocs/docs/` (144 files, 2.8 MB of 2025 example WASM builds) | **Not in the brief.** Dead build output, superseded by the root `docs/` Pages site. Deleted rather than moved (the D8f precedent: no build output in the history repo). `reference/wasm-build-process.md`'s commands now target `../docs/examples`. |

### Moved to the history repo (11 files, `git ls-files -s` identical + `cmp` before the `git rm`)

`SWFRecompDocs/{opcode-categorization,opcode-instance-prompt-template,parallel-opcode-experiments,parallel-opcode-implementation-guide,parallel-opcode-implementation-guide-v1,complete-implementation-guide,failing-test-fix-guide}.md`
are the 2025 opcode-campaign guides and prompts. `planning/` (2 files) holds the app_context plan, marked OBSOLETE since
2025-12-20. `ruffle-probing-trace-log.md` + `probing-trace-log.patch` are superseded by
`reference/ruffle-local-patches{.md,.patch}`, which vendors that patch. These were copied with `git ls-files | tar`, not
`cp -r`. Citations were rewritten in 7 `SWFRecomp/tests/*/README|STATUS` files, `reference/ruffle-local-patches.md` and
the merge plan. No stubs: these are single files, and none is cited by a live doc, brief or memory.

**Kept at the `SWFRecompDocs/` root:** `README.md` (S5 rewrites it; its one link to the deleted `docs/` was fixed),
`BACKLOG.md` (live: entries from 2026-09, cited by the playbooks), and `scripts/` (`check_style.py` for upstream merges,
the markdown fixer; tooling, not a one-off).

### Workflows kept

`deploy-pages-build.yml` ("Deploy GitHub Pages (with SWF build)") stays. It is maintained (runner pin 2026-11-21,
bundle smoke 2026-09-02), and `plans/graphics-image-baseline.md` documents it as a dispatch target. It has no runs since
2026-04 only because `deploy-pages.yml` is the default.

### Memories

`graphics_native_workflow`, `corpus-denominator-double-counts-nested` and `ci-results-branch-checkout-clobbers-unbacked-stems`
now name the new path. The last one also gained the path-move trap. `repo-cleanup-for-ruffle-team` and its MEMORY.md line
were updated. No memory cited a moved or deleted doc.

### CI

| Run | Mode | SHA | Result | Merge | Status moves (`corpus_status_diff.py`, read fresh off the merged JSONs) |
|---|---|---|---|---|---|
| `46170120039` | graphics, `all` | `d387fcee5` | green, published `63ccc2516` | plain merge clean, 0 root `RUFFLE_*` | **0** on 4,926 rows (4,763 pass + 131 rm + 32 mm), so no pass→fail |
| `46173190962` | no-graphics, `all` | `494d7c7e0` | green, published `cb2c3a814` | plain merge clean, 0 root `RUFFLE_*` | **0** on 4,922 rows (4,760 + 131 + 31) |

- The no-graphics leg was dispatched because `weekly-no-graphics.yml` publishes through the same `publish_results.sh`.
- Every link in the four published tables resolves from `ruffle-tests/results/`.
- After both publishes the branch tracks only the two stale `RUFFLE_COMPARISON*` root copies, as designed.
- Pages: `deploy-pages.yml` run `46170122511`. The Deploy step ran (success). `examples.staging/` now returns 404, and
  `opcode-index.json` is still served.

### Next slice

**S4: README and GETTING_STARTED** (§3 S4; it needs a fresh-clone cloud check). The S4 README should link
`ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md` for headline numbers. S5 owns the `SWFRecompDocs/README.md` rewrite
(it still lists 2025 content). S6 is independent. S7 (SWF review) must still precede the next fan-out, and
`tools/coord/COORDINATOR_BRIEF_TEMPLATE.md:80` is untouched.

## 10. Sibling repos: seedling-wasm and swfrecomp-browser (D11, the maintainer, 2026-11-28)

Ruled in discussion session `repo-cleanup-discussion` while S3 ran. Recorded here after S3's closeout landed.

**Facts (2026-11-28):**
- `PeerInfinity/seedling-wasm` is PUBLIC. It holds 4 builds in a 146 MB tree:
  - `seedling_original` (the vanilla demo, role `demo`), on SWFRecomp-CC `344c85a` from 2026-10-19;
  - `p4g` (the default, `344c85a`);
  - `p4h` (the candidate, `746c39489`);
  - `p4d` (the control).
- Archipelago-CC consumes seedling-wasm as a submodule. It gates the repo with
  `scripts/procgen/check-seedling-wasm-pins.mjs` and generates the README build table with
  `scripts/procgen/seedling-wasm-readme.mjs --write`.
- Its history was shed once (orphan commit and force-push, 2026-09-14), under its own `docs/history.md` policy.
- `PeerInfinity/swfrecomp-browser` is PUBLIC: one release of the in-browser recompiler page (release 3, `344c85a`,
  2026-10-19, 25 MB). This repo's `tools/browser-release/make_release.py` writes it.
- Archipelago-CC consumes swfrecomp-browser as a submodule as well. It **pins its `source.commit` against the
  recompiler of the shipped Seedling build.**
- Archipelago-CC is setting up p4h on `746c39489` (seedling-wasm branches `p4h-main` and `p4h-rc1`, 2026-11-22).
- `dawn-prebuilt` calls itself disposable, but `ruffle-tests.yml`, `build-dawn.yml` and `cloud_env_setup.sh` use it,
  so it stays.

**Rulings:**

| # | Ruling |
|---|---|
| D11a | **Rebuild only the vanilla `seedling_original`** on the latest SWFRecomp-CC, from its own SWF bytes (`~/CC/seedling_original_build/Seedling_original_r1.swf`, md5 `a543c03a…`): no mxmlc, no inject. Commit to seedling-wasm only (the build dir, the `builds.json` entry and the README table row). Run Archipelago-CC's pins check and README generator READ-ONLY to produce and check them. An Archipelago-CC session gets a note asking it to bump the submodule under its own gates. The bot builds are not rebuilt here. |
| D11b | **swfrecomp-browser release 4 waits** until Archipelago-CC makes p4h the default. Then it is built on the recompiler commit Archipelago ships (`746c39489`, or newer if p4h is rebuilt), so the pin holds. |
| D11c | **Docs: discuss first.** The maintainer thinks the seedling-wasm docs might be fine as they are. One discussion covers seedling-wasm and swfrecomp-browser. Suggested so far: one line in the swfrecomp-browser README linking SWFRecomp-CC's live Pages copy. |
| D11d | **No history shed for seedling-wasm.** Prune its stale branch `p4f-rebuild` (2026-10-04). Keep `p4h-main` and `p4h-rc1`. |
| D11e | **Protect p4h's things:** the SWFRecomp-CC worktrees `SWFRecomp-CC-p4h` and `SWFRecomp-CC-p4h-rc1`, and the seedling-wasm branches `p4h-main` and `p4h-rc1`. S6 asks an Archipelago-CC session before touching any of them. |
| D11f | **Leave the old forks `PeerInfinity/SWFRecomp` and `PeerInfinity/SWFModernRuntime` as they are.** No archive flag, no pointer README. |

**Slices:**
- **R1: vanilla Seedling rebuild (D11a, D11d), next.**
  - Build in a fresh detached worktree at the current `master` HEAD, under `flock /tmp/swfrecomp-cpu.lock`, with -j4
    / `EMCC_CORES=4`.
  - Recipe: `FRESH=1 build_wasm_avm2.sh` with the defaults, then `deploy_wasm_avm2.sh`. The recipe is in the
    `seedling_original` `builtFrom` field.
  - Smoke-test it in a browser: it boots, the title appears, ▶ Start reaches gameplay. SwiftShader in WSL is fine for
    function; take no perf numbers there.
  - Commit and push to seedling-wasm. Delete `p4f-rebuild` there.
  - Leave the Archipelago-CC note.
  - **Done:** seedling-wasm `main` carries the rebuilt `seedling_original` with a matching `builds.json` entry. The
    pins check passes, run read-only against the updated submodule checkout. The smoke test is recorded. The handoff
    note is delivered.
- **R2: swfrecomp-browser release 4 (D11b), gated on Archipelago-CC making p4h the default.**
  - **Also (the maintainer, 2026-11-28):** refresh `release.json`'s `files[]` inventory, which went stale with R4's docs-only commit `16a80c7` (old README hashes, 3 new `licenses/` files missing). Nothing reads those rows, so the refresh waits for R2. The gate is P2, Archipelago's p4h default flip.
  - `make_release.py --rebuild` at the shipped recompiler commit.
  - **Done:** release 4 is pushed, `release.json`'s `source.commit` equals the shipped Seedling build's recompiler,
    the Pages page loads and recompiles one example, and Archipelago-CC has been told.
- **R3: docs discussion for seedling-wasm and swfrecomp-browser (D11c), after R1.** A discussion with the maintainer. Rulings
  are appended here; an edit slice follows only if he rules one.

### R1 closeout (2026-11-28, session `cleanup-r1-vanilla-seedling`)

**Done except the branch prune.** seedling-wasm `main` = **`ecc5eaf`** (from `a335206`). It carries `seedling_original`
rebuilt on SWFRecomp-CC **`8e6ef0c354e96553813ed28cb56ceae85e3e1fe0`**, with its `builds.json` entry and README row.
The other three builds are untouched.

- **Build:** a detached worktree at `8e6ef0c35`, now removed.
  - Recompiled the same SWF bytes (md5 `a543c03a…` verified) into
    `~/CC/seedling_original_build/recompiled_orig_r5`, using the r4 config shape.
  - The counts are **708 classes, 3759 methods, 3649 bodies, 0 verify failures, 491 SymbolClass bindings**. They equal
    every earlier build, and the recompiler log is line-identical to r4's.
  - `diff -rq` against r4 moves only `abc_timeline.c`, `draws.c`, `draws.h` and `tagMain.c`.
  - Then `FRESH=1 build_wasm_avm2.sh` with the defaults, under the flock with `EMCC_CORES=4` and emcc 5.0.0: 7m06s.
    The script compiles serially, so there is no `-j` to cap. Then `deploy_wasm_avm2.sh` with `DEMO_SWF`.
- **Payload md5s:**

  | file | md5 | bytes |
  |---|---|---|
  | `seedling_original.wasm` | `b125136a89eb215a2284c2ab98aaddae` | 36,189,620 (+196,715) |
  | `seedling_original.js` | `d92c4afc12e0ddc88298a9501c08c964` | 155,665 |
  | `game.html` | `1c22f10c…`, byte-identical | 3,643 |
  | `swf_bridge_avm2.js` | `9fbbf1bb…`, byte-identical | 4,725 |
- **Smoke test.** Headless Chromium 1243 on SwiftShader-Vulkan, the deployed `game.html`, a real click on ▶ Start:
  - the runtime is ready at 0.5 s;
  - the title screen renders and was screenshotted (its `Level:` block came at 79 s);
  - a key press reaches the overworld (the third `Level:` block at 93.7 s, P-Pos 80,128): house, player and opening
    dialog;
  - 0 WebGPU errors, 0 pageerrors, `__swfGpu` `{lost:0, stalls:1}`, and only the shim's own bridge line.

  Screenshots, log and script are in `~/CC/seedling_original_build/recompiled_orig_r5/smoke/`. No perf numbers.
- **Archipelago-CC's tools were run read-only.** They ran in a `git clone --shared` in the scratchpad at Archipelago
  `origin/main` `b4f4093` (GitHub `main` at the time), with the submodule path holding the seedling-wasm commit.
  - `seedling-wasm-readme.mjs --write` regenerated the row, and `--check` then reported OK.
  - `check-seedling-wasm-pins.mjs` reported **ALL PASS — 4 pinned builds, four views in agreement**.
  - Nothing was written to `~/CC/Archipelago-CC`. Its local `main` is 1209 commits behind `origin/main`, so check
    against `origin/main`.
- **Finding: the vanilla build now carries the SharedObject host hook.** The new runtime exports `avm2_so_flush_all`
  and `avm2_so_reload`, the hook p4h declares as `sosave`. `game.html` sets no `Module.swfSharedObjectHost`, so saves
  stay memory-only. `capabilities` stays `[]` because nothing drives a demo. Declaring `sosave` is Archipelago's call.
- **NOT DONE: deleting `p4f-rebuild`.** The auto-mode classifier denied `git push origin --delete p4f-rebuild`.
  - The branch is fully merged into `main` (`2de3163`), and no tracked Archipelago-CC file names it.
  - The maintainer can run that command, or approve it for a later session.
  - `p4h-main` and `p4h-rc1` are untouched (D11e).
- **Archipelago-CC handoff note:** seedling-wasm `main` moved `a335206` → `ecc5eaf`. Only `seedling_original` changed:
  - its `.wasm` and `.js`, its `builds.json` entry (md5s, bytes, `source.recompiler` = `8e6ef0c35…`, a new `builtFrom`
    paragraph) and its README row;
  - payload md5s: wasm `b125136a89eb215a2284c2ab98aaddae`, js `d92c4afc12e0ddc88298a9501c08c964`;
  - p4d, p4g and p4h are byte-identical.

  To do in Archipelago-CC:
  - bump the `frontend/modules/flashPanel/wasm` gitlink to `ecc5eaf` in its own commit;
  - run `check-seedling-wasm-pins.mjs` and `seedling-wasm-readme.mjs --check` (both green here);
  - price the bump with `check-seedling-full-tier-owed.mjs`. The demo's payload md5 moved, so the manifest-prose
    exemption does not apply by its letter, although no build an instrument drives moved;
  - decide whether the demo should declare `sosave`.

  The swfrecomp-browser pin is unaffected: it pins the default build's recompiler, and that is still p4g on `344c85a`.
- **Next:** R3 (the docs discussion) is unblocked. R2 still waits for p4h to become the default.

### R3 rulings (2026-11-28, discussion session `cleanup-r3-sibling-docs`)

The docs were read as a Ruffle developer would read them: seedling-wasm `main` `ecc5eaf` (README, `docs/pin-policy.md`,
`docs/history.md`, `builds.json` prose) and swfrecomp-browser `main` `6c5b422` (README, the `release.json` `$comment`),
with Archipelago-CC `origin/main` `c0cf42327d` checked for the gates.

**Findings:**
- **seedling-wasm:** what it is, the play link and the source commits are all clear in the first screen. The
  jargon (p4g, L57/L112, tape v13, ⛓/⚖, slice names) sits in the generated table rows, the role legend and `docs/`.
  The README already says the bot builds are not for playing. **Licence gap:** the README calls the builds Unlicense
  because the game is. But every `.wasm` also contains SWFModernRuntime (MIT, now including the Ruffle-derived code,
  D12a), zlib, libtess2 (SGI-B), o1heap, stb, QuickJS and LZMA, and the repo carries none of their notices. Also
  stale: `history.md` §"History size" says "nothing rewrites history today" just above §"The shed of 2026-09-14".
- **swfrecomp-browser:** clear and nearly free of jargon. Two defects:
  1. It never links its own live page, `https://peerinfinity.github.io/swfrecomp-browser/recompiler/` (Pages is on).
  2. Its licence table has no Ruffle row, and it says "no third-party piece was added", yet Ruffle-derived ports
     ship as source in `recompiler/bundle/` and `recompiler/host/` (86 files mention Ruffle) and inside the host
     `.wasm` files.
- **Costs found in Archipelago-CC:**
  - Every seedling-wasm commit means a gitlink bump there.
  - A README-only diff does not meet the letter of the manifest-prose exemption, so `check-seedling-full-tier-owed.mjs`
    reds until it is discharged.
  - **A new file** in seedling-wasm reds `check-seedling-wasm-pins.mjs`, whose `TOP_LEVEL_FILES` and `DOC_FILES` are
    fixed lists.
  - Rewording a table row means editing `builds.json` `summary` fields and regenerating the table.
  - swfrecomp-browser's `README.md`, `LICENSE` and `licenses/` are hand-editable under its `$comment`. Archipelago-CC
    pins only `source.commit`, so a docs-only commit there costs it nothing.

| # | Ruling |
|---|---|
| D11c1 | **swfrecomp-browser: edit now, as a docs-only commit** (not deferred to R2). Add the live-page link and the SWFRecomp-CC Pages copy. Add a Ruffle row (plus the h263-rs and rust-flash-lso rows that A1 found) to the licence table, with the licence texts under `licenses/`. Correct the "no third-party piece was added" sentence. No rebuild; `source.commit` and `release.json` do not move. |
| D11c2 | **seedling-wasm licence: one README paragraph, no new file.** It says the game is Unlicense but each `.wasm` also contains the SWFModernRuntime runtime (MIT, with Ruffle-derived code) and third-party pieces, and links SWFRecomp-CC's `LICENSE`, `THIRD_PARTY_NOTICES.md` and `SWFModernRuntime/third_party/ruffle/` on `master`. Not at each build's recompiler commit: none of `344c85a16`, `746c39489` or `8e6ef0c35` has the Ruffle row, which S4 and A1 added later. It is outside the generated region, so `builds.json` and the pins gate are untouched. It rides the gitlink bump that R1 already owes (`a335206→ecc5eaf`, which owes the full tier anyway because the demo's md5 moved). |
| D11c3 | **Everything else in seedling-wasm stays as it is:** the table wording, the role legend, `pin-policy.md` and `history.md`, including the stale "History size" line. |

**Edit slice R4 (D11c1, D11c2), after A1 (landed `ab18c4dff`):**
- The maintainer's rulings above explicitly authorize these two commits in the sibling repos; no other file there is to be
  touched.
- **swfrecomp-browser:** README (the link line near the top; the licence section's sentence and new rows) plus
  `licenses/` copies of `SWFModernRuntime/third_party/ruffle/LICENSE-MIT*.txt`. Credit only what is in release 3
  (`344c85a16`): check the bundle and host sources for each Ruffle-family row before adding it.
- **seedling-wasm:** the README licence paragraph only. Before committing, run `seedling-wasm-readme.mjs --check`
  and `check-seedling-wasm-pins.mjs` read-only in a `git clone --shared` of Archipelago-CC `origin/main`, with the
  submodule at the new commit. Then send Archipelago-CC a note: the pending bump target moved from `ecc5eaf` to the new
  head, and the README diff is prose outside the generated region. If Archipelago-CC has already bumped to `ecc5eaf`,
  say so; the new commit then needs a bump of its own.
- **Done:** both commits are pushed, both gates are green read-only, the swfrecomp-browser live link resolves, and
  the Archipelago-CC note is delivered. Closeout as §10 "R4 closeout".

### R4 closeout (2026-11-28, session `cleanup-r4-sibling-docs-edits`)

**Done.** Two docs-only commits, both pushed forward-only. No other file in either sibling repo was touched.

- **swfrecomp-browser `main` `6c5b422` → `16a80c7`** (D11c1): `README.md` plus three new files under `licenses/`.
  - A live-page line near the top: `https://peerinfinity.github.io/swfrecomp-browser/recompiler/` (this release) and
    SWFRecomp-CC's copy `https://peerinfinity.github.io/SWFRecomp-CC/recompiler/`, noted as built from `master` at
    deploy time and so possibly newer. Both return HTTP 200.
  - The licence sentence now says that `THIRD_PARTY_NOTICES.md` at `344c85a16` missed the Ruffle-family code the build
    commit already contains, and that SWFRecomp-CC credited it later on `master`. It links that file and
    `third_party/ruffle/README.md`. The jxrlib clause is kept.
  - Three rows, each checked against release 3's tree before adding:
    - **Ruffle**: `SWFRecomp.wasm`, hosts, `bundle/`. 86 bundle/host sources mention Ruffle, and the
      `SWFRecomp/src` rows (verifier, `swf.cpp` shape model) exist at `344c85a16`.
    - **h263-rs**: hosts, `bundle/`. `bundle/runtime/src/actionmodern/video_codec.c` carries the deblock port, and
      both host `.wasm` files carry `video_codec` symbols.
    - **rust-flash-lso**: AVM2 host, `bundle/`. `bundle/runtime/src/avm2/avm2_amf.c` is present, and
      `avm2_amf0_*`/`avm2_amf3_*` symbols are in `graphics_host_avm2.wasm` only.
  - `licenses/ruffle-MIT.txt`, `h263-rs-MIT.txt` and `rust-flash-lso-MIT.txt` are byte copies of
    `SWFModernRuntime/third_party/ruffle/LICENSE-MIT*.txt`.
  - **Flag (stale inventory):** `release.json` was left untouched as the brief and D11c1 say. Its `files[]` list therefore
    still holds the old README md5/sha256 and omits the three new licence files. The precedent `6c5b422` re-ran
    `make_release.py` for its README edit, which rewrote only that inventory and `totalBytes`. Nothing reads these rows:
    Archipelago-CC pins `source.commit`, and `make_release.py` checks only `build.files`. A page-only
    `make_release.py` run would refresh them, so either R2 does it, or the maintainer can rule a one-line follow-up.
- **seedling-wasm `main` `ecc5eaf` → `e9d8769`** (D11c2): one paragraph appended to `README.md` §Licence, outside the
  generated region, with no new file. The game is Unlicense, but each `.wasm` also contains SWFModernRuntime (MIT,
  including Ruffle-ported code used under MIT) and third-party pieces. It links SWFRecomp-CC `master`'s `LICENSE`,
  `THIRD_PARTY_NOTICES.md` and `SWFModernRuntime/third_party/ruffle/`. All three exist on `master` (checked with
  `gh api`).
- **Gates, read-only, before the push:** a `git clone --shared` of Archipelago-CC `origin/main` **`b4f4093`** in the
  scratchpad, with `frontend/modules/flashPanel/wasm` holding `e9d8769`. `seedling-wasm-readme.mjs --check` reported
  OK, and `check-seedling-wasm-pins.mjs` reported **ALL PASS — 4 pinned builds, four views in agreement**. Nothing
  was written to `~/CC/Archipelago-CC` beyond `git fetch`.
- **Archipelago-CC note.** Its `origin/main` `b4f4093` still pins seedling-wasm at `a335206` (not yet bumped to `ecc5eaf`)
  and swfrecomp-browser at `6c5b422`.
  - **The pending seedling-wasm bump target moved from `ecc5eaf` to `e9d8769`.** One bump `a335206→e9d8769` covers
    R1's rebuild and this README paragraph. The `e9d8769` diff is prose outside the generated region, and
    `builds.json` and every build are unchanged. The full tier is owed anyway for R1's demo md5 move, as §10 R1
    says. Per the liaison's 2026-11-28 reply, Archipelago bumps once, to R4's head: js-24 does it after its p4h
    restore fix and P2. The head `e9d8769` goes to `user-decisions-liaison-7`, which forwards it. This session
    handed that send to the launching session, `repo-cleanup-discussion`.
  - swfrecomp-browser `16a80c7` is docs only (README + `licenses/`), with `source.commit` unchanged. Bumping it is
    optional and costs nothing against the pin.
- **Next:** R2 still waits for p4h to become the default. On the main track, S5 is next.

## 11. S4 closeout (2026-11-28, session `cleanup-s4-readme-getting-started`)

**Done.** Main repo `beb2daeee` (README, GETTING_STARTED draft, Ruffle attribution), `d62ed2bd0` (fixes from the
first two checks, component READMEs) and the closeout commit (bare-image fixes, check record, this section). History
repo `882fdf0` holds the three check reports at
`SWFRecomp-CC-history:SWFRecompDocs/plans/repo-cleanup-s4-checks/`.

### What changed

- **`README.md` rewritten:** what the project is (no broken-links apology); the FP32 goal with Ruffle's corpus as the
  instrument and `tools/flash-oracle/` as the oracle; dated headline results; live demos (gallery, in-browser
  recompiler, Seedling play page, swfrecomp-browser); a code map; the Ruffle and upstream-SWFRecomp relationships;
  the D4 note (`CLAUDE.md` is the agent manual; the session record is in the history repo).
- **Headline numbers, read fresh** (`corpus_status_diff.py 63ccc2516 WORKTREE`, 0 moves): 4,927 graded rows, 4,763
  pass, 131 rm, 33 failing. The published tables mix two runs, and the README says so: the five classic suites come
  from `46170120039` (`d387fcee5`), and from_avmplus + misc from the 2026-11-28 `full` run `46111106971`
  (`3dfab1277`). Only cleanup commits lie between them. Pixels: 564/701 (s30 `images=true`, 2026-11-27), from
  `PROJECT_STATE.md`.
- **`GETTING_STARTED.md` (new):** prerequisites, the recompiler build, `download_tests.sh avm1 avm2`, AVM1 `add` and
  AVM2 `hello_world` with `verify_output.py`, optional graphics mode (prebuilt Dawn or `build_dawn.sh`), where
  results and CI live, and a dated "last fresh-clone check" table.
- **Component READMEs rewritten** (`SWFRecomp/`, `SWFModernRuntime/`, `ruffle-tests/`). Gone: the 2025 quick starts
  (`git clone PeerInfinity/SWFRecomp`), the dead `swfrecomp.github.io` demo links, the 2025 feature tables and the
  "Ruffle AVM1 only" framing. They now carry source maps that match the tree, the three build modes, and the harness
  layout and statuses. `ruffle-tests/tests/swfs/_investigation/ENVIRONMENT_SETUP.md` (2026-02, stale paths) got a
  "superseded by GETTING_STARTED" banner.

### Deviation: Ruffle attribution (a brief delta, flag for the maintainer)

The README draft said "we copy no Ruffle code". That is **false**: about 30 runtime files (`avm2/` ×23,
`actionmodern/` ×3, `libswf/` ×2, `rendering/` ×1, `SWFRecomp/src/abc/` ×1) carry functions marked as ports of
Ruffle source. Examples: `f64_to_string`, the avmplus qsort, ByteArray, BitmapData, timers, the h263 deblock.
`THIRD_PARTY_NOTICES.md` had no Ruffle row. S4 added one, plus Ruffle's MIT text at
`SWFModernRuntime/third_party/ruffle/LICENSE-MIT.txt` (Ruffle is MIT OR Apache-2.0; we chose MIT to match `LICENSE`).
The README now says plainly that behaviours were ported. This is docs only, but it is a licensing statement, so
**The maintainer should confirm the MIT choice and the wording.** A per-file audit (which functions, which Ruffle commit) was
not done.

### The fresh-clone check (plan §3 S4 done-line)

| # | Session | Where | Guide | No-graphics `add` / `hello_world` | Graphics |
|---|---|---|---|---|---|
| 1 | `session_018CoDi3TqLnVixMvHy4vGuF` | cloud default env | `beb2daeee` | PASS / PASS | not run |
| 2 | `session_018CoDi6uNaspruPSt4SUSiF` | "SWFRecomp fan-out" env (Dawn preinstalled; used via `DAWN_INSTALL`) | `beb2daeee` | PASS / PASS | PASS / PASS |
| 3 | `session_018CoDi6ryUHMjHL2SEUoTxh` | **bare `ubuntu:24.04` Docker image** (92 packages at start) inside a Full-network cloud session | `d62ed2bd0` | PASS / PASS | PASS / PASS (Dawn downloaded per §6.2) |

- Checks 1 and 2 passed verbatim, but their images had preinstalled `-dev` packages. Check 2 traced the closure:
  **`zlib1g-dev` was a missing prerequisite**. The runtime links `-lz`, and the recompiler bundles its own zlib, so
  the build hid it. CI's ubuntu-24.04 runner image has it too. Check 3 ran with `zlib1g-dev`, `ca-certificates` and
  `curl` added, on a truly bare image, and needed no workaround.
- Other fixes from the checks: real first-run times (AVM1 about 40–45 s, AVM2 about 60–73 s, graphics about 50 s);
  the one expected GCC `-Wstringop-overflow` warning at `SWFRecomp/src/swf.cpp:292` (a false positive: `m` is
  `double[4][5]` and `sizeof(m)` is 160); the real expected output; the `flash-fix APPLIED` lines and the
  found/installed count; Dawn's `../dawn-install` vs the tarball MANIFEST's `~/CC`; Pillow through apt (PEP 668); a
  single "drop `sudo` if root" note; disk (about 350 MB, plus about 1 GB of apt packages).
- Not fixed (code or harness wording, outside a docs slice):
  - the `-Wstringop-overflow` false positive itself;
  - `download_tests.sh` printing its summary block twice;
  - `verify_output.py`'s missing-Dawn error, which names neither `DAWN_INSTALL` nor the prebuilt.
- The prebuilt Dawn download was NOT blocked in check 3. The 2026-09-28 classifier denial (memory
  `cloud-session-launch-cli`) did not recur when the task was a documented setup step.
- The delivery branches `fanout/s4-check-{nographics,graphics,bare}` are left on origin. Their reports are archived
  in the history repo, so S6 may delete them.

### No CI

Docs only. No code, CI or Pages path changed.

### Next slice

**S5: docs entry point and ARCHITECTURE** (§3 S5). `README.md` links `SWFRecompDocs/README.md`, which still lists 2025
content; S5 rewrites it and must add the ARCHITECTURE link to the README. Also open for the maintainer: confirm the Ruffle
attribution above. S6 is independent; S7 must still precede the next fan-out.

## 12. Ruffle attribution and first-build fixes (D12, the maintainer, 2026-11-28)

Ruled after S4 found Ruffle ports that nobody had credited (§11).

- **D12a:** Ruffle-derived code is used **under MIT** (Ruffle is MIT OR Apache-2.0). S4's README paragraph,
  `THIRD_PARTY_NOTICES.md` row and `SWFModernRuntime/third_party/ruffle/LICENSE-MIT.txt` stand.
- **D12b:** a **per-file attribution audit (slice A1) runs before S5**, because ARCHITECTURE describes the same code.
- **D12c:** A1 also fixes S4's three first-build defects:
  - the GCC `-Wstringop-overflow` false positive at `SWFRecomp/src/swf.cpp:292`;
  - `download_tests.sh` printing its summary twice;
  - `verify_output.py`'s missing-Dawn error not naming `DAWN_INSTALL`.

**A1: Ruffle attribution audit and first-build fixes.**
- Find every function or block ported from, or closely modelled on, Ruffle code. Don't rely only on the comments that
  say "port": also look for Ruffle-derived tables, constants and algorithms (e.g. `git grep -i ruffle` in
  `SWFModernRuntime/` and `SWFRecomp/src/`, then read each hit).
- Make every ported function's comment cite its Ruffle source file path. Add a commit ref where one is known.
- Add an attribution table, file → Ruffle source, to `THIRD_PARTY_NOTICES.md` or to
  `SWFModernRuntime/third_party/ruffle/README.md`.
- Comments and docs only for the attribution. The three D12c fixes are minimal code changes.
- **Done:** every ported function names its Ruffle source, and the table exists. The three D12c fixes are landed. A
  per-change graphics CI run passes with no pass→fail. Closeout as §12 "A1 closeout". Next slice line: S5.

### A1 closeout (2026-11-28, session `cleanup-a1-ruffle-attribution`)

**Done.** Main `ab18c4dff` (audit, D12c fixes), the results merge `ee08f1411`, and this closeout commit. CI: graphics
`categories=all`, run `46180085211`, success. `corpus_status_diff.py 6e3754929 WORKTREE`: 4,927 graded rows,
**0 moves** (4,763 pass, 131 rm, 33 failing). `git ls-files 'RUFFLE_*.md'` at the root is empty after the merge.

**The audit:**
- **Searched:** about 2,900 `ruffle` lines in 96 files, split across six parallel agents by file group. Each agent
  also checked its files' large literal tables against `~/CC/ruffle`.
- **Rule:** a row is code taken from Ruffle: its structure, constants, tables, shader text or method inventory.
  Behaviour references ("matches Ruffle", ordering semantics our own code implements) are not rows.
- **Result:** **165 rows in 63 files**:
  - 73 ports, 55 close models, 19 tables/constants, 9 shaders, 4 generated from Ruffle data, 5 mixed.
  - Each comment now gives the full Ruffle path (e.g. `core/src/avm2/globals/array.rs`), and the Ruffle commit where
    the comment had one. All 10 recorded hashes resolve in Ruffle.
- **Table:** `SWFModernRuntime/third_party/ruffle/README.md` (scope, method, sources outside ruffle-rs/ruffle). Linked
  from the `THIRD_PARTY_NOTICES.md` row and the README paragraph. The "about 30 files" count is replaced by 165 / 63.
- **Comment-only, checked mechanically.** For each changed source file, the comment-stripped text of HEAD and the
  worktree was compared. Only two files differ in code:
  - `swf.cpp`, the D12c fix;
  - `render_webgpu.c`, an existing `//` comment inside a WGSL string, now giving the full shader path.

**Flagged: near-verbatim or unattributed before A1** (attribution added, code untouched):
- `tag.c` `pass_scales[15]` (×2): Ruffle `swf/src/types/blur_filter.rs` `PASS_SCALES`, value for value.
  Unattributed.
- `object.c` `flash_hide_masks`: `core/src/avm1/property.rs` `VERSION_MASKS` for SWF 5–9. Unattributed.
- `action.c` `bitmapDataNoise`: close model of `core/src/bitmap/operations.rs` `noise` + `LehmerRng`. Unattributed.
- `action.c` `perlin_*`: near-verbatim `core/src/bitmap/turbulence.rs`. It credited only W3C before. Ruffle's file
  carries a **W3C copyright notice**, which is now reproduced above our copy, with its own `THIRD_PARTY_NOTICES` row.
- Already attributed but near-verbatim: the `action.c` Array.sort qsort (`core/src/avm1/globals/array.rs`) and
  `shape_hit_test.c` `winding_number_curve` (`render/src/shape_utils.rs`).

**Overturned in the brief / new facts:**
- **Not every port is Ruffle-repo code.** Three sources live in other repos:
  - `ruffle-rs/h263-rs` @ `8215bc7`: the `video_codec.c` deblock, line for line. MIT OR Apache-2.0, with its own
    copyright line.
  - `ruffle-rs/rust-flash-lso` @ `11a0836`: the `avm2_amf.c` wire format. MIT, Callum Thomson.
  - `ruffle-rs/jpegxr`: BSD-3. Nothing copied; we call the system libjxr in the same order.

  Each MIT crate's own licence text is now beside Ruffle's: `third_party/ruffle/LICENSE-MIT-h263-rs.txt` and
  `LICENSE-MIT-rust-flash-lso.txt`. Ruffle's single copyright line does not cover them.
- **D12c "summary printed twice" did not reproduce.** In an isolated run of `download_tests.sh avm1` the summary
  printed once. It came **before** the flash-fix lines, so check 2 read the run as two. Fix: `Done! Total` is now the
  last line. GETTING_STARTED says so, and no longer tells readers to expect the `-Wstringop-overflow` warning.
- **`-Wstringop-overflow`:** `memcpy(&m, &out, sizeof m)` still warns on GCC 13 -O3. An element-wise copy builds
  with 0 warnings. No pragma was needed.
- **Missing-Dawn error** (`verify_output.py`): it now names the path, whether `$DAWN_INSTALL` or the default chose it
  (`~/CC/dawn-install` for a `~/CC` clone), the prebuilt in GETTING_STARTED §6, `build_dawn.sh`, and the
  `DAWN_INSTALL` override.
- Generated `unicode_case_tables.h` and `avm1_native_table.inc` cite the Ruffle test golden they came from. Their
  generator scripts now write that line, so regenerating keeps it.
- Memory `ruffle-code-reuse-ruled-out` corrected. Only **linking** Ruffle crates was ruled out; ports are everywhere,
  including the WGSL filter/blend shaders that memory listed as "if ever revisited".
- **S5 and S7 ran in parallel and landed before this closeout** (§13, §14). S5's ARCHITECTURE already quotes A1's
  165 / 63 and links the table, so the numbers agree.

**Rule for new ports:** cite the Ruffle file path in the comment, and add a row to the table.

### Next slice
S5 and S7 are done (§13, §14), so the next slice is **S6** (branch and worktree prune, §3 S6). Open for the maintainer: the
seedling-wasm `p4f-rebuild` delete (§10 R1).

## 13. S5 closeout (2026-11-28, session `cleanup-s5-docs-index-architecture`)

**Done.** One docs-only commit (this section included). No code, CI or Pages path changed, so no CI run.

### What changed

- **`SWFRecompDocs/README.md` rewritten as an index.** Start here (root README, GETTING_STARTED, ARCHITECTURE,
  `PROJECT_STATE.md`, `NO_GO_REGISTER.md`, `BACKLOG.md`); the live plans, playbooks and arcs (with `plans/README.md`
  as the full plan index and `tools/coord/` for fan-out tooling); current guides, with the six 2025 design guides
  listed separately as historical; all of `reference/`; `specs/`; `merge/` and `upstream-comparison/`; pointers into the
  harness, the oracle and the Ruffle attribution table. **One** link to `PeerInfinity/SWFRecomp-CC-history`; the
  `status/`, `prompts/`, `games/` and `deprecated/` stubs are named, not linked. Dropped: the dead
  `swfrecomp.github.io` demo link, the history-repo links to 2025 status and plans, and the "see upstream for
  licensing" line (it now says MIT, as the repo).
- **`SWFRecompDocs/ARCHITECTURE.md` (new)**, for Ruffle developers: §1 pipeline (whole-program AOT, child movies
  recompiled and linked, AVM1/AVM2 per SWF); §2 recompiler (AVM1 and AVM2 emission shapes, recompile-time verifier
  and VerifyError stubs, libtess2 tessellation with earcut kept for morphs, the three emission options); §3 runtime
  (AVM1 `action.c` and neighbours, refcount + tick-boundary mark-sweep backstop, action queue, goto replay; AVM2
  core, startup order, class library, between-ticks GC, the Flixel intrinsic; `libswf/` file roles; renderer and
  audio; the three builds; the in-browser recompiler); §4 harness, CI and the FP32 oracle; §5 a Ruffle-vs-us design
  table and the costs; §6 Ruffle-derived code per D12 and the A1 table.
- **Every claim was checked against the tree** (generated C of `avm1/add` and `avm2/hello_world`, `verify_output.py`'s
  source lists and defines, file headers, `object.c`/`avm2_gc.c` config, the A1 table) and, for Ruffle-side claims,
  against `~/CC/ruffle` (e.g. AVM2 verification is lazy: `Method::verify` on first run). Stale facts found in older
  docs and not repeated: `action.c` is ~90k lines, not ~50k (CLAUDE.md, SESSION_START_GUIDE); `action.cpp` is ~3k,
  not ~2k; `tag.c` and `tag_stubs.c` are compiled in **both** harness modes (memory `key_architecture_notes` said
  graphics = `tag.c`, no-graphics = `tag_stubs.c`; fixed); `SWFRecomp/tests/` is not run by CI except two WASM link
  builds (SESSION_START_GUIDE still names the deleted "SWFRecomp CI"/"Run All Tests" workflows; left for a later
  docs pass, not in S5 scope).
- **`OVERVIEW.md`**: the 2026-11-26 banner became an explicit SUPERSEDED banner pointing at `PROJECT_STATE.md`,
  `NO_GO_REGISTER.md` and `ruffle-tests/results/`, plus one-line "superseded" notes under "Suite Summary" and "Where to
  Focus". The body is kept as a dated log.
- **Root `README.md`** links ARCHITECTURE from the code-map row, after the one-line pipeline, and from the Ruffle
  paragraph (to §5).
- **New `SWFRecompDocs/scripts/check_links.py`** (documented in `scripts/README.md`): checks relative links and
  `#anchors` (GitHub slugs), skips external links, exits 1 on a break. A negative test (a missing file and a missing
  anchor) reports both as BAD.

### Link check (plan §3 S5 done-line)

```
$ python3 SWFRecompDocs/scripts/check_links.py README.md            → 26 relative links checked, 0 broken; 19 external skipped
$ python3 SWFRecompDocs/scripts/check_links.py SWFRecompDocs/README.md        → 57 checked, 0 broken; 2 external skipped
$ python3 SWFRecompDocs/scripts/check_links.py SWFRecompDocs/ARCHITECTURE.md  → 27 checked, 0 broken; 1 external skipped
$ python3 SWFRecompDocs/scripts/check_links.py ruffle-tests/tests/swfs/_investigation/OVERVIEW.md → 16 checked, 0 broken
```

The external links in the two new docs (history repo, `SWFRecomp/SWFRecompDocs`, Dawn) return HTTP 200.

### Notes for the maintainer

- The plan has **no "A1 closeout" section** yet, although A1 landed in `ab18c4dff` (§12 asks for one, with a
  per-change graphics CI run). S5 used the A1 table and commit message as the record and did not write A1's closeout.
- ARCHITECTURE §5 is the page a Ruffle developer is most likely to dispute. Its Ruffle column states only what was
  checked in the local Ruffle checkout or is well known (interpreter, `gc-arena`, lyon, pluggable renderers, lazy
  verification).

### Next slice

**S6: branch and worktree prune** (§3 S6), protecting p4h's things per D11e (the `SWFRecomp-CC-p4h` and
`SWFRecomp-CC-p4h-rc1` worktrees, seedling-wasm's `p4h-main` and `p4h-rc1`) and the `seedling-wasm-leak` branch (§3 S6)
until an Archipelago-CC session says which it still needs. **S7: the SWF review with the maintainer**
(§3 S7), which must still precede the next fan-out.

## 14. S7 closeout (2026-11-28, discussion + execution session `cleanup-s7-swf-whitelist`)

**Done:** `git ls-files -ci --exclude-standard -- '*.swf'` is empty in both repos, and the coordinator template no
longer tells a session to `git add -f` a SWF. Nothing was untracked, so there was no CI run.

### Inventory (read-only, before the rulings)
- **Main repo: 585 SWFs, about 1.19 MB.** One fewer than S2's 586, because the n-exec-order fixture moved in S2b.

  | Group | SWFs | Bytes | Rule before S7 | Generator |
  |---|---|---|---|---|
  | `ruffle-tests/tests/swfs/regression/` | 389 in 347 dirs | 815 KB | `regression/*/*.swf` | 322 dirs in-dir (Python, MTASC, mxmlc); 25 s27–s30 dirs have none in the dir (the generator is in the history-repo report or a `GENERATOR.txt` pointer) |
  | `docs/examples` | 168 | 346 KB | `docs/examples/**/test.swf` | all, `SWFRecomp/tests/*/create_test_swf.py`; served as committed by `deploy-pages.yml` |
  | `demos/` | 10 | 7.7 KB | `demos/**/*.swf` | all |
  | `docs/injector` | 2 | 3.5 KB | `docs/injector/**/*.swf` | byte copies of `demos/ruffle-editor/wrapper_as{2,3}.swf` |
  | `_rando` | 5 | 2.6 KB | `_rando/**/*.swf` | MTASC `.as` |
  | divergence gates and tracer | 7 | 3.6 KB | two rules | `.swfml` / `.as`, `build_tracer.sh` |
  | `tools/flash-oracle` capture and probes | 4 | 6.6 KB | **none (force-added)** | `capture/build.sh`, `TickProbe.as` |
  | `docs/recompiler` | 0 | n/a | `docs/recompiler/*.swf` (dead since `124f9e52f`) | n/a |

- **History repo: 191 SWFs, 911 KB.**
  - 190 force-added fan-out fixture and probe SWFs in `session23`–`session30-fanout-reports`. 119 are byte copies of a
    main-repo tracked SWF, and 14 have no generator beside them.
  - 1 (n-exec-order) already had its S2b rule.
- **Origin and licence:**
  - Every tracked SWF in both repos is ours: no game SWF and no Flash binary.
  - No main-repo SWF is a byte copy of any of the 5,088 local upstream corpus SWFs.
  - Three history-repo SWFs are byte copies of OSS upstream tests: Ruffle `avm1/tab_ordering_properties_tab_index_edge_case`
    (s29 `tab_edge_corpus.swf`), and Gnash `misc-ming.all/EmbeddedFontTest` twice (s30 `smalltext_on.swf`).
  - Embedded fonts are synthetic, or OSS fonts taken from corpus SWFs or the system: Bitstream Vera, Noto Sans, DejaVu Sans.
  - The exception is the history-repo s30 `ypen_scope_probe`, which embeds **Arial** outlines copied from Ruffle's
    `text/style_changes_in_html` (Ruffle ships them). The maintainer kept it.
  - Outside the SWF scope, for the record: `SWFRecomp/tests/graphics/define_edit_text/04B_03__.TTF` (freeware pixel
    font, by way of Seedling) is tracked.

### Rulings (the maintainer, 2026-11-28)
1. Main-repo groups regression, docs/examples, demos, docs/injector, `_rando`, gates and tracer: **keep all**
   under their existing rules.
2. The 4 Flash-oracle SWFs: **keep**, and add the allow rules `!tools/flash-oracle/capture/*.swf` and
   `!tools/flash-oracle/probes/*/test.swf`.
3. The history repo's 190: **keep**, and make the `.gitignore` allow those paths, so that committing there works with a
   plain `git add`. The rule is `!SWFRecompDocs/plans/session*-fanout-reports/**/*.swf`. It is an open glob, so future
   session dirs are covered too.
4. Delete the dead `!docs/recompiler/*.swf` rule. The done-check is scoped to SWFs
   (`git ls-files -ci --exclude-standard -- '*.swf'`). Unscoped, it lists 15 vendored SDL3 files (`*Config.cmake`, shader
   `*.hlsl`) that SDL's own nested `.gitignore` ignores. Those are left untouched.

### What changed
- Main `.gitignore`:
  - the dead rule is gone;
  - the two oracle rules are added;
  - a policy comment (never `git add -f` a SWF; a new location gets its own rule in the same commit; the check).
- History `.gitignore`: the header comment now gives the check, and the fan-out session-dir allow rule is added.
- `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md:80`:
  - Old: "`git add -f` the `.swf` fixtures".
  - New: stage the SWFs by name with a plain `git add`. Never `-f`. Which paths are covered in each repo. What to do
    when `git add` says a path is ignored (move it under `regression/`, or add a `!path` rule in the same commit and name
    it). The `-ci` check before pushing.
  - No other tracked brief, template or playbook said to force-add SWFs. The archived s23–s30 reports and the s30
    coordinator prompt in the history repo still say so, but they are records and were left as they were (forward-only).
- Checked:
  - with `git check-ignore`, new SWFs at `session31-fanout-reports/.../test.swf`, `tools/flash-oracle/probes/<new>/test.swf`
    and `tools/flash-oracle/capture/*.swf` are allowed;
  - `git status` showed no previously ignored local SWF becoming untracked-visible in either repo.

### Next slice
S6 (branch and worktree prune, §3 S6) is unchanged. S7 no longer blocks the next fan-out.

## 15. S6 closeout (2026-11-28, session `cleanup-s6-branch-worktree-prune`)

**Done.** `git worktree list` shows the main tree plus the three held worktrees; `git branch` lists `master` and
`seedling-wasm-leak`; origin has `master`, `ruffle-test-results` and `ruffle-image-results` only. The tree was quiet
(no cleanup or fan-out session busy; `origin/master` head `68cfbc293`). No CI: nothing tracked changed.

### Worktrees (4 removed, 1 pruned, 3 held)
- **Removed** with plain `git worktree remove` (no `--force`): `SWFRecomp-CC-frameleak` (`344c85a16`),
  `SWFRecomp-CC-frameleak-p4f` (`3dba9ba19`), `SWFRecomp-CC-p4e` (`bdf734c46`), `SWFRecomp-CC-rebuild` (`4c450f076`).
  All four had an empty `git status --porcelain`, and no process had its cwd in any of them.
- **Pruned:** the dead scratchpad worktree `wt-browser` (`git worktree prune`).
- **Unlanded commit found: one, and its content is on master.** `3dba9ba19` (frameleak-p4f, detached on
  `4c450f076`) was the build-only commit for the fix-only p4f Seedling rebuild. Every added line of it is in
  `avm2_class.c` on master, which landed separately as `c1fa89bc2`. Archipelago-CC's plans cite it as provenance
  (`seedling-wasm-rebuild-r2-plan.md`, `seedling-js-substrate-plan.md`). Nothing pins it. It is now unreachable,
  so a `format-patch` copy was kept.
- **Residue** (304 MB, nothing deleted): `~/CC/SWFRecomp-CC-local-residue/s6-worktrees/`, with a `README.md`:
  - `frameleak-p4f/0001-*.patch`: the `3dba9ba19` patch;
  - `p4e/docs2-examples/`, `rebuild/docs2-examples/`: the gitignored Seedling demo build outputs (p4d, p4e, p4ectl,
    p4f, original, each also as a `_ruffle` variant).
  The other ignored files (`SWFRecomp/build*`, `Recompiled*`, `__pycache__`) can be rebuilt, so they went with the
  worktrees.
- **Held (D11e / js-24 via `user-decisions-liaison-7`):** `SWFRecomp-CC-p4h`, `SWFRecomp-CC-p4h-rc1`,
  `SWFRecomp-CC-wasm-leak`. They were not inspected or touched. **Re-ask trigger: Archipelago-CC's P2 (the p4h
  default flip) has landed.**

### Local branches (291 deleted)
- 288 deleted with `git branch -d`, which refuses unmerged branches.
- 3 unmerged branches were deleted with `-D`, on the maintainer's explicit word for each:
  - `claude/explore-repository-files-011CUq1NmiHuuom4iGjkCrf1` (`77a8c8d2a`, 2025-11-05, repo-access notes);
  - `t5-iso-base` (`dce1e5bec`) and `t5-iso-v1` (`51a337d5d`), the July tranche-5 CI isolation arms.
- **Brief delta:** §3 S6 counted `seedling-wasm-leak` among the unmerged branches, but it is 0 commits ahead of
  master, so it is merged. It is kept only because of the D11e hold, and `-d` would delete it at re-ask time.

### Remote branches (11 deleted, the maintainer's rulings)
| Branch | Last commit | State | Why it could go |
|---|---|---|---|
| `claude/swfrecomp-loaded-shell-phase2-ay014w` | 2026-11-23 | 3 ahead | s26 worker; patch and report in the history repo `session26-fanout-reports/` |
| `claude/w2-avm1-leftovers-land-tr2wbq` | 2026-11-24 | 2 ahead | s27 worker; archived |
| `claude/w2-flash-stroke-width-ebd9iq` | 2026-11-25 | 2 ahead | s28 worker; archived (3 patch variants) |
| `claude/w2-netstream-flv-screen-iv54cy` | 2026-11-22 | 1 ahead | s25 worker; archived |
| `claude/w2-textformat-ctor-7ashd0` | 2026-11-22 | 1 ahead | s24 worker; archived |
| `claude/w3-enterframe-root-goto-io887d` | 2026-11-26 | 1 ahead | s28 worker; archived |
| `fanout/s4-check-{bare,graphics,nographics}` | 2026-11-28 | 1 ahead each | S4 checks; archived (§11) |
| `lowq-fixes` | 2026-11-26 | merged | fully landed |
| `t5-iso-v1` | 2026-07-27 | 2 ahead | July isolation arm; `loader-arc.md` cites its run IDs, which still resolve |

The `git push origin --delete` was not blocked by the permission check.

### Next slice
**R2, plus the P2 re-ask for the held worktrees and `seedling-wasm-leak`.** Both wait for Archipelago-CC's P2.

## 16. Blind review and its fixes (D13, the maintainer, 2026-11-28)

**The review:**
- The session `blind-review` was launched from the local Ruffle checkout (`~/CC/ruffle`), so it had no SWFRecomp-CC
  `CLAUDE.md` or memory loaded. It read fresh public clones as a Ruffle developer would, at SWFRecomp-CC `7540a7ad3`.
- Report: `SWFRecomp-CC-history:SWFRecompDocs/plans/repo-cleanup/blind-review-2026-11-28.md` (history `d7f16ca`).
- Verdict: serious and well documented, with exemplary attribution (the ports it spot-checked are correct). Blocking:
  - **B1:** pre-oracle "Ruffle golden is wrong" entries in `RUFFLE_VS_FLASH_DIFFERENCES.md`. `native_objects_swf6`
    was confirmed wrong (Ruffle's Flash golden itself says `undefined`).
  - **B2:** no correction was ever sent upstream.
  - **B3:** the README totals don't match the results table (`from_shumway/avm1` is missing, and `regression` is mixed
    in).
- The confusing and polish items are in the report §3.

**Rulings:**

| # | Ruling |
|---|---|
| D13a | **Audit B1 with the FP32 oracle (slice B1).** Every entry is capture-backed, corrected or removed. The cross-suite policy docs move out of `avm1/_investigation/`. |
| D13b | **Upstream reports live IN THIS REPO with an index page (slice U1).** Nothing is filed at `ruffle-rs/ruffle`. |
| D13c | **One docs slice now (slice D1)**, in parallel with B1. |
| D13d | **All four extras:** the swfrecomp-browser root redirect, the sibling openers and moving `docs2/` out (all in D1), plus a CI-generated SWFRecomp-vs-Ruffle comparison (slice C1). |

**Slices:**
- **B1: the RUFFLE_VS_FLASH oracle audit (local; the FP32 projectors never leave this machine).**
  - Run every `RUFFLE_VS_FLASH_DIFFERENCES.md` entry through `tools/flash-oracle/`.
  - Mark each entry **capture-backed** (with the capture path), **corrected**, or **removed**.
  - If a "keep Flash-correct" decision turns out wrong, fix the runtime to match FP32, add a `flash_fixes/` entry if
    the Ruffle golden is the wrong one, and run per-change CI (`categories=full` if AVM2 is touched).
  - In `ACCEPTED_DIFFS.md`, `RUFFLE_COMPAT_TWEAKS.md` and `FLASH_BUGS_REPLICATED.md`, mark claims that have no capture
    as unverified. Don't re-audit those three.
  - Move the four policy docs to `ruffle-tests/policy/`, with stubs. Update the `CLAUDE.md` §"Documenting Accepted
    Diffs" paths, the referencing files and the memories.
  - **Done:** no entry lacks a verdict, `native_objects_swf6` is fixed, the docs have moved and the links pass
    `check_links.py`, and CI passes with no pass→fail.
- **D1: docs fixes from the review (now, in parallel with B1).**
  - Reconcile the README headline with `ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md`: include
    `from_shumway/avm1`, and report `regression` separately from the upstream corpus.
  - Update the stale facts in `CLAUDE.md`.
  - Add `SWFRecompDocs/GLOSSARY.md`, linked from the README.
  - Add a README "Known limitations" section: no run-time loading of SWFs that weren't recompiled, WebGPU required,
    Chromium 137+ with JSPI and the 110 MB clang download for the in-page compile, and the Flixel fast paths.
  - Pages landing (`docs/index.html`): name it SWFRecomp-CC, drop "near-native" and "forever", and describe the
    in-page compile.
  - Pin the Ruffle version in `docs/demo.html`.
  - Add a root `index.html` redirect in swfrecomp-browser, and one-line openers in swfrecomp-browser and
    SWFRecomp-CC-history. **seedling-wasm is untouched**, since every commit there costs an Archipelago bump.
  - Move the tracked `docs2/` to the history repo (D13d). It remains a local-only tree.
  - Deploy Pages and check that the Deploy step ran.
  - **Leave the four policy docs' paths alone;** B1 moves them.
  - **Done:** the README totals equal the table, and the links pass. Pages is deployed and the swfrecomp-browser root
    no longer 404s.
- **U1: upstream reports with an index, after B1.**
  - For each capture-backed correction (`flash_fixes/` plus the B1 entries ruled "Ruffle golden wrong"), write one
    report under `ruffle-tests/upstream-reports/`: the test, Ruffle's golden, the FP32 capture, the diff, and the
    capture method.
  - Add an index page there, linked from the README and from each `flash_fixes` entry.
  - Nothing is filed upstream.
  - **Done:** every capture-backed correction has a report, and the index lists them all.
- **C1: CI-generated SWFRecomp-vs-Ruffle comparison, after D1.**
  - CI publishes a current comparison across all suites, AVM1 and AVM2. For each row: our verdict, Ruffle's
    `known_failure` state from `test.toml`, and the FP32 status where `flash_fixes` or captures exist.
  - It replaces the May 2026 `RUFFLE_COMPARISON*.md` snapshot in `ruffle-tests/results/`.
  - It must follow S3's results-merge rule.
  - **Done:** a full CI run publishes it, the README links it, and the old snapshot is retired.

### D1 closeout (2026-11-28, session `cleanup-d1-docs-fixes`)

Main repo commits: `a86c97c1c` (results index), `e5c21a850` (README, CLAUDE.md, glossary), `50e28deef` (`docs/`),
`640a14636` (docs2 move), and this closeout. Sibling commits: swfrecomp-browser `22639e8`, SWFRecomp-CC-history
`7957e24`.

**Overturned: the review's B3 diagnosis (brief §Task 1).**
- `from_shumway/avm1` was never missing from the README. It is a subdirectory of `from_shumway`, and
  `from_shumway`'s results file already holds those 47 tests inside its 229.
- The table's **Total row double-counted them**, so 4,974 was the wrong figure and the README's 4,927 was right.
  This is the trap in memory `corpus-denominator-double-counts-nested`.
- **Fix, at the generator.** `scripts/generate_results_index.py` now marks every nested results dir "(inside
  <parent>; not added to Total)" and leaves it out of all three totals. It also adds an "Upstream corpus" row that
  excludes `regression`.
- The four `RUFFLE_RESULTS*.md` files were regenerated from the tracked JSONs in a clean worktree. A local run picks
  up about a dozen untracked nested `_results` dirs and must not be committed.
- This touches `scripts/`, beyond the brief's docs-only scope, but it is CI result processing, not runtime code.
  The next CI run regenerates the same totals.

**README.**
- Upstream corpus: 4,416 of 4,580 pass, 131 rm, 33 failing.
- `regression` is reported separately: 347 of 347.
- The combined Total, 4,763 of 4,927, equals the table's Total row.
- Source: run `46180085211` at `ab18c4dff` (avm1, avm2, from_gnash, from_shumway, regression) plus the full run
  `46111106971` at `3dfab1277` (from_avmplus and the nine small suites). The rows were read fresh from the per-suite
  JSONs.
- New "Known limitations" section: AOT-only loading, WebGPU, Chromium 137+ with JSPI plus the 110.7 MB clang for the
  in-page compile, and the Flixel fast paths (`AVM2_NO_INTRINSICS=1` for like-for-like perf).
- The CLAUDE.md invitation now says it is the agents' manual and names the human-facing docs.
- The `docs2/` code-map row is gone.

**CLAUDE.md (facts only).**
- Current Focus is now the full corpus against FP32.
- AVM1 is ~795 and AVM2 ~1350.
- The Ruffle-tests line says ~4,580 upstream tests plus ~350 regression, and names both results JSONs.
- The "115 hand-written tests" line (vs "158 + 59" a few lines up) was outside the brief and is left for whoever
  next owns CLAUDE.md.
- Line ~148's "Ruffle's own behavior" framing is B1's.

**Glossary.** `SWFRecompDocs/GLOSSARY.md` covers people and authority, sessions (sN, fan-out, coordinator, wave,
ladder, slice, closeout), plan labels (D-numbers, the slice letters, P2), and results terms (golden, rm, eff, KF, TP,
FP32, `flash_fixes`, modes, regression, memories). It is linked from the README and the docs index.

**Pages.**
- `docs/index.html`: renamed SWFRecomp-CC, and "forever" and "near-native" are gone. The in-page compile is described
  as in the README.
- **Also found:** the index's "GitHub Repository", "Documentation" and "SWFModernRuntime" links pointed at UPSTREAM
  SWFRecomp. They now point here, with an "Upstream SWFRecomp" credit link.
- `docs/demo.html`: both loads now use `@ruffle-rs/ruffle@0.8.0` (the stable release of 2026-11-19, next to the
  local Ruffle checkout `0ddd12b6a` of 2026-11-20) through a single `RUFFLE_VERSION` constant. The panels read
  "Ruffle 0.8.0".
- The review suggested labelling a nightly. The stable release is reproducible and has a version name.
- Deploy run `46188053674` (`640a14636`): the "Deploy to GitHub Pages" step = success.
- curl: `/` 200 with `<h1>SWFRecomp-CC</h1>`; `/demo.html` 200 with `RUFFLE_VERSION = '0.8.0'`;
  `swfrecomp-browser/` 200, redirecting to `recompiler/` (200).

**Siblings.**
- swfrecomp-browser got a root `index.html`, a meta-refresh plus `location.replace` that keeps the query and hash,
  and a one-line README opener. `release.json` is untouched.
- `make_release.py` (R2's tool) only rebuilds `recompiler/`, so the root redirect survives release 4. Its manifest
  comment's "hand-edited" list now names the redirect. The `files[]` inventory refresh still waits for R2.
- The history repo got a README opener and a Layout row for `docs2/`. seedling-wasm is untouched.

**docs2.**
- The 16 tracked files (1.1 MB, including the `wasm-mp3-loading` demo) were copied with `git ls-files` and
  `cp --parents`. Mode, blob and path were checked identical (`git ls-files -s`) before `git rm -r --cached`.
- `demo.wasm` needed `git add -f` in the history repo, because of its `*.wasm` ignore.
- `.gitignore` now ignores all of `docs2/`, replacing 12 per-path lines.
- The local tree is intact: `index.html`, `demo.html` and the examples are still on disk.
- The four scripts that write or serve docs2 (`deploy_wasm_avm2.sh`, `rebuild_docs2_demos.sh`,
  `build_wasm_probes.sh`, `serve.py`) note the bootstrap. The two main scripts print a NOTE when `docs2/index.html`
  is missing.
- `building-docs2-demos.md` and PROJECT_STATE §13 say the same.
- The other ~190 `docs2` mentions are tools and docs that use the local tree. They stay correct.

**Link check:** `check_links.py` on README, SWFRecompDocs/README, GLOSSARY, ARCHITECTURE, CLAUDE.md,
building-docs2-demos and PROJECT_STATE gives 0 broken. The new external links return 200.

**Process note:** a stray `git stash` in this shared tree was popped at once. It held only this session's
generator edit, so no peer hunks were touched.

### Next slice

**C1: the CI-generated SWFRecomp-vs-Ruffle comparison** (§16). B1 is still running, and U1 follows it. C1 should
reuse `generate_results_index.py`'s nested-row rule (`nested_in`), so its totals don't double-count either.

### B1 closeout (2026-11-28, session `cleanup-b1-rvf-oracle-audit`)

**Result:** every `RUFFLE_VS_FLASH_DIFFERENCES.md` heading has a verdict. The audit is
[`ruffle-tests/policy/B1_RVF_AUDIT.md`](../../ruffle-tests/policy/B1_RVF_AUDIT.md), which has the per-entry and
per-test tables. Each entry in the doc also carries a `B1 audit` line.

- **66 headings:** 53 capture-backed, 6 corrected, 4 removed, 1 unverified, and 2 sub-sections.
- **Re-run through FP32 (LNX 32,0,0,465):**
  - the 22 tests named by the pre-oracle entries, plus `global_instance_decls`;
  - all 30 `from_shumway/fuzz/*` rows;
  - 170 tests named by the s26–s30 entries: 159 traces, 112 images, plus 11 regression fixtures.
- **Trace match:** 147 of the 159 later traces are byte-identical to the graded golden. The other 12 are harness
  limits: mouse or typing input, host paths, overrun past the cut, and host libm.
- **Image match:** every swapped image golden that was re-graded equals FP32. The six non-LAYER blend and layer-group
  swaps need `--screen`; all six give 0 channels. The FP32-vs-Ruffle-golden counts also reproduce s28 lowq-recapture's
  table exactly.
- **Local mirror:** it was missing 45 image swaps. CI applies them on every download; locally, run
  `apply_flash_fixes.py`. The audit graded after applying them.

**Corrected.** These pre-oracle claims were wrong; FP32 == Ruffle's `output.txt`:
- `native_objects_swf6`: the runtime was already fixed in s29, but the top entry was stale (the review's B1 finding).
- `xml_attributes_read` (for-in order).
- `mcl_replace_root_swf7_to_swf{5,6}`: FP32 prints `rest=`.
- `bitmap_filters`: FP32 prints the default angle `44.9999999772279`. **Runtime fix:** `AVM1_FILTER_DEFAULT_ANGLE_DEG`
  in `action.c`. The row was a pass only through the epsilon; it is now byte-identical to FP32.
- `global_proto_decls*` / `global_instance_decls`: the claim was inverted. The golden IS Flash and the gap is real
  (NO-GO L). The three `output.flash.txt` files were our own output labelled as Flash (2026-04); they are now FP32
  captures, and `GLOBALS_ALIGNMENT_PLAN.md` is marked REFUTED.
- The "image reference semantics" note: `expected.png` is not always Flash.

**Removed (obsolete):**
- `stage_object_enumerate`;
- the already-resolved SetTarget, string-compare and `globals_swf5` entries, each now FP32-confirmed.

**Unverified:** none now. `avm2/bitmapdata_applyfilter_destpoint_edges` throws #1009 in the image wrapper, but the
follow-up captured it with the new direct-mode screenshot: 0 channels off the golden.

**Captures:** `ruffle-tests/policy/captures/b1/` (23 traces).

**U1 input:** `B1_RVF_AUDIT.md` §"Capture-backed 'Ruffle golden is wrong'" lists:
- the 100 `flash_fixes` entries;
- 18 image rows whose upstream golden FP32 disproves, with no swap;
- `loader_load` / `bom`, whose order is not reproducible.

**Docs moved:**
- The four policy docs are now in `ruffle-tests/policy/`, with one-line stubs at the old `avm1/_investigation/` paths.
- Path-qualified references were rewritten in 21 files, as were relative links, `image_triage.py`'s disposition paths,
  the `CLAUDE.md` §"Documenting Accepted Diffs" text and paths, and the `ignored_tests.txt` rule text.
- Bare-name mentions (about 90 files) still resolve through the stubs.
- `check_links.py` over every touched `.md`: 164 links, 1 broken, and that one is a pre-existing code snippet in
  `ACTION_QUEUE_PLAN.md`.
- Memories updated: `triage-check-accepted-diffs-first`, `flash-over-ruffle-ruling`, `parallel-fanout-wave-pattern`.

**Unverified markers:** entries citing no FP32 capture are marked "unverified (pre-oracle)": 16 in
`ACCEPTED_DIFFS.md`, 3 in `RUFFLE_COMPAT_TWEAKS.md` and 4 in `FLASH_BUGS_REPLICATED.md`. They were not re-audited.

**Follow-up (the maintainer, same day): the other three docs' markers tested too.** All 23 were run through FP32; the
table is in `B1_RVF_AUDIT.md` §"Follow-up".
- **Refuted:**
  - the four `date` ACCEPTED_DIFFS entries. With `TZ=NPT-5:45`, FP32 reproduces every golden line except the current
    time, so `date` is un-ignored as a real gap (46 lines);
  - the RUFFLE_COMPAT_TWEAKS Matrix3D tolerance and String-receiver bound-method entries: FP32 == golden, and we
    only matched Ruffle. Matrix3D is now FIXED: `recompose` uses full 4x4 products (NaN propagation), and
    `matrix3d_recompose_edge_cases` is byte-identical to FP32. Bound methods need an avmplus source read. `date` is a
    port of Ruffle's AVM1 date arithmetic (about five mechanisms).
- **Obsolete (now passing):** `array_sort` ×2, `movieclip_getbounds`, `native_subclasses`, and the
  `hittest_shapeflag` drawing-API entry.
- **The golden is not Flash:** `visual/video/colorconversion/h263` (Linux == Windows == screen; U1 candidate) and
  `masks` ×2.
- **Capture-backed:** the text field "+1 px" tweak is Flash behaviour; all four FLASH_BUGS_REPLICATED entries; the
  typed-runs row with `--type`.
- **New tool:** `tools/flash-oracle/direct_shot.py`.
- **Still out of reach:** mouse injection, viewport scale, host fonts.

**CI:** one graphics `categories=full` run covering B1 and the Matrix3D fix, after C1's full run and its results
merge. (An `all` run, 46193551832, was cancelled so that one full run grades both.)
Result: run **46193817906** (graphics, `categories=full`, at `0ffde6a2e`) is green. `corpus_status_diff.py
0ffde6a2e WORKTREE` over 4,931 tests: **0 regressions**, 0 gains, and 1 other move,
`avm2/matrix3d_recompose_edge_cases` `ruffle_matched` → pass. `date` stays `output_mismatch` and now counts in the
filtered tables. `git ls-files 'RUFFLE_*.md'` at the root is empty. The run ID and results are
recorded below once it completes.

### Next slice

**U1: upstream reports with an index** (§16). Its input is `B1_RVF_AUDIT.md`'s U1 section.

### C1 closeout (2026-11-28, session `cleanup-c1-ci-ruffle-comparison`)

**Done.** `ruffle-tests/results/RUFFLE_COMPARISON.md` is now written by CI on every publishing run. Commits: `c0386d0b3`
(generator, snapshot, CI wiring, retirement), results merge `17a37a763` (publish `5bb30b6b3`), and `299305a4c` (README
and `flash_fixes/README.md` links). This closeout is the last commit.

**Design.**
- **Axis.** The comparison covers the trace verdict only. Image comparisons are a separate track with their own
  baseline, and they never gate pass or fail.
- **Per row** (every top-level upstream suite, AVM1 and AVM2):
  - **Ours:** `pass`, `rm` or `fail`, from `results_graphics.json`. The fail cell carries the status.
  - **Ruffle:** read the way Ruffle's own runner reads `test.toml`.
    - *passes*.
    - *KF*: the top-level `known_failure`, in all three `KnownFailure` shapes (`true`, `.ruffle_check = false`,
      `.panic`), or the KF of the graded subtest. The graded subtest is chosen with the same rule as
      `verify_output.resolve_expected_filename`: none if `output.txt` exists, otherwise the highest version.
      `<test>__<variant>` allow_networking rows use their own variant.
    - *doesn't run*: `ignore = true`, or no `test.toml`. `regression_tests.rs` discovers tests by `test.toml`.
    - The notes column also shows panics, `required_features` and image KF.
  - **FP32:**
    - *golden fixed*: a trace-axis `fixes.json` entry whose `.upstream` file is present on the run, so the fix was
      really applied (not merely listed);
    - otherwise the s28 trace-provenance verdict: `= FP32`, `= FP32 (Win)`, `≠ FP32`, `untestable` or
      `FP10 variant`;
    - otherwise blank, which means "not checked".
- **Buckets per suite:** both pass, we pass and Ruffle KF, `rm`, both fail, Ruffle passes and we fail, Ruffle doesn't
  run (split into we pass and we fail), and unknown. There is also an FP32 × ours cross-tab.
- **Totals:** `nested_in` skips nested results dirs, and the skipped dirs are named in the header. `regression` is a
  separate section with our verdict only.
- **The row list** covers every row except plain both-pass rows that have no FP32 note. Those are counted, not
  listed.
- **No `_FILTERED` variant.** "Where are we versus Ruffle" should not hide accepted diffs.
- **No per-row JSON.** It cost 625 KB per publish for rows a reader can derive.

**Plumbing.** Ruffle's state has to be known for suites a `categories=all` run doesn't download.
- `ruffle-tests/download_tests.sh` stamps each category it downloads with `ruffle_commit.txt`, which is gitignored.
  It is deliberately not a dotfile, because `upload-artifact` drops hidden files between jobs.
- `scripts/ci/snapshot_ruffle_state.py` runs in `publish_results.sh` before the branch switch. It writes
  `<suite>/_results/ruffle_state.json` straight into the `/tmp/results_backup` tree, for stamped categories only.
  - An unstamped suite gets no file, so the branch keeps its last snapshot: the conditional `image_results` rule.
  - Test files are no proof that a suite was downloaded: `avm1/external_interface/test.toml` is git-tracked. That is
    why the stamp is required.
  - TOML 1.1 multi-line inline tables, which Python 3.12's `tomllib` rejects (3 avm1 files), fall back to a line
    scan.
- `scripts/generate_ruffle_comparison.py` is rewritten. It reads the merged `results_graphics.json` files, the
  `ruffle_state.json` files, `flash_fixes/fixes.json` and the new `flash_fixes/fp32_trace_provenance.json`.
  - `fp32_trace_provenance.json` holds the 315 s28 verdicts, imported verbatim from the history repo's
    `trace-provenance.md` tables A, B and C.
  - It is the only machine-readable FP32 trace provenance, and it gets replaced, not merged, when a sweep
    supersedes s28.
  - The s27 image-provenance `merged.json` was left out, because this comparison has no image axis.
  - `publish_results.sh` backs up and restores both `flash_fixes` JSONs, like `ignored_tests.txt`.
- **Retired:**
  - `results/RUFFLE_COMPARISON{,_FILTERED}.md` (the 2026-05-09 AVM1-only snapshot) were deleted on master;
  - the old generator's content was replaced (it is in history at `68340372a`).
  - The branch's stale root copies stay untouched on purpose. A plain merge then deletes an unmodified file on
    master's side, while deleting them on the branch too risks git pairing that delete with the new file as a
    rename (rename/delete).
  - Replayed in scratch worktrees before landing: clean, with 0 root `RUFFLE_*`.

**CI.**

| Run | Mode | SHA | Result | Merge | Status moves (`corpus_status_diff.py bf5b10c70 5bb30b6b3`) |
|---|---|---|---|---|---|
| `46189388259` | graphics, `full` | `c0386d0b3` | green, published `5bb30b6b3` | `17a37a763`; `RUFFLE_RESULTS_GRAPHICS{,_FILTERED}.md` conflicted with D1's clean-worktree regeneration (`a86c97c1c`), so `--theirs` was taken; 0 root `RUFFLE_*` | **0** on the 4,927 intersection, so no pass→fail |

- **New upstream tests (4, timeline).** `frame_script_cleanup_register_before_super`, `_remove_readd` and
  `swf_9_frame_script_goto_later_clip` pass. **`frame_script_cleanup_replace_then_goto` is `output_mismatch`.** It is
  new, not a regression, and Ruffle passes it.
- Upstream is now 4,584 tests. Every suite was snapshotted at Ruffle `e3b18c31e`.

**Sanity check (read fresh after the merge).**
- The comparison's upstream total and our passes are **4,419 of 4,584**. That equals
  `RUFFLE_RESULTS_GRAPHICS.md`'s "Upstream corpus" row exactly. Its 131 `rm` plus 34 fail (21 both fail + 13 Ruffle
  passes) also equal the table.
- Buckets: 4,126 both pass, **282 we pass where Ruffle is KF**, 131 `rm`, 21 both fail, **13 Ruffle passes and we
  fail**, and 11 Ruffle doesn't run (all of which we pass).
- Ruffle passes 4,139 (90.3%) by its own flags.
- Spot checks:
  - `avm1/date`: Ruffle passes, we fail; upstream `test.toml` has no KF.
  - `goto_rewind_movieclip_replace`: we pass, KF, golden fixed.
  - `misc-ming.all/get_frame_number_test`: KF (Ruffle panics).
  - `action_order/action_execution_order_test`: `rm`, KF via `subtest fp10`, = FP32.
  - `avm2/external_interface`: doesn't run (no `test.toml`).
  - `native_objects_swf6`: we pass, KF, = FP32.
- **FP32 cross-tab:** 96 `rm` rows are graded against a golden known to be FP32 (73 Linux, 20 Windows, 3 fixed).
  The README's "about 85" (D1) was counted differently and is not regenerated; the comparison is the live figure.

**Overturned in the brief (§Task 2).** "From the downloaded corpus's `test.toml` files" alone can't work on most
runs. A `categories=all` run downloads only five suites, which is why the per-suite snapshot rides the results
branch.

### Next slice

**U1: upstream reports with an index** (§16; its input is `B1_RVF_AUDIT.md`'s U1 section). B1's per-change CI is
cleared to dispatch.

### U1 closeout (2026-11-28, session `cleanup-u1-upstream-reports`)

**Done.** [`ruffle-tests/upstream-reports/`](../../ruffle-tests/upstream-reports/README.md) holds 110 reports and an
index. Nothing was filed at `ruffle-rs/ruffle`.

**Counts** (every item of `B1_RVF_AUDIT.md` §"Capture-backed 'Ruffle golden is wrong'"; no exclusions):
- 89 reports for the 100 `fixes.json` entries (one report per test; `simple_loop_test` ×6, `morph_test1` ×6 and so on
  share one). The index also lists all 100 entries one by one.
- 19 no-swap image rows (the 18 plus `h263`), graded against the upstream golden.
- 2 "not reproducible" rows: `avm2/bom` and `avm2/loader_load`.
- By kind: image 70, trace 18, config 20, nondeterministic 2.

**Generator:** `python3 scripts/generate_upstream_reports.py`. It needs the upstream mirrors downloaded with the fixes
applied (`download_tests.sh` does that), and it is deterministic. It recomputes every image metric from the PNGs with
Ruffle's metric (per-channel outliers over the test's tolerance), and exits if a recomputed no-swap metric disagrees
with B1's `metrics.json` (all 18 agree) or if a `.upstream` sha256 no longer matches `fixes.json`. Each report has: the
upstream test link, Ruffle's `known_failure` state, the golden (GitHub link plus sha256 prefix), the FP32 file (relative
link), the inline diff (traces and toml, capped at 300 lines) or the image metrics, the `evidence`/`reason` text with
history-repo links, the capture method and the date.

**Deviations:**
- **A fourth kind, `config`:** the 20 `kind: "toml"` entries correct `test.toml` (`mock_timezone`, `mock_date_time`,
  `log_warnings`, `num_ticks`), not a golden. The reports say so rather than calling them wrong goldens.
- **The `flash_fixes/README.md` table is not exhaustive** (it groups batches and leaves out, for example, the `mcl_*`
  and `place_object_test*` entries). It got a report column, and the index has the complete per-entry list.
  `fixes.json`'s schema is unchanged (`apply_flash_fixes.py` would ignore an extra field, but none was needed).
- **The 18 B1 image captures lived only in B1's scratchpad.** At U1's request, B1 committed them with `metrics.json`
  to `ruffle-tests/policy/captures/b1/u1-images/` (`e68729dea`, about 25 KB each, the same kind as the PNGs already
  tracked there). The reports link those.
- **The B1 closeout above says "18 image rows"; the audit list has 19** (`h263` was added in the follow-up). U1
  reports all 19.
- `bom`'s B1 capture happened to equal the golden; its report says so and cites the s29 two-run for-in fixture.

**Checks:** `check_links.py` over `README.md`, `flash_fixes/README.md` and all 111 report files: 491 relative links,
0 broken. All 90 distinct history-repo paths exist in the local history checkout (the repo is public). `apply_flash_fixes.py --check`: ALREADY 100. Docs-only,
so no CI.

### Next slice

**R2 and the p4h re-ask both wait for Archipelago P2.**

### D14: second blind review and its rulings (the maintainer, 2026-11-28)

The second blind review (launched from `~/CC/ruffle` with no project context, master at `644c4861f`):
`SWFRecomp-CC-history:SWFRecompDocs/plans/repo-cleanup/blind-review-2-2026-11-28.md`. The maintainer's rulings, slice D2
(docs only, like D1):

1. README speed bullet: match `performance-optimizations-vs-ruffle.md` and the measured state; state only what's measured.
2. README totals: rounded figures plus their run, `RUFFLE_RESULTS_GRAPHICS.md` as the live number; no CI rewriting of the README.
3. Wording: "byte-exact" → what `verify_output.py` compares; GLOSSARY graphics/no-graphics default (both); gallery
   "expected Flash output" → reference images, many Ruffle's own.
4. `RUFFLE_COMPARISON.md`: Ruffle's figure "by known_failure flags", plus how many "we pass, Ruffle KF" rows use a
   `flash_fixes` golden, in the GENERATOR.
5. Visitor docs point at `ruffle-tests/policy/`, not the `avm1/_investigation/` stubs; fix or drop the
   SESSION_START_GUIDE link.
6. Visitor docs: replace `memory \`…\`` / `[[…]]` citations with the evidence (plans/, .claude/, tools/coord/, lib/ left).
7. Session shorthand in visitor docs and the quoted code comments → plain statements with a history-repo link.
8. Unfiled reports: D13b stands (nothing filed); one sentence in README + the generated index saying they are ready
   and held for the maintainer to file.
9. GitHub description and topics: DRAFT only, the maintainer approves before anything is set.
10. Out of scope: splitting `action.c` (review #10b), a future code-health idea only.

### D2 closeout (2026-11-28, session `cleanup-d2-docs-fixes`)

**Fixed:**
1. README "The goal": the speed bullet now says the gain is modest; 30 of 36 catalogued optimizations are already in
   Ruffle; the measured numbers are the 2026-07-20 same-rig scoreboard (`tools/divergence/perf/RWK_AB_STATUS.md`
   "The scoreboard": Seedling 18.4 vs Ruffle 36.9 ms; Ruffle slightly ahead on RWK/RWP, neither at 30 fps) and the
   retracted 11x (title-screen artefact; 1.3x on RWK's own compiled code).
2. README "Headline results": rounded (about 96% / 3% / under 1% of ~4,580; regression ~350 all pass; pixels about
   80% of ~700), sourced to full graphics run `46193817906`, with `RUFFLE_RESULTS_GRAPHICS.md` named as the live
   number. The exact commit/run block and the "go stale" paragraph are gone.
3. "Matches exactly" is now defined from `verify_output.py` (`compare_output`, `filter_output`,
   `_lines_approx_equal`): string equality per line after dropping `BOILERPLATE_PATTERNS` lines (incl. `[Frame N]`),
   trimming blank edge lines, normalizing CRLF; `[approximations]` epsilon and `number_patterns` as in Ruffle's runner.
   README, GLOSSARY `pass`, ARCHITECTURE §4. GLOSSARY mode row: graphics = CI per-change default, no-graphics =
   local `verify_output.py` default. Gallery (`docs/index.html`): "reference image from Ruffle's corpus (many are
   Ruffle's own renders …; a few replaced by FP32 captures)".
4. `scripts/generate_ruffle_comparison.py`: "Ruffle: N (x%) by known_failure flags … not a run of Ruffle", ours "as
   graded (Ruffle's goldens with `flash_fixes` applied)", and the count of "we pass, Ruffle KF" rows graded on a
   `flash_fixes` trace/toml golden. Run in a clean worktree on the committed results: **22 of 283**. NOT committed:
   the concurrency rule bars `ruffle-tests/results/`, and C1 says never regenerate it locally, so the next CI
   publish carries the new wording.
5. `ruffle-tests/policy/` links in GETTING_STARTED §7, `ruffle-tests/README.md`, ARCHITECTURE §4 (README already had
   them). The SESSION_START_GUIDE link is gone from GETTING_STARTED "Going further" and `ruffle-tests/README.md`
   (replaced by ARCHITECTURE / PROJECT_STATE), and the guide's own step 1 now starts at PROJECT_STATE + the live
   tables, with OVERVIEW.md flagged as superseded history. New `ruffle-tests/policy/README.md`: what each policy doc
   holds and how to read the `s28 w2-…` provenance labels.
6. Memory citations inlined: `performance-optimizations-vs-ruffle.md` (line-47 citation + the "Memory:" list →
   `RWK_AB_STATUS.md` sections), `ruffle-local-patches.md`, `policy/ACCEPTED_DIFFS.md` (`t2`), and, because the
   README now links them, `tools/divergence/perf/RWK_AB_STATUS.md` (4) and `SEEDLING_AB_STATUS.md` (3). GLOSSARY's
   "Memory" row says which docs no longer use them.
7. Comments only: `gradient_ramp.h` "blast radius"; `action.c` `callArrayMethod` ("session 21, w2-arraysort-m3"
   dropped, history link kept; "s27 item 6" → what the call does). Perf reference: "the prompt warned … I have
   filed" and five other "the prompt"/"this session" phrases → plain statements. HEADLESS_SETUP "Before s21".
8. Upstream reports: the sentence is in `generate_upstream_reports.py`; index regenerated (only line 3 changed;
   a dry run into scratch first showed the committed tree is byte-identical to the generator's output). README
   Relationships says the same.

**Left, and why:**
- About 300 `sN wN-…` provenance labels in `RUFFLE_VS_FLASH_DIFFERENCES.md` (153), `ACCEPTED_DIFFS.md` (94),
  `B1_RVF_AUDIT.md` (47) and a few in RCT/FBR: they are ledger provenance next to stated findings, so the new policy
  README decodes them instead of a 300-line rewrite.
- Memory citations in `plans/`, `.claude/`, `tools/coord/`, per-suite `_investigation/` notes (agent working notes,
  outside ruling 6's list).
- Other "blast radius" comments (`action.c` 17184/27297/27391, `avm2_globals.c`, `abc_timeline.cpp`): not quoted by
  the review and not in the same function.
- seedling-wasm landing page (review C10) and the polish items P3–P9: no ruling.

**Review points that were wrong, or that the brief got wrong:**
- Brief §1's "(parity with Ruffle on Seedling)" is the 2026-07-14 IC-arc milestone (~47 vs ~46 ms). The newest
  same-rig measurement (2026-07-20, 5 interleaved rounds) has Seedling ~2.0x ahead (18.4 vs 36.9). The README states
  the measured numbers, not "parity"; the perf reference got one sentence noting the later result.
- Review C1's "49 Ruffle tests use approximations": the local mirror has 47 `test.toml` with `[approximations]`; the
  README says "a few dozen".
- Review B3's "55 memory citations across docs": 7 were in visitor-facing docs (+7 in the perf logs the README now
  links); the rest are in plans/ and agent notes.
- Brief §5's path `SWFRecompDocs/GETTING_STARTED.md` is the root `GETTING_STARTED.md`.

**Deviations:** README "How this project is developed" double parenthetical (P1) also fixed. "himself" in the
brief → "the maintainer … in person".

**Checks:** `check_links.py` over every edited doc: 313 relative links, 0 broken. `apply_flash_fixes.py --check`:
ALREADY 100, upstream-reports coverage OK. Pages deployed for the gallery wording (see commit log). No CI (docs and
comments only).

**GitHub metadata (draft, awaiting the maintainer):**
- Description (111 chars): `Ahead-of-time recompiler for Flash: SWF bytecode (AVM1 and AVM2) to C, run natively or as WebAssembly on WebGPU`
- Topics: `flash`, `swf`, `actionscript`, `static-recompilation`, `webassembly`, `webgpu`, `ruffle`, `emulation`

### Next slice

**R2 and the p4h re-ask wait for Archipelago P2. GitHub description/topics await the maintainer's approval.**

### U2 closeout (2026-11-28, session `cleanup-u2-report-staleness`)

Commits: `644c4861f` (checks + drift step), and this closeout (drift step also echoes to the job log). CI: weekly
canary `46200703211` (`weekly-no-graphics.yml` dispatch, no-graphics, `categories=full`) at `644c4861f`, success.

**What was added:**
- `scripts/generate_upstream_reports.py --out DIR`: writes the tree elsewhere. Links are still computed for the
  committed location, so `diff -r DIR ruffle-tests/upstream-reports` shows only real drift (verified locally: the
  110 reports came out byte-identical). It now also writes `ruffle-tests/upstream-reports/manifest.json`, with every
  report's test, source (`flash_fixes` / `no swap` / `not reproducible`), kind and file. That manifest marks the 19
  no-swap and the 2 not-reproducible rows.
- `ruffle-tests/apply_flash_fixes.py --check` runs a coverage check that needs no download. It exits 1 when:
  - a `fixes.json` test has no report;
  - a `flash_fixes` report outlives its entry, or its entry count differs;
  - a no-swap or not-reproducible row gains a fixes entry;
  - a report file is missing or orphaned against the manifest;
  - the index README's counts, main table links or per-entry table disagree.

  The per-entry fix statuses and their output are unchanged, and never set the exit code. The download path
  (`download_tests.sh` → no `--check`) is unaffected.
- `ruffle-tests.yml` `combine-results` has a new step, "Upstream-report drift (full corpus only)". It is gated
  `!cancelled() && inputs.categories == 'full'` and is `continue-on-error`. It regenerates into `$RUNNER_TEMP` from
  the `setup-tests` artifact, which already carries every mirror with its `.upstream` originals, so there is **no
  second download**. It diffs against the checkout and writes "Clean" or the changed-file list plus the diff to the job
  summary. It never writes under the checkout, so the results publish is untouched.
- Docs: one sentence each in `ruffle-tests/flash_fixes/README.md` and the generated index.

**Proof:**
- Local `--check` on master exits 0 (`coverage OK`). On a scratch copy without mirrors, every case exits 1 with a
  named problem:
  - the clean copy exits 0 (with `MISSING 100`);
  - a removed report;
  - a dropped fixes entry (5 problems);
  - an added fixes entry with no regeneration;
  - an orphan report;
  - a doctored index count.
- CI: the drift step ran and succeeded, and the generator printed `wrote 110 reports + README.md (89 flash_fixes tests
  / 100 entries)` on freshly downloaded mirrors.
- **Deviation:** the clean-or-drift line went only to the job summary, and GitHub exposes step summaries through
  neither the REST API nor an anonymous page fetch. So this session could not read it.
  - Indirect evidence for **clean**: the generator `sys.exit`s on any `.upstream` sha that differs from `fixes.json`
    and on any no-swap metric that differs from `metrics.json`, and neither fired. The only unguarded inputs are
    upstream `test.toml` `known_failure` / tolerance values and the 3 h263/nondet goldens.
  - Fix: the step now also prints its summary block into the job log, so `gh api .../actions/jobs/<id>/logs` reads
    it. The first run to show it is the scheduled canary on Sunday 2026-11-29 08:00 UTC. I did not dispatch a second
    run (the brief said once).
- Results merge: `corpus_status_diff.py --stem results`, intersection 4927. Effective 4892 → 4892, **0 regressions**.
  The only move is `avm2/matrix3d_recompose_edge_cases` ruffle_matched → pass, the same move B1 saw under graphics.
  `git ls-files 'RUFFLE_*.md'` at the root is empty.

### Next slice

**R2 and the p4h re-ask wait for Archipelago P2.** Read the 2026-11-29 canary's drift line from its Combine job log.

## 17. Personal-info scrub (2026-11-28, session `personal-info-scrub`)

The maintainer's ruling (2026-11-28): the maintainer's first name and absolute home paths must not appear in the
repositories' current trees, except in unrelated upstream instances. History is not rewritten; old commits keep them.

**Counts (current tree, before → after, vendored `lib/` excluded):**

| Repo | Name lines | Absolute-path lines | Files changed | After |
|---|---|---|---|---|
| SWFRecomp-CC | 115 (incl. names inside paths) | 46 | 45 | clean |
| SWFRecomp-CC-history | 401 | 251 | 256 | clean |
| swfrecomp-browser | 0 | 0 (text) | 0 | clean (see binaries below) |
| seedling-wasm | 2 | 0 (text) | 0, report only | 2 hits, not fixed |

**Guard:** a local check script (outside every repo, since it contains the strings it searches for; location in
memory `no-personal-info-in-tracked-files`). It takes a repo path, `git grep`s the tracked text files for the name
(case-insensitive, letter-bounded, so "Roberts" / "Robertson" pass) and for `/home/<user>`, `C:\Users\<user>`,
`/mnt/c/Users/<user>`, and exits 1 on any hit outside the allowlist.

- **Path allowlist:** `**/lib/**` (stb, lzma, SDL3, glfw, toml++, earcut — all vendored), `node_modules`, and the
  upstream test mirrors `ruffle-tests/tests/swfs/{avm1,avm2,from_*}/<test>/` (our `_investigation/` and `_results/`
  dirs under them are still checked).
- **String allowlist:** third-party credits (Jeff Roberts, Robert Elz, Robert Readman, "robertson"), and generic
  non-personal homes: `/home/runner` (GitHub Actions), `/home/user` (the cloud sessions' clone path, used by
  `scripts/cloud_env_setup.sh`), `/home/web_user` (Emscripten's virtual FS), `/home/...`, `/home/<user>`. Allowlisted
  strings are stripped before re-testing, so a line with a real hit beside one still fails.

**Wording:** the first name → "the maintainer" (sentence-initial "The maintainer"); dates and quotes kept. GLOSSARY row is now
**maintainer**: the project's owner (GitHub `PeerInfinity`). One history-repo sentence that quoted the name as a term
(`blind-review-2026-11-28.md`) was reworded by hand. No pronoun for the maintainer survives next to a former name.

**Paths:** inside the repo → repo-relative; outside → placeholders, all defined once in `GETTING_STARTED.md`
§"Paths outside this repo": `$DAWN_INSTALL`, `$RUFFLE_DIR` / `~/CC/ruffle`, `$ARCHIPELAGO_DIR` /
`~/CC/Archipelago-CC`, `~/CC/SWFRecomp-CC-history`, `~/CC/mtasc`, `emsdk/`, `C:\playwright\`, `$RUFFLE_N_DIR`,
`$SWFRECOMP_DIR`, `$SCRATCH` / `<scratchpad>`, and `~/CC/<other>` for local game files. Mid-token paths in shell
snippets (`VAR=`, `-L`) became `$HOME/...` so they still expand; session scratchpads became `<scratchpad>`.
Data files (`seedling_c4_2026-09-14/results.txt`, the history repo's oracle `.log`/`.txt` captures) had only the
home prefix redacted to `~`.

**Scripts changed** (none run in CI; all `py_compile` / `node --check` / `bash -n` clean, and the edited root
assignments evaluated to the same paths as before on this machine):
- Main: `tools/browser-test/baseline-probes/{dj_gameplay,dj_info,dj_menu,pong_gameplay,pong_loading,pong_paddle_keys,snake_gameplay,snake_keyboard,snake_title}.py`,
  `tools/divergence/game_drive/{death_verify,ready_probe}.py`, `tools/divergence/perf/{cdp_profile,n_swfrecomp_perf}.py`
  (repo root from `__file__`); `tools/divergence/perf/seedling_hotloop_2026-09-16/probe.mjs` (`$ARCHIPELAGO_DIR`,
  default `~/CC/Archipelago-CC`); `ruffle-tests/tests/swfs/_swfbridge/livetest/dj_loader/gen_fixture.py` writes the
  `// Source:` header of `regions.js` with `~` (header fixed by hand; the preset is not on this machine to
  regenerate). `gen_fixture.py --help` runs.
- History: `snap-pixel-audit/{grade,changed}.py` and `tools/divergence/game_drive/minesweeper_perf_probe{,2}.py`
  (`$SWFRECOMP_DIR`, default `~/CC/SWFRecomp-CC`); `snap-pixel-audit/abatch.sh` and `ruffle-tests/_rwk_tas/rwk_{drive,track}.py`
  (`$SCRATCH`).
- Template and rules: `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md` (directive: "the maintainer", relative paths,
  run the check) and one `CLAUDE.md` Git Workflow line.

**seedling-wasm findings (report only; a commit there costs an Archipelago pin bump):**
- `builds.json:103` — `"builtFrom"` string, "⚖ <first name> 2026-11-22: …".
- `docs/history.md:243` — "⚖ <first name> 2026-11-22: *"I approve the rebuild, …"*".
- Fix both on the next commit that seedling-wasm needs anyway (R2).

**Deviations and findings:**
- **Binaries embed build paths.** The check covers text files only (`git grep -I`). With `-a`, the main and history
  repos have 0 binary hits, but swfrecomp-browser's `recompiler/host/graphics_host{,_avm2}.wasm` and seedling-wasm's 4
  `.wasm` builds embed `__FILE__` strings with the maintainer's absolute build dirs. Fixing them means a rebuild
  (a release in each repo), so they are left for the next release: add `-ffile-prefix-map=$HOME=~` (or
  `-fmacro-prefix-map`) to the wasm build flags first.
- `cdp_profile.py ruffle`'s old default was a dead session scratchpad; it now reads `$RUFFLE_N_DIR` (default
  `/tmp/ruffle_n`). The 3 `SWFRecomp/tests/*/README.md` and `reference/wasm-build-process.md` generic `/home/user`
  paths were made relative too, though the check allows that string.
- No Pages content had hits; no deploy.

### Next slice

Unchanged: **R2 and the p4h re-ask wait for Archipelago P2.** R2 should also carry the two seedling-wasm text fixes
and the wasm path-prefix flag.

## 18. Third blind review and its fixes (D15, the maintainer, 2026-11-28)

The third blind review (launched from `~/CC/ruffle` with no project context, master at `9fb4b4ea3`):
`SWFRecomp-CC-history:SWFRecompDocs/plans/repo-cleanup/blind-review-3-2026-11-28.md`. The maintainer's rulings, slice D3:

1. Speed claim (review #2): the README bullet stops pointing at "Live demos", says which titles are public, and links
   the raw scoreboard data, published to the history repo (JSON, `analysis.txt`, `rounds.log`, `round.sh`; no
   screenshots, SWFs or wasm; scrubbed).
2. Results table (review #5): `ruffle_matched` and effective-pass columns in the CI-generated `RUFFLE_RESULTS*.md`,
   via the generator; proven locally, published by the next normal CI run.
3. Captures beside the reports (review #6): copy every cited FP32 capture into the main repo, repoint the generator.
4. Report triage (review #1): strong / host-dependent or trivial / image, plus a "file these first" list, kept in the
   generator. Nothing filed upstream (D13b stands).
5. Comparison note (review #7): Ruffle's figure counts flags, not a run; the corpus is the development target.
6. Internal codes (review #4) out of the docs for people; ledger provenance labels stay.
7. Pages front page (review #8/#9): recompiler and Seedling first, legacy gallery below. Deploy.
8. Machine paths (review #10a in the brief; the review's #8): out of `GETTING_STARTED.md` into a contributor doc.
9. Archipelago-CC explained in one README sentence (review #3, main-repo half).
10. Out of scope: the seedling-wasm landing page and licences (wait for the seedling-wasm rebuild), splitting
    `action.c`, filing upstream.

### D3 closeout (2026-11-28, session `cleanup-d3-docs-fixes`)

Commits: main `2c22ae3d1` (rulings 1–5), `600815bec` (rulings 6–9), and this closeout; history `d83c108` (the
scoreboard data). Pages: `deploy-pages.yml` run `46224327688` at `600815bec`, Upload and **Deploy steps both success**;
the live page shows the new sections.

**Fixed:**
1. **Speed evidence.** `SWFRecomp-CC-history:SWFRecompDocs/perf/scoreboard-2026-11-28/` holds the 50 per-arm JSON
   files, `analysis.txt`, `rounds.log`, `round.sh` and a README (what was measured, which titles are public, what is
   left out and why, every edit). 54 files, 3.8 MB. The drivers in it are byte-identical to
   `tools/divergence/perf/pb_*.py`, so they were not copied. Scrub: no home paths or names were present; the five
   `ruffle_rwf_r*.json` console tails had a third-party game-analytics beacon URL (with a game GUID), now
   `<redacted: …>`; `C:\playwright\…` and `localhost:8010` are the documented rig placeholders. README bullet: "five
   AVM2 games … Only one of them, Seedling, is public; the four Robot Wants games are commercial SWFs that are never
   published", with the raw-data link instead of "See Live demos". `RWK_AB_STATUS.md` links the same README.
2. **Results table.** `scripts/generate_results_index.py`: columns Pass | ruffle_matched | Fail | Total | Rate |
   Effective, with a one-line definition above the table. In a clean worktree on the committed `_results` JSON, the
   unchanged generator reproduced the committed files byte for byte; the new one gives upstream **4,420 + 130 + 34 =
   4,584**, effective 99.3%. Not committed to `ruffle-tests/results/`; the next publish carries it.
3. **Captures.** Of the 90 distinct history links in the reports, **80 were already in this repo**: byte-identical to
   the `flash_fixes/` swap source (picked per test where several files share content). The rest became **14 new
   files, 204 KB**, in `ruffle-tests/policy/captures/reports/`: 8 single captures, the one non-identical brace-glob
   member (`movieclip_hittest_shapeflag.np1`), the two native-table captures behind the cited
   `pre-launch-oracles/README.md` §6, and the for-in fixture (`forin_order/`: `Test.as`, `test.toml` and two FP32
   runs; no SWF). `history_map.json` maps each cited history path (including the two brace globs) to its copy, and the
   generator links the copy with the history path as an "original" link; an unmapped citation falls back with a
   warning. 76 reports changed links. Far below the ~25 MB stop line.
4. **Triage.** `STRONG` / `WEAK` dicts in `scripts/generate_upstream_reports.py` (a non-image row missing from both
   stops the generator); a strength column in the index and `strength` in `manifest.json`. **Strong 4**
   (`movieclip_hittest_shapeflag`, `goto_rewind_movieclip_replace`, `loader_applicationDomain`, `swz`); these are the
   "file these first" list. **Host-dependent or trivial 36**: 16 time-zone configs (15 avmplus Date and
   `global_instance_decls`), 7 MCL `onLoadProgress` host I/O rows, 3 gnash `log_warnings` conventions, 2 trailing-space
   rows, 2 empty-golden-by-convention VerifyError rows, `try_catch_typed` (debug-player suffixes), `dependent_strings`
   (a Ruffle-only hook), `swf_9_goto_in_construct_frame` (a tick-boundary cut), `clipDepth` (`num_ticks`), and the 2
   nondeterministic rows. **Image 70.** `apply_flash_fixes.py --check`: ALREADY 100, coverage OK.
5. **Comparison note.** A "This is not a head-to-head run" block at the top of `RUFFLE_COMPARISON.md` (flags are
   Ruffle's own list of open bugs, Ruffle was not run, a flag can be stale; the corpus is the development target, not
   a held-out benchmark). The "s28 trace sweep" label became "the 2026-11-25 FP32 trace sweep". Proven in a clean
   worktree (4,420 / 4,584, the same buckets as C1); published by the next CI run.
6. **Codes.** `third_party/ruffle/README.md`: "decision D12a" → the maintainer's ruling with a plan §12 link; "the A1
   audit" → "the Ruffle attribution audit"; the flag value "unattributed before A1" (5 rows) → "unattributed before
   the audit". ARCHITECTURE §6: the same two. GLOSSARY: the D-number and S/R/A/B/U/C/D slice rows became one "letter-
   number codes in plans" row, "P2" became "Archipelago phases", the TP row lost "s28's", "Slice" lost "(see below)".
   README: "(fan-out, s30, rm, D13, …)" → "(fan-out, rm, session numbers, …)". The upstream-reports index lost "B1"
   (generator; also in the no-swap and nondet report dates). GETTING_STARTED, `ruffle-tests/README.md` and
   `ruffle-tests/policy/README.md` had none outside the policy README's label decoder, which stays.
7. **Pages.** `docs/index.html`: "Try It In Your Browser" first, then a new "Play a Recompiled Game: Seedling" section,
   then What is / features / image dashboard / How it works, then a "Legacy demo gallery" heading with the stats bar,
   the frozen-suite note, "Runtime SWF Injection (legacy)" (now explained: LittleCube's prelude-SWF proposal), the
   filter bar, opcode table and demo cards.
8. **Machine paths.** New root `CONTRIBUTING.md`: how changes land, who `CLAUDE.md` is for (also covers review #14),
   and the "Paths outside this repo" table moved verbatim (one cross-link fixed). GETTING_STARTED keeps a one-line
   pointer under "Going further", and §6's `MANIFEST.txt`/`~/CC` aside is shortened to "follow the command here".
   `CLAUDE.md`, `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md` and the `no-personal-info-in-tracked-files` memory now
   point at CONTRIBUTING. README "How this project is developed" links it.
9. **Archipelago.** README "Live demos": both sibling repos are submodules of Archipelago-CC, "the maintainer's
   separate web toolkit for the Archipelago multiworld randomizer, which plays recompiled games such as Seedling in
   the browser as procedurally generated worlds" (Archipelago-CC is public).

**Left, and why:**
- The `s28 w2-…` labels and "(s28 coordinator)" inside individual reports come from `fixes.json` `evidence` text,
  which is ledger provenance (ruling 6 covers the index, not each report).
- Review #11 (110.7 vs ~100 MB clang), #12 (harness clutter), #13 (seedling-wasm licences), #15 (stale-data
  disclaimers): no ruling. #13 waits for the seedling-wasm rebuild with R2.

**Wrong in the review or the brief:**
- Brief §3 "about 90" captures to copy: 90 links, but only 14 files were new; the other 80 were already here as swap
  sources.
- Brief §9 "where it is first mentioned": the main README never mentioned Archipelago-CC, so the sentence went where
  the sibling repos are introduced.
- Brief §5: D2 had already put "not a run of Ruffle" and "development target" into the generator. It never published
  because no graphics CI publish has run since D2. D3 makes it a prominent block.
- Brief §8 cites "review #10a"; the machine-paths finding is the review's #8 (top-10 item 10).

**Deviation (Pages):** the first deploy run `46223867857` failed in "Deploy to GitHub Pages" (`No artifacts named
"github-pages"` right after a successful upload). `gh run rerun --failed` then failed with "Multiple artifacts named
github-pages", because the re-run uploads a second one. A fresh dispatch is the fix.

**Checks:** `check_links.py` 578 links (reports, README, RWK_AB_STATUS, the captures README) + 106 (the edited docs
for people), 0 broken. `apply_flash_fixes.py --check` passes. Personal-info check clean on both repos before each
commit. No CI: the three generator changes ride the next normal publish; nothing else CI runs was changed (the
upstream-report drift step runs the same generator and reads the committed `history_map.json`).

### Next slice

**R2 and the seedling-wasm rebuild list wait for Archipelago P2.** R2 carries the two seedling-wasm text fixes, the
wasm path-prefix flag, the landing page's build table in plain language, and the `licenses/` folder (review #4, #13).

## 19. Fourth blind review and its fixes (D16, the maintainer, 2026-11-28)

The fourth blind review (launched from `~/CC/ruffle` with no project context, master at `8bcb52042`):
`SWFRecomp-CC-history:SWFRecompDocs/plans/repo-cleanup/blind-review-4-2026-11-28.md`. The maintainer's rulings, slice D4:

1. Comparison fairness (review #1): flag rows graded on one variant of a multi-subtest test, give the counts apart;
   do not change grading.
2. Capture links (review #9): byte-identical captures share one link.
3. Speed claim (review #2): say up front that the two engines use different instruments and only Seedling is public.
4. Stale perf figures (review #3): mark surviving Ruffle ratios superseded, inline; delete nothing.
5. PROJECT_STATE (review #5): a plain-language opening for people; agent body unchanged.
6. Gallery row (review #6): match the live page (legacy, not graded).
7. Test counts (review #7): one breakdown, 4,584 upstream + 347 regression = 4,931, everywhere visitors read.
8. "Ruffle Display Editor" (review #10): retitle; deploy Pages.

Review #6 of the top-10 (move plans/ and `_investigation/`) is planned by a separate read-only inventory slice.

### D4 closeout (2026-11-28, session `cleanup-d4-docs-fixes`)

Commits: `b84bb49be` (rulings 1–2, generators), `74f602f6d` (rulings 3–8), and this closeout. Pages:
`deploy-pages.yml` run `46226348510` at `74f602f6d`, Upload and **Deploy steps both success**; the live
`injector/ruffle_editor.html` serves the new title.

**Fixed:**
1. **Multi-variant rows.** `scripts/generate_ruffle_comparison.py` marks a row *graded on one variant of N
   (`<graded>`)* when its test has ≥2 `[subtests]` and the row grades one golden; such rows are listed even when both
   pass. The summary gives their bucket split and a single-variant-only line for both sides. Tests whose other
   variants have their own `<test>__<variant>` rows (the 4 `allow_networking` tests) are fully graded and not
   flagged. **Counts on the committed results** (clean worktree at `8bcb52042`; the unchanged generator gives the
   same 4,420 / 4,584 and buckets as before): 85 tests have ≥2 subtests; **81 rows flagged**: **32 in "We pass,
   Ruffle KF"**, 8 both pass, 32 `rm`, 7 both fail, 2 Ruffle passes and we fail. Single-variant rows only (4,503):
   we pass 4,380 (97.3%), Ruffle 4,129 (91.7%) by its flags, 251 we-pass/Ruffle-KF, 11 Ruffle-passes/we-fail. 12 of
   the 85 grade `output.txt` (it exists beside the subtests), the rest the highest version. Grading is unchanged; the
   live file changes on the next normal publish.
2. **Capture links.** `scripts/generate_upstream_reports.py` groups a cited capture set by sha256: one link per
   distinct file, its names joined by ` = ` ("all 5 captures byte-identical", or "`=` joins byte-identical
   captures"). The old generator reproduced the committed tree byte for byte locally first; the new one changed 3
   reports (`goto_rewind_movieclip_replace`, `movieclip_hittest_shapeflag` with `np1` apart, `global_instance_decls`).
   Every other report cites single files. `apply_flash_fixes.py --check` passes.
3. **Speed claim.** README bullet and a "Read this first" paragraph in `RWK_AB_STATUS.md`'s 2026-11-28 scoreboard:
   `__swfPerf.cpu` vs a `CARGO_FEATURES=profiling` Ruffle with `ruffle-perf-shim.patch`, both tick + render per
   frame; only Seedling reproducible.
4. **Stale ratios.** Inline "Superseded: … `RWK_AB_STATUS.md`, the 2026-11-28 scoreboard" on: `RWK_AB_LOG_2026-07.md`
   (1.51x), `seedling-perf-compile-time-specialization.md` (~1.4x, line 5; "parity", line 18),
   `seedling-perf-instance-slot-lever.md` (~1.4x), `avm2-robot-wants-kitty.md` (~1.4x),
   `WINDOWS_PLAYWRIGHT_FROM_WSL.md` (~6x), `tools/divergence/perf/README.md` (6.7x, SwiftShader). Left alone:
   `SEEDLING_AB_STATUS.md` (already has a superseded banner over its dated ratios), PROJECT_STATE's 1.30x line (a
   correction, in the body ruling 5 keeps), the README's retraction sentence, and
   `performance-optimizations-vs-ruffle.md` (quotes the current scoreboard).
5. **PROJECT_STATE.** New "In brief": what the project is, the 2026-11-28 totals (4,420 / 130 rm / 34 fail of 4,584;
   347/347 regression; 4,931), links to `RUFFLE_RESULTS_GRAPHICS.md` and `RUFFLE_COMPARISON.md`, a note that the
   body's figures are older, and a GLOSSARY pointer. The body is unchanged.
6. **Gallery row.** README "Live demos": "Legacy demo gallery" (linking `#legacy`): early hand-written suite
   (`SWFRecomp/tests/`), frozen, not graded against Flash Player 32.
7. **Counts.** "4,584 upstream + 347 regression = 4,931 (as of 2026-11-28)" in README, GETTING_STARTED,
   PROJECT_STATE, ARCHITECTURE (CI bullet; it had no count), CLAUDE.md, and `ruffle-tests/README.md` (also said
   "more than 4,900"). README's regression "~350" is now 347.
8. **Injector pages.** Titles and headings "Display-list editor (runs in Ruffle)" and "Display-list editor, injected
   bridge (runs in Ruffle)", plus a line "An SWFRecomp-CC demo, not a Ruffle product"; the injector index cards match.
   URLs unchanged, so no redirects.

**Wrong in the review or the brief:**
- Brief ruling numbers: the brief cites review #4 for capture links, #8 for the gallery and #9 for counts; in the
  review they are #9, #6 and #7 (#4 and #8 are the shorthand and `_investigation/` findings).
- Review #10 says the injector pages load "Ruffle 0.8.0"; they load unversioned `@ruffle-rs/ruffle` from unpkg
  (latest). Not pinned here (no ruling); `docs/demo.html` is the pinned one (D1).
- Review #1 implies Ruffle's flag for a multi-variant test is always test-level. 4 flagged tests carry only
  per-subtest KFs (`PrototypeEventListeners` fp11, `action_execution_order_test` fp10, swfmill `arguments` fp10,
  `edittext_device_transform_basic` freetype), and 7 more have both kinds. The generator reads the graded subtest's
  KF, so `arguments` (graded fp11, KF on fp10) shows Ruffle "passes"; it is flagged like the rest.

**Checks:** `check_links.py` 139 links over the edited docs and the avm1 reports, 0 broken. `apply_flash_fixes.py
--check` passes. Personal-info check clean before each commit. No CI: the two generator changes ride the next normal
publish (the weekly canary's drift step regenerates the reports with the same generator, so the committed 3 reports
match it); nothing else CI runs was touched.

### Next slice

**The plans/ and `_investigation/` inventory is a separate slice** (read-only first; review #8/#12, top-10 item 6).
**R2 and the seedling-wasm rebuild list wait for Archipelago P2.**

## 20. Plans and `_investigation/` to the history repo (D17, the maintainer, 2026-11-28)

The fourth review's top-10 item 6 (findings #8, #12): move most of `SWFRecompDocs/plans/` and the `_investigation/`
trees to the history repo. The maintainer ruled after a read-only inventory at `60072dd7b`, in the discussion session
`cleanup-plans-investigation-inventory`. Counts are tracked files. "Last edit" ignores cleanup, scrub and re-cite commits.

**Inventory facts the rulings rest on:**
- **No CI step or script reads a plan file.** Every hit in `.github/`, `scripts/` and `tools/` is a comment. The one
  published link is `scripts/generate_image_dashboard.py` → `graphics-image-baseline.md`.
- **Two `_investigation/` consumers are live:**
  - `scripts/image_triage.py` (`DISPOSITION_DOCS`) reads `from_gnash/_investigation/ACCEPTED_DIFFS.md`.
  - `scripts/ci/publish_results.sh` runs `generate_ruffle_results_markdown.py --scan`. The scan reads the
    `<!-- TESTS: … -->` markers in each suite's `_investigation/` docs and fills the notes column of
    `_results/results*.md`. There are 198 marked docs: avm1 115, gnash 79 markers in 76 files, shumway 4. The avm1
    `results.md` has 608 such links. A missing directory is skipped quietly, so the column would just vanish.
- `.gitignore` allow rules and 5 runners name `_investigation`. The directory name stays.

| # | Group | Files / size | Ruling |
|---|---|---|---|
| D17a | **Rule for `plans/`.** A plan stays only if a script reads it, published output links to it, or `PROJECT_STATE.md` names it as open work. | | **Adopted.** It replaces D3's "playbooks, arcs" and D8's closing line ("Arc docs for Seedling, EQ, Snailiad, Archipelago and DJ … stay") for closed arcs. |
| D17b | **P1, live state and procedure:** `PROJECT_STATE`, `NO_GO_REGISTER`, `README` (index), `repo-cleanup-plan`, `graphics-fanout-playbook`, `polish-sweep-arc`, `feature-priority-map`, `graphics-image-baseline` | 8 / 748 KB | **Stay.** `polish-sweep-arc.md` (314 KB) stays whole; no split. |
| D17c | **P3, open plans:** `archipelago-phase3-substrate-and-item-application`, `archipelago-randomizer-integration`, `abc-verifier-type-lattice-arc`, `fte-arc`, `loader-arc-tranche6-design`, `video-display-flash-parity-plan`, `video-codec-support-plan`, `string-id-interning-plan`, `in-browser-recompiler-refresh-assessment`, `avm2-native-text-render-plan` | 10 / 192 KB | **Stay.** |
| D17d | **P5, pointer stubs:** `n-work.md`, `fanout-reports.md`, `completed/README.md`, `flash-oracle-captures/README.md` | 4 / 3 KB | **Stay.** |
| D17e | **P2, closed arcs:** `alchemy-domain-memory-arc`, `as3-vector-arc`, `avm2-browser-footprint`, `avm2-elephant-quest`, `avm2-robot-wants-kitty`, `avm2-robot-wants-sequels`, `avm2-seedling-ap-integration`, `avm2-seedling-frame-leak-fix`, `avm2-seedling-leak-fix`, `avm2-seedling-plan`, `avm2-snailiad`, `avm2-stage13-browser`, `avm2-support-plan`, `avm2-vector-rendering-plan`, `builtin-container-subclass-arc`, `bytearray-pcre-compat-arc`, `dispatch-stage4-dossiers`, `filters-arc`, `function-dispatch-consolidation-plan`, `graphics-native-test-mode-{plan,playbook,baseline-2026-05-09,fullsuite-baseline-2026-05-09,phase2-results-2026-05-09}`, `input-arc`, `loader-arc`, `memory-reclamation-{plan,results-2026-07-04}`, `net-socket-arc`, `seedling-perf-compile-time-specialization`, `seedling-perf-instance-slot-lever`, `shader3d-arc`, `typed-builtin-prototypes-arc`, `uncaught-error-worklist` | 34 / 1.11 MB | **History repo.** |
| D17f | **P4, early research and stale plans:** `BROWSER_COMPILATION_RESEARCH`, `IN_BROWSER_RECOMPILATION_FEASIBILITY`, `PHASE1_RECOMPILER_TO_WASM`, `PHASE2_IN_BROWSER_COMPILATION`, `test-suite-unification`, `split-action-c-math-first`, `shape-test-remaining-plan`, `text-bind-runtime-followup-plan`, `wasm-game-performance-profiling-results-2026-06-01`, `wasm-game-performance-step3-string-interning`, `wasm-probe-suite`, `dj-platform-followups`, `browser-wasm-testing-plan`, `mode-consolidation-plan`, `flash-oracle-prompt`, `flash-oracle-report`, `avm2-in-browser-assessment` | 17 / 286 KB | **History repo.** |
| D17g | **I1, named in `CLAUDE.md`:** `_investigation/SESSION_START_GUIDE.md`, `_investigation/FULL_SUITE_IMPORT_AUDIT.md`, the 6 per-suite `CURRENT_STATUS.md` | 8 / ~420 KB | **Stay in place.** |
| D17h | **I2, setup guides:** `_investigation/HEADLESS_SETUP.md`, `_investigation/ENVIRONMENT_SETUP.md` | 2 / 13 KB | **Move to `SWFRecompDocs/guides/`** (review #8). Re-point `GETTING_STARTED.md`'s `--images` link. |
| D17i | **I3, live policy data:** `from_gnash/_investigation/ACCEPTED_DIFFS.md` | 1 / 49 KB | **Move to `ruffle-tests/policy/GNASH_ACCEPTED_DIFFS.md`** (as B1 did for avm1), and update `image_triage.py`'s `DISPOSITION_DOCS` path, the 3 gnash `ignored_tests.txt` comments, `policy/README.md` and `CLAUDE.md`'s policy list. |
| D17j | **I4, per-test plan docs:** `avm1/_investigation/{complete,blocked}/` (137), `from_gnash/_investigation/{complete,incomplete,blocked,superseded}/` (76), `from_shumway/_investigation/complete/` (4) | 217 / 2.95 MB | **History repo, plus a committed index**, so the notes column survives. `ruffle-tests/tests/swfs/_investigation/investigation_index.json` maps each test named in a moved doc's `TESTS:` marker to that doc's title and history-repo URL. Build it once, at move time, from every moved doc that has a marker (I4 and I6). `generate_ruffle_results_markdown.py` merges it with the scan of whatever stays. |
| D17k | **I5, stale generated output:** the 7 `FAILING_TESTS_BY_FEATURE{,_FILTERED}.md` (avm1, gnash, avmplus, shumway) | 7 / 73 KB | **Delete.** They were last regenerated on 2026-07-24, and CI never runs the generator. `scripts/generate_failing_by_feature.py` and `avm1/_investigation/feature_categories.json` stay. |
| D17l | **I6, dated logs and triage** (34): `_investigation/{FEATURE_SCOPE,NEAR_PASS_TRIAGE_2026-07-30,NEW_UPSTREAM_TESTS_TRIAGE,OVERVIEW}.md` + `near_pass_candidates_2026-07-30.json`; avm1 `{BLOCKER_SUMMARY,IMAGE_COMPARISON_TESTS,NEW_UPSTREAM_AVM1_TRIAGE,REMAINING_FAILURES_ANALYSIS,RENDERING_PIPELINE_COMPARISON,SESSION_NOTES,TEST_HARNESS_COMPARISON}.md`; the 14 avm2 `{STAGE*,TRANCHE*,E4X_*}.txt`; avmplus `BASELINE_SEED_2026-07-24.md`; gnash `{BLOCKER_SUMMARY,DOINITACTION_TIMING_FINDINGS,FLAKY_TESTS,PLAN_DEPENDENCIES,REMAINING_FAILURES_ANALYSIS}.md`; shumway `{FILTERS_PROMPT,REMAINING_FAILURES_ANALYSIS}.md` | 34 / 387 KB | **History repo.** |
| D17m | **I7, avm1 pointer stubs from B1:** `avm1/_investigation/{ACCEPTED_DIFFS,RUFFLE_VS_FLASH_DIFFERENCES,RUFFLE_COMPAT_TWEAKS,FLASH_BUGS_REPLICATED,SESSION_START_GUIDE,ENVIRONMENT_SETUP}.md` | 6 / 1 KB | **Stay** as pointers. `ENVIRONMENT_SETUP.md` points at the D17h location. |

**What it costs, measured at `60072dd7b`:**
- About 45 code and CI comment lines to re-cite. P2 accounts for about 17 lines in about 10 runtime and recompiler
  files, plus 2 workflow comments. `split-action-c-math-first` has 9 header comments. I4 has about 20 comments in
  `action.c`, `tag_stubs.c` and `swf.hpp`.
- About 70 memory citations.
- About 4 links in `PROJECT_STATE.md` (EQ, Snailiad, footprint, `OVERVIEW.md`).
- `plans/README.md`'s index and `SWFRecompDocs/README.md`'s plan links (`avm2-support-plan`, `flash-oracle-report`).
- The brief template is untouched, because it cites only D17b files.
- About 4.8 MB leaves the main repo.

### Slice S8 (execution; S2b mechanics; run while the tree is quiet; needs one graphics CI run)

1. **Copy** the D17e/f/j/l sets with `git ls-files … | tar` to the same paths in `SWFRecomp-CC-history`. Commit and
   push there. Check that `git ls-files -s` (mode + blob + path) matches in both repos and `cmp` every file, then
   `git rm` the files here. Untracked residue goes to `~/CC/SWFRecomp-CC-local-residue/s8-moved-untracked/`.
2. **Build `investigation_index.json`** (D17j) from the moved docs *before* the `git rm`. Teach
   `generate_ruffle_results_markdown.py` to merge it. Check locally that the avm1, gnash and shumway `results*.md`
   produce the same notes column (same tests, history URLs instead of relative paths). The column can't link to a
   local file any more; that is expected.
3. **Moves inside this repo:** D17h to `guides/`, D17i to `policy/` (with `image_triage.py` and the re-cites). Use
   `git mv` and leave a one-line stub at each old path.
4. **Delete** the D17k files. Citations: "deleted in `<sha>`; recover with `git checkout <sha>^ -- <path>`".
5. **Stubs:** one `plans/moved-to-history.md` listing the D17e/f files with history URLs (`plans/README.md` links it
   and drops their rows). Each emptied `_investigation/{complete,incomplete,blocked,superseded}/` gets a `README.md`
   pointer. A `MOVED.md` in each suite's `_investigation/` lists its D17l files.
6. **Re-cite** every tracked hit outside the moved set as `SWFRecomp-CC-history:<path>`. Code files change comment
   lines only. Use links in docs written for people. Memories: back them up, then use the same script.
   `PROJECT_STATE.md`: update the 4 links.
7. **Checks:**
   - `check_links.py` over the edited docs: 0 broken.
   - `apply_flash_fixes.py --check` passes.
   - `image_triage.py` runs and finds the gnash dispositions.
   - Personal-info check is clean in both repos.
   - One `ruffle-tests.yml` graphics `categories=all` run, then read the published avm1 `results_graphics.md` notes
     column.

**Done-line:** `git ls-files` shows none of the D17e/f/j/k/l paths except stubs. Every hit for their basenames is a
stub, a `SWFRecomp-CC-history:` citation, a history URL or this §20. The CI-published notes column links history URLs.
`du -sh SWFRecompDocs/plans` is about 0.95 MB.

### Next slice

**S8 DONE** (closeout §21). **R2 and the seedling-wasm rebuild list wait for Archipelago P2.**

## 21. S8 closeout (2026-11-28, session `cleanup-s8-plans-investigation-move`)

**Done.** History repo import `204078c`. Main repo: `bf16f4c26` (moves, index, generator, publish fix, in-repo moves,
D17k deletes) and this commit (stubs, re-cites, closeout). The tree was quiet: the last commits were V1's closeout
(`96cece3b7`), and no fan-out, ladder or cleanup session was committing here.

### What moved to the history repo (302 tracked files; `git ls-files -s` mode+blob+path identical in both repos, plus `cmp` of every file, before the `git rm`)

| Ruling | What | Files |
|---|---|---|
| D17e | closed-arc plans | 34 |
| D17f | early research and stale plans | 17 |
| D17j | `avm1/_investigation/{complete,blocked}/`, `from_gnash/_investigation/{complete,incomplete,blocked,superseded}/`, `from_shumway/_investigation/complete/` | 217 |
| D17l | dated logs and triage (top-level, avm1, the 14 avm2 `.txt`, avmplus, gnash, shumway) | 34 |

- Copied with `git ls-files | tar`. No untracked or ignored file sat under a moved path, so there is no S8 residue
  directory.
- Stubs: [`moved-to-history.md`](moved-to-history.md) (all 51 plans, with titles and history URLs; `README.md`
  links it), a `README.md` in each of the 7 emptied subdirectories, and a `MOVED.md` in each of the 6 `_investigation/`
  directories that lost D17l files.
- `plans/README.md` was rewritten. It now indexes what stays (D17b, D17c, D17d, plus `variant-grading.md`) and states
  the D17a rule. The old index listed only 20 plans.

### The notes column (D17j)

- `ruffle-tests/tests/swfs/_investigation/investigation_index.json` was built before the `git rm` from every moved
  doc with a `TESTS:` marker: 193 docs, 1,146 test refs (avm1 115, gnash 74, shumway 4). Each entry keeps the doc's
  old path, its test list and its history URL.
- `generate_ruffle_results_markdown.py` merges the entries for the suite's `_investigation/` path with the local
  scan, in the same alphabetical order, so the doc numbers do not change. A doc that exists locally again wins over its
  entry. The suite's `_investigation/` directory no longer has to exist.
- **Defect found: CI never scanned master's docs.** `publish_results.sh` runs the `--scan` after
  `git checkout -B ruffle-test-results`. The branch's `_investigation/` trees are stale copies that it never updates
  (27 avm1 files differed, and the branch lacks `scripts/ci/`). Only `scripts/` and some ignore lists are restored, so
  the published notes column came from the branch's docs. The committed avm1 `results.md` therefore numbers differently
  from a master-tree run: for example `add_property` is doc `[73]` there and `[79]` locally. `bf16f4c26` makes
  the script back up every `_investigation/` directory and put it in place after the switch. Only `_results/` is
  staged, so the branch commit never carries those directories. Without the fix the index would never reach CI.
- **Equivalence proof (no CI run; this replaces §20 step 7's last bullet, by the launch brief).**
  1. *Before:* a scratch worktree at `96cece3b7` ran `generate_ruffle_results_markdown.py --scan` and kept all 140
     `_results/*.md`.
  2. *After:* the same command ran in place after the move.
  3. *Diff:* 132 files are byte-identical. The 8 that differ are avm1 `results{,_filtered,_graphics,_graphics_filtered}.md`
     and the same four for from_shumway. In each, replacing the history-URL prefix with nothing gives back the before
     file byte for byte, so the tests, titles, numbering and row counts are all the same.
     - avm1 `results.md`: 617 lines changed, 932 table rows, 844 history links, 0 relative links left.
     - avm1 `results_filtered.md`: 608 lines changed, 920 rows, 828 links.
     - from_shumway `results.md`: 38 lines changed, 249 rows, 39 links. The filtered and graphics variants match these.
  4. *CI simulation:* a scratch worktree at `origin/ruffle-test-results` got master's `scripts/`, then the new
     `_investigation/` swap, then the scan. All 140 files are identical to the local after-run.
  - The regenerated `_results/*.md` were not committed (`git checkout` restored them). The next normal CI publish
    carries them.
- **Pre-existing, not changed:** the gnash notes column has always been empty. Its results live in the sub-suite
  directories (`from_gnash/<sub>/_results/`), whose sibling `_investigation/` does not exist. The 74 gnash index
  entries are kept for whoever wires that up.

### Moves inside this repo (D17h, D17i)

- `_investigation/{HEADLESS_SETUP,ENVIRONMENT_SETUP}.md` → `SWFRecompDocs/guides/`. `GETTING_STARTED.md` and
  `SESSION_START_GUIDE.md` were re-pointed, and the avm1 `ENVIRONMENT_SETUP.md` pointer now names the guides location
  (D17m). The guide's `GETTING_STARTED.md` link was fixed for its new depth.
- `from_gnash/_investigation/ACCEPTED_DIFFS.md` → `ruffle-tests/policy/GNASH_ACCEPTED_DIFFS.md`. Updated:
  `image_triage.py`'s `DISPOSITION_DOCS`, the 8 comment lines in the 3 gnash `ignored_tests.txt`, a `policy/README.md`
  row and a `CLAUDE.md` policy line. `image_triage.py` reads the same 4 disposition names from the new path as it did
  from the old one.
- Each old path keeps a one-line stub (not `git mv` + stub in one step: git records it as a modification of the old path
  plus an add).

### Deleted (D17k)

The 7 `FAILING_TESTS_BY_FEATURE{,_FILTERED}.md` (avm1, gnash, avmplus: both; shumway: one). Recover with
`git checkout bf16f4c26^ -- <path>`. The 4 status-doc rows that described them now carry that citation.
`generate_failing_by_feature.py` and `feature_categories.json` stay.

### Citations

- 282 replacements in 75 tracked files, made by one script. A path token became `SWFRecomp-CC-history:<path>`, or a
  history URL inside a Markdown link target. Tokens that pointed at a doc's old subdirectory (17, e.g.
  `incomplete/GNASH_FEATURE_PLAN.md`, by then in `complete/`) were resolved by basename. The two duplicated basenames
  (`BLOCKER_SUMMARY.md`, `REMAINING_FAILURES_ANALYSIS.md`) were resolved by the citing file's suite.
- Code files changed comment lines only (C, C++, JS, Python, shell, YAML prose). The 9 `split-action-c-math-first`
  headers are among them. `docs/recompiler/pipeline.js` changed comments only, so there was no Pages deploy.
- **Kept:** `avm2_ops.c:135` names `avm2-support-plan.md` inside a runtime `fprintf` string. That is output, not a
  comment.
- `PROJECT_STATE.md`'s 6 citations (OVERVIEW, footprint ×3, EQ, Snailiad) are now history links.
- Memories: 73 files changed (95 script replacements, plus 2 by hand), after a full backup to
  `~/CC/SWFRecomp-CC-local-residue/s8-memory-backup/`. `MEMORY.md` was left out: its `mode-consolidation-plan.md`
  link is a memory file of the same name.

### Kept although §20 did not list it

- `plans/variant-grading.md`. It is V1's plan, landed after the inventory, and is still open (step 2). `CLAUDE.md`
  names it.

### Checks

- `check_links.py` over the 58 edited or new Markdown files: 199 relative links, 0 broken.
- `apply_flash_fixes.py --check`: exit 0.
- `image_triage.py` dispositions load: avm1 48 + 143, gnash 4 (the same as before).
- Personal-info check: clean in both repos.
- Done-line greps: every hit for a moved basename outside the moved set is a stub, a `SWFRecomp-CC-history:` citation,
  a history URL or link text beside one, this plan, or the kept `fprintf` string. The CI-published `_results/*.md`
  still carry the old relative links until the next publish.
- Tracked `SWFRecompDocs/plans` is now 23 files and 0.97 MB.

### Deviations

1. No CI run (launch brief). The local before/after diff plus the branch-checkout simulation replace it.
2. `publish_results.sh` changed (the defect above). It is untested in CI. Its two new steps are guarded (`|| true`,
   `[ -s … ]`), and the simulation ran the same commands. **The next CI publish should be read:** the avm1
   `results_graphics.md` notes column should link `github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/…`.

### Next slice

None is ready. **R2 and the seedling-wasm rebuild list wait for Archipelago P2.** Read the next CI publish's avm1
notes column (deviation 2).

## 22. R2 closeout (2026-11-29, the R2 release session)

The maintainer confirmed R2 in the coordinator session on 2026-11-29: cut release 4 now, before Archipelago-CC's P2.

### Result

| Item | Value |
|---|---|
| Release commit | swfrecomp-browser `main` `ac0e916` ("Release 4"), pushed (no force) |
| Tag | none. Releases 1–3 are untagged (no tags on the remote, no GitHub releases), so the pattern is "no tag" |
| `release.json` `source.commit` | `746c394898ffceb55caf9f970515677ae891c798` (the p4h Seedling build's `source.recompiler`) |
| `release.json` `source.page.commit` | `746c394898ffceb55caf9f970515677ae891c798` |
| `source.buildInputsUnchanged` | **holds**: from = to = 746c39489, `diff: []` |
| Flag | `EMCC_CFLAGS='-ffile-prefix-map=$HOME=~'`, recorded unexpanded in `source.recipe` and `source.toolchain.EMCC_CFLAGS` |
| emsdk | 5.0.0 (`a7c5deabd7c8`) |
| Built | `deploy_wasm_demo.sh --build` in a detached scratch worktree at 746c39489 (removed afterwards), under `flock /tmp/swfrecomp-cpu.lock`, `EMCC_CORES=4`, `taskset -c 0-3` (so the script's `make -j$(nproc)` runs at -j4). No file under `SWFRecomp/` or `SWFModernRuntime/` was edited |
| Live | swfrecomp-browser Pages `46293390687` success; `recompiler/build_info.json` there says `746c39489` |

### Page commit

746c39489 was chosen. It descends from release 3's page commit 344c85a16, so it carries every fix release 3 shipped; its
page differs from release 3's only in `guest_loader.js` (+4 lines). A master-HEAD page commit is not just "unchanged =
false": `make_release.py` REFUSES it outright, because `SWFRecomp/` and `SWFModernRuntime/` differ (CMakeLists,
Makefiles, runtime sources).

### Home-path checks (every built file: SWFRecomp.{js,wasm}, build_info.json, host/, bundle/; 173 files)

- `grep -c "$HOME"`: 0 in every file. User name (case-insensitive): 0. `release.json`: 0.
- `strings | grep /home/`: 0 in all three `.wasm` files. Three `.js` files (SWFRecomp.js, host/graphics_host{,_avm2}.js)
  have 1 hit each, Emscripten's virtual-FS `/home/web_user`, which is not a build path.
- The flag works: release 3's host wasm had 9 (`graphics_host.wasm`) and 11 (`graphics_host_avm2.wasm`) absolute
  home-path strings; release 4 has 0, and the same strings now read `~/CC/<worktree>/…`.
- `check_personal_info.sh ~/CC/swfrecomp-browser`: clean.

### Smoke test (local, `python3 -m http.server`, WSLg Chrome SwiftShader; functional only)

Driver: `tools/browser-test/live_recompiler_run.py` (upload, recompile, "Build & run in browser").
- AVM2 `regression/avm2_contextmenu_stub`: recompiled, compiled in-browser (11 C files, 13.7 s), AVM2 host ran; the
  trace equals `output.txt` (4 lines).
- AVM1 `regression/avm1_closure_base_clip_root_frame`: recompiled, compiled (8 C files, 9.6 s), ran, but the trace
  is NOT the golden (`handler LIMIT=` with no 17, one `fn` line instead of two). **Not a release 4 regression:**
  release 3 (served from a temporary worktree of its commit) prints the same trace, and the live SWFRecomp-CC Pages
  copy (master) prints the golden. The fixes are browser-runtime work that landed after 746c39489 (s30 browser
  ladder). Release 4 is pinned to 746c39489 for Archipelago, so it cannot carry them; the next rebuild after P2 can.
- Intermittent `@wasmer/sdk` panics (`unwrap() on an Err value`) in the console, as known (the page retries).

### Other changes

- `tools/browser-release/make_release.py` gained `--emcc-cflags` (pass it UNEXPANDED as `--emcc-cflags=…`, since the
  value starts with `-`). On a rebuild it rewrites `source.recipe` (worktree + flag) and `source.toolchain`; a
  page-only release now carries the previous release's recipe and toolchain instead of the hard-coded git-archive
  text. The old text is `ARCHIVE_RECIPE`.
- swfrecomp-browser README: the licence paragraph names the build commit `746c39489`; the stb row adds
  stb_image_write (new in the bundle at 746c39489; hosts + bundle); the rebuild recipe names the flag.

### For Archipelago-CC P2

Release commit `ac0e916` (no tag); `source.commit` = `746c394898ffceb55caf9f970515677ae891c798`;
`buildInputsUnchanged` holds. Nothing in Archipelago-CC was touched; seedling-wasm was not touched.

### Next slice

The seedling-wasm rebuild list (prefix-map flag, the two text hits, landing-page rewrite, `licenses/`) and the p4h
re-ask wait for P2. A later swfrecomp-browser release on a newer commit picks up the post-746c39489 browser fixes;
it needs a matching Archipelago re-pin.

## 23. W1 closeout (2026-11-30, session `w1-seedling-wasm-docs`)

The maintainer approved W1 in the coordinator session on 2026-11-30 ("Docs now, rebuild later"). It is a docs-only
pass on seedling-wasm `main`: no `.wasm` rebuilt, no build directory touched, no `builds.json` schema change. The
p4h home-path scrub (`-ffile-prefix-map`) still waits for Archipelago's next planned rebuild.

### Result

| Item | Value |
|---|---|
| seedling-wasm `main` | `c9573e8` → **`5120fb4`** (`5120fb41e169bb53ada892aa8d3c8518b49acceb`), pushed forward-only, no force |
| Commits | `322eab5` README landing page; `5120fb4` name scrub |
| Files | `README.md`, `builds.json` (one prose field), `docs/history.md` (one line). No build directory, md5, `.gitignore` or schema change |
| Gates | both green, read-only (below) |
| `licenses/` | **NOT pushed.** The texts are prepared, but the folder reds the pins gate. Ruled A: Archipelago-CC (js-27) declares it first, then W1b pushes it (below) |

### Name scrub (task 1)

`check_personal_info.sh` on a fresh clone of `c9573e8`: **2 hits in 2 files**, the two the brief named, and no others.
- `builds.json`, p4h `builtFrom`: the maintainer's first name in `⚖ <name> 2026-11-22` → `⚖ the maintainer 2026-11-22`.
- `docs/history.md:243`, the same quote, changed the same way.

After the change the check is clean. **Checked first:** no Archipelago-CC script reads `builtFrom`. On `origin/main`
`2a7afd2961`, `git grep builtFrom` hits only two comments, and `seedlingWasmReadme.js` names `builtFrom` among the
prose fields that are "NOT RENDERED". So the two repos did not have to change together. The edit is prose inside
`builds.json` and leaves every md5 and the whitelist alone. The diff also touches `README.md` and `docs/history.md`,
though, so by the letter of the manifest-prose exemption (`builds.json` only) the bump does not qualify for it.

### Landing page (task 2)

The hand-written part of `README.md` was rewritten; the `GENERATED:seedling-wasm-builds` region is byte-identical
(`cmp` against the extracted region). The new order:
1. What Seedling is.
2. ▶ Play: the `seedling_original` live link.
3. One sentence on the bot builds.
4. How the repo fits with SWFRecomp-CC, Archipelago-CC and the Seedling fork.
5. The generated table.
6. Hosting requirements.
7. Licence: the D11c2 paragraph, kept in substance.
8. "For maintainers": a shorthand key (p4d/p4g/p4h, roles, L-numbers, tape v13, capabilities, ⛓/⚖), then the old
   "How Archipelago-CC uses them" and "Adding a build" sections, unchanged apart from their heading level.

`pin-policy.md` was not edited, and `history.md` changed only by the scrub.

- **Brief overturned (credit):** the brief guessed "Danny Yaroslavski (Alexander Ocias)". The Seedling repo's own
  `README` says "Design, Art, and Programming by Connor Ullmann", with "Music and Sound Effects by Rekcahdam". GitHub
  describes `ConnorUllmann/Seedling` as *created by Connor Ullmann & Rekcahdam*, licence `Unlicense`. The page
  credits those two. It gives no year, because no local source states one.

### `licenses/` folder (task 3)

**Blocked by the gate, and the brief missed it.** §10 R3 had already recorded that a new file in seedling-wasm reds
`check-seedling-wasm-pins.mjs`. Measured with a trial commit (`git add -f licenses/`, since `.gitignore` is a
whitelist), the gate fails in 3 rows:
- `licenses: in TRACKED, but NOTHING ADMITS IT …`
- `… absent from WHITELIST`
- `… absent from MANIFEST`

View 3 reads every top-level directory as a build. `docs/licenses/` is no way round it: row (d) refuses a third file
under `docs/`. So the folder needs an Archipelago-CC change, such as declaring it the way `DOC_DIR`/`DOC_FILES` are,
and this brief forbids touching Archipelago-CC.
- **What the maintainer ruled:** asked A (defer the folder) / B (texts in `LICENSE` or the README) / C (hold), they said
  "coordinate with `user-decisions-liaison-8`".
- **What was sent:** the question went to the liaison with A recommended and the exact file list. The trial commit
  was discarded and never pushed.
- **The README for now:** it keeps D11c2's links to SWFRecomp-CC `master` (`LICENSE`, `THIRD_PARTY_NOTICES.md`,
  `third_party/ruffle/`). It will point at the folder once the folder lands.

**The prepared set: 14 files.** They are byte copies from SWFRecomp-CC master `a82ae9151` unless the table says
otherwise, and they reproduce from the "Source" column. Evidence comes from `strings` on all four shipped `.wasm`/`.js`
files (identical counts in all four builds unless noted), plus `SWFRecomp/scripts/build_wasm_avm2.sh` at each build's
recompiler commit (`344c85a16` for p4d/p4g, `746c39489` for p4h, `8e6ef0c35` for the original). All three commits
compile the same third-party set.

| File | Source | Evidence the builds contain it |
|---|---|---|
| `SWFModernRuntime-MIT.txt` | `LICENSE` | the runtime itself (every build) |
| `ruffle-MIT.txt` | `SWFModernRuntime/third_party/ruffle/LICENSE-MIT.txt` | WGSL comments "Match Ruffle's focal gradient formula", "Ruffle's bitmap shader …", "Dummy Ruffle driver" (4 hits in p4d/p4g/p4h, 7 in the original) |
| `h263-rs-MIT.txt` | `…/ruffle/LICENSE-MIT-h263-rs.txt` | `video_codec.c` in the build list; `deblockingFilter` |
| `rust-flash-lso-MIT.txt` | `…/ruffle/LICENSE-MIT-rust-flash-lso.txt` | `avm2/*.c` (so `avm2_amf.c`); `AMF0`, `AMF3`, `Error #2084` |
| `zlib.txt` | `SWFModernRuntime/lib/zlib/LICENSE` | `-sUSE_ZLIB=1` (the Emscripten zlib 1.3.1 port; its LICENSE differs only in the year line, 2022 vs 2024); `incorrect header check` |
| `libtess2-SGI-B-2.0.txt` | `SWFModernRuntime/third_party/libtess2/LICENSE.txt` | `tessMeshTessellateMonoRegion` etc. |
| `c-hashmap-BSD-3.txt` | `SWFModernRuntime/lib/c-hashmap/LICENSE` | the script copies and links `map.c`; `action.c` calls `hashmap_get` (no string survives) |
| `o1heap-MIT.txt` | `SWFModernRuntime/lib/o1heap/o1heap.h` lines 1–15 (the licence and copyright comment, verbatim) | `o1heapAllocate`, `o1heapFree` |
| `stb-MIT-or-PD.txt` | `SWFRecomp/lib/stb/LICENSE` (the runtime's `lib/stb/` has no LICENSE; its `stb_image.h` is byte-identical to the recompiler's) | `stbi__create_png_image_raw` etc.; `stb_image_write.h` too at `746c39489`/`8e6ef0c35` |
| `quickjs-libregexp-MIT.txt` | `SWFModernRuntime/third_party/quickjs-libregexp/libregexp.c` lines 1–23 (header comment, verbatim) | `lre_exec_backtrack`, `cr_regexp_canonicalize` |
| `lzma-sdk-public-domain.md` | `SWFModernRuntime/third_party/lzma/README.md` | `third_party/lzma/*.c` in the build list; `lzma`/`LZMA` |
| `emscripten-MIT-NCSA.txt` | emsdk 5.0.0 `upstream/emscripten/LICENSE` (not in SWFRecomp-CC; byte-identical to swfrecomp-browser's copy) | the `.js` glue, plus libc and compiler-rt in every build |
| `emdawnwebgpu-BSD-3.txt` | emsdk cache `ports/emdawnwebgpu/emdawnwebgpu_pkg/webgpu_cpp/LICENSE` (Dawn v20251002; not in SWFRecomp-CC) | `--use-port=emdawnwebgpu`; 72 `_wgpu*`/`emwgpu*` names in the `.js` |
| `NotoSans-OFL-1.1.txt` | `SWFRecomp/assets/NotoSans-OFL.txt` | **advance-width tables only** (`noto_advances` in `avm2_text.c`, `builtin_noto_sans_advances` in `ng_shared.c`); no outlines and no font file. Credited to be conservative |

**Left out, because no build contains them:** toml++ and earcut (recompiler only; 0 hits), SDL3 and sdl3webgpu (not
in the AVM2 wasm build list), and swfrecomp-browser's page-only pieces (coi-serviceworker, `@wasmer/sdk`, fflate).
liblzma (`lib/lzma/`) is not copied by the build script.

**Notes for whoever lands it:**
- The W3C feTurbulence notice (`perlin_turbulence` in `action.c`, which every build links) lives only as a source
  comment on master. Add it if a byte-exact extract is wanted.
- The emscripten and emdawnwebgpu texts cannot be byte copies from SWFRecomp-CC as the brief asked, because master
  does not carry them. They are copies from the emsdk the builds used.

### Gates (task 4, read-only)

A `git clone --shared` of Archipelago-CC in the scratchpad, detached at `origin/main` **`2a7afd2961`** (fetched
2026-11-30; it pins seedling-wasm `c9573e8`), with `frontend/modules/flashPanel/wasm` holding the new head:
- `node scripts/procgen/seedling-wasm-readme.mjs --check` →
  `OK: the seedling-wasm README's seedling-wasm-builds region is what builds.json says`;
- `node scripts/procgen/check-seedling-wasm-pins.mjs` → exit 0, `ALL PASS — 4 pinned builds, four views in agreement`.

Nothing was written to `~/CC/Archipelago-CC` beyond `git fetch`.

### Handoff

Sent to `user-decisions-liaison-8` (the maintainer's Archipelago-CC liaison), in two messages:
1. The `licenses/` gate question (A/B/C, A recommended). Answered A (below).
2. The bump handoff: new head `5120fb4`; docs-only (README, one `builds.json` prose field, one `history.md` line);
   no build or schema change; payload md5s identical; both gates green read-only. The diff touches more than
   `builds.json`, so by its letter the manifest-prose exemption does not apply. Pricing the full tier and bumping the
   gitlink are Archipelago's decisions.

**Ruling (the maintainer via liaison-8, 2026-12-01T02:02Z): A.** "W1 pushes the scrub + README now. Archipelago-CC
(js-27) changes the pin check in its own commit to declare licenses/ with an exact file list. A later small step
pushes the licenses/ folder." The liaison verified the push (`c9573e8..5120fb4`: 2 commits, `README.md`, 1 line of
`builds.json`, 1 line of `docs/history.md`) and passed the 14-path list to js-27. **Push the folder only after that
check change is on Archipelago-CC `main`** (js-27 or liaison-8 says when).

**Next:**
- W1b: once js-27's check change lands, push the 14 files above in one commit and repoint the README licence paragraph.
  Gate it the same way, read-only, on the new Archipelago `main`. Under A, Archipelago-CC declares `licenses/` in the pins
  check, then a one-commit slice pushes the 14 files above and repoints the README's licence paragraph.
- The p4h `-ffile-prefix-map` rebuild still waits for Archipelago's next planned rebuild.

## 24. R5 closeout (2026-11-30, the R5 release session)

The maintainer approved release 5 in the coordinator session on 2026-11-30 ("Cut it now"). Since the same day's
ruling, the browser release no longer has to match the Seedling build's recompiler. It goes on its own schedule.

### Result

| Item | Value |
|---|---|
| Release commit | swfrecomp-browser `main` `323490a` ("Release 5"), pushed (no force, no tag; releases 1–4 are untagged) |
| `release.json` `source.commit` | `a82ae91518487662b27253beb1a2ab0b47995f38` (SWFRecomp-CC `origin/master` HEAD at build time) |
| `release.json` `source.page.commit` | `a82ae91518487662b27253beb1a2ab0b47995f38` |
| `source.buildInputsUnchanged` | **holds**: from = to = a82ae9151, `diff: []` (the dry run printed "build-input diff none") |
| Flag | `EMCC_CFLAGS="-ffile-prefix-map=$HOME=~"` at build time (expanded by the shell); recorded unexpanded in `source.recipe` and `source.toolchain.EMCC_CFLAGS` |
| emsdk | 5.0.0 (`a7c5deabd7c8`) |
| Built | `deploy_wasm_demo.sh --build` in the detached scratch worktree `SWFRecomp-CC-r5` (removed afterwards), under `flock /tmp/swfrecomp-cpu.lock`, `EMCC_CORES=4`, `taskset -c 0-3`. No file under `SWFRecomp/` or `SWFModernRuntime/` was edited |
| Live | swfrecomp-browser Pages `46559742498` success; `recompiler/build_info.json` there says `a82ae9151` |

### The quoting trap (found here, fixed in the tool)

The first build ran with `export EMCC_CFLAGS='-ffile-prefix-map=$HOME=~'` (single quotes, copied from §22's text and
release 4's `source.recipe`). emcc then received a literal `$HOME`, which matches no path. The host `.wasm` files kept
9 and 11 absolute build paths, the same counts as release 3. The build was redone with double quotes, and both now
have 0 (their `__FILE__` strings read `~/CC/SWFRecomp-CC-r5/…`). R2 evidently expanded the flag, since release 4's hosts
had 0; only the recorded text read as a single-quoted shell command. Fixes:
- `make_release.py` now writes the recipe as `EMCC_CFLAGS="…"`, and its `--emcc-cflags` help says that the build must
  expand the flag.
- The swfrecomp-browser README recipe step now uses double quotes and explains why.
- The docstring no longer says that Archipelago-CC pins `source.commit`.

A second trap is in the check itself. A `for f …; grep -c "$HOME" $f` loop summed 0 while the trap was live, because
grep without `-a` does not count matches in binary files. Use `grep -ac`.

### Home-path checks (every built file: SWFRecomp.{js,wasm}, build_info.json, host/, bundle/; 177 files)

- `grep -ac "$HOME"`: 0 in every file. User name (case-insensitive, `-a`): 0. `release.json`, README: 0.
- `strings | grep /home/`: 0 in all three `.wasm` files. As in release 4, three `.js` files (SWFRecomp.js,
  host/graphics_host{,_avm2}.js) have 1 hit each, Emscripten's virtual-FS `/home/web_user`.
- `check_personal_info.sh ~/CC/swfrecomp-browser`: clean.

### Smoke test (local `python3 -m http.server`, WSLg Chrome SwiftShader, `--enable-features=Vulkan --use-vulkan=swiftshader`; functional only)

Driver: `tools/browser-test/live_recompiler_run.py`.
- The recompiler loads; both SWFs recompile in about 1 s.
- AVM2 `regression/avm2_contextmenu_stub`: compiled (11 C files, 12.1 s), and the AVM2 host ran. The trace equals
  `output.txt` (4 lines, once).
- AVM1 `regression/avm1_closure_base_clip_root_frame`: compiled (8 C files, about 10 s), ran, and prints the golden
  lines (`handler LIMIT=17`, two `fn 18 true`, `method 27 true 17`, `done`). Release 4 got this wrong (§22). So release
  5 carries the post-746c39489 browser fixes.
- **The whole AVM1 block prints twice.** The live SWFRecomp-CC Pages copy (master) prints it twice too, so this is not
  a release 5 regression. The AVM2 trace is not doubled, so the driver does not duplicate console lines in general. The
  likely cause is that the `onEnterFrame` body runs twice in the AVM1 browser host despite `delete this.onEnterFrame`.
  Not investigated: an item for the browser ladder.
- `@wasmer/sdk` panics and worker hiccups ("oneshot canceled; retrying 2/2") were intermittent, as known. Two of the six
  runs had not finished compiling within the driver's wait.

### Licence rows

No third-party piece was added or removed between `746c39489` and `a82ae9151`. In that range the licence-relevant
diff is the Ruffle and W3C rows in `THIRD_PARTY_NOTICES.md`, and `SWFModernRuntime/third_party/ruffle/` (README and
three licence texts). The README already worked around the Ruffle rows. The stb_truetype and libregexp edits are local
patches to code that is already credited, and stb_truetype is not shipped in any case. The new bundle files
(`avm1_filter_kernels.{c,h}`, `stroke_snap.h`, `avm1_native_table.inc`) are our own code, or a table generated from a
Ruffle golden, which the Ruffle row covers.

Three rows were added, each with a `licenses/` text, for pieces that earlier releases already shipped without credit:
- **emdawnwebgpu** (`licenses/emdawnwebgpu-BSD-3.txt`, copied from emsdk 5.0.0's
  `cache/ports/emdawnwebgpu/emdawnwebgpu_pkg/webgpu_cpp/LICENSE`, Dawn `v20251002`, BSD-3-Clause). The coordinator
  asked for this row, after W1's §23 finding. Evidence: `build_graphics_host.sh` compiles and links with
  `--use-port=emdawnwebgpu`, `bundle/build.sh` does the same, and the host `.js` carries 145 `wgpu*`/`emwgpu*` names.
- **W3C SVG 1.1 feTurbulence reference code**, via Ruffle (`licenses/w3c-feturbulence-software-notice.txt`: the
  notice from `action.c` plus the W3C Software and Document License 2015 text from w3.org). Master's
  `THIRD_PARTY_NOTICES.md` lists it; the README did not.
- **lyon_geom 1.0.6** (`licenses/lyon_geom-MIT.txt`, nical/lyon `LICENSE-MIT`, since the crate package ships no
  licence file) for `include/curve_flatten.h`. The Ruffle attribution README lists it under "Sources outside
  ruffle-rs/ruffle".

The README's licence paragraph now names `a82ae9151` and links that commit's `THIRD_PARTY_NOTICES.md` and Ruffle
attribution table. The "Two commits" section records the 2026-11-30 drop of the Archipelago match.

### Untouched

Nothing in Archipelago-CC, and nothing in seedling-wasm. The worktrees `-p4h`, `-p4h-rc1` and `-wasm-leak` were not
used or modified.

### Next slice

The doubled AVM1 `onEnterFrame` in the browser host (above) goes to the browser ladder. Archipelago-CC can bump its
swfrecomp-browser gitlink to `323490a` whenever it chooses.

## 25. W1b closeout (2026-12-02, session `w1b-seedling-wasm-licenses`)

The maintainer approved this on 2026-12-01: Archipelago-CC declares `licenses/` in the pins check first, then W1b pushes the
folder. Archipelago-CC main `5ec25fb0cf` (slice wasm-pins-licenses-dir) has the declaration, in
`scripts/procgen/seedlingWasmCarveOuts.js` `LICENSE_FILES`. The rule is all-or-none: the exact 14 names, or no folder.

### Result

| Item | Value |
|---|---|
| seedling-wasm `main` | `5120fb4` → **`51e1e57`** (`51e1e57a0e343b0b38d5a198b97df2a7175df3bf`), one commit, forward-only, no force |
| Files | `licenses/` (14 new files), `.gitignore` (`!/licenses/` plus a comment, after `!/docs/`), `README.md` (the runtime-licence paragraph only; the generated region is untouched) |
| Not touched | every build directory, `builds.json`, `docs/`, swfrecomp-browser, Archipelago-CC (only `git fetch`) |
| Personal info | `check_personal_info.sh` on the seedling-wasm clone: clean |

- **`.gitignore` vs the gate.** The gate's view 2 (WHITELIST) matches only `^!/(seedling_[a-z0-9_]+)/$`, so the
  `!/licenses/` line is invisible to it. The folder is admitted by the carve-out, not by the whitelist. So the line
  keeps the folder tracked by rule (no `git add -f`) without the gate treating it as a build.
- **README.** The paragraph now links [`licenses/`](https://github.com/PeerInfinity/seedling-wasm/tree/main/licenses) and keeps one link to SWFRecomp-CC's
  `THIRD_PARTY_NOTICES.md` for the full notices. The old links to `LICENSE` and `third_party/ruffle/` are gone,
  because their texts are now in the folder. Emscripten and emdawnwebgpu are added to the named pieces.

### The 14 files

They were rebuilt from the §23 sources: `git show a82ae9151:<path>` for 12 (o1heap = `o1heap.h` lines 1–15, libregexp =
`libregexp.c` lines 1–23), plus emsdk 5.0.0's `upstream/emscripten/LICENSE` and
`cache/ports/emdawnwebgpu/emdawnwebgpu_pkg/webgpu_cpp/LICENSE`. The result is byte-identical (`diff -r`) to W1's
prepared scratch copy. `emscripten-MIT-NCSA.txt` also equals swfrecomp-browser's copy (`cmp`).

| File | sha256 |
|---|---|
| `NotoSans-OFL-1.1.txt` | `dfdcfa2e83f9d092ff83da1bc2724cb96dd59a1b5e78bcd92843b23dcaf06176` |
| `SWFModernRuntime-MIT.txt` | `ec21e9aaf0261c516bb48240abe50015a3614c7b833d73d3a0c0b165ca4867d3` |
| `c-hashmap-BSD-3.txt` | `aef69c999c09cac662b6e12bb0cddff4470d4179470038d5ca407430904743f1` |
| `emdawnwebgpu-BSD-3.txt` | `7e1efc85a78732a13d7ddfc8b52912da7c8f8d3c6d334624b20e3f3a96297de0` |
| `emscripten-MIT-NCSA.txt` | `620a78084fc7ca97c0b5dea9abf891f3ffcadfdbf305276f099c9c4e12fc1d86` |
| `h263-rs-MIT.txt` | `d5d10768f75f8e966d8833fb8fabc2a4941b0179b755dc904478c06a18eb8049` |
| `libtess2-SGI-B-2.0.txt` | `582c43ef2eb5aba92c6fb92913194a966989ffb044aef5dee0e37590029a86a5` |
| `lzma-sdk-public-domain.md` | `6520747b1ddde934ff3f6e0791f238a4283bf426628d508709a115982b7c96b1` |
| `o1heap-MIT.txt` | `c07dfb44507ffd9cf06da28b6298ea9624064b3999362644d98305fdfaf2e744` |
| `quickjs-libregexp-MIT.txt` | `bc5974fe7de8f9f529e0f9b2857edeee3d045d169cb7fb46868f46e66e2e67f8` |
| `ruffle-MIT.txt` | `b12f1afef4ff4f9378bf963d47da381f209f50462b29aaa4abb927131cce5a5b` |
| `rust-flash-lso-MIT.txt` | `4c84f5a70aca20dc94ce9497da10a4becc1bfba0f62056a4fc85811e65700c3e` |
| `stb-MIT-or-PD.txt` | `bebfe904b14301657e4e5d655c811d51fd31b97c455b9cc2d8600d6bac6cff63` |
| `zlib.txt` | `0f854f426019c475697e17f1b0fa638270f6e700bc756d9bfe50d17268bd3281` |

### Gates (read-only)

The gates ran in a scratch `git clone --shared` of Archipelago-CC, detached at `origin/main` **`5ec25fb0cf`** (fetched
2026-12-02). Its submodule path held a `--shared` clone of seedling-wasm at `51e1e57`.
- `node scripts/procgen/seedling-wasm-readme.mjs --check` → `OK: the seedling-wasm README's \`seedling-wasm-builds\` region is what builds.json says` (exit 0).
- `node scripts/procgen/check-seedling-wasm-pins.mjs` → `ALL PASS — 4 pinned builds, four views in agreement` (exit 0).
- **Negative run, 13 files.** In the scratch submodule clone only (never pushed), `git rm licenses/zlib.txt` was
  committed. The gate exited 1 with
  `1 PROBLEM(S): FAIL: the submodule tracks licenses/ but not all of it — licenses/ is all-or-none, and these 1 of
  the 14 declared files are missing: licenses/zlib.txt`. After `reset --hard` back to `51e1e57`, it printed ALL PASS
  again. So the check does read the folder.

### Handoff

Sent the new head to `seedling-js-planning-29` (the owner of Archipelago's gitlink bump, ASK-FIRST) and
`user-decisions-liaison-8`, with the note "docs/licences only, no build or builds.json change; browser release 5 =
swfrecomp-browser 323490a is also available", plus the gate results. Archipelago pins `c9573e8` on `main`, so a
bump to `51e1e57` would take in W1's `5120fb4` as well.

### Next

- The W3C feTurbulence notice is still not in seedling-wasm's `licenses/` (§23 note). Adding it would change the
  declared list, so it needs Archipelago-CC first. Not asked for.
- The p4h `-ffile-prefix-map` rebuild still waits for Archipelago's next planned rebuild.

## 26. Browser AVM1 "doubled trace block" closeout (2026-12-02, session `browser-avm1-doubled-trace`)

The maintainer approved this on 2026-12-02 (coordinator `repo-cleanup-discussion-2`). It is the §24 smoke defect.

### What the doubling was

The work was double execution, not a doubled output sink, and the block did not repeat just once. A counter fixture
(MTASC `-main`, SWF 6) traced a `_root` counter and a `_global` counter from `main`, and a `_global` counter plus
`getTimer()` from the `onEnterFrame` handler. On the live Pages copy (master `65aabd683`) it printed `main root=1
global=1` **once**, then `handler ef=1`, `ef=2`, … `ef=2973`, one per frame. So `delete this.onEnterFrame` never
took effect, and the handler fired on every frame for as long as the page ran. The R5 smoke showed "twice" only
because `live_recompiler_run.py` stopped reading at its first 2 s poll that held a `done` line.

Ruled out: root frame 1 / `Test.main` runs once, and the host's `print`/`printErr` → `hostLog` sink logs each line
once (the AVM2 smoke stays single).

### Cause (in-browser recompiler only)

- The page compiles the generated C into a separate guest module (`docs/recompiler/pipeline_graphics.js`,
  `-DDYNAMIC_GUEST`, `-Wl,--allow-undefined`). `guest_loader.js` resolves the guest's FUNCTION imports against the
  host's exports.
- An `extern` DATA symbol has no such path. Only the five globals in `SWFRecomp/wasm_wrappers/bridge_globals.h` are
  bridged. Any other extern data symbol links to address 0 in the guest.
- `SWFRecomp/src/action/action.cpp:1811-1819` (at `65aabd683`) emitted the DefineFunction2 `this` preload with
  `extern MovieClip* g_event_this_mc; extern MovieClip root_movieclip; extern MovieClip* g_current_context;`.
  Lines 1877-1879, 1896-1897 and 1909 emitted `_parent`/`_global` with the same three plus
  `extern ASObject* global_object`.
- In the guest, the handler's `this` was therefore read from memory near address 0, not the dispatching clip. The
  `delete` went to the wrong object, so `onEnterFrame` stayed.
- The same fault broke the `_parent` / `_global` register preloads in any DefineFunction2 that has them.
- Proof by object scan: compiling the fixture's generated C the way the page does, then `llvm-objdump -t`, leaves
  exactly these undefined data symbols that the guest does not define.

**Hosts not affected.** deploy_example builds and the downloadable bundle link runtime and generated code into one
module, so the externs resolve. Checked with the pre-fix `docs2/examples/wasm_probes/closure_base_clip_root_frame`
deploy_example page: `wasm_probe_runner.py --probe closure_base_clip_root_frame` → pass, trace ok (5 lines, once).
Native graphics/no-graphics were never affected.

### Fix (`627aab5ce`)

- The recompiler now emits calls to three new runtime accessors, with the same semantics, instead of extern data:
  - `actionTakeEventThisMC()`: read `g_event_this_mc`, then clear it;
  - `actionPreloadContextMC()`: `g_current_context`, or else `&root_movieclip`;
  - `actionGetGlobalObject()`.
  The accessors are in `SWFModernRuntime/src/actionmodern/action.c` and are declared in `action.h`. Generated code now
  declares no runtime data extern except the bridged `g_override_this{,_set}`.
- Native: `regression/avm1_closure_base_clip_root_frame` passes in both modes. `avm1/define_function2_preload{,_order}`
  and `amf0_serde_suite` pass (no-graphics).
- Browser: a local `deploy_wasm_demo.sh --build` page printed the counter fixture's handler once. The AVM2 smoke
  (`avm2_contextmenu_stub`) still prints its 4 lines once.
- The Pages deploy is run `46943061405` (Deploy step success; `build_info.json` commit `627aab5`). On the live page
  the guarded AVM1 smoke prints `EXPECT OK: 5 lines`.

### Guards

- `tools/browser-test/live_recompiler_run.py --expect=FILE [--settle=S]`: after the first `done` line it waits S
  seconds (default 3), then requires the PREFIX-filtered trace to equal FILE's PREFIX lines exactly, and exits 1
  otherwise. Against the pre-fix live page it printed `EXPECT FAIL: 255 trace lines, expected 5`. Release smoke:
  `live_recompiler_run.py <fixture>/test.swf "BC:" URL 180 --expect=<fixture>/output.txt`.
- `tools/browser-test/guest_extern_data_scan.sh FIXTURE_DIR…`: compiles a fixture's generated C as the guest does and
  fails on any undefined data symbol the guest does not define, so it catches the whole class without a browser.
  - Fixed fixtures print `ok`.
  - The negative control, stale pre-fix `avm1/as_setup_error` output, fails and names all four symbols.
  - Run `verify_output.py --test=NAME` first, so the generated C is current.

### CI

- Run `46943013109`: graphics, `categories=all`, on `627aab5ce`. Conclusion success; every shard completed.
- Results branch `1137b0d5b`, merged into master.
- `corpus_status_diff.py 627aab5ce WORKTREE --per-suite`, over a 5075-row intersection: effective 4972 → 4970.
  Gains 0, new crashes 0. Two pass→fail moves, **neither from this change**:
  - `avm1/global_proto_decls`, ruffle_matched → output_mismatch. Our output is unchanged: 4512 lines, 3019 diffs
    against `output.txt`, exactly as in the previous run. A local graphics run on the checked-in mirror still grades
    ruffle_matched (`diffs 3019 ⊆ ruffle 4512`). Upstream Ruffle changed the test's goldens on 2026-12-01
    (`cf438d3c7`, "avm1: Define PrintJob.prototype properties lazily", with `20c4903ab` for NetStream), so CI's freshly
    downloaded `output.ruffle.txt` no longer covers our diffs. This is mirror drift.
  - `avm2/allow_networking__none`, pass → output_mismatch. CI's expected output now has a `SecurityError` for
    `NetConnection.connect(url)` under `allowNetworking=none`. The upstream commit is `04e69d266`, "tests: Test
    NetConnection.connect with allowNetworking" (2026-12-01). The local mirror does not have it yet. It is an AVM2 test
    that this AVM1 emission change cannot reach: a new upstream expectation, a feature gap for the corpus ladder.
- No no-graphics leg. The change is in shared runtime and recompiler code, with no no-graphics-only arm. The fixture
  passes in no-graphics locally.

### Release 6

**Worth cutting.** Release 5 (`323490a`) has the bug in both halves: the recompiler emits the externs, and its host
lacks the accessors. So every AVM1 SWF run in its in-browser host gets a wrong `this` in clip event handlers
(`onEnterFrame`/`onLoad` dispatched with `this_obj = NULL`), plus wrong `_parent`/`_global` preloads. That is a large
share of AS2 movies, not just this fixture. A release on `627aab5ce` or later fixes both halves together. A
release-6 guest needs a release-6 host, because the new guest imports the new accessor functions. Make the smoke for
that release the `--expect` run above.

## 27. R6 closeout (2026-12-02, the R6 release session)

The maintainer approved release 6 in the coordinator session `repo-cleanup-discussion-2` on 2026-12-02 ("Yes
please"). It carries the §26 fix (`627aab5ce`) in both halves: the guest the recompiler emits, and the host.

### Result

| Item | Value |
|---|---|
| Release commit | swfrecomp-browser `main` `e410185` ("Release 6"), pushed (no force, no tag; releases 1–5 are untagged) |
| `release.json` `source.commit` | `5e885dc74f222c3a31c3f4210bf6460b2331ab69` (SWFRecomp-CC `origin/master` HEAD at build time, ≥ `627aab5ce`) |
| `release.json` `source.page.commit` | `5e885dc74f222c3a31c3f4210bf6460b2331ab69` |
| `source.buildInputsUnchanged` | **holds**: from = to = 5e885dc74, `diff: []` (the dry run printed "build-input diff none") |
| Flag | `EMCC_CFLAGS="-ffile-prefix-map=$HOME=~"` (double quotes, expanded at build time); recorded unexpanded in `source.recipe` and `source.toolchain.EMCC_CFLAGS` |
| emsdk | 5.0.0 (`a7c5deabd7c8`) |
| Built | `deploy_wasm_demo.sh --build` in the detached scratch worktree `SWFRecomp-CC-r6` (removed afterwards), under `flock /tmp/swfrecomp-cpu.lock`, `EMCC_CORES=4`, `taskset -c 0-3`. No source file was edited |
| Changed vs release 5 | 11 files: `SWFRecomp.wasm`, both hosts (`.js` + `.wasm`), `bundle/runtime` `action.{c,h}` + `manifest.json`, `build_info.json`, `release.json`, README. Since `a82ae9151` the build inputs changed in 3 files only (`action.c`, `action.h`, `action.cpp`) |
| Live | swfrecomp-browser Pages `46958711301` success; `recompiler/build_info.json` there says `5e885dc74` |

### Home-path checks (every built file: SWFRecomp.{js,wasm}, build_info.json, host/, bundle/; 177 files)

- `grep -ac "$HOME"`: 0 in all. User name (case-insensitive, `-a`): 0. `release.json`, README: 0.
- `strings | grep /home/`: 0 in all three `.wasm` files. As in releases 4 and 5, three `.js` files (SWFRecomp.js,
  host/graphics_host{,_avm2}.js) have 1 hit each, Emscripten's virtual `/home/web_user`, and nothing else.
- `check_personal_info.sh ~/CC/swfrecomp-browser`: clean.

### Smoke test (local `python3 -m http.server` over the release repo, WSLg Chrome SwiftShader, `--enable-features=Vulkan --use-vulkan=swiftshader`; functional only)

- **AVM1** `regression/avm1_closure_base_clip_root_frame`, `"BC:" … 180 --expect=output.txt`: **`EXPECT OK: 5 lines`**
  on the first run. Release 5 printed the block repeatedly (§26).
- **AVM2** `regression/avm2_contextmenu_stub`: **`EXPECT OK: 4 lines`**, twice. The brief's "pick its trace prefix"
  does not work here. The fixture's 4 lines share no substring that the host banner lines lack, and they have no
  `done` line, so `--expect` with a prefix either drops trace lines or picks up banners (an empty prefix gave
  `EXPECT FAIL: 10 lines`, though the trace itself was right). Fixed in the guard: `live_recompiler_run.py` now
  takes `--after=MARKER`, and only host lines after the first line containing MARKER count. The run that passed:
  `live_recompiler_run.py <fixture>/test.swf "" URL 90 "--after=[HEAP] Initialized" --expect=<fixture>/output.txt`.
  (`=== SWF Execution Started` is too early a marker, because the `[HEAP]` banner follows it.)
- Runs: AVM1 1 of 1. AVM2 6 in all: 1 empty-prefix FAIL (the guard problem above); 2 with the early marker (5
  lines with `[HEAP]` included; 0 lines, compile lost to the flake); 3 with the final marker (1 lost to the known
  flake, "Compiler worker hiccup (oneshot canceled); retrying 2/2", then 2 OK).
  `@wasmer/sdk` `unreachable` panics show in the error log of every run, passing ones included, as before.

### Licence rows

None added or removed. Between `a82ae9151` and `5e885dc74`, `THIRD_PARTY_NOTICES.md` and
`SWFModernRuntime/third_party/` are unchanged, and the only build-input changes are the three project-code files
above. `LICENSE` is byte-identical. The README's licence paragraph now names `5e885dc74` and links that commit's
notices and Ruffle attribution table. It says no piece was added or removed between release 4 and release 6.

### Untouched

Nothing in Archipelago-CC (its train 281 bump to `323490a` is its own; it can move to `e410185` when it chooses), and
nothing in seedling-wasm.

### Next slice

None required. Archipelago-CC may bump its swfrecomp-browser gitlink to `e410185`. Release smokes should use the two
guarded commands above.

## 28. D5 closeout (2026-12-02, session `d5-blind-review-5-docs`)

The maintainer's rulings on the fifth blind review (history repo,
`SWFRecompDocs/plans/repo-cleanup/blind-review-5-2026-12-02.md`, snapshot `cb71dcb98`). Docs and generators only; no
CI run, because no CI publish code or workflow changed (the generators are run by CI, but only their text changed).
Every commit subject in this slice follows ruling 9.

### Ruling 1: README headline table (`6fa4b3bd5`)

The README's "Headline results" now copy `RUFFLE_RESULTS_GRAPHICS.md` (run of 2026-12-02, commit `627aab5cee57`):
**4,734 upstream rows, 349 regression, 5,083 in all**; upstream shares about 93% pass (93.5%), about 4%
`ruffle_matched` (4.2%), about 2% failing (2.3%); regression 348 of 349. The table is headed "Upstream corpus (4,734
rows)", so which figures are upstream-only is explicit. The fixed run link (`46193817906`, finding P7) is gone; the
README links the table.

Drift guard, the cheaper option: `SWFRecompDocs/scripts/check_readme_figures.py` (documented in that directory's
README). It reads the bold "Upstream corpus" and `regression` rows of the results table and fails when the README's
row counts differ at all or its shares are more than one point off. Tested both ways: 9 of 9 agree on the current
tree; a README copy with "about 96%" fails on the Pass share. `.claude/pipeline-handoff.md` "merging" step 4 runs it
after every graphics results merge and updates the README in its own commit when it fails. No CI publish code
changed, so no CI run was needed.

The brief's figure "4,726 upstream" was the 2026-11-28 count. The live table has 4,734: avm1 795 → 802 and avm2
1,354 → 1,355 from upstream syncs, and regression 347 → 349.

### Ruling 2: one corpus total (`6fa4b3bd5`)

The exact total appears once, in the README, which also explains rows vs tests (variant rows) once and links
`variant-grading.md`. `GETTING_STARTED.md` §5, `ARCHITECTURE.md` §4, `ruffle-tests/README.md` and `CLAUDE.md` now say
"about 5,000 graded rows" and link the README. `PROJECT_STATE.md` "In brief" gives rounded, dated shares (graphics run
of 2026-12-02) and links the README and the table. `ruffle-tests/results/README.md` no longer quotes 4,931 → 5,073.
`.claude/pipeline-handoff.md` no longer quotes 5,073. Left alone, because they are dated records rather than current
claims: `variant-grading.md` and the dated arc logs.

### Ruling 3: `RUFFLE_COMPARISON.md` (`4ce6b4dfd`)

`scripts/generate_ruffle_comparison.py` no longer prints a Ruffle percentage. The headline bullet reads "Ruffle's
flags: 4,148 rows carry no `known_failure` or `ignore`... not a run of Ruffle and not a pass rate to compare with
ours", and the single-variant bullet drops its Ruffle percentage too (our 97.1% stays). A local regeneration also
leaked this tree's untracked nested `from_avmplus/as3/Vector*` results dirs into the "Totals" note, which is the trap
`ruffle-tests/results/README.md` warns about. So the committed file keeps the CI-published text, with only the two
changed bullets spliced in. The next CI publish regenerates the whole file from the fixed generator.

### Ruling 4: stubs stay

No change.

### Ruling 5: attribution pointer (`dd0711fd5`)

`SWFModernRuntime/third_party/ruffle/README.md` line 5 now says "used under the MIT option" and points to its own
"Scope and method" section and to ARCHITECTURE §6, not to this plan. The docs-index row for this plan is unchanged.

### Ruling 6: `CURRENT_STATUS.md` banners (`dd0711fd5`)

Each of the five `ruffle-tests/tests/swfs/{avm1,avm2,from_avmplus,from_gnash,from_shumway}/_investigation/CURRENT_STATUS.md`
now starts with one line: "Historical log, last substantive update <date>". The dates are the latest dated entry
in each file: 2026-07-29, 2026-07-30, 2026-07-29, 2026-09-18 and 2026-07-30. The line links `PROJECT_STATE.md` and
the results table. Nothing else in those files changed. `SESSION_START_GUIDE.md` step 2 called them the files to
read for a suite's status; it now calls them historical logs. `CLAUDE.md`'s "Per-suite status" line now reads
"Per-suite history".

### Ruling 7: upstream reports index (`8c9b109a6`)

The two lead reports were checked against the report files themselves. `avm1/movieclip_hittest_shapeflag` is strong:
not `known_failure` upstream, Linux and Windows FP32 agree, and nothing was found upstream. `#3244` is only possibly
related. `avm1/goto_rewind_movieclip_replace` is known upstream, as Ruffle PR #25344. `scripts/generate_upstream_reports.py`
now writes the index in this order: a short version for a Ruffle developer (1 + 1, and the other 106 are not worth
filing one by one); the findings; "The rest, by kind" (36 host-dependent or trivial, 70 image); the counts; then the
unchanged tables. Regenerated: only the index changed, and the 108 report files are byte-identical.
`python3 ruffle-tests/apply_flash_fixes.py --check` passes ("coverage OK"). The check's `**N reports:**` pattern is
kept in the counts section.

### Ruling 8: per-test `_results/*.json` on master (OPEN)

Deferred by the maintainer. Untouched. **Open design slice:** stop tracking per-test `_results/*.json` on master and
keep only the summary tables (blind review 5, C7).

### Ruling 9: commit subjects (`59f793f93`)

`CONTRIBUTING.md` "How changes land" and `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md` now say that the subject states
what changed in plain words, and that slice names, § numbers, ruling codes and session numbers go in the body. The
rule applies forward only.

### Ruling 10

Not this slice (seedling-wasm; the coordinator routed it to Archipelago).

### Other factual errors fixed in docs this slice edited

- README: the regression sentence said "all of its 347 fixtures pass". The table says 348 of 349.
- README: the fixed run link `46193817906` (2026-11-28) sat beside tables from run `46943013109` (P7). Removed.
- `PROJECT_STATE.md` "In brief" quoted 4,426 / 200 / 100 of 4,726 (2026-11-28). It now gives the 2026-12-02 shares.
- Not fixed, out of this slice's scope: the misplaced `decimal_shift` comment at `action.c:74203` (P1, code), the
  licence-file preamble (P3), the sitelock note (P4), the CLAUDE.md human-first note (P5), and the fresh-clone re-run
  (P6).

### Next slice

Ruling 8, the `_results/*.json` tracking design, when the maintainer schedules it.

## 29. Item 8 design (2026-12-02, session `results-off-master-design`)

Design only, for ruling 8 (§28): [`results-off-master-design.md`](results-off-master-design.md). Inventory of every
reader and writer of the per-suite `_results/` files and the tables, measurements (15.7 MB tracked, ≈6 MB raw /
≈0.36 MB packed per publish, ≈176 MB packed in history), four options, and the open questions. **Recommended: A** —
results stay only on `ruffle-test-results`, master keeps `ruffle-tests/results/*.md`, sessions stop merging and diff
`<publish commit>^ <publish commit>` on the branch. Nothing changed; awaiting the maintainer's ruling.
