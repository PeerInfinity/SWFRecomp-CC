# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `662097b285bd`  
**Date:** 2026-12-24 03:16 UTC  
**Total duration:** 15h44m17s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 868 | 6 | 8 | 882 | 98.4% | 99.1% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1370 | 18 | 3 | 1391 | 98.5% | 99.8% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1571 | 1 | 2 | 1574 | 99.8% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 212 | 97 | 62 | 371 | 57.1% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 102 | 13 | 5 | 120 | 85.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 219 | 9 | 1 | 229 | 95.6% | 99.6% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 360 | 0 | 0 | 360 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4625** | **152** | **84** | **4861** | **95.1%** | **98.3%** | |
| **Total** (upstream + this project's own suite) | **4985** | **152** | **84** | **5221** | **95.5%** | **98.4%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 129,176 | 139,752 | 92.4% |
| avm2 | 174,503 | 174,767 | 99.8% |
| fonts | 1,174 | 1,188 | 98.8% |
| from_avmplus | 85,981 | 85,996 | 99.98% |
| from_gnash/actionscript.all | 79,720 | 124,052 | 64.3% |
| from_gnash/misc-ming.all | 5,421 | 5,952 | 91.1% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,420 | 2,484 | 97.4% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 4,233 | 4,233 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 366 | 415 | 88.2% |
| **Total** | **485,808** | **541,707** | **89.7%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 8 |
| avm2 | 3 |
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
| regression | - |
| stage3d | - |
| swf | - |
| text | - |
| timeline | - |
| visual | - |
| **Total** | **84** |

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
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| avm1 | 2 | - | 4 | - |
| avm2 | 6 | - | 9961 | - |
| from_avmplus | - | - | 8 | - |
| from_gnash/actionscript.all | - | - | 45 | - |
| from_gnash/misc-ming.all | - | - | 200 | - |
| from_gnash/misc-mtasc.all | - | - | 15 | - |
| from_gnash/misc-swfc.all | - | - | 35 | - |
| from_shumway | - | - | 6 | - |
| regression | 1 | - | 1 | - |

**avm1 — newly passing:** `jump_to_header`, `jump_to_unknown_tag`, `sandbox_type_remote`

**avm2 — newly passing:** `all_classes/display/swf10`, `all_classes/display/swf11`, `all_classes/display/swf12`, `all_classes/display/swf13`, `all_classes/display/swf30`, `bytearray_read_write_bytes`, `edittext_tab_stops`, `number_convert_errors`, `sandbox_type_remote`, `textblock_line_changes`, `textblock_recreateline`

**from_avmplus — newly passing:** `as3/Array/length_mods`, `regress/bug_539328`

**from_gnash/actionscript.all — newly passing:** `BitmapData-v8`, `String-v5`, `Transform-v8`, `XML-v5`

**from_gnash/misc-ming.all — newly passing:** `DrawingApiTest`, `TextSnapshotTest`, `init_action/InitActionTest`, `loading/LoadBitmapTest`, `loop/loop_test10`, `masks_test`

**from_gnash/misc-mtasc.all — newly passing:** `levels`

**from_gnash/misc-swfc.all — newly passing:** `action_execution_order_test10`, `movieclip_destruction_test1`, `registerclass_test3`

**from_shumway — newly passing:** `acid/acid-textfield`

**regression — newly passing:** `avm1_hittest_hairline`

*Comparing `a6c2271e396e` → `662097b285bd`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m05s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 25.0s — slowest: `aac` (27.6s)

### avm1

- **Pass:** 868/882 (98.4%)
- **Duration:** 1h41m58s across 30 shards
- **Lines:** 129,176/139,752 matching (92.4%)
- **Avg test duration:** 6.9s — slowest: `define_font_glyph_table_order` (48.6s)

### avm2

- **Pass:** 1370/1391 (98.5%)
- **Duration:** 5h01m30s across 30 shards
- **Lines:** 174,503/174,767 matching (99.8%)
- **Avg test duration:** 13.0s — slowest: `away3d_advanced_shallow_water_demo` (121.3s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 3m43s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 20.3s — slowest: `device_font_list` (35.3s)

### from_avmplus

- **Pass:** 1571/1574 (99.8%)
- **Duration:** 3h45m23s across 30 shards
- **Lines:** 85,981/85,996 matching (99.98%)
- **Avg test duration:** 8.6s — slowest: `ecma3/Statements/eregress_74474_002` (57.9s)

### from_gnash/actionscript.all

- **Pass:** 212/371 (57.1%)
- **Duration:** 40m42s across 30 shards
- **Lines:** 79,720/124,052 matching (64.3%)
- **Avg test duration:** 6.5s — slowest: `MovieClip-v7__fp19` (82.8s)

### from_gnash/misc-ming.all

- **Pass:** 102/120 (85.0%)
- **Duration:** 39m41s across 30 shards
- **Lines:** 5,421/5,952 matching (91.1%)
- **Avg test duration:** 19.8s — slowest: `matrix_test` (124.1s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m35s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 23.9s — slowest: `levels` (30.5s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m22s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 20.9s — slowest: `movieclip_destruction_test3__fp9` (30.5s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m24s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 22.9s — slowest: `trace-as2/arguments` (30.0s)

### from_shumway

- **Pass:** 219/229 (95.6%)
- **Duration:** 55m39s across 30 shards
- **Lines:** 2,420/2,484 matching (97.4%)
- **Avg test duration:** 14.5s — slowest: `acid/acid-large` (84.2s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m12s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.1s — slowest: `hitarea` (29.7s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 52s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 17.2s — slowest: `empty_url` (27.8s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m36s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 8.0s — slowest: `avm1_sprite_sc_ignored` (20.5s)

### regression

- **Pass:** 360/360 (100%)
- **Duration:** 1h22m14s across 30 shards
- **Lines:** 4,233/4,233 matching (100%)
- **Avg test duration:** 13.7s — slowest: `avm2_slot_default_template` (58.6s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m59s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 13.3s — slowest: `agal_dp3_attribute_formats` (30.7s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m06s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 14.0s — slowest: `swf_length_too_short_no_second_frame` (27.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m33s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 22.7s — slowest: `text_caret_placement_align` (37.7s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 7m28s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 21.3s — slowest: `swf_9_frame_script_button_order` (37.7s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 49m07s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 18.7s — slowest: `definefont4` (88.0s)
