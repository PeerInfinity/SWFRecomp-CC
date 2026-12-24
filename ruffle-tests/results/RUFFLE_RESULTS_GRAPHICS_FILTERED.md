# Ruffle Test Results (Graphics) (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS_GRAPHICS.md](RUFFLE_RESULTS_GRAPHICS.md) for unfiltered results.*

**Commit:** `6d130077c6ca`  
**Date:** 2026-12-24 21:56 UTC  
**Total duration:** 40h07m01s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 5 | 0 | 0 | 5 | 100% | 100% | [details](../tests/swfs/audio/_results/results_graphics_filtered.md) |
| avm1 | 865 | 4 | 4 | 873 | 99.1% | 99.5% | [details](../tests/swfs/avm1/_results/results_graphics_filtered.md) |
| avm2 | 1274 | 4 | 0 | 1278 | 99.7% ⚠️ | 100% | [details](../tests/swfs/avm2/_results/results_graphics_filtered.md) |
| fonts | 10 | 1 | 0 | 11 | 90.9% | 100% | [details](../tests/swfs/fonts/_results/results_graphics_filtered.md) |
| from_avmplus | 1572 | 0 | 0 | 1572 | 100% | 100% | [details](../tests/swfs/from_avmplus/_results/results_graphics_filtered.md) |
| from_gnash/actionscript.all | 228 | 81 | 43 | 352 | 64.8% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-ming.all | 101 | 13 | 5 | 119 | 84.9% | 95.8% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics_filtered.md) |
| from_shumway | 219 | 4 | 0 | 223 | 98.2% | 100% | [details](../tests/swfs/from_shumway/_results/results_graphics_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_graphics_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_graphics_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_graphics_filtered.md) |
| regression | 434 | 0 | 0 | 434 | 100% | 100% | [details](../tests/swfs/regression/_results/results_graphics_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_graphics_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_graphics_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_graphics_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_graphics_filtered.md) |
| visual | 155 | 2 | 0 | 157 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results_graphics_filtered.md) |
| **Upstream corpus** (all but regression) | **4542** | **114** | **55** | **4711** | **96.4%** | **98.8%** | |
| **Total** (upstream + this project's own suite) | **4976** | **114** | **55** | **5145** | **96.7%** | **98.9%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*56 tests ignored.*

### ⚠️ Incomplete Runs

- **avm2**: 28/30 shards produced results (2 missing)

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 24 | 24 | 100% |
| avm1 | 126,676 | 129,827 | 97.6% |
| avm2 | 161,624 | 161,656 | 99.98% |
| fonts | 1,174 | 1,188 | 98.8% |
| from_avmplus | 85,970 | 85,970 | 100% |
| from_gnash/actionscript.all | 79,017 | 82,021 | 96.3% |
| from_gnash/misc-ming.all | 5,379 | 5,910 | 91.0% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,386 | 2,409 | 99.0% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 7,470 | 7,470 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 366 | 415 | 88.2% |
| **Total** | **472,876** | **479,734** | **98.6%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | - | - |
| avm1 | 4 | 4 |
| avm2 | - | 4 |
| fonts | - | 1 |
| from_avmplus | - | - |
| from_gnash/actionscript.all | 43 | 81 |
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
| **Total** | **55** | **114** |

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
- **Duration:** 2m55s across 30 shards
- **Lines:** 24/24 matching (100%)
- **Avg test duration:** 35.1s — slowest: `aac` (47.4s)

### avm1

- **Pass:** 865/873 (99.1%)
- **Ignored:** 9 tests
- **Duration:** 5h44m12s across 30 shards
- **Lines:** 126,676/129,827 matching (97.6%)
- **Avg test duration:** 23.4s — slowest: `define_font_glyph_table_order` (58.5s)

### avm2

- **Pass:** 1274/1278 (99.7%)
- **Ignored:** 19 tests
- **Duration:** 11h13m12s across 28 shards
- **Lines:** 161,624/161,656 matching (99.98%)
- **Avg test duration:** 31.1s — slowest: `loader_applicationDomain` (73.9s)

### fonts

- **Pass:** 10/11 (90.9%)
- **Duration:** 5m24s across 30 shards
- **Lines:** 1,174/1,188 matching (98.8%)
- **Avg test duration:** 29.5s — slowest: `embed_matching/fallback_preferences` (41.4s)

### from_avmplus

- **Pass:** 1572/1572 (100%)
- **Ignored:** 2 tests
- **Duration:** 12h51m37s across 30 shards
- **Lines:** 85,970/85,970 matching (100%)
- **Avg test duration:** 29.4s — slowest: `ecma3/Statements/eregress_74474_002` (94.2s)

### from_gnash/actionscript.all

- **Pass:** 228/352 (64.8%)
- **Ignored:** 19 tests
- **Duration:** 1h59m31s across 30 shards
- **Lines:** 79,017/82,021 matching (96.3%)
- **Avg test duration:** 20.0s — slowest: `MovieClip-v8` (92.9s)

### from_gnash/misc-ming.all

- **Pass:** 101/119 (84.9%)
- **Ignored:** 1 tests
- **Duration:** 52m26s across 30 shards
- **Lines:** 5,379/5,910 matching (91.0%)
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

- **Pass:** 219/223 (98.2%)
- **Ignored:** 6 tests
- **Duration:** 1h49m42s across 30 shards
- **Lines:** 2,386/2,409 matching (99.0%)
- **Avg test duration:** 28.4s — slowest: `acid/acid-large` (76.5s)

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
