# Ruffle Test Results (Filtered)

**Date**: 2026-11-29 08:55 UTC

**Git SHA**: `d3415956cc`

**Run Duration**: 7m 28s

**Filtered**: 0 tests ignored out of 22 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 22 |
| Passing | **20** (90.9%) |
| Ruffle-matched | 1 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **21** (95.5%) |
| Failing | 1 |
| Total expected lines | 139 |
| Matching lines | 129 (92.8%) |
| Mismatched lines | 10 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**20 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `afunc_dict` | 2 | 18.5s |  |
| 2 | `background` | 0 | 19.3s |  |
| 3 | `dict_callframe` | 3 | 25.3s |  |
| 4 | `dict_cross` | 3 | 17.5s |  |
| 5 | `dict_event` | 5 | 19.9s |  |
| 6 | `dict_override` | 2 | 19.1s |  |
| 7 | `func_dict` | 3 | 24.9s |  |
| 8 | `initaction_in_definesprite` | 2 | 20.4s |  |
| 9 | `jump_after_end` | 3 | 19.0s |  |
| 10 | `jump_to_prev_block` | 1 | 19.4s |  |
| 11 | `missing_bitmap` | 0 | 18.9s |  |
| 12 | `mixed-bytecode-as2` | 1 | 15.3s |  |
| 13 | `registers` | 36 | 25.4s |  |
| 14 | `tags_after_last_showframe` | 1 | 24.5s |  |
| 15 | `trace-as2/arguments` | 8 | 24.6s |  |
| 16 | `trace-as2/root_onload` | 4 | 20.7s |  |
| 17 | `trace-as2/shortstack` | 2 | 19.0s |  |
| 18 | `trace-as2/super` | 8 | 21.0s |  |
| 19 | `trace-as2/this` | 8 | 19.7s |  |
| 20 | `zeroframe_definesprite` | 3 | 16.2s |  |

## Ruffle-Matched Tests

**1 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `trace-as2/arguments__fp10` | 1 | 1 | 19.1s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**1 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `registers__fp10` | 75.0% | 27 | 36 | 9 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**1 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `registers__fp10` | 75.0% | 27/36 | 36 | 36 |  |
