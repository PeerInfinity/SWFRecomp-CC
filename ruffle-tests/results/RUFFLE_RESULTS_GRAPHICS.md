# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `b2dad8083129`  
**Date:** 2026-12-24 22:59 UTC  
**Total duration:** 12h25m22s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 874 | 4 | 4 | 882 | 99.1% | 99.5% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1382 | 6 | 3 | 1391 | 99.4% | 99.8% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1572 | 0 | 2 | 1574 | 99.9% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 239 | 70 | 62 | 371 | 64.4% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 105 | 9 | 6 | 120 | 87.5% | 95.0% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 225 | 3 | 1 | 229 | 98.3% | 99.6% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 465 | 0 | 0 | 465 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4683** | **97** | **81** | **4861** | **96.3%** | **98.3%** | |
| **Total** (upstream + this project's own suite) | **5148** | **97** | **81** | **5326** | **96.7%** | **98.5%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 135,571 | 139,752 | 97.0% |
| avm2 | 174,616 | 174,767 | 99.9% |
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
| **Total** | **500,132** | **545,996** | **91.6%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 4 |
| avm2 | 3 |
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
| **Total** | **81** |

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
| avm2 | - | - | 51 | - |
| fonts | - | - | 14 | - |
| from_gnash/actionscript.all | - | - | 2797 | 16 |
| from_gnash/misc-ming.all | - | 1 | 129 | 17 |
| from_shumway | - | - | 24 | - |
| visual | - | - | 49 | - |

**avm1 — newly passing:** `date`, `edittext_onscroller`, `global_proto_decls`, `set_property_values/swf4`, `target_paths/swf5`, `target_paths/swf6`

**avm1 — newly failing:** `netconnection_deserialize_amf0/array_constructor_unavailable`

**avm2 — newly passing:** `array_sort_swf10_64bit`, `blend_transform`, `coerce_to_primitive_side_effects_with_nulls`, `dictionary_weak_keys`, `loader_events_2`, `primitive_bound_methods`

**fonts — newly passing:** `device_font_no_ink`

**from_gnash/actionscript.all — newly passing:** `Date-v5`, `Date-v6`, `Date-v7`, `Date-v8`, `TextField-v6`, `TextField-v6__fp13`, `TextField-v7`, `TextField-v7__fp13`, `TextField-v8`, `TextField-v8__fp13`, `XML-v8`

**from_gnash/misc-ming.all — newly passing:** `DragDropTest`, `NetStream-SquareTest`, `PrototypeEventListeners`, `key_event_test`

**from_gnash/misc-ming.all — newly failing:** `PrototypeEventListeners__fp10`

**from_shumway — newly passing:** `acid/acid-text-x`, `as3-loader/LoaderTest`, `as3-loader/events/loader-events`, `flash_net_SharedObject`

**visual — newly passing:** `edittext/edittext_device_transform_metrics`, `edittext/edittext_device_transform_negative`

*Comparing `6d130077c6ca` → `b2dad8083129`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m05s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 25.0s — slowest: `g711_event_mulaw` (29.4s)

### avm1

- **Pass:** 874/882 (99.1%)
- **Duration:** 1h51m33s across 30 shards
- **Lines:** 135,571/139,752 matching (97.0%)
- **Avg test duration:** 7.6s — slowest: `edittext_html_color` (49.4s)

### avm2

- **Pass:** 1382/1391 (99.4%)
- **Duration:** 3h16m00s across 30 shards
- **Lines:** 174,616/174,767 matching (99.9%)
- **Avg test duration:** 8.4s — slowest: `away3d_advanced_shallow_water_demo` (91.0s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 2m52s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 15.6s — slowest: `device_font_kerning` (27.7s)

### from_avmplus

- **Pass:** 1572/1574 (99.9%)
- **Duration:** 1h49m04s across 30 shards
- **Lines:** 85,982/85,996 matching (99.98%)
- **Avg test duration:** 4.1s — slowest: `ecma3/Statements/eregress_74474_002` (61.9s)

### from_gnash/actionscript.all

- **Pass:** 239/371 (64.4%)
- **Duration:** 44m38s across 30 shards
- **Lines:** 83,030/124,052 matching (66.9%)
- **Avg test duration:** 7.2s — slowest: `MovieClip-v6` (80.8s)

### from_gnash/misc-ming.all

- **Pass:** 105/120 (87.5%)
- **Duration:** 40m54s across 30 shards
- **Lines:** 5,533/5,952 matching (93.0%)
- **Avg test duration:** 20.4s — slowest: `matrix_test` (81.6s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m35s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 23.9s — slowest: `levels` (32.0s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m15s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 20.6s — slowest: `gotoFrameLabelAsFunction` (29.6s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m26s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 23.0s — slowest: `jump_to_prev_block` (29.7s)

### from_shumway

- **Pass:** 225/229 (98.3%)
- **Duration:** 48m22s across 30 shards
- **Lines:** 2,461/2,484 matching (99.1%)
- **Avg test duration:** 12.6s — slowest: `acid/acid-large` (72.5s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m13s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.1s — slowest: `hitarea` (29.4s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 51s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 17.0s — slowest: `avm1_non_swf_import` (24.3s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m05s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 5.5s — slowest: `avm1_sprite_sc_ignored` (28.9s)

### regression

- **Pass:** 465/465 (100%)
- **Duration:** 1h44m28s across 30 shards
- **Lines:** 8,522/8,522 matching (100%)
- **Avg test duration:** 13.4s — slowest: `avm2_json_roundtrip_bounded` (62.0s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m06s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 7.3s — slowest: `agal_dp3_attribute_formats` (20.8s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m29s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 16.6s — slowest: `swf_length_too_short_no_second_frame` (29.2s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m51s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 19.2s — slowest: `text_caret_placement_leading` (32.5s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 5m52s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 16.8s — slowest: `frame_script_cleanup` (30.5s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 46m35s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 17.8s — slowest: `definefont4` (122.8s)
