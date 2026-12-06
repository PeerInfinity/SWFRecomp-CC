# Ruffle Test Results (Filtered)

**Date**: 2026-12-06 08:54 UTC

**Git SHA**: `b00e795b96`

**Run Duration**: 34m 17s

**Filtered**: 0 tests ignored out of 152 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 152 |
| Passing | **150** (98.7%) |
| Ruffle-matched | 2 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **152** (100.0%) |
| Failing | 0 |
| Total expected lines | 350 |
| Matching lines | 301 (86.0%) |
| Mismatched lines | 49 |

## Passing Tests

**150 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `avm2_button_scroll_rect` | 2 | 24.9s |  |
| 2 | `bitmapdata_copypixels_with_alpha_oob` | 0 | 6.3s |  |
| 3 | `blend_across_masks_issue_24549` | 0 | 0.9s |  |
| 4 | `blend_modes/add` | 0 | 1.1s |  |
| 5 | `blend_modes/alpha_no_layer` | 0 | 1.2s |  |
| 6 | `blend_modes/darken` | 0 | 1.2s |  |
| 7 | `blend_modes/difference` | 0 | 1.8s |  |
| 8 | `blend_modes/erase_no_layer` | 0 | 1.8s |  |
| 9 | `blend_modes/hardlight` | 0 | 1.5s |  |
| 10 | `blend_modes/invert` | 0 | 1.5s |  |
| 11 | `blend_modes/layer_alpha` | 0 | 1.7s |  |
| 12 | `blend_modes/layer_erase` | 0 | 0.7s |  |
| 13 | `blend_modes/lighten` | 0 | 1.2s |  |
| 14 | `blend_modes/masked_layer_cached_children` | 0 | 25.4s |  |
| 15 | `blend_modes/multiply` | 0 | 1.2s |  |
| 16 | `blend_modes/overlay` | 0 | 1.0s |  |
| 17 | `blend_modes/overlay_onto_stage` | 0 | 1.0s |  |
| 18 | `blend_modes/screen` | 0 | 1.9s |  |
| 19 | `blend_modes/shader_as_mask` | 0 | 35.5s |  |
| 20 | `blend_modes/shader_without_shader` | 1 | 33.4s |  |
| 21 | `blend_modes/subtract` | 0 | 1.9s |  |
| 22 | `bmd_draw_with_msaa_issue_10579` | 0 | 26.8s |  |
| 23 | `cache_as_bitmap/avm1_color` | 0 | 19.7s |  |
| 24 | `cache_as_bitmap/avm2_button` | 0 | 19.7s |  |
| 25 | `cache_as_bitmap/avm2_button_state` | 0 | 19.7s |  |
| 26 | `cache_as_bitmap/bitmap_changed` | 0 | 25.2s |  |
| 27 | `cache_as_bitmap/cab_bitmapdata_invalidate` | 0 | 25.5s |  |
| 28 | `cache_as_bitmap/cab_mask_alpha` | 0 | 27.1s |  |
| 29 | `cache_as_bitmap/cab_mask_filters` | 0 | 7.0s |  |
| 30 | `cache_as_bitmap/cab_mask_transform` | 0 | 25.4s |  |
| 31 | `cache_as_bitmap/cab_mask_triangle` | 0 | 8.4s |  |
| 32 | `cache_as_bitmap/children_changed` | 0 | 1.3s |  |
| 33 | `cache_as_bitmap/color_transform` | 0 | 1.0s |  |
| 34 | `cache_as_bitmap/contains_grown_filter` | 0 | 1.0s |  |
| 35 | `cache_as_bitmap/drawing_api` | 0 | 1.2s |  |
| 36 | `cache_as_bitmap/edittext_hscroll` | 1 | 19.9s |  |
| 37 | `cache_as_bitmap/edittext_scroll` | 0 | 20.0s |  |
| 38 | `cache_as_bitmap/edittext_selection` | 0 | 25.5s |  |
| 39 | `cache_as_bitmap/masks` | 0 | 8.5s |  |
| 40 | `cache_as_bitmap/morph` | 0 | 1.4s |  |
| 41 | `cache_as_bitmap/nested_color_transform` | 0 | 1.4s |  |
| 42 | `cache_as_bitmap/nested_matrix` | 0 | 1.4s |  |
| 43 | `cache_as_bitmap/nested_rotation` | 0 | 1.1s |  |
| 44 | `cache_as_bitmap/oversize/swf_10_masks` | 0 | 25.2s |  |
| 45 | `cache_as_bitmap/oversize/swf_10_too_big` | 0 | 6.0s |  |
| 46 | `cache_as_bitmap/oversize/swf_9_masks` | 0 | 1.9s |  |
| 47 | `cache_as_bitmap/oversize/swf_9_too_big` | 0 | 6.0s |  |
| 48 | `cache_as_bitmap/scroll_rect` | 0 | 1.0s |  |
| 49 | `cache_as_bitmap/scroll_rect_scaled` | 0 | 19.5s |  |
| 50 | `cache_as_bitmap/shape_changed` | 0 | 1.0s |  |
| 51 | `cache_as_bitmap/text` | 0 | 1.1s |  |
| 52 | `color_transform_issue_9698` | 0 | 19.3s |  |
| 53 | `define_bits_jpeg2_huge` | 19 | 19.4s |  |
| 54 | `define_bits_lossless2_rgb15` | 0 | 0.9s |  |
| 55 | `definefont4` | 0 | 85.3s |  |
| 56 | `drawing_api/cursor` | 0 | 1.0s |  |
| 57 | `drawing_api/drawing_order` | 0 | 19.2s |  |
| 58 | `drawing_api/fills_and_lines` | 0 | 1.2s |  |
| 59 | `drawing_api/gradient_focal_point` | 0 | 19.3s |  |
| 60 | `edittext/edittext_background_basic` | 0 | 1.0s |  |
| 61 | `edittext/edittext_background_basic_scale2` | 0 | 18.8s |  |
| 62 | `edittext/edittext_border_basic` | 0 | 1.0s |  |
| 63 | `edittext/edittext_border_basic_scale2` | 0 | 24.3s |  |
| 64 | `edittext/edittext_border_filters` | 0 | 24.1s |  |
| 65 | `edittext/edittext_border_transform` | 0 | 1.8s |  |
| 66 | `edittext/edittext_bounds_vs_position` | 0 | 24.3s |  |
| 67 | `edittext/edittext_caret_empty` | 0 | 24.8s |  |
| 68 | `edittext/edittext_caret_multiline` | 0 | 24.9s |  |
| 69 | `edittext/edittext_device_transform_basic` | 24 | 24.8s |  |
| 70 | `edittext/edittext_device_transform_small_rotation` | 0 | 19.4s |  |
| 71 | `edittext/edittext_device_transform_small_shear` | 0 | 19.1s |  |
| 72 | `edittext/edittext_gutter` | 0 | 24.1s |  |
| 73 | `edittext/edittext_justify` | 0 | 24.0s |  |
| 74 | `edittext/edittext_negative_bounds` | 0 | 1.0s |  |
| 75 | `edittext/edittext_selection_color` | 0 | 26.3s |  |
| 76 | `edittext/edittext_selection_font_size` | 0 | 25.4s |  |
| 77 | `edittext/edittext_selection_leading` | 12 | 25.8s |  |
| 78 | `edittext/edittext_underline` | 0 | 25.9s |  |
| 79 | `edittext/edittext_underline_scale2` | 0 | 26.2s |  |
| 80 | `filters/any_blur_scales_with_screen` | 0 | 19.7s |  |
| 81 | `filters/avm1_convolution_initialization` | 18 | 1.6s |  |
| 82 | `filters/bevel` | 0 | 27.2s |  |
| 83 | `filters/bevel_full` | 0 | 27.4s |  |
| 84 | `filters/bevel_inner` | 0 | 1.9s |  |
| 85 | `filters/bevel_outer` | 0 | 2.0s |  |
| 86 | `filters/blur_fractional` | 0 | 24.8s |  |
| 87 | `filters/blur_pass_scaling` | 0 | 24.6s |  |
| 88 | `filters/blur_quality` | 0 | 6.1s |  |
| 89 | `filters/blur_scales_with_screen` | 0 | 19.4s |  |
| 90 | `filters/blur_size_grows` | 0 | 1.0s |  |
| 91 | `filters/color_matrix` | 0 | 1.6s |  |
| 92 | `filters/displacement_map` | 0 | 34.5s |  |
| 93 | `filters/displacement_map_scales_with_screen` | 0 | 36.5s |  |
| 94 | `filters/displacement_map_through_applyFilter` | 0 | 33.6s |  |
| 95 | `filters/displacement_map_through_filters` | 0 | 8.5s |  |
| 96 | `filters/drop_shadow` | 0 | 1.1s |  |
| 97 | `filters/drop_shadow_angles` | 0 | 1.1s |  |
| 98 | `filters/drop_shadow_scales_with_screen` | 0 | 15.8s |  |
| 99 | `filters/empty_child_filter_bounds` | 0 | 16.0s |  |
| 100 | `filters/glow` | 0 | 1.1s |  |
| 101 | `filters/glow_pass_scaling` | 0 | 20.7s |  |
| 102 | `filters/glow_with_alpha_strength` | 0 | 16.8s |  |
| 103 | `filters/glow_without_composite_source` | 0 | 1.2s |  |
| 104 | `focus_highlight/focus_highlight_avm1_button` | 6 | 16.4s |  |
| 105 | `focus_highlight/focus_highlight_avm2_button_bounds` | 1 | 20.7s |  |
| 106 | `focus_highlight/focus_highlight_basic` | 0 | 2.0s |  |
| 107 | `focus_highlight/focus_highlight_empty_clip` | 0 | 31.8s |  |
| 108 | `focus_highlight/focus_highlight_move` | 0 | 25.3s |  |
| 109 | `focus_highlight/focus_highlight_render` | 0 | 1.9s |  |
| 110 | `fonts/advance_u16` | 0 | 26.8s |  |
| 111 | `fonts/device-font` | 0 | 2.6s |  |
| 112 | `fonts/duplicate_font` | 0 | 7.5s |  |
| 113 | `fonts/font_lookup_as3` | 0 | 7.4s |  |
| 114 | `fonts/glyph` | 0 | 7.2s |  |
| 115 | `fonts/leading_define_font` | 0 | 21.6s |  |
| 116 | `fonts/leading_device_font` | 0 | 26.4s |  |
| 117 | `fonts/leading_embedded_font` | 0 | 7.4s |  |
| 118 | `gradient_issue_9892` | 0 | 20.2s |  |
| 119 | `gradient_nonsequential_ratios` | 0 | 20.1s |  |
| 120 | `gradient_radial_same_ratios` | 0 | 20.9s |  |
| 121 | `gradient_same_ratios` | 0 | 24.4s |  |
| 122 | `layout/line_vertical_align` | 0 | 31.8s |  |
| 123 | `opaque_background` | 0 | 1.5s |  |
| 124 | `scale_rotation_cache` | 106 | 25.0s |  |
| 125 | `scroll_rect_culling` | 0 | 31.9s |  |
| 126 | `simple_shapes/gradients/focal_radial` | 0 | 1.1s |  |
| 127 | `simple_shapes/gradients/gradients` | 0 | 1.1s |  |
| 128 | `simple_shapes/gradients/radial` | 0 | 1.2s |  |
| 129 | `simple_shapes/gradients/reflect` | 0 | 1.2s |  |
| 130 | `simple_shapes/gradients/repeat` | 0 | 1.2s |  |
| 131 | `simple_shapes/heavy_tesselation` | 0 | 50.4s |  |
| 132 | `simple_shapes/layers` | 0 | 0.9s |  |
| 133 | `simple_shapes/masks` | 0 | 1.0s |  |
| 134 | `simple_shapes/masks_equal_clipdepth` | 0 | 0.7s |  |
| 135 | `simple_shapes/overlaps` | 0 | 1.0s |  |
| 136 | `simple_shapes/scroll_rect_mask` | 0 | 0.8s |  |
| 137 | `simple_shapes/strokes/scale` | 0 | 0.7s |  |
| 138 | `simple_shapes/text_field_mask` | 0 | 0.7s |  |
| 139 | `simple_shapes/winding_rule` | 0 | 18.6s |  |
| 140 | `static_text_offstage` | 0 | 18.6s |  |
| 141 | `text/String_path_variable_button` | 0 | 1.5s |  |
| 142 | `video/colorconversion/h263` | 0 | 24.9s |  |
| 143 | `video/colorconversion/vp6` | 0 | 1.5s |  |
| 144 | `video/colorconversion/vp6a` | 0 | 1.7s |  |
| 145 | `video/deblocking` | 0 | 26.4s |  |
| 146 | `video/h264` | 0 | 25.6s |  |
| 147 | `video/h264_multinalu` | 0 | 24.6s |  |
| 148 | `video/vp6_alphaoffset` | 0 | 19.3s |  |
| 149 | `video/vp6_dispsize` | 0 | 19.4s |  |
| 150 | `video/vp6_inter_frames` | 0 | 20.5s |  |

## Ruffle-Matched Tests

**2 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `edittext/edittext_device_transform_metrics` | 8 | 8 | 6.0s |  |
| 2 | `edittext/edittext_device_transform_negative` | 41 | 41 | 6.2s |  |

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
