# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `662097b285bd`  
**Date:** 2026-12-24 03:16 UTC  
**Total duration:** 15h44m17s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 864 | 4 | 4 | 872 | 99.1% | 99.5% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1362 | 8 | 0 | 1370 | 99.4% | 100% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1571 | 1 | 0 | 1572 | 99.9% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 212 | 97 | 43 | 352 | 60.2% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 101 | 13 | 5 | 119 | 84.9% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 218 | 5 | 0 | 223 | 97.8% | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 360 | 0 | 0 | 360 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4611** | **136** | **55** | **4802** | **96.0%** | **98.9%** | |
| **Total** (upstream + this project's own suite) | **4971** | **136** | **55** | **5162** | **96.3%** | **98.9%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*59 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 125,305 | 128,456 | 97.5% |
| avm2 | 173,196 | 173,274 | 99.95% |
| fonts | 1,174 | 1,188 | 98.8% |
| from_avmplus | 85,969 | 85,970 | 100.00% |
| from_gnash/actionscript.all | 78,316 | 82,021 | 95.5% |
| from_gnash/misc-ming.all | 5,379 | 5,910 | 91.0% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,374 | 2,409 | 98.5% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 4,233 | 4,233 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 366 | 415 | 88.2% |
| **Total** | **479,126** | **486,744** | **98.4%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 4 | 4 |
| avm2 | - | 8 |
| fonts | - | 1 |
| from_avmplus | - | 1 |
| from_gnash/actionscript.all | 43 | 97 |
| from_gnash/misc-ming.all | 5 | 13 |
| from_gnash/misc-mtasc.all | - | 1 |
| from_gnash/misc-swfc.all | 1 | 2 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | 5 |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | 1 |
| regression | - | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | - | - |
| visual | - | 2 |
| **Total** | **55** | **136** |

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
- **Duration:** 2m05s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 25.0s — slowest: `aac` (27.6s)

### avm1

- **Pass:** 864/872 (99.1%)
- **Ignored:** 10 tests
- **Duration:** 1h41m58s across 30 shards
- **Lines:** 125,305/128,456 matching (97.5%)
- **Avg test duration:** 6.9s — slowest: `define_font_glyph_table_order` (48.6s)

### avm2

- **Pass:** 1362/1370 (99.4%)
- **Ignored:** 21 tests
- **Duration:** 5h01m30s across 30 shards
- **Lines:** 173,196/173,274 matching (99.95%)
- **Avg test duration:** 12.9s — slowest: `away3d_advanced_shallow_water_demo` (121.3s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 3m43s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 20.3s — slowest: `device_font_list` (35.3s)

### from_avmplus

- **Pass:** 1571/1572 (99.9%)
- **Ignored:** 2 tests
- **Duration:** 3h45m23s across 30 shards
- **Lines:** 85,969/85,970 matching (100.00%)
- **Avg test duration:** 8.5s — slowest: `ecma3/Statements/eregress_74474_002` (57.9s)

### from_gnash/actionscript.all

- **Pass:** 212/352 (60.2%)
- **Ignored:** 19 tests
- **Duration:** 40m42s across 30 shards
- **Lines:** 78,316/82,021 matching (95.5%)
- **Avg test duration:** 6.7s — slowest: `MovieClip-v7__fp19` (82.8s)

### from_gnash/misc-ming.all

- **Pass:** 101/119 (84.9%)
- **Ignored:** 1 tests
- **Duration:** 39m41s across 30 shards
- **Lines:** 5,379/5,910 matching (91.0%)
- **Avg test duration:** 19.7s — slowest: `matrix_test` (124.1s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m35s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 23.9s — slowest: `levels` (30.5s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m22s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 20.9s — slowest: `movieclip_destruction_test3__fp9` (30.5s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m24s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 22.9s — slowest: `trace-as2/arguments` (30.0s)

### from_shumway

- **Pass:** 218/223 (97.8%)
- **Ignored:** 6 tests
- **Duration:** 55m39s across 30 shards
- **Lines:** 2,374/2,409 matching (98.5%)
- **Avg test duration:** 14.3s — slowest: `acid/acid-large` (84.2s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m12s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.1s — slowest: `hitarea` (29.7s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 52s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 17.2s — slowest: `empty_url` (27.8s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m36s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 8.0s — slowest: `avm1_sprite_sc_ignored` (20.5s)

### regression

- **Pass:** 360/360 (100%)
- **Duration:** 1h22m14s across 30 shards
- **Lines:** 4,233/4,233 matching (100%)
- **Avg test duration:** 13.7s — slowest: `avm2_slot_default_template` (58.6s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m59s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 13.3s — slowest: `agal_dp3_attribute_formats` (30.7s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m06s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 14.0s — slowest: `swf_length_too_short_no_second_frame` (27.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m33s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 22.7s — slowest: `text_caret_placement_align` (37.7s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 7m28s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 21.3s — slowest: `swf_9_frame_script_button_order` (37.7s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 49m07s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 18.7s — slowest: `definefont4` (88.0s)
