# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 01:56 UTC

**Git SHA**: `0d4c9e000d`

**Run Duration**: 51m 42s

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
| 1 | `avm1_beginfill_undefined` | 37 | 25.8s |  |
| 2 | `avm2_button_scroll_rect` | 2 | 33.1s |  |
| 3 | `avm2_fill_u32max` | 28 | 33.0s |  |
| 4 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 10.2s |  |
| 5 | `blend_across_masks_issue_24549` | 0 | 25.5s |  |
| 6 | `blend_modes/add` | 0 | 26.0s |  |
| 7 | `blend_modes/alpha_no_layer` | 0 | 21.2s |  |
| 8 | `blend_modes/darken` | 0 | 2.1s |  |
| 9 | `blend_modes/difference` | 0 | 1.9s |  |
| 10 | `blend_modes/erase_no_layer` | 0 | 1.8s |  |
| 11 | `blend_modes/hardlight` | 0 | 1.9s |  |
| 12 | `blend_modes/invert` | 0 | 1.9s |  |
| 13 | `blend_modes/layer_alpha` | 0 | 2.1s |  |
| 14 | `blend_modes/layer_erase` | 0 | 1.3s |  |
| 15 | `blend_modes/lighten` | 0 | 2.1s |  |
| 16 | `blend_modes/masked_layer_cached_children` | 0 | 26.0s |  |
| 17 | `blend_modes/multiply` | 0 | 2.0s |  |
| 18 | `blend_modes/overlay` | 0 | 1.9s |  |
| 19 | `blend_modes/overlay_onto_stage` | 0 | 2.9s |  |
| 20 | `blend_modes/screen` | 0 | 26.5s |  |
| 21 | `blend_modes/shader_as_mask` | 0 | 36.9s |  |
| 22 | `blend_modes/shader_without_shader` | 1 | 33.9s |  |
| 23 | `blend_modes/subtract` | 0 | 3.1s |  |
| 24 | `bmd_draw_with_msaa_issue_10579` | 0 | 26.2s |  |
| 25 | `cache_as_bitmap/avm1_color` | 0 | 22.2s |  |
| 26 | `cache_as_bitmap/avm2_button` | 0 | 21.8s |  |
| 27 | `cache_as_bitmap/avm2_button_state` | 0 | 22.5s |  |
| 28 | `cache_as_bitmap/bitmap_changed` | 0 | 28.8s |  |
| 29 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 29.1s |  |
| 30 | `cache_as_bitmap/cab_mask_alpha` | 0 | 31.2s |  |
| 31 | `cache_as_bitmap/cab_mask_filters` | 0 | 34.8s |  |
| 32 | `cache_as_bitmap/cab_mask_transform` | 0 | 32.3s |  |
| 33 | `cache_as_bitmap/cab_mask_triangle` | 0 | 11.7s |  |
| 34 | `cache_as_bitmap/children_changed` | 0 | 2.6s |  |
| 35 | `cache_as_bitmap/color_transform` | 0 | 24.9s |  |
| 36 | `cache_as_bitmap/contains_grown_filter` | 0 | 25.0s |  |
| 37 | `cache_as_bitmap/drawing_api` | 0 | 2.0s |  |
| 38 | `cache_as_bitmap/edittext_hscroll` | 1 | 20.6s |  |
| 39 | `cache_as_bitmap/edittext_scroll` | 0 | 20.6s |  |
| 40 | `cache_as_bitmap/edittext_selection` | 0 | 20.6s |  |
| 41 | `cache_as_bitmap/masks` | 0 | 8.7s |  |
| 42 | `cache_as_bitmap/morph` | 0 | 20.7s |  |
| 43 | `cache_as_bitmap/nested_color_transform` | 0 | 17.2s |  |
| 44 | `cache_as_bitmap/nested_matrix` | 0 | 1.9s |  |
| 45 | `cache_as_bitmap/nested_rotation` | 0 | 2.0s |  |
| 46 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 25.5s |  |
| 47 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 6.8s |  |
| 48 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 26.1s |  |
| 49 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 7.2s |  |
| 50 | `cache_as_bitmap/scroll_rect` | 0 | 20.4s |  |
| 51 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 20.1s |  |
| 52 | `cache_as_bitmap/shape_changed` | 0 | 1.8s |  |
| 53 | `cache_as_bitmap/text` | 0 | 27.3s |  |
| 54 | `color_transform_issue_9698` | 0 | 26.7s |  |
| 55 | `define_bits_jpeg2_huge` | 19 | 28.6s |  |
| 56 | `define_bits_lossless2_rgb15` | 0 | 2.6s |  |
| 57 | `definefont4` | 0 | 117.5s |  |
| 58 | `drawing_api/cursor` | 0 | 26.2s |  |
| 59 | `drawing_api/drawing_order` | 0 | 26.8s |  |
| 60 | `drawing_api/fills_and_lines` | 0 | 3.1s |  |
| 61 | `drawing_api/gradient_focal_point` | 0 | 26.6s |  |
| 62 | `drawing_api/lines_in_open_fill` | 0 | 34.3s |  |
| 63 | `edittext/edittext_background_basic` | 0 | 26.7s |  |
| 64 | `edittext/edittext_background_basic_scale2` | 0 | 26.6s |  |
| 65 | `edittext/edittext_border_basic` | 0 | 2.6s |  |
| 66 | `edittext/edittext_border_basic_scale2` | 0 | 2.4s |  |
| 67 | `edittext/edittext_border_filters` | 0 | 2.7s |  |
| 68 | `edittext/edittext_border_transform` | 0 | 27.4s |  |
| 69 | `edittext/edittext_bounds_vs_position` | 0 | 26.7s |  |
| 70 | `edittext/edittext_caret_empty` | 0 | 27.7s |  |
| 71 | `edittext/edittext_caret_multiline` | 0 | 35.4s |  |
| 72 | `edittext/edittext_device_transform_basic` | 24 | 35.4s |  |
| 73 | `edittext/edittext_device_transform_small_rotation` | 0 | 24.4s |  |
| 74 | `edittext/edittext_device_transform_small_shear` | 0 | 24.6s |  |
| 75 | `edittext/edittext_gutter` | 0 | 31.6s |  |
| 76 | `edittext/edittext_justify` | 0 | 38.5s |  |
| 77 | `edittext/edittext_negative_bounds` | 0 | 2.9s |  |
| 78 | `edittext/edittext_selection_color` | 0 | 48.8s |  |
| 79 | `edittext/edittext_selection_font_size` | 0 | 30.9s |  |
| 80 | `edittext/edittext_selection_leading` | 12 | 37.6s |  |
| 81 | `edittext/edittext_underline` | 0 | 28.8s |  |
| 82 | `edittext/edittext_underline_scale2` | 0 | 28.6s |  |
| 83 | `filters/any_blur_scales_with_screen` | 0 | 21.3s |  |
| 84 | `filters/avm1_convolution_initialization` | 18 | 1.9s |  |
| 85 | `filters/bevel` | 0 | 21.9s |  |
| 86 | `filters/bevel_full` | 0 | 22.9s |  |
| 87 | `filters/bevel_inner` | 0 | 3.2s |  |
| 88 | `filters/bevel_outer` | 0 | 3.4s |  |
| 89 | `filters/blur_fractional` | 0 | 26.8s |  |
| 90 | `filters/blur_pass_scaling` | 0 | 29.8s |  |
| 91 | `filters/blur_quality` | 0 | 29.5s |  |
| 92 | `filters/blur_scales_with_screen` | 0 | 22.1s |  |
| 93 | `filters/blur_size_grows` | 0 | 22.1s |  |
| 94 | `filters/color_matrix` | 0 | 2.3s |  |
| 95 | `filters/color_matrix_transparent` | 0 | 29.2s |  |
| 96 | `filters/displacement_map` | 0 | 30.1s |  |
| 97 | `filters/displacement_map_scales_with_screen` | 0 | 30.5s |  |
| 98 | `filters/displacement_map_through_applyFilter` | 0 | 28.4s |  |
| 99 | `filters/displacement_map_through_filters` | 0 | 8.5s |  |
| 100 | `filters/drop_shadow` | 0 | 3.3s |  |
| 101 | `filters/drop_shadow_angles` | 0 | 24.8s |  |
| 102 | `filters/drop_shadow_scales_with_screen` | 0 | 23.1s |  |
| 103 | `filters/empty_child_filter_bounds` | 0 | 22.3s |  |
| 104 | `filters/glow` | 0 | 3.3s |  |
| 105 | `filters/glow_pass_scaling` | 0 | 30.2s |  |
| 106 | `filters/glow_with_alpha_strength` | 0 | 24.1s |  |
| 107 | `filters/glow_without_composite_source` | 0 | 21.5s |  |
| 108 | `focus_highlight/focus_highlight_avm1_button` | 6 | 21.6s |  |
| 109 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 27.4s |  |
| 110 | `focus_highlight/focus_highlight_basic` | 0 | 3.6s |  |
| 111 | `focus_highlight/focus_highlight_empty_clip` | 0 | 26.9s |  |
| 112 | `focus_highlight/focus_highlight_move` | 0 | 20.9s |  |
| 113 | `focus_highlight/focus_highlight_render` | 0 | 22.1s |  |
| 114 | `fonts/advance_u16` | 0 | 20.9s |  |
| 115 | `fonts/device-font` | 0 | 27.1s |  |
| 116 | `fonts/duplicate_font` | 0 | 30.0s |  |
| 117 | `fonts/font_lookup_as3` | 0 | 9.1s |  |
| 118 | `fonts/glyph` | 0 | 8.9s |  |
| 119 | `fonts/leading_define_font` | 0 | 22.3s |  |
| 120 | `fonts/leading_device_font` | 0 | 3.5s |  |
| 121 | `fonts/leading_embedded_font` | 0 | 34.1s |  |
| 122 | `gradient_issue_9892` | 0 | 25.8s |  |
| 123 | `gradient_nonsequential_ratios` | 0 | 25.4s |  |
| 124 | `gradient_radial_same_ratios` | 0 | 25.5s |  |
| 125 | `gradient_same_ratios` | 0 | 2.2s |  |
| 126 | `layout/line_vertical_align` | 0 | 30.0s |  |
| 127 | `mask_far_translation` | 0 | 29.3s |  |
| 128 | `opaque_background` | 0 | 22.9s |  |
| 129 | `scale_rotation_cache` | 106 | 23.0s |  |
| 130 | `scroll_rect_culling` | 0 | 30.1s |  |
| 131 | `simple_shapes/gradients/focal_radial` | 0 | 30.4s |  |
| 132 | `simple_shapes/gradients/gradients` | 0 | 2.9s |  |
| 133 | `simple_shapes/gradients/radial` | 0 | 3.2s |  |
| 134 | `simple_shapes/gradients/reflect` | 0 | 3.1s |  |
| 135 | `simple_shapes/gradients/repeat` | 0 | 3.1s |  |
| 136 | `simple_shapes/heavy_tesselation` | 0 | 77.5s |  |
| 137 | `simple_shapes/layers` | 0 | 26.8s |  |
| 138 | `simple_shapes/masks` | 0 | 2.8s |  |
| 139 | `simple_shapes/masks_equal_clipdepth` | 0 | 2.5s |  |
| 140 | `simple_shapes/overlaps` | 0 | 2.8s |  |
| 141 | `simple_shapes/scroll_rect_mask` | 0 | 2.3s |  |
| 142 | `simple_shapes/strokes/scale` | 0 | 1.8s |  |
| 143 | `simple_shapes/text_field_mask` | 0 | 1.7s |  |
| 144 | `simple_shapes/winding_rule` | 0 | 20.4s |  |
| 145 | `static_text_offstage` | 0 | 21.2s |  |
| 146 | `text/String_path_variable_button` | 0 | 25.6s |  |
| 147 | `video/colorconversion/h263` | 0 | 20.9s |  |
| 148 | `video/colorconversion/vp6` | 0 | 1.9s |  |
| 149 | `video/colorconversion/vp6a` | 0 | 2.1s |  |
| 150 | `video/deblocking` | 0 | 21.8s |  |
| 151 | `video/h264` | 0 | 29.8s |  |
| 152 | `video/h264_multinalu` | 0 | 24.5s |  |
| 153 | `video/vp6_alphaoffset` | 0 | 19.6s |  |
| 154 | `video/vp6_dispsize` | 0 | 18.9s |  |
| 155 | `video/vp6_inter_frames` | 0 | 20.2s |  |

## Ruffle-Matched Tests

**2 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `edittext/edittext_device_transform_metrics` | 8 | 8 | 31.7s |  |
| 2 | `edittext/edittext_device_transform_negative` | 41 | 41 | 9.5s |  |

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
