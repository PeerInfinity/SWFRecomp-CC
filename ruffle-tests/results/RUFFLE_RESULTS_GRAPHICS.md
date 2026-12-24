# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `4ac92a1551ff`  
**Date:** 2026-12-24 13:43 UTC  
**Total duration:** 16h19m04s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 869 | 6 | 7 | 882 | 98.5% | 99.2% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1373 | 15 | 3 | 1391 | 98.7% | 99.8% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1571 | 1 | 2 | 1574 | 99.8% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 212 | 97 | 62 | 371 | 57.1% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 102 | 13 | 5 | 120 | 85.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 221 | 7 | 1 | 229 | 96.5% | 99.6% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 433 | 0 | 0 | 433 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4631** | **147** | **83** | **4861** | **95.3%** | **98.3%** | |
| **Total** (upstream + this project's own suite) | **5064** | **147** | **83** | **5294** | **95.7%** | **98.4%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 129,240 | 139,752 | 92.5% |
| avm2 | 174,521 | 174,767 | 99.9% |
| fonts | 1,174 | 1,188 | 98.8% |
| from_avmplus | 85,981 | 85,996 | 99.98% |
| from_gnash/actionscript.all | 79,578 | 124,052 | 64.1% |
| from_gnash/misc-ming.all | 5,421 | 5,952 | 91.1% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,437 | 2,484 | 98.1% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 7,469 | 7,469 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 366 | 415 | 88.2% |
| **Total** | **489,001** | **544,943** | **89.7%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 7 |
| avm2 | 3 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 62 |
| from_gnash/misc-ming.all | 5 |
| from_gnash/misc-mtasc.all | - |
| from_gnash/misc-swfc.all | 1 |
| from_gnash/misc-swfmill.all | 1 |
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
| **Total** | **83** |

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
| from_gnash/actionscript.all | getvariable-v6__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v7__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v8__fp9 | 95% |
| from_gnash/actionscript.all | Function-v5__fp14 | 95% |
| from_gnash/actionscript.all | Function-v5__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 94% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |

## Changes Since Last Run

*No changes since last run.*

*Comparing `d1d5ee7ae27b` → `4ac92a1551ff`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m03s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 24.7s — slowest: `stream_incomplete_loop` (28.2s)

### avm1

- **Pass:** 869/882 (98.5%)
- **Duration:** 1h38m29s across 30 shards
- **Lines:** 129,240/139,752 matching (92.5%)
- **Avg test duration:** 6.7s — slowest: `prototype_properties` (59.7s)

### avm2

- **Pass:** 1373/1391 (98.7%)
- **Duration:** 5h04m44s across 30 shards
- **Lines:** 174,521/174,767 matching (99.9%)
- **Avg test duration:** 13.1s — slowest: `away3d_advanced_shallow_water_demo` (85.8s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 3m56s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 21.5s — slowest: `embed_matching/fallback_preferences` (40.9s)

### from_avmplus

- **Pass:** 1571/1574 (99.8%)
- **Duration:** 4h01m25s across 30 shards
- **Lines:** 85,981/85,996 matching (99.98%)
- **Avg test duration:** 9.2s — slowest: `ecma3/Statements/eregress_74474_003` (61.2s)

### from_gnash/actionscript.all

- **Pass:** 212/371 (57.1%)
- **Duration:** 40m47s across 30 shards
- **Lines:** 79,578/124,052 matching (64.1%)
- **Avg test duration:** 6.6s — slowest: `MovieClip-v7__fp19` (63.6s)

### from_gnash/misc-ming.all

- **Pass:** 102/120 (85.0%)
- **Duration:** 39m54s across 30 shards
- **Lines:** 5,421/5,952 matching (91.1%)
- **Avg test duration:** 19.9s — slowest: `matrix_test` (95.3s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m26s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 22.9s — slowest: `levels` (31.8s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m23s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 21.0s — slowest: `gotoFrameFromInterval` (30.6s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m09s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 22.2s — slowest: `initaction_in_definesprite` (29.4s)

### from_shumway

- **Pass:** 221/229 (96.5%)
- **Duration:** 57m58s across 30 shards
- **Lines:** 2,437/2,484 matching (98.1%)
- **Avg test duration:** 15.2s — slowest: `acid/acid-large` (87.4s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m21s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.2s — slowest: `hitarea` (29.4s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 46s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 15.4s — slowest: `avm1_non_swf_import` (21.9s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m46s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 8.8s — slowest: `avm1_sprite_sc_ignored` (22.1s)

### regression

- **Pass:** 433/433 (100%)
- **Duration:** 1h37m05s across 30 shards
- **Lines:** 7,469/7,469 matching (100%)
- **Avg test duration:** 13.4s — slowest: `avm2_parent_child_render` (39.0s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 2m08s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 14.2s — slowest: `agal_dp3_attribute_formats` (31.0s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m31s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 16.8s — slowest: `swf_length_too_short_no_second_frame` (29.6s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m17s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 21.4s — slowest: `text_caret_placement_align` (39.7s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 8m06s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 23.1s — slowest: `swf_9_event_goto_frame_script` (37.4s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 49m40s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 18.9s — slowest: `definefont4` (79.0s)
