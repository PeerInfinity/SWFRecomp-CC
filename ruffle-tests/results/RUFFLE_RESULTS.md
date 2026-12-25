# Ruffle Test Results

*See [RUFFLE_RESULTS_FILTERED.md](RUFFLE_RESULTS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `c7f7391740a8`  
**Date:** 2026-12-25 04:56 UTC  
**Total duration:** 8h00m51s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results.md) |
| avm1 | 878 | 2 | 2 | 882 | 99.5% | 99.8% | [details](../tests/swfs/avm1/_results/results.md) |
| avm2 | 1382 | 5 | 4 | 1391 | 99.4% | 99.7% | [details](../tests/swfs/avm2/_results/results.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results.md) |
| from_avmplus | 1572 | 0 | 2 | 1574 | 99.9% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results.md) |
| from_gnash/actionscript.all | 244 | 68 | 59 | 371 | 65.8% | 84.1% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results.md) |
| from_gnash/misc-ming.all | 109 | 7 | 4 | 120 | 90.8% | 96.7% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results.md) |
| from_shumway | 228 | 0 | 1 | 229 | 99.6% | 99.6% | [details](../tests/swfs/from_shumway/_results/results.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results.md) |
| mixed_avm | 11 | 0 | 1 | 12 | 91.7% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results.md) |
| regression | 533 | 0 | 2 | 535 | 99.6% | 99.6% | [details](../tests/swfs/regression/_results/results.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results.md) |
| **Upstream corpus** (all but regression) | **4699** | **86** | **76** | **4861** | **96.7%** | **98.4%** | |
| **Total** (upstream + this project's own suite) | **5232** | **86** | **78** | **5396** | **97.0%** | **98.6%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 136,623 | 139,754 | 97.8% |
| avm2 | 174,525 | 174,769 | 99.9% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,982 | 85,996 | 99.98% |
| from_gnash/actionscript.all | 90,449 | 124,051 | 72.9% |
| from_gnash/misc-ming.all | 5,857 | 5,953 | 98.4% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,483 | 2,484 | 99.96% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 75 | 79 | 94.9% |
| regression | 11,652 | 11,654 | 99.98% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **512,000** | **549,132** | **93.2%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | 1 |
| avm1 | 2 |
| avm2 | 4 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 59 |
| from_gnash/misc-ming.all | 4 |
| from_gnash/misc-mtasc.all | - |
| from_gnash/misc-swfc.all | 1 |
| from_gnash/misc-swfmill.all | 1 |
| from_shumway | 1 |
| from_shumway/avm1 | - |
| import_assets | - |
| mixed_avm | 1 |
| regression | 2 |
| stage3d | - |
| swf | - |
| text | - |
| timeline | - |
| visual | - |
| **Total** | **78** |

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
| from_shumway | - | - | 1 | - |
| regression | - | 2 | - | 2 |

**avm1 — newly passing:** `get_variable_in_scope`

**from_gnash/misc-ming.all — newly passing:** `ButtonEventsTest`, `GradientFillTest`, `loading/loadMovieTest`

**from_shumway — newly passing:** `flash_text_TextField`

**regression — newly failing:** `avm2_graphics_runtime`, `avm2_timeline_gradients`

*Comparing `2ef4a2be87bf` → `c7f7391740a8`*

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 2 | 4 | 50.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 30s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 5.9s — slowest: `stream_incomplete_loop` (21.5s)

### avm1

- **Pass:** 878/882 (99.5%)
- **Duration:** 1h15m33s across 30 shards
- **Lines:** 136,623/139,754 matching (97.8%)
- **Avg test duration:** 5.1s — slowest: `system_capabilities_player_type` (59.7s)

### avm2

- **Pass:** 1382/1391 (99.4%)
- **Duration:** 2h02m32s across 30 shards
- **Lines:** 174,525/174,769 matching (99.9%)
- **Avg test duration:** 5.2s — slowest: `away3d_advanced_shallow_water_demo` (111.4s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 27s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 2.5s — slowest: `embed_matching/fallback_preferences` (5.8s)

### from_avmplus

- **Pass:** 1572/1574 (99.9%)
- **Duration:** 1h18m11s across 30 shards
- **Lines:** 85,982/85,996 matching (99.98%)
- **Avg test duration:** 2.9s — slowest: `ecma3/Statements/eregress_74474_003` (65.7s)

### from_gnash/actionscript.all

- **Pass:** 244/371 (65.8%)
- **Duration:** 39m10s across 30 shards
- **Lines:** 90,449/124,051 matching (72.9%)
- **Avg test duration:** 6.3s — slowest: `MovieClip-v7__fp19` (62.2s)

### from_gnash/misc-ming.all

- **Pass:** 109/120 (90.8%)
- **Duration:** 36m28s across 30 shards
- **Lines:** 5,857/5,953 matching (98.4%)
- **Avg test duration:** 18.2s — slowest: `matrix_test` (121.0s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 1m31s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 10.1s — slowest: `exception` (28.1s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m06s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 20.3s — slowest: `swf4opcode` (31.0s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m46s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 23.9s — slowest: `trace-as2/root_onload` (29.8s)

### from_shumway

- **Pass:** 228/229 (99.6%)
- **Duration:** 29m30s across 30 shards
- **Lines:** 2,483/2,484 matching (99.96%)
- **Avg test duration:** 7.7s — slowest: `acid/acid-large` (68.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m06s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.6s — slowest: `hitarea` (24.4s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 57s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 19.0s — slowest: `empty_url` (28.0s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 46s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 3.8s — slowest: `avm1_sprite_sc_ignored` (23.1s)

### regression

- **Pass:** 533/535 (99.6%)
- **Duration:** 49m58s across 30 shards
- **Lines:** 11,652/11,654 matching (99.98%)
- **Avg test duration:** 5.6s — slowest: `avm2_activation_vtable_bounded` (60.2s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 35s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 3.8s — slowest: `scissor_rectangle` (5.2s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m19s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 8.8s — slowest: `swf_length_too_long` (27.0s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 2m01s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 10.1s — slowest: `auto_size/return` (43.9s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 4m48s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 13.7s — slowest: `swf_9_frame_script_button_order` (29.7s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 17m31s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 6.7s — slowest: `definefont4` (78.6s)
