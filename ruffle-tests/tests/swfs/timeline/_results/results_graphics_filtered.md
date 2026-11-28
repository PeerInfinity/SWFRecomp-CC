# Ruffle Test Results (Filtered)

**Date**: 2026-11-28 22:42 UTC

**Git SHA**: `0ffde6a2e2`

**Run Duration**: 7m 16s

**Filtered**: 0 tests ignored out of 21 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 21 |
| Passing | **19** (90.5%) |
| Ruffle-matched | 1 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **20** (95.2%) |
| Failing | 1 |
| Total expected lines | 432 |
| Matching lines | 425 (98.4%) |
| Mismatched lines | 7 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**19 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `clip_action_no_key_code` | 1 | 20.6s |  |
| 2 | `frame_label_count_oom` | 1 | 21.1s |  |
| 3 | `frame_script_cleanup` | 30 | 33.7s |  |
| 4 | `frame_script_cleanup2` | 32 | 26.6s |  |
| 5 | `frame_script_cleanup3` | 30 | 25.8s |  |
| 6 | `frame_script_cleanup_goto` | 30 | 26.3s |  |
| 7 | `frame_script_cleanup_goto2` | 34 | 7.7s |  |
| 8 | `frame_script_cleanup_register_before_super` | 19 | 10.5s |  |
| 9 | `frame_script_cleanup_remove_readd` | 17 | 7.2s |  |
| 10 | `frame_script_construct` | 25 | 26.2s |  |
| 11 | `missing_frame_scripts` | 22 | 7.3s |  |
| 12 | `scene_count_oom` | 1 | 1.7s |  |
| 13 | `swf_9_event_goto_frame_script` | 5 | 26.2s |  |
| 14 | `swf_9_frame_script_button_order` | 15 | 26.1s |  |
| 15 | `swf_9_frame_script_cleanup_goto` | 30 | 25.9s |  |
| 16 | `swf_9_frame_script_cleanup_goto2` | 34 | 7.7s |  |
| 17 | `swf_9_frame_script_dynamic_goto` | 34 | 10.6s |  |
| 18 | `swf_9_frame_script_dynamic_goto_2` | 33 | 31.8s |  |
| 19 | `swf_9_frame_script_goto_later_clip` | 10 | 33.8s |  |

## Ruffle-Matched Tests

**1 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `frame_script_button_order` | 2 | 4 | 32.1s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**1 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `frame_script_cleanup_replace_then_goto` | 60.0% | 9 | 15 | 6 |  |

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
| 1 | `frame_script_cleanup_replace_then_goto` | 60.0% | 9/15 | 14 | 15 |  |
