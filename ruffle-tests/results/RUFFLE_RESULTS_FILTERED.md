# Ruffle Test Results (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS.md](RUFFLE_RESULTS.md) for unfiltered results.*

**Commit:** `b00e795b9675`  
**Date:** 2026-12-06 08:54 UTC  
**Total duration:** 12h28m10s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results_filtered.md) |
| avm1 | 776 | 5 | 19 | 800 | 97.0% | 97.6% | [details](../tests/swfs/avm1/_results/results_filtered.md) |
| avm2 | 1311 | 15 | 7 | 1333 | 98.3% | 99.5% | [details](../tests/swfs/avm2/_results/results_filtered.md) |
| fonts | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/fonts/_results/results_filtered.md) |
| from_avmplus | 1567 | 5 | 0 | 1572 | 99.7% | 100% | [details](../tests/swfs/from_avmplus/_results/results_filtered.md) |
| from_gnash/actionscript.all | 198 | 111 | 43 | 352 | 56.2% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_filtered.md) |
| from_gnash/misc-ming.all | 79 | 30 | 10 | 119 | 66.4% | 91.6% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_filtered.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_filtered.md) |
| from_gnash/misc-swfc.all | 17 | 4 | 1 | 22 | 77.3% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_filtered.md) |
| from_shumway | 217 | 6 | 0 | 223 | 97.3% | 100% | [details](../tests/swfs/from_shumway/_results/results_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_filtered.md) |
| regression | 348 | 0 | 1 | 349 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_filtered.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results_filtered.md) |
| visual | 150 | 2 | 0 | 152 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_filtered.md) |
| **Upstream corpus** (all but regression) | **4416** | **184** | **84** | **4684** | **94.3%** | **98.2%** | |
| **Total** (upstream + this project's own suite) | **4764** | **184** | **85** | **5033** | **94.7%** | **98.3%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*69 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 123,593 | 127,242 | 97.1% |
| avm2 | 161,843 | 163,062 | 99.3% |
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
| **Total** | **463,960** | **474,090** | **97.9%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | 1 | - |
| avm1 | 19 | 5 |
| avm2 | 7 | 15 |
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
| **Total** | **85** | **184** |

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
| avm2 | allow_networking__internal | 97% |
| from_gnash/actionscript.all | Function-v7__fp14 | 97% |
| from_gnash/actionscript.all | Function-v7__fp9 | 97% |
| from_gnash/actionscript.all | Function-v8__fp14 | 97% |
| from_gnash/actionscript.all | Function-v8__fp9 | 97% |
| from_gnash/actionscript.all | Function-v6__fp14 | 97% |
| from_gnash/actionscript.all | Function-v6__fp9 | 97% |
| avm2 | allow_networking | 97% |
| from_gnash/actionscript.all | XML-v5__fp9 | 97% |
| regression | avm1_hittest_hairline | 96% |
| from_gnash/actionscript.all | getvariable-v6__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v7__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v8__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/actionscript.all | Function-v5__fp14 | 94% |
| from_gnash/actionscript.all | Function-v5__fp9 | 94% |
| avm2 | shared_object | 90% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 82% |
| avm2 | allow_networking__none | 82% |
| avm1 | button_nested | 81% |

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 0 | 3 | 0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m22s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 16.4s — slowest: `g711_event_mulaw` (26.1s)

### avm1

- **Pass:** 776/800 (97.0%)
- **Ignored:** 9 tests
- **Duration:** 1h17m29s across 30 shards
- **Lines:** 123,593/127,242 matching (97.1%)
- **Avg test duration:** 5.7s — slowest: `bitmap_data_draw_string_target` (36.0s)

### avm2

- **Pass:** 1311/1333 (98.3%)
- **Ignored:** 30 tests
- **Duration:** 3h48m54s across 30 shards
- **Lines:** 161,843/163,062 matching (99.3%)
- **Avg test duration:** 10.0s — slowest: `away3d_advanced_shallow_water_demo` (84.9s)

### fonts

- **Pass:** 8/9 (88.9%)
- **Duration:** 2m50s across 30 shards
- **Lines:** 363/377 matching (96.3%)
- **Avg test duration:** 18.9s — slowest: `device_font_kerning` (31.7s)

### from_avmplus

- **Pass:** 1567/1572 (99.7%)
- **Ignored:** 2 tests
- **Duration:** 3h00m27s across 30 shards
- **Lines:** 85,944/85,970 matching (99.97%)
- **Avg test duration:** 6.8s — slowest: `ecma3/Statements/eregress_74474_003` (58.9s)

### from_gnash/actionscript.all

- **Pass:** 198/352 (56.2%)
- **Ignored:** 19 tests
- **Duration:** 34m57s across 30 shards
- **Lines:** 78,152/82,021 matching (95.3%)
- **Avg test duration:** 5.8s — slowest: `MovieClip-v7__fp19` (60.2s)

### from_gnash/misc-ming.all

- **Pass:** 79/119 (66.4%)
- **Ignored:** 1 tests
- **Duration:** 36m18s across 30 shards
- **Lines:** 4,758/5,910 matching (80.5%)
- **Avg test duration:** 18.1s — slowest: `matrix_test` (104.3s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 1m57s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 13.0s — slowest: `function_test` (26.6s)

### from_gnash/misc-swfc.all

- **Pass:** 17/22 (77.3%)
- **Ignored:** 2 tests
- **Duration:** 7m43s across 30 shards
- **Lines:** 575/624 matching (92.1%)
- **Avg test duration:** 20.0s — slowest: `movieclip_destruction_test4` (27.4s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 7m53s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 21.5s — slowest: `background` (29.8s)

### from_shumway

- **Pass:** 217/223 (97.3%)
- **Ignored:** 6 tests
- **Duration:** 46m23s across 30 shards
- **Lines:** 2,368/2,409 matching (98.3%)
- **Avg test duration:** 11.7s — slowest: `acid/acid-large` (69.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m04s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.6s — slowest: `text-bind` (26.0s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 47s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 15.8s — slowest: `avm1_non_swf_import` (25.4s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m23s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 6.9s — slowest: `avm1_sprite_sc_ignored` (27.1s)

### regression

- **Pass:** 348/349 (99.7%)
- **Duration:** 1h09m27s across 30 shards
- **Lines:** 3,916/3,917 matching (99.97%)
- **Avg test duration:** 11.9s — slowest: `avm2_child_simplebutton` (34.1s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m35s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 10.6s — slowest: `agal_dp3_attribute_formats` (26.9s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m18s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 15.4s — slowest: `lzma_length_too_long` (26.5s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m34s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 17.9s — slowest: `auto_size/return` (31.9s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 6m25s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 18.3s — slowest: `swf_9_frame_script_cleanup_goto` (34.8s)

### visual

- **Pass:** 150/152 (98.7%)
- **Duration:** 34m16s across 30 shards
- **Lines:** 301/350 matching (86.0%)
- **Avg test duration:** 13.5s — slowest: `definefont4` (85.3s)
