# Ruffle Test Results

*See [RUFFLE_RESULTS_FILTERED.md](RUFFLE_RESULTS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `d1d5ee7ae27b`  
**Date:** 2026-12-24 11:04 UTC  
**Total duration:** 12h51m08s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results.md) |
| avm1 | 869 | 6 | 7 | 882 | 98.5% | 99.2% | [details](../tests/swfs/avm1/_results/results.md) |
| avm2 | 1372 | 15 | 4 | 1391 | 98.6% | 99.7% | [details](../tests/swfs/avm2/_results/results.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results.md) |
| from_avmplus | 1571 | 1 | 2 | 1574 | 99.8% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results.md) |
| from_gnash/actionscript.all | 212 | 97 | 62 | 371 | 57.1% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results.md) |
| from_gnash/misc-ming.all | 102 | 13 | 5 | 120 | 85.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results.md) |
| from_shumway | 221 | 7 | 1 | 229 | 96.5% | 99.6% | [details](../tests/swfs/from_shumway/_results/results.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results.md) |
| regression | 428 | 0 | 0 | 428 | 100% | 100% | [details](../tests/swfs/regression/_results/results.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results.md) |
| **Upstream corpus** (all but regression) | **4629** | **147** | **85** | **4861** | **95.2%** | **98.3%** | |
| **Total** (upstream + this project's own suite) | **5057** | **147** | **85** | **5289** | **95.6%** | **98.4%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 129,240 | 139,752 | 92.5% |
| avm2 | 174,403 | 174,767 | 99.8% |
| fonts | 1,174 | 1,188 | 98.8% |
| from_avmplus | 85,981 | 85,996 | 99.98% |
| from_gnash/actionscript.all | 79,578 | 124,052 | 64.1% |
| from_gnash/misc-ming.all | 5,421 | 5,952 | 91.1% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,437 | 2,484 | 98.1% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 7,444 | 7,444 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 366 | 415 | 88.2% |
| **Total** | **488,852** | **544,918** | **89.7%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | 1 |
| avm1 | 7 |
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
| **Total** | **85** |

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
| avm1 | 1 | - | 71 | 7 |
| avm2 | - | - | 18 | - |
| from_gnash/actionscript.all | - | - | 257 | 399 |
| from_shumway | - | - | 17 | - |

**avm1 — newly passing:** `bitmap_data_thorough/pixelDissolve`

**avm2 — newly passing:** `bounds_mode`, `displayobject_rotation_z`, `graphics_draw_graphics_data`

**from_shumway — newly passing:** `acid/acid-shapes-testing`, `getobjectsunderpoint`

*Comparing `662097b285bd` → `d1d5ee7ae27b`*

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 1 | 4 | 25.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m22s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 16.4s — slowest: `g711_event_mulaw` (24.5s)

### avm1

- **Pass:** 869/882 (98.5%)
- **Duration:** 1h08m58s across 30 shards
- **Lines:** 129,240/139,752 matching (92.5%)
- **Avg test duration:** 4.7s — slowest: `define_font_glyph_table_order` (49.3s)

### avm2

- **Pass:** 1372/1391 (98.6%)
- **Duration:** 4h04m13s across 30 shards
- **Lines:** 174,403/174,767 matching (99.8%)
- **Avg test duration:** 10.5s — slowest: `away3d_advanced_shallow_water_demo` (81.0s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 3m06s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 16.9s — slowest: `device_font_kerning` (30.7s)

### from_avmplus

- **Pass:** 1571/1574 (99.8%)
- **Duration:** 3h09m27s across 30 shards
- **Lines:** 85,981/85,996 matching (99.98%)
- **Avg test duration:** 7.2s — slowest: `ecma3/Statements/eregress_74474_003` (65.0s)

### from_gnash/actionscript.all

- **Pass:** 212/371 (57.1%)
- **Duration:** 31m28s across 30 shards
- **Lines:** 79,578/124,052 matching (64.1%)
- **Avg test duration:** 5.1s — slowest: `MovieClip-v8` (71.7s)

### from_gnash/misc-ming.all

- **Pass:** 102/120 (85.0%)
- **Duration:** 34m51s across 30 shards
- **Lines:** 5,421/5,952 matching (91.1%)
- **Avg test duration:** 17.4s — slowest: `matrix_test` (82.2s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m26s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 22.9s — slowest: `inheritance` (26.8s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 7m08s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 17.8s — slowest: `movieclip_destruction_test3__fp9` (27.5s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 7m59s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 21.8s — slowest: `trace-as2/arguments` (27.1s)

### from_shumway

- **Pass:** 221/229 (96.5%)
- **Duration:** 45m11s across 30 shards
- **Lines:** 2,437/2,484 matching (98.1%)
- **Avg test duration:** 11.8s — slowest: `acid/acid-large` (67.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m09s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.7s — slowest: `label` (22.8s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 44s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 14.7s — slowest: `avm1_non_swf_import` (22.1s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m28s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 7.3s — slowest: `avm1_sprite_sc_ignored` (23.0s)

### regression

- **Pass:** 428/428 (100%)
- **Duration:** 1h18m21s across 30 shards
- **Lines:** 7,444/7,444 matching (100%)
- **Avg test duration:** 11.0s — slowest: `avm2_misc_rules` (47.5s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m35s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 10.6s — slowest: `agal_dp3_attribute_formats` (27.0s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m35s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 10.5s — slowest: `lzma_length_too_long` (25.0s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m50s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 19.2s — slowest: `text_caret_placement_scroll` (35.5s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 5m51s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 16.7s — slowest: `swf_9_frame_script_button_order` (34.8s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 38m16s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 14.6s — slowest: `definefont4` (94.8s)
