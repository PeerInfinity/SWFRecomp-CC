# Ruffle Test Results Diff

**Previous:** `627aab5cee57` (2026-12-02T19:18:28.234108+00:00)
**Current:** `48f6ca5978c0` (2026-12-23T21:13:53.439485+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 1320 | 1321 | +1 |
| Total | 1355 | 1390 | +35 |
| Pass rate | 97.4% | 95.0% | -2.4% |
| Mismatched lines | 1347 | 6375 | +5028 |
|   Increased | | | +23 |

## Newly Failing (4)

| Test | New Status | Lines (prev) | Lines (now) |
|------|-----------|--------------|-------------|
| `allow_networking` | output_mismatch | 81/81 | 87/90 |
| `allow_networking__internal` | output_mismatch | 87/87 | 93/96 |
| `get_qualified_class_name` | output_mismatch | 20/20 | 22/24 |
| `get_qualified_super_class_name` | output_mismatch | 18/18 | 18/22 |

## Added Tests (35)

| Test | Status | Lines |
|------|--------|-------|
| `amf0_date_xml_reference` | ruffle_matched | 11/13 |
| `array_call_element` | pass | 2/2 |
| `bitmapdata_compare` | output_mismatch | 62/212 |
| `bitmapdata_generatefilterrect` | output_mismatch | 33/275 |
| `bitmapdata_generatefilterrect_offset_up` | ruffle_matched | 1/11 |
| `bitmapdata_merge` | output_mismatch | 426/1235 |
| `bitmapdata_palettemap_coercion` | output_mismatch | 55/58 |
| `bitmapdata_palettemap_index` | output_mismatch | 3/4 |
| `bytearray_read_write_bytes` | ruffle_matched | 694/1311 |
| `date_invalid` | output_mismatch | 376/465 |
| `date_parse_formats` | output_mismatch | 113/152 |
| `displacement_map_filter_disposed_map` | pass | 8/8 |
| `displayobject_globaltolocal` | output_mismatch | 17/45 |
| `displayobject_rotation_fixed_point` | output_mismatch | 28/110 |
| `displayobject_rotation_nan_mirrored` | output_mismatch | 4/5 |
| `displayobject_rotation_z` | ruffle_matched | 3/9 |
| `displayobject_scale_fixed_point` | output_mismatch | 19/79 |
| `enum_string_values` | output_mismatch | 199/757 |
| `graphics_data_properties` | output_mismatch | 39/1346 |
| `graphics_draw_graphics_data` | output_mismatch | 24/333 |
| `graphics_path_swf_12` | output_mismatch | 0/6 |
| `loader_image_root` | output_mismatch | 33/45 |
| `regexp_input_anchors` | output_mismatch | 86/209 |
| `regexp_split_empty_match` | output_mismatch | 162/264 |
| `simplebutton_properties` | output_mismatch | 38/59 |
| `sprite_properties` | output_mismatch | 1/72 |
| `stage_align_scale_mode` | output_mismatch | 28/144 |
| `swf_9_goto_in_added_handler` | ruffle_matched | 12/19 |
| `swf_9_goto_in_added_handler_order` | ruffle_matched | 8/21 |
| `swf_9_goto_in_added_to_stage_handler` | ruffle_matched | 12/19 |
| `swf_9_goto_in_enter_frame_handler` | pass | 19/19 |
| `swf_9_goto_in_exit_frame_handler` | pass | 19/19 |
| `swf_9_goto_in_frame_constructed_handler` | ruffle_matched | 15/19 |
| `swf_9_goto_in_removed_from_stage_handler` | pass | 19/19 |
| `xml_list_put` | output_mismatch | 2458/2668 |

## Line Count Changed (2)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `element_format_properties` | pass | 235/235 | 301/301 | 0 |
| `allow_networking__none` | output_mismatch | 118/133 | 118/144 | +11 |
