# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `c7f7391740a8`  
**Date:** 2026-12-25 05:15 UTC  
**Total duration:** 9h06m53s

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
| regression | 533 | 0 | 2 | 535 | 99.6% | 99.6% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4700** | **86** | **75** | **4861** | **96.7%** | **98.5%** | |
| **Total** (upstream + this project's own suite) | **5233** | **86** | **77** | **5396** | **97.0%** | **98.6%** | |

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
| regression | 11,652 | 11,654 | 99.98% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **512,123** | **549,132** | **93.3%** |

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
| regression | 2 |
| stage3d | - |
| swf | - |
| text | - |
| timeline | - |
| visual | - |
| **Total** | **77** |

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
| regression | avm2_graphics_runtime | 86% |
| regression | avm2_timeline_gradients | 86% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| avm1 | 1 | - | 30 | - |
| avm2 | - | - | 11 | - |
| from_gnash/misc-ming.all | 1 | - | 14 | - |
| from_shumway | - | 1 | 1 | 1 |
| regression | - | 2 | - | 2 |

**avm1 — newly passing:** `get_variable_in_scope`

**from_gnash/misc-ming.all — newly passing:** `ButtonEventsTest`, `GradientFillTest`, `loading/loadMovieTest`

**from_shumway — newly passing:** `flash_text_TextField`

**from_shumway — newly failing:** `as3-loader/bug1157243/empty`

**regression — newly failing:** `avm2_graphics_runtime`, `avm2_timeline_gradients`

*Comparing `2ef4a2be87bf` → `c7f7391740a8`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 1m37s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 19.5s — slowest: `aac` (37.2s)

### avm1

- **Pass:** 878/882 (99.5%)
- **Duration:** 1h25m39s across 30 shards
- **Lines:** 136,623/139,754 matching (97.8%)
- **Avg test duration:** 5.8s — slowest: `system_capabilities_player_type` (61.5s)

### avm2

- **Pass:** 1383/1391 (99.4%)
- **Duration:** 2h18m07s across 30 shards
- **Lines:** 174,643/174,769 matching (99.9%)
- **Avg test duration:** 5.9s — slowest: `focusrect` (73.6s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 45s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 4.0s — slowest: `embed_matching/fallback_preferences` (6.5s)

### from_avmplus

- **Pass:** 1572/1574 (99.9%)
- **Duration:** 1h49m27s across 30 shards
- **Lines:** 85,982/85,996 matching (99.98%)
- **Avg test duration:** 4.1s — slowest: `ecma3/Statements/eregress_74474_003` (44.9s)

### from_gnash/actionscript.all

- **Pass:** 244/371 (65.8%)
- **Duration:** 42m33s across 30 shards
- **Lines:** 90,449/124,051 matching (72.9%)
- **Avg test duration:** 6.8s — slowest: `array-v8__fp13` (65.3s)

### from_gnash/misc-ming.all

- **Pass:** 109/120 (90.8%)
- **Duration:** 33m14s across 30 shards
- **Lines:** 5,857/5,953 matching (98.4%)
- **Avg test duration:** 16.6s — slowest: `matrix_test` (80.7s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 1m09s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 7.7s — slowest: `function_test` (23.2s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 7m53s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 19.7s — slowest: `movieclip_destruction_test3` (32.7s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 7m01s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 19.1s — slowest: `tags_after_last_showframe` (30.2s)

### from_shumway

- **Pass:** 227/229 (99.1%)
- **Duration:** 34m36s across 30 shards
- **Lines:** 2,482/2,484 matching (99.9%)
- **Avg test duration:** 9.0s — slowest: `acid/acid-large` (89.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m41s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 3.4s — slowest: `hitarea` (23.6s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 47s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 15.6s — slowest: `avm1_non_swf_import` (20.7s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 60s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 5.0s — slowest: `avm1_sprite_sc_ignored` (22.9s)

### regression

- **Pass:** 533/535 (99.6%)
- **Duration:** 53m37s across 30 shards
- **Lines:** 11,652/11,654 matching (99.98%)
- **Avg test duration:** 6.0s — slowest: `avm2_weak_dictionary_keys` (61.8s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 53s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 5.8s — slowest: `agal_dp3_attribute_formats` (8.5s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m05s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 7.2s — slowest: `swf_length_too_long` (23.1s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 2m08s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 10.7s — slowest: `auto_size/return` (37.2s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 3m04s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 8.8s — slowest: `swf_9_frame_script_dynamic_goto_2` (25.3s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 19m29s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 7.4s — slowest: `definefont4` (92.9s)
