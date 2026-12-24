# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `a6c2271e396e`  
**Date:** 2026-12-24 02:57 UTC  
**Total duration:** 14h51m47s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 861 | 5 | 5 | 871 | 98.9% | 99.4% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1351 | 12 | 5 | 1368 | 98.8% | 99.6% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1569 | 3 | 0 | 1572 | 99.8% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 208 | 101 | 43 | 352 | 59.1% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 95 | 19 | 5 | 119 | 79.8% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 18 | 5 | 1 | 24 | 75.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 217 | 6 | 0 | 223 | 97.3% | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 352 | 0 | 1 | 353 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4580** | **158** | **61** | **4799** | **95.4%** | **98.7%** | |
| **Total** (upstream + this project's own suite) | **4932** | **158** | **62** | **5152** | **95.7%** | **98.8%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*62 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 125,300 | 128,453 | 97.5% |
| avm2 | 163,180 | 173,211 | 94.2% |
| fonts | 1,174 | 1,188 | 98.8% |
| from_avmplus | 85,961 | 85,970 | 99.99% |
| from_gnash/actionscript.all | 78,271 | 82,021 | 95.4% |
| from_gnash/misc-ming.all | 5,179 | 5,910 | 87.6% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 604 | 660 | 91.5% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,368 | 2,409 | 98.3% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 4,024 | 4,025 | 99.98% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 366 | 415 | 88.2% |
| **Total** | **468,587** | **486,470** | **96.3%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 5 | 5 |
| avm2 | 5 | 12 |
| fonts | - | 1 |
| from_avmplus | - | 3 |
| from_gnash/actionscript.all | 43 | 101 |
| from_gnash/misc-ming.all | 5 | 19 |
| from_gnash/misc-mtasc.all | - | 2 |
| from_gnash/misc-swfc.all | 1 | 5 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | 6 |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | 1 |
| regression | 1 | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | - | - |
| visual | - | 2 |
| **Total** | **62** | **158** |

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
| from_gnash/actionscript.all | XML-v8__fp9 | 98% |
| from_gnash/actionscript.all | XML-v6__fp9 | 98% |
| from_gnash/actionscript.all | XML-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v7__fp14 | 98% |
| from_gnash/actionscript.all | array-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v8__fp14 | 98% |
| from_gnash/actionscript.all | array-v8__fp9 | 98% |
| from_gnash/actionscript.all | array-v6__fp14 | 98% |
| from_gnash/actionscript.all | array-v6__fp9 | 98% |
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
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 82% |

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 1m56s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 23.2s — slowest: `g711` (27.5s)

### avm1

- **Pass:** 861/871 (98.9%)
- **Ignored:** 11 tests
- **Duration:** 1h33m16s across 30 shards
- **Lines:** 125,300/128,453 matching (97.5%)
- **Avg test duration:** 6.3s — slowest: `netstream_play_flv_screen` (45.8s)

### avm2

- **Pass:** 1351/1368 (98.8%)
- **Ignored:** 23 tests
- **Duration:** 4h43m48s across 30 shards
- **Lines:** 163,180/173,211 matching (94.2%)
- **Avg test duration:** 12.2s — slowest: `away3d_advanced_shallow_water_demo` (94.5s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 3m31s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 19.2s — slowest: `embed_matching/match_style` (37.1s)

### from_avmplus

- **Pass:** 1569/1572 (99.8%)
- **Ignored:** 2 tests
- **Duration:** 3h36m04s across 30 shards
- **Lines:** 85,961/85,970 matching (99.99%)
- **Avg test duration:** 8.2s — slowest: `ecma3/Statements/eregress_74474_003` (74.8s)

### from_gnash/actionscript.all

- **Pass:** 208/352 (59.1%)
- **Ignored:** 19 tests
- **Duration:** 38m40s across 30 shards
- **Lines:** 78,271/82,021 matching (95.4%)
- **Avg test duration:** 6.3s — slowest: `MovieClip-v7__fp19` (65.4s)

### from_gnash/misc-ming.all

- **Pass:** 95/119 (79.8%)
- **Ignored:** 1 tests
- **Duration:** 38m08s across 30 shards
- **Lines:** 5,179/5,910 matching (87.6%)
- **Avg test duration:** 19.0s — slowest: `matrix_test` (118.9s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 3m14s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 21.6s — slowest: `inheritance` (26.9s)

### from_gnash/misc-swfc.all

- **Pass:** 18/24 (75.0%)
- **Duration:** 8m03s across 30 shards
- **Lines:** 604/660 matching (91.5%)
- **Avg test duration:** 20.1s — slowest: `swf4opcode` (29.5s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 7m31s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 20.5s — slowest: `trace-as2/shortstack` (27.0s)

### from_shumway

- **Pass:** 217/223 (97.3%)
- **Ignored:** 6 tests
- **Duration:** 53m25s across 30 shards
- **Lines:** 2,368/2,409 matching (98.3%)
- **Avg test duration:** 13.7s — slowest: `acid/acid-large` (70.7s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m48s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 3.6s — slowest: `text-bind` (26.6s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 47s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 15.6s — slowest: `avm1_non_swf_import` (22.5s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m31s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 7.6s — slowest: `avm1_sprite_sc_ignored` (20.4s)

### regression

- **Pass:** 352/353 (99.7%)
- **Duration:** 1h16m45s across 30 shards
- **Lines:** 4,024/4,025 matching (99.98%)
- **Avg test duration:** 13.0s — slowest: `avm2_stroke_curve_scale_s16_w16_k1` (62.2s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m46s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 11.8s — slowest: `agal_dp3_attribute_formats` (28.0s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m08s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 14.3s — slowest: `define_shape_style_count/swf1` (22.1s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m56s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 19.7s — slowest: `auto_size/return` (35.9s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 7m04s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 20.2s — slowest: `frame_script_cleanup_goto` (36.9s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 47m16s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 18.0s — slowest: `definefont4` (95.4s)
