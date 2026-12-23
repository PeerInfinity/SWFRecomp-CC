# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-23 21:13 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 8m 23s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 24 |
| Passing | **17** (70.8%) |
| Ruffle-matched | 5 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **22** (91.7%) |
| Failing | 2 |
| Total expected lines | 660 |
| Matching lines | 601 (91.1%) |
| Mismatched lines | 59 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 2 | 100.0% |

## Passing Tests

**17 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `action_execution_order_test12` | 22 | 20.8s |  |
| 2 | `button_test1` | 31 | 2.9s |  |
| 3 | `edittext_test1` | 47 | 28.7s |  |
| 4 | `gotoFrameFromInterval` | 23 | 20.0s |  |
| 5 | `gotoFrameFromInterval2` | 23 | 26.1s |  |
| 6 | `gotoFrameLabelAsFunction` | 6 | 29.1s |  |
| 7 | `hello` | 4 | 20.1s |  |
| 8 | `mouse_drag_test` | 12 | 3.1s |  |
| 9 | `movieclip_destruction_test2` | 56 | 27.5s |  |
| 10 | `movieclip_destruction_test3` | 18 | 20.3s |  |
| 11 | `movieclip_destruction_test4` | 40 | 17.7s |  |
| 12 | `opcode_guard_test2` | 24 | 21.1s |  |
| 13 | `soft_reference_test1` | 45 | 18.7s |  |
| 14 | `sound` | 7 | 20.4s |  |
| 15 | `stackscope` | 11 | 22.5s |  |
| 16 | `submoviegetvar` | 4 | 22.3s |  |
| 17 | `swf4opcode` | 117 | 24.4s |  |

## Ruffle-Matched Tests

**5 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `action_execution_order_test10` | 11 | 14 | 27.2s |  |
| 2 | `matrix_accuracy_test1__fp9` | 7 | 7 | 27.5s |  |
| 3 | `movieclip_destruction_test1` | 12 | 52 | 24.2s |  |
| 4 | `movieclip_destruction_test3__fp9` | 12 | 12 | 26.8s |  |
| 5 | `registerclass_test3` | 12 | 20 | 27.4s |  |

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
