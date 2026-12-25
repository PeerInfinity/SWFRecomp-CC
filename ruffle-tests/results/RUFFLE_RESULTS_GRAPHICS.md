# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `e30d52b7d747`  
**Date:** 2026-12-25 09:12 UTC  
**Total duration:** 6h11m03s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 878 | 2 | 2 | 882 | 99.5% | 99.8% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1383 | 5 | 3 | 1391 | 99.4% | 99.8% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1572 | 0 | 2 | 1574 | 99.9% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 244 | 68 | 59 | 371 | 65.8% | 84.1% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 109 | 7 | 4 | 120 | 90.8% | 96.7% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 227 | 0 | 2 | 229 | 99.1% | 99.1% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 11 | 0 | 1 | 12 | 91.7% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 541 | 0 | 0 | 541 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4700** | **86** | **75** | **4861** | **96.7%** | **98.5%** | |
| **Total** (upstream + this project's own suite) | **5241** | **86** | **75** | **5402** | **97.0%** | **98.6%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 136,623 | 139,754 | 97.8% |
| avm2 | 174,643 | 174,769 | 99.9% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,982 | 85,996 | 99.98% |
| from_gnash/actionscript.all | 90,449 | 124,051 | 72.9% |
| from_gnash/misc-ming.all | 5,857 | 5,953 | 98.4% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,482 | 2,484 | 99.9% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 75 | 79 | 94.9% |
| regression | 11,983 | 11,983 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **512,454** | **549,461** | **93.3%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 2 |
| avm2 | 3 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 59 |
| from_gnash/misc-ming.all | 4 |
| from_gnash/misc-mtasc.all | - |
| from_gnash/misc-swfc.all | 1 |
| from_gnash/misc-swfmill.all | 1 |
| from_shumway | 2 |
| from_shumway/avm1 | - |
| import_assets | - |
| mixed_avm | 1 |
| regression | - |
| stage3d | - |
| swf | - |
| text | - |
| timeline | - |
| visual | - |
| **Total** | **75** |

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
| from_gnash/actionscript.all | Function-v5__fp14 | 95% |
| from_gnash/actionscript.all | Function-v5__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 94% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| from_shumway | - | 1 | - | 1 |

**from_shumway — newly failing:** `as3-loader/bug1157243/empty`

*Comparing `d69e2afb55d1` → `e30d52b7d747`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 1m05s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 13.0s — slowest: `g711` (34.1s)

### avm1

- **Pass:** 878/882 (99.5%)
- **Duration:** 1h08m37s across 30 shards
- **Lines:** 136,623/139,754 matching (97.8%)
- **Avg test duration:** 4.6s — slowest: `focusrect_property_swf7` (52.7s)

### avm2

- **Pass:** 1383/1391 (99.4%)
- **Duration:** 1h35m31s across 30 shards
- **Lines:** 174,643/174,769 matching (99.9%)
- **Avg test duration:** 4.1s — slowest: `away3d_advanced_shallow_water_demo` (87.6s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 41s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 3.7s — slowest: `embed_matching/fallback_preferences` (8.7s)

### from_avmplus

- **Pass:** 1572/1574 (99.9%)
- **Duration:** 1h22m29s across 30 shards
- **Lines:** 85,982/85,996 matching (99.98%)
- **Avg test duration:** 3.1s — slowest: `ecma3/Statements/eregress_74474_003` (54.2s)

### from_gnash/actionscript.all

- **Pass:** 244/371 (65.8%)
- **Duration:** 33m38s across 30 shards
- **Lines:** 90,449/124,051 matching (72.9%)
- **Avg test duration:** 5.4s — slowest: `MovieClip-v8` (68.2s)

### from_gnash/misc-ming.all

- **Pass:** 109/120 (90.8%)
- **Duration:** 10m30s across 30 shards
- **Lines:** 5,857/5,953 matching (98.4%)
- **Avg test duration:** 5.2s — slowest: `matrix_test` (103.7s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 29s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 3.2s — slowest: `levels` (5.4s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 1m17s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 3.2s — slowest: `swf4opcode` (4.6s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 52s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 2.3s — slowest: `trace-as2/arguments` (2.8s)

### from_shumway

- **Pass:** 227/229 (99.1%)
- **Duration:** 15m18s across 30 shards
- **Lines:** 2,482/2,484 matching (99.9%)
- **Avg test duration:** 4.0s — slowest: `acid/acid-large` (77.9s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 1m48s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.3s — slowest: `filters` (3.1s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 56s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 18.6s — slowest: `avm1_non_swf_import` (29.0s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 31s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 2.5s — slowest: `avm2_loads_avm1_events` (3.5s)

### regression

- **Pass:** 541/541 (100%)
- **Duration:** 38m00s across 30 shards
- **Lines:** 11,983/11,983 matching (100%)
- **Avg test duration:** 4.2s — slowest: `avm2_stroke_curve_scale_s16_w16_k0` (48.5s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 43s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 4.7s — slowest: `request_profiles` (6.5s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 22s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 2.4s — slowest: `lzma_length_too_long` (2.9s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 2m10s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 10.9s — slowest: `auto_size/return` (46.9s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 1m05s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 3.1s — slowest: `frame_script_cleanup3` (4.1s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 14m58s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 5.7s — slowest: `definefont4` (96.0s)
