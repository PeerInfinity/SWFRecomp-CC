# Ruffle Test Results (Graphics)

*See [RUFFLE_RESULTS_GRAPHICS_FILTERED.md](RUFFLE_RESULTS_GRAPHICS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `2ef4a2be87bf`  
**Date:** 2026-12-25 02:46 UTC  
**Total duration:** 9h58m03s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics.md) |
| avm1 | 877 | 2 | 3 | 882 | 99.4% | 99.7% | [details](../tests/swfs/avm1/_results/results_graphics.md) |
| avm2 | 1383 | 5 | 3 | 1391 | 99.4% | 99.8% | [details](../tests/swfs/avm2/_results/results_graphics.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_graphics.md) |
| from_avmplus | 1572 | 0 | 2 | 1574 | 99.9% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results_graphics.md) |
| from_gnash/actionscript.all | 244 | 68 | 59 | 371 | 65.8% | 84.1% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md) |
| from_gnash/misc-ming.all | 106 | 9 | 5 | 120 | 88.3% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md) |
| from_shumway | 227 | 1 | 1 | 229 | 99.1% | 99.6% | [details](../tests/swfs/from_shumway/_results/results_graphics.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics.md) |
| mixed_avm | 11 | 0 | 1 | 12 | 91.7% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics.md) |
| regression | 503 | 0 | 0 | 503 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_graphics.md) |
| **Upstream corpus** (all but regression) | **4696** | **89** | **76** | **4861** | **96.6%** | **98.4%** | |
| **Total** (upstream + this project's own suite) | **5199** | **89** | **76** | **5364** | **96.9%** | **98.6%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 136,591 | 139,752 | 97.7% |
| avm2 | 174,630 | 174,767 | 99.9% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,982 | 85,996 | 99.98% |
| from_gnash/actionscript.all | 90,449 | 124,051 | 72.9% |
| from_gnash/misc-ming.all | 5,843 | 5,953 | 98.2% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,482 | 2,484 | 99.9% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 75 | 79 | 94.9% |
| regression | 10,175 | 10,175 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **510,587** | **547,649** | **93.2%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | - |
| avm1 | 3 |
| avm2 | 3 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 59 |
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
| **Total** | **76** |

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
| avm1 | - | - | 680 | - |
| avm2 | - | - | 14 | - |
| from_gnash/actionscript.all | 3 | - | 7151 | 252 |
| from_gnash/misc-ming.all | - | - | 1 | - |
| from_shumway | - | - | 21 | - |
| mixed_avm | - | - | 18 | - |

**avm1 — newly passing:** `global_instance_decls`

**avm2 — newly passing:** `edittext_device_transform_layout`

**from_gnash/actionscript.all — newly passing:** `TextFormat-v7`, `TextFormat-v8`

**from_shumway — newly passing:** `avm1movie`, `flash_text_TextField2`

**mixed_avm — newly passing:** `avm2_loads_avm1_events`

*Comparing `ac363c83e466` → `2ef4a2be87bf`*

## Per-Suite Details

### audio

- **Pass:** 5/5 (100%)
- **Duration:** 1m29s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 17.9s — slowest: `aac` (36.0s)

### avm1

- **Pass:** 877/882 (99.4%)
- **Duration:** 1h36m35s across 30 shards
- **Lines:** 136,591/139,752 matching (97.7%)
- **Avg test duration:** 6.5s — slowest: `asfunction` (56.0s)

### avm2

- **Pass:** 1383/1391 (99.4%)
- **Duration:** 2h32m49s across 30 shards
- **Lines:** 174,630/174,767 matching (99.9%)
- **Avg test duration:** 6.6s — slowest: `away3d_advanced_shallow_water_demo` (114.1s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 49s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 4.4s — slowest: `embed_matching/fallback_preferences` (6.3s)

### from_avmplus

- **Pass:** 1572/1574 (99.9%)
- **Duration:** 1h50m01s across 30 shards
- **Lines:** 85,982/85,996 matching (99.98%)
- **Avg test duration:** 4.2s — slowest: `ecma3/Statements/eregress_74474_003` (63.5s)

### from_gnash/actionscript.all

- **Pass:** 244/371 (65.8%)
- **Duration:** 46m45s across 30 shards
- **Lines:** 90,449/124,051 matching (72.9%)
- **Avg test duration:** 7.5s — slowest: `MovieClip-v6` (78.6s)

### from_gnash/misc-ming.all

- **Pass:** 106/120 (88.3%)
- **Duration:** 38m13s across 30 shards
- **Lines:** 5,843/5,953 matching (98.2%)
- **Avg test duration:** 19.1s — slowest: `matrix_test` (87.8s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 1m42s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 11.4s — slowest: `exception` (35.6s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 8m19s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 20.8s — slowest: `opcode_guard_test2` (33.2s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 9m15s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 25.2s — slowest: `afunc_dict` (31.0s)

### from_shumway

- **Pass:** 227/229 (99.1%)
- **Duration:** 35m25s across 30 shards
- **Lines:** 2,482/2,484 matching (99.9%)
- **Avg test duration:** 9.2s — slowest: `acid/acid-large` (69.0s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 3m16s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 4.1s — slowest: `label` (29.5s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 59s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 19.7s — slowest: `empty_url` (30.3s)

### mixed_avm

- **Pass:** 11/12 (91.7%)
- **Duration:** 1m01s across 30 shards
- **Lines:** 75/79 matching (94.9%)
- **Avg test duration:** 5.1s — slowest: `avm1_sprite_sc_ignored` (19.6s)

### regression

- **Pass:** 503/503 (100%)
- **Duration:** 59m54s across 30 shards
- **Lines:** 10,175/10,175 matching (100%)
- **Avg test duration:** 7.1s — slowest: `avm2_load_order` (63.4s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 55s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 6.1s — slowest: `agal_dp3_attribute_formats` (7.8s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m29s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 9.9s — slowest: `convolution_filter_big_matrix` (29.7s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 2m26s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 12.2s — slowest: `auto_size/height` (51.7s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 5m09s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 14.7s — slowest: `frame_script_construct` (32.5s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 21m24s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 8.1s — slowest: `definefont4` (117.6s)
