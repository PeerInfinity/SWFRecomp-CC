# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `12953aa24a8f`  
**Date:** 2026-12-23 23:04 UTC  
**Total duration:** 15h47m04s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% ⚠️ | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 819 | 6 | 46 | 871 | 94.0% | 94.7% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1317 | 19 | 25 | 1361 | 96.8% | 98.2% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 8 | 1 | 2 | 11 | 72.7% ⚠️ | 81.8% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1567 | 5 | 0 | 1572 | 99.7% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 201 | 96 | 43 | 340 | 59.1% ⚠️ | 87.4% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 80 | 25 | 10 | 115 | 69.6% ⚠️ | 91.3% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% ⚠️ | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 16 | 4 | 1 | 21 | 76.2% ⚠️ | 95.2% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 19 | 1 | 1 | 21 | 90.5% ⚠️ | 95.2% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 209 | 6 | 0 | 215 | 97.2% ⚠️ | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 45 | 0 | 0 | 45 | 100% ⚠️ | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% ⚠️ | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 9 | 1 | 1 | 11 | 81.8% ⚠️ | 90.9% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 348 | 0 | 1 | 349 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% ⚠️ | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% ⚠️ | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 11 | 0 | 0 | 11 | 100% ⚠️ | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 18 | 1 | 1 | 20 | 90.0% ⚠️ | 95.0% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 148 | 2 | 2 | 152 | 97.4% ⚠️ | 98.7% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4455** | **169** | **132** | **4756** | **93.7%** | **97.2%** | |
| **Total** (upstream + this project's own suite) | **4803** | **169** | **133** | **5105** | **94.1%** | **97.4%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*71 tests ignored.*

### ⚠️ Incomplete Runs

- **audio**: 29/30 shards produced results (1 missing)
- **fonts**: 29/30 shards produced results (1 missing)
- **from_gnash/actionscript.all**: 29/30 shards produced results (1 missing)
- **from_gnash/misc-ming.all**: 29/30 shards produced results (1 missing)
- **from_gnash/misc-mtasc.all**: 29/30 shards produced results (1 missing)
- **from_gnash/misc-swfc.all**: 29/30 shards produced results (1 missing)
- **from_gnash/misc-swfmill.all**: 29/30 shards produced results (1 missing)
- **from_shumway**: 29/30 shards produced results (1 missing)
- **from_shumway/avm1**: 29/30 shards produced results (1 missing)
- **import_assets**: 29/30 shards produced results (1 missing)
- **mixed_avm**: 29/30 shards produced results (1 missing)
- **stage3d**: 29/30 shards produced results (1 missing)
- **swf**: 29/30 shards produced results (1 missing)
- **text**: 29/30 shards produced results (1 missing)
- **timeline**: 29/30 shards produced results (1 missing)
- **visual**: 29/30 shards produced results (1 missing)

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 124,724 | 128,453 | 97.1% |
| avm2 | 166,994 | 173,029 | 96.5% |
| fonts | 930 | 1,188 | 78.3% |
| from_avmplus | 85,944 | 85,970 | 99.97% |
| from_gnash/actionscript.all | 77,263 | 80,762 | 95.7% |
| from_gnash/misc-ming.all | 4,741 | 5,866 | 80.8% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 563 | 612 | 92.0% |
| from_gnash/misc-swfmill.all | 128 | 138 | 92.8% |
| from_shumway | 2,323 | 2,364 | 98.3% |
| from_shumway/avm1 *(nested)* | 483 | 483 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 49 | 71 | 69.0% |
| regression | 3,916 | 3,917 | 99.97% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 839 | 839 | 100% |
| timeline | 400 | 407 | 98.3% |
| visual | 336 | 415 | 81.0% |
| **Total** | **469,713** | **484,610** | **96.9%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 46 | 6 |
| avm2 | 25 | 19 |
| fonts | 2 | 1 |
| from_avmplus | - | 5 |
| from_gnash/actionscript.all | 43 | 96 |
| from_gnash/misc-ming.all | 10 | 25 |
| from_gnash/misc-mtasc.all | - | 2 |
| from_gnash/misc-swfc.all | 1 | 4 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | 6 |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | 1 |
| regression | 1 | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | 1 | 1 |
| visual | 2 | 2 |
| **Total** | **133** | **169** |

## Near-Passing Tests (≥80% line match)

Tests with `output_mismatch` status but ≥80% of expected lines matching.

| Suite | Test | Match Rate |
|-------|------|----------:|
| from_gnash/actionscript.all | array-v7__fp13 | 100% |
| from_gnash/actionscript.all | array-v7__fp17 | 100% |
| from_gnash/actionscript.all | array-v8__fp13 | 100% |
| from_gnash/actionscript.all | array-v8__fp17 | 100% |
| from_gnash/actionscript.all | MovieClip-v8__fp13 | 100% |
| from_gnash/actionscript.all | MovieClip-v8__fp16 | 100% |
| from_gnash/actionscript.all | MovieClip-v8__fp21 | 100% |
| from_gnash/actionscript.all | array-v6__fp13 | 100% |
| from_gnash/actionscript.all | array-v6__fp17 | 100% |
| from_gnash/actionscript.all | MovieClip-v7__fp13 | 99% |
| from_gnash/actionscript.all | MovieClip-v7__fp16 | 99% |
| from_gnash/actionscript.all | MovieClip-v7__fp21 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp13 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp16 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp21 | 99% |
| avm1 | date | 99% |
| from_gnash/actionscript.all | Function-v7__fp13 | 99% |
| from_gnash/actionscript.all | Function-v7__fp18 | 99% |
| from_gnash/actionscript.all | Function-v8__fp13 | 99% |
| from_gnash/actionscript.all | Function-v8__fp18 | 99% |
| from_gnash/actionscript.all | Function-v6__fp13 | 99% |
| from_gnash/actionscript.all | Function-v6__fp18 | 99% |
| from_gnash/actionscript.all | XML-v8__fp9 | 98% |
| from_gnash/actionscript.all | XML-v6__fp9 | 98% |
| from_gnash/actionscript.all | XML-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v7__fp14 | 98% |
| from_gnash/actionscript.all | array-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v8__fp14 | 98% |
| from_gnash/actionscript.all | array-v8__fp9 | 98% |
| from_gnash/actionscript.all | array-v6__fp14 | 98% |
| from_gnash/actionscript.all | array-v6__fp9 | 98% |
| from_gnash/actionscript.all | Function-v7__fp14 | 97% |
| from_gnash/actionscript.all | Function-v7__fp9 | 97% |
| from_gnash/actionscript.all | Function-v8__fp14 | 97% |
| from_gnash/actionscript.all | Function-v8__fp9 | 97% |
| from_gnash/actionscript.all | Function-v6__fp14 | 97% |
| from_gnash/actionscript.all | Function-v6__fp9 | 97% |
| from_gnash/actionscript.all | XML-v5__fp9 | 97% |
| regression | avm1_hittest_hairline | 96% |
| from_gnash/actionscript.all | getvariable-v6__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v7__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v8__fp9 | 95% |
| from_gnash/actionscript.all | Function-v5__fp14 | 95% |
| from_gnash/actionscript.all | Function-v5__fp9 | 95% |
| avm2 | bitmapdata_palettemap_coercion | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| avm1 | localconnection_serialize_xml_node_array | 92% |
| avm2 | xml_list_put | 92% |
| avm2 | get_qualified_class_name | 92% |
| avm1 | netconnection_deserialize_amf0/array_constructor_unavailable | 91% |
| avm1 | localconnection_deserialize_amf0_date_constructor_throwing_callback | 88% |
| avm1 | netconnection_serialize_xml_node | 88% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |
| avm1 | unload_movie_removed_clip_targets | 86% |
| avm1 | button_nested | 84% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 82% |
| avm2 | get_qualified_super_class_name | 82% |
| avm2 | date_invalid | 81% |
| avm1 | localconnection_serialize_top_level_array_references | 80% |
| avm1 | netconnection_deserialize_amf0/ecma_array_length | 80% |
| avm2 | displayobject_rotation_nan_mirrored | 80% |

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m21s across 29 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 28.2s — slowest: `aac` (33.4s)

### avm1

- **Pass:** 819/871 (94.0%)
- **Ignored:** 11 tests
- **Duration:** 1h45m01s across 30 shards
- **Lines:** 124,724/128,453 matching (97.1%)
- **Avg test duration:** 7.1s — slowest: `xml_has_child_nodes` (43.8s)

### avm2

- **Pass:** 1317/1361 (96.8%)
- **Ignored:** 30 tests
- **Duration:** 4h51m39s across 30 shards
- **Lines:** 166,994/173,029 matching (96.5%)
- **Avg test duration:** 12.5s — slowest: `away3d_advanced_shallow_water_demo` (120.2s)

### fonts

- **Pass:** 8/11 (72.7%)
- **Duration:** 3m58s across 29 shards
- **Lines:** 930/1,188 matching (78.3%)
- **Avg test duration:** 21.6s — slowest: `embed_matching/fallback_preferences` (36.3s)

### from_avmplus

- **Pass:** 1567/1572 (99.7%)
- **Ignored:** 2 tests
- **Duration:** 3h47m07s across 30 shards
- **Lines:** 85,944/85,970 matching (99.97%)
- **Avg test duration:** 8.6s — slowest: `ecma3/Statements/eregress_74474_003` (61.7s)

### from_gnash/actionscript.all

- **Pass:** 201/340 (59.1%)
- **Ignored:** 19 tests
- **Duration:** 41m15s across 29 shards
- **Lines:** 77,263/80,762 matching (95.7%)
- **Avg test duration:** 7.0s — slowest: `MovieClip-v7__fp19` (71.1s)

### from_gnash/misc-ming.all

- **Pass:** 80/115 (69.6%)
- **Ignored:** 1 tests
- **Duration:** 40m08s across 29 shards
- **Lines:** 4,741/5,866 matching (80.8%)
- **Avg test duration:** 20.7s — slowest: `matrix_test` (131.1s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 3m49s across 29 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 25.5s — slowest: `TextFieldTest` (28.1s)

### from_gnash/misc-swfc.all

- **Pass:** 16/21 (76.2%)
- **Ignored:** 2 tests
- **Duration:** 8m41s across 29 shards
- **Lines:** 563/612 matching (92.0%)
- **Avg test duration:** 23.5s — slowest: `edittext_test1` (32.3s)

### from_gnash/misc-swfmill.all

- **Pass:** 19/21 (90.5%)
- **Duration:** 8m17s across 29 shards
- **Lines:** 128/138 matching (92.8%)
- **Avg test duration:** 23.7s — slowest: `dict_cross` (30.8s)

### from_shumway

- **Pass:** 209/215 (97.2%)
- **Ignored:** 6 tests
- **Duration:** 57m58s across 29 shards
- **Lines:** 2,323/2,364 matching (98.3%)
- **Avg test duration:** 15.5s — slowest: `acid/acid-large` (96.8s)

### from_shumway/avm1

- **Pass:** 45/45 (100%)
- **Duration:** 3m07s across 29 shards
- **Lines:** 483/483 matching (100%)
- **Avg test duration:** 4.1s — slowest: `text-bind` (26.8s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 52s across 29 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 17.4s — slowest: `empty_url` (28.0s)

### mixed_avm

- **Pass:** 9/11 (81.8%)
- **Duration:** 1m29s across 29 shards
- **Lines:** 49/71 matching (69.0%)
- **Avg test duration:** 8.1s — slowest: `avm1_sprite_sc_ignored` (27.9s)

### regression

- **Pass:** 348/349 (99.7%)
- **Duration:** 1h23m29s across 30 shards
- **Lines:** 3,916/3,917 matching (99.97%)
- **Avg test duration:** 14.3s — slowest: `avm2_stroke_curve_scale_s16_w16_k1` (42.0s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 2m09s across 29 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 14.3s — slowest: `agal_dp3_attribute_formats` (38.0s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m41s across 29 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 17.9s — slowest: `convolution_filter_big_matrix` (28.1s)

### text

- **Pass:** 11/11 (100%)
- **Duration:** 3m55s across 29 shards
- **Lines:** 839/839 matching (100%)
- **Avg test duration:** 21.4s — slowest: `auto_size/height` (40.2s)

### timeline

- **Pass:** 18/20 (90.0%)
- **Duration:** 7m35s across 29 shards
- **Lines:** 400/407 matching (98.3%)
- **Avg test duration:** 22.8s — slowest: `frame_script_button_order` (36.5s)

### visual

- **Pass:** 148/152 (97.4%)
- **Duration:** 51m21s across 29 shards
- **Lines:** 336/415 matching (81.0%)
- **Avg test duration:** 20.2s — slowest: `definefont4` (75.3s)
