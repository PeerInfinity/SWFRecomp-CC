# Ruffle Test Results (Filtered)

**Date**: 2026-12-23 21:13 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 3m 48s

**Filtered**: 0 tests ignored out of 11 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 11 |
| Passing | **8** (72.7%) |
| Ruffle-matched | 1 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **9** (81.8%) |
| Failing | 2 |
| Total expected lines | 1188 |
| Matching lines | 930 (78.3%) |
| Mismatched lines | 258 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 2 | 100.0% |

## Passing Tests

**8 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `device_font_glyph_fallback` | 36 | 33.7s |  |
| 2 | `device_font_kerning` | 4 | 26.7s |  |
| 3 | `device_font_list` | 64 | 25.6s |  |
| 4 | `device_font_name_case` | 13 | 2.3s |  |
| 5 | `embed_matching/fallback_preferences` | 0 | 27.3s |  |
| 6 | `embed_matching/match_style` | 0 | 34.0s |  |
| 7 | `embed_matching/no_font_found` | 0 | 11.2s |  |
| 8 | `embed_name_lookup` | 242 | 27.5s |  |

## Ruffle-Matched Tests

**1 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `device_font_no_ink` | 14 | 14 | 35.1s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**2 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `embed_name_font_info_brute_force` | 70.0% | 561 | 801 | 240 |  |
| 2 | `embed_name_font_info_priority` | 60.0% | 6 | 10 | 4 |  |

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
| 1 | `embed_name_font_info_brute_force` | 70.0% | 561/801 | 801 | 801 |  |
| 2 | `embed_name_font_info_priority` | 60.0% | 6/10 | 10 | 10 |  |
