# Ruffle Test Results (Filtered)

**Date**: 2026-12-25 00:32 UTC

**Git SHA**: `ac363c83e4`

**Run Duration**: 3m 54s

**Filtered**: 0 tests ignored out of 9 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 9 |
| Passing | **8** (88.9%) |
| Ruffle-matched | 1 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **9** (100.0%) |
| Failing | 0 |
| Total expected lines | 231 |
| Matching lines | 230 (99.6%) |
| Mismatched lines | 1 |

## Passing Tests

**8 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `enum` | 19 | 30.4s |  |
| 2 | `exception` | 35 | 19.7s |  |
| 3 | `function_test` | 26 | 29.6s |  |
| 4 | `hello` | 8 | 32.8s |  |
| 5 | `implementsOpTest` | 28 | 23.5s |  |
| 6 | `inheritance` | 22 | 29.9s |  |
| 7 | `levels` | 68 | 20.1s |  |
| 8 | `super_test1` | 17 | 24.3s |  |

## Ruffle-Matched Tests

**1 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `TextFieldTest` | 1 | 1 | 23.2s |  |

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
