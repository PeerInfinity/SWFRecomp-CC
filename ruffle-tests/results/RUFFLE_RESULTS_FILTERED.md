# Ruffle Test Results (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS.md](RUFFLE_RESULTS.md) for unfiltered results.*

**Commit:** `b2dad8083129`  
**Date:** 2026-12-24 23:14 UTC  
**Total duration:** 9h03m00s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results_filtered.md) |
| avm1 | 869 | 1 | 3 | 873 | 99.5% | 99.7% | [details](../tests/swfs/avm1/_results/results_filtered.md) |
| avm2 | 1372 | 2 | 1 | 1375 | 99.8% | 99.9% | [details](../tests/swfs/avm2/_results/results_filtered.md) |
| fonts | 11 | 0 | 0 | 11 | 100% | 100% | [details](../tests/swfs/fonts/_results/results_filtered.md) |
| from_avmplus | 1572 | 0 | 0 | 1572 | 100% | 100% | [details](../tests/swfs/from_avmplus/_results/results_filtered.md) |
| from_gnash/actionscript.all | 239 | 70 | 43 | 352 | 67.9% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_filtered.md) |
| from_gnash/misc-ming.all | 104 | 9 | 6 | 119 | 87.4% | 95.0% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_filtered.md) |
| from_gnash/misc-mtasc.all | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_filtered.md) |
| from_gnash/misc-swfc.all | 21 | 2 | 1 | 24 | 87.5% | 95.8% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_filtered.md) |
| from_shumway | 223 | 1 | 0 | 224 | 99.6% | 100% | [details](../tests/swfs/from_shumway/_results/results_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_filtered.md) |
| regression | 465 | 0 | 0 | 465 | 100% | 100% | [details](../tests/swfs/regression/_results/results_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_filtered.md) |
| timeline | 21 | 0 | 0 | 21 | 100% | 100% | [details](../tests/swfs/timeline/_results/results_filtered.md) |
| visual | 157 | 0 | 0 | 157 | 100% | 100% | [details](../tests/swfs/visual/_results/results_filtered.md) |
| **Upstream corpus** (all but regression) | **4664** | **88** | **57** | **4809** | **97.0%** | **98.8%** | |
| **Total** (upstream + this project's own suite) | **5129** | **88** | **57** | **5274** | **97.3%** | **98.9%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*52 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 129,261 | 129,827 | 99.6% |
| avm2 | 173,212 | 173,331 | 99.9% |
| fonts | 1,188 | 1,188 | 100% |
| from_avmplus | 85,970 | 85,970 | 100% |
| from_gnash/actionscript.all | 79,223 | 82,021 | 96.6% |
| from_gnash/misc-ming.all | 5,491 | 5,910 | 92.9% |
| from_gnash/misc-mtasc.all | 230 | 231 | 99.6% |
| from_gnash/misc-swfc.all | 639 | 660 | 96.8% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,413 | 2,413 | 100% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 8,522 | 8,522 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 432 | 432 | 100% |
| visual | 415 | 415 | 100% |
| **Total** | **488,503** | **492,465** | **99.2%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | 1 | - |
| avm1 | 3 | 1 |
| avm2 | 1 | 2 |
| fonts | - | - |
| from_avmplus | - | - |
| from_gnash/actionscript.all | 43 | 70 |
| from_gnash/misc-ming.all | 6 | 9 |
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
| **Total** | **57** | **88** |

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
| from_gnash/actionscript.all | getvariable-v6__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v7__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v8__fp9 | 95% |
| from_gnash/actionscript.all | Function-v5__fp14 | 95% |
| from_gnash/actionscript.all | Function-v5__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 94% |
| avm1 | netconnection_deserialize_amf0/array_constructor_unavailable | 91% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 2 | 4 | 50.0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m09s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 13.9s — slowest: `g711_event_alaw` (21.7s)

### avm1

- **Pass:** 869/873 (99.5%)
- **Ignored:** 9 tests
- **Duration:** 1h04m23s across 30 shards
- **Lines:** 129,261/129,827 matching (99.6%)
- **Avg test duration:** 4.3s — slowest: `netstream_play_flv_screen` (43.4s)

### avm2

- **Pass:** 1372/1375 (99.8%)
- **Ignored:** 16 tests
- **Duration:** 2h26m18s across 30 shards
- **Lines:** 173,212/173,331 matching (99.9%)
- **Avg test duration:** 6.2s — slowest: `away3d_advanced_shallow_water_demo` (87.4s)

### fonts

- **Pass:** 11/11 (100%)
- **Duration:** 2m51s across 30 shards
- **Lines:** 1,188/1,188 matching (100%)
- **Avg test duration:** 15.5s — slowest: `embed_matching/fallback_preferences` (31.6s)

### from_avmplus

- **Pass:** 1572/1572 (100%)
- **Ignored:** 2 tests
- **Duration:** 1h16m17s across 30 shards
- **Lines:** 85,970/85,970 matching (100%)
- **Avg test duration:** 2.9s — slowest: `ecma3/Statements/eregress_74474_003` (55.0s)

### from_gnash/actionscript.all

- **Pass:** 239/352 (67.9%)
- **Ignored:** 19 tests
- **Duration:** 29m03s across 30 shards
- **Lines:** 79,223/82,021 matching (96.6%)
- **Avg test duration:** 4.8s — slowest: `TextField-v8__fp14` (52.0s)

### from_gnash/misc-ming.all

- **Pass:** 104/119 (87.4%)
- **Ignored:** 1 tests
- **Duration:** 31m21s across 30 shards
- **Lines:** 5,491/5,910 matching (92.9%)
- **Avg test duration:** 15.7s — slowest: `matrix_test` (107.2s)

### from_gnash/misc-mtasc.all

- **Pass:** 8/9 (88.9%)
- **Duration:** 3m30s across 30 shards
- **Lines:** 230/231 matching (99.6%)
- **Avg test duration:** 23.4s — slowest: `implementsOpTest` (28.0s)

### from_gnash/misc-swfc.all

- **Pass:** 21/24 (87.5%)
- **Duration:** 7m32s across 30 shards
- **Lines:** 639/660 matching (96.8%)
- **Avg test duration:** 18.8s — slowest: `movieclip_destruction_test2` (29.6s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 8m19s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 22.7s — slowest: `registers__fp10` (30.1s)

### from_shumway

- **Pass:** 223/224 (99.6%)
- **Ignored:** 5 tests
- **Duration:** 40m58s across 30 shards
- **Lines:** 2,413/2,413 matching (100%)
- **Avg test duration:** 10.4s — slowest: `acid/acid-large` (69.8s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m05s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.6s — slowest: `text-bind` (27.7s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 43s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 14.4s — slowest: `empty_url` (21.8s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 23s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 1.9s — slowest: `avm2_loads_avm1` (3.2s)

### regression

- **Pass:** 465/465 (100%)
- **Duration:** 1h18m28s across 30 shards
- **Lines:** 8,522/8,522 matching (100%)
- **Avg test duration:** 10.1s — slowest: `avm2_external_interface_unavailable` (59.3s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 56s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 6.2s — slowest: `agal_dp3_attribute_formats` (24.2s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m36s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 10.7s — slowest: `swf_length_too_long` (27.0s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m20s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 16.6s — slowest: `text_caret_placement_align` (29.4s)

### timeline

- **Pass:** 21/21 (100%)
- **Duration:** 5m01s across 30 shards
- **Lines:** 432/432 matching (100%)
- **Avg test duration:** 14.3s — slowest: `swf_9_frame_script_goto_later_clip` (29.3s)

### visual

- **Pass:** 157/157 (100%)
- **Duration:** 38m40s across 30 shards
- **Lines:** 415/415 matching (100%)
- **Avg test duration:** 14.7s — slowest: `definefont4` (94.2s)
