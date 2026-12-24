# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `6d130077c6ca`  
**Date:** 2026-12-24 21:56 UTC  
**Total duration:** 40h07m01s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 869 | 6 | 7 | 882 | 98.5% | 99.2% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1283 | 12 | 2 | 1297 | 98.9% ⚠️ | 99.8% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1572 | 0 | 2 | 1574 | 99.9% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 228 | 81 | 62 | 371 | 61.5% | 83.3% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 102 | 13 | 5 | 120 | 85.0% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 221 | 7 | 1 | 229 | 96.5% | 99.6% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 434 | 0 | 0 | 434 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4558** | **127** | **82** | **4767** | **95.6%** | **98.3%** | |
| **Total** (upstream + this project's own suite) | **4992** | **127** | **82** | **5201** | **96.0%** | **98.4%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

### ⚠️ Incomplete Runs

- **avm2**: 28/30 shards produced results (2 missing)

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 129,240 | 139,752 | 92.5% |
| avm2 | 162,919 | 163,075 | 99.9% |
| fonts | 1,174 | 1,188 | 98.8% |
| from_avmplus | 85,982 | 85,996 | 99.98% |
| from_gnash/actionscript.all | 80,249 | 124,052 | 64.7% |
| from_gnash/misc-ming.all | 5,421 | 5,952 | 91.1% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,437 | 2,484 | 98.1% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 7,470 | 7,470 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 366 | 415 | 88.2% |
| **Total** | **478,072** | **533,252** | **89.7%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 7 |
| avm2 | 2 |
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
| **Total** | **82** |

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

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| avm2 | - | - | 44 | - |
| from_avmplus | - | - | 1 | - |
| from_gnash/actionscript.all | - | - | 671 | - |

**avm2 — newly passing:** `error_1034_debug_string`, `soundchannel_soundcomplete`, `uncaught_errors_stringified`

**from_avmplus — newly passing:** `as3/Types/Number/cos`

**from_gnash/actionscript.all — newly passing:** `ASnative-v5`, `ASnative-v6`, `ASnative-v7`, `ASnative-v8`, `Camera-v6`, `Camera-v7`, `Camera-v8`, `Math-v5`, `Math-v6`, `Math-v7`, `Math-v8`, `Microphone-v6`, `Microphone-v7`, `Microphone-v8`, `MovieClipLoader-v7`, `MovieClipLoader-v8`

*Comparing `4ac92a1551ff` → `6d130077c6ca`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 2m55s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 35.1s — slowest: `aac` (47.4s)

### avm1

- **Pass:** 869/882 (98.5%)
- **Duration:** 5h44m12s across 30 shards
- **Lines:** 129,240/139,752 matching (92.5%)
- **Avg test duration:** 23.4s — slowest: `define_font_glyph_table_order` (58.5s)

### avm2

- **Pass:** 1283/1297 (98.9%)
- **Duration:** 11h13m12s across 28 shards
- **Lines:** 162,919/163,075 matching (99.9%)
- **Avg test duration:** 31.1s — slowest: `loader_applicationDomain` (73.9s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 5m24s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 29.5s — slowest: `embed_matching/fallback_preferences` (41.4s)

### from_avmplus

- **Pass:** 1572/1574 (99.9%)
- **Duration:** 12h51m37s across 30 shards
- **Lines:** 85,982/85,996 matching (99.98%)
- **Avg test duration:** 29.4s — slowest: `ecma3/Statements/eregress_74474_002` (94.2s)

### from_gnash/actionscript.all

- **Pass:** 228/371 (61.5%)
- **Duration:** 1h59m31s across 30 shards
- **Lines:** 80,249/124,052 matching (64.7%)
- **Avg test duration:** 19.3s — slowest: `MovieClip-v8` (92.9s)

### from_gnash/misc-ming.all

- **Pass:** 102/120 (85.0%)
- **Duration:** 52m26s across 30 shards
- **Lines:** 5,421/5,952 matching (91.1%)
- **Avg test duration:** 26.2s — slowest: `matrix_test` (111.5s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m41s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 24.6s — slowest: `exception` (29.7s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 10m21s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 25.9s — slowest: `movieclip_destruction_test1` (32.3s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 9m07s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 24.9s — slowest: `registers` (30.4s)

### from_shumway

- **Pass:** 221/229 (96.5%)
- **Duration:** 1h49m42s across 30 shards
- **Lines:** 2,437/2,484 matching (98.1%)
- **Avg test duration:** 28.7s — slowest: `acid/acid-large` (76.5s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 19m13s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 24.5s — slowest: `nativeinheritance` (30.2s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 1m15s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 25.2s — slowest: `empty_url` (29.6s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 5m43s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 28.6s — slowest: `avm2_loads_avm1_v10` (36.7s)

### regression

- **Pass:** 434/434 (100%)
- **Duration:** 2h58m58s across 30 shards
- **Lines:** 7,470/7,470 matching (100%)
- **Avg test duration:** 24.7s — slowest: `avm2_parent_child_static_text` (60.4s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 4m59s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 33.3s — slowest: `request_matching_profiles` (41.2s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 3m34s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 23.8s — slowest: `define_shape_style_count/swf2` (28.6s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 5m51s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 29.3s — slowest: `auto_size/width` (38.6s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 11m03s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 31.6s — slowest: `missing_frame_scripts` (39.9s)

### visual

- **Pass:** 155/157 (98.7%)
- **Duration:** 1h14m05s across 30 shards
- **Lines:** 366/415 matching (88.2%)
- **Avg test duration:** 28.3s — slowest: `definefont4` (98.5s)
