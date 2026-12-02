# Design: take the per-test `_results/` files off `master`

Status: **SHELVED (the maintainer, 2026-12-02): leave it for now**, since result churn should slow as the corpus is
mostly passing. The maintainer leaned to C (the goal is to stop the main repo growing). Copying or emptying the results
branch alone saves nothing: every branch object is already in master's history through the merges, and an empty branch
breaks the next run's baseline. If reopened: C (§4), or A plus a `--single-branch` clone note. No file, workflow or
script was changed.
Source: the fifth blind review, item 8 (history repo, `SWFRecompDocs/plans/repo-cleanup/blind-review-5-2026-12-02.md`;
"stop tracking per-test `_results/*.json` … on master, and keep only the summary tables"). Recorded as ruling 8 (OPEN)
in [`repo-cleanup-plan.md`](repo-cleanup-plan.md) §28. Forward-only: published history is never rewritten.

## 1. How it works today

1. Each publishing `ruffle-tests.yml` run (graphics per change, no-graphics weekly) combines its shards into
   `<suite>/_results/{STEM}.json` in the **master checkout** (`STEM` = `results_graphics` or `results`).
2. `scripts/ci/publish_results.sh` backs those up, runs `git checkout -B ruffle-test-results origin/ruffle-test-results`,
   restores them, regenerates every derived file (filtered JSON, diff JSON/MD, per-suite MD, the cross-suite tables,
   `RUFFLE_COMPARISON.md`), commits "Update Ruffle test results (mode=…)" and `git push -f`. The branch is a linear
   line of publish commits on top of old master history; each publish's parent is the previous published state.
3. A session runs `.claude/pipeline-handoff.md` "merging": `git merge origin/ruffle-test-results` into master, then
   `scripts/corpus_status_diff.py <pre_merge_sha> WORKTREE --per-suite`.

So every merged run lands on master as one merge commit carrying ~84–270 changed files.

## 2. Measurements (2026-12-02, master `931564577`, branch tip `1137b0d5b`)

**Tracked now under `ruffle-tests/tests/swfs/**/_results/`: 332 files, 15.7 MB** (10% of master's 162.7 MB tree).
`ruffle-tests/results/*.md` (the cross-suite tables, comparison, README): 6 files, 106 KB.

| File kind (20 suites unless noted) | Total bytes | Changes every publish of its mode? | Visitor value |
|---|---:|---|---|
| `results_graphics.json` | 2.34 MB | yes (durations, sha, timestamps) | none directly (tools) |
| `results_graphics_previous.json` | 2.32 MB | yes | none (CI intermediate) |
| `results_graphics_filtered.json` | 2.22 MB | yes | none |
| `results.json` (no-graphics) | 2.11 MB | weekly | none directly |
| `results_filtered.json` | 2.00 MB | weekly | none |
| `results_previous.json` | 1.80 MB | weekly | none |
| `image_results_graphics.json` (12) | 0.58 MB | `images=true` runs | none directly (Pages dashboard) |
| `ruffle_state.json` (18) | 0.44 MB | when upstream flags move | none directly (comparison input) |
| `results{,_graphics}{,_filtered}.md` (80) | 1.73 MB | **yes, every row** (per-test duration column) | some: per-test table with notes |
| `*_diff.{json,md}`, `*_regressions.md` (100) | 0.11 MB | yes | low (last run only) |
| `results_flash{,_previous}.json` (1+1) | 0.03 MB | yes | none |
| `ruffle-tests/results/*.md` (6, not per-suite) | 0.11 MB | yes | **high**: the headline tables, linked from README |

**Per publish** (last 8 merges): 84–268 files, ~44k–123k changed lines, **5.7–13.5 MB of new raw blobs**; packed,
≈0.36 MB per publish (November: 31.9 MB over 89 publishes).

**History on master** (local blob:none clone; delta-compressed on-disk sizes):

| Month | Publishes on the branch | Results blobs, packed |
|---|---:|---:|
| 2026-05 | 288 | 20.6 MB |
| 2026-06 | 188 | 14.0 MB |
| 2026-07 | 293 | 51.7 MB |
| 2026-08 | 24 | 8.6 MB |
| 2026-09 | 71 | 21.9 MB |
| 2026-10 | 14 | 4.8 MB |
| 2026-11 | 89 | 31.9 MB |

All results blobs ever: 87,052 objects, 3.4 GB raw, **≈176 MB packed = ≈58% of the 302 MB of objects in this clone**
(an upper-bound share: the clone lacks 619 promisor blobs, none under `_results`). Master's first-parent history holds
1,170 results merges out of 5,645 first-parent commits.

**What a visitor gets from master:** the cross-suite tables in `ruffle-tests/results/` (the README links
`RUFFLE_RESULTS_GRAPHICS.md`) and, one click further, the per-suite `results_graphics.md` tables. Nothing else in
`_results/` is read by a person; the JSON is tool input and CI baseline.

## 3. Inventory: every reader and writer

"Where from" is where the file is read **today**. "If master lacks them" assumes the per-suite files are untracked on
master and the branch keeps them unchanged.

### Writers

| Writer | Writes | Where | If master lacks them |
|---|---|---|---|
| `ruffle-tests.yml` combine step | `<suite>/_results/{STEM}.json`, `image_suites.txt` | CI master checkout | fine; files are untracked there (see the checkout trap in §5) |
| `ruffle-tests.yml` "Fetch previous results" | `{STEM}_previous.json` via `git show origin/ruffle-test-results:…` | branch | **no change**: already reads the branch |
| `ruffle-tests.yml` "Verify Flash-spec" | `avm1/_results/results_flash.json` | CI master checkout | fine (backed up by publish) |
| `scripts/build_image_report.py` | `image_results_graphics.json` | CI master checkout (`images=true`) | fine |
| `scripts/ci/snapshot_ruffle_state.py` | `ruffle_state.json` | straight into publish backup | fine |
| `scripts/ci/publish_results.sh` | everything derived + commit + `push -f` | branch checkout | needs one guard (§5, trap 1) |
| `filter_results.py`, `diff_ruffle_results.py`, `generate_ruffle_results_markdown.py --scan`, `generate_results_index.py`, `generate_ruffle_comparison.py` | derived files, tables | branch checkout (CI) | fine; links in the tables need retargeting (below) |
| `verify_output.py` | `results.json` / `results_graphics.json` only without `--test`, or `--json` | local tree | fine; with `--test` it writes nothing (since the "dirty tree" fix) |
| Session merge (`pipeline-handoff.md` "merging") | all of the above onto master | master | **replaced** (the whole point) |

### Readers

| Reader | Reads | From | If master lacks them |
|---|---|---|---|
| CI step summary, image report, publish backup | this run's `{STEM}.json` | CI checkout (fresh) | fine |
| CI `setup-tests` artifact | carries master's stale `_results/` | CI checkout | goes away (improvement; the "Fetch previous" ordering comment becomes moot) |
| CI upstream-report drift | `ruffle-tests/upstream-reports/` | master | unaffected (not `_results`) |
| `scripts/corpus_status_diff.py <old> <new>` | `{stem}.json` per suite | any git ref; `WORKTREE` = `ls-tree HEAD` for the path list + disk | refs: works on branch commits unchanged. **`WORKTREE` silently finds 0 suites** (path list comes from `ls-tree HEAD`) — must change |
| `scripts/image_status_diff.py` | `image_results_graphics.json` | ref / `WORKTREE` / dir | same `WORKTREE` trap |
| `tools/coord/status_moves.py`, `status_moves_ng.py`, `allrows.py` | `results_graphics.json` / `results.json` | git refs (`ls-tree` + `show`) | work unchanged when given branch refs; given master refs after the cut they print nothing (silent) |
| `tools/coord/land_branch.sh` | fan-out branch files | refs | unaffected (fan-out workers already drop `_results` edits) |
| `SWFRecompDocs/scripts/check_readme_figures.py` | `ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md` | master | unaffected **if** the tables stay on master |
| `deploy-pages.yml`, `deploy-pages-build.yml` → `generate_image_dashboard.py` | `image_results_graphics.json` | **master checkout** | **dashboard empties / errors** (`::error::no image_results_…`) — must fetch from the branch like it already fetches `ruffle-image-results` |
| `scripts/image_triage.py`, `image_baseline_report.py` | `image_results_graphics.json` | local tree (`rglob`) | need the branch files materialised |
| `scripts/generate_failing_by_feature.py`, `list_undocumented_failing_tests.py` | per-suite `results*.json` | local tree, fixed paths | same |
| Generated tables `RUFFLE_RESULTS*.md` (80 links), `RUFFLE_COMPARISON.md` (14) | link `../tests/swfs/<suite>/_results/results*.md` | relative | **links break on master** — generators must emit branch URLs |
| `docs/index.html` | links `ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md` on master | master | unaffected if tables stay |
| Docs naming `_results/` as on master: `CLAUDE.md` (Two Test Systems), `.claude/pipeline-handoff.md` (merging + analyzing), `GETTING_STARTED.md` §5, `ARCHITECTURE.md` §4, `ruffle-tests/README.md`, `SESSION_START_GUIDE.md` (results table, pipeline steps), `graphics-fanout-playbook.md` (merge then read image stems), `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md` ("merge after every run; `allrows.py`") | prose | — | rewrite |
| Memories that say "merge, then diff `<pre_merge_sha> WORKTREE`" or "read the JSON on master": `corpus-status-diff-tool`, `ci-baseline-commit-must-postdate-its-run`, `ci-baseline-is-results-graphics-not-results`, `ci-baseline-must-be-read-fresh` (already says read the branch), `transition-diff-hides-new-crashes`, `results-json-truncates-outputs` (path), `graphics-image-ci-pipeline`, `ci-results-branch-checkout-clobbers-unbacked-stems` (publish internals, still true) | — | — | update the recipe lines |

Not affected: `ruffle-image-results` (already never merged), `publish_gate.py` (decides *whether* to publish, not where),
`single_test` runs (never publish), the weekly canary (reuses `ruffle-tests.yml`).

## 4. Options

### A. Results live only on `ruffle-test-results`; master keeps `ruffle-tests/results/*.md`

- **Migration commit (one):** `git rm -r --cached` every `ruffle-tests/tests/swfs/**/_results/` path; in `.gitignore`
  drop the 20 `!…/_results/` negations and add `ruffle-tests/tests/swfs/**/_results/`. Files stay on disk in that
  worktree; other clones lose them on `git pull` (so the fetch helper must land in the same commit).
- **Session pipeline:** "merging" stops merging. It becomes: fetch the branch; find this run's publish commit
  (`git log origin/ruffle-test-results --grep "runs/<run_id>" -1`); **baseline = that commit's parent**;
  `corpus_status_diff.py <publish>^ <publish> --per-suite`; then copy the tables to master
  (`git checkout <publish> -- ruffle-tests/results/`, review, commit "Update results tables from run <id>"); then
  `check_readme_figures.py`. Baseline-by-parent removes the `ci-baseline-commit-must-postdate-its-run` trap outright:
  the parent is by construction the state the run diffed against.
- **Tools:** `corpus_status_diff.py` / `image_status_diff.py` gain `--run <id>` (resolves both refs) and their
  `WORKTREE` mode globs the disk instead of `ls-tree HEAD` (or refuses when it finds 0 suites). `status_moves*.py` /
  `allrows.py` refuse 0 files. New `scripts/fetch_results.sh [ref]`: `git archive <ref>` of the `_results` paths into
  the (ignored) worktree, writing `_results/.from_ref` so a session can see staleness — for `image_triage.py`,
  `image_baseline_report.py`, `generate_failing_by_feature.py`, `list_undocumented_failing_tests.py`.
- **CI:** `publish_results.sh` deletes the work tree's `_results/*` after its backup (trap 1 below); the table
  generators emit `https://github.com/<repo>/blob/ruffle-test-results/…` links (repo from `GITHUB_REPOSITORY`);
  both Pages workflows fetch `image_results_graphics.json` from the branch (`git fetch --depth=1` + `git archive`,
  best-effort like the images branch). Nothing else in `ruffle-tests.yml` changes: "Fetch previous results" already
  reads the branch.
- **Master churn after:** one small commit per graded run (5–6 table files, ~100 KB raw, a few KB packed) instead of
  a ~6 MB merge. The README check keeps working.
- **Clone size:** master's tree loses 15.7 MB; master's *history* stops growing from results. A default
  `git clone` still fetches the branch, so total clone growth continues at ~0.36 MB packed per publish until option C.
- **Cost:** 1 implementation session; 2 CI runs to prove (§6) + 1 Pages `dry_run`.

### B. A + a compact per-test status ledger on master

As A, plus `publish_results.sh` writes `ruffle-tests/results/status_graphics.tsv` (and `status.tsv`):
`suite<TAB>test<TAB>status`, sorted, no durations or SHAs (~5,100 rows, ~350 KB). A publish changes only rows whose
status moved (typically 0–40 lines), so `git log -p` on master becomes a readable per-test history, a visitor can
grep a test's status, and `status_moves.py` works on master refs again. The ledger is **not** a baseline:
`corpus_status_diff.py` keeps reading the JSON on the branch (it needs `metadata.incomplete`, totals and the
nested-suite rules). Extra cost: one generator + the copy step carries one more file; ~0.3 session.

### C. A separate results repository

Publish to `SWFRecomp-CC-results` (a new repo) instead of a branch. Stops clone growth of the main repo entirely.
Needs a cross-repo push credential (deploy key or fine-grained token as a secret), a second remote in every tool
and the Pages workflows, and the "Fetch previous results" step moves to that repo. Baselines keep the parent-commit
rule. Cost: ~2 sessions, a secret to manage, 2–3 CI runs. A can migrate to C later by pushing the branch to the new
repo, so C does not need deciding now.

### D. Status quo, cut the noise only

Keep merging, but: `.gitattributes` `ruffle-tests/tests/swfs/**/_results/** linguist-generated=true` (GitHub collapses
them in diffs and drops them from language stats), and drop the per-test duration column from the per-suite markdown
(it is why every `.md` row churns). Optionally `git merge --squash` so master shows one ordinary commit per run instead
of a merge with the bot's history behind it. Cost: tiny, no CI risk. Does **not** answer the review: the megabytes
still land on master every run, and squash-merging breaks the merge-base the publish/merge cycle relies on (every
later merge re-conflicts), so only the attribute and the column drop are safe.

## 5. Failure modes the ★★ memories warn about, per option

1. **Branch-checkout clobbers** (`ci-results-branch-checkout-clobbers-unbacked-stems`). Unchanged in A/B/C: the
   backup → switch → restore sequence stays. New trap in A: the combined JSON in the master checkout becomes
   *untracked*, so `git reset --hard HEAD` no longer restores it and `git checkout -B ruffle-test-results` either
   aborts ("untracked working tree files would be overwritten"; the reason the script already deletes
   `*_previous.json`) or, once `.gitignore` covers them, overwrites them silently. Both are survivable only because
   the backup ran first; the fix is to delete `ruffle-tests/tests/swfs/**/_results/*` explicitly right after the
   backup, like the `_previous`/`_current` deletes. Replay the sequence on a scratch clone before landing (the method
   that memory gives).
2. **Stale baselines** (`ci-baseline-must-be-read-fresh`, `-postdate-its-run`, `-is-results-graphics`). A/B/C improve
   this: the baseline is a named commit's parent on the branch, never a master SHA that may predate an unmerged run.
   New risk: a materialised local copy (`fetch_results.sh`) goes stale — hence the `.from_ref` stamp.
3. **Silent empty diffs.** New in A/B/C: every ref-walking tool given a *master* ref after the cut finds 0 result
   files and prints an empty, green-looking diff. Every such tool must exit non-zero on 0 files. Old master refs
   (before the cut) keep working, which is useful for history.
4. **Accidental merge of the branch into master** (an old brief or habit). With the files deleted on master and
   modified on the branch since the last merge-base, it conflicts loudly (modify/delete on ~84 files) rather than
   re-adding them silently. The handoff doc and the coordinator template must lose the merge step in the same commit.
5. **Publish gate / single-test clobbers** (`emission-mode-residuals`, `ci-single-test-run-clobbers-results`,
   `ci-verify-run-results-clobber`). Untouched: they decide whether a run pushes to the branch, which is the same
   branch.
6. **Concurrent publishes.** Two runs publishing close together: the later `push -f` drops the earlier publish from
   the branch (pre-existing). With baseline-by-parent each run's diff is still correct, but the dropped run's numbers
   exist only in its artifact. Unchanged by any option; note it in the handoff doc.
7. **Shared tree** (`shared-index-commit-sweeps-peer-hunks`). The table-copy commit in A stages exact paths via
   `git checkout <ref> -- ruffle-tests/results/`, which writes the index; verify `git diff --cached --name-only` is
   only those files before committing, as for any commit here.
8. **Transition-only diffs / truncated outputs** (`transition-diff-hides-new-crashes`, `results-json-truncates-outputs`).
   Unchanged: the histogram diff still reads full JSON; only where it reads from moves.

## 6. How to prove A (or B)

1. Land the tool changes first (they work on both layouts) with `corpus_status_diff.py --run`. Equivalence check, no
   CI: for the last merged run, the old recipe (`<pre_merge_sha> <merge>`) and the new one (`<publish>^ <publish>`)
   must print identical histograms, gains and regressions.
2. Replay `publish_results.sh` on a scratch clone with an untracked, ignored `_results/` tree (trap 1).
3. Migration commit + handoff/doc/memory edits; then **CI run 1**: `mode=graphics`, `categories=all`. Pass: the branch
   gets a normal publish commit whose parent is the previous tip; `git ls-files '*/_results/*'` on master prints
   nothing; the tables' links resolve on GitHub; `corpus_status_diff.py --run <id>` prints the usual report.
4. **CI run 2**: `mode=no-graphics`, `categories=full` (the weekly shape, including from_avmplus and misc). Pass:
   `results_previous.json` chain intact, no drift in the graphics stems it does not touch.
5. `gh workflow run deploy-pages.yml -f dry_run=true`: the dashboard step finds the branch's image JSON. Then a real
   deploy, and check the Deploy step ran (`pages-dry-run-is-not-a-deploy`).

## 7. Recommendation: A

A is the smallest change that answers the review: master's tree and history stop carrying 15.7 MB of per-run JSON and
~6 MB of churn per run, and the visitor keeps exactly what they read today (the tables, linked from the README; the
per-suite tables one click away on the branch). The CI publish path barely changes, because CI already treats the
branch as the source of truth ("Fetch previous results" never reads master). And it fixes a standing trap instead of
adding one: baseline = the publish commit's parent replaces the `pre_merge_sha` rule that two ★★ memories exist to
police. B is a cheap add-on worth taking if the maintainer wants per-test history visible on master; C can follow A
later if clone size, not master's history, becomes the complaint; D does not meet the review.

Rough total for A: one implementation session (tools first, then the migration commit with docs and memories), two
CI runs, one Pages dry run plus a deploy.

## 8. Open questions for the maintainer

1. **A, B (A + status ledger), C, or D?** Recommended: A; B if per-test history on master is wanted.
2. **Who updates the tables on master** under A/B? Recommended: the session, as a plain commit after reading the run
   (as today's merge step). Alternative: CI pushes a table-only commit to master itself — no session step, but a bot
   pushing to a branch every session also pushes to, so more rejected pushes and rebases.
3. **Per-suite `results_graphics.md` on master too?** Recommended: no. Every row carries a per-test duration, so each
   file rewrites completely each run (1.7 MB of markdown); linking it on the branch keeps it one click away. If yes,
   drop the duration column first (option D's change) so it only moves when statuses move.
4. **Clone size:** is master's history the goal (A), or should the default clone stop growing too (C, or document
   `git clone --single-branch` in `GETTING_STARTED.md`)?
5. **`results_previous.json` / `*_diff.*` on the branch:** with baseline-by-parent they are redundant (the parent has
   the previous JSON). Drop them from publishes (4.1 MB of `*_previous.json` alone; a simpler publish) as part of A, or leave them?
