# Ruffle Test Results Diff

**Previous:** `48f6ca5978c0` (2026-12-20T09:47:39.323515+00:00)
**Current:** `0d4c9e000d0e` (2026-12-24T00:35:24.597271+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 1320 | 1337 | +17 |
| Total | 1373 | 1391 | +18 |
| Pass rate | 96.1% | 96.1% | 0% |
| Mismatched lines | 2435 | 4754 | +2319 |
|   Decreased | | | -394 |

## Newly Passing (12)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `allow_networking` | output_mismatch | 87/90 | 90/90 |
| `allow_networking__internal` | output_mismatch | 93/96 | 96/96 |
| `allow_networking__none` | output_mismatch | 118/144 | 144/144 |
| `amf0_date_xml_reference` | ruffle_matched | 11/13 | 13/13 |
| `bitmapdata_generatefilterrect` | output_mismatch | 33/275 | 275/275 |
| `bitmapdata_generatefilterrect_offset_up` | ruffle_matched | 1/11 | 11/11 |
| `bitmapdata_palettemap_coercion` | output_mismatch | 55/58 | 58/58 |
| `bitmapdata_palettemap_index` | output_mismatch | 3/4 | 4/4 |
| `displacementmapfilter_components` | output_mismatch | 34/48 | 48/48 |
| `displayobject_globaltolocal` | output_mismatch | 17/45 | 45/45 |
| `displayobject_scale_fixed_point` | output_mismatch | 19/79 | 79/79 |
| `shared_object` | output_mismatch | 18/20 | 20/20 |

## Added Tests (18)

| Test | Status | Lines |
|------|--------|-------|
| `bitmapdata_compare` | pass | 212/212 |
| `bitmapdata_merge` | pass | 1235/1235 |
| `bytearray_read_write_bytes` | ruffle_matched | 694/1311 |
| `date_invalid` | output_mismatch | 376/465 |
| `date_parse_formats` | output_mismatch | 113/152 |
| `displayobject_rotation_fixed_point` | pass | 110/110 |
| `displayobject_rotation_nan_mirrored` | pass | 5/5 |
| `displayobject_rotation_z` | ruffle_matched | 3/9 |
| `graphics_data_properties` | output_mismatch | 39/1346 |
| `graphics_draw_graphics_data` | ruffle_matched | 327/333 |
| `graphics_path_swf_12` | output_mismatch | 0/6 |
| `regexp_input_anchors` | output_mismatch | 86/209 |
| `regexp_split_empty_match` | output_mismatch | 162/264 |
| `shared_object__reload` | pass | 41/41 |
| `simplebutton_properties` | output_mismatch | 38/59 |
| `sprite_properties` | output_mismatch | 1/72 |
| `stage_align_scale_mode` | output_mismatch | 28/144 |
| `xml_list_put` | output_mismatch | 2458/2668 |
