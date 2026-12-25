# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `ac363c83e466`  
**Date:** 2026-12-25 00:32 UTC  
**Total duration:** 13h11m27s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 871 | 0 | 2 | 873 | 99.8% | 99.8% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1373 | 1 | 0 | 1374 | 99.9% | 100% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1572 | 0 | 0 | 1572 | 100% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 242 | 67 | 43 | 352 | 68.8% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 105 | 9 | 5 | 119 | 88.2% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 223 | 1 | 0 | 224 | 99.6% | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 484 | 0 | 0 | 484 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4672** | **83** | **53** | **4808** | **97.2%** | **98.9%** | |
| **Total** (upstream + this project's own suite) | **5156** | **83** | **53** | **5292** | **97.4%** | **99.0%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*53 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 129,546 | 129,827 | 99.8% |
| avm2 | 173,311 | 173,312 | 100.00% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,970 | 85,970 | 100% |
| from_gnash/actionscript.all | 79,147 | 82,020 | 96.5% |
| from_gnash/misc-ming.all | 5,800 | 5,911 | 98.1% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,413 | 2,413 | 100% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 9,231 | 9,231 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **489,835** | **493,155** | **99.3%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 2 | - |
| avm2 | - | 1 |
| fonts | - | - |
| from_avmplus | - | - |
| from_gnash/actionscript.all | 43 | 67 |
| from_gnash/misc-ming.all | 5 | 9 |
| from_gnash/misc-mtasc.all | - | 1 |
| from_gnash/misc-swfc.all | 1 | 2 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | 1 |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | 1 |
| regression | - | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | - | - |
| visual | - | - |
| **Total** | **53** | **83** |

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
| from_gnash/misc-ming.all | GradientFillTest | 99% |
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
| from_gnash/actionscript.all | Function-v5__fp14 | 95% |
| from_gnash/actionscript.all | Function-v5__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 94% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m24s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 28.9s — slowest: `g711` (36.1s)

### avm1

- **Pass:** 871/873 (99.8%)
- **Ignored:** 9 tests
- **Duration:** 1h59m16s across 30 shards
- **Lines:** 129,546/129,827 matching (99.8%)
- **Avg test duration:** 8.1s — slowest: `system_capabilities_player_type` (61.7s)

### avm2

- **Pass:** 1373/1374 (99.9%)
- **Ignored:** 17 tests
- **Duration:** 3h26m03s across 30 shards
- **Lines:** 173,311/173,312 matching (100.00%)
- **Avg test duration:** 8.8s — slowest: `away3d_advanced_shallow_water_demo` (85.6s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 3m36s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 19.6s — slowest: `device_font_kerning` (35.7s)

### from_avmplus

- **Pass:** 1572/1572 (100%)
- **Ignored:** 2 tests
- **Duration:** 1h52m34s across 30 shards
- **Lines:** 85,970/85,970 matching (100%)
- **Avg test duration:** 4.2s — slowest: `ecma3/Statements/eregress_74474_003` (52.3s)

### from_gnash/actionscript.all

- **Pass:** 242/352 (68.8%)
- **Ignored:** 19 tests
- **Duration:** 46m26s across 30 shards
- **Lines:** 79,147/82,020 matching (96.5%)
- **Avg test duration:** 7.6s — slowest: `MovieClip-v7__fp19` (75.7s)

### from_gnash/misc-ming.all

- **Pass:** 105/119 (88.2%)
- **Ignored:** 1 tests
- **Duration:** 44m48s across 30 shards
- **Lines:** 5,800/5,911 matching (98.1%)
- **Avg test duration:** 22.3s — slowest: `matrix_test` (124.7s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m53s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 25.9s — slowest: `hello` (32.8s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 9m24s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 23.5s — slowest: `edittext_test1` (33.2s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 9m17s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 25.3s — slowest: `dict_event` (32.7s)

### from_shumway

- **Pass:** 223/224 (99.6%)
- **Ignored:** 5 tests
- **Duration:** 51m33s across 30 shards
- **Lines:** 2,413/2,413 matching (100%)
- **Avg test duration:** 13.1s — slowest: `acid/acid-large` (95.6s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m59s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 3.8s — slowest: `text-bind` (27.6s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 55s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 18.4s — slowest: `avm1_non_swf_import` (30.8s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m07s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 5.6s — slowest: `avm1_sprite_sc_ignored` (29.0s)

### regression

- **Pass:** 484/484 (100%)
- **Duration:** 1h52m46s across 30 shards
- **Lines:** 9,231/9,231 matching (100%)
- **Avg test duration:** 13.9s — slowest: `avm2_json_roundtrip_bounded` (61.5s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m15s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 8.3s — slowest: `agal_dp3_attribute_formats` (25.8s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 2m32s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 16.9s — slowest: `define_shape_style_count/swf1` (29.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 4m04s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 20.3s — slowest: `auto_size/return` (41.1s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 6m44s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 19.2s — slowest: `frame_script_cleanup_goto` (35.1s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 49m42s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 19.0s — slowest: `definefont4` (89.6s)
