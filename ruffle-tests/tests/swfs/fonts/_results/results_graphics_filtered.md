# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 03:16 UTC

**Git SHA**: `662097b285`

**Run Duration**: 3m 44s

**Filtered**: 0 tests ignored out of 11 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 11 |
| Passing | **10** (90.9%) |
| Ruffle-matched | 1 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **11** (100.0%) |
| Failing | 0 |
| Total expected lines | 1188 |
| Matching lines | 1174 (98.8%) |
| Mismatched lines | 14 |

## Passing Tests

**10 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `device_font_glyph_fallback` | 36 | 28.7s |  |
| 2 | `device_font_kerning` | 4 | 26.5s |  |
| 3 | `device_font_list` | 64 | 35.3s |  |
| 4 | `device_font_name_case` | 13 | 1.7s |  |
| 5 | `embed_matching/fallback_preferences` | 0 | 29.8s |  |
| 6 | `embed_matching/match_style` | 0 | 25.4s |  |
| 7 | `embed_matching/no_font_found` | 0 | 10.9s |  |
| 8 | `embed_name_font_info_brute_force` | 801 | 3.7s |  |
| 9 | `embed_name_font_info_priority` | 10 | 1.8s |  |
| 10 | `embed_name_lookup` | 242 | 28.2s |  |

## Ruffle-Matched Tests

**1 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `device_font_no_ink` | 14 | 14 | 31.4s |  |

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
