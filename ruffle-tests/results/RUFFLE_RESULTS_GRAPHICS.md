# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `a15ab994e2e1`  
**Date:** 2026-11-29 20:58 UTC  
**Total duration:** 14h38m31s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 777 | 6 | 12 | 795 | 97.7% | 98.5% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1321 | 25 | 8 | 1354 | 97.6% | 99.4% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1567 | 5 | 2 | 1574 | 99.6% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 198 | 111 | 62 | 371 | 53.4% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 79 | 30 | 11 | 120 | 65.8% | 90.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 17 | 4 | 3 | 24 | 70.8% | 87.5% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 218 | 10 | 1 | 229 | 95.2% | 99.6% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 348 | 0 | 1 | 349 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 8 | 0 | 0 | 8 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 7 | 0 | 0 | 7 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 149 | 2 | 0 | 151 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4425** | **199** | **102** | **4726** | **93.6%** | **97.8%** | |
| **Total** (upstream + this project's own suite) | **4773** | **199** | **103** | **5075** | **94.0%** | **98.0%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 127,305 | 137,915 | 92.3% |
| avm2 | 163,203 | 164,521 | 99.2% |
| fonts | 363 | 377 | 96.3% |
| from_avmplus | 85,956 | 85,996 | 99.95% |
| from_gnash/actionscript.all | 79,619 | 124,052 | 64.2% |
| from_gnash/misc-ming.all | 4,765 | 5,952 | 80.1% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 601 | 660 | 91.1% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,414 | 2,484 | 97.2% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 3,916 | 3,917 | 99.97% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 425 | 432 | 98.4% |
| visual | 301 | 350 | 86.0% |
| **Total** | **470,596** | **528,432** | **89.1%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 12 |
| avm2 | 8 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 62 |
| from_gnash/misc-ming.all | 11 |
| from_gnash/misc-mtasc.all | - |
| from_gnash/misc-swfc.all | 3 |
| from_gnash/misc-swfmill.all | 1 |
| from_shumway | 1 |
| from_shumway/avm1 | - |
| import_assets | - |
| mixed_avm | 1 |
| regression | 1 |
| stage3d | - |
| swf | - |
| text | - |
| timeline | 1 |
| visual | - |
| **Total** | **103** |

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
| avm1 | movieclip_hittest_shapeflag | 99% |
| avm1 | bitmap_data_thorough/pixelDissolve | 99% |
| from_gnash/actionscript.all | XML-v8__fp9 | 98% |
| from_gnash/actionscript.all | XML-v6__fp9 | 98% |
| from_gnash/actionscript.all | XML-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v7__fp14 | 98% |
| from_gnash/actionscript.all | array-v7__fp9 | 98% |
| from_gnash/actionscript.all | array-v8__fp14 | 98% |
| from_gnash/actionscript.all | array-v8__fp9 | 98% |
| from_gnash/actionscript.all | array-v6__fp14 | 98% |
| from_gnash/actionscript.all | array-v6__fp9 | 98% |
| avm2 | loader_load | 98% |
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
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |
| from_gnash/misc-swfc.all | matrix_accuracy_test1 | 83% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 82% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| from_gnash/actionscript.all | - | - | 3 | - |
| regression | - | 1 | - | 1 |

**from_gnash/actionscript.all — newly passing:** `HitTest-v8`

**regression — newly failing:** `avm1_hittest_hairline`

*Comparing `a3f7afda8f46` → `a15ab994e2e1`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m02s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 24.5s — slowest: `g711` (33.2s)

### avm1

- **Pass:** 777/795 (97.7%)
- **Duration:** 1h33m06s across 30 shards
- **Lines:** 127,305/137,915 matching (92.3%)
- **Avg test duration:** 7.0s — slowest: `define_font_glyph_table_order` (34.0s)

### avm2

- **Pass:** 1321/1354 (97.6%)
- **Duration:** 4h33m13s across 30 shards
- **Lines:** 163,203/164,521 matching (99.2%)
- **Avg test duration:** 12.1s — slowest: `away3d_advanced_shallow_water_demo` (108.5s)

### fonts

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m02s across 30 shards
- **Lines:** 363/377 matching (96.3%)
- **Avg test duration:** 20.2s — slowest: `device_font_kerning` (34.6s)

### from_avmplus

- **Pass:** 1567/1574 (99.6%)
- **Duration:** 3h25m21s across 30 shards
- **Lines:** 85,956/85,996 matching (99.95%)
- **Avg test duration:** 7.8s — slowest: `ecma3/Statements/eregress_74474_002` (69.5s)

### from_gnash/actionscript.all

- **Pass:** 198/371 (53.4%)
- **Duration:** 41m14s across 30 shards
- **Lines:** 79,619/124,052 matching (64.2%)
- **Avg test duration:** 6.6s — slowest: `MovieClip-v7__fp19` (61.2s)

### from_gnash/misc-ming.all

- **Pass:** 79/120 (65.8%)
- **Duration:** 39m47s across 30 shards
- **Lines:** 4,765/5,952 matching (80.1%)
- **Avg test duration:** 19.9s — slowest: `matrix_test` (124.1s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 2m26s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 16.3s — slowest: `implementsOpTest` (27.0s)

### from_gnash/misc-swfc.all

- **Pass:** 17/24 (70.8%)
- **Duration:** 8m25s across 30 shards
- **Lines:** 601/660 matching (91.1%)
- **Avg test duration:** 21.0s — slowest: `action_execution_order_test12` (28.0s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m14s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 22.4s — slowest: `background` (26.4s)

### from_shumway

- **Pass:** 218/229 (95.2%)
- **Duration:** 57m51s across 30 shards
- **Lines:** 2,414/2,484 matching (97.2%)
- **Avg test duration:** 15.1s — slowest: `esc` (86.9s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m22s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.3s — slowest: `rollover` (25.8s)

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
- **Duration:** 1h20m08s across 30 shards
- **Lines:** 3,916/3,917 matching (99.97%)
- **Avg test duration:** 13.7s — slowest: `avm2_layer_group_alpha` (38.6s)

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
