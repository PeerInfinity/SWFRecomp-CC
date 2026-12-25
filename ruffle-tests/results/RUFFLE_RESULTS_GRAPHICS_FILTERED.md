# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `2ef4a2be87bf`  
**Date:** 2026-12-25 02:46 UTC  
**Total duration:** 9h58m03s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 873 | 0 | 2 | 875 | 99.8% | 99.8% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1373 | 1 | 0 | 1374 | 99.9% | 100% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1572 | 0 | 0 | 1572 | 100% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 244 | 65 | 43 | 352 | 69.3% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 105 | 9 | 5 | 119 | 88.2% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 224 | 1 | 0 | 225 | 99.6% | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 11 | 0 | 1 | 12 | 91.7% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 503 | 0 | 0 | 503 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4678** | **80** | **53** | **4811** | **97.2%** | **98.9%** | |
| **Total** (upstream + this project's own suite) | **5181** | **80** | **53** | **5314** | **97.5%** | **99.0%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*50 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 134,868 | 135,147 | 99.8% |
| avm2 | 173,311 | 173,312 | 100.00% |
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
| **Total** | **496,236** | **499,437** | **99.4%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 2 | - |
| avm2 | - | 1 |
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
| **Total** | **53** | **80** |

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

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 1m29s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 17.9s — slowest: `aac` (36.0s)

### avm1

- **Pass:** 873/875 (99.8%)
- **Ignored:** 7 tests
- **Duration:** 1h36m35s across 30 shards
- **Lines:** 134,868/135,147 matching (99.8%)
- **Avg test duration:** 6.5s — slowest: `asfunction` (56.0s)

### avm2

- **Pass:** 1373/1374 (99.9%)
- **Ignored:** 17 tests
- **Duration:** 2h32m49s across 30 shards
- **Lines:** 173,311/173,312 matching (100.00%)
- **Avg test duration:** 6.5s — slowest: `away3d_advanced_shallow_water_demo` (114.1s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 49s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 4.4s — slowest: `embed_matching/fallback_preferences` (6.3s)

### from_avmplus

- **Pass:** 1572/1572 (100%)
- **Ignored:** 2 tests
- **Duration:** 1h50m01s across 30 shards
- **Lines:** 85,970/85,970 matching (100%)
- **Avg test duration:** 4.2s — slowest: `ecma3/Statements/eregress_74474_003` (63.5s)

### from_gnash/actionscript.all

- **Pass:** 244/352 (69.3%)
- **Ignored:** 19 tests
- **Duration:** 46m45s across 30 shards
- **Lines:** 79,245/82,020 matching (96.6%)
- **Avg test duration:** 7.7s — slowest: `MovieClip-v6` (78.6s)

### from_gnash/misc-ming.all

- **Pass:** 105/119 (88.2%)
- **Ignored:** 1 tests
- **Duration:** 38m13s across 30 shards
- **Lines:** 5,801/5,911 matching (98.1%)
- **Avg test duration:** 19.0s — slowest: `matrix_test` (87.8s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 1m42s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 11.4s — slowest: `exception` (35.6s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m19s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 20.8s — slowest: `opcode_guard_test2` (33.2s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 9m15s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 25.2s — slowest: `afunc_dict` (31.0s)

### from_shumway

- **Pass:** 224/225 (99.6%)
- **Ignored:** 4 tests
- **Duration:** 35m25s across 30 shards
- **Lines:** 2,431/2,431 matching (100%)
- **Avg test duration:** 9.1s — slowest: `acid/acid-large` (69.0s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m16s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.1s — slowest: `label` (29.5s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 59s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 19.7s — slowest: `empty_url` (30.3s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 1m01s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 5.1s — slowest: `avm1_sprite_sc_ignored` (19.6s)

### regression

- **Pass:** 503/503 (100%)
- **Duration:** 59m54s across 30 shards
- **Lines:** 10,175/10,175 matching (100%)
- **Avg test duration:** 7.1s — slowest: `avm2_load_order` (63.4s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 55s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 6.1s — slowest: `agal_dp3_attribute_formats` (7.8s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m29s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 9.9s — slowest: `convolution_filter_big_matrix` (29.7s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 2m26s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 12.2s — slowest: `auto_size/height` (51.7s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 5m09s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 14.7s — slowest: `frame_script_construct` (32.5s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 21m24s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 8.1s — slowest: `definefont4` (117.6s)
