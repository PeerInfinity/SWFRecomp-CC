# Ruffle Test Results Diff

**Previous:** `d3415956ccb1` (2026-11-29T08:55:43.643144+00:00)
**Current:** `b00e795b9675` (2026-12-06T08:54:00.283871+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 1322 | 1320 | -2 |
| Total | 1354 | 1363 | +9 |
| Pass rate | 97.6% | 96.8% | -0.8% |
| Mismatched lines | 1430 | 1525 | +95 |
|   Increased | | | +38 |

## Newly Failing (5)

| Test | New Status | Lines (prev) | Lines (now) |
|------|-----------|--------------|-------------|
| `allow_networking` | output_mismatch | 75/75 | 87/90 |
| `allow_networking__internal` | output_mismatch | 81/81 | 93/96 |
| `allow_networking__none` | output_mismatch | 122/122 | 118/144 |
| `loader_applicationDomain` | output_mismatch | 3/3 | 0/4 |
| `swz` | output_mismatch | 3/3 | 0/2 |

## Added Tests (9)

| Test | Status | Lines |
|------|--------|-------|
| `displacementmapfilter_components` | output_mismatch | 34/48 |
| `loader_image_root` | output_mismatch | 33/45 |
| `swf_9_goto_in_added_handler` | ruffle_matched | 12/19 |
| `swf_9_goto_in_added_handler_order` | ruffle_matched | 8/21 |
| `swf_9_goto_in_added_to_stage_handler` | ruffle_matched | 12/19 |
| `swf_9_goto_in_enter_frame_handler` | pass | 19/19 |
| `swf_9_goto_in_exit_frame_handler` | pass | 19/19 |
| `swf_9_goto_in_frame_constructed_handler` | ruffle_matched | 15/19 |
| `swf_9_goto_in_removed_from_stage_handler` | pass | 19/19 |
