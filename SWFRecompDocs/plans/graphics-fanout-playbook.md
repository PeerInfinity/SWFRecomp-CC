# Graphics fan-out playbook

**The graphics analog of the polish-sweep method** (`polish-sweep-arc.md` §0 +
`parallel-fanout-wave-pattern`): how to run a corpus session on the PIXEL axis
with the same one-line kickoff the trace sessions use. Built by session 9
(2026-08-01, the graphics *setup* session — wave reports in
`SWFRecomp-CC-history:SWFRecompDocs/plans/session9-graphics-setup-reports/`), which shipped the three instruments this
doc orchestrates:

- `scripts/image_triage.py` — mechanism clustering + the ranked board
- `scripts/image_status_diff.py` — image-axis regression accounting
- `ruffle-tests/render_canary.py` + `render_canary_tests.txt` — local A/B canary

Standing facts that override intuition imported from the trace side:

1. **Image comparisons never gate trace pass/fail.** The two axes are
   independent instruments; do not average them or read a rise in one as
   progress on the other (`graphics-image-baseline.md` §"What this instrument
   can and can't tell us").
2. **The unique-comparison denominator is 566**, not 567 —
   `from_shumway/avm1/*` double-counts one nested comparison (w1a §6).
3. **The pixel gap is structural, not AA** — and mechanism/magnitude are
   near-collinear at the extremes: `hairline_edge_drift` owns almost all
   near-passes (the lavapipe-AA gap, mostly unfixable), `blank_render` owns the
   catastrophic band. **A near-pass ranking alone aims the session at the least
   fixable cluster.** Rank by mechanism first (w1b).
4. **CI's lavapipe is the grade; local Dawn is not pixel-identical to it.**
   Local renders answer "did my change move the pixels"; only CI answers "are
   the pixels right".
5. Renders are byte-deterministic locally AND on CI — two runs at one SHA are
   identical. A "fluctuating" image result is a bug, not noise.

## 1. Session shape (two-wave, one CI run)

Same as the trace fan-out (`parallel-fanout-wave-pattern`), with these
graphics-specific substitutions:

**Kickoff (coordinator, ~15 min).** Regenerate the board — it goes stale the
same way the near-pass list does:

```bash
git fetch origin ruffle-image-results
mkdir -p <scratch>/image-results
git archive origin/ruffle-image-results | tar -x -C <scratch>/image-results
python3 scripts/image_triage.py --images-dir <scratch>/image-results --jobs 4 \
    --out <scratch>/board.json --markdown <scratch>/board.md
```

22–25 s. The board gives cluster totals, cluster×band cross-tab, per-test
roll-up, disposition flags, and frame-phase suspects. Check the PROVENANCE
line: the board is only as fresh as the last merged `images=true` run.

**Wave 1 — diagnosis, parallel, read-only.** Briefs assign *clusters* (the
mechanism key), not bands. Per standing rule, every brief checks its targets
against ACCEPTED_DIFFS.md / RUFFLE_VS_FLASH_DIFFERENCES.md /
`ignored_tests.txt` — but note the **hard/soft disposition split** (§3): a
trace-axis disposition does NOT excuse a pixel failure. The fixability oracle
for a cluster is `ruffle-tests/triage_image_tests.py` (us-vs-Ruffle-vs-Flash
three-way; needs the Ruffle exporter built at `~/CC/ruffle`): B-FIXABLE means
the correct output is demonstrably achievable, A-INHERENT means Ruffle can't
match Flash either → ACCEPTED_DIFFS candidate.

**Wave 2 — implementation, parallel, isolated worktrees.** Each agent follows
the worktree recipe (§5), captures a `before` canary leg FIRST, implements,
then delivers `git diff` → patch + report + an expected-flip ledger naming
each comparison it should flip on CI. Nothing commits.

**Merge + closeout (coordinator).** Apply patches serially; after each
runtime-touching patch, `render_canary.py compare` against the pre-merge leg
(only the patch's own ledger entries may DIFFER). Then ONE CI run:

```bash
gh workflow run ruffle-tests.yml --ref master \
  -f mode=graphics -f categories=full -f images=true
```

After it completes: merge `origin/ruffle-test-results`, then run the
accounting (§4), then dispatch a `deploy-pages.yml` run — the dashboard does
NOT refresh itself when results merge.

## 2. The board: regeneration + clustering keys

- **Regenerate every session.** Both inputs move: the per-suite
  `_results/image_results_graphics.json` stems update on every merged
  `images=true` run, and `ruffle-image-results` is force-pushed (one commit,
  no history) so the PNG set is always exactly the last run's failures.
- **The clustering key is the 15-way mechanism classifier** (w1b §2,
  implemented in `image_triage.py`): same_geometry_wrong_fill,
  hairline_edge_drift, blank_render, missing_element, content_displaced,
  extra_element, diffuse_mixed, halo_penumbra, row_banded, unrelated_content,
  global_color_shift, no_render, offset_translation, whole_frame_wrong,
  localized_region. Expect the productive key to CHANGE between sessions the
  way trace clustering keys did (polish-sweep lesson) — the classifier's
  feature dump (`--test suite/name`) is the raw material for inventing the
  next key.
- **Never trust the published `.difference.png`** — it is ×4-brightened and
  alpha-mangled. `image_triage.py` recomputes diffs from actual+expected;
  anything else must too. And on Pillow ≥9.2, RGBA `getbbox()` defaults to
  alpha-only — pass `alpha_only=False` or you'll miss every RGB-only change
  (w2-3 trap).
- **Frame-phase suspects outrank their cluster.** A test whose own frames
  disagree about the mechanism is usually a timeline phase bug wearing several
  costumes (the gnash `simple_loop_test` lesson — its ACCEPTED_DIFFS entry
  covered frames 1–2 only, and the entry now carries an
  `<!-- image-axis: ... -->` scope marker; the board prints these tests even
  when dispositioned).

## 3. Dispositions: hard vs soft

Applying `ignored_tests.txt` the way trace filtering does would delete 113 of
403 failing comparisons from the board — including whole families
(Stage3D, bitmapdata, focusrect) whose ignore entries are *trace-axis* triage
written before any implementation existed. So `image_triage.py` splits:

- **Hard (excluded):** an image-axis doc entry (ACCEPTED_DIFFS et al. whose
  scope covers the comparison) or the GLOBAL `ruffle-tests/ignored_tests.txt`.
- **Soft (kept, flagged `[trace-ign]`):** suite-local ignore lists and
  trace-axis doc entries.

When a session dispositions a pixel failure permanently, write the doc entry
with an explicit `<!-- image-axis: ... -->` scope marker so the board can
enforce it per comparison and per frame.

### Image-axis dispositions of record

Every entry below lives in
`ruffle-tests/policy/ACCEPTED_DIFFS.md` and carries the
`<!-- image-axis: ... -->` marker `image_triage.py` reads. Keep this list in
sync when a session adds or narrows one — the board's "hard" exclusion set is
exactly these markers plus the global `ignored_tests.txt`.

| comparison(s) | mechanism | scope / standing invariant |
|---|---|---|
| `visual/video/colorconversion/h263 output` | Spark IDCT precision | 10 808 channels, max 2 |
| `visual/video/deblocking output` | Spark IDCT precision, one Cb level | 104 channels, max 4 |
| `avm1/netstream_play_flv output` | Sorenson Spark pixel parity | 44 channels, max 3 |
| ~~`visual/simple_shapes/masks output` + `…/masks_equal_clipdepth output`~~ | **RETIRED s22 (`w2-float-verts`): not a tie — integer-twip vertex quantization in the recompiler; both render 0 outliers with the sub-twip remainder kept (`SWFRecomp-CC-history:SWFRecompDocs/plans/session22-fanout-reports/w1-stroke-staircase-report.md`).** History: **NARROWED s16** — was "1-sample rasteriser tie" for all 1738 channels; 1474 of them were our mask stencil rasterising the masker's STROKE (fixed s16). | now scoped to the **359 interior** channels measured after the fix (1738 → 359, mean 0.4927 → 0.0940; curve flattening / AA). A residual materially above ~359 is NOT covered. |
| `avm2/bitmapdata_applyfilter_blur output` | **RE-DISPOSITIONED s26/s27 (RvF, `RUFFLE_VS_FLASH_DIFFERENCES.md` §`bitmapdata_applyfilter_blur`)**: the golden is Ruffle's own blur, cropped at the sourceRect; Flash grows the output (Flash capture `SWFRecomp-CC-history:SWFRecompDocs/plans/flash-oracle-captures/bitmapdata_applyfilter_blur/flash.png`). Ours == Flash outside the text bands (0 px over 1); the bands are Flash's device serif vs Ruffle's default font. (History: s16 text-band entry, RESOLVED s21 w2-noto-d1.) | ~47.5 k outliers vs the Ruffle golden, max 238 (s27 `cceb5133a`). Above that, or any ours-vs-flash.png diff over 1 outside rows 87–104 / 305–323 / 523–545 ⇒ re-triage the blur path. |

**Explicitly NOT dispositioned (do not add):**

- `visual/filters/blur_quality` — **NO-GO on a disposition (s16).** The premise
  "goldens disagree by 1 LSB → band ceiling" does not survive: the baseline is
  166 986 outliers at **max diff 9 against tolerance 6**, a 3-level overshoot
  compounded over 9 passes, not a tie. The 1-LSB fact
  (`SWFRecomp-CC-history:SWFRecompDocs/plans/session15-fanout-reports/wave1-gfx-blur-morphratio.md` §2.6) is about
  `blur_quality` and `blur_fractional`'s goldens disagreeing *with each other*;
  it bounds the achievable precision, it does not explain a 9-unit gap. And
  **neither test is `known_failure` upstream**, so current Ruffle clears both at
  these tolerances — an achievable answer exists, and dispositioning it would
  freeze a solvable bug (the inverse of the `avm2-net-tranche2` trap).
  **Completion mechanism to flip this to GO-for-a-fix:** build the Ruffle
  exporter at `~/CC/ruffle`, dump an intermediate blur pass for one
  `quality ≥ 7` tile, and fit our per-pass rounding to it (the
  `triage_image_tests.py` oracle route) — measured, our per-pass response is
  `0.9951·v + 1.02` against the golden's `0.9980·v − 0.5`; or move
  `bd_apply_filter` onto the GPU shader that produced the golden's sampling
  path. Until then it is a large band move already banked (821 415 → 166 986 in
  s15), not a ceiling.
- `visual/cache_as_bitmap/morph` — **NO-GO on a disposition (s16), twice
  recommended for one in s14/s15 and refuted both times.** All 2832 outliers are
  the red channel of one flat interior fill, expected 84 vs ours 85: Ruffle's
  `lerp_color` truncates on the u8 scale and we rounded. Fixed in s16
  (`tag.c::morph_lerp_color_u8`). Any future disposition request here must first
  explain why 84-vs-85 is not the truncation rule our own AVM2 path already
  implements.

## 4. Regression accounting

After merging a new `images=true` run:

```bash
python3 scripts/image_status_diff.py <prev-results-merge-sha> master
```

- READ THE PROVENANCE BANNER first. The stems only change when an images run
  merges; exit 2 means both sides are the same run and the diff is vacuous.
  Each side names the run's `git_sha`/`run_url` — verdicts describe the RUN,
  not the ref you passed.
- **pass→fail on the intersection = regression**, same bar as the trace side.
- **BAND MOVES are the graphics-only extra**: fail→fail is the common case, so
  a fix or regression usually shows as a band move, not a status move. A
  worsening band on a test an agent touched needs an explanation in the
  closeout even though no status flipped.
- The expected-flip ledgers from wave 2 give per-patch attribution, exactly
  like the trace sessions' ledgers.
- An `images=true` closeout run also refreshes the baseline doc:
  `python3 scripts/image_baseline_report.py --stem=graphics`.

## 5. Worktree recipe (w1a, verbatim rules)

A fresh `git worktree` has no test data (all suites gitignored except
`regression`) and no `SWFRecomp/build`. **Do not run `download_tests.sh` in a
worktree, and do not point `--tests-dir` at the main tree in a fan-out**:
`verify_output.py`'s `recompile_swf()` rmtrees and regenerates
`Recompiled*` caches *inside the shared test directory* with an mtime-reuse
heuristic — an agent carrying a `SWFRecomp/` change poisons the cache for
every other agent (silent false results), and two agents on the same test can
rmtree each other mid-build. Instead:

```bash
MAIN=~/CC/SWFRecomp-CC   # the live (non-worktree) checkout
WT=$(git rev-parse --show-toplevel)
mkdir -p "$WT/ruffle-tests/tests/swfs/visual/filters"
cp -r "$MAIN/ruffle-tests/tests/swfs/visual/filters/blur_quality" \
      "$WT/ruffle-tests/tests/swfs/visual/filters/"
python3 "$WT/ruffle-tests/verify_output.py" \
    --tests-dir="$WT/ruffle-tests/tests/swfs/visual" \
    --test=filters/blur_quality --mode=graphics --images --diff
```

Copy whole test directories (~100 KB each; the entire graded corpus is
~212 MB), keep them at the canonical in-worktree suite path (an out-of-corpus
path mislabels `suite_tag()`), and copy `SWFRecomp/build` from the main tree
ONLY for runtime-only patches — a `SWFRecomp/` change needs a cmake rebuild in
the worktree AND `--recompile`. In a worktree, `DAWN_INSTALL` mis-resolves;
`render_canary.py` auto-falls back to `~/CC/dawn-install`, raw verify runs
need it exported. Main-tree `--tests-dir` is acceptable for exactly one case:
a single agent working alone whose diff does not touch `SWFRecomp/`.

## 5a. Cloud workers (added s21, 2026-09-28)

> **Since 2026-11-28 (repo-cleanup S1, decision D3) reports live in the history repo.** The session dir
> `SWFRecompDocs/plans/sessionN-fanout-reports/` is created, committed and pushed in
> `PeerInfinity/SWFRecomp-CC-history` (checkout `~/CC/SWFRecomp-CC-history`), never in the main repo. Workers
> clone it to read their briefs; they still deliver on `fanout/<slug>` in the main repo, at the same relative path,
> and the coordinator lands code with `tools/coord/land_branch.sh` and archives reports with
> `tools/coord/archive_branch.sh`. Brief template: `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md`. Older sections of
> this playbook that say "archive to master" mean the history repo now.

A wave-2 slot can run as a Claude Code **cloud session** instead of a local
worktree subagent. First used for `w2-edittext-filters` in s21, when a 100-test
render A/B was going to take ~3 h on the shared 8-core box. Mechanics, verified
end to end, are in memory `cloud-session-launch-cli`. This section is the
procedure.

**When to use one.** A slot whose verification is long (a large render-canary
A/B, both CI modes) and which **hasn't started, or is still early**. The cloud
box is the worker's own (4 CPU, 15 GB), so it takes load off the local machine
instead of competing for it. Do **not** move a slot that is already in final
verification: a cloud worker restarts from the brief, so the rebuild, corpus
download and diagnosis are paid again. Cloud workers do not fan out their own
subagents.

**Environment.** "SWFRecomp fan-out" (`env_01QSs9FrDsLyis2RzQXg1UrW`). Its
setup script is versioned at `scripts/cloud_env_setup.sh`; the user pastes it
into the environment on claude.ai. It installs the apt deps and Pillow and
downloads the prebuilt Dawn (repo `PeerInfinity/dawn-prebuilt`, tag
`dawn-620a520f`, sha256-checked) to `/root/CC/dawn-install`, with a
`/home/user/dawn-install` symlink so `verify_output.py`'s default resolves.
Graphics mode then runs on llvmpipe. Status file: `$HOME/CC/SETUP_STATUS`. The
session's auto-mode classifier denies ad-hoc downloads of that prebuilt from
inside a session. **Never work around that**: the setup script is the
sanctioned path.

**Input is the launch prompt only.** Cloud→local messaging does not exist, and
local→cloud SendMessage is held. A one-routine-per-target recipe exists (see
the memory) but is fiddly, so write the prompt as the whole brief. The cloud
clone sees only **pushed** commits, so:
1. Archive whatever the worker needs into
   `SWFRecompDocs/plans/sessionN-fanout-reports/` **in the history repo and push
   it** (D3; before S1 this was master): the brief, any WIP patch, measurements,
   canary list. Local scratchpad paths are invisible to it.
2. The prompt must include:
   - `git fetch origin && git checkout -B fanout/<slug> origin/master` (this
     avoids the stop hook's "unpushed commits on claude/<slug>" nag);
   - the recompiler build;
   - `download_tests.sh <categories>` **without `--clean`** (only `regression`
     is in git);
   - `SWFRECOMP_COMPILE_TIMEOUT=2400` and `-P 2`;
   - `git clone --depth 1 https://github.com/PeerInfinity/SWFRecomp-CC-history /root/history`
     (the headers in `tools/coord/templates/` carry this line);
   - a pointer to `BRIEFS_COMMON.md` (in that clone), noting that its shared-machine and
     worktree rules don't apply, but everything else does;
   - the task;
   - the verification bar;
   - the delivery below.
3. Tell it to delete stray generated files (`output.actual.png`, `Recompiled*`,
   `_results` edits) before committing.

**Delivery.** The user has approved cloud workers pushing to a scratch branch,
`fanout/<slug>` **only**, never master. This is the one exception to trunk-only,
and it applies to cloud workers alone. The worker commits:
- its source changes;
- `SWFRecompDocs/plans/sessionN-fanout-reports/<slug>.patch` (the history-repo path; the branch is never
  merged, so nothing lands in the main repo's docs), i.e.
  `git diff origin/master -- <source dirs> ruffle-tests/render_canary_tests.txt`;
- `<slug>-report.md`.

It then runs `git push -u origin fanout/<slug>`. The report file in the branch
is the deliverable, because `get_run_log` truncates long messages. A NO-GO
pushes its report too.

**Launch and watch.**
```bash
scripts/fanout_cloud_worker.sh <slug> <prompt.md>   # prints session id + URL
# then (run_in_background, shell-observable, no log polling):
until git ls-remote --exit-code origin refs/heads/fanout/<slug> >/dev/null; do sleep 120; done
```
Check the first minute of `RemoteTrigger get_run_log session_id=session_…` for
"Setup script … OK" and the branch checkout. Record the session id in
`AGENT_LAUNCH_ORDER.md`.

**Merge.** `git fetch origin fanout/<slug>`, then land the code with
`tools/coord/land_branch.sh` (or take the patch file from the branch) through the
same serial per-patch headline re-check as any local patch, and stage by name.
Archive the report with `tools/coord/archive_branch.sh` and push the history
repo. Delete `fanout/<slug>` afterwards (in the approved plan), once
`archive_branch.sh` prints 0 NEW / 0 CHANGED for it. **Moving a running local slot:** TaskStop the agent, confirm its
detached capture processes are gone (`ps` filtered by its worktree hash), and
archive its newest WIP patch plus a status table to the history repo. Then brief the
cloud worker to start from that WIP rather than from scratch.

**Cloud-first mode — user directive 2026-10-16 (supersedes the hybrid mode below for s22).** "Any
step that would make sense to run in the cloud runs in a cloud session, to minimize local CPU
usage", Opus everywhere. This is the all-cloud mode above in practice: wave 1 runs as cloud workers
too, delivering report-only branches. Local work is limited to merging, CI dispatch, results
accounting, and the exporter oracle. Workers put exporter needs under `## LOCAL ORACLE REQUESTS`
instead of blocking on them. Cloud graphics runs Dawn on mesa lavapipe, the CI rasterizer family,
so a worker can grade a row absolutely after proving its before-render byte-identical to CI's
actual PNG for that row. Common brief: `SWFRecomp-CC-history:SWFRecompDocs/plans/session22-fanout-reports/BRIEFS_COMMON.md`.

**Hybrid session mode — user directive for s22 (2026-09-29): diagnose locally, implement in the
cloud, one CPU-heavy local task at a time, Opus everywhere, same total size as s21.**

- **Wave 1 (diagnosis) runs LOCALLY**: it needs `~/CC/ruffle` (our local exporter edits), the
  Ruffle exporter oracle, and the synced corpus. Several diagnosis agents may be live at once,
  because reading and reasoning are cheap. **Only ONE CPU-heavy local task may run at a time**:
  any gcc/test compile, `verify_output.py`, `render_canary.py`, cargo/cmake build, or exporter
  run. That includes the coordinator's own headline re-checks and local merge verification.
  Enforce it with one shared lock that every brief requires:
  ```bash
  LOCK=/tmp/swfrecomp-cpu.lock      # the same path for every agent and the coordinator
  flock "$LOCK" python3 ruffle-tests/verify_output.py ... # wrap EVERY heavy command
  ```
  A long sweep holds the lock for its whole duration. Briefs say to keep sweeps short and argued
  (scope by argument, not volume), and to run under the lock ONE command at a time, never a whole
  background queue. `-P 1` inside the lock.
- **Wave 2 (implementation + canary) runs in the CLOUD** whenever the slot needs nothing that
  only exists locally. The procedure is §5a above plus `scripts/fanout_cloud_worker.sh`. Before
  launching, the coordinator archives the wave-1 report plus any oracle outputs (to master then; to the
  history repo since S1) and PUSHES. A slot that needs a fresh Ruffle-exporter run, our local Ruffle edits, or a Windows /
  real-GPU browser probe stays local, under the lock. Cloud workers can read upstream Ruffle
  source via `git clone --depth 1 https://github.com/ruffle-rs/ruffle`.
- **Opus for everything**: coordinator, local agents (`model: "opus"`), cloud workers (the account
  default; confirm `init: model=claude-opus-*` in each worker's first `get_run_log`).
- **Size = s21's**: about 7 wave-1 diagnosis slots, about 20-22 wave-2 slots, 3-4 grading runs,
  one closeout. Stop funding new slots once that budget is reached, even if leads remain; put
  them on the s23 board.
- **Resuming** a finished cloud worker uses the one-routine-per-session recipe (memory
  `cloud-session-launch-cli`), or a fresh worker briefed with the first worker's pushed report.
  A finished LOCAL diagnosis agent can still be resumed with SendMessage, but only to write a
  cloud brief, not to implement locally.
- **Concurrency**: at most about 8 cloud workers live (Opus usage limits). Local diagnosis agents
  are bounded by the lock, not by a count.

## 6. Canary rules

- **Tool:** `ruffle-tests/render_canary.py capture --label X` / `compare A B`,
  standing set `ruffle-tests/render_canary_tests.txt` (20 tests / 37
  comparisons; tier 1 = CI-passing, tier 2 = A/B-only; `regression/` 3×, per
  the standing rule that every canary includes that suite). Warm ~3 s/test at
  `-P 2`; a full double-leg check is ~10 min cold, ~2 min warm.
- **Bar: md5 equality.** Local Dawn is byte-deterministic (validated cold/warm,
  sequential and `-P 2`). Channel stats appear only for DIFFERS rows, computed
  by `verify_output.compare_images` so they are definitionally CI's numbers.
  A DIFFERS with `diff_channels 0` is a PNG re-encode, not a pixel change.
- **Never grade a local render against an expected PNG** — that is CI's job
  (lavapipe ≠ local Dawn; `bitmapdata_copypixels` shows ~25k phantom outliers
  locally while passing CI).
- Trace diffs ride along in every capture, so the render canary IS a trace
  canary for its test set; wave-2 agents still run the trace-side stash-diff
  sweep on any test their patch's mechanism touches beyond the canary set.
- The 11 false-positive/false-negative modes are in the `render_canary.py`
  module docstring (verbatim from w1c §6) — headline: **a `SWFRecomp/` change
  with a stale recompiler binary/cache reports IDENTICAL everywhere** (false
  negative). Read them before believing any surprising result.

## 7. Provenance rules (goldens)

Abridged from w1a (full text: w1a §"Playbook paragraphs"):

- Goldens reach dev machines and CI shards identically: `download_tests.sh`
  mirrors `<cmp>.expected.png` into the gitignored test dir. They are in NO
  ref of this repo; the only tracked goldens are the two hand-made
  `regression` ones. Never add `*.png` to `install_test_dir()`'s exclusions.
- The `~/CC/ruffle` fallback serves only the avm1 suite and does not exist on
  CI. Guard: `build_image_report.py --audit` runs on every `images=true`
  dispatch; zero comparisons currently resolve through the fallback. If it
  warns, fix the mirror — never hand-add a golden.
- **A `regression` test may carry a golden only from an oracle outside
  SWFRecomp** (Ruffle export, real Flash capture). Never capture one from our
  own renderer; with no oracle, ship without and let it record
  `skip/no_expected_image`.
- Nothing is pinned: goldens track upstream master at fetch time, and the
  Pages dashboard fetches them a second time at deploy. A pixel baseline is
  reproducible only as commit + date; a dashboard thumbnail disagreeing with
  its numbers is usually the double fetch.
- A `single_test` CI dispatch produces no graded pixel number (no `--images`
  on that job); use the sharded workflow with `images=true`.

## 8. Session-9 state of the board (2026-08-01)

Baseline going in: 159/566 unique comparisons pass (run `30680942974` at
`375373786`). **Session 9 closeout (run `30701749687` at `feb8882b0`):
172/566 (30.4%), +13, zero regressions on either axis** — the +11 focus-rect
ledger landed in full plus two unpredicted riders (`bitmapdata_draw_stage`,
`displayobject_set_matrix_nested`) and 17 band improvements.
Cluster totals at session start (comparisons / tests / near-passes):
same_geometry_wrong_fill 79/54/2 · hairline_edge_drift 70/43/35 ·
blank_render 67/62/0 · missing_element 32/21/1 · diffuse_mixed 30/28/2 ·
content_displaced 30/24/1 · extra_element 29/24/1 · unrelated_content 19/9 ·
halo_penumbra 16/15 · row_banded 13/13 · rest ≤6 each.

- **Taken by session 9's rider (DONE, +13 measured):** the focus-highlight
  slice of same_geometry_wrong_fill (`avm2/focusrect` ×6,
  `focus_highlight_avm1_button` ×4, `focus_highlight_move` ×1, + 2 riders) —
  three bugs, runtime-only (w2-4 report).
- **Named leads left on the board:** same_geometry_wrong_fill's blend-mode
  slice (19+4) and Shumway-acid slice (19); missing_element's text slice (18);
  extra_element's masks (9) + filters (7); `focus_highlight_avm2_button_bounds`
  blocked on AVM2 SimpleButton state-children never entering `render_list`
  (likely shared with `cache_as_bitmap/avm2_button*`, `avm2_button_scroll_rect`);
  frame-phase suspects `from_gnash .../simple_loop_test` (timeline phase bug,
  5 comparisons) and `visual/edittext/edittext_border_transform`.
- `hairline_edge_drift` is presumed lavapipe-AA until `triage_image_tests.py`
  says otherwise for a specific test; `blank_render` is dominated by
  unimplemented backends (Stage3D 26, video 9) — arc-sized, not sweep-sized.

## 9. Session-10 state of the board (2026-08-01)

**Closeout run `30713776612` at `c4496a4c8`: 217/566 (38.3%), +45, zero
regressions on either axis** (from 172/566 at `feb8882b0`). Full ledger:
`polish-sweep-arc.md` §11; reports `SWFRecomp-CC-history:SWFRecompDocs/plans/session10-fanout-reports/`.

Corrections to §8's leads, measured this session:

- **Blend**: F0–F4/F6/F7-AVM1 landed. Only 2 flips (`max_outliers=0` needs
  zero residual) but 15 band moves of 56–96%. The residual on ~all
  `visual/blend_modes` tests is ONE pre-existing extra element inside the
  blend group (golden 217 / before 227 / after 255 on `add`) — single
  mechanism, the top pixel lead going forward. F5 (layer groups) and
  F7-AVM2 remain.
- **SimpleButton**: walk arm + state machine + `resolve_shape_geom` landed
  (+5). `cache_as_bitmap/avm2_button` was NOT AVM2 (AVM1 libswf path —
  wave-1's DoABC gate over-matched). Remaining: `button2` ×3 (state repro),
  `avm2_button_scroll_rect` (needs AVM2 clipping, excess GREW now that the
  button draws), `bitmapbuttons` (bitmap fills).
- **Text**: `edittext_selection_leading` ×12 + riders all landed (+14).
  T3 device-font outlines still the deferred arc. New: CPU-raster
  box/selection port unblocks `cache_as_bitmap/edittext_selection` ×3.
- **Masks**: wave-1 diagnosis says the §8 "gating bug" framing was wrong —
  FOUR defects (stencil accumulates per-pass so mask N tests the union;
  every EditText ORs its rect in; setMask unread by tag.c loops; scrollRect
  is a stub; AVM2 render walk reads none of clip_depth/mask/scroll_rect).
  Defect A alone = 2 flips at HIGH text-family risk; the full 8–15 needs
  the AVM2 T7 arc (3–4 sessions). `wave1-gfx-masks.md` has the plan; the
  regression suite still has NO mask test.
- **cacheAsBitmap = CARRIER** (wave1-gfx-cab-misc): 25 of 32 cmps route to
  mask/EditText/scrollRect/button/cxform owners; only 7 need a real cache
  (Ruffle's alpha-mask path + the swf-version size gates — land gates and
  cache together or `swf_9/10_too_big` regress). Pair with a Filters arc.
- **Frame phase**: `simple_loop_test` period now Ruffle-exact (+1 flip,
  frames 3–7 demoted to the hairline class). `timeline_loop` is a DIFFERENT
  mechanism (byte-identical A/B under the phase fix). `offset_translation`
  should be retired as a cluster (the ±8px shift probe saturates on small
  images — cab-misc report §8).
- Worsened-band watchlist for the next board: `edittext_caret_empty` ×12
  (48→84, the device-box corner trade), `place_object_test` (+73%),
  `cache_as_bitmap/masks [.03/.04]` (~+70%).
- New playbook rule (w2-button trap): worktree test-dir copies need
  `--recompile` on FIRST use — a `RecompiledABC` copied mid-write from the
  main tree reads as `compile_fail` even sequentially.

## 10. Session-11 state of the board (2026-08-05)

**Closeout run `31075033086` at `6de650432`: 257/566 (45.4%), +40, zero
regressions, bands improved 73 / worsened 0** (from 217/566 at
`c4496a4c8`). Ledger: `polish-sweep-arc.md` §12; reports
`SWFRecomp-CC-history:SWFRecompDocs/plans/session11-fanout-reports/`.

- **quality-aware MSAA is the headline mechanism** (24 flips): goldens
  exported at `quality="low"` are 1-sample; `MSAA_SAMPLES` macro (default
  4) + `verify_output.py` passes `-DMSAA_SAMPLES=1` for low. STANDING
  INVARIANT: any new pipeline in `render_webgpu.c` must use `MSAA_SAMPLES`,
  never a literal 4, or pipeline creation fails loudly at count 1. It also
  retired s9/s10's "blend extra-element" lead — that was the AA fringe.
- **blend_modes is now CAPPED at a_epsilon** (18-60 channels, sub-pixel
  rasterisation ties at `max_outliers=0`) — do not scope; F5 layer groups
  (`layer_alpha`/`layer_erase`) and F7-AVM2 are the only live blend items.
- **Masks**: defect A (per-mask stencil refs) + clobber fixes landed;
  `masks`/`masks_equal_clipdepth` 248261→1686 (c_small, single-mechanism
  residual). acid-clip FLIPPED via the clobber fix. Defects B/C/D and the
  AVM2 walk (clip_depth/mask/scroll_rect all unread) remain the mask arc.
  First mask regression test exists now (`regression/mask_sibling_union`,
  byte-exact golden, axis-aligned by design). `avm2/mask_reapply` is a NEW
  unowned bucket: a tag.c-path mask that does nothing even solo.
- **caret_empty ×12 flipped** (corner middle-path on the EMBEDDED branch +
  un-gated caret renderer + collapsed-selection caret predicate + caret
  drawn OUTSIDE the field stencil). The s10 worsened-band watchlist is
  fully dispositioned: caret_empty recovered, place_object_test KEEP
  (MAX_DYNAMIC_VERTICES raise exposed pre-existing AVM1 text divergence on
  a double-known_failure test; lesson — A/B any renderer capacity raise on
  the image axis), cab/masks KEEP (correct cxform exposed unplumbed AVM2
  .mask; rows are mask-blocked).
- **button2 ×3 flipped**: buttonMode + `_up/_over/_down` frame labels
  (Ruffle MovieClip mechanism, not SimpleButton). MouseUpInside must not
  reach the arm.
- Remaining leads by size: text/auto_size family band-moved -81..-100%
  under B9 device fonts (near-pass now: height 12, match_style 12, glyph 6,
  duplicate_font 3 — a cheap next slice); masks arc; AVM2 static-bitmap
  upload (bitmapbuttons, whole-stage blank); scrollRect stencil (sketch
  ready, flips blocked); Stage3D/video blank_render backends (arc-sized).

## 11. Session-12 state of the board (2026-08-06)

**Closeout run `31090651530` at `1f8396f57`: 286/567 (50.4%), +28, zero
regressions, bands improved 38 / worsened 0** (from 258/567 at `6de650432`;
note pass-count restated 257→258 and denominator 566→567 by upstream drift).
Ledger: `polish-sweep-arc.md` §13; reports `SWFRecomp-CC-history:SWFRecompDocs/plans/session12-fanout-reports/`.

- **Headline mechanism: AVM2 clipDepth masking existed nowhere** — the acid
  ×16 "gradient ramp" cluster was actually mask-union-instead-of-intersection.
  `avm2_render_node` now runs the tag.c single-active-range clip loop +
  masker suppression + `DisplayObject.mask` + nested `clip_ref/restore_clip`
  (bitmapmax + masks-v2 superset merge). Riders: pixelbender_effect_twirl,
  acid-textfield-scroll, flash_text_TextField2.
- **Dynamic-bitmap cap** now `max(stage, bitmap_highest)` — oversized-bitmap
  blank_render class closed (+4).
- **Filters: mechanism now correct, family struck from flip leads.** Box-blur
  kernel + inner/knockout/compositeSource composition landed; 12/13
  comparisons improved -17..-93%; residual is a shared low-amplitude render
  error vs 0-18 outlier budgets. Two engine-wide fixes rode along: uniform
  ring buffer (writeBuffer-vs-Submit ordering — every blur had been
  single-axis) and radians-not-degrees filter angles.
- **EditText**: quality-gated pixel snapping (`MSAA_SAMPLES==1` = Low arm) +
  fractional-bottom-edge corner drop flipped auto_size/width at exactly
  18=limit; AVM2 glyph stencil clip wired (auto_size/return → a_epsilon);
  AVM1 line advance now honors TextFormat.leading (leading_define_font).
- **Dispositions to respect**: fonts near-pass family (height/match_style/
  glyph/duplicate_font) = 1-5px AA stair-step ties, capped like blend_modes;
  simple_shapes/masks 1686 = rasterizer tie, NOT mask work; frame-phase
  channel exhausted; quality/MSAA axis closed.
- **Remaining leads**: mask defect C AVM2-scrollRect half (~20 lines, v1
  report §6.1) + defect B redesign (s10 sketch has a UAF); char-id-0 depth
  sentinel (blocks all 5 embedded-video comparisons incl. h263-on-supported-
  codec — cheapest big diagnosis, 21 tag.c sites); acid-blend-2 B-channel
  halving in the blend composite (evidence the capped blend_modes rows hide
  a real bug); AVM2 static-bitmap upload (bitmapbuttons blockers A+B
  confirmed but DEFER — tol 4 / max_out 0 on resampled JPEG unwinnable);
  Stage3D (30 cmps) + video (21) backends arc-sized.

## 12. Session-13 state of the board (2026-08-06)

**Closeout run `31130292354` at `fb36ba110`: 301/567 (53.1%), +15, zero
regressions, bands improved 15 / worsened 5 (all fail→fail).** Ledger:
`polish-sweep-arc.md` §14; reports `SWFRecomp-CC-history:SWFRecompDocs/plans/session13-fanout-reports/`.

- **Embedded video renders.** Recompiler video-scoped char-id-0 alias
  (id 0→0x4000, gated on video presence) + Ruffle-exact BT.601 fixed-point
  YUV. VP6 family byte-exact ×4; h263 −98% to c_small (IDCT-level,
  dispositioned Cat 9 rewrite); deblocking NOT dispositioned (implementable:
  stream cap + flags byte + deblock port).
- **Adaptive curve subdivision** (num_passes = max(6, ceil(sqrt(d/8tol))))
  replaced the fixed 6-chord flattening: +7 incl. six timeline_loop
  hairline_edge_drift members. hairline_edge_drift is therefore ≥2
  mechanisms — re-triage the cluster; splitter is whether the SWF carries a
  large-deviation quadratic. lroundf REFUTED (costs headroom); morph
  gated out (index-paired vertices). Side effect: simple_shapes/masks tie
  pair worsened 1686→2624 (still c_small, still dispositioned).
- **Masks: defects B and C landed.** B = AVM1 setMask timeline content
  (MovieClip-registry pairing, no DisplayObject* stored; clip_depth=0
  retirement coupling; 0 flips, text_field_mask −100% to 56 excess).
  C = AVM2 scrollRect crop (avm2_button_scroll_rect → a_epsilon 9 excess —
  one lavapipe corner pixel from flipping). cache_as_bitmap/masks family
  moved −75..−95% with output.07 flipping. Remaining mask residuals all
  point at Equal/IncrementClamp stencil intersection (3 named
  beneficiaries) and the AVM1 scrollRect translate.
- **Dispositions**: simple_shapes/masks pair + h263 now resolve HARD via
  ACCEPTED_DIFFS entries (verified through image_triage's resolver — the
  mechanism is doc-driven, no script change). Filters bevel family drifted
  +6-7% (fail→fail) — family remains struck from flip leads.
- **Top remaining leads**: bitmap-fill U-pinning (acid-bitmap-fill 100k,
  acid-bitmap-draw_quality ×194k — biggest cluster); Equal/IncrementClamp;
  vertex-placement at curve joints (acid-blend-2 output.26); AVM1
  scrollRect translate; deblocking; Stage3D (30) + remaining video (16)
  backends arc-sized.

## 13. Session-14 state of the board (2026-08-12)

**Closeout run `31647430265` at `bf585e448`: 310/569 (54.5%), +9, zero
regressions, bands improved 7 / worsened 0.** Ledger:
`polish-sweep-arc.md` §15; reports `SWFRecomp-CC-history:SWFRecompDocs/plans/session14-fanout-reports/`.

- **Nested-mask stencil model landed** (Ruffle Equal/IncrementClamp +
  DecrementClamp full-screen-quad pop; `mask_ref` = nesting level). The
  cache_as_bitmap/masks family .01–.06 flipped; `regression/
  mask_nested_intersect` finally exists as a built test (tolerance 0).
  `end_clip` now pops ONE level and pairings must be LIFO — any new caller
  of the clip API must push/pop exactly once per path.
- **AVM1 scrollRect implemented end-to-end** (was a fully inert stub);
  nested maskers are DISCARDED per Ruffle commands.rs. scroll_rect_scaled
  flipped; the scroll_rect residual is a separate PixelSnapping::Always
  defect; a latent AVM2 divergence is recorded at avm2_display.c:15547
  (translate gated on mask capture; Ruffle gates only the crop).
- **Bitmap fills tile on content size** (padded-layer tiling refuted the
  U-pinning label). acid-bitmap-fill flipped with 3% headroom on the
  tightest rung; linear-sampler lever documented unused.
- **Deblocking filter ported** (+0 flips as re-priced; visual/video/
  deblocking now b_tiny at 104 excess = dispositioned IDCT residual, entry
  added). Video board hygiene: Video-EmbedSquareTest is NOT a video defect;
  acid-video has no DefineVideoStream — the "remaining video (16)" bucket
  is mis-scoped and should be rebuilt from SWF-level scan.
- **Morph streams are now index-paired** (structural; 9/20 morph tests were
  desynchronised) — unlocks morph adaptive subdivision, but P1's "+7 morph
  family" was refuted (zero quadratics; diffs are text-colour band / AA
  tie). Scale-aware tolerance leg HELD: our 0.05 px screen tolerance is
  half lyon's 0.1 px and crosses over the reference (acid-scale 302→342);
  re-measure at 2 twips.
- **Top remaining leads**: simple_shapes/masks pair re-baseline (now 1738,
  entry amended); displacement-map trio (content_displaced, one mechanism,
  3 rows); blur_fractional/blur_quality structural extra ink (774k/821k);
  blend-layer alpha (output.26, one-dump bisect); Stage3D (25) + h264 (12)
  arcs parked; define_bits_lossless2_rgb15 arrived passing (new upstream).

## 14. Session-15 state of the board (2026-08-13)

**Closeout run `31748059158` at `3db858cbc`: 324/569 (56.9%), +14, zero
regressions, bands improved 13 / worsened 0, drift 0/0.** Ledger:
`polish-sweep-arc.md` §16; reports `SWFRecomp-CC-history:SWFRecompDocs/plans/session15-fanout-reports/`.

- **s16→s32 shape deltas landed** (17-bit SB fields; both acid-blend flips).
  §13's "blend-layer alpha" row and §11's "B-channel halving" row are
  SUPERSEDED. The four held acid-blend-2 comparisons passed CI.
- **Blur is no longer a no-op for BitmapData**: bd_apply_filter routes to a
  corrected box kernel (normalize by quantized weight sum + round-nearest —
  the literal blur.wgsl port FAILS by 48 channels; keep the correction).
  MAX_DYNAMIC_BITMAPS is now budgeted (64 floor → 128 under 384MB); a flat
  raise is REFUTED (acid-color would hit 1.73GB). applyfilter_blur residual
  is device-font text.
- **Runtime drawing-API flattening is lyon/Levien** (leg R). The four-bucket
  ladder (1/4/8/16) is gone. P2's recompiler framing was WRONG for 9/13
  census rows (they have zero recompiler geometry) and the 0.6px magnitude
  was 10× overstated. Leg C (recompiler port) is HELD for a solo dispatch —
  never bundle (bounds shrink ~1 twip = trace effect corpus-wide).
- **render_canary_tests.txt gained acid-blend-2** — the prior 11 canary
  members contain ZERO quadratics (a canary caveat discovered s15; curve
  changes were previously invisible to the canary).
- **Morph OOB closed** (stroke vertices + end colors reach the end tables;
  morph_test1 −76% ×5). Known-remaining: per-character end-color offset
  (tag.c:6966 / avm2 :3197) needs a tagDefineMorphShape signature change.
- **no_render bucket 5→1** (capture cap + sprite recursion + lossless2 fmt4).
- **Top remaining leads**: AVM2 filters Route 2 offscreen/composite arc
  (owns much of the 15-row filters family; five traps in
  wave1-gfx-displace-blend.md + w2-gfx-blur-report.md §6); flattening leg C
  solo run (masks 1738→1497 + 6 band moves, −25-38% vertices);
  simple_shapes/masks = scale/transform defect (slope, not flattening);
  acid-large VRAM budgeting; blur_quality residual per-pass rounding
  (the "goldens disagree by 1 LSB — band ceiling" framing is REFUTED in s16;
  max diff 9 vs tolerance 6 and Ruffle clears the test upstream — see §3); Stage3D (25) + h264 (12
  → really 11 + FLV seek) parked; displacement Route 2 merged into the
  filters arc.

## 15. Session-15→16 state of the board (2026-08-14/15)

**Closeout run `31874872388` at `86434112a`: 324 → 337/569 (59.2%; +13 = 14 gains − 1 regression fixed post-run), 2 real regressions both fixed in the follow-up commit (avm2/verify_method_info_oob: load-rejected ABC must ignore DoABC2 LAZY_INITIALIZE; visual/define_bits_lossless2_rgb15: bitmap smoothing only exists from SWF 8 — Ruffle read.rs) and re-graded by run 31877239992 at `aeebf9ede` (results merge `c7b284034`): both rows back to pass, 0 regressions either axis → final trace **4317/4453 eff** (denominator +10 upstream arrivals: avm1/sound_load_* ×7, avm2/matrix3d_* ×3) and pixels **338/569 (59.4%)**,
bands 32 improved / 2 worsened (acid-scale 302→320, strokes/scale 66243→70119, both <7%), drift 0 new / 0 gone in the graded intersection; upstream master has since added avm1/sound_load_* ×7 + avm2/matrix3d_* ×3 and rewritten from_gnash Sound-v6/7/8 output.ruffle.txt (loadSound/onSoundComplete — new AVM1 Sound lead).** Baseline into the session was 324/569
(56.9 %) at `3db858cbc`; **predicted +12**. Ledger:
`polish-sweep-arc.md` §17; reports `SWFRecomp-CC-history:SWFRecompDocs/plans/session16-fanout-reports/`.

- **Gradient ramps are now Ruffle's texel walk** (`gradient_ramp.h`, shared by
  the recompiler and both VMs): one cursor step per texel, `alpha = 0` pinned on
  equal ratios, never sorts, **always exactly 256 rows**. The old segment walk
  emitted 336 rows into a 256-row slot on non-monotonic ratios — a live
  over-run of the gradient's own texture allocation. +4
  (`gradient_nonsequential_ratios`, `gradient_same_ratios`,
  `gradient_radial_same_ratios`, `gradient_issue_9892`; the last needs the
  linearRGB leg, which stores the ramp in linear space and ORs
  `interpolation_mode << 10` into the style word). LINESTYLE2 `HasFillFlag`
  gradient **strokes** and AVM2 `beginGradientFill` null alphas/ratios are both
  fixed as mechanisms but **refuted as flips** — `acid-gradient-2` 12 555 → 79
  and `graphics_gradients_nulls` 117 600 → 600, both blocked by
  `max_outliers = 0`.
- **AVM2 `DisplayObject.filters` renders** (cut 1, ~140 substantive lines,
  `avm2_display.c` only, no new pipeline, no `render_stub.c` twin). §14's
  "Route 2 owns much of the 15-row filters family" is **SUPERSEDED**: the family
  is **27** live comparisons and Route 2 owns **7** of them; 17 are AVM1-tag-path
  rows that already had a renderer and 3 are CPU `applyFilter`. §14's "five
  traps incl. object-sized FilterSource" is **SUPERSEDED for
  blur/glow/dropShadow/bevel** — Ruffle scales filters by the *stage view
  matrix only*, so our stage-sized machinery is the same computation, proven by
  `glow_pass_scaling` landing byte-identical to its golden. Trap 1 binds only
  for **displacement** (cut 2). Non-obvious rules that cost real measurement:
  BlurFilter `strength` must be forced to 1 or the object vanishes;
  `Filter::impotent()` is **blur-only** (widening it costs `acid-filter` 34×);
  and our `quality == 0` skip is **ours, not Ruffle's** (Ruffle composites the
  unblurred source) — exact only when `composite_source` is set and distance
  is 0.
- **§14's `blur_quality` "band ceiling / goldens disagree by 1 LSB" row is
  SUPERSEDED — it was a 2-line rounding port.** Ruffle divides by `full_size`
  while its quantized weight sum is up to 2/255 smaller, so a uniform field
  decays per pass, and the per-pass `floor` costs another half level. s15's
  energy-preserving correction was the divergence. `blur_quality` and
  `blur_pass_scaling` both flip; the feared `blur_fractional` regression does
  not occur. The s15 comment table in `blur_axis_pass` is replaced by the
  derivation.
- **Flattening leg C landed, bundled — §14's "never bundle" is SUPERSEDED.**
  AS-visible bounds come from the SWF tag's declared `ShapeBounds` RECT in our
  recompiler *and* in Ruffle; `processShape()`'s vertex extremes never leave the
  recompiler. Corpus-wide proof, not a sample: 4492 SWFs recompiled on both
  binaries, 418 differ, **0 bounds-argument changes, 0 structural changes**, and
  138/138 trace probes byte-unchanged. Free win: **−39.2 % emitted shape
  vertices**. Pixel value is 7 band moves (`masks` −241, `drop_shadow` −436,
  `scroll_rect_mask` 42→20, `blend_modes/multiply` 37→19, `doubleAndRegister`,
  `avm2_button_scroll_rect`) and it costs `acid-blend-2` a little slack.
- **Mask stencils omit strokes for timeline-character maskers** (Ruffle's
  tessellator rule, one `static` helper in `render_webgpu.c`): `masks` and
  `masks_equal_clipdepth` 1738 → 359 each, **181 stacked with leg C**. §14's
  "`simple_shapes/masks` = scale/transform defect (slope, not flattening)" is
  **SUPERSEDED and refuted** — centres agree to 0.02 px, the deltas are a
  uniform +0.52 px *dilation*, and the "slope" came from fitting straight lines
  to an elliptical arc. The ACCEPTED_DIFFS entry is narrowed to the measured
  residual. Standing lesson: **a masker census over root `tagPlaceObject` rows
  is a lower bound** — sprite maskers need the subtree walked (two unpredicted
  band moves came from there), and `tagPlaceObject2`'s **first** numeric
  argument is `depth`, not `char_id`.
- **AVM1 morph colour lerp truncates** like `lerp_color` (our AVM2 twin already
  did): `cache_as_bitmap/morph` 2832 → **0**, +1. §14's "cache_as_bitmap/morph
  (2832, max diff 1) → disposition" is **SUPERSEDED** — it was one flat fill,
  one channel, 84 vs 85, and the docs now carry a standing "never disposition
  this" note. The per-character morph end-colour offset (§14's open item) is
  **closed as hygiene**: the emitter now writes the correct base, and it moves
  **zero** comparisons and zero trace lines (the only multi-morph pixel test is
  AVM2, which already used the absolute index; the only multi-morph AVM1 test
  has no image comparison). Note it changes `tagDefineMorphShape`'s arity, so
  the deployed `docs/recompiler/runtime_headers/include_libswf_tag.h` was synced
  in the same patch — **the WASM demo still needs a full `deploy_wasm_demo.sh`
  redeploy** before its in-browser recompiler emits 16-argument calls.
- **`no_render` is empty.** §14's "acid-large VRAM budgeting" is **DONE**:
  `BITMAP_ARRAY_HARD_LIMIT` = 1.5 GiB in `plan_dynamic_bitmaps` (lavapipe's
  2 GiB `maxMemoryAllocationSize`) **plus** per-fill bitmap smoothing. The clamp
  **alone is a ledger trap** — it converts the `no_render` into a
  139 500-outlier visible failure and flips nothing; ship both or neither. The
  brief's "plumb the smoothing bit from the recompiler" is refuted: the raw SWF
  fill-type byte (`0x40/0x41` smoothed, `0x42/0x43` not) was already in the
  vertex buffer, so it is a pure runtime change —
  `render_webgpu_bitmap_fill_style_word(repeat, smooth)` is now the single
  sampler-selection point.
- **`opaqueBackground` is implemented on all three paths** (PlaceObject3
  BackgroundColor kept by the recompiler under Ruffle's `version >= 11` +
  `alpha > 0` rules, AVM1 property, AVM2 accessors; world-bounds rect painted
  **before** the mask/scrollRect push, cxform slot 0 — Ruffle's
  `render_base` order). Priced +2, **delivered 0**: −99.2 % excess and both
  residuals are other, named defects. AVM2 `beginBitmapFill` routes to the
  existing `renderer_draw_bitmap_tris` (136 030 → 76 870, 185 430 → 43 013, no
  flip) — pixels are **snapshotted, not referenced**, because
  `Avm2GraphicsExt.paths` is outside the region `avm2_gc.c` scans.
- **Two pixel flips arrived from the trace axis** (`bitmapdata_draw_alpha_erase`,
  `edittext_tag_indent`): the image comparison failed *for the same reason* the
  trace did. Standing follow-up: sweep the remaining soft `[trace-ign]` rows
  whose trace also fails — the image diff may come free once the trace is right.

**Canary changes.** `render_canary_tests.txt` gains **`visual/filters/glow_pass_scaling`**
(tier 1 — the set's first AVM2 `.filters` member, byte-exact against its golden)
and **`visual/cache_as_bitmap/masks`** (7 comparisons, the nearest passing AVM2
neighbour of the new filter arm). The header note is corrected: "filters proper"
is no longer a family with no CI-passing representative on the AVM2 route (the
AVM1 *tag* route still is).

**Canary blind spots, stated (s15 rule).** Outside `visual/simple_shapes/masks`
itself, **no member carries a stroke-bearing masker**; **no member is an AVM1
morph with colours**; and **no member has a smoothed (`0x40`/`0x41`) bitmap
fill** — `acid-blend-2`'s fill is `0x43`, so the standing set could never have
seen a smoothed-fill regression. Recommended addition:
**`from_shumway/acid/acid-bitmap-fill`**, the only CI-passing test with a `0x40`
repeating smoothed fill. Also uncovered: `BitmapData.draw` blend modes and
DefineEditText layout fields (both graded by hand-picked sibling sets this
session).

**Top remaining leads.** cacheAsBitmap **`PixelSnapping::Always`** (+1 to +4;
named mechanism, closed arithmetic, owns the `offset_translation` cluster,
`visual/opaque_background`'s residual and part of `extra_element`);
**`drawGraphicsData` is validation-only** — a blank-render owner for *every*
fill kind, plus its sibling `lineBitmapStyle` (bitmap strokes); filters **cut 2**
(the displacement trio, the only place trap 1 binds); the **EditText
background/border family** (31 live comparisons, **at least two mechanisms** —
missing background/border elements vs device-font glyph placement under a matrix
— do not brief as one); `acid-filter`'s 482 and `simple_shapes/masks`'s 181, both
now in `hairline_edge_drift`/tessellation-tie territory; and the **`blank_render`
bucket (41 live) is the board's new multi-mechanism trap** — five unrelated
causes, exactly the mis-scoping shape s15's `no_render` brief had. Stage3D (29
family-wide) + h264 (11 + FLV seek) remain parked.

**Two method notes worth standing rules.** (1) A **full-corpus recompiler A/B**
— run both binaries over all 4492 `test.swf` in temp dirs and diff the generated
C, ~25 min at `-P 2` — turns "which tests might this touch?" into an exact
affected-test list, and it found two pixel rows (`filters/drop_shadow`,
`blend_modes/multiply`) that a hand census had missed entirely; the gradient
agent's variant over the 411 image-bearing tests corrected a board blast radius
from 4 to 9. Promote the script into `ruffle-tests/`. (2) Under fan-out load the
300 s per-file gcc cap manufactures `compile_fail`s **and** plausible-looking
`output_mismatch`es (stale `Recompiled*` caches in `cp -r`'d dirs) — export
`SWFRECOMP_COMPILE_TIMEOUT=2400` and pass `--recompile` on first use of every
copied directory, canaries included.

## 16. Session-16→17 state of the board (2026-08-18/19)

**Grading run `32254809391` at `9d038c750`: 338 → 352/569 (+14 = 16 gains − 2
regressions), bands 14 improved / 0 worsened; regressions
(`cache_as_bitmap/oversize/swf_{9,10}_too_big`) fixed in `7f6d5daad` (alpha-mask
path must honour Ruffle's BitmapCache size rule), then the follow-up
`w2-gfx-edittext-bg` (+5) landed; verification run `32267473014` at
`a946ee183`: 352 -> **359/569 (63.1 %)**, +7 (edittext-bg ×5 + too_big ×2), 0 regressions, 1 band worsened (acid-color-0).** Baseline into the session 338/569 (59.4 %) at
`aeebf9ede`; **predicted +14 then +5.** Ledger: `polish-sweep-arc.md` §18.2;
reports `SWFRecomp-CC-history:SWFRecompDocs/plans/session17-fanout-reports/`.

- **cacheAsBitmap `PixelSnapping::Always` landed** (`BitmapCache` flag carried
  to the display entry; cached entries AND their container slot snap world
  x_min/y_min in a dynamic transform slot; filtered cached entries gated off).
  §15's five named owners were **4/5 refuted** (`edittext_hscroll` and
  `br_at_start` have no cacheAsBitmap; `cab_mask_*` are the alpha-mask path);
  the three flips (`avm1_color`, `opaque_background`, `cache_as_bitmap/text`)
  were mostly NOT on the list — `text` flipped by sub-pixel glyph re-phasing an
  integer-shift probe cannot see. Standing lesson: the `offset_translation`
  framing caps at +2 corpus-wide.
- **AVM2 masks: TWO new paths** — cacheAsBitmap maskers now rasterise into the
  stencil (premul stencil pipeline), and masker+maskee both cached use Ruffle's
  ALPHA-MASK compositing (`renderer_composite_alpha_mask`), gated by the
  BitmapCache size rule. +5 (`cab_mask_{alpha,transform,triangle}`,
  `oversize/swf_{9,10}_masks`); `cab_mask_filters` 4 968 → 612 (filters on a
  masker = cut 3(b)).
- **Filters cut 2 (displacement) landed**: object screen rect + map params as
  uniforms, manual bilinear tap with wrap/clamp inside the source rect. +2;
  `displacement_map`'s 20 589 residual is `TestImage` sub-pixel placement (its
  no-map control tile is 2 956 before and after). New trap: AS3
  `DisplacementMapFilter` has no `quality`, so cut 1's `quality == 0` skip
  deletes the kind unless the displacement clause precedes it.
- **`drawGraphicsData` renders** (all 8 carriers; carrier constructors store
  their fields; `lineBitmapStyle`/`lineGradientStyle` replace the line fill;
  per-subpath winding with Ruffle's EvenOdd default). +1
  (`graphics_bad_direct_commands`), `graphics_bitmap_fill` 76 810 → 134. §15's
  "P6 `beginBitmapFill` smooth is ignored" is **REFUTED** — wired since s16;
  the colour deficit was the missing `lineBitmapStyle` stroke groups. The real
  lead under it: the dynamic-bitmap **layer-period tiling seam** in
  `render_webgpu_draw_bitmap_tris` + round stroke joins.
- **EditText box/glyph passes interleave per depth** at the field's own
  display-list position (Ruffle `render_self` order) — §15's mechanism (A)
  "never emitted" is **REFUTED**: every element was drawn, then painted over by
  a later-created field's white background (which is correct: Ruffle mirrors
  `HAS_BACKGROUND` from the tag's `BORDER` bit). +5
  (`edittext_{background,border}_basic{,_scale2}`, `edittext_negative_bounds`);
  `text/br_at_start` −74 %. Residual `edittext_bounds_vs_position` 519 =
  sprite-nested DefineEditText (+1, parent-scoped window). Mechanism (B) is
  **REFUTED** as "placement under a matrix" — device fonts have no outline
  source at all (`abc_devicefont.cpp`), a separate arc.
- **Two one-liners**: AVM1 `copyPixels` alpha-source un-premultiply uses
  f64/round (`bitmap_data_copypixels` 840 → 0); AVM2 + AVM1 runtime gradient
  ramps TRUNC (`graphics_gradients_nulls` 600 → 0; AVM1 twin 0 flips, one
  passing row improved). `_LINEAR_U8 → _LINEAR` REFUTED (no image test passes
  runtime linearRGB). Board blast-radius audits that grep `.as` sources miss
  SWF-only tests — decompress the SWFs.
- **AVM2 runtime Graphics keeps shape vs edge bounds** (stroke half-width,
  NaN/clamp lineStyle rules, hairline = 0): `acid-shapes` trace +1, image
  92 808 → 42 012 (rest = `drawRoundRect` radii, unimplemented).
- `blank_render` re-decomposed: 36 live, EIGHT mechanisms, 69 % = Stage3D +
  codecs; only 11 comparisons addressable. §15's "41" and M8 "acid-shapes
  trace-first" are superseded.

**Canary changes.** +4 tier-1: `from_shumway/acid/acid-bitmap-fill(-2)`,
`visual/filters/displacement_map_through_applyFilter`,
`visual/edittext/edittext_border_transform`. Blind spots stated: runtime
gradient ramps (add `avm2/graphics_gradients_nulls` + `avm1/bitmap_data_copypixels`
now that they pass), cab×text, morph/masks/TLF. `render_canary.py` has its own
`TIMEOUT_DEFAULT = 900` — pass `--timeout 5400` under fan-out load.

**Top remaining leads.** `graphics_bitmaps`/`graphics_bitmap_fill` tiling seam +
round joins; `edittext_bounds_vs_position` sprite window (+1); `cab_mask_filters`
(cut 3b); `cache_as_bitmap/scroll_rect` 2; device-font outlines arc; the
runtime-gradient canary gap. Stage3D (24) + codecs (5) parked.

## 17. Session-18 state of the board (2026-09-04/05)

**Grading run `33939123188` at `cdafe1be9` (14 of 18 patches): 364 → 372/572
(+8, 0 regressions), bands 26 improved / 1 worsened (`avm2/graphics_gradients`
299 → 469, a round-join side effect on gradient strokes — new board item).**
Four more pixel patches landed after it (glyph-twips +2, gfx-text +4,
filter-chain 0 flips / three −82..−99.9 % bands, priced from local Dawn A/Bs
that matched CI on every row measured this session); the final
graphics/full/images run `33945288707` at `8376eb700` graded them: **381/577
(66.0 %)**, +6 flips / 0 regressions / 10 bands improved — session total **+17
pixels**, 0 regressions (`polish-sweep-arc.md` §19.2). Reports:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session18-fanout-reports/`.

- **Round-join branch cut (recompiler `drawLineJoin`)**: a corner whose normals
  straddle ±π swept the 270° reflex arc (uncovered outer quadrant + redundant
  inner disc). `cache_as_bitmap/scroll_rect` flipped; `color_matrix` 237 → 6.
  The blend-tie "match Ruffle's world-matrix composition" premise is REFUTED
  (matrices bit-identical; Ruffle's are coarser); the `blend_modes` ×12 residual
  is integer-twip truncation of flattened curve vertices in
  `addCurvedEdgeLevien` (`SWFRecomp::Vertex` is s32) — the completion mechanism
  for the whole family, sign-dependent.
- **Runtime strokes**: round joins/caps (lyon chord counts) + integer-twip
  quantisation of drawing-API points in BOTH VMs' runtime builders. +3
  (`graphics_bitmap_fill`, `mouse_pick_dobj_mask` ×2); `fills_and_lines` 104 → 4,
  `graphics_draw_path` 204 → 4. LINESTYLE2 join/cap styles are still parsed and
  discarded by the recompiler; join fans there are a fixed 5 midpoints.
- **AVM2 blend arm** existed nowhere (`blendMode` wrote a dyn prop nothing read);
  now mirrors `tag.c`. Solid-fill alpha is a truncated byte like `swf::Color`
  (NO_GRAPHICS-visible via `avm2_cpu_raster`). `lineStyle` alpha has the same
  bug (open). Layer groups (`layer_alpha`/`layer_erase`) remain an arc.
- **Fill-smalls**: `BitmapData.draw` had no `is_bitmap` walk arm (the "alpha
  accumulation" diagnosis was wrong — a whole Bitmap child drew nothing);
  selection GRAY is 0x555555; `drawPath` NaN → 0.
- **Text**: the render-pass local matrix read the post-compose GPU slot
  (`getLocalMatrixForMC_render`) — s17's "parent-scoped sprite window" mechanism
  refuted; AVM2 underlines were never drawn; the AVM2 border box was in stage
  twips; device-font requests fall back to a name-matched embedded font. Device
  fonts still have no outline source (`abc_devicefont.cpp`; stb_truetype is
  already linked — the arc is "emit contours").
- **AVM2 has a SECOND glyph pipeline** (`abc_timeline.cpp::parseGlyphShape` →
  `glyph_pts` → runtime libtess2), undocumented until now; it flattened every
  quadratic into 8 fixed chords. Now lyon's adaptive schedule at 0.1 px. The
  "quantise glyphs to integer twips" premise is refuted (Ruffle doesn't; 4×
  uncompensated outlines rendered byte-identical). `auto_size/{height,return}`
  are 3 outliers from passing on a shared mechanism; `fonts/glyph`'s last pixel
  is the libtess2-CDT-vs-lyon straight-edge tie.
- **Filters**: the glow/drop-shadow/bevel maths is byte-exact; 100 % of that
  family's residual is source-silhouette drift × kernel area (Ruffle's
  filter-implied cacheAsBitmap snaps `frac(u − local_min)`, ours `frac(tx+u)`) —
  arithmetically unflippable at `max_outliers` 0–18. The AVM1 tag route now
  renders the whole filter LIST (a filter's composite source is the previous
  layer — the AVM2 `.filters` loop gets this wrong AND drops a non-final
  compositeSource, both live defects), cxform applies to the filter output,
  DefineSprite placements keep `opaqueBackground`. `any_blur_scales_with_screen`
  (4884/0) flips only by drawing NOTHING for GradientGlow/GradientBevel like
  Ruffle — dispositioned rather than implemented (see below; struck in s22:
  the cells are PlaceObject3 `Visible = 0`).
  `edittext_border_filters`: an EditText is never drawn by
  `render_single_object`, so PlaceObject3 filters on a DefineEditText are a
  structural no-op (HOLD).
- **Smalls board**: the a_epsilon 45° ties on masks/scrollRect rows are
  1-sample (quality=low) run-edge ties, deterministic, NOT lavapipe AA
  (**§3-E "45° 1-sample ties" NO-GO REFUTED s22**: they were recompiler
  vertex quantization — Levien truncation + libtess2 `lround` — and flip with
  `w2-float-verts`; `SWFRecomp-CC-history:SWFRecompDocs/plans/session22-fanout-reports/w1-stroke-staircase-report.md` §5);
  `morph_test1` ×6 is the "- xtrace enabled" status-bar text, not morph
  geometry; `bitmapbuttons` (618 042) is NOT parked — four `0x43` clipped-bitmap
  fill characters render nothing; `Bitmap.pixelSnapping` is unimplemented (3 831).
- **Canary gaps found and still open**: no AVM2 embedded-font text member, no
  AVM1 PlaceObject3-tag filter route member, no multi-filter list, no nested
  Bitmap `BitmapData.draw`, no EditText selection, no `drawPath`. Add
  `visual/fonts/duplicate_font`, `avm2/displayobject_blendmode`,
  `avm2/bitmapdata_draw_self_via_graphic`, `avm2/edittext_always_show_selection`,
  `from_shumway/acid/acid-filter`, `visual/opaque_background` (all pass now).

### Image-axis dispositions added this session
- ~~`visual/filters/any_blur_scales_with_screen` [output] — Ruffle renders nothing
  for GradientGlow/GradientBevel; the other 9 cells are byte-exact. Matching
  the golden means hiding content Flash draws; blast radius exactly this one
  comparison. **Won't-fix (Ruffle divergence), not a bug of ours.**~~
  **STRUCK (s22):** the SWF hides those cells with PlaceObject3 `Visible = 0`, a
  bug of ours, fixed — `SWFRecomp-CC-history:SWFRecompDocs/plans/session22-fanout-reports/w2-filter-fixes-report.md`.

## 18. Session-19 state of the board (2026-09-11/12)

Baseline: images run `34645805030` at `0ccafbc4e`, **381 / 580**. Final images
run `34666689502` at `d8da5a18c`: **392 / 580 (67.6 %)** = **+22 flips, 16 band
moves improved / 0 worsened**, against 11 pass→fail rows that are upstream
tolerance drift and not ours (see below). Reports: `SWFRecomp-CC-history:SWFRecompDocs/plans/session19-fanout-reports/`.

**+21 pixel flips priced and locally verified** (Stage3D 13, text 5, geometry 2,
bitmap 1), plus four band moves: `graphics_simple_shapes` 230 → 154,
`graphics_gradients` 469 → 349, `graphics_bitmaps` 1057 → 959,
`acid-shapes-testing` 44565 → 41339.

- **Stage3D was the single biggest pool and it is no longer blank.** 29
  comparisons (not 22 — five are `stage3d`-suite, i.e. the CI misc group and
  invisible at `categories=all`). The backend did not exist at all:
  `drawTriangles` was a null check, `present` was a no-op, and buffers,
  programs and textures retained no data. Phase A is a CPU rasteriser in the
  existing `avm2_stage3d.c` TU, built to a model measured pixel-by-pixel off
  the goldens: opaque nearest composite under the display list, Vulkan 4x
  sample positions, attributes extrapolated at the pixel centre even outside
  the primitive, per-sample round-to-unorm8 then `floor(mean)`. 13/13 targets
  pass, eight at 0 outliers. AGAL is transliterated from Ruffle's `builder.rs`
  per the standing licence ruling, never vendored. Remaining phases: A′
  stencil/colorMask (+2), B textures/RTT (up to 9), B′ ATF/DXT (2), C
  (`raytrace`, `away3d`) — and `stage3d_bitmap` needs a SECOND mechanism
  (our actual is uniformly black, plus `with_default_font`).
- **The at-point probes were never a metrics problem.** s18's "NO-GO until the
  metrics are exact" is refuted: the metrics were right and the probes omitted
  `leading`. Implementing it found three more defects in the same two functions
  (a missing +1 px x translation, a linear scan where Ruffle runs a
  NON-MONOTONIC comparator through `binary_search_by`, and the justified-space
  stretch rule).
- **Device fonts: priced by building, flips nothing.** Outline emission works
  (+110 LOC) and moves `leading_device_font` 12 978 → 18 against `max_outliers`
  0. It is a band/correctness arc, not a flip arc. 100 % of `device-font`'s own
  residual is a different ~15-LOC bug: the device-face lookup has no
  bold/italic ladder, so the italic run falls back to the baked Noto and
  inflates the line box.
- **`blend_modes` ×12 is NO-GO** and s18's completion mechanism for it is
  refuted (see arc §20.4). Do not fund the recompiler A/B sweep for it.
  (**Superseded s22:** all 12 flip with `w2-float-verts`, sub-twip vertex
  remainders; the residual was quantization, not blending.)
- **`bitmapbuttons` is not a `0x43` bug**: `swf.cpp:10709` marks every
  bitmap-filled shape `renderable = 0`, so the AVM2 walk skips it. Feature slice.
- **Top unclaimed pixel lead**: Ruffle keeps ONE even-odd fill across
  `lineStyle()` changes while we flush the path per style, so overlapping
  subpaths stop cancelling — that owns 152 of `graphics_simple_shapes`' 154
  remaining channels. Our fill is already even-odd; the defect is
  `gfx_line_style` calling `gfx_finalize_path`, which closes the fill too.
- **LINESTYLE2 caps/joins now reach the stroke builder**, and the calibration
  worth keeping: cap/join style is invisible below ~2 px of stroke, and 4 of the
  5 non-round corpus SWFs use 1-px strokes. `visual/simple_shapes/layers` was
  predicted to flip and did NOT — an instrumented build shows its 5 stroked
  paths all select their array's last (round/round) entry.
- **EditText border corner**: the bottom-right pixel is binary where Flash's is
  63 % covered — four full-coverage quads, so no boolean can produce it. Owner
  and fix in `BACKLOG.md`; `e5dff31ab`'s `MSAA_SAMPLES > 1` assertion is
  disproved by `edittext_caret_empty` (`quality = "high"`).

### Process note added this session
When the misc categories' image JSON is older than the last test-tree sync, a
misc pass → fail is **upstream `test.toml` drift until proven otherwise**. The
fingerprint is `max_diff` unchanged while `outliers` moves; check the upstream
`test.toml` before attributing it to any patch (see arc §20.4).

## 19. Session-20 state of the board (2026-09-18/19)

Baseline: images run `34666689502` at `d8da5a18c`, **393 / 587** — six days stale by
construction, since `images=false` is the per-change default. Final images run
`35423176371` at `d6bcfa56c`: **413 / 587 (70.4 %)** = **+20 flips, 4 band moves improved /
1 worsened, ZERO pass→fail**. Reports: `SWFRecomp-CC-history:SWFRecompDocs/plans/session20-fanout-reports/`.

**+19 priced, +20 measured.** The extra is `avm1/edittext_stylesheet`, uncredited
collateral from the EditText border-corner fix.

- **Stage3D phases A′ and B landed, +8, and the arc was priced by BUILDING it.** A wave-1
  slot produced a measured 1013-line prototype rather than an estimate, which turned wave 2
  into productionizing — the cheapest accurate path for a backend slice, now used in s16,
  s19 and s20. `stage3d_stencil` reaches **0 outliers / max diff 0 at tolerance 0/0**;
  `stage3d_blend` 692565 → 35576 (limit 37000); the four sampler rows to 0–50. Grading
  tolerance-0 on the stencil row exposed **two genuine rasteriser bugs** as collateral — a
  missing top-left fill rule (4320 → 126) and a missing 8-bit subpixel snap (126 → 0) —
  both of which also improved already-passing rows.
- **Three of the eight are `stage3d`-suite, i.e. the CI misc group**, invisible at
  `categories=all`. A Stage3D grading run must be `categories=full`.
- **Four inherited §18 numbers were refuted, two of which would have misdirected work.**
  `stage3d_blend` is **not a texture row** — its `Test.as` contains no `tex`/`setTextureAt`
  at all, it is pure `setBlendFactors`, ~60 LOC, and s19 filed the board's biggest Stage3D
  row into phase B. `stage3d_fractal` is **not an A′ row** — its only A′ call is a
  `setColorMask(...,false)` that is a no-op against an opaque composite; it is
  **budget-latched** (197M units needed vs a 12M cap). **RTT flips nothing** and must not be
  funded: its only two rows are `stage3d_texture` (blocked by device fonts) and `away3d`
  (HOLD). And `stage3d_bitmap`'s "second mechanism" is **not a Stage3D gap** — the expected
  PNG is itself 86 % black, phase B renders the sprite art pixel-correct, and the residual
  is sprite **placement** (7 `Math.random` + 7 `getTimer` calls). It is the one **worsened**
  band this session, +59 %, and that is phase B working: correct art in wrong positions is
  more outliers, not fewer.
- **The EditText border corner: +11, and the `BACKLOG.md` entry named the WRONG OWNER.**
  `edittext_caret_empty` is SWF v8 / AVM1, so its painter is `tag.c::textfield_render_cb`,
  not `avm2_render_textbox`. The agent patched the named owner first, got a byte-identical
  render, and that is how it surfaced. The backlog's *obvious* reading ("give the rects
  their true fractional extent") would have **regressed** `border_transform` `.01-.03`,
  which pass precisely because `corner_missing` drops the corner on fractional extents.
  Mechanism: Ruffle draws the box as ONE `LineStrip [0,1,2,3,0]` whose bottom and right
  segments **terminate at the centre** of the BR pixel (left half + top half = 3/4) while
  top and left run *through* the other three corners — goldens show BR = 95 or 111, never
  0 or 255. Ending the bottom rect half a device pixel short and the right half a pixel
  long makes them meet at that centre; MSAA resolves 64. All 11 land at **0 outliers**.
- **The slice was 11 comparisons, not 19** — `edittext_caret_multiline` is a **missing
  caret** (20 px of solid black bar at three positions, a separate owner) and
  `edittext_border_transform`'s corners differ by 95 against *its* tolerance of 128, i.e.
  already inside budget. Refuted before any code was written.
- **s19's device-font A1 verdict is REOPENED, in our favour.** s19 priced the outline-
  emission prototype by building it and concluded it flips nothing. Same tree, same build,
  A/B'd: **A1 alone = 13065 outliers (s19's number, reproduced); A1 + this session's
  bold/italic ladder = 15, against a budget of 3.** The ladder is **99.89 %** of A1's
  residual — so A1 is not a band arc, it is **five pixels** from flipping `device-font`.
  The prototype is still unlanded at
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session19-fanout-reports/UNLANDED-devicefont-prototype.patch`.
  **Do not over-read this**: the Stage3D text rows (`stage3d_texture`, `stage3d_fractal`)
  need A1 and are unaffected by the ladder — measured with the ladder in base,
  `stage3d_texture` still grades 206968, byte-for-byte its pre-ladder number. Those rows
  fail a step earlier: **no glyph outlines are emitted at all**, so there is nothing for a
  ladder to choose between. Two different rows, two different bottlenecks.
- **The even-odd fill across `lineStyle()` closed 152 of 154 channels and still fails.**
  Tolerance 1, `max_outliers` 0, and the 2 residual channels are one pixel at max diff 255.
  A −99 % band move worth landing, but **a band lead is not a flip lead** and nobody had
  checked. Residual named and its easy fix falsified: the last 2 channels are the ellipse
  stroke's **inner** edge (we flatten the centreline at lyon's *fill* tolerance and offset
  the chords — 2.0141 vs 2.0653 px against a 2.0 half-width); setting
  `CURVE_FLATTEN_TOLERANCE = 0.002` fixes that pixel and makes the comparison **worse**
  (2 → 24 channels).
- **`away3d` was the session's one open landing risk and it closed clean.** The wave-1
  A/B was inconclusive (30.17 s patched vs 30.20 s reverted) because **two things were
  stacked**: the timeouts happen on **master too** at load ~9-10 — that row runs 15-30 s at
  unchanged code and is the corpus's nearest row to the 30 s wall regardless — *and* the
  pre-hoist patch genuinely cost +3 s (+12 %), because the per-sample store reloaded
  `be->blend_src`/`be->color_mask`/`be->st_*[face]` every sample (`be->color` may alias
  `*be`, so the compiler could not hoist). A loop-invariant hoist proven **bit-identical**
  by a pre/post canary A/B (18/18 md5) made the patched build *faster* than master: 14.60 s
  vs 15.95 s, raytrace 1.88 → 1.83 s. CI confirms `away3d`, `raytrace`, `bitmap`, `fractal`
  and `texture` all **pass**, no timeouts.
- **Canary blind spots, again found by the patches that needed them.** The set could not see
  blend/stencil/colour-mask/texture sampling (only the shared rasteriser half, via
  `rotating_cube`), had **no** member for the EditText antialiased border arm or the
  device-face lookup, and no member reaching `avm2_graphics_cpu_composite` with a
  script-drawn Graphics. Five members added across three patches. `render_canary_tests.txt`
  conflicted three ways at merge as it does every session — `--3way`, keep all blocks.

### Process notes added this session

- **Hold `images=true` until the pixel work has all landed.** One combined
  `mode=graphics categories=full images=true` run grades both axes and refreshes the
  baseline; dispatching an earlier `images=false` run over the first N landed commits
  catches trace regressions while the last agents still have context, at no pixel cost.
- **A band that worsens is not automatically a regression.** `stage3d_bitmap` +59 % is the
  expected consequence of a fix working upstream of an unfixed defect. Say which, with the
  mechanism, or the next session will bisect it.

### s21 correction: multi-check comparisons are ALL, not ANY (2026-09-28)

Until s21, `verify_output.compare_images` passed a comparison if **any** of its
`[[image_comparisons.X.checks]]` passed, and it ignored each check's `filter`. Ruffle
(`tests/framework/src/runner/image_test.rs::test`) requires **every** applicable check to pass:
it returns on the first failing one, skips checks whose `filter` (cfg-like, over
`os`/`arch`/`family`) excludes the platform, and fails with "No checks executed" if none apply.
The s14/s15 reports and earlier sections here that say "passes if ANY check passes" are wrong;
this note does not rewrite them. `verify_output.py` now grades ALL + `filter` (pinned to Linux
x86_64, CI's platform) and records per-check stats (`checks`, `failed_checks`,
`applicable_checks`) in the image JSON. For multi-check rows the flat `outliers` /
`max_outliers` / `excess_outliers` now name the failing check furthest past its budget, so
the 11 multi-check comparisons that already failed can **band-move** with no render change.
`image_status_diff.py` prints a GRADING SEMANTICS banner when one side is pre-s21 and tags
multi-check pass -> fail rows `[ANY->ALL, render unchanged]`.
**Price: 413 -> 408 (-5), a baseline correction, not a regression.** Each local render matched
CI's stored `max_diff` and `diff_channels` exactly. The five: `from_shumway/acid/acid-clip`,
`acid/acid-bitmapData-draw`, `acid/acid-shapes`, `acid/acid-small [output.01]`, and
`visual/cache_as_bitmap/text`. Detail: `SWFRecomp-CC-history:SWFRecompDocs/plans/session21-fanout-reports/w2-image-semantics-report.md`.

## 20. Session-21 state of the board (2026-09-28/29)

Baseline: images run `35423176371` at `d6bcfa56c`, **413 / 587**. Final images run
`36515003936` at `02df69d28`: **433 / 587 (73.8 %)** = **+25 flips, every one predicted by a
patch ledger; −5 pass→fail that are a GRADING CORRECTION; bands 23 improved / 0 worsened.**
Reports: `SWFRecomp-CC-history:SWFRecompDocs/plans/session21-fanout-reports/`. Trace side: `polish-sweep-arc.md` §22.

| patch | flips | comparisons |
|---|---:|---|
| w2-caret-multiline | +6 | `edittext_caret_multiline` .01-.06 (AVM2 had no caret painter at all) |
| w2-edittext-filters (CLOUD) | +6 | `edittext_hscroll .01`, `edittext_selection .01-.03`, `edittext_border_filters`, `edittext_scroll .01` |
| w2-px-b | +3 | `edittext_device_transform_small_shear`, `edittext_border_transform .04/.06` |
| w2-filters-snap | +2 | `blur_scales_with_screen`, `drop_shadow_scales_with_screen` |
| w2-noto-d1 | +2 | `bitmapdata_applyfilter_colormatrix`, `bitmapdata_applyfilter_blur` (its image-axis disposition retired) |
| w2-px-a | +2 | `avm2/bitmapdata_copypixels`, `cache_as_bitmap/nested_rotation` |
| w2-devicefont-a1 | +1 | `visual/fonts/device-font` |
| w2-px-c | +1 | `edittext_hscroll .02` |
| w2-px-d | +1 | `visual/fonts/leading_device_font` |
| w2-acid-filter | +1 | `from_shumway/acid/acid-filter` |

- **The grading correction (−5).** As of `c61f6ebe5`, a comparison passes only if ALL its
  applicable `test.toml` checks pass, and per-check `filter`s are honoured (Ruffle
  `image_test.rs`). We passed on ANY check since s14. `acid-clip`, `acid-bitmapData-draw`,
  `acid-shapes`, `acid-small .01`, `cache_as_bitmap/text` render byte-for-byte as before;
  `image_status_diff.py` tags them `[ANY->ALL, render unchanged]`. **Every pixel total before s21
  used the looser rule** — s14/s15 multi-check flips (stencil, scrollRect) were re-graded here and
  survived.
- **Four "worsened" bands were the same change, not rendering** (`blend_shader_luma_lighten`
  1237 → 37023, `acid-morph`, `graphics_direct_commands`, `bitmapdata_draw`): a failing
  multi-check row now reports the check furthest over budget (usually the tightest) instead of the
  loosest. Each row's count at the OLD check is identical, as are `max_diff`/`diff_channels`/
  `mean_diff` (`w3-band-attribution-report.md`). `image_status_diff.py` now compares such rows at
  the old tolerance and tags them, so a diff spanning `c61f6ebe5` reads "worsened 0". The band
  HISTOGRAM across that commit is still re-binned — don't read it as rendering.
- **"Filters: arithmetically unflippable" (s17-s20) fell to a measured prototype.** Ruffle bitmap-
  caches any filtered object and snaps it to whole DEVICE pixels; s17's "snapping hurts" measured
  a STAGE-pixel snap on a 2× viewport. The family is now −85-98 % across glow/drop_shadow/bevel/
  displacement_map. Its residual is owned by **1-px stroke staircase parity** (circle strokes step
  on different rows than Ruffle's), which is now the single largest pixel lead in the family.
- **s20's L3 "five pixel-centre ties" were two prototype shortcuts** (device units are twips at
  scale 1 → tolerance 2.0 font units; truncate control/anchor points BEFORE flattening). No raster
  change was needed.
- **`w1-pixel-smalls` refuted `bitmapdata_copypixels`'s "phantom local outliers"** (local
  reproduced CI's 20 800 exactly) and **found a browser-only `#ifdef` hiding CI behaviour**; its
  audit of all 25 gates in `tag.c` (w2-px-a report) led to a second (EditText hscroll/selection).
- **The corner rule wasn't contradictory.** `leading_device_font` wants the BR border corner empty
  and `border_transform` wants it 3/4 inked because Ruffle picks the box painter by DEVICE FONT,
  not by transform; our device branch had been calibrated on rows (`embedFonts=true`) that never
  reach it.
- **Recompiler nondeterminism fixed** (`86a1fa74f`): 6 SWFs emitted uninitialised heap into
  `draws.c`; `3_joystick`'s old CI number (307) was effectively random — it is now 4 channels from
  passing.

### Left on the board (session 22)

- **Stroke staircase parity** — owns the remaining filter family (bevel_* ~1000-3000, glow/
  drop_shadow ~2600-7000 vs budgets 0-18) and much else. Needs its own scoping slot.
- **Near-passes:** `3_joystick` (4 channels over tol-128 after the determinism fix),
  `edittext_scroll .02` (one aliased pixel), `edittext_border_filters` passes AT tolerance (max
  diff 32 = 32) — watch it.
- **Off-stage filter sources**: the stage-sized filter layer loses any off-stage part of a filtered
  object (`drop_shadow_angles`' top arc); the fix is an object-sized padded layer. Chained drop
  shadows/bevels still sample offset past the stage edge; unshifted blurs repeat the edge pixel
  where Ruffle reads transparent (needs its own A/B).
- **`cab_mask_filters`** still needs compose-into-offscreen.
- **`verify_output.py` grades 10 tests that Ruffle skips with `ignore = true`** in `test.toml`
  (e.g. `bitmap_pixelsnapping`) — a harness semantics gap like the ALL-checks one. Price before
  fixing (it removes comparisons, it doesn't flip them).
- **Stage3D text rows** now draw text (Noto outlines) but don't move: phase B owns them.
- `text/br_at_start` (a blank line too few, still 77 channels over at the best shift),
  `drawing_order` (deeper diagnosis; tol 0), `blend_modes/layer_*` (0 flips even with layer
  groups), `graphics_gradients` (repeating radial on a stroke).
- Unpriced correctness: AVM2 keyboard `Select*` never sets `sel_active` (no highlight); caret blink
  for wasm; the recompiler's other 8-bit line-style truncation; a recompile-twice determinism check
  in CI.

### Process notes added this session

- **Cloud workers** — see §5a (first use: w2-edittext-filters, 47 min to delivery).
- **A band move across a grading-semantics change is not a render move** — attribute from CI's own
  per-check stats before building anything (the attribution agent needed 2 minutes and no render).

## 21. Session-22 state of the board (2026-10-16/17)

Baseline: images run `36515003936` at `02df69d28`, **433 / 587**. Interim images run `38989007619` at
`939652298`: **468** (+36 gains, all ledgered; −1 `acid-small .05` predicted). Final images run `38995363802` at
`38cf9b1a0`: **490 / 587 (83.5 %) = +59 flips, every one predicted by a patch ledger; −2 pass→fail by DECISION
(Flash-over-Ruffle, below); 0 unexplained.** Reports: `SWFRecomp-CC-history:SWFRecompDocs/plans/session22-fanout-reports/`. Trace side:
`polish-sweep-arc.md` §23. All pixel work ran in cloud sessions on lavapipe, byte-identical to CI's actual PNGs.

| patch | flips | comparisons |
|---|---:|---|
| w2-float-verts | +22 | 12 `blend_modes/*` (s11 "CAPPED" and s18 §3-E "1-sample ties" REFUTED), `simple_shapes/masks` + `masks_equal_clipdepth` (image-axis disposition retired), `overlaps`, `scroll_rect_mask`, `heavy_tesselation`, `layers`, `blur_size_grows`, `color_matrix`, `avm2_button_scroll_rect`, `cache_as_bitmap/avm2_button` |
| w2-avm2-video-stamp | +12 | `visual/video/h264_multinalu`, `h264 [frame2..11]`, `avm2/netstream_seek_flv` (AVM2 NetStream→Video, H.264 framing) |
| w2-jpegxr | +4 | `loader_jpegxr`, `loader_jpegxr_alpha`, `stage3d_texture_bytearray`, `_compressed_alpha` (jxrlib, user-approved dep) |
| w2-drawing-api-lyon | +4 | `MaskTest`, `displayobject_opaque_background`, `fills_and_lines` (at tol), `graphics_draw_path` |
| w2-default-fonts-draw | +3 | `from_shumway/avm1/text-bind`, `cache_as_bitmap/text`, `bitmapdata_draw_masks` |
| w2-glyph-subunit | +3 | `visual/fonts/glyph`, `match_style`, `fallback_preferences` (AT limit, canary member) |
| w2-avm2-stage-view | +3 | `pixelbender_effect_glassDisplace`, `displayobject_z`, `geom_transform` |
| w2-filter-fixes | +3 | `any_blur_scales_with_screen` (s16 disposition struck), `cab_mask_filters`, `acid-filter-2` |
| w2-draw-bigcap-aa | +3 / −2 | `acid-bitmap-draw_quality_high`, `_quality_low` (Ruffle KF), `acid-bitmapData-draw` / `bitmapdata_opaque`, `blend_scroll` |
| w2-hairline-device-width | +2 | `acid-small .01`, `.05` (recovers float-verts' −1) |
| w2-atf-dxt5 | +1 | `stage3d_texture_bytearray_compressed_raw_alpha` |

- **The decided −2.** Flash anti-aliases `BitmapData.draw()` at stage quality LOW (Flash acid goldens are
  md5-identical high/low; Ruffle FIXME). `bitmapdata_opaque` / `blend_scroll` pass only against Ruffle's aliased
  LOW goldens. Matching Flash per the user ruling; RVF entry added; the Ruffle-parity alternative is archived as
  `w2-draw-bigcap-aa-qualitygate.patch`. They stay visible fails.
- **The headline finding: integer-twip vertex quantization in the recompiler** (truncated Levien points, rounded
  stroke corners, `lround`ed libtess2 output) owned the "stroke staircase", the blend "ties", the masks
  disposition and most filter residuals. A float model reproduced Ruffle's golden stroke mask at 0 px; the
  same family recurred in AVM2 glyph outlines (`lround` to font units) and the drawing API (cubic flattening,
  circle anchors). **Lesson: before calling an edge "AA" or a "tie", model the geometry in float against the
  golden; quality=low rows are 1-sample point-in-triangle tests, no AA at all.**
- **Five dispositions/verdicts fell**: `blend_modes` CAP (s11), s18 §3-E ties, `simple_shapes/masks` ACCEPTED,
  s16 `any_blur_scales_with_screen` "Ruffle divergence" (the SWF hides those cells via PlaceObject3 Visible),
  s19 "h264 is an unrefreshed stem" (AVM2 had no NetStream video pipeline at all).
- Cloud workers graded absolutely after proving their before-render md5 = CI actual PNG on each row; cheaper than
  any local A/B and CI-grade.

### Left on the board (session 23)

- **Filter label residuals**: `glow`, `glow_without_composite_source`, `drop_shadow` are each **3/0** (one EditText
  label pixel, the comma of "K,I"); `bevel_*` ×3 + `glow_with_alpha_strength` at 24/18 (label pixels) — 7 rows
  within reach of a depth-0 text glyph fix.
- **Padded filter layer** (w1-offstage-filter §1.4): `drop_shadow_angles` 549 and `displacement_map` 336 now that
  stroke parity landed; `bevel` 744 is one filter-edge row at y=305.
- `avm2/bitmapdata_draw`: tol-128 check 753/600 is the last one failing (1-px text baseline; golden is a Flash
  capture — Ruffle's model puts the baseline where we do).
- AVM1 embedded-glyph precision: the same 4 xtrace pixels fail `morph_test1` frame2-6 + `Video-EmbedSquareTest`
  (6 comparisons, w1-pixel-smalls lead 1); `edittext_scroll .02` needs a port of Ruffle's device glyph build.
- **Watch**: `gnash misc-ming.all/shape_test` worsened 16074 → 17911 in the final run (still failing; attribute it
  — likely the stroke re-expansion or filter capture change) and the zero-headroom rows (`fallback_preferences`,
  `fills_and_lines`, `edittext_border_filters`).
- `netstream_play_flv` 179/… (Spark decode precision, same family as `colorconversion/h263`);
  `pixelbender_effect_glassDisplace_shaderfilter` (ShaderFilter), `blend_shader_luma_lighten` (blendShader),
  `stage3d_texture` (RTT + true advances), `acid-color-0` TextField colour bug (band), `definefont4` (FTE arc).
- Harness: `verify_output.py` ignores `ignore = true` (1 image comparison, `bitmap_pixelsnapping`) — board flag
  rather than skip; subtest images (`bitmapdata_drawwithquality`) are not graded.

### Process notes added this session

- **Cloud-first mode** (§5a): wave 1 AND wave 2 in the cloud; local = merge/CI/oracle. See arc §23.3.

## 22. Session-23 state of the board (2026-11-21)

Baseline: images run `44922638965` at `08709f658` (CI pinned to `ubuntu-24.04`; no pixel row moved without an upstream
test change), **489 / 594**. Interim `44930669727`: 523/610 (+18 ours, +16 NEW upstream `visual/video/vp6_inter_frames`
comparisons, all passing). Interim `44935781892`: 529/610 (+6). Final `44944147057` at `9a970370e`: **532 / 612
(86.9 %)** — +25 render flips + 2 instrument-enabled passes, every one on a ledger; **0 pass→fail**. Trace side:
`polish-sweep-arc.md` §24. All pixel work ran in cloud sessions on lavapipe, byte-identical to CI's actual PNGs.

| patch | flips | comparisons |
|---|---:|---|
| `7e2a045c1` w1-glyph-precision (AVM1 EditText baseline/pitch truncated to whole twips) | +8 | `morph_test1` frame2..6, `edittext_scroll .02`, `text_field_mask`, `acid-text-escape` |
| `57015b2db` w2-glyph-levien (device-font glyph synth: lyon Levien + float) | +7 | `glow`, `glow_without_composite_source`, `drop_shadow`, `bevel_inner/outer/full`, `glow_with_alpha_strength` (last 4 at 18/18) |
| `7b6a69124` FAAN IDCT for Spark | +3 | avm1+avm2 `netstream_play_flv`, `visual/video/deblocking` (`colorconversion/h263` 10808 → 3) |
| `353732f52` w2-padded-filter | +2 | `drop_shadow_angles`, `displacement_map` |
| `cfbcb6658` w2-stage3d-text (RTT + budget 48M + real Noto metrics) | +2 | `stage3d_texture`, `stage3d_bitmap` |
| `ca9c46595` w1-drift-avm2 | +2 | `stage3d_texture_bytearray_compressed_alpha` (drift re-flip), `bitmapdata_encode_png_visual` |
| `995782154` w2-context3d-readback | +1 | `context3d_draw_to_bitmap_data` |
| `72ef0be14` w2-harness-subtests (GRADING INSTRUMENT) | +2 / denominator +2 | `bitmapdata_drawwithquality` low + high (drawWithQuality → draw); `bitmap_pixelsnapping` → ignored; `edittext_device_transform_basic [embedded__output]` newly graded (fail); 4 renames pass→pass; new totals ignored 6, ruffle_matched_fail 9 (report-only) |

- **Instrument semantics now in force:** `ignore = true` comparisons are recorded `ignored` (out of the denominator);
  ≥ 2 `[subtests]` grade per merged subtest (`<subtest>__<cmp>`), version-keyed sets grade the canonical variant only,
  freetype subtests ignored. `ruffle_match` (vs `output.ruffle.png`) is REPORT-ONLY — those rows stay fails under the
  Flash-over-Ruffle ruling (`graphics_draw_path`, `cache_as_bitmap/avm1_color` are byte-identical to Ruffle's sidecar).
  `image_status_diff.py` pairs renames and lists ignored moves separately.
- **Headline findings:** (a) the s22 "AVM1 embedded-glyph precision" family was a **0.656-twip baseline**, not outlines
  (two workers found it independently); (b) Ruffle's device-font glyphs are coarse Levien chords — **finer flattening
  moves AWAY from Ruffle**; (c) `stage3d_*` were frozen by a fragment budget latch, not RTT or sprite placement;
  (d) `bevel` y=305 is a background-checker pixel-centre tie, not a filter edge.

### Left on the board (session 24)

- ~~AVM1 runtime `filters` never rendered~~ **DONE post-s23** (`77545c5ac`): `empty_child_filter_bounds` predicted
  fail→pass (0 outliers, max 1). Leftovers (game-visible, no corpus rows): ColorMatrix/Convolution/DisplacementMap
  runtime filters draw nothing; a dynamic filter root's bitmaps/text/attached children skip the filter layer; gradient
  filters keep the single-colour approximation. Detail: `polish-sweep-arc.md` §24.4.
- Zero-headroom rows: `bevel_inner/outer/full`, `glow_with_alpha_strength` (18/18), `fills_and_lines` (126 channels at
  tol), `fallback_preferences` (0 outliers spare), `edittext_border_filters`; `text-bind` 587/600.
- `bevel` y=305 checker tie: oracle needs Ruffle's own test runner at `quality=low` (the exporter has no quality option).
- quality=low hairline tie-break (`shape_test` 15994; Flash takes the +0.5 px side) — A/B on `acid-small .01/.05` first.
- Per-line max ascent/descent for the AVM1 render pitch (`br_at_start` 1664, `style_changes_in_html`).
- `acid-color-0` 17376 → 749 with ancestor colour transforms on AVM1/timeline text (prototype in `w1-pixel-misc`), still
  a band (gradient residual); AVM2 twin latent in `avm2_render_textbox`.
- ShaderFilter on Bitmap + `applyFilter(ShaderFilter)` (`glassDisplace_shaderfilter` +1 medium; rider
  `pixelbender_dithering`); `blend_shader_luma_lighten` NO-GO (needs PBJ→WGSL).
- `bitmapdata_encode_jpeg_visual` (JPEG encoder), `bitmapdata_draw_cab_quality` (2640, exposed by the drawWithQuality
  alias), `visual/static_text_offstage` (3 sub-mechanisms), `bitmapdata_draw` (tol-128 Flash hinting, NO-GO),
  `definefont4` (DefineFont4 + TextLine render mini-arc), `colorconversion/h263` last pixel (h263-rs port, NO-GO).
- Re-goldened to Flash upstream (`graphics_draw_path`, `cache_as_bitmap/avm1_color`, `graphics_simple_shapes`,
  `graphics_gradients`, `sprite_with_frames`, `Video-EmbedSquareTest`): we match Ruffle's sidecar; real Flash fidelity
  work, not drift fixes.

### Process notes added in session 23

- **No-graphics grading policy (user, 2026-11-21):** interim grading runs are `graphics/full` (+ `images=true` when
  pixel patches landed) ONLY. The no-graphics leg runs on the FINAL grading run, and earlier only when a landed patch
  touches no-graphics-only code (`swf_core.c`, `tag_stubs.c`, `#ifdef NO_GRAPHICS` arms without `|| OFFSCREEN_RENDER`).
  The weekly `weekly-no-graphics.yml` canary stays. Evidence: s20–s23 per-test mode parity in every run, apart from
  predicted rows (s23: `audio/aac`, graphics-only by design).
- **Land measured wave-1 prototypes directly** when CI-grade and sweep-clean (s23: 5×, all graded exact).
- **Trigger merges on the worker's REPORT file**, not on branch existence (workers push interim WIP).
- **Branch cleanup:** a `.claude/settings.local.json` allow rule `Bash(git push origin --delete fanout/*)` (user, s23)
  lets the coordinator prune merged `fanout/*` branches at closeout, after `cmp`-ing each branch's report with its
  archived copy on master.

## 23. Session-24 state of the board (2026-11-21/22)

Baseline: images run `44965247383` at `ff2e2e9d6` (the post-s23 grade), **534 / 613**. Interim `44979572176` at
`3f803679d`: **539 / 613 (+5)**, every flip on a ledger by name, 0 pass→fail. Final `44986836161` at `9561027db`
(+ attach-order, trace-only): 0 image moves. Trace side: `polish-sweep-arc.md` §25. All pixel work ran in cloud
sessions on lavapipe; every landed hunk had a CI-grade before leg (md5 = CI actual).

| patch | flips | comparisons |
|---|---:|---|
| `e51883660` w2-bitmap-encode-shader (JPEG encoder via vendored `stb_image_write`; ShaderFilter on Bitmap + `applyFilter(ShaderFilter)` via the CPU PixelBender evaluator, cached on a BitmapData version; drawWithQuality vector cxform/blend + explicit quality + top-left fill rule) | +3 | `bitmapdata_encode_jpeg_visual`, `pixelbender_effect_glassDisplace_shaderfilter` (byte-exact), `bitmapdata_draw_cab_quality`; band `pixelbender_dithering` 2744871 → 1277415 |
| `fdfec3aaf` w2-text-pitch (EditText leading carried in twips; per-run embedded face for `<b>`/`<i>`; Fixed8 glyph colour; root static text per-instance glyph slots + bounds cull) | +2 | `text/br_at_start` (1672 → 4), `text/style_changes_in_html` (24998 → 0); band `visual/static_text_offstage` 16016 → 9600; `text-bind` max-1 move, outliers unchanged |

- **Premises refuted by measurement:** `br_at_start` was fractional tag leading truncated to whole pixels, not the
  per-line max ascent/descent; `style_changes_in_html` was the per-run embedded face plus Fixed8 colour;
  `acid-color-0`'s residual is DefineBitsJPEG3 alpha edges + a ring edge + centring, not a gradient residual; the AVM2
  textbox cxform twin is latent in no graded row.

### Left on the board (session 25)

- `visual/static_text_offstage` 9600: exactly the two squares of sub-mechanism (c), a general AVM1 `BitmapData.draw` gap.
- `pixelbender_dithering` (now e_large): needs the CPU bitmap-fill arm in `avm2_cpu_raster_shape`.
- `acid-color-0` band (JPEG3 alpha edges, ring edge, centring — w1-pixel-text §1).
- ShaderFilter on non-Bitmap display objects (GPU filter-layer readback or a CPU walk; no row); ShaderJob/ShaderFilter
  writeback stores straight alpha into the premultiplied store (a translucent source would show whether Flash
  premultiplies).
- Perf lead: key a GPU texture cache on `Avm2BitmapDataExt.version` (every Bitmap's pixels are re-uploaded every frame).
- `bitmapdata_draw_cab_quality` canary tier 2 → 1 now that CI confirms the pass (zero headroom; non-EOF line edit).
- Unchanged from §22: zero-headroom rows (`bevel_*`, `glow_with_alpha_strength`, `fills_and_lines`,
  `fallback_preferences`, `edittext_border_filters`, `text-bind` 587/600 — re-confirmed NO-GO s24), `bevel` y=305 checker
  tie (needs Ruffle's test runner at quality=low), quality=low hairline tie-break, `definefont4` (NO-GO, price unchanged),
  `blend_shader_luma_lighten` (PBJ→WGSL), `bitmapdata_draw` (tol-128 hinting), `colorconversion/h263`, the re-goldened-
  to-Flash rows.
- Runtime-filter leftovers from §22 (CM/Convolution/DisplacementMap, dynamic filter root bitmaps/text, gradient filters
  single-colour approximation) — still open, game-visible, no rows.
- Optional local oracle fixtures (need mxmlc): `w2-bitmap-encode-shader-probe/` `shaderfilter_cache`, `draw_cxform_blend`.

### Process notes added in session 24

- Interim images run folded the parallel perf fix (`10b5dff69`) in rather than spending a separate graphics run on it.
- Wave 1 sized to the board (6 slots); pixel slots each priced ≤ 3 flips and every priced flip landed.

## 24. Session-25 state of the board (2026-11-22)

Baseline: the s24 final images run `44986836161` (`08fdbcad6`), **539 / 613** (the only code between was the browser-only
SharedObject hook). Interims `45060637552` (+6), `45065076248` (+3), `45069424445` (+4); final `45078991452` at
`697669e5f` (+9). **561 / 613 on the baseline comparisons (+22, every flip on a ledger by name, 0 pass→fail)**;
572 / 624 counting 11 new regression-fixture comparisons, all passing. Trace side: `polish-sweep-arc.md` §26. All
pixel work ran in cloud sessions on lavapipe with CI-grade fidelity proven per row (before md5 == CI actual).

| patch | flips | comparisons |
|---|---:|---|
| `697669e5f` w2-nearpass-land (lyon stroke joins in the recompiler; focal clamp in the shader; Ruffle Matrix*Matrix translation rounding; rotated `draw()` coverage; AVM1 Drawing-API gradient matrix Fixed16 + linearRGB/alpha ramp) | +9 | `bitmapdata_draw_rotation`, `gradient_focal_point`, `acid-gradient`, `acid-gc`, `doubleAndRegister`, `acid-scale`, `acid-gradient-2`, `movieclip_begin_gradient_fill`, `movieclip_line_gradient_style` |
| `ee9ea8738` w1-pixel-blend-mask (layer groups; AVM2 colorTransform aMult-only bug) | +3 | `layer_alpha`, `layer_erase`, `bitmapdata_colortransform` |
| `20cd63b32` w1-pixel-text (device-font layout→local scale at render; narrow-field inverted gutter mask) | +3 | `edittext_device_transform_basic`, `_negative`, `edittext_gutter` |
| `0f35012bd` w1-pixel-drawing (runtime Drawing-API z-order + transforms; translucent stroke joins once) | +2 | `drawing_order`, `cache_as_bitmap/drawing_api` |
| `c4ccaf2be` w2-avm2-cm-copyfrom (AVM2 ColorMatrixFilter GPU + draw(); `Graphics.copyFrom`; lineStyle byte alpha) | +2 | `bitmapdata_draw_filters`, `graphics_direct_commands` |
| `78f15f639` w2-acid-morph-gradient (recompiler morph ramp) | +1 | `acid-morph` |
| `a6ce01d5b` w2-netstream-flv-screen (timer method-form `this`) | +1 | `netstream_play_flv_screen` (out of `ignored_tests.txt`) |
| `7d1d2bd6e` w2-acid-text-kerning (DefineFont2/3 kerning) | +1 | `acid-text` |
| `a281b60d4`, `d83fbab22`, `f2325de53`, `be31edbfd`, `2afd3e36d` | 0 (game-visible) | exact layer groups + AVM2 port; Drawing-API clip `Color`; nested PO3 filter lists + runtime CM; attached-sprite `Color` + depth-ordered attached pass; hidden-clip capture |

- **Zero-headroom watch list additions:** `layer_alpha`/`layer_erase` (max == tol), `graphics_direct_commands` (tol 64:
  262/300), `acid-morph` (5400/5600, 2517/2600).
- **Refutations:** acid-mask is an AA model (not a mask mechanism); `MaskTest-2` is a device-font row byte-identical to
  Ruffle's sidecar; the morph "gradient lerp" premise; `BeginBitmapFill` is 71 % device-font label; `bitmapdata_draw_filters`
  is a filter row, not a drawing row.

### Left on the board (session 26)

- **`visual/filters/bevel` is 3 pixels from a flip** (732 → 3 excess after `697669e5f`; residual (456,28), (19,294),
  (19,299), stem/serif pixels; w2-nearpass-land report §New leads 1).
- AVM2 twin of the Drawing-API gradient ramp fix (`avm2_display.c` `gfx_gen_ramp` still `GRADIENT_RAMP_LINEAR_U8` with
  rounded alpha); the CPU `BitmapData.draw` gradient sampler (`SAMPLE_GRADIENT_RAMP` nearest) vs Ruffle.
- `visual/static_text_offstage` 9600 (AVM1 `BitmapData.draw` timeline arm, sub-mechanism (c)); `pixelbender_dithering`
  (CPU bitmap-fill arm); `acid-color-0` (JPEG3 alpha edges + ring + centring); `String_path_variable_button` (button-bound
  EditText; now free after `n-play-game`).
- Layer groups: N1 (a filtered object inside a layered offscreen — unverified hazard, S to check), N3 (group cxform on the
  composite). AVM1/timeline ColorMatrix with off-diagonal terms through the new `renderer_run_color_matrix` pass.
  `BitmapData.draw()` of a source with blur/glow/drop-shadow filters.
- Colour: Drawing-API content of placed/attached clips; dynamic-under-placed colour + matrix inheritance (w2-dynclip §leads).
- Filters: authored ConvolutionFilter renders as a blur (neither Flash nor Ruffle); AVM1 runtime DisplacementMap; gradient
  filters' single-colour approximation (no Ruffle oracle; Flash capture needed).
- Kerning: the trace-side twin (`textWidth`/`getCharBoundaries`; oracle-gated) and `letter_spacing` in glyph runs.
- Unchanged NO-GOs: `blend_shader_luma_lighten` (PBJ→WGSL; L6 CPU-PixelBender route is the live alternative), `bitmapbuttons`,
  `place_object_test`, `blend_scroll`, `bitmapdata_opaque`, `h263`, `definefont4`, F/G device-font + FlashType text rows
  (record dispositions so they stop being re-diagnosed), `font_lookup_as3` (RVF entry to write).

### Process notes added in session 25

- Fan-outs run full size when the user wants the credits used; a thin board is filled with plan-of-record arcs.
- Pixel fixtures: an "analytic" golden must be confirmed against the Ruffle exporter before landing; when the test runs at
  `quality = "low"`, compare exporter(twin) vs exporter(original) instead (the exporter renders high only).

## 25. Session-26 state of the board (2026-11-23)

Baseline: the s25 FINAL images run `45078991452` (`9277f3799`), **572 / 624** (561 / 613 on the s24 set).

Images runs:
- Interims: `45094460914` (+2), `45104409805` (+5 cmp), `45114820633` (+2).
- FINAL `45240685954` at `1396f1e10`; confirming run `45273227748` at `7e14f54dd`, 592 / 637 (+ `avm1_morph_instances_ratio`; − `pixelbender_dithering` = upstream drift: Ruffle `5128d3943` replaced its golden with a Flash Player reference after our final run — now a real Flash target, excess 1801 over 32500).

Result: **593 / 636** (final); 592 / 637 at the confirm and again at `005bea42a` (run `45284922078`, 0 moves).
- **+11 by name.** The s24 set went 561 → 570 / 613, and the s25 set 572 → 581 / 624.
- **12 new regression-fixture comparisons**, all passing.
- **2 priced losses**, each dispositioned with an `<!-- image-axis -->` marker.

Trace side: `polish-sweep-arc.md` §27.

| patch | flips | comparisons |
|---|---:|---|
| `5f4db0e60` w2-acid-clip-fill-region (per-layer fill/stroke interleave for StateNewStyles; DefineText glyph translation rounded to whole twips) | +4 cmp | `acid-clip`, `3_joystick` (1 level headroom), `acid-text-6` output + frame5 |
| `509768d1d` w1-pixel-nearpass (sprite-nested EditText at its root ancestor depth; TrueType implied midpoints truncate) | +2 | `morph_test1` frame1, `filters/bevel` (0 headroom 6/6) |
| `1aef9cc7b` w2-tail-bitmap-draw (AVM1 `draw()` of timeline shapes + static text; bitmap-fill shapes kept) | +2 | `static_text_offstage`, `pixelbender_dithering`; `bitmapbuttons` 618042 → 52 |
| `b66bfdfc8` w2-blendshader-cpu-pbj (blendShader through the CPU PixelBender evaluator) | +1 | `blend_shader_luma_lighten` (s25 NO-GO fell); `shader_as_mask` 2100 → 366 |
| `0cb6a9512` w1-attached-button-dispatch (b) | +1 | `String_path_variable_button` |
| `6a6699c55` w2-applyfilter-edge-growth (Flash blur model: whole-source taps, output grown by the reach, 6-bit size) | +1 / −2 | +`bitmapdata_applyfilter_destpoint_edges`. −`bitmapdata_applyfilter_blur` (Ruffle-generated golden; ACCEPTED Cat 2 + RVF). −`filters/blur_quality` (golden inconsistent with `blur_fractional`) |
| `84e4fefc0` + `5f5304072` text-cx-jpeg3, edittext-border-cx | 0 | `acid-color-0` 17315 → 308 (floor ~110: never flips without step 3) |
| `18a58261a`, `ed35fe421`, `3a8e02dcd`, `f0fa5cfb7`, `c948d0e61` | 0 (game-visible) | applyFilter Glow/DropShadow/Bevel/Convolution (`destpoint_edges` 149477 → 30394 before edge growth); N1 filtered child in a layer group (AVM1+AVM2); live PO3 ColorMatrix passes; attached-holder render; per-instance morph ratio (N gold streaks) |

- **Bands improved without a flip:** `bitmapbuttons`, `acid-color-0`, `shader_as_mask`, `destpoint` (before its flip).
- **Zero-headroom watch list additions:** `filters/bevel` (6/6), `3_joystick` (1 level).
- **Refutations:**
  - The off-diagonal CM "needs the GPU pass" (false for RGB).
  - The `bitmapbuttons` NO-GO.
  - The stage3d "failing Context3D call" (it is a shading-budget latch).
  - acid-clip "char 6 region order" (it is cross-layer stroke order).
  - The EditText border-corner "runtime bug" (the oracle's Dx12 line-rect path).
  - "Every JPEG3 row moves" (AVM2 rows use premultiplied `bd_seed_embedded`).

### Left on the board (session 27)

- **`avm2/pixelbender_dithering` now has a FLASH golden** (upstream `5128d3943`; limit 32500, we are 34301, 1801 over). This is the first real Flash oracle for the PixelBender CPU path, so re-sync the corpus first. Also, upstream `d87764213` re-renders the JPEG reference tests at high quality; price that drift before s27 wave 1.
- **Flash captures unblock the held work.**
  - `avm2_applyfilter_glow_kernels` (trace) and `avm2_bitmapdata_draw_filtered` (Ruffle's draw ignores filters). After the capture: switch `bd_draw_cm_filtered` to the `fb_*` model (S); GradientGlow/GradientBevel kernels (S).
  - N3 layer-group alpha: capture `probes/n3_layer_alpha.swf`. Ruffle is per-child like us, so an exporter golden is invalid.
  - A Flash image of `bitmapdata_applyfilter_blur`.
- **applyFilter tail:**
  - GPU display-filter blur vs the Flash model is untested (`blur_box_kernel`).
  - `bitmapdata_drawwithquality` is at 3152/3197.
  - AVM1 `applyFilter`/`draw()` has CM only.
  - A Convolution with ≥20 entries is misread as a CM (XS).
- **`cache_as_bitmap/avm1_color` NO-GO:** the Flash no-snap rule costs 3 passes (`avm2_button`, `drawing_api`, `scroll_rect`; all have Ruffle-made goldens). The RvF entry is still unwritten.
- **ColorMatrix leftovers:** a live CM under a placement cxform; alpha-bias >0 CMs stay folded; a folded CM survives `filters=[]`.
- **`shader_as_mask` 366:**
  - truncating rounding in `renderer_composite_alpha_mask`;
  - a blendShader node with mask/filters/scrollRect still draws NORMAL;
  - RvF candidate: Ruffle composites OVER where Flash REPLACEs.
- **`acid-color-0` 308:** step 3 (premultiplied timeline-bitmap sampling) is NO-GO. It is renderer-wide (32 rows plus an images run), and the floor is ~110.
- **Text and glyphs:**
  - The native renderer never soft-wraps `wordWrap` fields, possibly a large family (M–L).
  - EditText glyph compose rounding for scaled fields.
  - DefineText matrix fidelity in the recompiler (M).
  - The AVM2 static-text and `avm2_render_textbox` cx twins.
  - `draw()` of a tinted EditText.
- **Holds:**
  - bevel `O` 2 px (headroom only);
  - the `3_joystick` tol-32 knob offset (the exporter has no input replay);
  - `acid-shapes` self-intersecting translucent fills.
- **Render and bitmap leads:**
  - A holder's Drawing-API content paints over its attached children (S–M).
  - Per-movie static bitmap bases for loaded children.
  - AVM1 `draw()` Drawing-API paths are still aliased.
  - `bitmapbuttons` 52 ch of corner AA.
  - Stage3D cube sampling (needs the shading-budget latch lifted).
- **N pixels:**
  - level-1 trap-switch glyph colour, 27 px;
  - exit-door panels, 36–64 px;
  - ragdoll thin strokes.
- **Flash-fidelity NO-GOs of record:**
  - AVM2 `gfx_gen_ramp` twin (moves away from Flash), CPU gradient sampler;
  - `blend_scroll`, `bitmapdata_opaque`, h263 IDCT;
  - `graphics_draw_path`, `graphics_simple_shapes`, `gradientTransform`, `bitmapdata_draw`;
  - `place_object_test`, `definefont4`, F/G device-font + FlashType rows, `font_lookup_as3`.

### Process notes added in session 26

- **Exporter on Dx12** inks line-rect corners at 3/4; use `WGPU_BACKEND=vulkan` for border goldens.
- **Ruffle's test runner** is the oracle for timers and loaded children (one input step per frame). See also the shared-tree staging rule above.
- **A Ruffle-generated golden is not a Flash oracle.** When a Flash-model change loses such a row, price the loss, disposition it (ACCEPTED + RVF + image-axis marker), and keep the Flash-correct pass (user ruling: Flash over Ruffle).

## 26. Session-27 state of the board (2026-11-24)

**Baseline:** the s26 record images run `45284922078` (`df7729df2`), 592 pass / 41 fail.

**Images runs:**
- Wave 0 `45300086369` (0 moves).
- Interim #1 `45312833576` (+3).
- Interim #2 `45339607994` (0 flips, 1 priced band).
- Interim #3 `45434403230` (1 new-fixture regression, fixed).
- FINAL `45536913308` at `8f4f6e395` (results `cb14cd063`).

**Result: 626 pass / 39 fail** (+6 ignored, 3 skip). On the baseline intersection it is 594 / 633: **+2 by name, 0 regressions**.
- **35 new regression-fixture comparisons**, all passing. Most goldens are real Flash 32 captures.
- **Bands:** −1 b_tiny, −1 d_moderate. Trace side: `polish-sweep-arc.md` §28.

| patch | flips | comparisons |
|---|---:|---|
| `d3b6d71b8` w1-drift (`bmp_sample` ties round up) | +1 | `avm2/pixelbender_dithering` 34301 → 9413 under upstream's FLASH golden |
| `202340a12` w1-render-bitmap-leads | +2 (−1 later) | `visual/blend_modes/shader_as_mask`; `acid-color-0`, which passed from interim #1 to interim #3 |
| `31d3e3237` w2-jpeg-flash-decode + w2b-jpeg-refine (IJG v7+ model) | −1 priced | `acid-color-0` pass → fail (1135 over, b_tiny). The golden is Ruffle-made and our decoder is bit-exact vs Flash on `bitmapdata-clone`, which still fails its own Ruffle golden at 18693. Flash over Ruffle: the RvF entry has an `<!-- image-axis -->` marker |
| `cceb5133a` w2-flash-filter-kernels | priced band | `bitmapdata_applyfilter_blur` 39351 → 47515 (Ruffle golden; ACCEPTED Cat 2 + RvF since s26) |
| interim #3 → final | band | `bitmapbuttons` 52 → 39 (a_epsilon) |
| everything else (layer/group alpha, applyFilter AVM1, holder drawing, text, N, browser) | 0 corpus | 35 fixture comparisons, among them 12 group-alpha (AVM1 + AVM2) and 6 AVM1 applyFilter/CM from Flash captures |

### s27 golden provenance (rounds 1 + 2: `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/golden-provenance.md`)

> **s27 golden provenance, round 2.** Direct-mode runs are now **pinned to 1:1**. A root stub (`capture/PinStub.swf`)
> loads the test into `_level0` only once the X window has settled. The test then runs as the real root from its
> frame 1, and the harness installs `test.toml` fonts as device fonts. **Both hitTest "RvF candidates" are
> retired.** `movieclip_hittest` and `displayobject_hittestpoint_boundary` match their goldens at 1:1 (4/4 pinned
> runs, and on Windows). The round-1 `false`s were the show-all scale race.
> **596 comparisons re-graded: 255 Flash, 11 near, 142 not Flash, 188 untestable.** Of the 38 failing rows on the board,
> 15 have Flash goldens. `filters/blur_quality` matches Flash at 0 px (RvF written).
> - **Default quality:** 2 goldens are Flash at its default HIGH quality although `test.toml` says low: `gradientTransform`
>   (exact) and `acid-color` frame1.
> - **Windows:** of the 12 `known_failure` + `.ruffle.png` "Flash references" that Linux rejected, Windows reproduces
>   none. The 6 text rows look like captures from a Windows host with ClearType off. Proving that needs a system-wide
>   Windows setting change, so it waits for the maintainer's OK.

**Re-priced board.** The table is in `golden-provenance.md` §"Re-priced pixel board". A row whose golden is not Flash is
not a Flash target. Price it as headroom against Flash, not against the golden.

**Goal-4 decision: DONE after closeout (the maintainer, 2026-11-24: "store a set of fixes, and apply the fixes after
redownloading").** The 5 swaps below are landed as `ruffle-tests/flash_fixes/` (re-applied by `download_tests.sh`;
RvF "s27 golden swaps"). They were graded in run `45547012629` (results `e1425f417`): 0 status moves, 3 bands worse against Flash (`blend_scroll` +95, `strokes/scale` +4104, `graphics_draw_path` +40 channels) and `definefont4` −111. The rest of the table stands:
- 5 per-row golden **swaps** to Flash captures: `visual/simple_shapes/strokes/scale`, `avm2/graphics_draw_path`,
  `avm2/bitmapdata_opaque`, `avm2/blend_scroll` and `visual/definefont4` (we are closer to Flash than its golden).
- `gradientTransform` stays as a Flash target.
- 2 deferred swaps, `place_object_test` and `shape_test`, once our miss is under ~1k px.
- 6 keeps: `bitmapdata_draw` (host-dependent), plus 5 device-text rows that get a "Windows-like Flash, not reproducible"
  disposition.

None of the swaps flips a row to pass. Their value is an honest residual. Swapping needs a per-row golden-override
mechanism in `image_triage.py` or the runner (S–M; design first).

### Left on the board (session 28)

- **Flash fixes** (`ruffle-tests/flash_fixes/`): extend only with FP32-proven goldens; grade each swap by name. Next candidates: `place_object_test` and `shape_test` (root capture), once our miss is under ~1k px.
- **Quality model:** `gradientTransform`'s golden is Flash at HIGH, while we follow `test.toml` low. The 9-px miss may
  be our AA mode.
- **Text:**
  - wordwrap render fixture: Flash glyph AA, ~590 channels (it keeps an interim Ruffle golden);
  - `rotated_glyphs`: 1111 px vs Flash;
  - AVM2 selection tint: needs an ADDED_TO_STAGE fixture;
  - device-text rows: DONE after closeout. The ClearType-off Windows pass does not reproduce the goldens
    (golden-provenance.md §Round 3), so they keep the "unreproducible host" disposition.
- **Filters:**
  - applyFilter DropShadow residual and Bevel sample residual;
  - GPU display-filter growth: NO-GO as of record;
  - w2b-group-alpha `shadow_shape_a50` residual, 768 px.
- **N:** thin-stroke Flash pixel snapping is the N ladder's next slice (hairline fixture parked under
  `SWFRecomp-CC-history:SWFRecompDocs/plans/n-levels-5plus-hairline-fixture/`).
- **Leads:**
  - `movieclip_hittest_shapeflag`: pinned Flash says `false` on 3 golden-`true` lines;
  - the `shapeflag` hit-test lead;
  - `bitmapdata-clone` has 0 headroom vs its Ruffle golden, but we are bit-exact vs Flash. It is an RvF candidate if it
    ever flips.
- **Flash-fidelity NO-GOs of record:** unchanged from §25, minus the swap candidates above, which now have Flash captures.

### Process notes added in session 27

- **The Flash oracle is the first choice** (`tools/flash-oracle/`):
  - AVM1 in DIRECT mode, pinned (`--wrapped` changes `_root` and depths);
  - `--screen` for non-LAYER blends, because `draw()` is wrong for them;
  - the exporter is a fallback only.
  - The binaries never go to the cloud. The coordinator runs the capture requests locally and archives them under
    `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/*-local-oracles/`.
- **A Flash-correct model can lose a Ruffle-golden row.** Price the loss in the brief before landing, disposition it
  (RvF + image-axis marker), and keep the model (`acid-color-0`, `bitmapdata_applyfilter_blur`).

## 27. Session-28 state of the board (2026-11-26)

**Baseline:** graphics images run `45547012629` at `7c3cfdcb7` (results `e1425f417`), 629 pass / 39 fail by status sum.

**Images runs** (all graphics full, `images=true`): interim #1 `45687311987`, #2 `45694673542`, #3 `45707261082`,
#4 `45718037295`, #5 `45750698566`, #6 `45867407140`; **FINAL `45878805896` at `bfa47037b` (results `014124ed5`)**.

**Result: 545 pass / 140 fail** (+6 ignored, 3 skip; 694 comparisons). On the baseline intersection it is
**528 / 668: 0 gains by name, 101 pass → fail, every one priced by name before or at its interim, all against Ruffle-made
or exporter goldens** (the maintainer's ruling: match Flash, not Ruffle). 19 new comparisons, all passing.
Bands: 11 better, 10 worse, all graded. Trace side: `polish-sweep-arc.md` §29.

This is the first session where the pixel pass count fell on purpose. Three Flash models landed, and each lost
Ruffle goldens it was priced against:

| model (commit) | pass → fail | fail → pass | how it was graded |
|---|---:|---:|---|
| Flash thin-stroke snap `09b2c9130` (+ glyph ¼-px snap `b4b96919a`) | 51 at interim #2 | 8 at interim #5 (6 `simple_loop_test` flash_fixes + 2 own fixtures re-goldened to FP32) | `snap-pixel-audit-report.md`: all 51 owned by the stroke snap; none had a Flash golden; 49 Flash-ward / neutral, 2 away (D1, mostly recovered by lowq, below) |
| filter residuals `bc585e9f2` | 2 (`edittext_scroll` .01/.02) | | device-font labels; priced, no flash_fix |
| drawing-API snap `e81d27317` | 3 (`cursor`, `fills_and_lines`, `avm2/stage3d_texture`) | | `cursor` / `fills_and_lines` priced; `stage3d_texture` unpredicted, but the FP32 capture puts the border edges at x=5, y=394 = ours (RvF) |
| Flash LOW model `ed63ce7c4` (+ 37 swaps) | 54 at interim #6 | 1 (`focal_radial`) | `lowq-corner-rule-report.md` §6 name for name (18 swapped goldens, 15 recapture, 21 rest); unlisted band moves graded vs fresh FP32 LOW captures in `w1-local-oracles/interim6-low/` |
| n-join-disc `03527a3f8` | 0 | 0 | acid-stroke-0 7965 → 7173 (= its ledger); 2 FP32 fixtures |

**Worsened bands at FINAL vs baseline, all graded:**
- `acid-color-0` 1135 → 18835: ours→FP32 8683 vs golden→FP32 26477, far closer to Flash than the golden is (interim6-low).
- `font_lookup_as3` 11520 → 13812: closer to Flash than the golden (interim6-low).
- `acid-shapes` 88 → 243: priced in the n-drawapi-stroke-snap ledger. The golden is Flash, so this one moves 0.25% AWAY from Flash. It is the only Flash-golden row that worsened, and it is on the board.
- The rest are ≤ 2% (`Video-EmbedSquareTest`, `BeginBitmapFill`, `acid-textfield`, `acid-text-4/5`, away3d, stage3d_fractal).

**Better bands:** `graphics_gradients` 3685 → 304, `place_object_test` 38238 → 5073, `acid-stroke-0` 52702 → 7173,
`acid-shapes-testing` 41339 → 10317, `graphics_draw_path` 704 → 192, `strokes/scale` 23391 → 12576,
`graphics_draw_triangles` 1812 → 996, `shape_test` 15994 → 10300, `sprite_with_frames`, `graphics_simple_shapes`,
`gradientTransform`.

### Flash fixes at closeout (`ruffle-tests/flash_fixes/fixes.json`, 62 entries)

`python3 ruffle-tests/apply_flash_fixes.py --check` (main tree): **ALREADY 5, APPLIED 57, 0 STALE, 0 UPSTREAMED**.
Every entry is sha-pinned to the upstream file it replaces and names its FP32 evidence and its RvF section.

| source (RvF section) | kind | n | rows |
|---|---|---:|---|
| s27 golden swaps | image | 5 | `visual/simple_shapes/strokes/scale`, `avm2/graphics_draw_path`, `avm2/bitmapdata_opaque`, `avm2/blend_scroll`, `visual/definefont4` |
| s28 trace-provenance | trace | 4 | `avm1/goto_rewind_movieclip_replace`, `avm1/movieclip_hittest_shapeflag`, `avm1/watch_recursion_swf6`, `avm1/watch_recursion_double_swf6` |
| s28 w2-loaded-shell-land | trace | 7 | `avm1/mcl_unloadclip`, `avm1/mcl_loadclip`, `avm1/mcl_target_png`, `avm1/mcl_target_jpg`, `avm1/mcl_target_gif87a`, `avm1/mcl_target_gif89a`, `avm1/mcl_mislabeled_target` |
| s28 w2-occupied-depth | toml | 3 | `from_gnash/misc-ming.all/place_object_test`, `from_gnash/misc-ming.all/place_object_test2`, `from_gnash/misc-ming.all/path_format_test` |
| s28 snap-pixel-audit | image | 6 | `from_gnash/misc-ming.all/loop/simple_loop_test` (frames 1,2,3,5,6,7) |
| s28 lowq-recapture | image | 37 | `avm2/displayobject_mask`, `avm2/displayobject_scrollrect`, `avm2/graphics_bad_direct_commands`, `avm2/loader_loadbytes_events`, `avm2/mouse_pick_dobj_mask`, `avm2/mouse_pick_non_interactive_dobj_mask`, `from_gnash/misc-ming.all/morph_test1` (frames 1,2,3,4,5,6), `visual/blend_modes/add`, `visual/blend_modes/darken`, `visual/blend_modes/difference`, `visual/blend_modes/hardlight`, `visual/blend_modes/invert`, `visual/blend_modes/lighten`, `visual/blend_modes/multiply`, `visual/blend_modes/overlay`, `visual/blend_modes/screen`, `visual/blend_modes/subtract`, `visual/blend_modes/alpha_no_layer`, `visual/blend_modes/erase_no_layer`, `visual/blend_modes/layer_alpha`, `visual/blend_modes/layer_erase`, `visual/cache_as_bitmap/drawing_api`, `visual/cache_as_bitmap/nested_rotation`, `visual/drawing_api/gradient_focal_point`, `visual/filters/color_matrix`, `visual/fonts/glyph`, `visual/simple_shapes/gradients/focal_radial`, `visual/simple_shapes/layers`, `visual/simple_shapes/gradients/gradients`, `visual/simple_shapes/gradients/reflect`, `visual/simple_shapes/gradients/repeat`, `visual/opaque_background` |

There are no STALE or UPSTREAMED entries. After the next upstream refresh (`download_tests.sh`), run `--check`. Re-derive
any STALE entry against Flash before re-applying it, and delete any UPSTREAMED entry.

### Left on the board (session 29)

- **LOW model next slice** (`lowq-sample-point-model-status`):
  - the .5-tie probe (`avm2_button_scroll_rect`);
  - the LOW stroke y rule (class c `drawing_order` +934, `masks{,_equal_clipdepth}` +279);
  - a Windows check of the swap candidates `invalidClipDepth`, `from_shumway/gradient`, `acid-gradient(-0)` and
    `acid-filter` before they become flash_fixes.
- **Strokes (N ladder head):** emit the closed seam as two caps in builders/lyon (the first cut opened holes; price on
  the n-join-disc ledger); the LOW stroke raster; `acid-shapes` 0.25% away from its Flash golden
  (thick curved strokes, quarter-grid AA).
- **Text:** `rotated_glyphs` (1111 px vs Flash); 16-level glyph AA (NO-GO L as of w1-text-glyph-aa); the wordwrap
  fixture's interim Ruffle golden; the 22 unpriced glyph-snap Ruffle-golden losses noted by w1-text-glyph-aa.
- **AA mode:** Flash HIGH = 4×4 SSAA (w1-avm2-vector-flash); our HIGH is MSAA. It is a candidate cause of HIGH-quality edge
  residuals, but unmeasured. Size it before any slot.
- **Filters:** bevel HOLD probe captured; GPU display-filter growth NO-GO re-priced (w1-filter-residuals).
- **Flash fixes:** `place_object_test` and `shape_test` goldens ARE Flash at LOW (the old-stub trap), so they are not
  swap candidates. Our miss (5073 / 10300) is a real gap.
- **Leads:** `movieclip_hittest_shapeflag` (trace flash_fix landed, still mismatch); `bitmapdata-clone` (bit-exact vs Flash,
  0 headroom vs its Ruffle golden).

### Process notes added in session 28

- **Price every model's Ruffle-golden losses by name before landing; grade the interim against that list.** A loss
  that is not on the list is a regression until an FP32 capture says otherwise. Interim #6 = lowq §6 exactly.
- **Grade unlisted band moves with fresh FP32 captures, not with the golden.** Put the ours→FL / golden→FL table next to the
  captures (`w1-local-oracles/interim6-low/README.md` is the template).
- **A swap is a `fixes.json` entry, never a hand edit of a downloaded golden.** Run `--check` in the main tree: a worktree without
  upstream downloads reads MISSING.
- **The old-stub trap:** pinned AVM1 "low" captures from before 2026-11-25 are HIGH. Re-capture before trusting one as a LOW golden.

## 28. Session-29 state of the board (2026-11-27)

**Baseline:** s28 FINAL `45878805896` at `bfa47037b` (results `014124ed5`): 548 pass / 140 fail / 6 ignored / 3 skip by status sum.

**Images runs** (graphics full, `images=true`): interim #1 `45907020469`, #2 `45914277386`, #3 `45920452660`,
#4 `45928279588`; **FINAL `45938113471` at `2d40d3799` (results `51ab63688`)**.

**Result: 552 pass / 140 fail** (+6 ignored, 3 skip; 701 comparisons). On the 696-row baseline intersection:
**+1 (`invalidClipDepth`, FP32 swap) / −1 (`acid-large`, priced: toward its FP32 LOW capture; Ruffle-made golden)**;
46 bands better, 21 worse, every move on a landing ledger. 6 new comparisons, all pass. Trace side: arc §30.

**Models landed** (each priced by name before landing, each interim graded against that list):

| model (commit) | status moves | bands | graded against |
|---|---|---|---|
| Flash HIGH text coverage `9c9be05ef` (4 sub-scanlines × exact x, 1/16) | 0 | rotated_glyphs 1034 → 198 px vs FP32; border bands | FP32 W1/W2 captures (`w1-local-oracles/w1-text-pixels/`) |
| n-seam-caps `faeaaba4b` (seam capped only when snapping separates ends) | 0 | hinting caps 8388 → 7056 | 2 FP32 fixtures |
| pixel gaps `5c0f4f56f` (LOW glyph pen whole px; cab snaps LOW only; acid-shapes geometry) | 0 | place_object_test 5073 → 2604, acid-shapes 243 → 88, avm1_color 1200 → 230 | FP32 LOW captures |
| TSNAP `1fcf2b1c1` (translation snapped per display-list level at LOW, ties to even) | tie probe → pass; `acid-large` −1 priced | 14 `blend_modes` ~85% closer, button_scroll_rect 234 → 45 | FP32 tie probe + flash_fixes goldens |
| LOW stroke raster `6a27fc2e0` (¼-grid width, thin pen n = min(W,4) < 5.5 px, axis-band, hairline unsnapped) | `lowq_stroke_probe` new pass | acid-stroke-0 7426 → 3413, reflect/repeat 5628 → 2382, `blur_size_grows` 2988 → 35098 (FP32 LOW 133827 → 130473: Flash-ward) | FP32 stroke probe; Flash LOW gate 0 status moves |
| w3 seam join `2d40d3799` (wide seams that cannot snap build a join) | 0 | `movieclip_line_gradient_style` 773 → 614 (FP32 −111) | FP32 LOW LNX + WIN |

**Measured NO-GO:** Flash-exact HIGH AA as a renderer change (w1-aa-sizing): 0 of 10 failing HIGH rows flip, −7
Flash-golden −4 regression passes; 130/140 failing rows are LOW. Reopen criterion: register §1b. *(HIGH AA: overturned in s32 for fills and strokes, `NO_GO_REGISTER.md` §1b.)*

### Flash fixes at closeout (`ruffle-tests/flash_fixes/fixes.json`, 93 entries; +31 in s29)

`python3 ruffle-tests/apply_flash_fixes.py --check` (main tree): **ALREADY 22, APPLIED 71, 0 STALE, 0 UPSTREAMED**.

| source (RvF section) | kind | n | rows |
|---|---|---:|---|
| s29 coordinator Windows check of s28 LOW candidates (WIN == LNX) | image | 2 | `from_shumway/invalidClipDepth`, `from_shumway/acid/acid-filter` |
| s29 w2-disposition-land (s28 TP captures) | trace | 3 | `avm2/dependent_strings`, `avm2/loader_applicationDomain`, `avm2/swz` |
| s29 w2-pixel-gaps-land (coordinator FP32) | image | 2 | `visual/simple_shapes/text_field_mask`, `from_shumway/gradientTransform` |
| s29 w2-rm-avm2-land | toml | 15 | `from_avmplus/ecma3/Date/e15_9_5_{4,10,10_1,10_10,10_11,11,12,12_1,13,15_1,17_1,22_1,28_1,29_1,35_1}` (`mock_timezone`) |
| s29 w2-rm-avm2-land | trace | 3 | `avm2/try_catch_typed`, `avm2/slot_holes_fail`, `avm2/slot_id_exceeds_trait_count` |
| s29 LOW recapture after TSNAP (WIN == LNX) | image | 4 | `from_shumway/acid/acid-color` (output, frame1), `acid-gc`, `acid-gradient-1` |
| s29 LOW stroke raster golden swaps (WIN == LNX) | image | 2 | `visual/drawing_api/drawing_order`, `visual/drawing_api/cursor` |

Kept as Ruffle goldens (FP32 WIN ≠ LNX, host-dependent; RvF): `from_shumway/gradient`, `acid-gradient`,
`acid-gradient-0`, `visual/drawing_api/fills_and_lines`. **STALE / UPSTREAMED: none.** After the next upstream refresh
run `--check`; re-derive any STALE entry against Flash before re-applying it, delete any UPSTREAMED one.

### Left on the board (session 30)

- **LOW model:** the LOW fill .5-vertex tie (`lowq_tsnap_tie_probe` rows 4–5 budget: 45° stroke width, 3-px rect band,
  drawRect .5 tie); `acid-large` (priced loss; an FP32 swap candidate after a WIN == LNX check);
  `avm2_layer_group_alpha` / `_erase` (exporter HIGH goldens; FP32 LOW captures taken in s29, NOT graded).
- **Strokes:** the AVM2 twin of the w3 seam-join gate (`avm2_display.c` `gfx_build_stroke`, needs an on-screen scale at
  build time); translucent-union slivers in `drawingUnionTris` (vertex weld before `tessAddContour`). N stroke ladder is at
  its floor; the next N step is gated on the AA reopen criterion.
- **Real Flash gaps with Flash goldens:** `acid-shapes` (88, structural thick curved strokes: take an FP32 HIGH capture of
  the residue first; it is also the aa-sizing reopen criterion), `place_object_test` (2604), `shape_test` (9709, open-fill
  parity NO-GO L), `acid-stroke-0` (3413), `sprite_with_frames` (re-grade vs FP32 LOW now the stroke raster is in).
- **Text:** `morph_test1` ×6 LOW glyph rule (the only real Flash losses of the glyph snap); TextFlow/FlashType stays NO-GO.

### Process notes added in session 29

- **Never route binaries through `git merge-file`** (it emptied a flash_fix PNG). Copy binaries; union `fixes.json` as JSON.
- **CI outlier counts ≤ the worker's local prediction is normal** on some rows; grade the name and the direction.
- **A grading run with a lost shard publishes partial results.** Rerun the failed jobs and grade the republished commit.

## 29. Session-30 state of the board (2026-11-27)

**Baseline:** s29 FINAL `45938113471` at `2d40d3799` (results `51ab63688`): 553 pass / 140 fail / 6 ignored / 3 skip on
the comparison set.

**Images runs** (graphics full, `images=true`): interim #1 `46040854188`, #2 `46061659732`, #3 `46078812768`,
#4 `46085491256`; **FINAL `46090531443` at `6441e7d5d` (results `8abd7880f`)**.

**Result: 564 pass / 137 fail** (+6 ignored, 3 skip; 710 comparisons). On the 701-row baseline intersection:
**+3 / 0** (`from_shumway/acid/acid-shapes`, `visual/simple_shapes/gradients/gradients`, `morph_test1` [frame1]); 32
bands better, 31 worse, every move on a landing ledger or FP32-graded. 8 new comparisons, all pass. Trace side: arc §31.

**Models landed** (each priced by name before landing; each interim graded against that list):

| model (commit) | status moves | bands | graded against |
|---|---|---|---|
| AVM2 + AVM1 drawing-API HIGH curve flatten 0.01 px (`a18a0e033` w2-stroke-geometry-land) | **acid-shapes fail→pass** | 6 Flash-golden HIGH rows toward; `hittestpoint_boundary` +4 priced | 6 new FP32 HIGH fixtures (WIN == LNX) |
| LOW symmetric vertex tie +1/256 px both axes, 3 exemptions; TSNAP on the local offset; field-local pen (`a18a0e033` w2-lowq-land) | **gradients, morph_test1 f1 fail→pass** | blend_modes ×14 + twins −3 224; filters ×6 toward FP32 (host-dep.), acid-scale +160 and style_changes_in_html +904 AWAY (priced) | FP32 LOW `--screen` + WIN (`w1-local-oracles/w2-lowq-land/`) |
| LOW DefineFont2 whole-px advance at SWF ≥ 7 (`715a5300c` w2b-lowq-text) | 0 | BeginBitmapFill 794 → 293, df2 probe 52 527 → 12 891 | FP32 v5–v8 probe (`w2b-lowq-text-fixtures/`) |
| Timeline-shape HIGH flatten 0.01 px via `SWFRECOMP_CURVE_TOL_TWIPS` (`715a5300c` w2b-stroke-timeline) | 0 | 47 toward / 3 away (`scroll_rect_scaled`, `acid-small` .01/.05) | whole non-LOW corpus enumerated by codegen; L1 to golden |

**Measured NO-GO:** residual convex-side stroke excess (Flash is WIDER than the exact Minkowski offset: a half-width
plateau of +1.15–1.2 px at hw ≥ 32; no quad-offset model fits). AVM2 HIGH seam twin: 0 px.
**HELD (refuted by FP32):** pen y per font kind (`SWF_TF_LOW_PEN_LOCAL_Y=0` keeps the slot's rule, default off).

### Flash fixes at closeout (`ruffle-tests/flash_fixes/fixes.json`, 100 entries; +7 in s30)

`python3 ruffle-tests/apply_flash_fixes.py --check`: **ALREADY 22, APPLIED 78**.

| source | kind | n | rows |
|---|---|---:|---|
| s29 pre-launch FP32 LOW (WIN == LNX) | image | 1 | `from_shumway/acid/acid-large` |
| s30 w2-rm-avm2-land | trace / toml | 2 | `avm2/swf_9_goto_in_construct_frame` (FP32 cut at a tick), `from_shumway/timeline/nav/clipDepth` (`num_ticks = 4`) |
| s30 coordinator FP32 LOW `--screen` (WIN == LNX) | image | 3 | `from_shumway/acid/acid-scale`, `visual/simple_shapes/overlaps`, `visual/simple_shapes/heavy_tesselation` |
| s30 coordinator (FP32 golden's host TZ) | toml | 1 | `avm1/global_instance_decls` (`mock_timezone` CEST) |

Kept as Ruffle goldens (FP32 WIN ≠ LNX, host-dependent): `visual/filters/bevel` (46 243 ch), `glow` (1 598),
`drop_shadow_angles` (176). Re-goldened in `regression/` directly: `avm2_layer_group_alpha` / `_erase` (FP32
`--screen` LOW; draw() is invalid for non-LAYER blends).

### Left on the board (pixels)

- LOW: `style_changes_in_html` field-5 y switch; the LOW glyph chord rule (recompiler, M); `acid-scale` tie cost;
  filters LOW (host-dependent goldens: grade vs LNX FP32 only).
- HIGH: convex stroke excess (NO-GO, measured); Flash-exact HIGH AA (NO-GO s29, register §1b; acid-shapes now
  passes, so the criterion's example row is gone). *(HIGH AA: overturned in s32 for fills and strokes, `NO_GO_REGISTER.md` §1b.)*

## 30. Session-31 state of the board (2026-12-24)

**Baseline:** `51429328803` at `48f6ca597` (results `3bd8d56c4`): 578 pass / 150 fail. **Final:** `51580925053` at `4ac92a155` (results `a8e8fc22b`): **621 pass / 129 fail**. No image that passed at the baseline is lost.
Trace side and run table: arc §32.

**Models landed** (rules proved by FP32 captures unless marked):

| model (commit) | rule | status moves |
|---|---|---|
| LOW path rasteriser (`25c40b654`; needs a rebuilt recompiler) | Every path point rounds to a whole device px, ties to even. Row r is sampled at y = r; a span covers round(x_left) to round(x_right) - 1. A curve is one line when abs(floor(Ax/2)) + abs(floor(Ay/2)) <= 1, A = p0 - 2c + p1 in px; otherwise it is stepped down the rows by its slope (`lqs_bent`, `4ac92a155`: x and t accumulate and are never put back on the curve; look-ahead of a whole chord on the first row, half a chord after; 52 wrong rows of 3,300; kill switch `SWF_LOWQ_SCAN_WALK=0`). Strokes: W <= 3 is a pen on the minor axis, W >= 4 an outline with whole-px offsets (round joins and caps approximate). A cached entry is rasterised before its blit snap; `opaqueBackground` fills the unsnapped bounds | 13 fail to pass |
| One bitmap sampler for fills and AVM2 `Bitmap` objects (`250ef9a68`, `19bf231ed`) | Mip level = floor(log2(texels per device px)), capped by how often BOTH sizes halve evenly; mip texel = floor(sum of 2 x 2 / 4). LOW: nearest texel, whole-px origin, smoothing ignored. HIGH: 1/4-px origin, bilinear inside the level when smoothed, nearest when not. The full-size step is rounded to 16.16, then divided by 2^level and truncated | `acid-large`, `BeginBitmapFill` fail to pass |
| AVM1 `attachBitmap` (`95cf7c04b`) | The same sampler. The clip origin snaps to whole px (LOW) or 1/4 px (HIGH). At HIGH its edges are not antialiased, unlike an AVM2 `Bitmap`: a pixel is painted whole when its centre is inside | 2 fixtures |
| HIGH vertices on the quarter-pixel grid (`662097b28`) | x coverage is 4 columns at the MSAA column centres; y is 4 sub-scanlines | none; 87 of 108 moved comparisons closer |
| Thick closed outlines have a hole (`6c04945a8`, `06a6f0c45`) | painted and hit; whole-pixel hit test for such outlines (`da3470847`) | fixtures |
| Turned (3D) objects (`06a6f0c45`, `da3470847`) | painted flat into a bitmap with a 2-px margin, then stretched over the quad with a bilinear filter. We draw the geometry directly by the same mapping, so edges inside a shape stay sharper than Flash's | `displayobject_z`, `geom_transform` closer |
| LOW text pen y (`3c688e8a5`) | a DefineFont3 baseline rounds in local y through SWF 9, in world y from SWF 10 | none |
| Transparent colour matrices, far translations, scrollRect crop floored (`3c688e8a5`) | | 3 fail to pass |

**Kill switches:** `SWF_BITMAP_MIP=0` (sampler). **Cost to know about:** a `Bitmap` shrunk 2x or more gets its mip levels built on every draw. Measured on a real GPU: about 0.5 ms per draw of a 512 x 512 bitmap (`mip-cost-probe/README.md`, history repo). No game was timed. Caching the levels until the `BitmapData` changes would remove most of it.

**Measured NO-GO** (register §1b): LOW curves at 10 twips; `avm1_color` (needs a surface per cached clip); `bitmapbuttons`; everything that needs 16-sample coverage
(`graphics_draw_triangles`, `avm2_button`, `acid-mask`, `acid-image`, `acid-scale`). *(HIGH AA: overturned in s32 for fills and strokes, `NO_GO_REGISTER.md` §1b.)*

### Flash fixes at closeout (`ruffle-tests/flash_fixes/fixes.json`, 104 entries)

`python3 ruffle-tests/apply_flash_fixes.py --check`: ALREADY 104. Three retired (`visual/cache_as_bitmap/drawing_api`, `acid-gc`, `acid-scale`: Ruffle ships FP32 HIGH goldens now), nine added:

| kind | n | rows |
|---|---:|---|
| `test.toml` | 5 | `num_ticks` for gnash `ActionOrderTest3`, `ActionOrderTest4`, `RegisterClassTest4`, `PlaceAndRemove`; budgets of `acid-bitmap-fill` |
| image | 3 | `visual/filters/blur_quality` and `avm2/symbol_class_conflict` (FP32 LOW), `acid-bitmap-fill` (FP32 HIGH) |
| trace | 1 | `avm1/form_loader_encoding_2` |

### Left on the board (pixels)

See arc §32.4. A failing row's golden is not always Flash: `w3-local-oracles/pixel-provenance/` (history repo) compares every image that failed at interim 4 with FP32. Read it before you fund a row.

### Process notes added in session 31

- LOW and HIGH goldens get mixed up upstream. Capture both qualities before fitting a rule to a golden.
- `ruffle-tests/render_canary.py capture --out DIR --label L --tests LIST --jobs 4 [--recompile]` renders a list for a pixel A/B; use `--recompile` whenever the recompiler changed.

## 31. Session-32 state of the board (2026-12-24)

**Baseline:** `51580925053` at `4ac92a155`: 621 pass / 129 fail. **Final:** `51735087421`, NG `51735102746` at `d69e2afb5` (results `533cd79d3`): **711 pass / 71 fail**.
Pictures that passed at the baseline and fail now: `from_shumway/acid/acid-blend-2` `output.10` only (one channel, 131 off where the limit is 130; the picture as a whole is closer to Flash). Trace side and run table: arc §33.

**Models landed** (rules proved by FP32 captures unless marked):

| model (commit) | rule |
|---|---|
| HIGH scan, `hqs_*` (`ed3b45eab`) | The LOW rasteriser on a grid 4 times finer in x and y: crossings to 1/4 px, ties to even; the colours of the 16 sub-pixels are averaged and cut to a whole level. Each sub-pixel has one owner, the topmost fill. Pen = 2 x floor(u / 2) sub-pixels, at least 4. In a transparent layer, and for a cacheAsBitmap object, the alpha is cut too. Graded builds only (`HIGH_SCAN` in `stroke_snap.h`; `SWF_HIGH_SCAN=0/1/2`) |
| Gradient ramp (`cb009077e`) | One of 256 entries per pixel, read at the top-left corner at every quality, never interpolated. Pad radials on Linux go through SSE's 12-bit `rcpps(rsqrtps())` and never below entry 8 |
| Ties of a linear ramp, AVM1 and AVM2, stage and `draw` | 15 bits below an entry, single-precision inverse kept in 16.16, step cut, a new span every 256 px, translation: twips times 255/256 with reflect and repeat, the object's matrix, then to the nearest 1/256 px (`gradient_ramp.h` `gradient_place`, `gradient_walk_init`; every pixel of six captures). Radial and focal ramps use the same place; in AVM2's `draw` they are walked too, D and f q r stepped in single precision (`gradient_radial_seek`) |
| LOW caps, joins, curves, hairlines (`8779dea5e`, `78f2c0adc`, `ac363c83e`, `9b2d778ed`, `f6640a96d`) | Any angle, thick and thin, cubics included; the points of a hairline round to nearest like any other |
| LOW scenes (`82cd3e5ae`) | text placement, tied edges and layer blends |
| Display filters (`37efbe90c`, `9f8562f4c`, `d69e2afb5`) | Integer arithmetic, whole levels after each pass. At LOW a filtered object has its own bitmap: origin on whole px, left edge at an odd distance, so a tied span end goes to that bitmap's even column. Passes cover only the filtered object (`db0d40d2e`): **a new way to draw must call `filter_ext_note_draw`, or a filter cuts it away** |
| Turned (3D) objects (`b1cb496b7`, `3385d5134`, `15206ab56`) | drawn into a flat bitmap first, then stretched, with their filters, masks and blends |
| Embedded text (`ff5d1ff5c`) | whole-pixel advances, imported fonts, cut words |

**Kill switches:** `SWF_HIGH_SCAN=0`, `SWF_BITMAP_MIP=0`. **Cost to know about:** the HIGH scan needs 14 to 26 ms of CPU per frame for 300 moving shapes and about 10 times the vertices for large ones (no real GPU was measured), which is why real-time builds do not have it.
Mip levels are kept while the `BitmapData` does not change (`2e76e750f`).

**Not settled:** text at HIGH on the 4 x 4 grid; mask edges at HIGH; fills of loaded movies (not scanned at HIGH); everything in arc §33.4.

### Flash fixes at closeout (`ruffle-tests/flash_fixes/fixes.json`, 188 entries)

104 at the start of the session. The new ones are FP32 captures: text and shape pictures at LOW (`62e00abbc`), host-dependent rows graded against Linux Flash (`6d130077c`), and two rounds ruled on by the maintainer (`7201a51d1`, `c7f739174`).

### Process notes added in session 32

- `run_image.py` does not bring child movies along; `direct_shot.py` does.
- Rebuild `SWFRecomp/build` after a recompiler change; the HIGH scan also needs new generated code for timeline shapes.
- Local pictures of JPEG XR rows fail without libjxr (`loader_jpegxr*`, `stage3d_texture_bytearray*`): not a regression.

## 32. Session-33 state of the board (2026-12-26)

**Baseline:** `51735087421` at `d69e2afb5`: 711 pass / 71 fail. **Final:** `51879825415`, NG `51879827536` at `ecd4d7731`: **870 / 41**. Trace side and run table: arc §34.
No picture went from pass to fail against that baseline. The ledger names those that got farther from their golden, with the reason.

**Models landed** (rules proved by FP32 captures unless marked):

| model (commit) | rule |
|---|---|
| Edges by root version (`3f66c6930`, `rendering/root_version.h`) | The SWF version of the ROOT movie decides, not that of a loaded one: up to 12 in 16.16 fixed point with ties up, from 13 in float with ties to even. An object at x.5 px goes up below version 8, to the even px from 8. `SWF_ROOT_VERSION` overrides; rows whose golden came through the version-13 wrapper are listed in `ruffle-tests/wrapper_goldens.txt` |
| Scene sum at HIGH (`851fc30fc`, `HIGH_SCENE`) | The 16 sub-pixels of a pixel belong to the whole scene: opaque paint replaces them, translucent paint blends each in whole levels, and the average is cut. Costs 1 to 8 ms a frame; graded builds only |
| Mask edges at HIGH (`a921213d9`, `hqm_*`) | The mask has the 16 sub-pixels of a fill, and they cut the content's one by one; a mask that is only a stroke hides everything |
| Scan in the fragment shader (`d0c6c6be5`, `b0b826f6c`) | Bands of rows; gradients in bands too. This made real-time builds possible |
| Text at HIGH (`a02a2584e`), "advanced" text (`39b361707`, `2e1562aea`, `lqa_*`) | Outline and pen on Flash's grid. Alignment zones stretch and move upright glyphs; a curve is cut into the fewest chords within .1 px; levels by a ramp per hint and size; AVM2 "advanced" up to 140 px in fields and at least 190 px in static text |
| Gradients (`53fc8a94a`, `86167da26`, `5a43aa968`, `113df143b`) | Place and steps cut or rounded as Flash does, for linear, radial and focal, straight and turned |
| Whole levels (`b016b71bd`, `7bd84834b`, `3bb72c77c`) | Translucent paint in a layer is `c * (a + 1) >> 8`; blends and smoothed bitmaps in integers |
| Cached clips (`3d0c42eaa`) | A bitmap of its own; `opaqueBackground` painted |

**Browser builds** hold both ways (`HIGH_SCAN=2`, `SWF_HIGH_SCAN` read at the start through `edge_scan_on()`), chosen by `SWFRecomp/wasm_wrappers/edge_switch.js` (default: `EDGES_DEFAULT`, accurate). A page shows the switch by an empty element with the id `swf-edges`. `SWF_EDGE_SWITCH=0` builds without it. `HIGH_SCENE` and `EXACT_BLEND` stay off there.
Real GPU, builds without the switch / fast / accurate: N 87.5 / 86.2 / 90.4 frames a second, Snake 24 and Doodle Jump 20 in all three (`gpu-timing-2026-12-25/`, history repo). Memory at the start is equal since `95c0fdc5b`.

**Kill switches:** `SWF_HIGH_SCAN=0`, `SWF_HIGH_SCENE=0`, `SWF_BITMAP_MIP=0`.

### Flash fixes at closeout (`ruffle-tests/flash_fixes/fixes.json`, 213 entries)

188 at the start of the session; the new ones are FP32 captures, `20a9d325c` by the maintainer's rulings.

### Process notes added in session 33

- `run_image.py` makes the test a child of a version-13 root; `direct_shot.py` plays it as the root. Edges differ between the two for movies below version 13.
- AVM2 movies that use `stage` in their constructor need `direct_shot.py`.
- A row whose budget is far above its count hides a loss: lower the budget with the landing that earns it.

## 33. Session-34 state of the board (2026-12-26)

**Baseline:** `51879825415` at `ecd4d7731`: 870 pass / 41 fail. **Final:** `51947942400`, NG `51947957017` at `a5ba2aa05`: **955 / 40**. Trace side and run table: arc §35.
84 new pictures, `acid-text` from fail to pass, none from pass to fail; 35 older pictures closer, 4 further (named in arc §35.0).

**Models landed** (rules proved by FP32 captures):

| model (commit or slot) | rule |
|---|---|
| Curve steps, roots up to version 12 (`w1-curve-steps`, `lqs_bent_fixed`) | A curve is always stepped from its top end, two steps a row, by forward differences: `dt = 1 / (2h)` cut to 2^-24, `dt²` rounded to 2^-24, steps in 8.24, points in 16.16 cut DOWN after each step. Exact for the 240 curves of the probe |
| "Advanced" text (`w1-font-ramp`, `font_ramps.h`; `w1-text-ties`, `lqa_glyph`) | 43 font NAMES have tables of levels of their own; light text has its own too. In a "pixel" field the pen goes to 1/8 px, then the stretched left edge to a whole px, and the rest goes on to the next pen. Version 8 has all text half a px right and up; up to version 9 a half goes to the even px, from 10 up. Fonts with equal outlines use the zones of the one drawn first |
| Text colours (`9255b79e7`) | Static text and fields take the whole colour transform of their placement; each record of a DefineText keeps its colour; the light/dark choice of "advanced" text is made after the transform |
| Text cuts (`519b70dc5`, `rendering/text_clip.h`) | A field does not cut its letters, except: a line wider than the field (2 px inside), device text (2 px inside), "advanced" text (3 px outside), a cached or filtered field (its box and 1 px). A line that does not fit whole is left out, but for the first. Static text is cut by its tag's bounds only when it is cached, filtered or "advanced" |
| Groups (`w1-pixel-small`, `w2-group-alpha`) | Every filter starts a new sum of the scene. An ALPHA or ERASE child is painted as one group first, and acts on any bitmap its parent has of its own. SUBTRACT, INVERT and HARDLIGHT over the clear part of a LAYER show the child's colour |
| Made clips and button records (`63a572fcf`) | A clip made by a script is painted at its depth inside its holder's group, mask and crop. A button record has a blend mode and filters |
| Taken ids (`519b70dc5`) | The first definition of an id counts, for every pair of kinds |

**Browser builds:** `HIGH_SCENE` and `EXACT_BLEND` are built in and off (`SCENE_DEFAULT`, `BLEND_DEFAULT` in `edge_switch.js`; `?scene=1&blend=1`). A shape is scanned in a frame a whole number of px from the stage's, so text and edges are those of the graded scan. A scene that stands still is computed once.
**Whoever edits the scene:** the bodies are in `scn_compute` and the `scn_*_now` functions; what they read from outside must go into `ScnIn`, a new field of a target into `scn_copy_box`, or a still scene misses its change (`SWF_SCENE_KEEP=0` against `1` shows it).
Real GPU, N, of 120 frames a second: 93 with both off, 57 with both on before the scene merge, 63 after it; 300 translucent shapes 82 against 15. Mouse moving: 75.5 before the handler look-up, 83.3 with it and the event replay (`gpu-timing-2026-12-25/`, history repo).
**Mouse in browser builds:** events wait in a queue and are replayed between two frames (`SWF_BUTTON_EVENTS`, `?button_events=0|1|2`, default 1, `LIVE_BUTTON_EVENTS_DEFAULT` in `swf.c`; ⚖ the maintainer 2026-12-26).

**Kill switches:** `SWF_HIGH_SCAN=0`, `SWF_HIGH_SCENE=0`, `SWF_EXACT_BLEND=0`, `SWF_SCENE_KEEP=0`, `SWF_SCENE_PART=0`, `SWF_BITMAP_MIP=0`.

### Flash fixes at closeout (`ruffle-tests/flash_fixes/fixes.json`, 216 entries)

213 at the start; new: `acid-text`, `acid-chars`, `duplicate_font` (LOW captures, `70ac28bc0`).

### Process notes added in session 34

- **Link both browser modes for every landing:** `build_test.sh trace_swf_4 wasm` and `build_test.sh graphics/three_boxes wasm --graphics`. The mode without graphics broke twice; native builds only warn.
- `run_image.py` and `direct_shot.py` show only what Flash repaints: put a box as large as the stage under a probe of text that leaves its bounds.
- History repo, `session34-fanout-reports/coord-scripts/`: `rows2.sh` (rows of several suites, 5 at a time, one line each with the count and the limit), `both.sh` (the two links side by side).
