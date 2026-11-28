# Ruffle Test Results (Filtered)

**Date**: 2026-11-28 21:46 UTC

**Git SHA**: `c0386d0b36`

**Run Duration**: 3m 12s

**Filtered**: 0 tests ignored out of 9 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 9 |
| Passing | **8** (88.9%) |
| Ruffle-matched | 1 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **9** (100.0%) |
| Failing | 0 |
| Total expected lines | 377 |
| Matching lines | 363 (96.3%) |
| Mismatched lines | 14 |

## Passing Tests

**8 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `device_font_glyph_fallback` | 36 | 26.3s |  |
| 2 | `device_font_kerning` | 4 | 35.1s |  |
| 3 | `device_font_list` | 64 | 26.8s |  |
| 4 | `device_font_name_case` | 13 | 2.2s |  |
| 5 | `embed_matching/fallback_preferences` | 0 | 28.0s |  |
| 6 | `embed_matching/match_style` | 0 | 10.8s |  |
| 7 | `embed_matching/no_font_found` | 0 | 7.3s |  |
| 8 | `embed_name_lookup` | 242 | 19.7s |  |

## Ruffle-Matched Tests

**1 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `device_font_no_ink` | 14 | 14 | 36.0s |  |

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
