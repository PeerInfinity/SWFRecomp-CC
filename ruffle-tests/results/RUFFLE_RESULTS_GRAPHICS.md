# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `ab18c4dff1c6`  
**Date:** 2026-11-28 19:48 UTC  
**Total duration:** 14h23m40s

## Results by Suite

| Suite | Pass | Total | Rate | Report |
|-------|-----:|------:|-----:|--------|
| audio | 5 | 5 | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 777 | 795 | 97.7% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1322 | 1354 | 97.6% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 8 | 9 | 88.9% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1567 | 1574 | 99.6% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 193 | 243 | 79.4% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 77 | 111 | 69.4% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 7 | 9 | 77.8% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 17 | 21 | 81.0% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 20 | 100% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 218 | 229 | 95.2% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 47 | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 3 | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 10 | 12 | 83.3% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 347 | 347 | 100% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 8 | 8 | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 7 | 7 | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 12 | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 16 | 17 | 94.1% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 149 | 151 | 98.7% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4416** | **4580** | **96.4%** | |
| **Total** (upstream + this project's own suite) | **4763** | **4927** | **96.7%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 127,305 | 137,915 | 92.3% |
| avm2 | 163,201 | 164,521 | 99.2% |
| fonts | 363 | 377 | 96.3% |
| from_avmplus | 85,956 | 85,996 | 99.95% |
| from_gnash/actionscript.all | 31,367 | 38,791 | 80.9% |
| from_gnash/misc-ming.all | 4,403 | 5,248 | 83.9% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 565 | 603 | 93.7% |
| from_gnash/misc-swfmill.all | 95 | 95 | 100% |
| from_shumway | 2,414 | 2,484 | 97.2% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 3,770 | 3,770 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 370 | 371 | 99.7% |
| visual | 301 | 350 | 86.0% |
| **Total** | **421,709** | **442,158** | **95.4%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 12 |
| avm2 | 6 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 3 |
| from_gnash/misc-ming.all | 7 |
| from_gnash/misc-mtasc.all | - |
| from_gnash/misc-swfc.all | 1 |
| from_gnash/misc-swfmill.all | - |
| from_shumway | 1 |
| from_shumway/avm1 | - |
| import_assets | - |
| mixed_avm | 1 |
| regression | - |
| stage3d | - |
| swf | - |
| text | - |
| timeline | - |
| visual | - |
| **Total** | **33** |

## Near-Passing Tests (≥80% line match)

Tests with `output_mismatch` status but ≥80% of expected lines matching.

| Suite | Test | Match Rate |
|-------|------|----------:|
| avm1 | date | 99% |
| avm1 | movieclip_hittest_shapeflag | 99% |
| avm1 | bitmap_data_thorough/pixelDissolve | 99% |
| avm2 | loader_load | 98% |
| avm2 | shared_object | 90% |
| from_gnash/misc-swfc.all | matrix_accuracy_test1 | 83% |

## Changes Since Last Run

*No changes since last run.*

*Comparing `d387fcee5b88` → `ab18c4dff1c6`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 1m54s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 22.8s — slowest: `aac` (25.6s)

### avm1

- **Pass:** 777/795 (97.7%)
- **Duration:** 1h34m15s across 30 shards
- **Lines:** 127,305/137,915 matching (92.3%)
- **Avg test duration:** 7.1s — slowest: `define_function2_preload` (42.4s)

### avm2

- **Pass:** 1322/1354 (97.6%)
- **Duration:** 4h41m04s across 30 shards
- **Lines:** 163,201/164,521 matching (99.2%)
- **Avg test duration:** 12.4s — slowest: `away3d_advanced_shallow_water_demo` (118.1s)

### fonts

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m15s across 30 shards
- **Lines:** 363/377 matching (96.3%)
- **Avg test duration:** 21.7s — slowest: `device_font_no_ink` (29.7s)

### from_avmplus

- **Pass:** 1567/1574 (99.6%)
- **Duration:** 3h19m54s across 30 shards
- **Lines:** 85,956/85,996 matching (99.95%)
- **Avg test duration:** 7.6s — slowest: `ecma3/Statements/eregress_74474_003` (66.1s)

### from_gnash/actionscript.all

- **Pass:** 193/243 (79.4%)
- **Duration:** 34m18s across 30 shards
- **Lines:** 31,367/38,791 matching (80.9%)
- **Avg test duration:** 8.4s — slowest: `MovieClip-v8` (72.7s)

### from_gnash/misc-ming.all

- **Pass:** 77/111 (69.4%)
- **Duration:** 37m39s across 30 shards
- **Lines:** 4,403/5,248 matching (83.9%)
- **Avg test duration:** 20.3s — slowest: `matrix_test` (82.5s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 2m29s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 16.6s — slowest: `exception` (27.9s)

### from_gnash/misc-swfc.all

- **Pass:** 17/21 (81.0%)
- **Duration:** 6m17s across 30 shards
- **Lines:** 565/603 matching (93.7%)
- **Avg test duration:** 18.0s — slowest: `action_execution_order_test12` (27.9s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/20 (100%)
- **Duration:** 7m20s across 30 shards
- **Lines:** 95/95 matching (100%)
- **Avg test duration:** 22.0s — slowest: `dict_callframe` (27.0s)

### from_shumway

- **Pass:** 218/229 (95.2%)
- **Duration:** 57m23s across 30 shards
- **Lines:** 2,414/2,484 matching (97.2%)
- **Avg test duration:** 15.0s — slowest: `esc` (82.1s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m21s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.2s — slowest: `label` (25.9s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 44s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 14.7s — slowest: `avm1_non_swf_import` (21.0s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m07s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 5.6s — slowest: `avm2_loads_avm1_v10` (10.3s)

### regression

- **Pass:** 347/347 (100%)
- **Duration:** 1h19m37s across 30 shards
- **Lines:** 3,770/3,770 matching (100%)
- **Avg test duration:** 13.7s — slowest: `avm2_applyfilter_bevel_sample` (49.6s)

### stage3d

- **Pass:** 8/8 (100%)
- **Duration:** 1m53s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 14.1s — slowest: `request_matching_profiles` (28.5s)

### swf

- **Pass:** 7/7 (100%)
- **Duration:** 1m28s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 12.6s — slowest: `convolution_filter_big_matrix` (21.2s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m54s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 19.5s — slowest: `text_caret_placement_scroll` (35.2s)

### timeline

- **Pass:** 16/17 (94.1%)
- **Duration:** 5m25s across 30 shards
- **Lines:** 370/371 matching (99.7%)
- **Avg test duration:** 19.1s — slowest: `swf_9_frame_script_dynamic_goto` (29.7s)

### visual

- **Pass:** 149/151 (98.7%)
- **Duration:** 40m13s across 30 shards
- **Lines:** 301/350 matching (86.0%)
- **Avg test duration:** 15.9s — slowest: `definefont4` (115.0s)
