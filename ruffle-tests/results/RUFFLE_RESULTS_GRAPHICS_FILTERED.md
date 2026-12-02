# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `627aab5cee57`  
**Date:** 2026-12-02 19:18 UTC  
**Total duration:** 14h02m45s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 776 | 5 | 12 | 793 | 97.9% | 98.5% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1311 | 11 | 3 | 1325 | 98.9% | 99.8% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1567 | 5 | 0 | 1572 | 99.7% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 198 | 111 | 43 | 352 | 56.2% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 79 | 30 | 10 | 119 | 66.4% | 91.6% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 17 | 4 | 1 | 22 | 77.3% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 217 | 6 | 0 | 223 | 97.3% | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 348 | 0 | 1 | 349 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 8 | 0 | 0 | 8 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 7 | 0 | 0 | 7 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 149 | 2 | 0 | 151 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4413** | **180** | **72** | **4665** | **94.6%** | **98.5%** | |
| **Total** (upstream + this project's own suite) | **4761** | **180** | **73** | **5014** | **95.0%** | **98.5%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*69 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 123,526 | 126,774 | 97.4% |
| avm2 | 161,812 | 162,853 | 99.4% |
| fonts | 363 | 377 | 96.3% |
| from_avmplus | 85,944 | 85,970 | 99.97% |
| from_gnash/actionscript.all | 78,152 | 82,021 | 95.3% |
| from_gnash/misc-ming.all | 4,758 | 5,910 | 80.5% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 575 | 624 | 92.1% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,368 | 2,409 | 98.3% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 3,916 | 3,917 | 99.97% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 425 | 432 | 98.4% |
| visual | 301 | 350 | 86.0% |
| **Total** | **463,868** | **473,413** | **98.0%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 12 | 5 |
| avm2 | 3 | 11 |
| fonts | - | 1 |
| from_avmplus | - | 5 |
| from_gnash/actionscript.all | 43 | 111 |
| from_gnash/misc-ming.all | 10 | 30 |
| from_gnash/misc-mtasc.all | - | 2 |
| from_gnash/misc-swfc.all | 1 | 4 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | 6 |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | 1 |
| regression | 1 | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | 1 | 1 |
| visual | - | 2 |
| **Total** | **73** | **180** |

## Near-Passing Tests (≥80% line match)

Tests with `output_mismatch` status but ≥80% of expected lines matching.

| Suite | Test | Match Rate |
|-------|------|----------:|
| from_gnash/actionscript.all | MovieClip-v8__fp13 | 100% |
| from_gnash/actionscript.all | MovieClip-v8__fp16 | 100% |
| from_gnash/actionscript.all | MovieClip-v8__fp21 | 100% |
| from_gnash/actionscript.all | MovieClip-v7__fp13 | 99% |
| from_gnash/actionscript.all | MovieClip-v7__fp16 | 99% |
| from_gnash/actionscript.all | MovieClip-v7__fp21 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp13 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp16 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp21 | 99% |
| avm1 | date | 99% |
| from_gnash/actionscript.all | array-v7__fp13 | 99% |
| from_gnash/actionscript.all | array-v7__fp17 | 99% |
| from_gnash/actionscript.all | array-v8__fp13 | 99% |
| from_gnash/actionscript.all | array-v8__fp17 | 99% |
| from_gnash/actionscript.all | array-v6__fp13 | 99% |
| from_gnash/actionscript.all | array-v6__fp17 | 99% |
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
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/actionscript.all | Function-v5__fp14 | 94% |
| from_gnash/actionscript.all | Function-v5__fp9 | 94% |
| avm2 | shared_object | 90% |
| avm2 | allow_networking__none | 89% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 82% |

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m02s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 24.5s — slowest: `g711` (33.2s)

### avm1

- **Pass:** 776/793 (97.9%)
- **Ignored:** 9 tests
- **Duration:** 1h30m59s across 30 shards
- **Lines:** 123,526/126,774 matching (97.4%)
- **Avg test duration:** 6.8s — slowest: `define_function2` (54.8s)

### avm2

- **Pass:** 1311/1325 (98.9%)
- **Ignored:** 30 tests
- **Duration:** 4h14m29s across 30 shards
- **Lines:** 161,812/162,853 matching (99.4%)
- **Avg test duration:** 11.2s — slowest: `away3d_advanced_shallow_water_demo` (117.0s)

### fonts

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m02s across 30 shards
- **Lines:** 363/377 matching (96.3%)
- **Avg test duration:** 20.2s — slowest: `device_font_kerning` (34.6s)

### from_avmplus

- **Pass:** 1567/1572 (99.7%)
- **Ignored:** 2 tests
- **Duration:** 3h25m21s across 30 shards
- **Lines:** 85,944/85,970 matching (99.97%)
- **Avg test duration:** 7.8s — slowest: `ecma3/Statements/eregress_74474_002` (69.5s)

### from_gnash/actionscript.all

- **Pass:** 198/352 (56.2%)
- **Ignored:** 19 tests
- **Duration:** 38m31s across 30 shards
- **Lines:** 78,152/82,021 matching (95.3%)
- **Avg test duration:** 6.3s — slowest: `MovieClip-v6` (62.3s)

### from_gnash/misc-ming.all

- **Pass:** 79/119 (66.4%)
- **Ignored:** 1 tests
- **Duration:** 37m12s across 30 shards
- **Lines:** 4,758/5,910 matching (80.5%)
- **Avg test duration:** 18.5s — slowest: `matrix_test` (104.0s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 2m31s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 16.8s — slowest: `exception` (26.8s)

### from_gnash/misc-swfc.all

- **Pass:** 17/22 (77.3%)
- **Ignored:** 2 tests
- **Duration:** 7m58s across 30 shards
- **Lines:** 575/624 matching (92.1%)
- **Avg test duration:** 20.7s — slowest: `hello` (28.0s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 7m56s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 21.6s — slowest: `jump_after_end` (27.2s)

### from_shumway

- **Pass:** 217/223 (97.3%)
- **Ignored:** 6 tests
- **Duration:** 54m20s across 30 shards
- **Lines:** 2,368/2,409 matching (98.3%)
- **Avg test duration:** 13.9s — slowest: `acid/acid-large` (72.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m54s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 3.7s — slowest: `label` (27.7s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 52s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 17.3s — slowest: `avm1_non_swf_import` (26.4s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m25s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 7.1s — slowest: `avm1_sprite_sc_ignored` (20.4s)

### regression

- **Pass:** 348/349 (99.7%)
- **Duration:** 1h15m10s across 30 shards
- **Lines:** 3,916/3,917 matching (99.97%)
- **Avg test duration:** 12.9s — slowest: `avm2_stroke_curve_scale_s16_w16_k1` (30.9s)

### stage3d

- **Pass:** 8/8 (100%)
- **Duration:** 1m59s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 15.0s — slowest: `request_matching_profiles` (37.1s)

### swf

- **Pass:** 7/7 (100%)
- **Duration:** 1m32s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 13.2s — slowest: `lzma_length_too_long` (25.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m44s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 18.7s — slowest: `auto_size/return` (36.0s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 7m09s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 20.4s — slowest: `swf_9_frame_script_button_order` (34.9s)

### visual

- **Pass:** 149/151 (98.7%)
- **Duration:** 43m30s across 30 shards
- **Lines:** 301/350 matching (86.0%)
- **Avg test duration:** 17.3s — slowest: `definefont4` (90.5s)
