# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 22:59 UTC

**Git SHA**: `b2dad80831`

**Run Duration**: 46m 35s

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
| 1 | `avm1_beginfill_undefined` | 37 | 18.2s |  |
| 2 | `avm2_button_scroll_rect` | 2 | 18.9s |  |
| 3 | `avm2_fill_u32max` | 28 | 18.7s |  |
| 4 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 3.4s |  |
| 5 | `blend_across_masks_issue_24549` | 0 | 17.4s |  |
| 6 | `blend_modes/add` | 0 | 17.9s |  |
| 7 | `blend_modes/alpha_no_layer` | 0 | 2.8s |  |
| 8 | `blend_modes/darken` | 0 | 2.8s |  |
| 9 | `blend_modes/difference` | 0 | 2.7s |  |
| 10 | `blend_modes/erase_no_layer` | 0 | 2.6s |  |
| 11 | `blend_modes/hardlight` | 0 | 2.7s |  |
| 12 | `blend_modes/invert` | 0 | 2.7s |  |
| 13 | `blend_modes/layer_alpha` | 0 | 2.2s |  |
| 14 | `blend_modes/layer_erase` | 0 | 1.4s |  |
| 15 | `blend_modes/lighten` | 0 | 2.2s |  |
| 16 | `blend_modes/masked_layer_cached_children` | 0 | 23.0s |  |
| 17 | `blend_modes/multiply` | 0 | 2.1s |  |
| 18 | `blend_modes/overlay` | 0 | 2.1s |  |
| 19 | `blend_modes/overlay_onto_stage` | 0 | 3.3s |  |
| 20 | `blend_modes/screen` | 0 | 29.1s |  |
| 21 | `blend_modes/shader_as_mask` | 0 | 35.2s |  |
| 22 | `blend_modes/shader_without_shader` | 1 | 30.3s |  |
| 23 | `blend_modes/subtract` | 0 | 3.0s |  |
| 24 | `bmd_draw_with_msaa_issue_10579` | 0 | 3.1s |  |
| 25 | `cache_as_bitmap/avm1_color` | 0 | 22.0s |  |
| 26 | `cache_as_bitmap/avm2_button` | 0 | 21.5s |  |
| 27 | `cache_as_bitmap/avm2_button_state` | 0 | 21.3s |  |
| 28 | `cache_as_bitmap/bitmap_changed` | 0 | 22.5s |  |
| 29 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 22.7s |  |
| 30 | `cache_as_bitmap/cab_mask_alpha` | 0 | 25.6s |  |
| 31 | `cache_as_bitmap/cab_mask_filters` | 0 | 23.9s |  |
| 32 | `cache_as_bitmap/cab_mask_transform` | 0 | 21.0s |  |
| 33 | `cache_as_bitmap/cab_mask_triangle` | 0 | 4.7s |  |
| 34 | `cache_as_bitmap/children_changed` | 0 | 2.1s |  |
| 35 | `cache_as_bitmap/color_transform` | 0 | 19.5s |  |
| 36 | `cache_as_bitmap/contains_grown_filter` | 0 | 19.4s |  |
| 37 | `cache_as_bitmap/drawing_api` | 0 | 2.5s |  |
| 38 | `cache_as_bitmap/edittext_hscroll` | 1 | 20.1s |  |
| 39 | `cache_as_bitmap/edittext_scroll` | 0 | 20.4s |  |
| 40 | `cache_as_bitmap/edittext_selection` | 0 | 21.8s |  |
| 41 | `cache_as_bitmap/masks` | 0 | 4.5s |  |
| 42 | `cache_as_bitmap/morph` | 0 | 20.3s |  |
| 43 | `cache_as_bitmap/nested_color_transform` | 0 | 29.0s |  |
| 44 | `cache_as_bitmap/nested_matrix` | 0 | 2.9s |  |
| 45 | `cache_as_bitmap/nested_rotation` | 0 | 3.0s |  |
| 46 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 31.1s |  |
| 47 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 4.6s |  |
| 48 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 26.8s |  |
| 49 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 3.8s |  |
| 50 | `cache_as_bitmap/scroll_rect` | 0 | 25.6s |  |
| 51 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 25.7s |  |
| 52 | `cache_as_bitmap/shape_changed` | 0 | 2.6s |  |
| 53 | `cache_as_bitmap/text` | 0 | 29.8s |  |
| 54 | `color_transform_issue_9698` | 0 | 28.8s |  |
| 55 | `define_bits_jpeg2_huge` | 19 | 23.0s |  |
| 56 | `define_bits_lossless2_rgb15` | 0 | 3.3s |  |
| 57 | `definefont4` | 0 | 122.8s |  |
| 58 | `drawing_api/cursor` | 0 | 18.2s |  |
| 59 | `drawing_api/drawing_order` | 0 | 18.4s |  |
| 60 | `drawing_api/fills_and_lines` | 0 | 2.2s |  |
| 61 | `drawing_api/gradient_focal_point` | 0 | 18.0s |  |
| 62 | `drawing_api/lines_in_open_fill` | 0 | 18.9s |  |
| 63 | `edittext/edittext_background_basic` | 0 | 22.1s |  |
| 64 | `edittext/edittext_background_basic_scale2` | 0 | 21.9s |  |
| 65 | `edittext/edittext_border_basic` | 0 | 2.1s |  |
| 66 | `edittext/edittext_border_basic_scale2` | 0 | 2.0s |  |
| 67 | `edittext/edittext_border_filters` | 0 | 2.3s |  |
| 68 | `edittext/edittext_border_transform` | 0 | 18.9s |  |
| 69 | `edittext/edittext_bounds_vs_position` | 0 | 19.3s |  |
| 70 | `edittext/edittext_caret_empty` | 0 | 19.7s |  |
| 71 | `edittext/edittext_caret_multiline` | 0 | 20.8s |  |
| 72 | `edittext/edittext_device_transform_basic` | 24 | 21.5s |  |
| 73 | `edittext/edittext_device_transform_metrics` | 40 | 24.7s |  |
| 74 | `edittext/edittext_device_transform_negative` | 120 | 4.2s |  |
| 75 | `edittext/edittext_device_transform_small_rotation` | 0 | 23.1s |  |
| 76 | `edittext/edittext_device_transform_small_shear` | 0 | 23.4s |  |
| 77 | `edittext/edittext_gutter` | 0 | 24.4s |  |
| 78 | `edittext/edittext_justify` | 0 | 24.4s |  |
| 79 | `edittext/edittext_negative_bounds` | 0 | 2.3s |  |
| 80 | `edittext/edittext_selection_color` | 0 | 27.4s |  |
| 81 | `edittext/edittext_selection_font_size` | 0 | 22.5s |  |
| 82 | `edittext/edittext_selection_leading` | 12 | 22.7s |  |
| 83 | `edittext/edittext_underline` | 0 | 26.9s |  |
| 84 | `edittext/edittext_underline_scale2` | 0 | 32.9s |  |
| 85 | `filters/any_blur_scales_with_screen` | 0 | 24.2s |  |
| 86 | `filters/avm1_convolution_initialization` | 18 | 2.8s |  |
| 87 | `filters/bevel` | 0 | 24.6s |  |
| 88 | `filters/bevel_full` | 0 | 27.6s |  |
| 89 | `filters/bevel_inner` | 0 | 4.0s |  |
| 90 | `filters/bevel_outer` | 0 | 4.2s |  |
| 91 | `filters/blur_fractional` | 0 | 32.3s |  |
| 92 | `filters/blur_pass_scaling` | 0 | 30.2s |  |
| 93 | `filters/blur_quality` | 0 | 23.3s |  |
| 94 | `filters/blur_scales_with_screen` | 0 | 22.2s |  |
| 95 | `filters/blur_size_grows` | 0 | 22.4s |  |
| 96 | `filters/color_matrix` | 0 | 1.9s |  |
| 97 | `filters/color_matrix_transparent` | 0 | 23.4s |  |
| 98 | `filters/displacement_map` | 0 | 25.7s |  |
| 99 | `filters/displacement_map_scales_with_screen` | 0 | 32.1s |  |
| 100 | `filters/displacement_map_through_applyFilter` | 0 | 24.6s |  |
| 101 | `filters/displacement_map_through_filters` | 0 | 3.6s |  |
| 102 | `filters/drop_shadow` | 0 | 3.5s |  |
| 103 | `filters/drop_shadow_angles` | 0 | 22.9s |  |
| 104 | `filters/drop_shadow_scales_with_screen` | 0 | 22.3s |  |
| 105 | `filters/empty_child_filter_bounds` | 0 | 22.7s |  |
| 106 | `filters/glow` | 0 | 2.9s |  |
| 107 | `filters/glow_pass_scaling` | 0 | 24.0s |  |
| 108 | `filters/glow_with_alpha_strength` | 0 | 21.1s |  |
| 109 | `filters/glow_without_composite_source` | 0 | 18.4s |  |
| 110 | `focus_highlight/focus_highlight_avm1_button` | 6 | 18.6s |  |
| 111 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 19.2s |  |
| 112 | `focus_highlight/focus_highlight_basic` | 0 | 2.9s |  |
| 113 | `focus_highlight/focus_highlight_empty_clip` | 0 | 29.7s |  |
| 114 | `focus_highlight/focus_highlight_move` | 0 | 28.5s |  |
| 115 | `focus_highlight/focus_highlight_render` | 0 | 4.5s |  |
| 116 | `fonts/advance_u16` | 0 | 28.6s |  |
| 117 | `fonts/device-font` | 0 | 30.6s |  |
| 118 | `fonts/duplicate_font` | 0 | 40.4s |  |
| 119 | `fonts/font_lookup_as3` | 0 | 4.1s |  |
| 120 | `fonts/glyph` | 0 | 3.8s |  |
| 121 | `fonts/leading_define_font` | 0 | 24.1s |  |
| 122 | `fonts/leading_device_font` | 0 | 4.5s |  |
| 123 | `fonts/leading_embedded_font` | 0 | 23.8s |  |
| 124 | `gradient_issue_9892` | 0 | 22.0s |  |
| 125 | `gradient_nonsequential_ratios` | 0 | 21.4s |  |
| 126 | `gradient_radial_same_ratios` | 0 | 21.0s |  |
| 127 | `gradient_same_ratios` | 0 | 2.0s |  |
| 128 | `layout/line_vertical_align` | 0 | 24.1s |  |
| 129 | `mask_far_translation` | 0 | 22.6s |  |
| 130 | `opaque_background` | 0 | 21.7s |  |
| 131 | `scale_rotation_cache` | 106 | 22.2s |  |
| 132 | `scroll_rect_culling` | 0 | 24.7s |  |
| 133 | `simple_shapes/gradients/focal_radial` | 0 | 23.3s |  |
| 134 | `simple_shapes/gradients/gradients` | 0 | 2.6s |  |
| 135 | `simple_shapes/gradients/radial` | 0 | 2.8s |  |
| 136 | `simple_shapes/gradients/reflect` | 0 | 2.7s |  |
| 137 | `simple_shapes/gradients/repeat` | 0 | 2.7s |  |
| 138 | `simple_shapes/heavy_tesselation` | 0 | 69.8s |  |
| 139 | `simple_shapes/layers` | 0 | 24.4s |  |
| 140 | `simple_shapes/masks` | 0 | 3.2s |  |
| 141 | `simple_shapes/masks_equal_clipdepth` | 0 | 2.4s |  |
| 142 | `simple_shapes/overlaps` | 0 | 2.5s |  |
| 143 | `simple_shapes/scroll_rect_mask` | 0 | 2.3s |  |
| 144 | `simple_shapes/strokes/scale` | 0 | 5.9s |  |
| 145 | `simple_shapes/text_field_mask` | 0 | 2.3s |  |
| 146 | `simple_shapes/winding_rule` | 0 | 24.8s |  |
| 147 | `static_text_offstage` | 0 | 27.5s |  |
| 148 | `text/String_path_variable_button` | 0 | 35.8s |  |
| 149 | `video/colorconversion/h263` | 0 | 26.0s |  |
| 150 | `video/colorconversion/vp6` | 0 | 2.8s |  |
| 151 | `video/colorconversion/vp6a` | 0 | 3.0s |  |
| 152 | `video/deblocking` | 0 | 26.2s |  |
| 153 | `video/h264` | 0 | 51.4s |  |
| 154 | `video/h264_multinalu` | 0 | 30.7s |  |
| 155 | `video/vp6_alphaoffset` | 0 | 29.4s |  |
| 156 | `video/vp6_dispsize` | 0 | 29.9s |  |
| 157 | `video/vp6_inter_frames` | 0 | 32.4s |  |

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
