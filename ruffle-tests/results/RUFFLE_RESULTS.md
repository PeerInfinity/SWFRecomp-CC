# Ruffle Test Results

*See [RUFFLE_RESULTS_FILTERED.md](RUFFLE_RESULTS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `0d4c9e000d0e`  
**Date:** 2026-12-24 00:35 UTC  
**Total duration:** 13h10m28s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results.md) |
| avm1 | 855 | 8 | 19 | 882 | 96.9% | 97.8% | [details](../tests/swfs/avm1/_results/results.md) |
| avm2 | 1337 | 32 | 22 | 1391 | 96.1% | 98.4% | [details](../tests/swfs/avm2/_results/results.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results.md) |
| from_avmplus | 1567 | 5 | 2 | 1574 | 99.6% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results.md) |
| from_gnash/actionscript.all | 208 | 101 | 62 | 371 | 56.1% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results.md) |
| from_gnash/misc-ming.all | 96 | 19 | 5 | 120 | 80.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results.md) |
| from_gnash/misc-swfc.all | 18 | 5 | 1 | 24 | 75.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results.md) |
| from_shumway | 218 | 10 | 1 | 229 | 95.2% | 99.6% | [details](../tests/swfs/from_shumway/_results/results.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results.md) |
| regression | 349 | 0 | 1 | 350 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results.md) |
| **Upstream corpus** (all but regression) | **4557** | **188** | **116** | **4861** | **93.7%** | **97.6%** | |
| **Total** (upstream + this project's own suite) | **4906** | **188** | **117** | **5211** | **94.1%** | **97.8%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 129,442 | 139,752 | 92.6% |
| avm2 | 170,014 | 174,768 | 97.3% |
| fonts | 1,174 | 1,188 | 98.8% |
| from_avmplus | 85,956 | 85,996 | 99.95% |
| from_gnash/actionscript.all | 79,825 | 124,052 | 64.3% |
| from_gnash/misc-ming.all | 5,221 | 5,952 | 87.7% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 604 | 660 | 91.5% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,414 | 2,484 | 97.2% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 3,952 | 3,953 | 99.97% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 425 | 432 | 98.4% |
| visual | 366 | 415 | 88.2% |
| **Total** | **481,115** | **541,428** | **88.9%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | 1 |
| avm1 | 19 |
| avm2 | 22 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 62 |
| from_gnash/misc-ming.all | 5 |
| from_gnash/misc-mtasc.all | - |
| from_gnash/misc-swfc.all | 1 |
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
| visual | - |
| **Total** | **117** |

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
| avm1 | date | 99% |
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
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| avm2 | xml_list_put | 92% |
| avm2 | get_qualified_class_name | 92% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |
| avm1 | unload_movie_removed_clip_targets | 86% |
| avm1 | button_nested | 84% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 82% |
| avm2 | get_qualified_super_class_name | 82% |
| avm2 | date_invalid | 81% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| avm1 | 41 | - | 1186 | - |
| avm2 | 10 | - | 394 | - |
| fonts | 2 | - | 244 | - |
| from_gnash/actionscript.all | - | - | 236 | 30 |
| from_gnash/misc-ming.all | 7 | 1 | 467 | 11 |
| from_gnash/misc-swfc.all | 1 | - | 3 | - |
| visual | 2 | - | 30 | - |

**avm1 — newly passing:** `allow_networking`, `allow_networking__internal`, `allow_networking__none`, `bitmapdata_generatefilterrect`, `displacementmapfilter_components`, `file_reference_download_cancel_request`, `file_reference_download_request`, `file_reference_post_data`, `localconnection_deserialize_amf0_constructor_probe`, `localconnection_deserialize_amf0_date_argument_order`, `localconnection_deserialize_amf0_date_constructor_throwing_callback`, `localconnection_deserialize_amf0_date_constructor_throws`, `localconnection_deserialize_amf0_date_mutating_global_getter`, `localconnection_deserialize_amf0_date_native_constructor`, `localconnection_deserialize_date_invalid_binding`, `localconnection_serialize_deep_prototype_error`, `localconnection_serialize_strict_array_xml_stringification_error`, `localconnection_serialize_top_level_array_references`, `localconnection_serialize_xml_node`, `localconnection_serialize_xml_node_array`, `localconnection_shared_reference_table`, `localconnection_sibling_reference_state`, `localconnection_xml_reference_slot_behavior`, `netconnection_deserialize_amf0/array_constructor_unavailable`, `netconnection_deserialize_amf0/constructor_probe`, `netconnection_deserialize_amf0/date_constructor_throws`, `netconnection_deserialize_amf0/date_xml_edge_cases`, `netconnection_deserialize_amf0/ecma_array_length`, `netconnection_serialize_argument_order`, `netconnection_serialize_strict_array_xml_stringification_error`, `netconnection_serialize_xml_node`, `shared_object`, `shared_object_deserialize_amf0_date_reference_limit`, `shared_object_deserialize_amf0_hidden_date_binding`, `shared_object_deserialize_amf0_strict_array_date_fallback`, `shared_object_localhost_network`, `shared_object_serialize_amf0_xml_array_stringification_error`, `shared_object_serialize_amf0_xml_stringification_error`, `shared_object_serialize_amf0_xml_stringification_error_persists`, `system_capabilities_player_type`, `xml_stringification_error_stops_later_attribute_conversions`

**avm2 — newly passing:** `allow_networking`, `allow_networking__internal`, `allow_networking__none`, `amf0_date_xml_reference`, `bitmapdata_generatefilterrect`, `bitmapdata_generatefilterrect_offset_up`, `bitmapdata_palettemap_coercion`, `bitmapdata_palettemap_index`, `displacementmapfilter_components`, `displayobject_globaltolocal`, `displayobject_scale_fixed_point`, `shared_object`

**fonts — newly passing:** `embed_name_font_info_brute_force`, `embed_name_font_info_priority`

**from_gnash/actionscript.all — newly passing:** `Function-v5`, `Function-v5__fp13`, `NetConnection-v6`, `NetConnection-v7`, `NetConnection-v8`, `array-v5`, `array-v6`, `array-v7`, `array-v8`, `toString_valueOf-v5`

**from_gnash/misc-ming.all — newly passing:** `action_order/ActionOrderTest3`, `action_order/ActionOrderTest4`, `action_order/ActionOrderTest5`, `action_order/PlaceAndRemove`, `action_order/action_execution_order_extend_test`, `action_order/action_execution_order_test`, `action_order/action_execution_order_test6`, `callFunction_test`, `displaylist_depths/displaylist_depths_test`, `displaylist_depths/displaylist_depths_test2`, `displaylist_depths/displaylist_depths_test3`, `duplicate_movie_clip_test`, `loop/loop_test6`, `loop/loop_test7`, `path_format_test`, `register_class/RegisterClassTest4`, `register_class/registerClassTest2`, `replace_buttons1test`

**from_gnash/misc-ming.all — newly failing:** `action_order/action_execution_order_test__fp9`

**from_gnash/misc-swfc.all — newly passing:** `matrix_accuracy_test1`

**visual — newly passing:** `avm1_beginfill_undefined`, `avm2_fill_u32max`

*Comparing `48f6ca5978c0` → `0d4c9e000d0e`*

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 1 | 4 | 25.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m14s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 14.9s — slowest: `g711_event_mulaw` (24.1s)

### avm1

- **Pass:** 855/882 (96.9%)
- **Duration:** 1h22m57s across 30 shards
- **Lines:** 129,442/139,752 matching (92.6%)
- **Avg test duration:** 5.6s — slowest: `define_font_glyph_table_order` (44.1s)

### avm2

- **Pass:** 1337/1391 (96.1%)
- **Duration:** 4h07m31s across 30 shards
- **Lines:** 170,014/174,768 matching (97.3%)
- **Avg test duration:** 10.6s — slowest: `away3d_advanced_shallow_water_demo` (81.7s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 2m54s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 15.8s — slowest: `embed_matching/fallback_preferences` (35.3s)

### from_avmplus

- **Pass:** 1567/1574 (99.6%)
- **Duration:** 3h03m48s across 30 shards
- **Lines:** 85,956/85,996 matching (99.95%)
- **Avg test duration:** 7.0s — slowest: `ecma3/Statements/eregress_74474_003` (62.1s)

### from_gnash/actionscript.all

- **Pass:** 208/371 (56.1%)
- **Duration:** 36m10s across 30 shards
- **Lines:** 79,825/124,052 matching (64.3%)
- **Avg test duration:** 5.8s — slowest: `MovieClip-v6` (76.0s)

### from_gnash/misc-ming.all

- **Pass:** 96/120 (80.0%)
- **Duration:** 37m33s across 30 shards
- **Lines:** 5,221/5,952 matching (87.7%)
- **Avg test duration:** 18.7s — slowest: `matrix_test` (110.0s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 3m14s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 21.6s — slowest: `levels` (27.8s)

### from_gnash/misc-swfc.all

- **Pass:** 18/24 (75.0%)
- **Duration:** 7m51s across 30 shards
- **Lines:** 604/660 matching (91.5%)
- **Avg test duration:** 19.6s — slowest: `movieclip_destruction_test2` (28.5s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 7m57s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 21.7s — slowest: `registers__fp10` (27.6s)

### from_shumway

- **Pass:** 218/229 (95.2%)
- **Duration:** 46m43s across 30 shards
- **Lines:** 2,414/2,484 matching (97.2%)
- **Avg test duration:** 12.2s — slowest: `acid/acid-large` (58.3s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m23s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 3.0s — slowest: `hitarea` (25.3s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 39s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 13.0s — slowest: `empty_url` (20.4s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m21s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 6.7s — slowest: `avm1_sprite_sc_ignored` (21.5s)

### regression

- **Pass:** 349/350 (99.7%)
- **Duration:** 1h12m25s across 30 shards
- **Lines:** 3,952/3,953 matching (99.97%)
- **Avg test duration:** 12.4s — slowest: `avm2_layer_group_alpha_transparency` (43.4s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m39s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 11.1s — slowest: `agal_dp3_attribute_formats` (35.0s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m20s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 15.6s — slowest: `swf_length_too_long` (25.4s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m41s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 18.4s — slowest: `text_caret_placement_leading` (33.6s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 7m01s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 20.1s — slowest: `swf_9_frame_script_button_order` (33.6s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 40m59s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 15.6s — slowest: `definefont4` (113.7s)
