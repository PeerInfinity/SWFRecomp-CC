# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `0ffde6a2e287`  
**Date:** 2026-11-28 22:42 UTC  
**Total duration:** 13h43m28s

## Results by Suite

| Suite | Pass | Total | Rate | Report |
|-------|-----:|------:|-----:|--------|
| audio | 5 | 5 | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 777 | 795 | 97.7% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1323 | 1354 | 97.7% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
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
| timeline | 19 | 21 | 90.5% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 149 | 151 | 98.7% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4420** | **4584** | **96.4%** | |
| **Total** (upstream + this project's own suite) | **4767** | **4931** | **96.7%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 127,305 | 137,915 | 92.3% |
| avm2 | 163,209 | 164,521 | 99.2% |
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
| timeline | 425 | 432 | 98.4% |
| visual | 301 | 350 | 86.0% |
| **Total** | **421,772** | **442,219** | **95.4%** |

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
| timeline | 1 |
| visual | - |
| **Total** | **34** |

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

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| avm2 | - | - | 8 | - |

**avm2 — newly passing:** `matrix3d_recompose_edge_cases`

*Comparing `c0386d0b3627` → `0ffde6a2e287`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m03s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 24.7s — slowest: `g711` (26.7s)

### avm1

- **Pass:** 777/795 (97.7%)
- **Duration:** 1h27m39s across 30 shards
- **Lines:** 127,305/137,915 matching (92.3%)
- **Avg test duration:** 6.6s — slowest: `netstream_play_flv_screen` (42.7s)

### avm2

- **Pass:** 1323/1354 (97.7%)
- **Duration:** 4h18m50s across 30 shards
- **Lines:** 163,209/164,521 matching (99.2%)
- **Avg test duration:** 11.4s — slowest: `away3d_advanced_shallow_water_demo` (108.1s)

### fonts

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m05s across 30 shards
- **Lines:** 363/377 matching (96.3%)
- **Avg test duration:** 20.6s — slowest: `device_font_list` (32.3s)

### from_avmplus

- **Pass:** 1567/1574 (99.6%)
- **Duration:** 3h17m51s across 30 shards
- **Lines:** 85,956/85,996 matching (99.95%)
- **Avg test duration:** 7.5s — slowest: `ecma3/Statements/eregress_74474_002` (54.1s)

### from_gnash/actionscript.all

- **Pass:** 193/243 (79.4%)
- **Duration:** 31m20s across 30 shards
- **Lines:** 31,367/38,791 matching (80.9%)
- **Avg test duration:** 7.7s — slowest: `MovieClip-v8` (53.7s)

### from_gnash/misc-ming.all

- **Pass:** 77/111 (69.4%)
- **Duration:** 36m04s across 30 shards
- **Lines:** 4,403/5,248 matching (83.9%)
- **Avg test duration:** 19.5s — slowest: `matrix_test` (85.2s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 2m05s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 14.0s — slowest: `function_test` (26.2s)

### from_gnash/misc-swfc.all

- **Pass:** 17/21 (81.0%)
- **Duration:** 6m05s across 30 shards
- **Lines:** 565/603 matching (93.7%)
- **Avg test duration:** 17.4s — slowest: `swf4opcode` (28.1s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/20 (100%)
- **Duration:** 7m08s across 30 shards
- **Lines:** 95/95 matching (100%)
- **Avg test duration:** 21.4s — slowest: `trace-as2/this` (25.9s)

### from_shumway

- **Pass:** 218/229 (95.2%)
- **Duration:** 52m39s across 30 shards
- **Lines:** 2,414/2,484 matching (97.2%)
- **Avg test duration:** 13.8s — slowest: `acid/acid-large` (69.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m47s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 3.5s — slowest: `label` (25.9s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 48s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 16.0s — slowest: `empty_url` (24.6s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m33s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 7.8s — slowest: `avm1_sprite_sc_ignored` (25.4s)

### regression

- **Pass:** 347/347 (100%)
- **Duration:** 1h15m02s across 30 shards
- **Lines:** 3,770/3,770 matching (100%)
- **Avg test duration:** 12.9s — slowest: `avm2_applyfilter_bevel_sample` (49.9s)

### stage3d

- **Pass:** 8/8 (100%)
- **Duration:** 1m57s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 14.6s — slowest: `request_matching_profiles` (29.8s)

### swf

- **Pass:** 7/7 (100%)
- **Duration:** 1m33s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 13.3s — slowest: `swf_length_too_long` (25.6s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m52s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 19.4s — slowest: `text_caret_placement_align` (35.1s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 7m15s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 20.7s — slowest: `swf_9_frame_script_goto_later_clip` (33.8s)

### visual

- **Pass:** 149/151 (98.7%)
- **Duration:** 43m43s across 30 shards
- **Lines:** 301/350 matching (86.0%)
- **Avg test duration:** 17.3s — slowest: `definefont4` (88.7s)
