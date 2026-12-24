# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 03:37 UTC

**Git SHA**: `662097b285`

**Run Duration**: 41m 42s

**Filtered**: 0 tests ignored out of 157 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 157 |
| Passing | **155** (98.7%) |
| Ruffle-matched | 2 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **157** (100.0%) |
| Failing | 0 |
| Total expected lines | 415 |
| Matching lines | 366 (88.2%) |
| Mismatched lines | 49 |

## Passing Tests

**155 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `avm1_beginfill_undefined` | 37 | 20.6s |  |
| 2 | `avm2_button_scroll_rect` | 2 | 25.5s |  |
| 3 | `avm2_fill_u32max` | 28 | 25.3s |  |
| 4 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 6.6s |  |
| 5 | `blend_across_masks_issue_24549` | 0 | 0.9s |  |
| 6 | `blend_modes/add` | 0 | 1.2s |  |
| 7 | `blend_modes/alpha_no_layer` | 0 | 1.8s |  |
| 8 | `blend_modes/darken` | 0 | 1.7s |  |
| 9 | `blend_modes/difference` | 0 | 1.4s |  |
| 10 | `blend_modes/erase_no_layer` | 0 | 1.3s |  |
| 11 | `blend_modes/hardlight` | 0 | 1.4s |  |
| 12 | `blend_modes/invert` | 0 | 1.4s |  |
| 13 | `blend_modes/layer_alpha` | 0 | 1.8s |  |
| 14 | `blend_modes/layer_erase` | 0 | 0.7s |  |
| 15 | `blend_modes/lighten` | 0 | 1.7s |  |
| 16 | `blend_modes/masked_layer_cached_children` | 0 | 32.9s |  |
| 17 | `blend_modes/multiply` | 0 | 1.8s |  |
| 18 | `blend_modes/overlay` | 0 | 1.5s |  |
| 19 | `blend_modes/overlay_onto_stage` | 0 | 1.4s |  |
| 20 | `blend_modes/screen` | 0 | 1.7s |  |
| 21 | `blend_modes/shader_as_mask` | 0 | 35.4s |  |
| 22 | `blend_modes/shader_without_shader` | 1 | 33.3s |  |
| 23 | `blend_modes/subtract` | 0 | 1.6s |  |
| 24 | `bmd_draw_with_msaa_issue_10579` | 0 | 26.3s |  |
| 25 | `cache_as_bitmap/avm1_color` | 0 | 26.0s |  |
| 26 | `cache_as_bitmap/avm2_button` | 0 | 25.9s |  |
| 27 | `cache_as_bitmap/avm2_button_state` | 0 | 25.7s |  |
| 28 | `cache_as_bitmap/bitmap_changed` | 0 | 33.2s |  |
| 29 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 33.0s |  |
| 30 | `cache_as_bitmap/cab_mask_alpha` | 0 | 35.1s |  |
| 31 | `cache_as_bitmap/cab_mask_filters` | 0 | 27.2s |  |
| 32 | `cache_as_bitmap/cab_mask_transform` | 0 | 25.9s |  |
| 33 | `cache_as_bitmap/cab_mask_triangle` | 0 | 7.7s |  |
| 34 | `cache_as_bitmap/children_changed` | 0 | 1.0s |  |
| 35 | `cache_as_bitmap/color_transform` | 0 | 1.0s |  |
| 36 | `cache_as_bitmap/contains_grown_filter` | 0 | 20.1s |  |
| 37 | `cache_as_bitmap/drawing_api` | 0 | 1.1s |  |
| 38 | `cache_as_bitmap/edittext_hscroll` | 1 | 16.4s |  |
| 39 | `cache_as_bitmap/edittext_scroll` | 0 | 16.0s |  |
| 40 | `cache_as_bitmap/edittext_selection` | 0 | 16.1s |  |
| 41 | `cache_as_bitmap/masks` | 0 | 5.7s |  |
| 42 | `cache_as_bitmap/morph` | 0 | 1.0s |  |
| 43 | `cache_as_bitmap/nested_color_transform` | 0 | 1.1s |  |
| 44 | `cache_as_bitmap/nested_matrix` | 0 | 1.1s |  |
| 45 | `cache_as_bitmap/nested_rotation` | 0 | 1.1s |  |
| 46 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 22.8s |  |
| 47 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 6.0s |  |
| 48 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 25.3s |  |
| 49 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 6.0s |  |
| 50 | `cache_as_bitmap/scroll_rect` | 0 | 1.0s |  |
| 51 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 20.1s |  |
| 52 | `cache_as_bitmap/shape_changed` | 0 | 1.0s |  |
| 53 | `cache_as_bitmap/text` | 0 | 25.8s |  |
| 54 | `color_transform_issue_9698` | 0 | 25.4s |  |
| 55 | `define_bits_jpeg2_huge` | 19 | 26.5s |  |
| 56 | `define_bits_lossless2_rgb15` | 0 | 1.5s |  |
| 57 | `definefont4` | 0 | 114.4s |  |
| 58 | `drawing_api/cursor` | 0 | 1.6s |  |
| 59 | `drawing_api/drawing_order` | 0 | 30.1s |  |
| 60 | `drawing_api/fills_and_lines` | 0 | 2.1s |  |
| 61 | `drawing_api/gradient_focal_point` | 0 | 30.6s |  |
| 62 | `drawing_api/lines_in_open_fill` | 0 | 39.3s |  |
| 63 | `edittext/edittext_background_basic` | 0 | 19.6s |  |
| 64 | `edittext/edittext_background_basic_scale2` | 0 | 19.3s |  |
| 65 | `edittext/edittext_border_basic` | 0 | 1.0s |  |
| 66 | `edittext/edittext_border_basic_scale2` | 0 | 0.7s |  |
| 67 | `edittext/edittext_border_filters` | 0 | 0.9s |  |
| 68 | `edittext/edittext_border_transform` | 0 | 27.1s |  |
| 69 | `edittext/edittext_bounds_vs_position` | 0 | 26.2s |  |
| 70 | `edittext/edittext_caret_empty` | 0 | 27.1s |  |
| 71 | `edittext/edittext_caret_multiline` | 0 | 34.7s |  |
| 72 | `edittext/edittext_device_transform_basic` | 24 | 33.8s |  |
| 73 | `edittext/edittext_device_transform_small_rotation` | 0 | 27.3s |  |
| 74 | `edittext/edittext_device_transform_small_shear` | 0 | 1.9s |  |
| 75 | `edittext/edittext_gutter` | 0 | 34.5s |  |
| 76 | `edittext/edittext_justify` | 0 | 29.1s |  |
| 77 | `edittext/edittext_negative_bounds` | 0 | 1.5s |  |
| 78 | `edittext/edittext_selection_color` | 0 | 32.2s |  |
| 79 | `edittext/edittext_selection_font_size` | 0 | 23.7s |  |
| 80 | `edittext/edittext_selection_leading` | 12 | 34.0s |  |
| 81 | `edittext/edittext_underline` | 0 | 27.8s |  |
| 82 | `edittext/edittext_underline_scale2` | 0 | 29.4s |  |
| 83 | `filters/any_blur_scales_with_screen` | 0 | 21.9s |  |
| 84 | `filters/avm1_convolution_initialization` | 18 | 22.2s |  |
| 85 | `filters/bevel` | 0 | 22.5s |  |
| 86 | `filters/bevel_full` | 0 | 27.2s |  |
| 87 | `filters/bevel_inner` | 0 | 1.8s |  |
| 88 | `filters/bevel_outer` | 0 | 1.9s |  |
| 89 | `filters/blur_fractional` | 0 | 33.5s |  |
| 90 | `filters/blur_pass_scaling` | 0 | 34.3s |  |
| 91 | `filters/blur_quality` | 0 | 34.4s |  |
| 92 | `filters/blur_scales_with_screen` | 0 | 27.5s |  |
| 93 | `filters/blur_size_grows` | 0 | 1.6s |  |
| 94 | `filters/color_matrix` | 0 | 1.6s |  |
| 95 | `filters/color_matrix_transparent` | 0 | 34.7s |  |
| 96 | `filters/displacement_map` | 0 | 29.3s |  |
| 97 | `filters/displacement_map_scales_with_screen` | 0 | 31.3s |  |
| 98 | `filters/displacement_map_through_applyFilter` | 0 | 28.9s |  |
| 99 | `filters/displacement_map_through_filters` | 0 | 7.8s |  |
| 100 | `filters/drop_shadow` | 0 | 2.0s |  |
| 101 | `filters/drop_shadow_angles` | 0 | 1.0s |  |
| 102 | `filters/drop_shadow_scales_with_screen` | 0 | 19.2s |  |
| 103 | `filters/empty_child_filter_bounds` | 0 | 19.5s |  |
| 104 | `filters/glow` | 0 | 1.0s |  |
| 105 | `filters/glow_pass_scaling` | 0 | 24.4s |  |
| 106 | `filters/glow_with_alpha_strength` | 0 | 21.9s |  |
| 107 | `filters/glow_without_composite_source` | 0 | 1.4s |  |
| 108 | `focus_highlight/focus_highlight_avm1_button` | 6 | 22.1s |  |
| 109 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 26.8s |  |
| 110 | `focus_highlight/focus_highlight_basic` | 0 | 1.6s |  |
| 111 | `focus_highlight/focus_highlight_empty_clip` | 0 | 30.5s |  |
| 112 | `focus_highlight/focus_highlight_move` | 0 | 24.1s |  |
| 113 | `focus_highlight/focus_highlight_render` | 0 | 1.5s |  |
| 114 | `fonts/advance_u16` | 0 | 23.9s |  |
| 115 | `fonts/device-font` | 0 | 7.7s |  |
| 116 | `fonts/duplicate_font` | 0 | 6.5s |  |
| 117 | `fonts/font_lookup_as3` | 0 | 6.2s |  |
| 118 | `fonts/glyph` | 0 | 6.2s |  |
| 119 | `fonts/leading_define_font` | 0 | 18.4s |  |
| 120 | `fonts/leading_device_font` | 0 | 23.7s |  |
| 121 | `fonts/leading_embedded_font` | 0 | 6.5s |  |
| 122 | `gradient_issue_9892` | 0 | 19.8s |  |
| 123 | `gradient_nonsequential_ratios` | 0 | 19.6s |  |
| 124 | `gradient_radial_same_ratios` | 0 | 19.9s |  |
| 125 | `gradient_same_ratios` | 0 | 0.9s |  |
| 126 | `layout/line_vertical_align` | 0 | 26.1s |  |
| 127 | `mask_far_translation` | 0 | 25.9s |  |
| 128 | `opaque_background` | 0 | 1.0s |  |
| 129 | `scale_rotation_cache` | 106 | 20.6s |  |
| 130 | `scroll_rect_culling` | 0 | 26.0s |  |
| 131 | `simple_shapes/gradients/focal_radial` | 0 | 1.2s |  |
| 132 | `simple_shapes/gradients/gradients` | 0 | 1.2s |  |
| 133 | `simple_shapes/gradients/radial` | 0 | 1.4s |  |
| 134 | `simple_shapes/gradients/reflect` | 0 | 1.3s |  |
| 135 | `simple_shapes/gradients/repeat` | 0 | 1.3s |  |
| 136 | `simple_shapes/heavy_tesselation` | 0 | 65.3s |  |
| 137 | `simple_shapes/layers` | 0 | 1.4s |  |
| 138 | `simple_shapes/masks` | 0 | 1.5s |  |
| 139 | `simple_shapes/masks_equal_clipdepth` | 0 | 1.1s |  |
| 140 | `simple_shapes/overlaps` | 0 | 1.4s |  |
| 141 | `simple_shapes/scroll_rect_mask` | 0 | 1.0s |  |
| 142 | `simple_shapes/strokes/scale` | 0 | 0.9s |  |
| 143 | `simple_shapes/text_field_mask` | 0 | 1.0s |  |
| 144 | `simple_shapes/winding_rule` | 0 | 17.1s |  |
| 145 | `static_text_offstage` | 0 | 16.7s |  |
| 146 | `text/String_path_variable_button` | 0 | 1.1s |  |
| 147 | `video/colorconversion/h263` | 0 | 19.9s |  |
| 148 | `video/colorconversion/vp6` | 0 | 1.1s |  |
| 149 | `video/colorconversion/vp6a` | 0 | 1.2s |  |
| 150 | `video/deblocking` | 0 | 20.6s |  |
| 151 | `video/h264` | 0 | 25.8s |  |
| 152 | `video/h264_multinalu` | 0 | 25.1s |  |
| 153 | `video/vp6_alphaoffset` | 0 | 19.6s |  |
| 154 | `video/vp6_dispsize` | 0 | 20.4s |  |
| 155 | `video/vp6_inter_frames` | 0 | 21.1s |  |

## Ruffle-Matched Tests

**2 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `edittext/edittext_device_transform_metrics` | 8 | 8 | 36.5s |  |
| 2 | `edittext/edittext_device_transform_negative` | 41 | 41 | 9.3s |  |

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
