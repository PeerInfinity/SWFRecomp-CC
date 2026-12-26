# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `a9af2899bb52`  
**Date:** 2026-12-26 00:41 UTC  
**Total duration:** 7h07m17s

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
| regression | 706 | 0 | 1 | 707 | 99.9% | 99.9% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4688** | **75** | **63** | **4826** | **97.1%** | **98.7%** | |
| **Total** (upstream + this project's own suite) | **5394** | **75** | **64** | **5533** | **97.5%** | **98.8%** | |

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
| regression | 22,751 | 22,752 | 100.00% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **515,011** | **541,983** | **95.0%** |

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
- **Duration:** 1m01s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 12.2s — slowest: `aac` (26.6s)

### avm1

- **Pass:** 874/875 (99.9%)
- **Ignored:** 7 tests
- **Duration:** 1h09m49s across 30 shards
- **Lines:** 134,896/135,149 matching (99.8%)
- **Avg test duration:** 4.7s — slowest: `define_font_glyph_table_order` (63.5s)

### avm2

- **Pass:** 1374/1375 (99.9%)
- **Ignored:** 17 tests
- **Duration:** 1h49m31s across 30 shards
- **Lines:** 173,505/173,506 matching (100.00%)
- **Avg test duration:** 4.7s — slowest: `bitmapdata_accuracy` (106.6s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 45s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 4.0s — slowest: `embed_matching/fallback_preferences` (11.4s)

### from_avmplus

- **Pass:** 1572/1572 (100%)
- **Ignored:** 2 tests
- **Duration:** 1h36m38s across 30 shards
- **Lines:** 85,970/85,970 matching (100%)
- **Avg test duration:** 3.6s — slowest: `ecma3/Statements/eregress_74474_002` (18.8s)

### from_gnash/actionscript.all

- **Pass:** 246/366 (67.2%)
- **Ignored:** 5 tests
- **Duration:** 34m39s across 30 shards
- **Lines:** 85,184/111,793 matching (76.2%)
- **Avg test duration:** 5.6s — slowest: `MovieClip-v7` (55.1s)

### from_gnash/misc-ming.all

- **Pass:** 110/119 (92.4%)
- **Ignored:** 1 tests
- **Duration:** 10m39s across 30 shards
- **Lines:** 5,839/5,911 matching (98.8%)
- **Avg test duration:** 5.3s — slowest: `matrix_test` (85.7s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 27s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 3.0s — slowest: `levels` (4.1s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 1m20s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 3.3s — slowest: `movieclip_destruction_test3` (4.4s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 56s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 2.5s — slowest: `registers__fp10` (3.5s)

### from_shumway

- **Pass:** 225/225 (100%)
- **Ignored:** 4 tests
- **Duration:** 16m11s across 30 shards
- **Lines:** 2,431/2,431 matching (100%)
- **Avg test duration:** 3.9s — slowest: `acid/acid-large` (76.5s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m03s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.6s — slowest: `undefined/undefined-swf7` (3.4s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 48s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 16.1s — slowest: `empty_url` (24.4s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 33s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 2.7s — slowest: `avm2_loads_avm1_loads_into_root` (3.6s)

### regression

- **Pass:** 706/707 (99.9%)
- **Duration:** 1h00m03s across 30 shards
- **Lines:** 22,751/22,752 matching (100.00%)
- **Avg test duration:** 5.1s — slowest: `avm2_concat_identity` (64.0s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 48s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 5.4s — slowest: `scissor_rectangle` (6.6s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 22s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 2.4s — slowest: `lzma_length_too_long` (2.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 1m49s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 9.1s — slowest: `auto_size/return` (38.7s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 1m09s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 3.3s — slowest: `swf_9_frame_script_cleanup_goto` (4.4s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 17m40s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 6.7s — slowest: `definefont4` (153.6s)
