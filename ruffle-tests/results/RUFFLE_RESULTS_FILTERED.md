# Ruffle Test Results (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS.md](RUFFLE_RESULTS.md) for unfiltered results.*

**Commit:** `a6c2271e396e`  
**Date:** 2026-12-24 01:57 UTC  
**Total duration:** 12h56m31s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results_filtered.md) |
| avm1 | 861 | 5 | 6 | 872 | 98.7% | 99.3% | [details](../tests/swfs/avm1/_results/results_filtered.md) |
| avm2 | 1350 | 13 | 7 | 1370 | 98.5% | 99.5% | [details](../tests/swfs/avm2/_results/results_filtered.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results_filtered.md) |
| from_avmplus | 1569 | 3 | 0 | 1572 | 99.8% | 100% | [details](../tests/swfs/from_avmplus/_results/results_filtered.md) |
| from_gnash/actionscript.all | 208 | 101 | 43 | 352 | 59.1% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_filtered.md) |
| from_gnash/misc-ming.all | 95 | 19 | 5 | 119 | 79.8% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_filtered.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_filtered.md) |
| from_gnash/misc-swfc.all | 18 | 5 | 1 | 24 | 75.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_filtered.md) |
| from_shumway | 217 | 6 | 0 | 223 | 97.3% | 100% | [details](../tests/swfs/from_shumway/_results/results_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_filtered.md) |
| regression | 352 | 0 | 1 | 353 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_filtered.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_filtered.md) |
| **Upstream corpus** (all but regression) | **4578** | **159** | **65** | **4802** | **95.3%** | **98.6%** | |
| **Total** (upstream + this project's own suite) | **4930** | **159** | **66** | **5155** | **95.6%** | **98.7%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*59 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 125,301 | 128,456 | 97.5% |
| avm2 | 163,117 | 173,274 | 94.1% |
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
| **Total** | **468,519** | **486,536** | **96.3%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | 1 | - |
| avm1 | 6 | 5 |
| avm2 | 7 | 13 |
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
| **Total** | **66** | **159** |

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

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 1 | 4 | 25.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m23s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 16.7s — slowest: `g711_event_mulaw` (25.4s)

### avm1

- **Pass:** 861/872 (98.7%)
- **Ignored:** 10 tests
- **Duration:** 1h16m20s across 30 shards
- **Lines:** 125,301/128,456 matching (97.5%)
- **Avg test duration:** 5.2s — slowest: `system_capabilities_player_type` (57.7s)

### avm2

- **Pass:** 1350/1370 (98.5%)
- **Ignored:** 21 tests
- **Duration:** 4h06m09s across 30 shards
- **Lines:** 163,117/173,274 matching (94.1%)
- **Avg test duration:** 10.5s — slowest: `away3d_advanced_shallow_water_demo` (81.6s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 2m56s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 16.0s — slowest: `device_font_kerning` (33.8s)

### from_avmplus

- **Pass:** 1569/1572 (99.8%)
- **Ignored:** 2 tests
- **Duration:** 3h06m07s across 30 shards
- **Lines:** 85,961/85,970 matching (99.99%)
- **Avg test duration:** 7.1s — slowest: `ecma3/Statements/eregress_74474_002` (58.0s)

### from_gnash/actionscript.all

- **Pass:** 208/352 (59.1%)
- **Ignored:** 19 tests
- **Duration:** 34m23s across 30 shards
- **Lines:** 78,271/82,021 matching (95.4%)
- **Avg test duration:** 5.7s — slowest: `MovieClip-v6` (67.3s)

### from_gnash/misc-ming.all

- **Pass:** 95/119 (79.8%)
- **Ignored:** 1 tests
- **Duration:** 36m53s across 30 shards
- **Lines:** 5,179/5,910 matching (87.6%)
- **Avg test duration:** 18.4s — slowest: `matrix_test` (103.8s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 3m17s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 21.9s — slowest: `function_test` (26.8s)

### from_gnash/misc-swfc.all

- **Pass:** 18/24 (75.0%)
- **Duration:** 7m14s across 30 shards
- **Lines:** 604/660 matching (91.5%)
- **Avg test duration:** 18.1s — slowest: `action_execution_order_test12` (26.7s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 7m37s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 20.8s — slowest: `zeroframe_definesprite` (25.9s)

### from_shumway

- **Pass:** 217/223 (97.3%)
- **Ignored:** 6 tests
- **Duration:** 47m18s across 30 shards
- **Lines:** 2,368/2,409 matching (98.3%)
- **Avg test duration:** 12.1s — slowest: `acid/acid-large` (74.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m17s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.9s — slowest: `text-bind` (25.8s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 49s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 16.2s — slowest: `avm1_non_swf_import` (26.7s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m22s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 6.9s — slowest: `avm1_sprite_sc_ignored` (25.7s)

### regression

- **Pass:** 352/353 (99.7%)
- **Duration:** 1h09m11s across 30 shards
- **Lines:** 4,024/4,025 matching (99.98%)
- **Avg test duration:** 11.7s — slowest: `avm2_parent_child_symbol_stride` (56.7s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m36s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 10.7s — slowest: `agal_dp3_attribute_formats` (29.6s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m15s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 15.1s — slowest: `define_shape_style_count/swf1` (25.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m39s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 18.2s — slowest: `auto_size/return` (34.2s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 6m35s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 18.8s — slowest: `frame_script_cleanup` (33.2s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 39m01s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 14.9s — slowest: `definefont4` (97.1s)
