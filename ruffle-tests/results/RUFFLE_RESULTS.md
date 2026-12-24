# Ruffle Test Results

*See [RUFFLE_RESULTS_FILTERED.md](RUFFLE_RESULTS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `b2dad8083129`  
**Date:** 2026-12-24 23:14 UTC  
**Total duration:** 9h03m00s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results.md) |
| avm1 | 874 | 4 | 4 | 882 | 99.1% | 99.5% | [details](../tests/swfs/avm1/_results/results.md) |
| avm2 | 1381 | 6 | 4 | 1391 | 99.3% | 99.7% | [details](../tests/swfs/avm2/_results/results.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results.md) |
| from_avmplus | 1572 | 0 | 2 | 1574 | 99.9% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results.md) |
| from_gnash/actionscript.all | 239 | 70 | 62 | 371 | 64.4% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results.md) |
| from_gnash/misc-ming.all | 105 | 9 | 6 | 120 | 87.5% | 95.0% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results.md) |
| from_shumway | 225 | 3 | 1 | 229 | 98.3% | 99.6% | [details](../tests/swfs/from_shumway/_results/results.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results.md) |
| regression | 465 | 0 | 0 | 465 | 100% | 100% | [details](../tests/swfs/regression/_results/results.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results.md) |
| **Upstream corpus** (all but regression) | **4681** | **97** | **83** | **4861** | **96.3%** | **98.3%** | |
| **Total** (upstream + this project's own suite) | **5146** | **97** | **83** | **5326** | **96.6%** | **98.4%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 135,571 | 139,752 | 97.0% |
| avm2 | 174,498 | 174,767 | 99.8% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,982 | 85,996 | 99.98% |
| from_gnash/actionscript.all | 83,030 | 124,052 | 66.9% |
| from_gnash/misc-ming.all | 5,533 | 5,952 | 93.0% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,461 | 2,484 | 99.1% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 8,522 | 8,522 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **500,008** | **545,996** | **91.6%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | 1 |
| avm1 | 4 |
| avm2 | 4 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 62 |
| from_gnash/misc-ming.all | 6 |
| from_gnash/misc-mtasc.all | - |
| from_gnash/misc-swfc.all | 1 |
| from_gnash/misc-swfmill.all | 1 |
| from_shumway | 1 |
| from_shumway/avm1 | - |
| import_assets | - |
| mixed_avm | 1 |
| regression | - |
| stage3d | - |
| swf | - |
| text | - |
| timeline | - |
| visual | - |
| **Total** | **83** |

## Near-Passing Tests (≥80% line match)

Tests with `output_mismatch` status but ≥80% of expected lines matching.

| Suite | Test | Match Rate |
|-------|------|----------:|
| from_gnash/misc-ming.all | action_order/PlaceAndRemove__fp9 | 100% |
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
| from_gnash/actionscript.all | Function-v7__fp13 | 99% |
| from_gnash/actionscript.all | Function-v7__fp18 | 99% |
| from_gnash/actionscript.all | Function-v8__fp13 | 99% |
| from_gnash/actionscript.all | Function-v8__fp18 | 99% |
| from_gnash/actionscript.all | Function-v6__fp13 | 99% |
| from_gnash/actionscript.all | Function-v6__fp18 | 99% |
| avm1 | movieclip_hittest_shapeflag | 99% |
| from_gnash/actionscript.all | XML-v8__fp9 | 98% |
| from_gnash/actionscript.all | XML-v6__fp9 | 98% |
| from_gnash/actionscript.all | XML-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v7__fp14 | 98% |
| from_gnash/actionscript.all | array-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v8__fp14 | 98% |
| from_gnash/actionscript.all | array-v8__fp9 | 98% |
| from_gnash/actionscript.all | array-v6__fp14 | 98% |
| from_gnash/actionscript.all | array-v6__fp9 | 98% |
| from_gnash/actionscript.all | XML-v5__fp9 | 98% |
| avm2 | loader_load | 98% |
| from_gnash/actionscript.all | Function-v7__fp14 | 97% |
| from_gnash/actionscript.all | Function-v7__fp9 | 97% |
| from_gnash/actionscript.all | Function-v8__fp14 | 97% |
| from_gnash/actionscript.all | Function-v8__fp9 | 97% |
| from_gnash/actionscript.all | Function-v6__fp14 | 97% |
| from_gnash/actionscript.all | Function-v6__fp9 | 97% |
| from_gnash/actionscript.all | getvariable-v6__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v7__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v8__fp9 | 95% |
| from_gnash/actionscript.all | Function-v5__fp14 | 95% |
| from_gnash/actionscript.all | Function-v5__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 94% |
| avm1 | netconnection_deserialize_amf0/array_constructor_unavailable | 91% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| avm1 | 4 | 1 | 6345 | 14 |
| avm2 | - | - | 95 | - |
| fonts | - | - | 14 | - |
| from_avmplus | - | - | 1 | - |
| from_gnash/actionscript.all | - | - | 3468 | 16 |
| from_gnash/misc-ming.all | - | 1 | 129 | 17 |
| from_shumway | - | - | 24 | - |
| visual | - | - | 49 | - |

**avm1 — newly passing:** `date`, `edittext_onscroller`, `global_proto_decls`, `set_property_values/swf4`, `target_paths/swf5`, `target_paths/swf6`

**avm1 — newly failing:** `netconnection_deserialize_amf0/array_constructor_unavailable`

**avm2 — newly passing:** `array_sort_swf10_64bit`, `blend_transform`, `coerce_to_primitive_side_effects_with_nulls`, `dictionary_weak_keys`, `error_1034_debug_string`, `loader_events_2`, `primitive_bound_methods`, `soundchannel_soundcomplete`, `uncaught_errors_stringified`

**fonts — newly passing:** `device_font_no_ink`

**from_avmplus — newly passing:** `as3/Types/Number/cos`

**from_gnash/actionscript.all — newly passing:** `ASnative-v5`, `ASnative-v6`, `ASnative-v7`, `ASnative-v8`, `Camera-v6`, `Camera-v7`, `Camera-v8`, `Date-v5`, `Date-v6`, `Date-v7`, `Date-v8`, `Math-v5`, `Math-v6`, `Math-v7`, `Math-v8`, `Microphone-v6`, `Microphone-v7`, `Microphone-v8`, `MovieClipLoader-v7`, `MovieClipLoader-v8`, `TextField-v6`, `TextField-v6__fp13`, `TextField-v7`, `TextField-v7__fp13`, `TextField-v8`, `TextField-v8__fp13`, `XML-v8`

**from_gnash/misc-ming.all — newly passing:** `DragDropTest`, `NetStream-SquareTest`, `PrototypeEventListeners`, `key_event_test`

**from_gnash/misc-ming.all — newly failing:** `PrototypeEventListeners__fp10`

**from_shumway — newly passing:** `acid/acid-text-x`, `as3-loader/LoaderTest`, `as3-loader/events/loader-events`, `flash_net_SharedObject`

**visual — newly passing:** `edittext/edittext_device_transform_metrics`, `edittext/edittext_device_transform_negative`

*Comparing `4ac92a1551ff` → `b2dad8083129`*

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 2 | 4 | 50.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m09s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 13.9s — slowest: `g711_event_alaw` (21.7s)

### avm1

- **Pass:** 874/882 (99.1%)
- **Duration:** 1h04m23s across 30 shards
- **Lines:** 135,571/139,752 matching (97.0%)
- **Avg test duration:** 4.3s — slowest: `netstream_play_flv_screen` (43.4s)

### avm2

- **Pass:** 1381/1391 (99.3%)
- **Duration:** 2h26m18s across 30 shards
- **Lines:** 174,498/174,767 matching (99.8%)
- **Avg test duration:** 6.3s — slowest: `away3d_advanced_shallow_water_demo` (87.4s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 2m51s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 15.5s — slowest: `embed_matching/fallback_preferences` (31.6s)

### from_avmplus

- **Pass:** 1572/1574 (99.9%)
- **Duration:** 1h16m17s across 30 shards
- **Lines:** 85,982/85,996 matching (99.98%)
- **Avg test duration:** 2.9s — slowest: `ecma3/Statements/eregress_74474_003` (55.0s)

### from_gnash/actionscript.all

- **Pass:** 239/371 (64.4%)
- **Duration:** 29m03s across 30 shards
- **Lines:** 83,030/124,052 matching (66.9%)
- **Avg test duration:** 4.7s — slowest: `TextField-v8__fp14` (52.0s)

### from_gnash/misc-ming.all

- **Pass:** 105/120 (87.5%)
- **Duration:** 31m21s across 30 shards
- **Lines:** 5,533/5,952 matching (93.0%)
- **Avg test duration:** 15.6s — slowest: `matrix_test` (107.2s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m30s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 23.4s — slowest: `implementsOpTest` (28.0s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 7m32s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 18.8s — slowest: `movieclip_destruction_test2` (29.6s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m19s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 22.7s — slowest: `registers__fp10` (30.1s)

### from_shumway

- **Pass:** 225/229 (98.3%)
- **Duration:** 40m58s across 30 shards
- **Lines:** 2,461/2,484 matching (99.1%)
- **Avg test duration:** 10.7s — slowest: `acid/acid-large` (69.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m05s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.6s — slowest: `text-bind` (27.7s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 43s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 14.4s — slowest: `empty_url` (21.8s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 23s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 1.9s — slowest: `avm2_loads_avm1` (3.2s)

### regression

- **Pass:** 465/465 (100%)
- **Duration:** 1h18m28s across 30 shards
- **Lines:** 8,522/8,522 matching (100%)
- **Avg test duration:** 10.1s — slowest: `avm2_external_interface_unavailable` (59.3s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 56s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 6.2s — slowest: `agal_dp3_attribute_formats` (24.2s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m36s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 10.7s — slowest: `swf_length_too_long` (27.0s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m20s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 16.6s — slowest: `text_caret_placement_align` (29.4s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 5m01s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 14.3s — slowest: `swf_9_frame_script_goto_later_clip` (29.3s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 38m40s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 14.7s — slowest: `definefont4` (94.2s)
