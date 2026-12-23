# Ruffle Test Results (Filtered)

**Date**: 2026-12-23 23:04 UTC

**Git SHA**: `12953aa24a`

**Run Duration**: 51m 22s

**Filtered**: 0 tests ignored out of 157 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 152 |
| Passing | **148** (97.4%) |
| Ruffle-matched | 2 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **150** (98.7%) |
| Failing | 2 |
| Total expected lines | 415 |
| Matching lines | 336 (81.0%) |
| Mismatched lines | 79 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 2 | 100.0% |

## Passing Tests

**148 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `avm2_button_scroll_rect` | 2 | 35.1s |  |
| 2 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 10.6s |  |
| 3 | `blend_across_masks_issue_24549` | 0 | 27.3s |  |
| 4 | `blend_modes/add` | 0 | 27.7s |  |
| 5 | `blend_modes/alpha_no_layer` | 0 | 20.3s |  |
| 6 | `blend_modes/darken` | 0 | 2.1s |  |
| 7 | `blend_modes/difference` | 0 | 1.9s |  |
| 8 | `blend_modes/erase_no_layer` | 0 | 1.8s |  |
| 9 | `blend_modes/hardlight` | 0 | 1.9s |  |
| 10 | `blend_modes/invert` | 0 | 1.9s |  |
| 11 | `blend_modes/layer_alpha` | 0 | 3.4s |  |
| 12 | `blend_modes/layer_erase` | 0 | 1.9s |  |
| 13 | `blend_modes/lighten` | 0 | 3.3s |  |
| 14 | `blend_modes/masked_layer_cached_children` | 0 | 34.9s |  |
| 15 | `blend_modes/multiply` | 0 | 3.2s |  |
| 16 | `blend_modes/overlay` | 0 | 2.9s |  |
| 17 | `blend_modes/overlay_onto_stage` | 0 | 3.1s |  |
| 18 | `blend_modes/screen` | 0 | 28.3s |  |
| 19 | `blend_modes/shader_as_mask` | 0 | 38.9s |  |
| 20 | `blend_modes/shader_without_shader` | 1 | 36.1s |  |
| 21 | `blend_modes/subtract` | 0 | 3.4s |  |
| 22 | `bmd_draw_with_msaa_issue_10579` | 0 | 28.4s |  |
| 23 | `cache_as_bitmap/avm1_color` | 0 | 27.6s |  |
| 24 | `cache_as_bitmap/avm2_button` | 0 | 27.7s |  |
| 25 | `cache_as_bitmap/avm2_button_state` | 0 | 28.3s |  |
| 26 | `cache_as_bitmap/bitmap_changed` | 0 | 36.0s |  |
| 27 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 35.2s |  |
| 28 | `cache_as_bitmap/cab_mask_alpha` | 0 | 36.9s |  |
| 29 | `cache_as_bitmap/cab_mask_filters` | 0 | 36.0s |  |
| 30 | `cache_as_bitmap/cab_mask_transform` | 0 | 33.8s |  |
| 31 | `cache_as_bitmap/cab_mask_triangle` | 0 | 11.8s |  |
| 32 | `cache_as_bitmap/children_changed` | 0 | 2.5s |  |
| 33 | `cache_as_bitmap/color_transform` | 0 | 26.1s |  |
| 34 | `cache_as_bitmap/contains_grown_filter` | 0 | 26.1s |  |
| 35 | `cache_as_bitmap/drawing_api` | 0 | 2.2s |  |
| 36 | `cache_as_bitmap/edittext_hscroll` | 1 | 19.6s |  |
| 37 | `cache_as_bitmap/edittext_scroll` | 0 | 20.2s |  |
| 38 | `cache_as_bitmap/edittext_selection` | 0 | 20.1s |  |
| 39 | `cache_as_bitmap/masks` | 0 | 9.2s |  |
| 40 | `cache_as_bitmap/morph` | 0 | 21.8s |  |
| 41 | `cache_as_bitmap/nested_color_transform` | 0 | 25.6s |  |
| 42 | `cache_as_bitmap/nested_matrix` | 0 | 2.4s |  |
| 43 | `cache_as_bitmap/nested_rotation` | 0 | 2.5s |  |
| 44 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 33.0s |  |
| 45 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 9.3s |  |
| 46 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 28.1s |  |
| 47 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 8.2s |  |
| 48 | `cache_as_bitmap/scroll_rect` | 0 | 22.2s |  |
| 49 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 21.3s |  |
| 50 | `cache_as_bitmap/shape_changed` | 0 | 2.3s |  |
| 51 | `cache_as_bitmap/text` | 0 | 17.5s |  |
| 52 | `color_transform_issue_9698` | 0 | 17.0s |  |
| 53 | `define_bits_jpeg2_huge` | 19 | 19.2s |  |
| 54 | `define_bits_lossless2_rgb15` | 0 | 1.7s |  |
| 55 | `definefont4` | 0 | 75.3s |  |
| 56 | `drawing_api/cursor` | 0 | 26.1s |  |
| 57 | `drawing_api/drawing_order` | 0 | 26.1s |  |
| 58 | `drawing_api/fills_and_lines` | 0 | 2.8s |  |
| 59 | `drawing_api/gradient_focal_point` | 0 | 26.2s |  |
| 60 | `drawing_api/lines_in_open_fill` | 0 | 27.3s |  |
| 61 | `edittext/edittext_border_transform` | 0 | 22.6s |  |
| 62 | `edittext/edittext_bounds_vs_position` | 0 | 22.1s |  |
| 63 | `edittext/edittext_caret_empty` | 0 | 22.9s |  |
| 64 | `edittext/edittext_caret_multiline` | 0 | 29.3s |  |
| 65 | `edittext/edittext_device_transform_basic` | 24 | 29.2s |  |
| 66 | `edittext/edittext_device_transform_small_rotation` | 0 | 27.3s |  |
| 67 | `edittext/edittext_device_transform_small_shear` | 0 | 27.6s |  |
| 68 | `edittext/edittext_gutter` | 0 | 35.5s |  |
| 69 | `edittext/edittext_justify` | 0 | 23.1s |  |
| 70 | `edittext/edittext_negative_bounds` | 0 | 1.9s |  |
| 71 | `edittext/edittext_selection_color` | 0 | 29.7s |  |
| 72 | `edittext/edittext_selection_font_size` | 0 | 18.6s |  |
| 73 | `edittext/edittext_selection_leading` | 12 | 23.0s |  |
| 74 | `edittext/edittext_underline` | 0 | 32.4s |  |
| 75 | `edittext/edittext_underline_scale2` | 0 | 32.4s |  |
| 76 | `filters/any_blur_scales_with_screen` | 0 | 24.4s |  |
| 77 | `filters/avm1_convolution_initialization` | 18 | 2.2s |  |
| 78 | `filters/bevel` | 0 | 26.4s |  |
| 79 | `filters/bevel_full` | 0 | 27.6s |  |
| 80 | `filters/bevel_inner` | 0 | 4.0s |  |
| 81 | `filters/bevel_outer` | 0 | 4.2s |  |
| 82 | `filters/blur_fractional` | 0 | 31.7s |  |
| 83 | `filters/blur_pass_scaling` | 0 | 36.1s |  |
| 84 | `filters/blur_quality` | 0 | 24.6s |  |
| 85 | `filters/blur_scales_with_screen` | 0 | 18.7s |  |
| 86 | `filters/blur_size_grows` | 0 | 18.8s |  |
| 87 | `filters/color_matrix` | 0 | 2.0s |  |
| 88 | `filters/color_matrix_transparent` | 0 | 24.8s |  |
| 89 | `filters/displacement_map` | 0 | 34.7s |  |
| 90 | `filters/displacement_map_scales_with_screen` | 0 | 35.6s |  |
| 91 | `filters/displacement_map_through_applyFilter` | 0 | 32.9s |  |
| 92 | `filters/displacement_map_through_filters` | 0 | 9.4s |  |
| 93 | `filters/drop_shadow` | 0 | 3.5s |  |
| 94 | `filters/drop_shadow_angles` | 0 | 26.9s |  |
| 95 | `filters/drop_shadow_scales_with_screen` | 0 | 26.0s |  |
| 96 | `filters/empty_child_filter_bounds` | 0 | 26.1s |  |
| 97 | `filters/glow` | 0 | 4.0s |  |
| 98 | `filters/glow_pass_scaling` | 0 | 35.1s |  |
| 99 | `filters/glow_with_alpha_strength` | 0 | 22.5s |  |
| 100 | `filters/glow_without_composite_source` | 0 | 20.4s |  |
| 101 | `focus_highlight/focus_highlight_avm1_button` | 6 | 20.3s |  |
| 102 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 25.7s |  |
| 103 | `focus_highlight/focus_highlight_basic` | 0 | 2.7s |  |
| 104 | `focus_highlight/focus_highlight_empty_clip` | 0 | 34.0s |  |
| 105 | `focus_highlight/focus_highlight_move` | 0 | 26.5s |  |
| 106 | `focus_highlight/focus_highlight_render` | 0 | 27.8s |  |
| 107 | `fonts/advance_u16` | 0 | 26.3s |  |
| 108 | `fonts/device-font` | 0 | 35.0s |  |
| 109 | `fonts/duplicate_font` | 0 | 23.6s |  |
| 110 | `fonts/font_lookup_as3` | 0 | 7.4s |  |
| 111 | `fonts/glyph` | 0 | 6.5s |  |
| 112 | `fonts/leading_define_font` | 0 | 16.2s |  |
| 113 | `fonts/leading_device_font` | 0 | 6.8s |  |
| 114 | `fonts/leading_embedded_font` | 0 | 38.0s |  |
| 115 | `gradient_issue_9892` | 0 | 28.8s |  |
| 116 | `gradient_nonsequential_ratios` | 0 | 28.4s |  |
| 117 | `gradient_radial_same_ratios` | 0 | 28.2s |  |
| 118 | `gradient_same_ratios` | 0 | 2.7s |  |
| 119 | `layout/line_vertical_align` | 0 | 26.6s |  |
| 120 | `mask_far_translation` | 0 | 26.1s |  |
| 121 | `opaque_background` | 0 | 20.3s |  |
| 122 | `scale_rotation_cache` | 106 | 20.9s |  |
| 123 | `scroll_rect_culling` | 0 | 27.0s |  |
| 124 | `simple_shapes/gradients/focal_radial` | 0 | 17.5s |  |
| 125 | `simple_shapes/gradients/gradients` | 0 | 2.0s |  |
| 126 | `simple_shapes/gradients/radial` | 0 | 2.1s |  |
| 127 | `simple_shapes/gradients/reflect` | 0 | 2.1s |  |
| 128 | `simple_shapes/gradients/repeat` | 0 | 2.0s |  |
| 129 | `simple_shapes/heavy_tesselation` | 0 | 51.9s |  |
| 130 | `simple_shapes/layers` | 0 | 20.6s |  |
| 131 | `simple_shapes/masks` | 0 | 1.9s |  |
| 132 | `simple_shapes/masks_equal_clipdepth` | 0 | 1.6s |  |
| 133 | `simple_shapes/overlaps` | 0 | 1.8s |  |
| 134 | `simple_shapes/scroll_rect_mask` | 0 | 2.6s |  |
| 135 | `simple_shapes/strokes/scale` | 0 | 1.9s |  |
| 136 | `simple_shapes/text_field_mask` | 0 | 1.9s |  |
| 137 | `simple_shapes/winding_rule` | 0 | 24.2s |  |
| 138 | `static_text_offstage` | 0 | 25.0s |  |
| 139 | `text/String_path_variable_button` | 0 | 31.5s |  |
| 140 | `video/colorconversion/h263` | 0 | 27.2s |  |
| 141 | `video/colorconversion/vp6` | 0 | 2.9s |  |
| 142 | `video/colorconversion/vp6a` | 0 | 3.3s |  |
| 143 | `video/deblocking` | 0 | 28.7s |  |
| 144 | `video/h264` | 0 | 45.7s |  |
| 145 | `video/h264_multinalu` | 0 | 37.6s |  |
| 146 | `video/vp6_alphaoffset` | 0 | 29.0s |  |
| 147 | `video/vp6_dispsize` | 0 | 29.5s |  |
| 148 | `video/vp6_inter_frames` | 0 | 31.9s |  |

## Ruffle-Matched Tests

**2 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `edittext/edittext_device_transform_metrics` | 8 | 8 | 36.0s |  |
| 2 | `edittext/edittext_device_transform_negative` | 41 | 41 | 10.9s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**1 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `avm1_beginfill_undefined` | 59.5% | 22 | 37 | 15 |  |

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
| 1 | `avm1_beginfill_undefined` | 59.5% | 22/37 | 34 | 37 |  |
| 2 | `avm2_fill_u32max` | 46.4% | 13/28 | 28 | 28 |  |
