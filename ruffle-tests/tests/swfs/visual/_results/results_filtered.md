# Ruffle Test Results (Filtered)

**Date**: 2026-12-13 08:57 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 34m 3s

**Filtered**: 0 tests ignored out of 155 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 155 |
| Passing | **151** (97.4%) |
| Ruffle-matched | 2 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **153** (98.7%) |
| Failing | 2 |
| Total expected lines | 415 |
| Matching lines | 336 (81.0%) |
| Mismatched lines | 79 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 2 | 100.0% |

## Passing Tests

**151 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `avm2_button_scroll_rect` | 2 | 34.3s |  |
| 2 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 9.1s |  |
| 3 | `blend_across_masks_issue_24549` | 0 | 1.6s |  |
| 4 | `blend_modes/add` | 0 | 1.9s |  |
| 5 | `blend_modes/alpha_no_layer` | 0 | 1.5s |  |
| 6 | `blend_modes/darken` | 0 | 1.5s |  |
| 7 | `blend_modes/difference` | 0 | 1.4s |  |
| 8 | `blend_modes/erase_no_layer` | 0 | 1.2s |  |
| 9 | `blend_modes/hardlight` | 0 | 1.2s |  |
| 10 | `blend_modes/invert` | 0 | 1.2s |  |
| 11 | `blend_modes/layer_alpha` | 0 | 1.4s |  |
| 12 | `blend_modes/layer_erase` | 0 | 0.5s |  |
| 13 | `blend_modes/lighten` | 0 | 1.4s |  |
| 14 | `blend_modes/masked_layer_cached_children` | 0 | 28.3s |  |
| 15 | `blend_modes/multiply` | 0 | 1.5s |  |
| 16 | `blend_modes/overlay` | 0 | 1.1s |  |
| 17 | `blend_modes/overlay_onto_stage` | 0 | 1.0s |  |
| 18 | `blend_modes/screen` | 0 | 1.2s |  |
| 19 | `blend_modes/shader_as_mask` | 0 | 22.3s |  |
| 20 | `blend_modes/shader_without_shader` | 1 | 21.4s |  |
| 21 | `blend_modes/subtract` | 0 | 1.2s |  |
| 22 | `bmd_draw_with_msaa_issue_10579` | 0 | 1.1s |  |
| 23 | `cache_as_bitmap/avm1_color` | 0 | 19.2s |  |
| 24 | `cache_as_bitmap/avm2_button` | 0 | 19.1s |  |
| 25 | `cache_as_bitmap/avm2_button_state` | 0 | 19.2s |  |
| 26 | `cache_as_bitmap/bitmap_changed` | 0 | 24.3s |  |
| 27 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 24.4s |  |
| 28 | `cache_as_bitmap/cab_mask_alpha` | 0 | 26.0s |  |
| 29 | `cache_as_bitmap/cab_mask_filters` | 0 | 25.7s |  |
| 30 | `cache_as_bitmap/cab_mask_transform` | 0 | 24.4s |  |
| 31 | `cache_as_bitmap/cab_mask_triangle` | 0 | 7.4s |  |
| 32 | `cache_as_bitmap/children_changed` | 0 | 1.0s |  |
| 33 | `cache_as_bitmap/color_transform` | 0 | 1.0s |  |
| 34 | `cache_as_bitmap/contains_grown_filter` | 0 | 1.5s |  |
| 35 | `cache_as_bitmap/drawing_api` | 0 | 1.7s |  |
| 36 | `cache_as_bitmap/edittext_hscroll` | 1 | 24.6s |  |
| 37 | `cache_as_bitmap/edittext_scroll` | 0 | 24.6s |  |
| 38 | `cache_as_bitmap/edittext_selection` | 0 | 25.1s |  |
| 39 | `cache_as_bitmap/masks` | 0 | 8.8s |  |
| 40 | `cache_as_bitmap/morph` | 0 | 1.6s |  |
| 41 | `cache_as_bitmap/nested_color_transform` | 0 | 1.5s |  |
| 42 | `cache_as_bitmap/nested_matrix` | 0 | 1.5s |  |
| 43 | `cache_as_bitmap/nested_rotation` | 0 | 1.6s |  |
| 44 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 32.5s |  |
| 45 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 8.4s |  |
| 46 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 2.9s |  |
| 47 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 8.3s |  |
| 48 | `cache_as_bitmap/scroll_rect` | 0 | 1.6s |  |
| 49 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 19.9s |  |
| 50 | `cache_as_bitmap/shape_changed` | 0 | 1.3s |  |
| 51 | `cache_as_bitmap/text` | 0 | 1.5s |  |
| 52 | `color_transform_issue_9698` | 0 | 1.3s |  |
| 53 | `define_bits_jpeg2_huge` | 19 | 22.0s |  |
| 54 | `define_bits_lossless2_rgb15` | 0 | 1.3s |  |
| 55 | `definefont4` | 0 | 110.3s |  |
| 56 | `drawing_api/cursor` | 0 | 1.2s |  |
| 57 | `drawing_api/drawing_order` | 0 | 1.3s |  |
| 58 | `drawing_api/fills_and_lines` | 0 | 1.6s |  |
| 59 | `drawing_api/gradient_focal_point` | 0 | 19.2s |  |
| 60 | `edittext/edittext_background_basic` | 0 | 19.1s |  |
| 61 | `edittext/edittext_background_basic_scale2` | 0 | 18.8s |  |
| 62 | `edittext/edittext_border_basic` | 0 | 1.0s |  |
| 63 | `edittext/edittext_border_basic_scale2` | 0 | 0.7s |  |
| 64 | `edittext/edittext_border_filters` | 0 | 24.6s |  |
| 65 | `edittext/edittext_border_transform` | 0 | 1.9s |  |
| 66 | `edittext/edittext_bounds_vs_position` | 0 | 24.6s |  |
| 67 | `edittext/edittext_caret_empty` | 0 | 25.2s |  |
| 68 | `edittext/edittext_caret_multiline` | 0 | 32.2s |  |
| 69 | `edittext/edittext_device_transform_basic` | 24 | 24.2s |  |
| 70 | `edittext/edittext_device_transform_small_rotation` | 0 | 18.4s |  |
| 71 | `edittext/edittext_device_transform_small_shear` | 0 | 1.4s |  |
| 72 | `edittext/edittext_gutter` | 0 | 24.6s |  |
| 73 | `edittext/edittext_justify` | 0 | 24.9s |  |
| 74 | `edittext/edittext_negative_bounds` | 0 | 1.0s |  |
| 75 | `edittext/edittext_selection_color` | 0 | 27.2s |  |
| 76 | `edittext/edittext_selection_font_size` | 0 | 20.4s |  |
| 77 | `edittext/edittext_selection_leading` | 12 | 24.2s |  |
| 78 | `edittext/edittext_underline` | 0 | 24.1s |  |
| 79 | `edittext/edittext_underline_scale2` | 0 | 24.5s |  |
| 80 | `filters/any_blur_scales_with_screen` | 0 | 18.4s |  |
| 81 | `filters/avm1_convolution_initialization` | 18 | 1.0s |  |
| 82 | `filters/bevel` | 0 | 25.6s |  |
| 83 | `filters/bevel_full` | 0 | 25.8s |  |
| 84 | `filters/bevel_inner` | 0 | 1.8s |  |
| 85 | `filters/bevel_outer` | 0 | 1.9s |  |
| 86 | `filters/blur_fractional` | 0 | 32.2s |  |
| 87 | `filters/blur_pass_scaling` | 0 | 32.8s |  |
| 88 | `filters/blur_quality` | 0 | 31.2s |  |
| 89 | `filters/blur_scales_with_screen` | 0 | 26.2s |  |
| 90 | `filters/blur_size_grows` | 0 | 1.5s |  |
| 91 | `filters/color_matrix` | 0 | 1.4s |  |
| 92 | `filters/color_matrix_transparent` | 0 | 25.2s |  |
| 93 | `filters/displacement_map` | 0 | 26.2s |  |
| 94 | `filters/displacement_map_scales_with_screen` | 0 | 27.2s |  |
| 95 | `filters/displacement_map_through_applyFilter` | 0 | 26.0s |  |
| 96 | `filters/displacement_map_through_filters` | 0 | 6.0s |  |
| 97 | `filters/drop_shadow` | 0 | 1.1s |  |
| 98 | `filters/drop_shadow_angles` | 0 | 1.0s |  |
| 99 | `filters/drop_shadow_scales_with_screen` | 0 | 18.7s |  |
| 100 | `filters/empty_child_filter_bounds` | 0 | 18.8s |  |
| 101 | `filters/glow` | 0 | 1.0s |  |
| 102 | `filters/glow_pass_scaling` | 0 | 24.3s |  |
| 103 | `filters/glow_with_alpha_strength` | 0 | 19.5s |  |
| 104 | `filters/glow_without_composite_source` | 0 | 1.1s |  |
| 105 | `focus_highlight/focus_highlight_avm1_button` | 6 | 19.2s |  |
| 106 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 24.2s |  |
| 107 | `focus_highlight/focus_highlight_basic` | 0 | 1.5s |  |
| 108 | `focus_highlight/focus_highlight_empty_clip` | 0 | 26.8s |  |
| 109 | `focus_highlight/focus_highlight_move` | 0 | 21.2s |  |
| 110 | `focus_highlight/focus_highlight_render` | 0 | 1.4s |  |
| 111 | `fonts/advance_u16` | 0 | 21.1s |  |
| 112 | `fonts/device-font` | 0 | 2.6s |  |
| 113 | `fonts/duplicate_font` | 0 | 8.4s |  |
| 114 | `fonts/font_lookup_as3` | 0 | 8.4s |  |
| 115 | `fonts/glyph` | 0 | 8.2s |  |
| 116 | `fonts/leading_define_font` | 0 | 25.3s |  |
| 117 | `fonts/leading_device_font` | 0 | 23.4s |  |
| 118 | `fonts/leading_embedded_font` | 0 | 6.4s |  |
| 119 | `gradient_issue_9892` | 0 | 18.1s |  |
| 120 | `gradient_nonsequential_ratios` | 0 | 18.2s |  |
| 121 | `gradient_radial_same_ratios` | 0 | 18.1s |  |
| 122 | `gradient_same_ratios` | 0 | 19.9s |  |
| 123 | `layout/line_vertical_align` | 0 | 25.7s |  |
| 124 | `opaque_background` | 0 | 1.0s |  |
| 125 | `scale_rotation_cache` | 106 | 19.8s |  |
| 126 | `scroll_rect_culling` | 0 | 25.3s |  |
| 127 | `simple_shapes/gradients/focal_radial` | 0 | 1.5s |  |
| 128 | `simple_shapes/gradients/gradients` | 0 | 1.6s |  |
| 129 | `simple_shapes/gradients/radial` | 0 | 1.8s |  |
| 130 | `simple_shapes/gradients/reflect` | 0 | 1.7s |  |
| 131 | `simple_shapes/gradients/repeat` | 0 | 1.7s |  |
| 132 | `simple_shapes/heavy_tesselation` | 0 | 42.0s |  |
| 133 | `simple_shapes/layers` | 0 | 1.0s |  |
| 134 | `simple_shapes/masks` | 0 | 1.0s |  |
| 135 | `simple_shapes/masks_equal_clipdepth` | 0 | 0.8s |  |
| 136 | `simple_shapes/overlaps` | 0 | 1.0s |  |
| 137 | `simple_shapes/scroll_rect_mask` | 0 | 0.2s |  |
| 138 | `simple_shapes/strokes/scale` | 0 | 0.2s |  |
| 139 | `simple_shapes/text_field_mask` | 0 | 0.2s |  |
| 140 | `simple_shapes/winding_rule` | 0 | 0.2s |  |
| 141 | `static_text_offstage` | 0 | 0.2s |  |
| 142 | `text/String_path_variable_button` | 0 | 1.0s |  |
| 143 | `video/colorconversion/h263` | 0 | 19.3s |  |
| 144 | `video/colorconversion/vp6` | 0 | 1.1s |  |
| 145 | `video/colorconversion/vp6a` | 0 | 1.2s |  |
| 146 | `video/deblocking` | 0 | 20.0s |  |
| 147 | `video/h264` | 0 | 24.7s |  |
| 148 | `video/h264_multinalu` | 0 | 24.0s |  |
| 149 | `video/vp6_alphaoffset` | 0 | 18.8s |  |
| 150 | `video/vp6_dispsize` | 0 | 18.9s |  |
| 151 | `video/vp6_inter_frames` | 0 | 19.9s |  |

## Ruffle-Matched Tests

**2 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `edittext/edittext_device_transform_metrics` | 8 | 8 | 6.4s |  |
| 2 | `edittext/edittext_device_transform_negative` | 41 | 41 | 6.4s |  |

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
