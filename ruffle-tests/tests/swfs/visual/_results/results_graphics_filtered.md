# Ruffle Test Results (Filtered)

**Date**: 2026-11-28 22:42 UTC

**Git SHA**: `0ffde6a2e2`

**Run Duration**: 43m 44s

**Filtered**: 0 tests ignored out of 151 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 151 |
| Passing | **149** (98.7%) |
| Ruffle-matched | 2 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **151** (100.0%) |
| Failing | 0 |
| Total expected lines | 350 |
| Matching lines | 301 (86.0%) |
| Mismatched lines | 49 |

## Passing Tests

**149 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `avm2_button_scroll_rect` | 2 | 26.5s |  |
| 2 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 7.7s |  |
| 3 | `blend_across_masks_issue_24549` | 0 | 20.3s |  |
| 4 | `blend_modes/add` | 0 | 20.8s |  |
| 5 | `blend_modes/alpha_no_layer` | 0 | 2.1s |  |
| 6 | `blend_modes/darken` | 0 | 2.1s |  |
| 7 | `blend_modes/difference` | 0 | 21.2s |  |
| 8 | `blend_modes/erase_no_layer` | 0 | 2.5s |  |
| 9 | `blend_modes/hardlight` | 0 | 2.5s |  |
| 10 | `blend_modes/invert` | 0 | 2.5s |  |
| 11 | `blend_modes/layer_alpha` | 0 | 2.6s |  |
| 12 | `blend_modes/layer_erase` | 0 | 2.7s |  |
| 13 | `blend_modes/lighten` | 0 | 2.6s |  |
| 14 | `blend_modes/masked_layer_cached_children` | 0 | 32.2s |  |
| 15 | `blend_modes/multiply` | 0 | 2.7s |  |
| 16 | `blend_modes/overlay` | 0 | 2.5s |  |
| 17 | `blend_modes/overlay_onto_stage` | 0 | 2.9s |  |
| 18 | `blend_modes/screen` | 0 | 26.1s |  |
| 19 | `blend_modes/shader_as_mask` | 0 | 36.4s |  |
| 20 | `blend_modes/shader_without_shader` | 1 | 33.3s |  |
| 21 | `blend_modes/subtract` | 0 | 3.1s |  |
| 22 | `bmd_draw_with_msaa_issue_10579` | 0 | 2.2s |  |
| 23 | `cache_as_bitmap/avm1_color` | 0 | 20.5s |  |
| 24 | `cache_as_bitmap/avm2_button` | 0 | 20.8s |  |
| 25 | `cache_as_bitmap/avm2_button_state` | 0 | 20.7s |  |
| 26 | `cache_as_bitmap/bitmap_changed` | 0 | 26.2s |  |
| 27 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 25.7s |  |
| 28 | `cache_as_bitmap/cab_mask_alpha` | 0 | 27.5s |  |
| 29 | `cache_as_bitmap/cab_mask_filters` | 0 | 7.6s |  |
| 30 | `cache_as_bitmap/cab_mask_transform` | 0 | 25.7s |  |
| 31 | `cache_as_bitmap/cab_mask_triangle` | 0 | 8.8s |  |
| 32 | `cache_as_bitmap/children_changed` | 0 | 20.3s |  |
| 33 | `cache_as_bitmap/color_transform` | 0 | 20.3s |  |
| 34 | `cache_as_bitmap/contains_grown_filter` | 0 | 20.3s |  |
| 35 | `cache_as_bitmap/drawing_api` | 0 | 2.0s |  |
| 36 | `cache_as_bitmap/edittext_hscroll` | 1 | 20.2s |  |
| 37 | `cache_as_bitmap/edittext_scroll` | 0 | 20.6s |  |
| 38 | `cache_as_bitmap/edittext_selection` | 0 | 20.6s |  |
| 39 | `cache_as_bitmap/masks` | 0 | 8.6s |  |
| 40 | `cache_as_bitmap/morph` | 0 | 20.4s |  |
| 41 | `cache_as_bitmap/nested_color_transform` | 0 | 1.8s |  |
| 42 | `cache_as_bitmap/nested_matrix` | 0 | 26.8s |  |
| 43 | `cache_as_bitmap/nested_rotation` | 0 | 2.9s |  |
| 44 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 34.3s |  |
| 45 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 10.0s |  |
| 46 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 4.0s |  |
| 47 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 25.4s |  |
| 48 | `cache_as_bitmap/scroll_rect` | 0 | 20.5s |  |
| 49 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 19.5s |  |
| 50 | `cache_as_bitmap/shape_changed` | 0 | 1.8s |  |
| 51 | `cache_as_bitmap/text` | 0 | 1.9s |  |
| 52 | `color_transform_issue_9698` | 0 | 20.5s |  |
| 53 | `define_bits_jpeg2_huge` | 19 | 21.4s |  |
| 54 | `define_bits_lossless2_rgb15` | 0 | 1.7s |  |
| 55 | `definefont4` | 0 | 88.7s |  |
| 56 | `drawing_api/cursor` | 0 | 20.4s |  |
| 57 | `drawing_api/drawing_order` | 0 | 20.5s |  |
| 58 | `drawing_api/fills_and_lines` | 0 | 20.8s |  |
| 59 | `drawing_api/gradient_focal_point` | 0 | 20.5s |  |
| 60 | `edittext/edittext_background_basic` | 0 | 20.3s |  |
| 61 | `edittext/edittext_background_basic_scale2` | 0 | 20.1s |  |
| 62 | `edittext/edittext_border_basic` | 0 | 19.5s |  |
| 63 | `edittext/edittext_border_basic_scale2` | 0 | 19.2s |  |
| 64 | `edittext/edittext_border_filters` | 0 | 1.7s |  |
| 65 | `edittext/edittext_border_transform` | 0 | 2.0s |  |
| 66 | `edittext/edittext_bounds_vs_position` | 0 | 19.4s |  |
| 67 | `edittext/edittext_caret_empty` | 0 | 20.5s |  |
| 68 | `edittext/edittext_caret_multiline` | 0 | 26.3s |  |
| 69 | `edittext/edittext_device_transform_basic` | 24 | 26.0s |  |
| 70 | `edittext/edittext_device_transform_small_rotation` | 0 | 20.2s |  |
| 71 | `edittext/edittext_device_transform_small_shear` | 0 | 20.7s |  |
| 72 | `edittext/edittext_gutter` | 0 | 26.4s |  |
| 73 | `edittext/edittext_justify` | 0 | 26.4s |  |
| 74 | `edittext/edittext_negative_bounds` | 0 | 1.7s |  |
| 75 | `edittext/edittext_selection_font_size` | 0 | 25.6s |  |
| 76 | `edittext/edittext_selection_leading` | 12 | 26.3s |  |
| 77 | `edittext/edittext_underline` | 0 | 26.7s |  |
| 78 | `edittext/edittext_underline_scale2` | 0 | 27.4s |  |
| 79 | `filters/any_blur_scales_with_screen` | 0 | 19.9s |  |
| 80 | `filters/avm1_convolution_initialization` | 18 | 1.7s |  |
| 81 | `filters/bevel` | 0 | 21.5s |  |
| 82 | `filters/bevel_full` | 0 | 21.8s |  |
| 83 | `filters/bevel_inner` | 0 | 3.2s |  |
| 84 | `filters/bevel_outer` | 0 | 3.4s |  |
| 85 | `filters/blur_fractional` | 0 | 26.5s |  |
| 86 | `filters/blur_pass_scaling` | 0 | 30.1s |  |
| 87 | `filters/blur_quality` | 0 | 8.0s |  |
| 88 | `filters/blur_scales_with_screen` | 0 | 20.5s |  |
| 89 | `filters/blur_size_grows` | 0 | 20.8s |  |
| 90 | `filters/color_matrix` | 0 | 2.7s |  |
| 91 | `filters/displacement_map` | 0 | 35.4s |  |
| 92 | `filters/displacement_map_scales_with_screen` | 0 | 36.7s |  |
| 93 | `filters/displacement_map_through_applyFilter` | 0 | 34.1s |  |
| 94 | `filters/displacement_map_through_filters` | 0 | 10.2s |  |
| 95 | `filters/drop_shadow` | 0 | 26.3s |  |
| 96 | `filters/drop_shadow_angles` | 0 | 2.8s |  |
| 97 | `filters/drop_shadow_scales_with_screen` | 0 | 25.2s |  |
| 98 | `filters/empty_child_filter_bounds` | 0 | 25.4s |  |
| 99 | `filters/glow` | 0 | 2.8s |  |
| 100 | `filters/glow_pass_scaling` | 0 | 35.5s |  |
| 101 | `filters/glow_with_alpha_strength` | 0 | 29.7s |  |
| 102 | `filters/glow_without_composite_source` | 0 | 26.5s |  |
| 103 | `focus_highlight/focus_highlight_avm1_button` | 6 | 26.4s |  |
| 104 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 33.8s |  |
| 105 | `focus_highlight/focus_highlight_basic` | 0 | 21.1s |  |
| 106 | `focus_highlight/focus_highlight_empty_clip` | 0 | 25.8s |  |
| 107 | `focus_highlight/focus_highlight_move` | 0 | 20.1s |  |
| 108 | `focus_highlight/focus_highlight_render` | 0 | 2.7s |  |
| 109 | `fonts/advance_u16` | 0 | 19.9s |  |
| 110 | `fonts/device-font` | 0 | 26.1s |  |
| 111 | `fonts/duplicate_font` | 0 | 26.0s |  |
| 112 | `fonts/font_lookup_as3` | 0 | 7.5s |  |
| 113 | `fonts/glyph` | 0 | 7.5s |  |
| 114 | `fonts/leading_define_font` | 0 | 20.1s |  |
| 115 | `fonts/leading_device_font` | 0 | 19.6s |  |
| 116 | `fonts/leading_embedded_font` | 0 | 7.7s |  |
| 117 | `gradient_issue_9892` | 0 | 19.1s |  |
| 118 | `gradient_nonsequential_ratios` | 0 | 18.0s |  |
| 119 | `gradient_radial_same_ratios` | 0 | 17.8s |  |
| 120 | `gradient_same_ratios` | 0 | 19.7s |  |
| 121 | `layout/line_vertical_align` | 0 | 25.9s |  |
| 122 | `opaque_background` | 0 | 19.8s |  |
| 123 | `scale_rotation_cache` | 106 | 19.9s |  |
| 124 | `scroll_rect_culling` | 0 | 26.1s |  |
| 125 | `simple_shapes/gradients/focal_radial` | 0 | 21.6s |  |
| 126 | `simple_shapes/gradients/gradients` | 0 | 2.1s |  |
| 127 | `simple_shapes/gradients/radial` | 0 | 2.2s |  |
| 128 | `simple_shapes/gradients/reflect` | 0 | 2.2s |  |
| 129 | `simple_shapes/gradients/repeat` | 0 | 2.2s |  |
| 130 | `simple_shapes/heavy_tesselation` | 0 | 79.0s |  |
| 131 | `simple_shapes/layers` | 0 | 27.4s |  |
| 132 | `simple_shapes/masks` | 0 | 2.8s |  |
| 133 | `simple_shapes/masks_equal_clipdepth` | 0 | 2.6s |  |
| 134 | `simple_shapes/overlaps` | 0 | 2.8s |  |
| 135 | `simple_shapes/scroll_rect_mask` | 0 | 2.4s |  |
| 136 | `simple_shapes/strokes/scale` | 0 | 2.0s |  |
| 137 | `simple_shapes/text_field_mask` | 0 | 1.9s |  |
| 138 | `simple_shapes/winding_rule` | 0 | 20.8s |  |
| 139 | `static_text_offstage` | 0 | 21.3s |  |
| 140 | `text/String_path_variable_button` | 0 | 22.5s |  |
| 141 | `video/colorconversion/h263` | 0 | 22.7s |  |
| 142 | `video/colorconversion/vp6` | 0 | 1.5s |  |
| 143 | `video/colorconversion/vp6a` | 0 | 2.7s |  |
| 144 | `video/deblocking` | 0 | 23.0s |  |
| 145 | `video/h264` | 0 | 21.6s |  |
| 146 | `video/h264_multinalu` | 0 | 20.3s |  |
| 147 | `video/vp6_alphaoffset` | 0 | 20.0s |  |
| 148 | `video/vp6_dispsize` | 0 | 20.0s |  |
| 149 | `video/vp6_inter_frames` | 0 | 20.8s |  |

## Ruffle-Matched Tests

**2 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `edittext/edittext_device_transform_metrics` | 8 | 8 | 7.4s |  |
| 2 | `edittext/edittext_device_transform_negative` | 41 | 41 | 7.8s |  |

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
