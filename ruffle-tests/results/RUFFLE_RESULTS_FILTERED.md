# Ruffle Test Results (Filtered)

*Tests on the [ignored list](../ignored_tests.txt) are excluded.*  
*See [RUFFLE_RESULTS.md](RUFFLE_RESULTS.md) for unfiltered results.*

**Commit:** `48f6ca5978c0`  
**Date:** 2026-12-13 08:57 UTC  
**Total duration:** 10h59m14s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results_filtered.md) |
| avm1 | 790 | 5 | 34 | 829 | 95.3% | 95.9% | [details](../tests/swfs/avm1/_results/results_filtered.md) |
| avm2 | 1312 | 16 | 9 | 1337 | 98.1% | 99.3% | [details](../tests/swfs/avm2/_results/results_filtered.md) |
| fonts | 8 | 1 | 2 | 11 | 72.7% | 81.8% | [details](../tests/swfs/fonts/_results/results_filtered.md) |
| from_avmplus | 1567 | 5 | 0 | 1572 | 99.7% | 100% | [details](../tests/swfs/from_avmplus/_results/results_filtered.md) |
| from_gnash/actionscript.all | 198 | 111 | 43 | 352 | 56.2% | 87.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results_filtered.md) |
| from_gnash/misc-ming.all | 79 | 30 | 10 | 119 | 66.4% | 91.6% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results_filtered.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results_filtered.md) |
| from_gnash/misc-swfc.all | 17 | 4 | 1 | 22 | 77.3% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results_filtered.md) |
| from_gnash/misc-swfmill.all | 20 | 1 | 1 | 22 | 90.9% | 95.5% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results_filtered.md) |
| from_shumway | 217 | 6 | 0 | 223 | 97.3% | 100% | [details](../tests/swfs/from_shumway/_results/results_filtered.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results_filtered.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results_filtered.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results_filtered.md) |
| regression | 348 | 0 | 1 | 349 | 99.7% | 99.7% | [details](../tests/swfs/regression/_results/results_filtered.md) |
| stage3d | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results_filtered.md) |
| swf | 9 | 0 | 0 | 9 | 100% | 100% | [details](../tests/swfs/swf/_results/results_filtered.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results_filtered.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results_filtered.md) |
| visual | 151 | 2 | 2 | 155 | 97.4% | 98.7% | [details](../tests/swfs/visual/_results/results_filtered.md) |
| **Upstream corpus** (all but regression) | **4432** | **185** | **105** | **4722** | **93.9%** | **97.8%** | |
| **Total** (upstream + this project's own suite) | **4780** | **185** | **106** | **5071** | **94.3%** | **97.9%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

*69 tests ignored.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 123,776 | 127,678 | 96.9% |
| avm2 | 161,914 | 163,139 | 99.2% |
| fonts | 930 | 1,188 | 78.3% |
| from_avmplus | 85,944 | 85,970 | 99.97% |
| from_gnash/actionscript.all | 78,152 | 82,021 | 95.3% |
| from_gnash/misc-ming.all | 4,758 | 5,910 | 80.5% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 575 | 624 | 92.1% |
| from_gnash/misc-swfmill.all | 129 | 139 | 92.8% |
| from_shumway | 2,368 | 2,409 | 98.3% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 3,916 | 3,917 | 99.97% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 425 | 432 | 98.4% |
| visual | 336 | 415 | 81.0% |
| **Total** | **464,816** | **475,479** | **97.8%** |

## Failure Breakdown

| Suite | output_mismatch | ruffle_matched |
|-------|-----------------:|----------------:|
| audio | 1 | - |
| avm1 | 34 | 5 |
| avm2 | 9 | 16 |
| fonts | 2 | 1 |
| from_avmplus | - | 5 |
| from_gnash/actionscript.all | 43 | 111 |
| from_gnash/misc-ming.all | 10 | 30 |
| from_gnash/misc-mtasc.all | - | 2 |
| from_gnash/misc-swfc.all | 1 | 4 |
| from_gnash/misc-swfmill.all | 1 | 1 |
| from_shumway | - | 6 |
| from_shumway/avm1 | - | - |
| import_assets | - | - |
| mixed_avm | 1 | 1 |
| regression | 1 | - |
| stage3d | - | - |
| swf | - | - |
| text | - | - |
| timeline | 1 | 1 |
| visual | 2 | 2 |
| **Total** | **106** | **185** |

## Near-Passing Tests (≥80% line match)

Tests with `output_mismatch` status but ≥80% of expected lines matching.

| Suite | Test | Match Rate |
|-------|------|----------:|
| from_gnash/actionscript.all | MovieClip-v8__fp13 | 100% |
| from_gnash/actionscript.all | MovieClip-v8__fp16 | 100% |
| from_gnash/actionscript.all | MovieClip-v8__fp21 | 100% |
| from_gnash/actionscript.all | MovieClip-v7__fp13 | 99% |
| from_gnash/actionscript.all | MovieClip-v7__fp16 | 99% |
| from_gnash/actionscript.all | MovieClip-v7__fp21 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp13 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp16 | 99% |
| from_gnash/actionscript.all | MovieClip-v6__fp21 | 99% |
| avm1 | date | 99% |
| from_gnash/actionscript.all | array-v7__fp13 | 99% |
| from_gnash/actionscript.all | array-v7__fp17 | 99% |
| from_gnash/actionscript.all | array-v8__fp13 | 99% |
| from_gnash/actionscript.all | array-v8__fp17 | 99% |
| from_gnash/actionscript.all | array-v6__fp13 | 99% |
| from_gnash/actionscript.all | array-v6__fp17 | 99% |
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
| avm2 | allow_networking__internal | 97% |
| from_gnash/actionscript.all | Function-v7__fp14 | 97% |
| from_gnash/actionscript.all | Function-v7__fp9 | 97% |
| from_gnash/actionscript.all | Function-v8__fp14 | 97% |
| from_gnash/actionscript.all | Function-v8__fp9 | 97% |
| from_gnash/actionscript.all | Function-v6__fp14 | 97% |
| from_gnash/actionscript.all | Function-v6__fp9 | 97% |
| avm2 | allow_networking | 97% |
| from_gnash/actionscript.all | XML-v5__fp9 | 97% |
| regression | avm1_hittest_hairline | 96% |
| from_gnash/actionscript.all | getvariable-v6__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v7__fp9 | 95% |
| from_gnash/actionscript.all | getvariable-v8__fp9 | 95% |
| avm2 | bitmapdata_palettemap_coercion | 95% |
| from_gnash/actionscript.all | getvariable-v5__fp9 | 95% |
| from_gnash/actionscript.all | Function-v5__fp14 | 94% |
| from_gnash/actionscript.all | Function-v5__fp9 | 94% |
| avm1 | netconnection_deserialize_amf0/array_constructor_unavailable | 91% |
| avm2 | shared_object | 90% |
| avm1 | localconnection_deserialize_amf0_date_constructor_throwing_callback | 88% |
| from_gnash/misc-swfc.all | action_execution_order_test12__fp9 | 86% |
| avm1 | unload_movie_removed_clip_targets | 86% |
| avm1 | button_nested | 84% |
| from_gnash/misc-ming.all | loading/LoadBitmapTest__fp9 | 82% |
| avm2 | allow_networking__none | 82% |

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 0 | 4 | 0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m14s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 14.9s — slowest: `g711_event_alaw` (21.9s)

### avm1

- **Pass:** 790/829 (95.3%)
- **Ignored:** 9 tests
- **Duration:** 52m49s across 30 shards
- **Lines:** 123,776/127,678 matching (96.9%)
- **Avg test duration:** 3.7s — slowest: `netstream_play_flv_screen` (31.2s)

### avm2

- **Pass:** 1312/1337 (98.1%)
- **Ignored:** 30 tests
- **Duration:** 3h23m39s across 30 shards
- **Lines:** 161,914/163,139 matching (99.2%)
- **Avg test duration:** 8.9s — slowest: `away3d_advanced_shallow_water_demo` (93.0s)

### fonts

- **Pass:** 8/11 (72.7%)
- **Duration:** 3m06s across 30 shards
- **Lines:** 930/1,188 matching (78.3%)
- **Avg test duration:** 16.9s — slowest: `device_font_glyph_fallback` (34.4s)

### from_avmplus

- **Pass:** 1567/1572 (99.7%)
- **Ignored:** 2 tests
- **Duration:** 3h00m35s across 30 shards
- **Lines:** 85,944/85,970 matching (99.97%)
- **Avg test duration:** 6.8s — slowest: `ecma3/Statements/eregress_74474_002` (59.7s)

### from_gnash/actionscript.all

- **Pass:** 198/352 (56.2%)
- **Ignored:** 19 tests
- **Duration:** 24m05s across 30 shards
- **Lines:** 78,152/82,021 matching (95.3%)
- **Avg test duration:** 4.0s — slowest: `MovieClip-v8` (58.8s)

### from_gnash/misc-ming.all

- **Pass:** 79/119 (66.4%)
- **Ignored:** 1 tests
- **Duration:** 30m06s across 30 shards
- **Lines:** 4,758/5,910 matching (80.5%)
- **Avg test duration:** 15.1s — slowest: `matrix_test` (94.9s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 2m02s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 13.5s — slowest: `TextFieldTest` (26.7s)

### from_gnash/misc-swfc.all

- **Pass:** 17/22 (77.3%)
- **Ignored:** 2 tests
- **Duration:** 6m34s across 30 shards
- **Lines:** 575/624 matching (92.1%)
- **Avg test duration:** 17.7s — slowest: `opcode_guard_test2` (29.0s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/22 (90.9%)
- **Duration:** 7m51s across 30 shards
- **Lines:** 129/139 matching (92.8%)
- **Avg test duration:** 21.4s — slowest: `afunc_dict` (26.1s)

### from_shumway

- **Pass:** 217/223 (97.3%)
- **Ignored:** 6 tests
- **Duration:** 42m09s across 30 shards
- **Lines:** 2,368/2,409 matching (98.3%)
- **Avg test duration:** 10.6s — slowest: `acid/acid-large` (66.5s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m03s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.6s — slowest: `label` (25.0s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 45s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 15.1s — slowest: `empty_url` (22.8s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 54s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 4.4s — slowest: `avm2_loads_avm1_events` (8.8s)

### regression

- **Pass:** 348/349 (99.7%)
- **Duration:** 56m45s across 30 shards
- **Lines:** 3,916/3,917 matching (99.97%)
- **Avg test duration:** 9.7s — slowest: `avm2_parent_child_symbolclass_domain` (32.8s)

### stage3d

- **Pass:** 9/9 (100%)
- **Duration:** 1m47s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 11.9s — slowest: `agal_dp3_attribute_formats` (37.1s)

### swf

- **Pass:** 9/9 (100%)
- **Duration:** 1m25s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 9.4s — slowest: `define_shape_style_count/swf2` (22.2s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m56s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 19.6s — slowest: `auto_size/height` (34.6s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 3m19s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 9.4s — slowest: `frame_script_cleanup_replace_then_goto` (31.2s)

### visual

- **Pass:** 151/155 (97.4%)
- **Duration:** 34m02s across 30 shards
- **Lines:** 336/415 matching (81.0%)
- **Avg test duration:** 13.1s — slowest: `definefont4` (110.3s)
