# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 06:54 UTC

**Git SHA**: `4335a51ebc`

**Run Duration**: 8m 32s

**Filtered**: 0 tests ignored out of 24 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 24 |
| Passing | **21** (87.5%) |
| Ruffle-matched | 2 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **23** (95.8%) |
| Failing | 1 |
| Total expected lines | 660 |
| Matching lines | 639 (96.8%) |
| Mismatched lines | 21 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**21 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `action_execution_order_test10` | 16 | 25.6s |  |
| 2 | `action_execution_order_test12` | 22 | 19.1s |  |
| 3 | `button_test1` | 31 | 3.4s |  |
| 4 | `edittext_test1` | 47 | 21.8s |  |
| 5 | `gotoFrameFromInterval` | 23 | 22.1s |  |
| 6 | `gotoFrameFromInterval2` | 23 | 19.3s |  |
| 7 | `gotoFrameLabelAsFunction` | 6 | 27.6s |  |
| 8 | `hello` | 4 | 20.9s |  |
| 9 | `matrix_accuracy_test1` | 18 | 3.1s |  |
| 10 | `mouse_drag_test` | 12 | 2.8s |  |
| 11 | `movieclip_destruction_test1` | 52 | 23.6s |  |
| 12 | `movieclip_destruction_test2` | 56 | 19.1s |  |
| 13 | `movieclip_destruction_test3` | 18 | 29.7s |  |
| 14 | `movieclip_destruction_test4` | 40 | 29.2s |  |
| 15 | `opcode_guard_test2` | 24 | 28.8s |  |
| 16 | `registerclass_test3` | 27 | 22.6s |  |
| 17 | `soft_reference_test1` | 45 | 22.3s |  |
| 18 | `sound` | 7 | 27.1s |  |
| 19 | `stackscope` | 11 | 27.8s |  |
| 20 | `submoviegetvar` | 4 | 16.8s |  |
| 21 | `swf4opcode` | 117 | 24.4s |  |

## Ruffle-Matched Tests

**2 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `matrix_accuracy_test1__fp9` | 7 | 7 | 21.8s |  |
| 2 | `movieclip_destruction_test3__fp9` | 12 | 12 | 29.1s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**1 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `action_execution_order_test12__fp9` | 86.4% | 19 | 22 | 3 |  |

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
| 1 | `action_execution_order_test12__fp9` | 86.4% | 19/22 | 22 | 22 |  |
