# Ruffle Test Results

*See [RUFFLE_RESULTS_FILTERED.md](RUFFLE_RESULTS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `3974aed1321f`  
**Date:** 2026-12-25 18:02 UTC  
**Total duration:** 3h09m15s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results.md) |
| avm1 | 878 | 2 | 2 | 882 | 99.5% | 99.8% | [details](../tests/swfs/avm1/_results/results.md) |
| avm2 | 1384 | 4 | 4 | 1392 | 99.4% | 99.7% | [details](../tests/swfs/avm2/_results/results.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results.md) |
| from_avmplus | 1572 | 0 | 2 | 1574 | 99.9% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results.md) |
| from_gnash/actionscript.all | 246 | 66 | 59 | 371 | 66.3% | 84.1% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results.md) |
| from_gnash/misc-ming.all | 111 | 5 | 4 | 120 | 92.5% | 96.7% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results.md) |
| from_shumway | 228 | 0 | 1 | 229 | 99.6% | 99.6% | [details](../tests/swfs/from_shumway/_results/results.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results.md) |
| mixed_avm | 11 | 0 | 1 | 12 | 91.7% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results.md) |
| regression | 611 | 0 | 5 | 616 | 99.2% | 99.2% | [details](../tests/swfs/regression/_results/results.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results.md) |
| **Upstream corpus** (all but regression) | **4705** | **81** | **76** | **4862** | **96.8%** | **98.4%** | |
| **Total** (upstream + this project's own suite) | **5316** | **81** | **81** | **5478** | **97.0%** | **98.5%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 136,623 | 139,754 | 97.8% |
| avm2 | 174,720 | 174,963 | 99.9% |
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
| regression | 19,401 | 19,450 | 99.7% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **518,471** | **557,122** | **93.1%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | 1 |
| avm1 | 2 |
| avm2 | 4 |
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
| regression | 5 |
| stage3d | - |
| swf | - |
| text | - |
| timeline | - |
| visual | - |
| **Total** | **81** |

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
| from_gnash/actionscript.all | - | - | 8 | - |
| from_gnash/misc-ming.all | - | - | 24 | - |
| regression | 1 | - | 34 | - |

**from_gnash/actionscript.all — newly passing:** `argstest-v6`, `argstest-v7`

**from_gnash/misc-ming.all — newly passing:** `DefineTextTest`, `KeyEventOrder`

**regression — newly passing:** `avm1_draw_blend_modes`

*Comparing `fb87127078ac` → `3974aed1321f`*

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 2 | 4 | 50.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 8s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 1.5s — slowest: `aac` (2.5s)

### avm1

- **Pass:** 878/882 (99.5%)
- **Duration:** 25m29s across 30 shards
- **Lines:** 136,623/139,754 matching (97.8%)
- **Avg test duration:** 1.7s — slowest: `bitmap_data_thorough/colorTransform` (39.3s)

### avm2

- **Pass:** 1384/1392 (99.4%)
- **Duration:** 49m42s across 30 shards
- **Lines:** 174,720/174,963 matching (99.9%)
- **Avg test duration:** 2.1s — slowest: `bitmapdata_accuracy` (136.5s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 17s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 1.5s — slowest: `embed_matching/fallback_preferences` (3.5s)

### from_avmplus

- **Pass:** 1572/1574 (99.9%)
- **Duration:** 47m57s across 30 shards
- **Lines:** 85,982/85,996 matching (99.98%)
- **Avg test duration:** 1.8s — slowest: `ecma3/Statements/eregress_74474_003` (19.4s)

### from_gnash/actionscript.all

- **Pass:** 246/371 (66.3%)
- **Duration:** 22m29s across 30 shards
- **Lines:** 88,952/124,051 matching (71.7%)
- **Avg test duration:** 3.6s — slowest: `MovieClip-v8` (65.3s)

### from_gnash/misc-ming.all

- **Pass:** 111/120 (92.5%)
- **Duration:** 6m52s across 30 shards
- **Lines:** 5,881/5,953 matching (98.8%)
- **Avg test duration:** 3.4s — slowest: `matrix_test` (98.9s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 14s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 1.5s — slowest: `levels` (2.7s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 37s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 1.5s — slowest: `movieclip_destruction_test1` (2.8s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 18s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 0.8s — slowest: `registers` (1.3s)

### from_shumway

- **Pass:** 228/229 (99.6%)
- **Duration:** 7m55s across 30 shards
- **Lines:** 2,483/2,484 matching (99.96%)
- **Avg test duration:** 2.0s — slowest: `esc` (58.1s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 38s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 0.8s — slowest: `label` (1.3s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 48s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 15.9s — slowest: `empty_url` (23.9s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 13s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 1.1s — slowest: `avm2_loads_avm1_loads_avm2_doabc` (1.6s)

### regression

- **Pass:** 611/616 (99.2%)
- **Duration:** 15m53s across 30 shards
- **Lines:** 19,401/19,450 matching (99.7%)
- **Avg test duration:** 1.5s — slowest: `avm2_layer_group_alpha` (31.1s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 30s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 3.3s — slowest: `unbound_texture_multiple` (5.7s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 8s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 0.9s — slowest: `lzma_length_too_long` (1.3s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 54s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 4.5s — slowest: `auto_size/return` (35.3s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 33s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 1.5s — slowest: `swf_9_frame_script_cleanup_goto2` (2.2s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 7m36s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 2.9s — slowest: `definefont4` (70.1s)
