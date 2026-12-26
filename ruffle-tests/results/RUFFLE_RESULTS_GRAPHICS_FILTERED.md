# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `ecd4d773155a`  
**Date:** 2026-12-26 02:26 UTC  
**Total duration:** 6h38m03s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 874 | 0 | 1 | 875 | 99.9% | 99.9% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1374 | 1 | 0 | 1375 | 99.9% | 100% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1572 | 0 | 0 | 1572 | 100% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 246 | 65 | 55 | 366 | 67.2% | 85.0% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 110 | 5 | 4 | 119 | 92.4% | 96.6% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 225 | 0 | 0 | 225 | 100% | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 11 | 0 | 1 | 12 | 91.7% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 714 | 0 | 1 | 715 | 99.9% | 99.9% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4688** | **75** | **63** | **4826** | **97.1%** | **98.7%** | |
| **Total** (upstream + this project's own suite) | **5402** | **75** | **64** | **5541** | **97.5%** | **98.8%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*36 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 134,896 | 135,149 | 99.8% |
| avm2 | 173,505 | 173,506 | 100.00% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,970 | 85,970 | 100% |
| from_gnash/actionscript.all | 85,184 | 111,793 | 76.2% |
| from_gnash/misc-ming.all | 5,839 | 5,911 | 98.8% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,431 | 2,431 | 100% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 75 | 79 | 94.9% |
| regression | 23,491 | 23,492 | 100.00% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **515,751** | **542,723** | **95.0%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 1 | - |
| avm2 | - | 1 |
| fonts | - | - |
| from_avmplus | - | - |
| from_gnash/actionscript.all | 55 | 65 |
| from_gnash/misc-ming.all | 4 | 5 |
| from_gnash/misc-mtasc.all | - | 1 |
| from_gnash/misc-swfc.all | 1 | 2 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | - |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | - |
| regression | 1 | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | - | - |
| visual | - | - |
| **Total** | **64** | **75** |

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

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 1m16s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 15.3s — slowest: `g711` (39.0s)

### avm1

- **Pass:** 874/875 (99.9%)
- **Ignored:** 7 tests
- **Duration:** 1h05m27s across 30 shards
- **Lines:** 134,896/135,149 matching (99.8%)
- **Avg test duration:** 4.4s — slowest: `edittext_tab_stops` (58.2s)

### avm2

- **Pass:** 1374/1375 (99.9%)
- **Ignored:** 17 tests
- **Duration:** 1h43m51s across 30 shards
- **Lines:** 173,505/173,506 matching (100.00%)
- **Avg test duration:** 4.4s — slowest: `bitmapdata_accuracy` (104.6s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 49s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 4.4s — slowest: `device_font_kerning` (12.8s)

### from_avmplus

- **Pass:** 1572/1572 (100%)
- **Ignored:** 2 tests
- **Duration:** 1h31m07s across 30 shards
- **Lines:** 85,970/85,970 matching (100%)
- **Avg test duration:** 3.4s — slowest: `ecma3/Statements/eregress_74474_002` (19.2s)

### from_gnash/actionscript.all

- **Pass:** 246/366 (67.2%)
- **Ignored:** 5 tests
- **Duration:** 33m12s across 30 shards
- **Lines:** 85,184/111,793 matching (76.2%)
- **Avg test duration:** 5.4s — slowest: `MovieClip-v8` (50.8s)

### from_gnash/misc-ming.all

- **Pass:** 110/119 (92.4%)
- **Ignored:** 1 tests
- **Duration:** 10m28s across 30 shards
- **Lines:** 5,839/5,911 matching (98.8%)
- **Avg test duration:** 5.2s — slowest: `matrix_test` (92.2s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 31s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 3.4s — slowest: `levels` (6.0s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 1m18s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 3.2s — slowest: `swf4opcode` (4.4s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 55s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 2.5s — slowest: `initaction_in_definesprite` (3.3s)

### from_shumway

- **Pass:** 225/225 (100%)
- **Ignored:** 4 tests
- **Duration:** 15m44s across 30 shards
- **Lines:** 2,431/2,431 matching (100%)
- **Avg test duration:** 3.9s — slowest: `acid/acid-large` (80.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 1m57s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.5s — slowest: `hitarea` (3.5s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 55s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 18.4s — slowest: `avm1_non_swf_import` (31.9s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 34s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 2.8s — slowest: `avm2_loads_avm1_events` (4.0s)

### regression

- **Pass:** 714/715 (99.9%)
- **Duration:** 51m56s across 30 shards
- **Lines:** 23,491/23,492 matching (100.00%)
- **Avg test duration:** 4.3s — slowest: `avm1_gradient_after_bitmap_low` (49.9s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 51s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 5.6s — slowest: `unbound_texture_multiple` (8.3s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 25s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 2.7s — slowest: `swf_length_too_short_no_second_frame` (3.5s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 2m15s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 11.3s — slowest: `auto_size/return` (60.9s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 1m07s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 3.2s — slowest: `frame_script_cleanup_goto2` (4.1s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 13m19s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 5.1s — slowest: `definefont4` (98.4s)
