# Ruffle Test Results (Filtered)

**Date**: 2026-12-25 16:34 UTC

**Git SHA**: `fb87127078`

**Run Duration**: 10m 58s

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
| 1 | `avm1_beginfill_undefined` | 37 | 1.0s |  |
| 2 | `avm2_button_scroll_rect` | 2 | 1.2s |  |
| 3 | `avm2_fill_u32max` | 28 | 1.2s |  |
| 4 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 1.5s |  |
| 5 | `blend_across_masks_issue_24549` | 0 | 0.7s |  |
| 6 | `blend_modes/add` | 0 | 0.9s |  |
| 7 | `blend_modes/alpha_no_layer` | 0 | 25.8s |  |
| 8 | `blend_modes/darken` | 0 | 1.1s |  |
| 9 | `blend_modes/difference` | 0 | 0.9s |  |
| 10 | `blend_modes/erase_no_layer` | 0 | 0.9s |  |
| 11 | `blend_modes/hardlight` | 0 | 0.9s |  |
| 12 | `blend_modes/invert` | 0 | 0.9s |  |
| 13 | `blend_modes/layer_alpha` | 0 | 1.3s |  |
| 14 | `blend_modes/layer_erase` | 0 | 0.8s |  |
| 15 | `blend_modes/lighten` | 0 | 1.2s |  |
| 16 | `blend_modes/masked_layer_cached_children` | 0 | 1.4s |  |
| 17 | `blend_modes/multiply` | 0 | 1.2s |  |
| 18 | `blend_modes/overlay` | 0 | 1.0s |  |
| 19 | `blend_modes/overlay_onto_stage` | 0 | 0.9s |  |
| 20 | `blend_modes/screen` | 0 | 1.1s |  |
| 21 | `blend_modes/shader_as_mask` | 0 | 3.6s |  |
| 22 | `blend_modes/shader_without_shader` | 1 | 1.3s |  |
| 23 | `blend_modes/subtract` | 0 | 1.0s |  |
| 24 | `bmd_draw_with_msaa_issue_10579` | 0 | 0.9s |  |
| 25 | `cache_as_bitmap/avm1_color` | 0 | 1.1s |  |
| 26 | `cache_as_bitmap/avm2_button` | 0 | 0.9s |  |
| 27 | `cache_as_bitmap/avm2_button_state` | 0 | 0.9s |  |
| 28 | `cache_as_bitmap/bitmap_changed` | 0 | 1.5s |  |
| 29 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 1.5s |  |
| 30 | `cache_as_bitmap/cab_mask_alpha` | 0 | 3.9s |  |
| 31 | `cache_as_bitmap/cab_mask_filters` | 0 | 2.7s |  |
| 32 | `cache_as_bitmap/cab_mask_transform` | 0 | 0.9s |  |
| 33 | `cache_as_bitmap/cab_mask_triangle` | 0 | 2.6s |  |
| 34 | `cache_as_bitmap/children_changed` | 0 | 0.7s |  |
| 35 | `cache_as_bitmap/color_transform` | 0 | 0.6s |  |
| 36 | `cache_as_bitmap/contains_grown_filter` | 0 | 0.6s |  |
| 37 | `cache_as_bitmap/drawing_api` | 0 | 1.2s |  |
| 38 | `cache_as_bitmap/edittext_hscroll` | 1 | 1.1s |  |
| 39 | `cache_as_bitmap/edittext_scroll` | 0 | 1.0s |  |
| 40 | `cache_as_bitmap/edittext_selection` | 0 | 1.1s |  |
| 41 | `cache_as_bitmap/masks` | 0 | 1.9s |  |
| 42 | `cache_as_bitmap/morph` | 0 | 1.0s |  |
| 43 | `cache_as_bitmap/nested_color_transform` | 0 | 1.0s |  |
| 44 | `cache_as_bitmap/nested_matrix` | 0 | 0.8s |  |
| 45 | `cache_as_bitmap/nested_rotation` | 0 | 0.9s |  |
| 46 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 1.3s |  |
| 47 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 1.1s |  |
| 48 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 1.4s |  |
| 49 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 1.1s |  |
| 50 | `cache_as_bitmap/scroll_rect` | 0 | 28.6s |  |
| 51 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 0.9s |  |
| 52 | `cache_as_bitmap/shape_changed` | 0 | 0.9s |  |
| 53 | `cache_as_bitmap/text` | 0 | 0.9s |  |
| 54 | `color_transform_issue_9698` | 0 | 0.6s |  |
| 55 | `define_bits_jpeg2_huge` | 19 | 16.2s |  |
| 56 | `define_bits_lossless2_rgb15` | 0 | 0.6s |  |
| 57 | `definefont4` | 0 | 110.0s |  |
| 58 | `drawing_api/cursor` | 0 | 0.7s |  |
| 59 | `drawing_api/drawing_order` | 0 | 0.6s |  |
| 60 | `drawing_api/fills_and_lines` | 0 | 0.8s |  |
| 61 | `drawing_api/gradient_focal_point` | 0 | 0.7s |  |
| 62 | `drawing_api/lines_in_open_fill` | 0 | 1.0s |  |
| 63 | `edittext/edittext_background_basic` | 0 | 0.9s |  |
| 64 | `edittext/edittext_background_basic_scale2` | 0 | 0.6s |  |
| 65 | `edittext/edittext_border_basic` | 0 | 0.8s |  |
| 66 | `edittext/edittext_border_basic_scale2` | 0 | 0.7s |  |
| 67 | `edittext/edittext_border_filters` | 0 | 0.8s |  |
| 68 | `edittext/edittext_border_transform` | 0 | 1.4s |  |
| 69 | `edittext/edittext_bounds_vs_position` | 0 | 27.9s |  |
| 70 | `edittext/edittext_caret_empty` | 0 | 1.7s |  |
| 71 | `edittext/edittext_caret_multiline` | 0 | 2.1s |  |
| 72 | `edittext/edittext_device_transform_basic` | 24 | 1.4s |  |
| 73 | `edittext/edittext_device_transform_metrics` | 40 | 1.3s |  |
| 74 | `edittext/edittext_device_transform_negative` | 120 | 1.0s |  |
| 75 | `edittext/edittext_device_transform_small_rotation` | 0 | 0.7s |  |
| 76 | `edittext/edittext_device_transform_small_shear` | 0 | 0.8s |  |
| 77 | `edittext/edittext_gutter` | 0 | 1.1s |  |
| 78 | `edittext/edittext_justify` | 0 | 1.6s |  |
| 79 | `edittext/edittext_negative_bounds` | 0 | 0.8s |  |
| 80 | `edittext/edittext_selection_color` | 0 | 2.2s |  |
| 81 | `edittext/edittext_selection_font_size` | 0 | 1.1s |  |
| 82 | `edittext/edittext_selection_leading` | 12 | 1.7s |  |
| 83 | `edittext/edittext_underline` | 0 | 1.7s |  |
| 84 | `edittext/edittext_underline_scale2` | 0 | 0.7s |  |
| 85 | `filters/any_blur_scales_with_screen` | 0 | 0.6s |  |
| 86 | `filters/avm1_convolution_initialization` | 18 | 0.7s |  |
| 87 | `filters/bevel` | 0 | 18.4s |  |
| 88 | `filters/bevel_full` | 0 | 1.2s |  |
| 89 | `filters/bevel_inner` | 0 | 0.8s |  |
| 90 | `filters/bevel_outer` | 0 | 0.9s |  |
| 91 | `filters/blur_fractional` | 0 | 30.4s |  |
| 92 | `filters/blur_pass_scaling` | 0 | 1.0s |  |
| 93 | `filters/blur_quality` | 0 | 1.6s |  |
| 94 | `filters/blur_scales_with_screen` | 0 | 0.8s |  |
| 95 | `filters/blur_size_grows` | 0 | 0.8s |  |
| 96 | `filters/color_matrix` | 0 | 0.8s |  |
| 97 | `filters/color_matrix_transparent` | 0 | 1.8s |  |
| 98 | `filters/displacement_map` | 0 | 1.9s |  |
| 99 | `filters/displacement_map_scales_with_screen` | 0 | 1.8s |  |
| 100 | `filters/displacement_map_through_applyFilter` | 0 | 1.2s |  |
| 101 | `filters/displacement_map_through_filters` | 0 | 0.9s |  |
| 102 | `filters/drop_shadow` | 0 | 0.8s |  |
| 103 | `filters/drop_shadow_angles` | 0 | 29.3s |  |
| 104 | `filters/drop_shadow_scales_with_screen` | 0 | 0.9s |  |
| 105 | `filters/empty_child_filter_bounds` | 0 | 1.1s |  |
| 106 | `filters/glow` | 0 | 1.0s |  |
| 107 | `filters/glow_pass_scaling` | 0 | 1.5s |  |
| 108 | `filters/glow_with_alpha_strength` | 0 | 25.7s |  |
| 109 | `filters/glow_without_composite_source` | 0 | 0.9s |  |
| 110 | `focus_highlight/focus_highlight_avm1_button` | 6 | 1.0s |  |
| 111 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 1.1s |  |
| 112 | `focus_highlight/focus_highlight_basic` | 0 | 1.1s |  |
| 113 | `focus_highlight/focus_highlight_empty_clip` | 0 | 1.0s |  |
| 114 | `focus_highlight/focus_highlight_move` | 0 | 0.8s |  |
| 115 | `focus_highlight/focus_highlight_render` | 0 | 0.8s |  |
| 116 | `fonts/advance_u16` | 0 | 0.6s |  |
| 117 | `fonts/device-font` | 0 | 0.9s |  |
| 118 | `fonts/duplicate_font` | 0 | 45.6s |  |
| 119 | `fonts/font_lookup_as3` | 0 | 1.7s |  |
| 120 | `fonts/glyph` | 0 | 1.5s |  |
| 121 | `fonts/leading_define_font` | 0 | 1.1s |  |
| 122 | `fonts/leading_device_font` | 0 | 1.2s |  |
| 123 | `fonts/leading_embedded_font` | 0 | 1.9s |  |
| 124 | `gradient_issue_9892` | 0 | 1.0s |  |
| 125 | `gradient_nonsequential_ratios` | 0 | 0.8s |  |
| 126 | `gradient_radial_same_ratios` | 0 | 0.8s |  |
| 127 | `gradient_same_ratios` | 0 | 0.7s |  |
| 128 | `layout/line_vertical_align` | 0 | 1.3s |  |
| 129 | `mask_far_translation` | 0 | 0.9s |  |
| 130 | `opaque_background` | 0 | 18.4s |  |
| 131 | `scale_rotation_cache` | 106 | 0.9s |  |
| 132 | `scroll_rect_culling` | 0 | 1.2s |  |
| 133 | `simple_shapes/gradients/focal_radial` | 0 | 1.0s |  |
| 134 | `simple_shapes/gradients/gradients` | 0 | 1.1s |  |
| 135 | `simple_shapes/gradients/radial` | 0 | 1.2s |  |
| 136 | `simple_shapes/gradients/reflect` | 0 | 1.2s |  |
| 137 | `simple_shapes/gradients/repeat` | 0 | 1.2s |  |
| 138 | `simple_shapes/heavy_tesselation` | 0 | 42.7s |  |
| 139 | `simple_shapes/layers` | 0 | 0.8s |  |
| 140 | `simple_shapes/masks` | 0 | 0.8s |  |
| 141 | `simple_shapes/masks_equal_clipdepth` | 0 | 0.6s |  |
| 142 | `simple_shapes/overlaps` | 0 | 0.8s |  |
| 143 | `simple_shapes/scroll_rect_mask` | 0 | 0.7s |  |
| 144 | `simple_shapes/strokes/scale` | 0 | 0.6s |  |
| 145 | `simple_shapes/text_field_mask` | 0 | 0.6s |  |
| 146 | `simple_shapes/winding_rule` | 0 | 0.6s |  |
| 147 | `static_text_offstage` | 0 | 0.7s |  |
| 148 | `text/String_path_variable_button` | 0 | 0.8s |  |
| 149 | `video/colorconversion/h263` | 0 | 0.7s |  |
| 150 | `video/colorconversion/vp6` | 0 | 0.7s |  |
| 151 | `video/colorconversion/vp6a` | 0 | 0.8s |  |
| 152 | `video/deblocking` | 0 | 1.3s |  |
| 153 | `video/h264` | 0 | 46.1s |  |
| 154 | `video/h264_multinalu` | 0 | 1.7s |  |
| 155 | `video/vp6_alphaoffset` | 0 | 28.2s |  |
| 156 | `video/vp6_dispsize` | 0 | 1.0s |  |
| 157 | `video/vp6_inter_frames` | 0 | 2.7s |  |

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
