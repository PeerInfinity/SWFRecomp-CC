# Ruffle Test Results (Filtered)

**Date**: 2026-12-23 23:04 UTC

**Git SHA**: `12953aa24a`

**Run Duration**: 1m 29s

**Filtered**: 0 tests ignored out of 12 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 11 |
| Passing | **9** (81.8%) |
| Ruffle-matched | 1 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **10** (90.9%) |
| Failing | 1 |
| Total expected lines | 71 |
| Matching lines | 49 (69.0%) |
| Mismatched lines | 22 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**9 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `avm1_doabc` | 1 | 2.3s |  |
| 2 | `avm1_loads_avm2_doaction` | 2 | 2.6s |  |
| 3 | `avm1_sprite_sc_ignored` | 3 | 27.9s |  |
| 4 | `avm2_doaction` | 1 | 9.9s |  |
| 5 | `avm2_loads_avm1` | 14 | 9.9s |  |
| 6 | `avm2_loads_avm1_doabc` | 4 | 8.4s |  |
| 7 | `avm2_loads_avm1_loads_avm2_doabc` | 3 | 3.7s |  |
| 8 | `avm2_loads_avm1_loads_into_root` | 2 | 2.9s |  |
| 9 | `avm2_loads_avm1_v10` | 8 | 9.6s |  |

## Ruffle-Matched Tests

**1 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `avm2_loads_avm1_events` | 18 | 18 | 9.8s |  |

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

**1 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `avm1_loads_avm2` | 42.9% | 3/7 | 3 | 7 |  |
