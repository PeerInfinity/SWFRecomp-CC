# Ruffle Test Results Diff

**Previous:** `12953aa24a8f` (2026-12-24T00:32:33.274518+00:00)
**Current:** `0d4c9e000d0e` (2026-12-24T01:56:51.278894+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 1326 | 1338 | +12 |
| Total | 1391 | 1391 | 0 |
| Pass rate | 95.3% | 96.2% | +0.9% |
| Mismatched lines | 6341 | 4636 | -1705 |
|   Decreased | | | -1705 |

## Newly Passing (12)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `amf0_date_xml_reference` | ruffle_matched | 11/13 | 13/13 |
| `bitmapdata_compare` | output_mismatch | 62/212 | 212/212 |
| `bitmapdata_generatefilterrect` | output_mismatch | 33/275 | 275/275 |
| `bitmapdata_generatefilterrect_offset_up` | ruffle_matched | 1/11 | 11/11 |
| `bitmapdata_merge` | output_mismatch | 426/1235 | 1235/1235 |
| `bitmapdata_palettemap_coercion` | output_mismatch | 55/58 | 58/58 |
| `bitmapdata_palettemap_index` | output_mismatch | 3/4 | 4/4 |
| `displacementmapfilter_components` | output_mismatch | 34/48 | 48/48 |
| `displayobject_globaltolocal` | output_mismatch | 17/45 | 45/45 |
| `displayobject_rotation_fixed_point` | output_mismatch | 28/110 | 110/110 |
| `displayobject_rotation_nan_mirrored` | output_mismatch | 4/5 | 5/5 |
| `displayobject_scale_fixed_point` | output_mismatch | 19/79 | 79/79 |

## Status Changed (1)

| Test | Previous | Current | Lines (prev) | Lines (now) |
|------|----------|---------|--------------|-------------|
| `graphics_draw_graphics_data` | output_mismatch | ruffle_matched | 24/333 | 327/333 |
