# Ruffle Test Results (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS.md](RUFFLE_RESULTS.md) for unfiltered results.*

**Commit:** `d3415956ccb1`  
**Date:** 2026-11-29 08:55 UTC  
**Total duration:** 12h12m08s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results_filtered.md) |
| avm1 | 776 | 4 | 6 | 786 | 98.7% | 99.2% | [details](../tests/swfs/avm1/_results/results_filtered.md) |
| avm2 | 1311 | 11 | 2 | 1324 | 99.0% | 99.8% | [details](../tests/swfs/avm2/_results/results_filtered.md) |
| fonts | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/fonts/_results/results_filtered.md) |
| from_avmplus | 1567 | 5 | 0 | 1572 | 99.7% | 100% | [details](../tests/swfs/from_avmplus/_results/results_filtered.md) |
| from_gnash/actionscript.all | 197 | 112 | 43 | 352 | 56.0% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_filtered.md) |
| from_gnash/misc-ming.all | 79 | 30 | 10 | 119 | 66.4% | 91.6% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_filtered.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_filtered.md) |
| from_gnash/misc-swfc.all | 17 | 4 | 1 | 22 | 77.3% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_filtered.md) |
| from_shumway | 217 | 6 | 0 | 223 | 97.3% | 100% | [details](../tests/swfs/from_shumway/_results/results_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_filtered.md) |
| regression | 347 | 0 | 0 | 347 | 100% | 100% | [details](../tests/swfs/regression/_results/results_filtered.md) |
| stage3d | 8 | 0 | 0 | 8 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_filtered.md) |
| swf | 7 | 0 | 0 | 7 | 100% | 100% | [details](../tests/swfs/swf/_results/results_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_filtered.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results_filtered.md) |
| visual | 149 | 2 | 0 | 151 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_filtered.md) |
| **Upstream corpus** (all but regression) | **4411** | **180** | **66** | **4657** | **94.7%** | **98.6%** | |
| **Total** (upstream + this project's own suite) | **4758** | **180** | **66** | **5004** | **95.1%** | **98.7%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*69 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 123,476 | 126,642 | 97.5% |
| avm2 | 161,652 | 162,782 | 99.3% |
| fonts | 363 | 377 | 96.3% |
| from_avmplus | 85,944 | 85,970 | 99.97% |
| from_gnash/actionscript.all | 78,149 | 82,021 | 95.3% |
| from_gnash/misc-ming.all | 4,758 | 5,910 | 80.5% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 575 | 624 | 92.1% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,368 | 2,409 | 98.3% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 3,770 | 3,770 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 425 | 432 | 98.4% |
| visual | 301 | 350 | 86.0% |
| **Total** | **463,503** | **473,063** | **98.0%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | 1 | - |
| avm1 | 6 | 4 |
| avm2 | 2 | 11 |
| fonts | - | 1 |
| from_avmplus | - | 5 |
| from_gnash/actionscript.all | 43 | 112 |
| from_gnash/misc-ming.all | 10 | 30 |
| from_gnash/misc-mtasc.all | - | 2 |
| from_gnash/misc-swfc.all | 1 | 4 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | 6 |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | 1 |
| regression | - | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | 1 | 1 |
| visual | - | 2 |
| **Total** | **66** | **180** |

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
| from_gnash/actionscript.all | getvariable-v6__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v7__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v8__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/actionscript.all | Function-v5__fp14 | 94% |
| from_gnash/actionscript.all | Function-v5__fp9 | 94% |
| avm2 | shared_object | 90% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 82% |

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 0 | 3 | 0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m16s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 15.3s — slowest: `g711_event_alaw` (25.1s)

### avm1

- **Pass:** 776/786 (98.7%)
- **Ignored:** 9 tests
- **Duration:** 1h13m44s across 30 shards
- **Lines:** 123,476/126,642 matching (97.5%)
- **Avg test duration:** 5.5s — slowest: `netstream_play_flv_screen` (31.7s)

### avm2

- **Pass:** 1311/1324 (99.0%)
- **Ignored:** 30 tests
- **Duration:** 3h46m43s across 30 shards
- **Lines:** 161,652/162,782 matching (99.3%)
- **Avg test duration:** 10.0s — slowest: `away3d_advanced_shallow_water_demo` (107.5s)

### fonts

- **Pass:** 8/9 (88.9%)
- **Duration:** 2m50s across 30 shards
- **Lines:** 363/377 matching (96.3%)
- **Avg test duration:** 18.9s — slowest: `device_font_list` (33.3s)

### from_avmplus

- **Pass:** 1567/1572 (99.7%)
- **Ignored:** 2 tests
- **Duration:** 2h58m12s across 30 shards
- **Lines:** 85,944/85,970 matching (99.97%)
- **Avg test duration:** 6.8s — slowest: `ecma3/Statements/eregress_74474_002` (65.3s)

### from_gnash/actionscript.all

- **Pass:** 197/352 (56.0%)
- **Ignored:** 19 tests
- **Duration:** 33m16s across 30 shards
- **Lines:** 78,149/82,021 matching (95.3%)
- **Avg test duration:** 5.5s — slowest: `MovieClip-v7__fp19` (58.7s)

### from_gnash/misc-ming.all

- **Pass:** 79/119 (66.4%)
- **Ignored:** 1 tests
- **Duration:** 35m04s across 30 shards
- **Lines:** 4,758/5,910 matching (80.5%)
- **Avg test duration:** 17.5s — slowest: `matrix_test` (79.5s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 1m56s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 12.9s — slowest: `exception` (26.2s)

### from_gnash/misc-swfc.all

- **Pass:** 17/22 (77.3%)
- **Ignored:** 2 tests
- **Duration:** 7m41s across 30 shards
- **Lines:** 575/624 matching (92.1%)
- **Avg test duration:** 20.0s — slowest: `submoviegetvar` (27.3s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 7m28s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 20.3s — slowest: `registers` (25.4s)

### from_shumway

- **Pass:** 217/223 (97.3%)
- **Ignored:** 6 tests
- **Duration:** 44m53s across 30 shards
- **Lines:** 2,368/2,409 matching (98.3%)
- **Avg test duration:** 11.4s — slowest: `acid/acid-large` (73.4s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m05s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.6s — slowest: `hitarea` (20.0s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 48s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 16.0s — slowest: `empty_url` (26.4s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m12s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 6.0s — slowest: `avm1_sprite_sc_ignored` (16.8s)

### regression

- **Pass:** 347/347 (100%)
- **Duration:** 1h08m45s across 30 shards
- **Lines:** 3,770/3,770 matching (100%)
- **Avg test duration:** 11.9s — slowest: `avm2_reflect_trait_hooks` (34.1s)

### stage3d

- **Pass:** 8/8 (100%)
- **Duration:** 1m23s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 10.5s — slowest: `draw_to_bitmap_data_unconfigured` (24.1s)

### swf

- **Pass:** 7/7 (100%)
- **Duration:** 1m19s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 11.4s — slowest: `lzma_length_too_long` (19.8s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m25s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 17.1s — slowest: `auto_size/width` (32.8s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 6m45s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 19.3s — slowest: `frame_script_button_order` (32.6s)

### visual

- **Pass:** 149/151 (98.7%)
- **Duration:** 33m13s across 30 shards
- **Lines:** 301/350 matching (86.0%)
- **Avg test duration:** 13.2s — slowest: `definefont4` (84.3s)
