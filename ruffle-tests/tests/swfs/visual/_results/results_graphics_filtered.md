# Ruffle Test Results (Filtered)

**Date**: 2026-12-25 13:22 UTC

**Git SHA**: `cfe44c85ab`

**Run Duration**: 15m 37s

**Filtered**: 0 tests ignored out of 157 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 157 |
| Passing | **157** (100.0%) |
| Failing | 0 |
| Total expected lines | 415 |
| Matching lines | 415 (100.0%) |
| Mismatched lines | 0 |

## Passing Tests

**157 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `avm1_beginfill_undefined` | 37 | 2.1s |  |
| 2 | `avm2_button_scroll_rect` | 2 | 2.1s |  |
| 3 | `avm2_fill_u32max` | 28 | 2.3s |  |
| 4 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 2.7s |  |
| 5 | `blend_across_masks_issue_24549` | 0 | 1.6s |  |
| 6 | `blend_modes/add` | 0 | 3.2s |  |
| 7 | `blend_modes/alpha_no_layer` | 0 | 31.7s |  |
| 8 | `blend_modes/darken` | 0 | 2.8s |  |
| 9 | `blend_modes/difference` | 0 | 2.6s |  |
| 10 | `blend_modes/erase_no_layer` | 0 | 2.3s |  |
| 11 | `blend_modes/hardlight` | 0 | 2.6s |  |
| 12 | `blend_modes/invert` | 0 | 2.6s |  |
| 13 | `blend_modes/layer_alpha` | 0 | 2.7s |  |
| 14 | `blend_modes/layer_erase` | 0 | 1.9s |  |
| 15 | `blend_modes/lighten` | 0 | 2.1s |  |
| 16 | `blend_modes/masked_layer_cached_children` | 0 | 2.4s |  |
| 17 | `blend_modes/multiply` | 0 | 2.0s |  |
| 18 | `blend_modes/overlay` | 0 | 2.0s |  |
| 19 | `blend_modes/overlay_onto_stage` | 0 | 2.7s |  |
| 20 | `blend_modes/screen` | 0 | 2.6s |  |
| 21 | `blend_modes/shader_as_mask` | 0 | 6.8s |  |
| 22 | `blend_modes/shader_without_shader` | 1 | 3.0s |  |
| 23 | `blend_modes/subtract` | 0 | 2.5s |  |
| 24 | `bmd_draw_with_msaa_issue_10579` | 0 | 2.5s |  |
| 25 | `cache_as_bitmap/avm1_color` | 0 | 2.8s |  |
| 26 | `cache_as_bitmap/avm2_button` | 0 | 2.6s |  |
| 27 | `cache_as_bitmap/avm2_button_state` | 0 | 3.1s |  |
| 28 | `cache_as_bitmap/bitmap_changed` | 0 | 2.8s |  |
| 29 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 3.2s |  |
| 30 | `cache_as_bitmap/cab_mask_alpha` | 0 | 7.5s |  |
| 31 | `cache_as_bitmap/cab_mask_filters` | 0 | 5.2s |  |
| 32 | `cache_as_bitmap/cab_mask_transform` | 0 | 2.3s |  |
| 33 | `cache_as_bitmap/cab_mask_triangle` | 0 | 3.9s |  |
| 34 | `cache_as_bitmap/children_changed` | 0 | 2.1s |  |
| 35 | `cache_as_bitmap/color_transform` | 0 | 1.6s |  |
| 36 | `cache_as_bitmap/contains_grown_filter` | 0 | 1.7s |  |
| 37 | `cache_as_bitmap/drawing_api` | 0 | 2.8s |  |
| 38 | `cache_as_bitmap/edittext_hscroll` | 1 | 2.7s |  |
| 39 | `cache_as_bitmap/edittext_scroll` | 0 | 29.7s |  |
| 40 | `cache_as_bitmap/edittext_selection` | 0 | 2.6s |  |
| 41 | `cache_as_bitmap/masks` | 0 | 4.2s |  |
| 42 | `cache_as_bitmap/morph` | 0 | 2.9s |  |
| 43 | `cache_as_bitmap/nested_color_transform` | 0 | 2.5s |  |
| 44 | `cache_as_bitmap/nested_matrix` | 0 | 2.3s |  |
| 45 | `cache_as_bitmap/nested_rotation` | 0 | 2.5s |  |
| 46 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 3.4s |  |
| 47 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 2.9s |  |
| 48 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 2.5s |  |
| 49 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 2.1s |  |
| 50 | `cache_as_bitmap/scroll_rect` | 0 | 2.3s |  |
| 51 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 2.0s |  |
| 52 | `cache_as_bitmap/shape_changed` | 0 | 1.7s |  |
| 53 | `cache_as_bitmap/text` | 0 | 2.3s |  |
| 54 | `color_transform_issue_9698` | 0 | 3.0s |  |
| 55 | `define_bits_jpeg2_huge` | 19 | 16.6s |  |
| 56 | `define_bits_lossless2_rgb15` | 0 | 1.9s |  |
| 57 | `definefont4` | 0 | 93.4s |  |
| 58 | `drawing_api/cursor` | 0 | 1.7s |  |
| 59 | `drawing_api/drawing_order` | 0 | 1.8s |  |
| 60 | `drawing_api/fills_and_lines` | 0 | 3.4s |  |
| 61 | `drawing_api/gradient_focal_point` | 0 | 1.8s |  |
| 62 | `drawing_api/lines_in_open_fill` | 0 | 2.2s |  |
| 63 | `edittext/edittext_background_basic` | 0 | 2.9s |  |
| 64 | `edittext/edittext_background_basic_scale2` | 0 | 2.5s |  |
| 65 | `edittext/edittext_border_basic` | 0 | 2.7s |  |
| 66 | `edittext/edittext_border_basic_scale2` | 0 | 2.6s |  |
| 67 | `edittext/edittext_border_filters` | 0 | 3.0s |  |
| 68 | `edittext/edittext_border_transform` | 0 | 2.2s |  |
| 69 | `edittext/edittext_bounds_vs_position` | 0 | 19.7s |  |
| 70 | `edittext/edittext_caret_empty` | 0 | 2.3s |  |
| 71 | `edittext/edittext_caret_multiline` | 0 | 2.9s |  |
| 72 | `edittext/edittext_device_transform_basic` | 24 | 3.6s |  |
| 73 | `edittext/edittext_device_transform_metrics` | 40 | 2.6s |  |
| 74 | `edittext/edittext_device_transform_negative` | 120 | 2.4s |  |
| 75 | `edittext/edittext_device_transform_small_rotation` | 0 | 2.0s |  |
| 76 | `edittext/edittext_device_transform_small_shear` | 0 | 2.3s |  |
| 77 | `edittext/edittext_gutter` | 0 | 2.4s |  |
| 78 | `edittext/edittext_justify` | 0 | 4.8s |  |
| 79 | `edittext/edittext_negative_bounds` | 0 | 2.3s |  |
| 80 | `edittext/edittext_selection_color` | 0 | 41.7s |  |
| 81 | `edittext/edittext_selection_font_size` | 0 | 2.8s |  |
| 82 | `edittext/edittext_selection_leading` | 12 | 3.5s |  |
| 83 | `edittext/edittext_underline` | 0 | 5.6s |  |
| 84 | `edittext/edittext_underline_scale2` | 0 | 3.5s |  |
| 85 | `filters/any_blur_scales_with_screen` | 0 | 3.3s |  |
| 86 | `filters/avm1_convolution_initialization` | 18 | 2.7s |  |
| 87 | `filters/bevel` | 0 | 33.2s |  |
| 88 | `filters/bevel_full` | 0 | 4.1s |  |
| 89 | `filters/bevel_inner` | 0 | 2.7s |  |
| 90 | `filters/bevel_outer` | 0 | 2.6s |  |
| 91 | `filters/blur_fractional` | 0 | 32.1s |  |
| 92 | `filters/blur_pass_scaling` | 0 | 2.7s |  |
| 93 | `filters/blur_quality` | 0 | 2.7s |  |
| 94 | `filters/blur_scales_with_screen` | 0 | 1.9s |  |
| 95 | `filters/blur_size_grows` | 0 | 2.0s |  |
| 96 | `filters/color_matrix` | 0 | 1.9s |  |
| 97 | `filters/color_matrix_transparent` | 0 | 2.3s |  |
| 98 | `filters/displacement_map` | 0 | 5.9s |  |
| 99 | `filters/displacement_map_scales_with_screen` | 0 | 3.6s |  |
| 100 | `filters/displacement_map_through_applyFilter` | 0 | 2.5s |  |
| 101 | `filters/displacement_map_through_filters` | 0 | 2.6s |  |
| 102 | `filters/drop_shadow` | 0 | 3.8s |  |
| 103 | `filters/drop_shadow_angles` | 0 | 23.4s |  |
| 104 | `filters/drop_shadow_scales_with_screen` | 0 | 1.9s |  |
| 105 | `filters/empty_child_filter_bounds` | 0 | 2.2s |  |
| 106 | `filters/glow` | 0 | 3.0s |  |
| 107 | `filters/glow_pass_scaling` | 0 | 2.3s |  |
| 108 | `filters/glow_with_alpha_strength` | 0 | 24.4s |  |
| 109 | `filters/glow_without_composite_source` | 0 | 1.9s |  |
| 110 | `focus_highlight/focus_highlight_avm1_button` | 6 | 1.8s |  |
| 111 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 1.9s |  |
| 112 | `focus_highlight/focus_highlight_basic` | 0 | 2.6s |  |
| 113 | `focus_highlight/focus_highlight_empty_clip` | 0 | 2.9s |  |
| 114 | `focus_highlight/focus_highlight_move` | 0 | 2.7s |  |
| 115 | `focus_highlight/focus_highlight_render` | 0 | 4.1s |  |
| 116 | `fonts/advance_u16` | 0 | 2.8s |  |
| 117 | `fonts/device-font` | 0 | 4.0s |  |
| 118 | `fonts/duplicate_font` | 0 | 31.5s |  |
| 119 | `fonts/font_lookup_as3` | 0 | 2.4s |  |
| 120 | `fonts/glyph` | 0 | 1.9s |  |
| 121 | `fonts/leading_define_font` | 0 | 1.8s |  |
| 122 | `fonts/leading_device_font` | 0 | 2.0s |  |
| 123 | `fonts/leading_embedded_font` | 0 | 3.2s |  |
| 124 | `gradient_issue_9892` | 0 | 2.8s |  |
| 125 | `gradient_nonsequential_ratios` | 0 | 2.4s |  |
| 126 | `gradient_radial_same_ratios` | 0 | 2.4s |  |
| 127 | `gradient_same_ratios` | 0 | 2.2s |  |
| 128 | `layout/line_vertical_align` | 0 | 3.1s |  |
| 129 | `mask_far_translation` | 0 | 2.6s |  |
| 130 | `opaque_background` | 0 | 25.0s |  |
| 131 | `scale_rotation_cache` | 106 | 2.5s |  |
| 132 | `scroll_rect_culling` | 0 | 4.8s |  |
| 133 | `simple_shapes/gradients/focal_radial` | 0 | 2.4s |  |
| 134 | `simple_shapes/gradients/gradients` | 0 | 2.4s |  |
| 135 | `simple_shapes/gradients/radial` | 0 | 2.6s |  |
| 136 | `simple_shapes/gradients/reflect` | 0 | 2.5s |  |
| 137 | `simple_shapes/gradients/repeat` | 0 | 2.5s |  |
| 138 | `simple_shapes/heavy_tesselation` | 0 | 63.3s |  |
| 139 | `simple_shapes/layers` | 0 | 2.3s |  |
| 140 | `simple_shapes/masks` | 0 | 3.6s |  |
| 141 | `simple_shapes/masks_equal_clipdepth` | 0 | 2.1s |  |
| 142 | `simple_shapes/overlaps` | 0 | 2.2s |  |
| 143 | `simple_shapes/scroll_rect_mask` | 0 | 2.1s |  |
| 144 | `simple_shapes/strokes/scale` | 0 | 5.6s |  |
| 145 | `simple_shapes/text_field_mask` | 0 | 2.0s |  |
| 146 | `simple_shapes/winding_rule` | 0 | 2.0s |  |
| 147 | `static_text_offstage` | 0 | 4.1s |  |
| 148 | `text/String_path_variable_button` | 0 | 4.3s |  |
| 149 | `video/colorconversion/h263` | 0 | 5.2s |  |
| 150 | `video/colorconversion/vp6` | 0 | 2.7s |  |
| 151 | `video/colorconversion/vp6a` | 0 | 3.1s |  |
| 152 | `video/deblocking` | 0 | 4.8s |  |
| 153 | `video/h264` | 0 | 43.3s |  |
| 154 | `video/h264_multinalu` | 0 | 2.7s |  |
| 155 | `video/vp6_alphaoffset` | 0 | 24.1s |  |
| 156 | `video/vp6_dispsize` | 0 | 2.2s |  |
| 157 | `video/vp6_inter_frames` | 0 | 4.3s |  |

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
