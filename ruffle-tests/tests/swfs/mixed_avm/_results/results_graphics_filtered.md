# Ruffle Test Results (Filtered)

**Date**: 2026-12-26 02:26 UTC

**Git SHA**: `ecd4d77315`

**Run Duration**: 0m 34s

**Filtered**: 0 tests ignored out of 12 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 12 |
| Passing | **11** (91.7%) |
| Failing | 1 |
| Total expected lines | 79 |
| Matching lines | 75 (94.9%) |
| Mismatched lines | 4 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**11 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `avm1_doabc` | 1 | 2.2s |  |
| 2 | `avm1_loads_avm2_doaction` | 2 | 2.2s |  |
| 3 | `avm1_sprite_sc_ignored` | 3 | 2.1s |  |
| 4 | `avm2_doaction` | 1 | 2.5s |  |
| 5 | `avm2_loads_avm1` | 14 | 2.9s |  |
| 6 | `avm2_loads_avm1_doabc` | 4 | 2.6s |  |
| 7 | `avm2_loads_avm1_events` | 26 | 4.0s |  |
| 8 | `avm2_loads_avm1_loads_avm2_doabc` | 3 | 3.8s |  |
| 9 | `avm2_loads_avm1_loads_into_root` | 2 | 2.4s |  |
| 10 | `avm2_loads_avm1_v10` | 8 | 2.6s |  |
| 11 | `avm2_loads_avm1_v9` | 8 | 2.9s |  |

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
