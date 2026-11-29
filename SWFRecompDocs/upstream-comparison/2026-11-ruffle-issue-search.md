# Ruffle issue search for our upstream reports (2026-11-29)

**Question.** `ruffle-tests/upstream-reports/README.md` triages four reports as **strong, file these first**. Before
the maintainer files them, which are already known upstream?

**Ruffle state checked:** `ruffle-rs/ruffle` `origin/master` at `ebaaae867` (2026-11-29). All 292 PRs open on that
date were also scanned file by file for the test directories below.

**What was checked, and what was not.** An AI session ran this search; no person reviewed it. It used read-only
`gh search issues` / `gh search prs` (`--repo ruffle-rs/ruffle`), `gh pr view` / `gh issue view`, `gh api` GETs, and
`git fetch` of the local Ruffle clone. Nothing was posted. GitHub search is keyword-based, so "none found" means none
of the listed phrasings hit, not that no discussion exists (Discord was not searched). The local clone is shallow
(its history starts 2026-07-16), so test-directory history came from the GitHub commits API instead.

**Goldens unchanged upstream.** Every upstream file the reports pin by sha256 (the 4 strong rows and 34 of the 36
host-dependent rows; `bom` and `loader_load` pin none) is byte-identical at `ebaaae867`. Ruffle has not changed any
of these goldens or `test.toml`s on master since our reports were generated. One open PR (#25344, below) would change
one of them.

## Verdicts for the four strong reports

| test | verdict | file it? |
|---|---|---|
| `avm1/goto_rewind_movieclip_replace` | **Already reported, matches our finding exactly; fix open.** [PR #25344](https://github.com/ruffle-rs/ruffle/pull/25344) (open) | **No** |
| `avm1/movieclip_hittest_shapeflag` | **Nothing found** for this test. A possibly related open issue: [#3244](https://github.com/ruffle-rs/ruffle/issues/3244) | **Yes**, the one strong report still worth filing |
| `avm2/loader_applicationDomain` | **Related discussion only.** Ruffle stubs `URLRequest.digest` deliberately ([PR #8069](https://github.com/ruffle-rs/ruffle/pull/8069)) and serves SWZs for real content ([PR #22168](https://github.com/ruffle-rs/ruffle/pull/22168)) | Optional; low priority; frame it as a golden-provenance note |
| `avm2/swz` | Same as `loader_applicationDomain` | File it with that one, or not at all |

> **Superseded 2026-11-29 for `loader_applicationDomain` and `avm2/swz`: drop, nothing to file.** FP32's #2046 came from the
> `.swz`'s Adobe certificate, which expired on 2026-02-25. Inside its validity FP32 prints Ruffle's goldens byte for byte, so
> the goldens are Flash and both `flash_fixes` entries are retired. See [`2026-11-swz-signature.md`](2026-11-swz-signature.md).
> The text below is kept as it was written.

### `avm1/goto_rewind_movieclip_replace`: already reported, fix open

- **History:** the test was added in [PR #24699](https://github.com/ruffle-rs/ruffle/pull/24699) (merged 2026-09-19,
  `1bc8bbf78`) as `known_failure`, split out of a fix attempt,
  [PR #24595](https://github.com/ruffle-rs/ruffle/pull/24595) (closed unmerged), for
  [issue #23340](https://github.com/ruffle-rs/ruffle/issues/23340) (open; Club Penguin PSA Mission 11 regression,
  probably from [PR #21336](https://github.com/ruffle-rs/ruffle/pull/21336)). #24595 says the SWF was "created in FFDec
  with the help of Gemini". Neither PR says the golden was recorded in Flash Player.
- **Open fix: [PR #25344](https://github.com/ruffle-rs/ruffle/pull/25344)** ("avm1: Let rewound placements replace
  objects at script depths", opened 2026-11-25, still open). Its first commit replaces this test's `output.txt` with a
  Flash recording that drops the final `Child A frame 1` line. It also removes `output.ruffle.txt` and
  `known_failure`. The PR says the old golden "doesn't match any Flash Player version from 7 to 32", and in a review
  thread the author lists the 12 versions they tried, from 7.0.19 to 32 on Linux and Windows. A Ruffle maintainer
  replied there: "Seems like the test output was incorrect, yeah". The PR also adds two Flash-recorded tests,
  `goto_rewind_low_depth` and `goto_rewind_high_depth`.
- **Match:** exact. Our FP32 capture is the same 7 lines (our report: FP32 == `output.ruffle.txt`). Once #25344
  merges, the `flash_fixes` entry becomes redundant (see "Follow-ups").

Searches (issues and PRs each, all zero hits unless noted): `goto_rewind_movieclip_replace`, `rewind MovieClip replace`,
`rewind depth replaced MovieClip`, `gotoAndStop rewind re-instantiate`, `rewind frame 1 child clip`, `AVM1 rewind`,
`rewind depth 16384`; then PRs by the test's author; `23340` → #25344, #24595; `survives_rewind` → #24595, #21336,
#5431; `is_candidate_for_removal` and `rewind high depth` → #24595, #25344.

### `avm1/movieclip_hittest_shapeflag`: nothing found for this test

- **History:** the disputed lines are in the `// donut, root transformed` section. They have been in the golden since
  the test was first added in [PR #1079](https://github.com/ruffle-rs/ruffle/pull/1079) ("Implement shape hit
  testing", 2020-08, `2da3c0d31`), with only a path prefix change since (`clip.` → `_level0.clip.`,
  [PR #3353](https://github.com/ruffle-rs/ruffle/pull/3353)). Later PRs (#1175, #3035, #5573, #5975, #7684, #10330,
  #14089) appended or edited other sections, not these lines. Nothing in the history says the golden came from Flash
  Player. `test.toml` is `num_ticks = 13`, not `known_failure`.
- **Possibly related:** [#3244](https://github.com/ruffle-rs/ruffle/issues/3244) (open, 2021): "In Flash Player,
  `hitTest` with `shapeFlag` set to `true` returns `true` only when a hit occurs in both the current frame and the
  previous frame." The strings in the SWF show that the section sets `_root._xscale` and then calls `doHitTest` in the
  same script, so the last-two-frames behaviour could explain why FP32 returns false for three ring points. That is a
  **hypothesis we have not verified**; the exact `_xscale` value and the frame layout were not decoded. If it holds,
  the report is a concrete, deterministic case of #3244 and could go there as a comment rather than a new issue.
- **Not evidence:** draft [PR #9302](https://github.com/ruffle-rs/ruffle/pull/9302) (2023, a harness for comparing
  tests with a real `flashplayer`) adds `fpcompare = false` to this test's `test.toml`. It does the same in 110 of its
  130 changed files, because the harness was enabled for only one test, so this says nothing about this test.
- **Match:** none.

Searches (issues and PRs each): `hitTest shapeFlag` → issues #3244, #11069 (a game, closed), #177 (closed); PRs
#14089, #8933, #3353, #178. `movieclip_hittest_shapeflag` → PRs #14089, #8933, #3353 (all already in the test's
history or about AVM2). Zero hits: `hitTest shapeflag transformed`, `hitTest shape flag wrong`,
`hitTest true scaled root`, `hitTestPoint shapeFlag`, `hitTest donut`, `hitTest rotated`, `hitTest previous frame`
(issues), `hitTest _root transformed` (issues).

### `avm2/loader_applicationDomain` and `avm2/swz`: related discussion only

> **Superseded 2026-11-29: drop (nothing to file).** The "expired or revoked Adobe signing certificate" possibility below
> is the answer ([`2026-11-swz-signature.md`](2026-11-swz-signature.md)).

- **History:** `swz` was added in [PR #8069](https://github.com/ruffle-rs/ruffle/pull/8069) ("avm2: Add support for
  SWZ files", 2022-09). `loader_applicationDomain` was added in [PR #8910](https://github.com/ruffle-rs/ruffle/pull/8910)
  (2022-12) and extended in [PR #9784](https://github.com/ruffle-rs/ruffle/pull/9784); its `test.toml` changed in
  [PR #14671](https://github.com/ruffle-rs/ruffle/pull/14671). Both load `framework_4.5.0.20967.swz` with
  `URLRequest.digest` set.
- **The digest stub is a known design choice.** On #8069 a reviewer asked "Shouldn't this verify the digest in some
  form?" The author answered that the digest field is stubbed, that it is "just for caching purposes", and that Ruffle
  does no caching. Since then Ruffle has gone further in the same direction:
  [PR #22168](https://github.com/ruffle-rs/ruffle/pull/22168) (merged) redirects `fpdownload.adobe.com` SWZ requests to
  Ruffle's own CDN so Flex content works. [#8006](https://github.com/ruffle-rs/ruffle/issues/8006) (closed) was the
  original Flex-SWZ request, and Paladog ([#18423](https://github.com/ruffle-rs/ruffle/issues/18423), open) is current
  content that loads an SWZ.
- **Why this lowers the priority.** FP32 refusing with Error #2046 is real; Linux and Windows agree. But real Flex
  content depends on Ruffle loading these files, so "Ruffle should refuse" is unlikely to be accepted. We also don't
  know *why* FP32 rejects the signature. Possibilities include an expired or revoked Adobe signing certificate, the
  digest value, or projector/local-file mode. This has not been checked. If the reason is that the certificate has
  aged out, Flash in its own era may have loaded the file, and the golden may have been right then. Only an FP32 run
  with the clock set back would separate these (local only; the projectors stay on this machine).
- **Match:** none. No issue or PR mentions Error #2046 or signature verification.

Searches (issues and PRs each unless noted): `swz` → issues #18423, #11789, #8006, #8056 and other content reports;
PRs #22168, #17393, #9788, #8069. `digest` → issue #4623 (unrelated); PRs: dependency bumps, plus #8069. Zero hits:
`URLRequest.digest`, `"Error #2046"`, `signed RSL` (issues), `RSL` (PRs), `"valid signature"` (issues),
`loader_applicationDomain`, `securityError swz` (issues), `Flex framework RSL` (issues), `swz signature` (issues),
`Flex RSL digest` (issues). `2046 signature` (issues) only hit issue number #2046, which is unrelated.

## Host-dependent or trivial reports (36): quick table

Method: test-name search in issues and PRs, plus the open-PR file scan. "kf" = `known_failure = true` in upstream
`test.toml` at `ebaaae867`. A PR listed here is one that touches the test, not one that addresses our finding, unless
the row says so.

| test(s) | kf | upstream match |
|---|---|---|
| `avm1/global_instance_decls` | yes | none found. Added in [#22672](https://github.com/ruffle-rs/ruffle/pull/22672); open PRs #25276, #25294, #25351, #25352 touch only its `output.ruffle.txt` |
| `avm1/mcl_loadclip`, `mcl_mislabeled_target`, `mcl_target_{gif87a,gif89a,jpg,png}`, `mcl_unloadclip` (7) | no | none found (`mcl_loadclip`'s name hits only [#5999](https://github.com/ruffle-rs/ruffle/pull/5999), the PR that set up MCL event arguments) |
| `avm1/watch_recursion_swf6`, `watch_recursion_double_swf6` | yes | none found |
| `avm2/dependent_strings` | no | none found (the golden prints a Ruffle-only debug hook on purpose; not a bug to file) |
| `avm2/slot_holes_fail`, `slot_id_exceeds_trait_count` | yes | none found (an empty golden for uncaught errors is a Ruffle convention) |
| `avm2/swf_9_goto_in_construct_frame` | yes | related: [#25261](https://github.com/ruffle-rs/ruffle/pull/25261) (closed unmerged 2026-11-24) touched only `output.ruffle.txt` |
| `avm2/try_catch_typed` | no | none found (debug-player `[file:line]` suffixes) |
| `from_avmplus/ecma3/Date/e15_9_5_*` (16) | yes | none found. Ported in [#21089](https://github.com/ruffle-rs/ruffle/pull/21089). **Ruffle's harness has no time-zone option** (`mock_timezone` is our key), so the suggested `test.toml` fix doesn't apply upstream as written |
| `from_gnash/misc-ming.all/path_format_test`, `place_object_test`, `place_object_test2` | yes | none found. Imported in [#21997](https://github.com/ruffle-rs/ruffle/pull/21997); open #22961 touches only `place_object_test`'s image |
| `from_shumway/timeline/nav/clipDepth` | yes | **already tracked:** its `test.toml` cites [#12142](https://github.com/ruffle-rs/ruffle/issues/12142) (open, "Test failure: shumway's timeline/nav/clip_depth"). Last reworked in [#21561](https://github.com/ruffle-rs/ruffle/pull/21561) |
| `avm2/bom`, `avm2/loader_load` (nondeterministic) | no | none found for the for-in order. Open #23754, #23769, #23771 change `loader_load/output.txt` (request headers), not the order |

Searches: each test's bare name as an issue search and as a PR search (the 16 Date names each hit only #21089; the
gnash names only #21997 and #25121/#22961; others as listed). `bom` and `loader_load` were covered only by the open-PR
file scan, not by a name search (both names are too generic to search).

## What to file

1. **Don't file `goto_rewind_movieclip_replace`.** [PR #25344](https://github.com/ruffle-rs/ruffle/pull/25344) already
   has exactly our finding, with more Flash versions than we tried. If anything, a 👍 or a short "independently
   reproduced in FP32 Linux and Windows" on that PR would be the most our capture adds. Whether to post anything is
   the maintainer's call, in person.
2. **File `movieclip_hittest_shapeflag`.** It is the one strong report with no upstream trace. Mention
   [#3244](https://github.com/ruffle-rs/ruffle/issues/3244) as a possible mechanism (unverified), or post it as a
   comment there if the maintainer prefers.
3. ~~**Hold `loader_applicationDomain` + `swz`.**~~ **Superseded 2026-11-29: drop, nothing to file** (the goldens are FP32
   inside the certificate's validity; [`2026-11-swz-signature.md`](2026-11-swz-signature.md)). Original text: Ruffle's SWZ loading is a deliberate compatibility choice (#8069,
   #22168). Filed as a bug, these would probably be closed as intended behaviour. If they are filed at all, file them
   as "these two goldens are not FP32 output; FP32 refuses with #2046", without asking Ruffle to change behaviour,
   and ideally after finding out why FP32 rejects the signature.
4. **The 36 host-dependent rows:** nothing to file. `clipDepth` is already tracked as #12142. The 16 Date rows propose
   a `test.toml` key Ruffle does not have.

## Follow-ups

**Done 2026-11-29 (the first two, approved by the maintainer):** `generate_upstream_reports.py` now has an
`UPSTREAM` status map and the tiers strong / known upstream / Ruffle design choice / host-dependent / image; the
regenerated index lists only `movieclip_hittest_shapeflag` under "file these first". The third item is still open.


- **Generator field.** `scripts/generate_upstream_reports.py` could add an `upstream:` annotation to the STRONG/WEAK
  triage (for example `known upstream: PR #25344 (open)`, `tracked: #12142`, `design choice: #8069`), read from a small
  hand-kept map. Then the README's "file these first" list would leave out reports that already have an upstream
  home. This would change the generated reports, so the drift check would need a regeneration in the same commit.
- **Re-triage.** Move `goto_rewind_movieclip_replace` out of "strong" (known upstream) and `loader_applicationDomain`
  / `swz` to a "design choice" tier. That leaves one strong report.
- **When #25344 merges:** the `flash_fixes` entry for `goto_rewind_movieclip_replace` becomes redundant (the upstream
  golden will equal it) and can be dropped on the next mirror refresh. I have not checked whether
  `apply_flash_fixes.py --check` or the weekly drift check would flag a fix that equals the upstream golden.
