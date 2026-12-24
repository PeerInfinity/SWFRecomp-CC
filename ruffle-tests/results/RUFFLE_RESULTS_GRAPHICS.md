# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `0d4c9e000d0e`  
**Date:** 2026-12-24 01:56 UTC  
**Total duration:** 15h31m52s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 855 | 8 | 19 | 882 | 96.9% | 97.8% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1338 | 32 | 21 | 1391 | 96.2% | 98.5% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1567 | 5 | 2 | 1574 | 99.6% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 208 | 101 | 62 | 371 | 56.1% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 96 | 19 | 5 | 120 | 80.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 18 | 5 | 1 | 24 | 75.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 218 | 10 | 1 | 229 | 95.2% | 99.6% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 349 | 0 | 1 | 350 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4559** | **188** | **114** | **4861** | **93.8%** | **97.7%** | |
| **Total** (upstream + this project's own suite) | **4908** | **188** | **115** | **5211** | **94.2%** | **97.8%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 129,442 | 139,752 | 92.6% |
| avm2 | 170,132 | 174,768 | 97.3% |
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
| **Total** | **481,239** | **541,428** | **88.9%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 19 |
| avm2 | 21 |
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
| **Total** | **115** |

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
| avm1 | 32 | - | 474 | - |
| avm2 | 11 | - | 1705 | - |
| fonts | 2 | - | 244 | - |
| from_gnash/misc-ming.all | 7 | 1 | 440 | 11 |
| from_gnash/misc-swfc.all | 1 | - | 3 | - |
| visual | 2 | - | 30 | - |

**avm1 — newly passing:** `bitmapdata_copypixels_alpha_point`, `bitmapdata_copypixels_alpha_point_properties`, `bitmapdata_generatefilterrect`, `displacementmapfilter_components`, `localconnection_deserialize_amf0_constructor_probe`, `localconnection_deserialize_amf0_date_argument_order`, `localconnection_deserialize_amf0_date_constructor_throwing_callback`, `localconnection_deserialize_amf0_date_constructor_throws`, `localconnection_deserialize_amf0_date_mutating_global_getter`, `localconnection_deserialize_amf0_date_native_constructor`, `localconnection_deserialize_date_invalid_binding`, `localconnection_serialize_deep_prototype_error`, `localconnection_serialize_strict_array_xml_stringification_error`, `localconnection_serialize_top_level_array_references`, `localconnection_serialize_xml_node`, `localconnection_serialize_xml_node_array`, `localconnection_shared_reference_table`, `localconnection_sibling_reference_state`, `localconnection_xml_reference_slot_behavior`, `netconnection_deserialize_amf0/array_constructor_unavailable`, `netconnection_deserialize_amf0/constructor_probe`, `netconnection_deserialize_amf0/date_constructor_throws`, `netconnection_deserialize_amf0/date_xml_edge_cases`, `netconnection_deserialize_amf0/ecma_array_length`, `netconnection_serialize_argument_order`, `netconnection_serialize_strict_array_xml_stringification_error`, `netconnection_serialize_xml_node`, `rotation_table`, `shared_object_serialize_amf0_xml_array_stringification_error`, `shared_object_serialize_amf0_xml_stringification_error`, `shared_object_serialize_amf0_xml_stringification_error_persists`, `xml_stringification_error_stops_later_attribute_conversions`

**avm2 — newly passing:** `amf0_date_xml_reference`, `bitmapdata_compare`, `bitmapdata_generatefilterrect`, `bitmapdata_generatefilterrect_offset_up`, `bitmapdata_merge`, `bitmapdata_palettemap_coercion`, `bitmapdata_palettemap_index`, `displacementmapfilter_components`, `displayobject_globaltolocal`, `displayobject_rotation_fixed_point`, `displayobject_rotation_nan_mirrored`, `displayobject_scale_fixed_point`

**fonts — newly passing:** `embed_name_font_info_brute_force`, `embed_name_font_info_priority`

**from_gnash/misc-ming.all — newly passing:** `action_order/ActionOrderTest3`, `action_order/ActionOrderTest4`, `action_order/ActionOrderTest5`, `action_order/PlaceAndRemove`, `action_order/action_execution_order_extend_test`, `action_order/action_execution_order_test`, `action_order/action_execution_order_test6`, `displaylist_depths/displaylist_depths_test2`, `displaylist_depths/displaylist_depths_test3`, `loop/loop_test6`, `loop/loop_test7`, `register_class/RegisterClassTest4`, `register_class/registerClassTest2`

**from_gnash/misc-ming.all — newly failing:** `action_order/action_execution_order_test__fp9`

**from_gnash/misc-swfc.all — newly passing:** `matrix_accuracy_test1`

**visual — newly passing:** `avm1_beginfill_undefined`, `avm2_fill_u32max`

*Comparing `12953aa24a8f` → `0d4c9e000d0e`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m06s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 25.3s — slowest: `aac` (31.8s)

### avm1

- **Pass:** 855/882 (96.9%)
- **Duration:** 1h39m31s across 30 shards
- **Lines:** 129,442/139,752 matching (92.6%)
- **Avg test duration:** 6.7s — slowest: `focusrect_property_swf7` (47.7s)

### avm2

- **Pass:** 1338/1391 (96.2%)
- **Duration:** 4h51m21s across 30 shards
- **Lines:** 170,132/174,768 matching (97.3%)
- **Avg test duration:** 12.5s — slowest: `away3d_advanced_shallow_water_demo` (88.6s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 3m42s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 20.2s — slowest: `embed_matching/fallback_preferences` (36.6s)

### from_avmplus

- **Pass:** 1567/1574 (99.6%)
- **Duration:** 3h46m51s across 30 shards
- **Lines:** 85,956/85,996 matching (99.95%)
- **Avg test duration:** 8.6s — slowest: `ecma3/Statements/eregress_74474_002` (66.0s)

### from_gnash/actionscript.all

- **Pass:** 208/371 (56.1%)
- **Duration:** 40m51s across 30 shards
- **Lines:** 79,825/124,052 matching (64.3%)
- **Avg test duration:** 6.6s — slowest: `MovieClip-v7__fp19` (84.0s)

### from_gnash/misc-ming.all

- **Pass:** 96/120 (80.0%)
- **Duration:** 38m01s across 30 shards
- **Lines:** 5,221/5,952 matching (87.7%)
- **Avg test duration:** 19.0s — slowest: `matrix_test` (105.6s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 3m21s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 22.3s — slowest: `function_test` (26.6s)

### from_gnash/misc-swfc.all

- **Pass:** 18/24 (75.0%)
- **Duration:** 7m59s across 30 shards
- **Lines:** 604/660 matching (91.5%)
- **Avg test duration:** 20.0s — slowest: `movieclip_destruction_test3` (29.3s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m27s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 23.0s — slowest: `tags_after_last_showframe` (28.0s)

### from_shumway

- **Pass:** 218/229 (95.2%)
- **Duration:** 56m07s across 30 shards
- **Lines:** 2,414/2,484 matching (97.2%)
- **Avg test duration:** 14.7s — slowest: `acid/acid-large` (77.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m53s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 3.6s — slowest: `text-bind` (21.3s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 46s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 15.3s — slowest: `avm1_non_swf_import` (21.9s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m43s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 8.6s — slowest: `avm1_sprite_sc_ignored` (26.0s)

### regression

- **Pass:** 349/350 (99.7%)
- **Duration:** 1h20m37s across 30 shards
- **Lines:** 3,952/3,953 matching (99.97%)
- **Avg test duration:** 13.8s — slowest: `avm2_stroke_curve_scale_s16_w16_k1` (48.3s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m56s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 12.9s — slowest: `agal_dp3_attribute_formats` (35.9s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m21s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 15.7s — slowest: `lzma_length_too_long` (26.2s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m20s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 21.6s — slowest: `auto_size/height` (40.1s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 7m09s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 20.4s — slowest: `swf_9_event_goto_frame_script` (38.2s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 51m42s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 19.7s — slowest: `definefont4` (117.5s)
