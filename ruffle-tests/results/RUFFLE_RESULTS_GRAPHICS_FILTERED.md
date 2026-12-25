# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `cfe44c85ab1a`  
**Date:** 2026-12-25 13:22 UTC  
**Total duration:** 6h23m56s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 874 | 0 | 1 | 875 | 99.9% | 99.9% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1373 | 1 | 1 | 1375 | 99.9% | 99.9% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1572 | 0 | 0 | 1572 | 100% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 244 | 65 | 43 | 352 | 69.3% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 108 | 7 | 4 | 119 | 90.8% | 96.6% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 225 | 0 | 0 | 225 | 100% | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 11 | 0 | 1 | 12 | 91.7% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 568 | 0 | 1 | 569 | 99.8% | 99.8% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4683** | **77** | **52** | **4812** | **97.3%** | **98.9%** | |
| **Total** (upstream + this project's own suite) | **5251** | **77** | **53** | **5381** | **97.6%** | **99.0%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*50 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 134,896 | 135,149 | 99.8% |
| avm2 | 173,482 | 173,506 | 99.99% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,970 | 85,970 | 100% |
| from_gnash/actionscript.all | 79,245 | 82,020 | 96.6% |
| from_gnash/misc-ming.all | 5,815 | 5,911 | 98.4% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,431 | 2,431 | 100% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 75 | 79 | 94.9% |
| regression | 18,257 | 18,273 | 99.9% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **504,531** | **507,731** | **99.4%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 1 | - |
| avm2 | 1 | 1 |
| fonts | - | - |
| from_avmplus | - | - |
| from_gnash/actionscript.all | 43 | 65 |
| from_gnash/misc-ming.all | 4 | 7 |
| from_gnash/misc-mtasc.all | - | 1 |
| from_gnash/misc-swfc.all | 1 | 2 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | - |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | - |
| regression | 1 | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | - | - |
| visual | - | - |
| **Total** | **53** | **77** |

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
| regression | avm2_gradient_radial_spread | 96% |
| from_gnash/actionscript.all | Function-v5__fp14 | 95% |
| from_gnash/actionscript.all | Function-v5__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 94% |
| avm2 | xml_property_is_enumerable | 88% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 1m08s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 13.6s — slowest: `g711` (35.1s)

### avm1

- **Pass:** 874/875 (99.9%)
- **Ignored:** 7 tests
- **Duration:** 1h08m09s across 30 shards
- **Lines:** 134,896/135,149 matching (99.8%)
- **Avg test duration:** 4.6s — slowest: `tab_ordering_custom_basic` (52.5s)

### avm2

- **Pass:** 1373/1375 (99.9%)
- **Ignored:** 17 tests
- **Duration:** 1h42m00s across 30 shards
- **Lines:** 173,482/173,506 matching (99.99%)
- **Avg test duration:** 4.3s — slowest: `away3d_advanced_shallow_water_demo` (93.3s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 38s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 3.4s — slowest: `device_font_kerning` (7.0s)

### from_avmplus

- **Pass:** 1572/1572 (100%)
- **Ignored:** 2 tests
- **Duration:** 1h23m38s across 30 shards
- **Lines:** 85,970/85,970 matching (100%)
- **Avg test duration:** 3.1s — slowest: `ecma3/Statements/eregress_74474_003` (56.6s)

### from_gnash/actionscript.all

- **Pass:** 244/352 (69.3%)
- **Ignored:** 19 tests
- **Duration:** 32m51s across 30 shards
- **Lines:** 79,245/82,020 matching (96.6%)
- **Avg test duration:** 5.4s — slowest: `MovieClip-v8` (54.5s)

### from_gnash/misc-ming.all

- **Pass:** 108/119 (90.8%)
- **Ignored:** 1 tests
- **Duration:** 10m13s across 30 shards
- **Lines:** 5,815/5,911 matching (98.4%)
- **Avg test duration:** 5.1s — slowest: `matrix_test` (91.7s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 29s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 3.2s — slowest: `levels` (5.4s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 1m13s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 3.0s — slowest: `edittext_test1` (4.4s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 51s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 2.3s — slowest: `zeroframe_definesprite` (3.1s)

### from_shumway

- **Pass:** 225/225 (100%)
- **Ignored:** 4 tests
- **Duration:** 15m24s across 30 shards
- **Lines:** 2,431/2,431 matching (100%)
- **Avg test duration:** 3.9s — slowest: `acid/acid-large` (105.4s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 1m46s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.2s — slowest: `text-bind` (3.3s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 57s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 19.0s — slowest: `avm1_non_swf_import` (30.1s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 31s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 2.5s — slowest: `avm2_loads_avm1_events` (3.7s)

### regression

- **Pass:** 568/569 (99.8%)
- **Duration:** 44m02s across 30 shards
- **Lines:** 18,257/18,273 matching (99.9%)
- **Avg test duration:** 4.6s — slowest: `lowq_thick_curves_probe` (74.1s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 44s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 4.9s — slowest: `sampler_odd_size` (6.4s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 22s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 2.4s — slowest: `lzma_length_too_short` (2.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 2m16s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 11.4s — slowest: `auto_size/return` (51.2s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 1m02s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 2.9s — slowest: `frame_script_cleanup2` (4.1s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 15m37s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 5.9s — slowest: `definefont4` (93.4s)
