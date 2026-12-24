# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 01:56 UTC

**Git SHA**: `0d4c9e000d`

**Run Duration**: 7m 60s

**Filtered**: 0 tests ignored out of 24 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 24 |
| Passing | **18** (75.0%) |
| Ruffle-matched | 5 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **23** (95.8%) |
| Failing | 1 |
| Total expected lines | 660 |
| Matching lines | 604 (91.5%) |
| Mismatched lines | 56 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**18 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `action_execution_order_test12` | 22 | 20.7s |  |
| 2 | `button_test1` | 31 | 3.2s |  |
| 3 | `edittext_test1` | 47 | 24.7s |  |
| 4 | `gotoFrameFromInterval` | 23 | 25.6s |  |
| 5 | `gotoFrameFromInterval2` | 23 | 20.9s |  |
| 6 | `gotoFrameLabelAsFunction` | 6 | 17.4s |  |
| 7 | `hello` | 4 | 19.9s |  |
| 8 | `matrix_accuracy_test1` | 18 | 3.2s |  |
| 9 | `mouse_drag_test` | 12 | 3.2s |  |
| 10 | `movieclip_destruction_test2` | 56 | 3.2s |  |
| 11 | `movieclip_destruction_test3` | 18 | 29.3s |  |
| 12 | `movieclip_destruction_test4` | 40 | 21.5s |  |
| 13 | `opcode_guard_test2` | 24 | 22.8s |  |
| 14 | `soft_reference_test1` | 45 | 23.5s |  |
| 15 | `sound` | 7 | 21.5s |  |
| 16 | `stackscope` | 11 | 21.2s |  |
| 17 | `submoviegetvar` | 4 | 21.7s |  |
| 18 | `swf4opcode` | 117 | 27.1s |  |

## Ruffle-Matched Tests

**5 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `action_execution_order_test10` | 11 | 14 | 26.5s |  |
| 2 | `matrix_accuracy_test1__fp9` | 7 | 7 | 27.3s |  |
| 3 | `movieclip_destruction_test1` | 12 | 52 | 28.5s |  |
| 4 | `movieclip_destruction_test3__fp9` | 12 | 12 | 22.2s |  |
| 5 | `registerclass_test3` | 12 | 20 | 22.5s |  |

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
