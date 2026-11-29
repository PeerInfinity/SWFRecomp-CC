# Ruffle Test Results (Unfiltered)

**Date**: 2026-11-29 19:14 UTC

**Git SHA**: `a3f7afda8f`

**Run Duration**: 8m 30s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 24 |
| Passing | **17** (70.8%) |
| Ruffle-matched | 4 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **21** (87.5%) |
| Failing | 3 |
| Total expected lines | 660 |
| Matching lines | 601 (91.1%) |
| Mismatched lines | 59 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 3 | 100.0% |

## Passing Tests

**17 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `action_execution_order_test12` | 22 | 26.6s |  |
| 2 | `button_test1` | 31 | 2.9s |  |
| 3 | `edittext_test1` | 47 | 24.7s |  |
| 4 | `gotoFrameFromInterval` | 23 | 27.4s |  |
| 5 | `gotoFrameFromInterval2` | 23 | 25.1s |  |
| 6 | `gotoFrameLabelAsFunction` | 6 | 20.5s |  |
| 7 | `hello` | 4 | 20.7s |  |
| 8 | `mouse_drag_test` | 12 | 2.9s |  |
| 9 | `movieclip_destruction_test2` | 56 | 26.7s |  |
| 10 | `movieclip_destruction_test3` | 18 | 27.3s |  |
| 11 | `movieclip_destruction_test4` | 40 | 20.2s |  |
| 12 | `opcode_guard_test2` | 24 | 30.1s |  |
| 13 | `soft_reference_test1` | 45 | 21.2s |  |
| 14 | `sound` | 7 | 20.3s |  |
| 15 | `stackscope` | 11 | 20.2s |  |
| 16 | `submoviegetvar` | 4 | 21.3s |  |
| 17 | `swf4opcode` | 117 | 21.5s |  |

## Ruffle-Matched Tests

**4 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `action_execution_order_test10` | 11 | 14 | 27.4s |  |
| 2 | `movieclip_destruction_test1` | 12 | 52 | 21.6s |  |
| 3 | `movieclip_destruction_test3__fp9` | 12 | 12 | 22.4s |  |
| 4 | `registerclass_test3` | 12 | 20 | 26.6s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**3 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `action_execution_order_test12__fp9` | 86.4% | 19 | 22 | 3 |  |
| 2 | `matrix_accuracy_test1` | 83.3% | 15 | 18 | 3 |  |
| 3 | `matrix_accuracy_test1__fp9` | 61.1% | 11 | 18 | 7 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**3 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `action_execution_order_test12__fp9` | 86.4% | 19/22 | 22 | 22 |  |
| 2 | `matrix_accuracy_test1` | 83.3% | 15/18 | 18 | 18 |  |
| 3 | `matrix_accuracy_test1__fp9` | 61.1% | 11/18 | 18 | 18 |  |
