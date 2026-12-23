# Ruffle Test Results

*See [RUFFLE_RESULTS_FILTERED.md](RUFFLE_RESULTS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `48f6ca5978c0`  
**Date:** 2026-12-20 09:47 UTC  
**Total duration:** 10h49m05s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results.md) |
| avm1 | 798 | 7 | 59 | 864 | 92.4% | 93.2% | [details](../tests/swfs/avm1/_results/results.md) |
| avm2 | 1320 | 31 | 22 | 1373 | 96.1% | 98.4% | [details](../tests/swfs/avm2/_results/results.md) |
| fonts | 8 | 1 | 2 | 11 | 72.7% | 81.8% | [details](../tests/swfs/fonts/_results/results.md) |
| from_avmplus | 1567 | 5 | 2 | 1574 | 99.6% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results.md) |
| from_gnash/actionscript.all | 198 | 111 | 62 | 371 | 53.4% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results.md) |
| from_gnash/misc-ming.all | 79 | 30 | 11 | 120 | 65.8% | 90.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results.md) |
| from_gnash/misc-swfc.all | 17 | 5 | 2 | 24 | 70.8% | 91.7% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results.md) |
| from_shumway | 218 | 10 | 1 | 229 | 95.2% | 99.6% | [details](../tests/swfs/from_shumway/_results/results.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results.md) |
| regression | 348 | 0 | 1 | 349 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results.md) |
| visual | 153 | 2 | 2 | 157 | 97.5% | 98.7% | [details](../tests/swfs/visual/_results/results.md) |
| **Upstream corpus** (all but regression) | **4451** | **207** | **167** | **4825** | **92.2%** | **96.5%** | |
| **Total** (upstream + this project's own suite) | **4799** | **207** | **168** | **5174** | **92.8%** | **96.8%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 127,829 | 139,323 | 91.8% |
| avm2 | 163,692 | 166,127 | 98.5% |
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
| **Total** | **472,205** | **532,322** | **88.7%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | 1 |
| avm1 | 59 |
| avm2 | 22 |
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
| **Total** | **168** |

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
| avm1 | localconnection_serialize_top_level_array_references | 80% |
| avm1 | netconnection_deserialize_amf0/ecma_array_length | 80% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| avm1 | 1 | 1 | - | - |
| avm2 | - | 2 | - | 6 |
| from_gnash/misc-swfc.all | 1 | - | - | - |

**avm2 — newly failing:** `get_qualified_class_name`, `get_qualified_super_class_name`

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 1 | 4 | 25.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m27s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 17.4s — slowest: `stream_incomplete_loop` (25.3s)

### avm1

- **Pass:** 798/864 (92.4%)
- **Duration:** 49m28s across 30 shards
- **Lines:** 127,829/139,323 matching (91.8%)
- **Avg test duration:** 3.4s — slowest: `netstream_play_flv_screen` (41.0s)

### avm2

- **Pass:** 1320/1373 (96.1%)
- **Duration:** 3h24m27s across 30 shards
- **Lines:** 163,692/166,127 matching (98.5%)
- **Avg test duration:** 8.9s — slowest: `away3d_advanced_shallow_water_demo` (85.8s)

### fonts

- **Pass:** 8/11 (72.7%)
- **Duration:** 3m08s across 30 shards
- **Lines:** 930/1,188 matching (78.3%)
- **Avg test duration:** 17.1s — slowest: `device_font_kerning` (33.4s)

### from_avmplus

- **Pass:** 1567/1574 (99.6%)
- **Duration:** 3h03m39s across 30 shards
- **Lines:** 85,956/85,996 matching (99.95%)
- **Avg test duration:** 7.0s — slowest: `ecma3/Statements/eregress_74474_003` (56.6s)

### from_gnash/actionscript.all

- **Pass:** 198/371 (53.4%)
- **Duration:** 25m02s across 30 shards
- **Lines:** 79,619/124,052 matching (64.2%)
- **Avg test duration:** 4.0s — slowest: `MovieClip-v8` (71.5s)

### from_gnash/misc-ming.all

- **Pass:** 79/120 (65.8%)
- **Duration:** 25m55s across 30 shards
- **Lines:** 4,765/5,952 matching (80.1%)
- **Avg test duration:** 12.9s — slowest: `matrix_test` (88.9s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 1m38s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 10.9s — slowest: `function_test` (25.2s)

### from_gnash/misc-swfc.all

- **Pass:** 17/24 (70.8%)
- **Duration:** 6m37s across 30 shards
- **Lines:** 601/660 matching (91.1%)
- **Avg test duration:** 16.5s — slowest: `action_execution_order_test12` (28.6s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 5m20s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 14.5s — slowest: `background` (25.6s)

### from_shumway

- **Pass:** 218/229 (95.2%)
- **Duration:** 41m02s across 30 shards
- **Lines:** 2,414/2,484 matching (97.2%)
- **Avg test duration:** 10.7s — slowest: `acid/acid-large` (89.9s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 1m48s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.3s — slowest: `hitarea` (25.9s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 50s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 16.6s — slowest: `avm1_non_swf_import` (27.2s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m01s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 5.1s — slowest: `avm2_loads_avm1_events` (8.8s)

### regression

- **Pass:** 348/349 (99.7%)
- **Duration:** 51m47s across 30 shards
- **Lines:** 3,916/3,917 matching (99.97%)
- **Avg test duration:** 8.9s — slowest: `avm2_edittext_selection_cxform` (32.4s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m42s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 11.4s — slowest: `agal_dp3_attribute_formats` (28.1s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m37s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 10.8s — slowest: `define_shape_style_count/swf1` (26.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m06s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 20.5s — slowest: `auto_size/return` (34.5s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 3m11s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 9.1s — slowest: `frame_script_cleanup_replace_then_goto` (32.6s)

### visual

- **Pass:** 153/157 (97.5%)
- **Duration:** 35m10s across 30 shards
- **Lines:** 336/415 matching (81.0%)
- **Avg test duration:** 13.4s — slowest: `definefont4` (85.5s)
