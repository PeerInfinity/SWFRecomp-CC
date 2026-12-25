# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `8db0a63b1414`  
**Date:** 2026-12-25 19:23 UTC  
**Total duration:** 7h21m00s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 878 | 2 | 2 | 882 | 99.5% | 99.8% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1385 | 4 | 3 | 1392 | 99.5% | 99.8% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1572 | 0 | 2 | 1574 | 99.9% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 246 | 66 | 59 | 371 | 66.3% | 84.1% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 111 | 5 | 4 | 120 | 92.5% | 96.7% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 228 | 0 | 1 | 229 | 99.6% | 99.6% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 11 | 0 | 1 | 12 | 91.7% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 634 | 0 | 1 | 635 | 99.8% | 99.8% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4707** | **81** | **74** | **4862** | **96.8%** | **98.5%** | |
| **Total** (upstream + this project's own suite) | **5341** | **81** | **75** | **5497** | **97.2%** | **98.6%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 136,623 | 139,754 | 97.8% |
| avm2 | 174,838 | 174,963 | 99.9% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,982 | 85,996 | 99.98% |
| from_gnash/actionscript.all | 88,952 | 124,051 | 71.7% |
| from_gnash/misc-ming.all | 5,881 | 5,953 | 98.8% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,483 | 2,484 | 99.96% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 75 | 79 | 94.9% |
| regression | 19,845 | 19,846 | 99.99% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **519,039** | **557,518** | **93.1%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 2 |
| avm2 | 3 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 59 |
| from_gnash/misc-ming.all | 4 |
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
| timeline | - |
| visual | - |
| **Total** | **75** |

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
| regression | avm2_gradient_focal_steps | 99% |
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
| from_gnash/actionscript.all | Function-v5__fp14 | 95% |
| from_gnash/actionscript.all | Function-v5__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 94% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| regression | 4 | - | 48 | - |

**regression — newly passing:** `avm1_translucent_bitmap_high`, `avm1_translucent_bitmap_low`, `avm2_translucent_bitmap_high`, `avm2_translucent_bitmap_low`

*Comparing `3974aed1321f` → `8db0a63b1414`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 1m30s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 18.1s — slowest: `g711` (42.0s)

### avm1

- **Pass:** 878/882 (99.5%)
- **Duration:** 1h13m54s across 30 shards
- **Lines:** 136,623/139,754 matching (97.8%)
- **Avg test duration:** 5.0s — slowest: `movieclip_blend_mode_property` (63.7s)

### avm2

- **Pass:** 1385/1392 (99.5%)
- **Duration:** 1h55m36s across 30 shards
- **Lines:** 174,838/174,963 matching (99.9%)
- **Avg test duration:** 4.9s — slowest: `bitmapdata_accuracy` (135.6s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 47s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 4.3s — slowest: `device_font_kerning` (9.4s)

### from_avmplus

- **Pass:** 1572/1574 (99.9%)
- **Duration:** 1h42m39s across 30 shards
- **Lines:** 85,982/85,996 matching (99.98%)
- **Avg test duration:** 3.9s — slowest: `ecma3/GlobalObject/e15_1_2_3_1` (18.5s)

### from_gnash/actionscript.all

- **Pass:** 246/371 (66.3%)
- **Duration:** 36m57s across 30 shards
- **Lines:** 88,952/124,051 matching (71.7%)
- **Avg test duration:** 5.9s — slowest: `MovieClip-v8` (73.4s)

### from_gnash/misc-ming.all

- **Pass:** 111/120 (92.5%)
- **Duration:** 11m11s across 30 shards
- **Lines:** 5,881/5,953 matching (98.8%)
- **Avg test duration:** 5.6s — slowest: `matrix_test` (76.7s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 33s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 3.6s — slowest: `levels` (5.8s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 1m28s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 3.6s — slowest: `movieclip_destruction_test1` (5.2s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 1m03s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 2.8s — slowest: `trace-as2/this` (3.5s)

### from_shumway

- **Pass:** 228/229 (99.6%)
- **Duration:** 17m44s across 30 shards
- **Lines:** 2,483/2,484 matching (99.96%)
- **Avg test duration:** 4.6s — slowest: `acid/acid-large` (86.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m10s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.7s — slowest: `target` (3.5s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 1m06s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 22.1s — slowest: `avm1_non_swf_import` (36.1s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 37s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 3.0s — slowest: `avm2_loads_avm1_events` (4.1s)

### regression

- **Pass:** 634/635 (99.8%)
- **Duration:** 52m26s across 30 shards
- **Lines:** 19,845/19,846 matching (99.99%)
- **Avg test duration:** 4.9s — slowest: `avm2_gradient_after_bitmap_low` (91.5s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 55s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 6.1s — slowest: `agal_dp3_attribute_formats` (8.9s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 26s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 2.8s — slowest: `define_shape_style_count/swf1` (3.6s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 2m16s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 11.3s — slowest: `auto_size/return` (58.0s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 1m16s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 3.6s — slowest: `swf_9_frame_script_dynamic_goto_2` (4.5s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 16m18s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 6.2s — slowest: `definefont4` (113.6s)
