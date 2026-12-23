# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `48f6ca5978c0`  
**Date:** 2026-12-23 21:13 UTC  
**Total duration:** 15h16m38s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 799 | 8 | 66 | 873 | 91.5% | 92.4% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1321 | 33 | 36 | 1390 | 95.0% | 97.4% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 8 | 1 | 2 | 11 | 72.7% | 81.8% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1567 | 5 | 2 | 1574 | 99.6% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 198 | 111 | 62 | 371 | 53.4% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 79 | 30 | 11 | 120 | 65.8% | 90.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 17 | 5 | 2 | 24 | 70.8% | 91.7% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 218 | 10 | 1 | 229 | 95.2% | 99.6% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 348 | 0 | 1 | 349 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 153 | 2 | 2 | 157 | 97.5% | 98.7% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4454** | **210** | **187** | **4851** | **91.8%** | **96.1%** | |
| **Total** (upstream + this project's own suite) | **4802** | **210** | **188** | **5200** | **92.3%** | **96.4%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 127,988 | 139,671 | 91.6% |
| avm2 | 168,352 | 174,727 | 96.4% |
| fonts | 930 | 1,188 | 78.3% |
| from_avmplus | 85,956 | 85,996 | 99.95% |
| from_gnash/actionscript.all | 79,619 | 124,052 | 64.2% |
| from_gnash/misc-ming.all | 4,765 | 5,952 | 80.1% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 601 | 660 | 91.1% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,414 | 2,484 | 97.2% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 3,916 | 3,917 | 99.97% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 425 | 432 | 98.4% |
| visual | 336 | 415 | 81.0% |
| **Total** | **477,030** | **541,270** | **88.1%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 66 |
| avm2 | 36 |
| fonts | 2 |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 62 |
| from_gnash/misc-ming.all | 11 |
| from_gnash/misc-mtasc.all | - |
| from_gnash/misc-swfc.all | 2 |
| from_gnash/misc-swfmill.all | 1 |
| from_shumway | 1 |
| from_shumway/avm1 | - |
| import_assets | - |
| mixed_avm | 1 |
| regression | 1 |
| stage3d | - |
| swf | - |
| text | - |
| timeline | 1 |
| visual | 2 |
| **Total** | **188** |

## Near-Passing Tests (≥80% line match)

Tests with `output_mismatch` status but ≥80% of expected lines matching.

| Suite | Test | Match Rate |
|-------|------|----------:|
| from_gnash/actionscript.all | MovieClip-v8__fp13 | 100% |
| from_gnash/actionscript.all | MovieClip-v8__fp16 | 100% |
| from_gnash/actionscript.all | MovieClip-v8__fp21 | 100% |
| from_gnash/actionscript.all | MovieClip-v7__fp13 | 99% |
| from_gnash/actionscript.all | MovieClip-v7__fp16 | 99% |
| from_gnash/actionscript.all | MovieClip-v7__fp21 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp13 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp16 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp21 | 99% |
| avm1 | date | 99% |
| from_gnash/actionscript.all | array-v7__fp13 | 99% |
| from_gnash/actionscript.all | array-v7__fp17 | 99% |
| from_gnash/actionscript.all | array-v8__fp13 | 99% |
| from_gnash/actionscript.all | array-v8__fp17 | 99% |
| from_gnash/actionscript.all | array-v6__fp13 | 99% |
| from_gnash/actionscript.all | array-v6__fp17 | 99% |
| from_gnash/actionscript.all | Function-v7__fp13 | 99% |
| from_gnash/actionscript.all | Function-v7__fp18 | 99% |
| from_gnash/actionscript.all | Function-v8__fp13 | 99% |
| from_gnash/actionscript.all | Function-v8__fp18 | 99% |
| from_gnash/actionscript.all | Function-v6__fp13 | 99% |
| from_gnash/actionscript.all | Function-v6__fp18 | 99% |
| avm1 | movieclip_hittest_shapeflag | 99% |
| avm1 | bitmap_data_thorough/pixelDissolve | 99% |
| from_gnash/actionscript.all | XML-v8__fp9 | 98% |
| from_gnash/actionscript.all | XML-v6__fp9 | 98% |
| from_gnash/actionscript.all | XML-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v7__fp14 | 98% |
| from_gnash/actionscript.all | array-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v8__fp14 | 98% |
| from_gnash/actionscript.all | array-v8__fp9 | 98% |
| from_gnash/actionscript.all | array-v6__fp14 | 98% |
| from_gnash/actionscript.all | array-v6__fp9 | 98% |
| avm2 | loader_load | 98% |
| avm2 | allow_networking__internal | 97% |
| from_gnash/actionscript.all | Function-v7__fp14 | 97% |
| from_gnash/actionscript.all | Function-v7__fp9 | 97% |
| from_gnash/actionscript.all | Function-v8__fp14 | 97% |
| from_gnash/actionscript.all | Function-v8__fp9 | 97% |
| from_gnash/actionscript.all | Function-v6__fp14 | 97% |
| from_gnash/actionscript.all | Function-v6__fp9 | 97% |
| avm2 | allow_networking | 97% |
| from_gnash/actionscript.all | XML-v5__fp9 | 97% |
| regression | avm1_hittest_hairline | 96% |
| from_gnash/actionscript.all | getvariable-v6__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v7__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v8__fp9 | 95% |
| avm2 | bitmapdata_palettemap_coercion | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/actionscript.all | Function-v5__fp14 | 94% |
| from_gnash/actionscript.all | Function-v5__fp9 | 94% |
| avm1 | localconnection_serialize_xml_node_array | 92% |
| avm2 | xml_list_put | 92% |
| avm2 | get_qualified_class_name | 92% |
| avm1 | netconnection_deserialize_amf0/array_constructor_unavailable | 91% |
| avm2 | shared_object | 90% |
| avm1 | localconnection_deserialize_amf0_date_constructor_throwing_callback | 88% |
| avm1 | netconnection_serialize_xml_node | 88% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |
| avm1 | unload_movie_removed_clip_targets | 86% |
| avm1 | button_nested | 84% |
| from_gnash/misc-swfc.all | matrix_accuracy_test1 | 83% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 82% |
| avm2 | allow_networking__none | 82% |
| avm2 | get_qualified_super_class_name | 82% |
| avm2 | date_invalid | 81% |
| avm1 | localconnection_serialize_top_level_array_references | 80% |
| avm1 | netconnection_deserialize_amf0/ecma_array_length | 80% |
| avm2 | displayobject_rotation_nan_mirrored | 80% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| avm1 | 1 | - | - | - |
| avm2 | - | 4 | - | 23 |
| from_gnash/misc-swfc.all | 1 | - | - | - |

**avm2 — newly failing:** `allow_networking`, `allow_networking__internal`, `get_qualified_class_name`, `get_qualified_super_class_name`

*Comparing `e67d069f4504` → `48f6ca5978c0`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m06s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 25.3s — slowest: `aac` (33.0s)

### avm1

- **Pass:** 799/873 (91.5%)
- **Duration:** 1h43m48s across 30 shards
- **Lines:** 127,988/139,671 matching (91.6%)
- **Avg test duration:** 7.1s — slowest: `bitmapdata_generatefilterrect` (49.7s)

### avm2

- **Pass:** 1321/1390 (95.0%)
- **Duration:** 4h45m05s across 30 shards
- **Lines:** 168,352/174,727 matching (96.4%)
- **Avg test duration:** 12.3s — slowest: `away3d_advanced_shallow_water_demo` (84.6s)

### fonts

- **Pass:** 8/11 (72.7%)
- **Duration:** 3m48s across 30 shards
- **Lines:** 930/1,188 matching (78.3%)
- **Avg test duration:** 20.7s — slowest: `device_font_no_ink` (35.1s)

### from_avmplus

- **Pass:** 1567/1574 (99.6%)
- **Duration:** 3h39m25s across 30 shards
- **Lines:** 85,956/85,996 matching (99.95%)
- **Avg test duration:** 8.3s — slowest: `ecma3/Statements/eregress_74474_002` (57.6s)

### from_gnash/actionscript.all

- **Pass:** 198/371 (53.4%)
- **Duration:** 40m50s across 30 shards
- **Lines:** 79,619/124,052 matching (64.2%)
- **Avg test duration:** 6.6s — slowest: `MovieClip-v7__fp19` (81.2s)

### from_gnash/misc-ming.all

- **Pass:** 79/120 (65.8%)
- **Duration:** 38m25s across 30 shards
- **Lines:** 4,765/5,952 matching (80.1%)
- **Avg test duration:** 19.2s — slowest: `matrix_test` (102.9s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 1m46s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 11.8s — slowest: `TextFieldTest` (27.0s)

### from_gnash/misc-swfc.all

- **Pass:** 17/24 (70.8%)
- **Duration:** 8m22s across 30 shards
- **Lines:** 601/660 matching (91.1%)
- **Avg test duration:** 20.9s — slowest: `gotoFrameLabelAsFunction` (29.1s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m18s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 22.6s — slowest: `initaction_in_definesprite` (27.7s)

### from_shumway

- **Pass:** 218/229 (95.2%)
- **Duration:** 54m48s across 30 shards
- **Lines:** 2,414/2,484 matching (97.2%)
- **Avg test duration:** 14.3s — slowest: `acid/acid-large` (98.0s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m44s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 3.5s — slowest: `hitarea` (27.2s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 45s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 14.9s — slowest: `avm1_non_swf_import` (20.7s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m42s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 8.5s — slowest: `avm1_sprite_sc_ignored` (21.1s)

### regression

- **Pass:** 348/349 (99.7%)
- **Duration:** 1h19m16s across 30 shards
- **Lines:** 3,916/3,917 matching (99.97%)
- **Avg test duration:** 13.6s — slowest: `avm2_agi_shell` (40.5s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 2m02s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 13.5s — slowest: `agal_dp3_attribute_formats` (36.8s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m22s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 15.8s — slowest: `swf_length_too_short_no_second_frame` (28.1s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m17s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 21.4s — slowest: `auto_size/height` (40.9s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 7m12s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 20.5s — slowest: `frame_script_cleanup2` (35.3s)

### visual

- **Pass:** 153/157 (97.5%)
- **Duration:** 49m29s across 30 shards
- **Lines:** 336/415 matching (81.0%)
- **Avg test duration:** 18.9s — slowest: `definefont4` (79.6s)
