# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-23 23:04 UTC

**Git SHA**: `12953aa24a`

**Run Duration**: 8m 42s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 23 |
| Passing | **16** (69.6%) |
| Ruffle-matched | 5 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **21** (91.3%) |
| Failing | 2 |
| Total expected lines | 648 |
| Matching lines | 589 (90.9%) |
| Mismatched lines | 59 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 2 | 100.0% |

## Passing Tests

**16 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `action_execution_order_test12` | 22 | 21.5s |  |
| 2 | `button_test1` | 31 | 3.6s |  |
| 3 | `edittext_test1` | 47 | 32.3s |  |
| 4 | `gotoFrameFromInterval` | 23 | 27.3s |  |
| 5 | `gotoFrameFromInterval2` | 23 | 20.1s |  |
| 6 | `gotoFrameLabelAsFunction` | 6 | 25.7s |  |
| 7 | `hello` | 4 | 21.7s |  |
| 8 | `movieclip_destruction_test2` | 56 | 28.3s |  |
| 9 | `movieclip_destruction_test3` | 18 | 17.2s |  |
| 10 | `movieclip_destruction_test4` | 40 | 25.4s |  |
| 11 | `opcode_guard_test2` | 24 | 18.3s |  |
| 12 | `soft_reference_test1` | 45 | 26.6s |  |
| 13 | `sound` | 7 | 20.0s |  |
| 14 | `stackscope` | 11 | 26.6s |  |
| 15 | `submoviegetvar` | 4 | 16.3s |  |
| 16 | `swf4opcode` | 117 | 30.4s |  |

## Ruffle-Matched Tests

**5 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `action_execution_order_test10` | 11 | 14 | 28.6s |  |
| 2 | `matrix_accuracy_test1__fp9` | 7 | 7 | 26.6s |  |
| 3 | `movieclip_destruction_test1` | 12 | 52 | 23.5s |  |
| 4 | `movieclip_destruction_test3__fp9` | 12 | 12 | 25.4s |  |
| 5 | `registerclass_test3` | 12 | 20 | 26.3s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**2 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `action_execution_order_test12__fp9` | 86.4% | 19 | 22 | 3 |  |
| 2 | `matrix_accuracy_test1` | 83.3% | 15 | 18 | 3 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**2 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `action_execution_order_test12__fp9` | 86.4% | 19/22 | 22 | 22 |  |
| 2 | `matrix_accuracy_test1` | 83.3% | 15/18 | 18 | 18 |  |
