# Variant grading (slice V1): every per-version subtest variant is a row

**Status:** DONE 2026-11-28. Harness `e67d069f4`, comparison-generator fix in the closeout commit. Proving run
`46227243519` (graphics, `categories=full`), merged. Step 2 (honouring the player version in the runtime) was DEFERRED (not a priority; it may still be added) by
the maintainer on 2026-11-28 (`NO_GO_REGISTER.md` §1c, with its reopen criterion); this doc's last section was its input.

## Problem

For a test with two or more `[subtests]`, `verify_output.py` graded only the trace of the highest
`player_options.version` variant (`resolve_expected_filename`, "canonical-variant mode"). Ruffle runs every subtest,
and its test-level `known_failure` covers all of them, so our per-test verdict and Ruffle's flag were not the same
measurement. The repo-cleanup D4 closeout flagged those rows "graded on one variant of N" in `RUFFLE_COMPARISON.md`.

## Design

- **Which sets.** 85 upstream tests have two or more subtests. 66 of them (all in from_gnash, 208 variants) differ only
  by `player_options.version`. 4 differ by `allow_networking` and were already graded per variant (s27). The other 15
  (device-font renderer, platform `filter`, shared-object initialize/reload, renderer quality) are not version sets
  and still grade one variant. They keep the comparison's "graded on one variant of N" flag. (D4's "12 grade
  `output.txt`" are all in those 15; no version set ships an `output.txt`.)
- **Rows.** `graded_variants()` in `verify_output.py` generalizes the allow_networking mechanism. A version set
  qualifies when every subtest has an `output_path` and an integer `player_options.version`, and no other
  `player_options` key. Every variant except the canonical one is its own row, `<test>__<variant>`, graded against its
  own `output_path`. That adds 142 rows. Variants that share a golden (gnash `output.fp9-14.txt`) are still separate
  rows, because Ruffle runs them separately.
- **The bare `<test>` row stays, as an alias of the canonical variant** (the highest version; ties keep the first).
  Why: every existing results key, ignore entry, `flash_fixes` entry, FP32-provenance row and history diff keeps its
  meaning. The denominator change shows up as 142 *added* rows, not as 66 removed rows plus 208 added ones, and
  `corpus_status_diff.py` showed 0 moves on the 4,931 old rows.
- **Build.** Each row gets `-DPLAYER_VERSION=<n>` for the variant it grades, including the bare row, through
  `variant_defines()`. The runtime ignores `PLAYER_VERSION`. Version sets carry no other `player_options`, so
  nothing else merges. allow_networking rows still get `-DALLOW_NETWORKING`. The wasm build gets only
  `PLAYER_VERSION`, as before.
- **Known failures.** A subtest's own `known_failure` governs its row: `_test_is_known_failure` matches by the graded
  `output_path`. Example: swfmill `trace-as2/arguments__fp10` is KF on fp10 only, and goes `ruffle_matched` against
  `output.fp10.ruffle.txt`. In the comparison, Ruffle's test-level KF applies to every variant row.
- **Images.** GradientFillTest is the only version set with image comparisons. Each row grades its own subtest's
  `<subtest>__<cmp>`; the others stay recorded as ungraded.
- **Ignore lists.** `filter_results.IgnoreSet`: an entry naming a bare test covers its `<test>__<variant>` rows, and an
  entry naming a variant covers only that row. `generate_failing_by_feature.py` uses the same set. argstest-v6/v7/v8
  (16 variant rows) and matrix_accuracy_test1 (1; until s31, when its bare row passed and left the ignore list) are filtered through their existing bare entries.
- **flash_fixes.** A trace fix on the bare test applies to a variant row when its file is that variant's golden, or
  `test.toml`. No current fix touches a version set. `apply_flash_fixes.py --check` passes, and the upstream
  reports are keyed on tests and files, not rows, so they are unaffected.
- **Comparison.** `generate_ruffle_comparison.py` adds a "per-variant rows" summary line. Its single-variant figure now
  excludes variant rows, their bare rows and the 15 one-variant rows.

## Cost and the default

The ruling: grade all variants, and if that adds more than about 10% wall clock on a `categories=full` run, put it
behind an off-by-default input.

| Run | Commit | Shard-minutes | Longest shard | Wall |
|---|---|---:|---:|---:|
| 46189388259 (baseline, full) | c0386d0b3 | 822 | 38.4 | 45.4 min |
| 46193817906 (baseline, full) | 0ffde6a2e | 864 | 41.1 | 50.1 min |
| **46227243519 (variants)** | e67d069f4 | **876** | **37.5** | 63.0 min (includes queue wait) |

The precise figure is the summed per-row `duration` from the published JSONs: the 142 variant rows take 12.2 of
843 row-minutes, **+1.4%**. The two baselines differ from each other by about 5%, so that noise swamps the cost.
**Decision: variants are graded always, with no input.** The weekly no-graphics canary grades them too: discovery
is mode-independent, so its row list is the same and needs no extra wiring.

## Totals (graphics, after the proving run)

| | Before | After |
|---|---:|---:|
| Rows (upstream + regression) | 4,931 (4,584 + 347) | **5,073** (4,726 + 347) |
| Pass | 4,767 | 4,773 |
| Effective (pass + rm) | 4,897 | 4,973 |
| Filtered rows | 4,880 | 5,005 |
| Summed row time | 13h43m | 13h55m |

Status changes on pre-existing rows: **none** (intersection of 4,931 rows: 0 gains, 0 regressions, 0 other moves).

The 142 variant rows: 6 pass, 70 `ruffle_matched`, 66 `output_mismatch`.

| Suite | pass | rm | fail |
|---|---:|---:|---:|
| from_gnash/actionscript.all | 4 | 65 | 59 |
| from_gnash/misc-ming.all | 2 | 3 | 4 |
| from_gnash/misc-swfc.all | 0 | 1 | 2 |
| from_gnash/misc-swfmill.all | 0 | 1 | 1 |

In the comparison, the 150 variant rows (142 version + 8 allow_networking) split as: 14 pass, 5 "we pass, Ruffle
KF", 70 rm, 65 both fail, and 1 where Ruffle passes and we fail (`registers__fp10`).

## Failing lower-version variants, by cause (input to step 2)

"Golden delta" means the lines where the variant's golden differs from the canonical golden. Our output is the same
for every variant, because the runtime behaves like a modern player. So where the bare row passes or is rm, the
failure is exactly that version-gated delta.

**Pure version gaps: the bare row passes or is rm (49 rows).** Each is one behaviour that changed between Flash
Player versions:

| Rows | Golden delta (variant vs canonical) |
|---|---|
| Function-v5..v8 `fp9`, `fp14` (8) | `Function.as:495–500`: an enumeration that should find 5 members (`__proto__`, `callee`, `caller`, `constructor`, `length`) finds 0 in the modern golden and passes in the FP 9–14 one |
| Function-v6..v8 `fp13`, `fp18` (6) | `Function.as:1111`: `f.hasOwnProperty("constructor")` differs at FP 13–18 |
| MovieClip-v6..v8 `fp13`, `fp16`, `fp21` (9) | `MovieClip.as:2581–2596`: `mc.getTime()` / `mc.toString()` type differs in the FP 13/16/21 golden |
| XML-v5..v8 `fp9` (4) | `XML.as:162–179`: `XML.status` after malformed input is `-2147483648` at FP 10, `0` at FP 9 |
| array-v6..v8 `fp9`, `fp14` (6) | `array.as:1726–1733`: `this.length` checks pass in the FP 9–14 golden, while the modern one reads `undefined` |
| array-v6..v8 `fp13`, `fp17` (6) | `array.as:1784`: `typeof(ar.constructor)` differs at FP 13–17 |
| getvariable-v5..v8 `fp9` (4) | `getvariable.as:105`: `checkpoint == 5.4` passes at FP 9, while FP 10 reads it as empty |
| registers `fp10` (1) | global registers 1–3 inside and after a 1-reg/5-reg function call: the FP 10 golden passes 9 checks that FP 11 fails, and we behave like FP 11. **Ruffle passes this**; it honours the version |
| action_execution_order_test12 `fp9` (1) | `enterFrameOrder` of dynamically created clips: FP 9 records a different order |
| LoadBitmapTest `fp9` (1) | `near(f, 85, 85, 0x000000)` pixel probe differs at FP 9 |

These need a version knob (step 2) and nothing else. Most look like small, local switches on `PLAYER_VERSION` (property
enumeration, `hasOwnProperty`, `XML.status`), but none has been sized yet. MovieClip and the action-order row are behavioural.

**Bare row fails too: version gap plus an existing failure (17 counted rows, 0 filtered).**
- argstest-v6..v8: 16 rows, all ignored, so filtered. Global API surface by version, for example
  `System.capabilities.cpuAddressSize` absent from the FP 13–18 golden, and `__constructor__` enumeration order.
- GradientFillTest `fp9`: gradient pixel values (`0xfefe00` vs `0xfffe00`).
- PlaceAndRemove `fp9`: the FP 9 golden has extra `Done` lines.
- action_execution_order_extend_test `fp9`: an extra `mc_blu enterFrame executed`.
- matrix_accuracy_test1 `fp9`: ignored, so filtered. (Since s31, 2026-12-23: the bare row passes and is no longer ignored; the `fp9` row is `ruffle_matched`.)

Fix the bare failure first; the version delta comes second.

**For step 2.** A runtime `PLAYER_VERSION` knob (default 32, set from the define) would turn at most 49 rows to pass
or rm with small, local switches. The defines are already passed, so step 2 needs only the runtime side. The
`flash-player-oracle` cannot capture these variants: FP32 is one version, so lower-version goldens can only be
checked against Ruffle or gnash.

## Files

- `ruffle-tests/verify_output.py`: `graded_variants`, `canonical_variant`, `extra_variant_rows`,
  `split_variant_row`, `variant_defines`; image canonical per row.
- `ruffle-tests/filter_results.py`: `IgnoreSet`. `scripts/generate_failing_by_feature.py` uses it.
- `scripts/generate_ruffle_comparison.py`: variant rows, bare-test fixes per variant golden, summary lines.

## Defect found by the proving run

The first version of the comparison change shadowed `classify()`'s output list with a variant's `output_path`, so it
raised an `AttributeError` under the publish script's `|| true`, and that run published no new `RUFFLE_COMPARISON.md`.
A bare-name prefix match also mislabelled a from_avmplus test whose directory name contains `__`
(`ecma3/Boolean/e15_6_4`). Both are fixed. `RUFFLE_COMPARISON.md` was then regenerated from the merged JSONs in a clean `git worktree` at
HEAD, which has no untracked `_results` dirs or stale mirrors, and committed (`6b6cd147b`). That makes a CI re-run
unnecessary when only a generator failed; a republish run that had been started was cancelled.

## Named sets: shared objects and the AIR runtime (2026-12-23)

A third kind of set is graded per variant: subtests that differ by their shared objects (`initialize` starts with an
empty storage and saves; `reload` starts from the saved `.sol`) or by `player_options.runtime`. It qualifies when
there are two or more subtests, every one has an `output_path`, and any of them has `shared_objects` or a `runtime`.
None carries a version, so the bare row keeps grading the first one (`initialize`, `flash`), as before. It adds 10 rows:

- avm1 `__reload`: `shared_object`, `shared_object_self_ref`, `shared_object_serialize_xml_node_unsupported`, and
  `shared_object_deserialize_amf0_` + `date_constructor_fallbacks`, `date_lookup_without_date`,
  `native_date_constructor_declines`, `native_date_without_constructor`, `strict_array_date_detection`
- avm2 `__reload`: `shared_object`
- avm1 `system_capabilities_player_type__air`, built with `-DSWF_RUNTIME_AIR=1`

`[shared_objects."KEY"]` in `test.toml`, at the top level or in a subtest, works for every row, not only these. The
harness makes a storage directory per run and hands it to the runtime as `SWF_SO_STORE_DIR`
(`SWFModernRuntime/include/amf_lso.h`). `load = "X"` puts `X.sol` there before the run. `expected = "X"` compares what
the run left there with `X.sol`. **That comparison is report-only.** It is stored in the row's `shared_objects` field
(`match`, `ruffle_match`, `mismatch` with sizes and first differing offset, `missing`, `no_fixture`) and does not change
the row's status, which is still the trace comparison: no summary or diff tool has a status for "trace right, file wrong".
