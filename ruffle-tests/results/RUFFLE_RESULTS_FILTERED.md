# Ruffle Test Results (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS.md](RUFFLE_RESULTS.md) for unfiltered results.*

**Commit:** `2ef4a2be87bf`  
**Date:** 2026-12-25 03:00 UTC  
**Total duration:** 6h40m57s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results_filtered.md) |
| avm1 | 873 | 0 | 2 | 875 | 99.8% | 99.8% | [details](../tests/swfs/avm1/_results/results_filtered.md) |
| avm2 | 1372 | 1 | 1 | 1374 | 99.9% | 99.9% | [details](../tests/swfs/avm2/_results/results_filtered.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_filtered.md) |
| from_avmplus | 1572 | 0 | 0 | 1572 | 100% | 100% | [details](../tests/swfs/from_avmplus/_results/results_filtered.md) |
| from_gnash/actionscript.all | 244 | 65 | 43 | 352 | 69.3% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_filtered.md) |
| from_gnash/misc-ming.all | 105 | 9 | 5 | 119 | 88.2% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_filtered.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_filtered.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_filtered.md) |
| from_shumway | 224 | 1 | 0 | 225 | 99.6% | 100% | [details](../tests/swfs/from_shumway/_results/results_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_filtered.md) |
| mixed_avm | 11 | 0 | 1 | 12 | 91.7% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_filtered.md) |
| regression | 503 | 0 | 0 | 503 | 100% | 100% | [details](../tests/swfs/regression/_results/results_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_filtered.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_filtered.md) |
| **Upstream corpus** (all but regression) | **4676** | **80** | **55** | **4811** | **97.2%** | **98.9%** | |
| **Total** (upstream + this project's own suite) | **5179** | **80** | **55** | **5314** | **97.5%** | **99.0%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*50 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 134,868 | 135,147 | 99.8% |
| avm2 | 173,193 | 173,312 | 99.9% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,970 | 85,970 | 100% |
| from_gnash/actionscript.all | 79,245 | 82,020 | 96.6% |
| from_gnash/misc-ming.all | 5,801 | 5,911 | 98.1% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,431 | 2,431 | 100% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 75 | 79 | 94.9% |
| regression | 10,175 | 10,175 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **496,112** | **499,437** | **99.3%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | 1 | - |
| avm1 | 2 | - |
| avm2 | 1 | 1 |
| fonts | - | - |
| from_avmplus | - | - |
| from_gnash/actionscript.all | 43 | 65 |
| from_gnash/misc-ming.all | 5 | 9 |
| from_gnash/misc-mtasc.all | - | 1 |
| from_gnash/misc-swfc.all | 1 | 2 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | 1 |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | - |
| regression | - | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | - | - |
| visual | - | - |
| **Total** | **55** | **80** |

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
| from_gnash/misc-ming.all | GradientFillTest | 99% |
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

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 2 | 4 | 50.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 30s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 6.0s — slowest: `stream_incomplete_loop` (21.9s)

### avm1

- **Pass:** 873/875 (99.8%)
- **Ignored:** 7 tests
- **Duration:** 59m52s across 30 shards
- **Lines:** 134,868/135,147 matching (99.8%)
- **Avg test duration:** 4.0s — slowest: `system_capabilities_player_type` (47.1s)

### avm2

- **Pass:** 1372/1374 (99.9%)
- **Ignored:** 17 tests
- **Duration:** 1h39m21s across 30 shards
- **Lines:** 173,193/173,312 matching (99.9%)
- **Avg test duration:** 4.2s — slowest: `amf_setter_error` (60.8s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 28s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 2.5s — slowest: `embed_matching/fallback_preferences` (4.7s)

### from_avmplus

- **Pass:** 1572/1572 (100%)
- **Ignored:** 2 tests
- **Duration:** 1h17m16s across 30 shards
- **Lines:** 85,970/85,970 matching (100%)
- **Avg test duration:** 2.9s — slowest: `ecma3/Statements/eregress_74474_003` (59.3s)

### from_gnash/actionscript.all

- **Pass:** 244/352 (69.3%)
- **Ignored:** 19 tests
- **Duration:** 33m31s across 30 shards
- **Lines:** 79,245/82,020 matching (96.6%)
- **Avg test duration:** 5.6s — slowest: `MovieClip-v7__fp19` (90.8s)

### from_gnash/misc-ming.all

- **Pass:** 105/119 (88.2%)
- **Ignored:** 1 tests
- **Duration:** 27m46s across 30 shards
- **Lines:** 5,801/5,911 matching (98.1%)
- **Avg test duration:** 13.9s — slowest: `matrix_test` (83.1s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 45s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 5.0s — slowest: `enum` (28.5s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 6m28s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 16.2s — slowest: `matrix_accuracy_test1__fp9` (32.6s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 4m55s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 13.4s — slowest: `missing_bitmap` (31.9s)

### from_shumway

- **Pass:** 224/225 (99.6%)
- **Ignored:** 4 tests
- **Duration:** 27m17s across 30 shards
- **Lines:** 2,431/2,431 matching (100%)
- **Avg test duration:** 6.9s — slowest: `acid/acid-large` (74.7s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m12s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.8s — slowest: `hitarea` (27.8s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 52s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 17.3s — slowest: `avm1_non_swf_import` (28.6s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 26s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 2.1s — slowest: `avm2_loads_avm1_events` (3.3s)

### regression

- **Pass:** 503/503 (100%)
- **Duration:** 38m37s across 30 shards
- **Lines:** 10,175/10,175 matching (100%)
- **Avg test duration:** 4.6s — slowest: `avm2_gc_string_survives_collect` (60.3s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 35s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 3.9s — slowest: `scissor_rectangle_invalid` (5.7s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m11s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 7.9s — slowest: `swf_length_too_long` (21.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 1m31s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 7.6s — slowest: `auto_size/return` (36.8s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 2m42s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 7.7s — slowest: `frame_script_construct` (30.7s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 14m36s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 5.5s — slowest: `definefont4` (96.4s)
