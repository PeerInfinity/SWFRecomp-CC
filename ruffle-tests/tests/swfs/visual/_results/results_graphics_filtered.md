# Ruffle Test Results (Filtered)

**Date**: 2026-12-23 21:13 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 49m 30s

**Filtered**: 0 tests ignored out of 157 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 157 |
| Passing | **153** (97.5%) |
| Ruffle-matched | 2 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **155** (98.7%) |
| Failing | 2 |
| Total expected lines | 415 |
| Matching lines | 336 (81.0%) |
| Mismatched lines | 79 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 2 | 100.0% |

## Passing Tests

**153 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `avm2_button_scroll_rect` | 2 | 34.0s |  |
| 2 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 10.8s |  |
| 3 | `blend_across_masks_issue_24549` | 0 | 25.9s |  |
| 4 | `blend_modes/add` | 0 | 26.4s |  |
| 5 | `blend_modes/alpha_no_layer` | 0 | 20.3s |  |
| 6 | `blend_modes/darken` | 0 | 2.1s |  |
| 7 | `blend_modes/difference` | 0 | 1.9s |  |
| 8 | `blend_modes/erase_no_layer` | 0 | 1.8s |  |
| 9 | `blend_modes/hardlight` | 0 | 1.9s |  |
| 10 | `blend_modes/invert` | 0 | 1.9s |  |
| 11 | `blend_modes/layer_alpha` | 0 | 2.1s |  |
| 12 | `blend_modes/layer_erase` | 0 | 1.3s |  |
| 13 | `blend_modes/lighten` | 0 | 2.0s |  |
| 14 | `blend_modes/masked_layer_cached_children` | 0 | 25.3s |  |
| 15 | `blend_modes/multiply` | 0 | 2.0s |  |
| 16 | `blend_modes/overlay` | 0 | 1.9s |  |
| 17 | `blend_modes/overlay_onto_stage` | 0 | 2.6s |  |
| 18 | `blend_modes/screen` | 0 | 22.0s |  |
| 19 | `blend_modes/shader_as_mask` | 0 | 30.9s |  |
| 20 | `blend_modes/shader_without_shader` | 1 | 27.8s |  |
| 21 | `blend_modes/subtract` | 0 | 2.7s |  |
| 22 | `bmd_draw_with_msaa_issue_10579` | 0 | 22.2s |  |
| 23 | `cache_as_bitmap/avm1_color` | 0 | 26.9s |  |
| 24 | `cache_as_bitmap/avm2_button` | 0 | 26.8s |  |
| 25 | `cache_as_bitmap/avm2_button_state` | 0 | 27.1s |  |
| 26 | `cache_as_bitmap/bitmap_changed` | 0 | 34.7s |  |
| 27 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 34.7s |  |
| 28 | `cache_as_bitmap/cab_mask_alpha` | 0 | 37.6s |  |
| 29 | `cache_as_bitmap/cab_mask_filters` | 0 | 27.2s |  |
| 30 | `cache_as_bitmap/cab_mask_transform` | 0 | 25.7s |  |
| 31 | `cache_as_bitmap/cab_mask_triangle` | 0 | 8.7s |  |
| 32 | `cache_as_bitmap/children_changed` | 0 | 1.8s |  |
| 33 | `cache_as_bitmap/color_transform` | 0 | 19.6s |  |
| 34 | `cache_as_bitmap/contains_grown_filter` | 0 | 19.8s |  |
| 35 | `cache_as_bitmap/drawing_api` | 0 | 2.6s |  |
| 36 | `cache_as_bitmap/edittext_hscroll` | 1 | 26.4s |  |
| 37 | `cache_as_bitmap/edittext_scroll` | 0 | 26.3s |  |
| 38 | `cache_as_bitmap/edittext_selection` | 0 | 26.1s |  |
| 39 | `cache_as_bitmap/masks` | 0 | 11.3s |  |
| 40 | `cache_as_bitmap/morph` | 0 | 25.9s |  |
| 41 | `cache_as_bitmap/nested_color_transform` | 0 | 28.5s |  |
| 42 | `cache_as_bitmap/nested_matrix` | 0 | 3.0s |  |
| 43 | `cache_as_bitmap/nested_rotation` | 0 | 3.2s |  |
| 44 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 36.9s |  |
| 45 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 10.9s |  |
| 46 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 26.4s |  |
| 47 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 7.3s |  |
| 48 | `cache_as_bitmap/scroll_rect` | 0 | 20.8s |  |
| 49 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 20.5s |  |
| 50 | `cache_as_bitmap/shape_changed` | 0 | 1.9s |  |
| 51 | `cache_as_bitmap/text` | 0 | 18.2s |  |
| 52 | `color_transform_issue_9698` | 0 | 21.9s |  |
| 53 | `define_bits_jpeg2_huge` | 19 | 21.0s |  |
| 54 | `define_bits_lossless2_rgb15` | 0 | 1.9s |  |
| 55 | `definefont4` | 0 | 79.6s |  |
| 56 | `drawing_api/cursor` | 0 | 27.1s |  |
| 57 | `drawing_api/drawing_order` | 0 | 27.0s |  |
| 58 | `drawing_api/fills_and_lines` | 0 | 3.3s |  |
| 59 | `drawing_api/gradient_focal_point` | 0 | 27.1s |  |
| 60 | `drawing_api/lines_in_open_fill` | 0 | 35.0s |  |
| 61 | `edittext/edittext_background_basic` | 0 | 26.6s |  |
| 62 | `edittext/edittext_background_basic_scale2` | 0 | 26.1s |  |
| 63 | `edittext/edittext_border_basic` | 0 | 2.6s |  |
| 64 | `edittext/edittext_border_basic_scale2` | 0 | 2.4s |  |
| 65 | `edittext/edittext_border_filters` | 0 | 2.7s |  |
| 66 | `edittext/edittext_border_transform` | 0 | 23.5s |  |
| 67 | `edittext/edittext_bounds_vs_position` | 0 | 22.6s |  |
| 68 | `edittext/edittext_caret_empty` | 0 | 23.4s |  |
| 69 | `edittext/edittext_caret_multiline` | 0 | 30.0s |  |
| 70 | `edittext/edittext_device_transform_basic` | 24 | 29.6s |  |
| 71 | `edittext/edittext_device_transform_small_rotation` | 0 | 26.5s |  |
| 72 | `edittext/edittext_device_transform_small_shear` | 0 | 26.8s |  |
| 73 | `edittext/edittext_gutter` | 0 | 34.2s |  |
| 74 | `edittext/edittext_justify` | 0 | 25.7s |  |
| 75 | `edittext/edittext_negative_bounds` | 0 | 1.7s |  |
| 76 | `edittext/edittext_selection_color` | 0 | 32.4s |  |
| 77 | `edittext/edittext_selection_font_size` | 0 | 20.6s |  |
| 78 | `edittext/edittext_selection_leading` | 12 | 26.0s |  |
| 79 | `edittext/edittext_underline` | 0 | 35.6s |  |
| 80 | `edittext/edittext_underline_scale2` | 0 | 35.9s |  |
| 81 | `filters/any_blur_scales_with_screen` | 0 | 25.9s |  |
| 82 | `filters/avm1_convolution_initialization` | 18 | 2.5s |  |
| 83 | `filters/bevel` | 0 | 27.1s |  |
| 84 | `filters/bevel_full` | 0 | 19.4s |  |
| 85 | `filters/bevel_inner` | 0 | 3.0s |  |
| 86 | `filters/bevel_outer` | 0 | 3.3s |  |
| 87 | `filters/blur_fractional` | 0 | 21.9s |  |
| 88 | `filters/blur_pass_scaling` | 0 | 25.0s |  |
| 89 | `filters/blur_quality` | 0 | 27.7s |  |
| 90 | `filters/blur_scales_with_screen` | 0 | 21.0s |  |
| 91 | `filters/blur_size_grows` | 0 | 21.4s |  |
| 92 | `filters/color_matrix` | 0 | 1.9s |  |
| 93 | `filters/color_matrix_transparent` | 0 | 26.9s |  |
| 94 | `filters/displacement_map` | 0 | 35.1s |  |
| 95 | `filters/displacement_map_scales_with_screen` | 0 | 36.1s |  |
| 96 | `filters/displacement_map_through_applyFilter` | 0 | 33.8s |  |
| 97 | `filters/displacement_map_through_filters` | 0 | 10.1s |  |
| 98 | `filters/drop_shadow` | 0 | 26.2s |  |
| 99 | `filters/drop_shadow_angles` | 0 | 2.5s |  |
| 100 | `filters/drop_shadow_scales_with_screen` | 0 | 16.8s |  |
| 101 | `filters/empty_child_filter_bounds` | 0 | 18.6s |  |
| 102 | `filters/glow` | 0 | 2.6s |  |
| 103 | `filters/glow_pass_scaling` | 0 | 24.8s |  |
| 104 | `filters/glow_with_alpha_strength` | 0 | 22.4s |  |
| 105 | `filters/glow_without_composite_source` | 0 | 20.1s |  |
| 106 | `focus_highlight/focus_highlight_avm1_button` | 6 | 19.4s |  |
| 107 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 25.7s |  |
| 108 | `focus_highlight/focus_highlight_basic` | 0 | 3.1s |  |
| 109 | `focus_highlight/focus_highlight_empty_clip` | 0 | 28.7s |  |
| 110 | `focus_highlight/focus_highlight_move` | 0 | 22.4s |  |
| 111 | `focus_highlight/focus_highlight_render` | 0 | 23.4s |  |
| 112 | `fonts/advance_u16` | 0 | 22.2s |  |
| 113 | `fonts/device-font` | 0 | 29.2s |  |
| 114 | `fonts/duplicate_font` | 0 | 33.0s |  |
| 115 | `fonts/font_lookup_as3` | 0 | 9.2s |  |
| 116 | `fonts/glyph` | 0 | 9.0s |  |
| 117 | `fonts/leading_define_font` | 0 | 22.2s |  |
| 118 | `fonts/leading_device_font` | 0 | 8.4s |  |
| 119 | `fonts/leading_embedded_font` | 0 | 27.9s |  |
| 120 | `gradient_issue_9892` | 0 | 21.2s |  |
| 121 | `gradient_nonsequential_ratios` | 0 | 20.7s |  |
| 122 | `gradient_radial_same_ratios` | 0 | 20.7s |  |
| 123 | `gradient_same_ratios` | 0 | 2.1s |  |
| 124 | `layout/line_vertical_align` | 0 | 26.3s |  |
| 125 | `mask_far_translation` | 0 | 25.8s |  |
| 126 | `opaque_background` | 0 | 20.1s |  |
| 127 | `scale_rotation_cache` | 106 | 20.5s |  |
| 128 | `scroll_rect_culling` | 0 | 26.6s |  |
| 129 | `simple_shapes/gradients/focal_radial` | 0 | 20.7s |  |
| 130 | `simple_shapes/gradients/gradients` | 0 | 2.0s |  |
| 131 | `simple_shapes/gradients/radial` | 0 | 2.1s |  |
| 132 | `simple_shapes/gradients/reflect` | 0 | 2.1s |  |
| 133 | `simple_shapes/gradients/repeat` | 0 | 2.1s |  |
| 134 | `simple_shapes/heavy_tesselation` | 0 | 50.8s |  |
| 135 | `simple_shapes/layers` | 0 | 19.9s |  |
| 136 | `simple_shapes/masks` | 0 | 1.8s |  |
| 137 | `simple_shapes/masks_equal_clipdepth` | 0 | 1.6s |  |
| 138 | `simple_shapes/overlaps` | 0 | 1.8s |  |
| 139 | `simple_shapes/scroll_rect_mask` | 0 | 2.4s |  |
| 140 | `simple_shapes/strokes/scale` | 0 | 2.0s |  |
| 141 | `simple_shapes/text_field_mask` | 0 | 2.0s |  |
| 142 | `simple_shapes/winding_rule` | 0 | 17.6s |  |
| 143 | `static_text_offstage` | 0 | 18.1s |  |
| 144 | `text/String_path_variable_button` | 0 | 25.0s |  |
| 145 | `video/colorconversion/h263` | 0 | 20.7s |  |
| 146 | `video/colorconversion/vp6` | 0 | 2.2s |  |
| 147 | `video/colorconversion/vp6a` | 0 | 2.5s |  |
| 148 | `video/deblocking` | 0 | 21.4s |  |
| 149 | `video/h264` | 0 | 37.8s |  |
| 150 | `video/h264_multinalu` | 0 | 31.0s |  |
| 151 | `video/vp6_alphaoffset` | 0 | 23.8s |  |
| 152 | `video/vp6_dispsize` | 0 | 23.0s |  |
| 153 | `video/vp6_inter_frames` | 0 | 25.2s |  |

## Ruffle-Matched Tests

**2 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `edittext/edittext_device_transform_metrics` | 8 | 8 | 34.5s |  |
| 2 | `edittext/edittext_device_transform_negative` | 41 | 41 | 10.3s |  |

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
