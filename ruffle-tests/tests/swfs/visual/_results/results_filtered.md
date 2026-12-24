# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 23:14 UTC

**Git SHA**: `b2dad80831`

**Run Duration**: 38m 40s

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
| 1 | `avm1_beginfill_undefined` | 37 | 21.3s |  |
| 2 | `avm2_button_scroll_rect` | 2 | 21.9s |  |
| 3 | `avm2_fill_u32max` | 28 | 22.1s |  |
| 4 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 2.2s |  |
| 5 | `blend_across_masks_issue_24549` | 0 | 20.9s |  |
| 6 | `blend_modes/add` | 0 | 1.2s |  |
| 7 | `blend_modes/alpha_no_layer` | 0 | 1.1s |  |
| 8 | `blend_modes/darken` | 0 | 1.2s |  |
| 9 | `blend_modes/difference` | 0 | 1.2s |  |
| 10 | `blend_modes/erase_no_layer` | 0 | 1.1s |  |
| 11 | `blend_modes/hardlight` | 0 | 1.1s |  |
| 12 | `blend_modes/invert` | 0 | 1.1s |  |
| 13 | `blend_modes/layer_alpha` | 0 | 1.6s |  |
| 14 | `blend_modes/layer_erase` | 0 | 0.6s |  |
| 15 | `blend_modes/lighten` | 0 | 1.5s |  |
| 16 | `blend_modes/masked_layer_cached_children` | 0 | 23.4s |  |
| 17 | `blend_modes/multiply` | 0 | 1.6s |  |
| 18 | `blend_modes/overlay` | 0 | 1.5s |  |
| 19 | `blend_modes/overlay_onto_stage` | 0 | 1.3s |  |
| 20 | `blend_modes/screen` | 0 | 1.6s |  |
| 21 | `blend_modes/shader_as_mask` | 0 | 24.9s |  |
| 22 | `blend_modes/shader_without_shader` | 1 | 23.1s |  |
| 23 | `blend_modes/subtract` | 0 | 1.5s |  |
| 24 | `bmd_draw_with_msaa_issue_10579` | 0 | 1.5s |  |
| 25 | `cache_as_bitmap/avm1_color` | 0 | 20.8s |  |
| 26 | `cache_as_bitmap/avm2_button` | 0 | 20.8s |  |
| 27 | `cache_as_bitmap/avm2_button_state` | 0 | 20.9s |  |
| 28 | `cache_as_bitmap/bitmap_changed` | 0 | 22.1s |  |
| 29 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 22.0s |  |
| 30 | `cache_as_bitmap/cab_mask_alpha` | 0 | 23.7s |  |
| 31 | `cache_as_bitmap/cab_mask_filters` | 0 | 30.5s |  |
| 32 | `cache_as_bitmap/cab_mask_transform` | 0 | 28.7s |  |
| 33 | `cache_as_bitmap/cab_mask_triangle` | 0 | 5.0s |  |
| 34 | `cache_as_bitmap/children_changed` | 0 | 1.6s |  |
| 35 | `cache_as_bitmap/color_transform` | 0 | 27.5s |  |
| 36 | `cache_as_bitmap/contains_grown_filter` | 0 | 27.5s |  |
| 37 | `cache_as_bitmap/drawing_api` | 0 | 1.3s |  |
| 38 | `cache_as_bitmap/edittext_hscroll` | 1 | 24.2s |  |
| 39 | `cache_as_bitmap/edittext_scroll` | 0 | 24.3s |  |
| 40 | `cache_as_bitmap/edittext_selection` | 0 | 24.6s |  |
| 41 | `cache_as_bitmap/masks` | 0 | 2.4s |  |
| 42 | `cache_as_bitmap/morph` | 0 | 24.6s |  |
| 43 | `cache_as_bitmap/nested_color_transform` | 0 | 1.5s |  |
| 44 | `cache_as_bitmap/nested_matrix` | 0 | 1.3s |  |
| 45 | `cache_as_bitmap/nested_rotation` | 0 | 1.4s |  |
| 46 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 23.2s |  |
| 47 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 2.4s |  |
| 48 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 28.1s |  |
| 49 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 2.8s |  |
| 50 | `cache_as_bitmap/scroll_rect` | 0 | 1.6s |  |
| 51 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 26.6s |  |
| 52 | `cache_as_bitmap/shape_changed` | 0 | 1.6s |  |
| 53 | `cache_as_bitmap/text` | 0 | 1.5s |  |
| 54 | `color_transform_issue_9698` | 0 | 22.3s |  |
| 55 | `define_bits_jpeg2_huge` | 19 | 18.6s |  |
| 56 | `define_bits_lossless2_rgb15` | 0 | 1.4s |  |
| 57 | `definefont4` | 0 | 94.2s |  |
| 58 | `drawing_api/cursor` | 0 | 16.6s |  |
| 59 | `drawing_api/drawing_order` | 0 | 16.9s |  |
| 60 | `drawing_api/fills_and_lines` | 0 | 1.2s |  |
| 61 | `drawing_api/gradient_focal_point` | 0 | 16.6s |  |
| 62 | `drawing_api/lines_in_open_fill` | 0 | 17.9s |  |
| 63 | `edittext/edittext_background_basic` | 0 | 1.4s |  |
| 64 | `edittext/edittext_background_basic_scale2` | 0 | 21.4s |  |
| 65 | `edittext/edittext_border_basic` | 0 | 1.3s |  |
| 66 | `edittext/edittext_border_basic_scale2` | 0 | 1.0s |  |
| 67 | `edittext/edittext_border_filters` | 0 | 1.2s |  |
| 68 | `edittext/edittext_border_transform` | 0 | 21.3s |  |
| 69 | `edittext/edittext_bounds_vs_position` | 0 | 20.7s |  |
| 70 | `edittext/edittext_caret_empty` | 0 | 21.1s |  |
| 71 | `edittext/edittext_caret_multiline` | 0 | 22.2s |  |
| 72 | `edittext/edittext_device_transform_basic` | 24 | 22.1s |  |
| 73 | `edittext/edittext_device_transform_metrics` | 40 | 30.9s |  |
| 74 | `edittext/edittext_device_transform_negative` | 120 | 3.0s |  |
| 75 | `edittext/edittext_device_transform_small_rotation` | 0 | 1.6s |  |
| 76 | `edittext/edittext_device_transform_small_shear` | 0 | 1.8s |  |
| 77 | `edittext/edittext_gutter` | 0 | 31.2s |  |
| 78 | `edittext/edittext_justify` | 0 | 22.3s |  |
| 79 | `edittext/edittext_negative_bounds` | 0 | 1.0s |  |
| 80 | `edittext/edittext_selection_color` | 0 | 24.8s |  |
| 81 | `edittext/edittext_selection_font_size` | 0 | 22.4s |  |
| 82 | `edittext/edittext_selection_leading` | 12 | 22.8s |  |
| 83 | `edittext/edittext_underline` | 0 | 22.0s |  |
| 84 | `edittext/edittext_underline_scale2` | 0 | 27.2s |  |
| 85 | `filters/any_blur_scales_with_screen` | 0 | 20.3s |  |
| 86 | `filters/avm1_convolution_initialization` | 18 | 1.0s |  |
| 87 | `filters/bevel` | 0 | 20.8s |  |
| 88 | `filters/bevel_full` | 0 | 20.8s |  |
| 89 | `filters/bevel_inner` | 0 | 1.4s |  |
| 90 | `filters/bevel_outer` | 0 | 1.6s |  |
| 91 | `filters/blur_fractional` | 0 | 28.7s |  |
| 92 | `filters/blur_pass_scaling` | 0 | 23.1s |  |
| 93 | `filters/blur_quality` | 0 | 22.9s |  |
| 94 | `filters/blur_scales_with_screen` | 0 | 21.7s |  |
| 95 | `filters/blur_size_grows` | 0 | 1.1s |  |
| 96 | `filters/color_matrix` | 0 | 1.0s |  |
| 97 | `filters/color_matrix_transparent` | 0 | 23.0s |  |
| 98 | `filters/displacement_map` | 0 | 29.2s |  |
| 99 | `filters/displacement_map_scales_with_screen` | 0 | 37.2s |  |
| 100 | `filters/displacement_map_through_applyFilter` | 0 | 28.8s |  |
| 101 | `filters/displacement_map_through_filters` | 0 | 2.5s |  |
| 102 | `filters/drop_shadow` | 0 | 1.5s |  |
| 103 | `filters/drop_shadow_angles` | 0 | 1.2s |  |
| 104 | `filters/drop_shadow_scales_with_screen` | 0 | 18.2s |  |
| 105 | `filters/empty_child_filter_bounds` | 0 | 17.9s |  |
| 106 | `filters/glow` | 0 | 1.2s |  |
| 107 | `filters/glow_pass_scaling` | 0 | 18.7s |  |
| 108 | `filters/glow_with_alpha_strength` | 0 | 28.3s |  |
| 109 | `filters/glow_without_composite_source` | 0 | 28.1s |  |
| 110 | `focus_highlight/focus_highlight_avm1_button` | 6 | 28.3s |  |
| 111 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 29.5s |  |
| 112 | `focus_highlight/focus_highlight_basic` | 0 | 2.1s |  |
| 113 | `focus_highlight/focus_highlight_empty_clip` | 0 | 28.8s |  |
| 114 | `focus_highlight/focus_highlight_move` | 0 | 27.7s |  |
| 115 | `focus_highlight/focus_highlight_render` | 0 | 2.0s |  |
| 116 | `fonts/advance_u16` | 0 | 27.7s |  |
| 117 | `fonts/device-font` | 0 | 29.1s |  |
| 118 | `fonts/duplicate_font` | 0 | 29.6s |  |
| 119 | `fonts/font_lookup_as3` | 0 | 3.5s |  |
| 120 | `fonts/glyph` | 0 | 2.5s |  |
| 121 | `fonts/leading_define_font` | 0 | 21.8s |  |
| 122 | `fonts/leading_device_font` | 0 | 2.5s |  |
| 123 | `fonts/leading_embedded_font` | 0 | 23.5s |  |
| 124 | `gradient_issue_9892` | 0 | 21.8s |  |
| 125 | `gradient_nonsequential_ratios` | 0 | 21.7s |  |
| 126 | `gradient_radial_same_ratios` | 0 | 21.7s |  |
| 127 | `gradient_same_ratios` | 0 | 1.2s |  |
| 128 | `layout/line_vertical_align` | 0 | 29.4s |  |
| 129 | `mask_far_translation` | 0 | 29.3s |  |
| 130 | `opaque_background` | 0 | 1.5s |  |
| 131 | `scale_rotation_cache` | 106 | 28.4s |  |
| 132 | `scroll_rect_culling` | 0 | 29.6s |  |
| 133 | `simple_shapes/gradients/focal_radial` | 0 | 1.5s |  |
| 134 | `simple_shapes/gradients/gradients` | 0 | 1.6s |  |
| 135 | `simple_shapes/gradients/radial` | 0 | 1.8s |  |
| 136 | `simple_shapes/gradients/reflect` | 0 | 1.7s |  |
| 137 | `simple_shapes/gradients/repeat` | 0 | 1.7s |  |
| 138 | `simple_shapes/heavy_tesselation` | 0 | 83.3s |  |
| 139 | `simple_shapes/layers` | 0 | 1.4s |  |
| 140 | `simple_shapes/masks` | 0 | 1.4s |  |
| 141 | `simple_shapes/masks_equal_clipdepth` | 0 | 1.3s |  |
| 142 | `simple_shapes/overlaps` | 0 | 1.4s |  |
| 143 | `simple_shapes/scroll_rect_mask` | 0 | 1.1s |  |
| 144 | `simple_shapes/strokes/scale` | 0 | 1.1s |  |
| 145 | `simple_shapes/text_field_mask` | 0 | 1.2s |  |
| 146 | `simple_shapes/winding_rule` | 0 | 1.1s |  |
| 147 | `static_text_offstage` | 0 | 1.1s |  |
| 148 | `text/String_path_variable_button` | 0 | 1.2s |  |
| 149 | `video/colorconversion/h263` | 0 | 18.3s |  |
| 150 | `video/colorconversion/vp6` | 0 | 1.1s |  |
| 151 | `video/colorconversion/vp6a` | 0 | 1.3s |  |
| 152 | `video/deblocking` | 0 | 18.9s |  |
| 153 | `video/h264` | 0 | 37.2s |  |
| 154 | `video/h264_multinalu` | 0 | 29.4s |  |
| 155 | `video/vp6_alphaoffset` | 0 | 28.0s |  |
| 156 | `video/vp6_dispsize` | 0 | 27.6s |  |
| 157 | `video/vp6_inter_frames` | 0 | 29.2s |  |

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
