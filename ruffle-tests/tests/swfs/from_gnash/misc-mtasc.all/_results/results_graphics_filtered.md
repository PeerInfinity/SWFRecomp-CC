# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 21:56 UTC

**Git SHA**: `6d130077c6`

**Run Duration**: 3m 42s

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
| 1 | `enum` | 19 | 22.2s |  |
| 2 | `exception` | 35 | 29.7s |  |
| 3 | `function_test` | 26 | 28.7s |  |
| 4 | `hello` | 8 | 24.4s |  |
| 5 | `implementsOpTest` | 28 | 28.7s |  |
| 6 | `inheritance` | 22 | 23.8s |  |
| 7 | `levels` | 68 | 23.8s |  |
| 8 | `super_test1` | 17 | 17.6s |  |

## Ruffle-Matched Tests

**1 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `TextFieldTest` | 1 | 1 | 22.3s |  |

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
