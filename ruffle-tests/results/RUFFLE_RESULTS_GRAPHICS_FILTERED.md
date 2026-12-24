# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `28748fbfa7fc`  
**Date:** 2026-12-24 05:25 UTC  
**Total duration:** 16h45m11s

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
| regression | 374 | 0 | 0 | 374 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4614** | **133** | **55** | **4802** | **96.1%** | **98.9%** | |
| **Total** (upstream + this project's own suite) | **4988** | **133** | **55** | **5176** | **96.4%** | **98.9%** | |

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
| regression | 6,104 | 6,104 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 366 | 415 | 88.2% |
| **Total** | **481,021** | **488,615** | **98.4%** |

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
- **Duration:** 2m07s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 25.4s — slowest: `g711` (29.5s)

### avm1

- **Pass:** 864/872 (99.1%)
- **Ignored:** 10 tests
- **Duration:** 1h45m25s across 30 shards
- **Lines:** 125,305/128,456 matching (97.5%)
- **Avg test duration:** 7.2s — slowest: `define_font_glyph_table_order` (44.0s)

### avm2

- **Pass:** 1364/1370 (99.6%)
- **Ignored:** 21 tests
- **Duration:** 5h17m29s across 30 shards
- **Lines:** 173,208/173,274 matching (99.96%)
- **Avg test duration:** 13.6s — slowest: `away3d_advanced_shallow_water_demo` (99.4s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 3m48s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 20.7s — slowest: `embed_matching/fallback_preferences` (39.6s)

### from_avmplus

- **Pass:** 1571/1572 (99.9%)
- **Ignored:** 2 tests
- **Duration:** 4h00m30s across 30 shards
- **Lines:** 85,969/85,970 matching (100.00%)
- **Avg test duration:** 9.1s — slowest: `ecma3/Statements/eregress_74474_003` (64.5s)

### from_gnash/actionscript.all

- **Pass:** 212/352 (60.2%)
- **Ignored:** 19 tests
- **Duration:** 44m39s across 30 shards
- **Lines:** 78,316/82,021 matching (95.5%)
- **Avg test duration:** 7.4s — slowest: `MovieClip-v6` (77.5s)

### from_gnash/misc-ming.all

- **Pass:** 101/119 (84.9%)
- **Ignored:** 1 tests
- **Duration:** 42m57s across 30 shards
- **Lines:** 5,379/5,910 matching (91.0%)
- **Avg test duration:** 21.4s — slowest: `matrix_test` (114.8s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m49s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 25.4s — slowest: `function_test` (29.3s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m55s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 22.3s — slowest: `movieclip_destruction_test1` (29.9s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 9m02s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 24.6s — slowest: `trace-as2/shortstack` (30.3s)

### from_shumway

- **Pass:** 219/223 (98.2%)
- **Ignored:** 6 tests
- **Duration:** 59m43s across 30 shards
- **Lines:** 2,386/2,409 matching (99.0%)
- **Avg test duration:** 15.4s — slowest: `acid/acid-large` (71.3s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m18s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.2s — slowest: `text-bind` (28.5s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 52s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 17.3s — slowest: `avm1_non_swf_import` (25.4s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m49s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 9.1s — slowest: `avm1_sprite_sc_ignored` (28.1s)

### regression

- **Pass:** 374/374 (100%)
- **Duration:** 1h29m35s across 30 shards
- **Lines:** 6,104/6,104 matching (100%)
- **Avg test duration:** 14.3s — slowest: `avm2_group_alpha_layer_inner` (45.7s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 2m02s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 13.5s — slowest: `agal_dp3_attribute_formats` (27.2s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m37s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 17.5s — slowest: `lzma_length_too_long` (28.3s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m25s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 22.1s — slowest: `text_caret_placement_align` (37.0s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 7m57s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 22.7s — slowest: `frame_script_cleanup` (37.2s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 54m03s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 20.6s — slowest: `definefont4` (118.0s)
