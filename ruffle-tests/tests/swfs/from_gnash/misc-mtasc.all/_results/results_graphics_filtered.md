# Ruffle Test Results (Filtered)

**Date**: 2026-12-02 19:18 UTC

**Git SHA**: `627aab5cee`

**Run Duration**: 2m 32s

**Filtered**: 0 tests ignored out of 9 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 9 |
| Passing | **7** (77.8%) |
| Ruffle-matched | 2 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **9** (100.0%) |
| Failing | 0 |
| Total expected lines | 231 |
| Matching lines | 215 (93.1%) |
| Mismatched lines | 16 |

## Passing Tests

**7 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `enum` | 19 | 3.0s |  |
| 2 | `exception` | 35 | 26.8s |  |
| 3 | `function_test` | 26 | 23.1s |  |
| 4 | `hello` | 8 | 17.4s |  |
| 5 | `implementsOpTest` | 28 | 21.5s |  |
| 6 | `inheritance` | 22 | 26.6s |  |
| 7 | `super_test1` | 17 | 3.2s |  |

## Ruffle-Matched Tests

**2 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `TextFieldTest` | 1 | 1 | 26.2s |  |
| 2 | `levels` | 15 | 21 | 3.5s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**0 tests** within reach

No tests above 50% match threshold.

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**0 tests** with output mismatch, sorted by match rate (best first)

No output mismatches.
