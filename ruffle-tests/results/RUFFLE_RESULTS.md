# Ruffle Test Results

*See [RUFFLE_RESULTS_FILTERED.md](RUFFLE_RESULTS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `662097b285bd`  
**Date:** 2026-12-24 03:37 UTC  
**Total duration:** 13h49m12s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results.md) |
| avm1 | 868 | 6 | 8 | 882 | 98.4% | 99.1% | [details](../tests/swfs/avm1/_results/results.md) |
| avm2 | 1369 | 18 | 4 | 1391 | 98.4% | 99.7% | [details](../tests/swfs/avm2/_results/results.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results.md) |
| from_avmplus | 1571 | 1 | 2 | 1574 | 99.8% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results.md) |
| from_gnash/actionscript.all | 212 | 97 | 62 | 371 | 57.1% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results.md) |
| from_gnash/misc-ming.all | 102 | 13 | 5 | 120 | 85.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results.md) |
| from_shumway | 219 | 9 | 1 | 229 | 95.6% | 99.6% | [details](../tests/swfs/from_shumway/_results/results.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results.md) |
| regression | 360 | 0 | 0 | 360 | 100% | 100% | [details](../tests/swfs/regression/_results/results.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results.md) |
| **Upstream corpus** (all but regression) | **4623** | **152** | **86** | **4861** | **95.1%** | **98.2%** | |
| **Total** (upstream + this project's own suite) | **4983** | **152** | **86** | **5221** | **95.4%** | **98.4%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 129,176 | 139,752 | 92.4% |
| avm2 | 174,385 | 174,767 | 99.8% |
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
| **Total** | **485,684** | **541,707** | **89.7%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | 1 |
| avm1 | 8 |
| avm2 | 4 |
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
| **Total** | **86** |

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

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 1 | 4 | 25.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m34s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 18.9s — slowest: `stream_incomplete_loop` (26.3s)

### avm1

- **Pass:** 868/882 (98.4%)
- **Duration:** 1h28m10s across 30 shards
- **Lines:** 129,176/139,752 matching (92.4%)
- **Avg test duration:** 6.0s — slowest: `define_font_glyph_table_order` (42.9s)

### avm2

- **Pass:** 1369/1391 (98.4%)
- **Duration:** 4h21m46s across 30 shards
- **Lines:** 174,385/174,767 matching (99.8%)
- **Avg test duration:** 11.3s — slowest: `away3d_advanced_shallow_water_demo` (107.7s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 3m23s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 18.4s — slowest: `device_font_kerning` (35.0s)

### from_avmplus

- **Pass:** 1571/1574 (99.8%)
- **Duration:** 3h11m29s across 30 shards
- **Lines:** 85,981/85,996 matching (99.98%)
- **Avg test duration:** 7.3s — slowest: `ecma3/Statements/eregress_74474_003` (65.1s)

### from_gnash/actionscript.all

- **Pass:** 212/371 (57.1%)
- **Duration:** 37m21s across 30 shards
- **Lines:** 79,720/124,052 matching (64.3%)
- **Avg test duration:** 6.0s — slowest: `MovieClip-v7__fp19` (90.3s)

### from_gnash/misc-ming.all

- **Pass:** 102/120 (85.0%)
- **Duration:** 38m31s across 30 shards
- **Lines:** 5,421/5,952 matching (91.1%)
- **Avg test duration:** 19.2s — slowest: `matrix_test` (82.8s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m24s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 22.7s — slowest: `exception` (26.9s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m15s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 20.6s — slowest: `matrix_accuracy_test1__fp9` (29.0s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m31s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 23.2s — slowest: `missing_bitmap` (31.0s)

### from_shumway

- **Pass:** 219/229 (95.6%)
- **Duration:** 48m17s across 30 shards
- **Lines:** 2,420/2,484 matching (97.4%)
- **Avg test duration:** 12.6s — slowest: `esc` (93.2s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m26s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 3.1s — slowest: `rollover` (27.6s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 55s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 18.4s — slowest: `avm1_non_swf_import` (27.6s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m28s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 7.3s — slowest: `avm1_sprite_sc_ignored` (26.3s)

### regression

- **Pass:** 360/360 (100%)
- **Duration:** 1h16m16s across 30 shards
- **Lines:** 4,233/4,233 matching (100%)
- **Avg test duration:** 12.7s — slowest: `avm2_group_alpha_layer_aadd` (51.2s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m37s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 10.8s — slowest: `agal_dp3_attribute_formats` (27.8s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m20s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 15.6s — slowest: `lzma_length_too_long` (26.4s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m04s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 20.3s — slowest: `text_caret_placement_scroll` (39.5s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 7m34s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 21.6s — slowest: `frame_script_cleanup_replace_then_goto` (37.6s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 41m42s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 15.9s — slowest: `definefont4` (114.4s)
