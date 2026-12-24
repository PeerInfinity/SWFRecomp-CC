# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `4335a51ebc08`  
**Date:** 2026-12-24 06:54 UTC  
**Total duration:** 16h18m34s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 864 | 4 | 4 | 872 | 99.1% | 99.5% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1364 | 6 | 0 | 1370 | 99.6% | 100% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1571 | 1 | 0 | 1572 | 99.9% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 212 | 97 | 43 | 352 | 60.2% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 101 | 13 | 5 | 119 | 84.9% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 219 | 4 | 0 | 223 | 98.2% | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 401 | 0 | 0 | 401 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4614** | **133** | **55** | **4802** | **96.1%** | **98.9%** | |
| **Total** (upstream + this project's own suite) | **5015** | **133** | **55** | **5203** | **96.4%** | **98.9%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*59 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 125,305 | 128,456 | 97.5% |
| avm2 | 173,208 | 173,274 | 99.96% |
| fonts | 1,174 | 1,188 | 98.8% |
| from_avmplus | 85,969 | 85,970 | 100.00% |
| from_gnash/actionscript.all | 78,316 | 82,021 | 95.5% |
| from_gnash/misc-ming.all | 5,379 | 5,910 | 91.0% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,386 | 2,409 | 99.0% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 6,623 | 6,623 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 366 | 415 | 88.2% |
| **Total** | **481,540** | **489,134** | **98.4%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 4 | 4 |
| avm2 | - | 6 |
| fonts | - | 1 |
| from_avmplus | - | 1 |
| from_gnash/actionscript.all | 43 | 97 |
| from_gnash/misc-ming.all | 5 | 13 |
| from_gnash/misc-mtasc.all | - | 1 |
| from_gnash/misc-swfc.all | 1 | 2 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | 4 |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | 1 |
| regression | - | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | - | - |
| visual | - | 2 |
| **Total** | **55** | **133** |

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
| from_gnash/actionscript.all | XML-v5__fp9 | 98% |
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

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m06s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 25.2s — slowest: `aac` (28.8s)

### avm1

- **Pass:** 864/872 (99.1%)
- **Ignored:** 10 tests
- **Duration:** 1h43m54s across 30 shards
- **Lines:** 125,305/128,456 matching (97.5%)
- **Avg test duration:** 7.0s — slowest: `movieclip_blend_mode_property` (41.4s)

### avm2

- **Pass:** 1364/1370 (99.6%)
- **Ignored:** 21 tests
- **Duration:** 5h06m26s across 30 shards
- **Lines:** 173,208/173,274 matching (99.96%)
- **Avg test duration:** 13.2s — slowest: `away3d_advanced_shallow_water_demo` (95.0s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 3m35s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 19.6s — slowest: `embed_matching/fallback_preferences` (31.2s)

### from_avmplus

- **Pass:** 1571/1572 (99.9%)
- **Ignored:** 2 tests
- **Duration:** 3h53m54s across 30 shards
- **Lines:** 85,969/85,970 matching (100.00%)
- **Avg test duration:** 8.9s — slowest: `ecma3/Statements/eregress_74474_002` (61.0s)

### from_gnash/actionscript.all

- **Pass:** 212/352 (60.2%)
- **Ignored:** 19 tests
- **Duration:** 42m34s across 30 shards
- **Lines:** 78,316/82,021 matching (95.5%)
- **Avg test duration:** 7.0s — slowest: `MovieClip-v6` (77.6s)

### from_gnash/misc-ming.all

- **Pass:** 101/119 (84.9%)
- **Ignored:** 1 tests
- **Duration:** 40m47s across 30 shards
- **Lines:** 5,379/5,910 matching (91.0%)
- **Avg test duration:** 20.3s — slowest: `matrix_test` (111.0s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m30s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 23.4s — slowest: `levels` (29.7s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m32s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 21.3s — slowest: `movieclip_destruction_test3` (29.7s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m48s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 24.0s — slowest: `tags_after_last_showframe` (28.7s)

### from_shumway

- **Pass:** 219/223 (98.2%)
- **Ignored:** 6 tests
- **Duration:** 59m56s across 30 shards
- **Lines:** 2,386/2,409 matching (99.0%)
- **Avg test duration:** 15.3s — slowest: `acid/acid-large` (71.4s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m17s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.2s — slowest: `rollover` (28.1s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 46s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 15.3s — slowest: `empty_url` (23.0s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m45s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 8.8s — slowest: `avm1_sprite_sc_ignored` (28.1s)

### regression

- **Pass:** 401/401 (100%)
- **Duration:** 1h29m29s across 30 shards
- **Lines:** 6,623/6,623 matching (100%)
- **Avg test duration:** 13.4s — slowest: `avm2_group_alpha_multiply` (48.7s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 2m02s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 13.6s — slowest: `agal_dp3_attribute_formats` (35.4s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m30s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 16.6s — slowest: `lzma_length_too_long` (28.1s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m15s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 21.3s — slowest: `text_caret_placement_leading` (36.5s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 8m07s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 23.2s — slowest: `swf_9_frame_script_cleanup_goto` (37.0s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 52m10s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 19.9s — slowest: `definefont4` (115.5s)
