# Graphics vs Trace Mode Differences

Trace: 1337/1391 passing | Graphics: 1326/1391 passing

## Graphics Regressions (12 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `amf0_date_xml_reference` | Ruffle Matched | 11/13 lines match |
| 2 | `bitmapdata_compare` | Output Mismatch | 62/212 lines match |
| 3 | `bitmapdata_generatefilterrect` | Output Mismatch | 33/275 lines match |
| 4 | `bitmapdata_generatefilterrect_offset_up` | Ruffle Matched | 1/11 lines match |
| 5 | `bitmapdata_merge` | Output Mismatch | 426/1235 lines match |
| 6 | `bitmapdata_palettemap_coercion` | Output Mismatch | 55/58 lines match |
| 7 | `bitmapdata_palettemap_index` | Output Mismatch | 3/4 lines match |
| 8 | `displacementmapfilter_components` | Output Mismatch | 34/48 lines match |
| 9 | `displayobject_globaltolocal` | Output Mismatch | 17/45 lines match |
| 10 | `displayobject_rotation_fixed_point` | Output Mismatch | 28/110 lines match |
| 11 | `displayobject_rotation_nan_mirrored` | Output Mismatch | 4/5 lines match |
| 12 | `displayobject_scale_fixed_point` | Output Mismatch | 19/79 lines match |

## Graphics Improvements (1 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `audio_computespectrum` | Output Mismatch | 0/118 lines match |
