# Ruffle Test Results

*See [RUFFLE_RESULTS_FILTERED.md](RUFFLE_RESULTS_FILTERED.md) for results with ignored tests excluded.*

**Commit:** `644c4861f07a`  
**Date:** 2026-11-28 23:58 UTC  
**Total duration:** 12h13m28s

## Results by Suite

Pass + ruffle_matched + Fail = Total. A `ruffle_matched` row differs from the golden only on lines where Ruffle's own output also differs, so it is **not** a Flash pass; *Effective* counts it anyway. See [GLOSSARY](../../SWFRecompDocs/GLOSSARY.md).

| Suite | Pass | ruffle_matched | Fail | Total | Rate | Effective | Report |
|-------|-----:|-----:|-----:|------:|-----:|-----:|--------|
| audio | 4 | 0 | 1 | 5 | 80.0% | 80.0% | [details](../tests/swfs/audio/_results/results.md) |
| avm1 | 777 | 6 | 12 | 795 | 97.7% | 98.5% | [details](../tests/swfs/avm1/_results/results.md) |
| avm2 | 1322 | 25 | 7 | 1354 | 97.6% | 99.5% | [details](../tests/swfs/avm2/_results/results.md) |
| fonts | 8 | 1 | 0 | 9 | 88.9% | 100% | [details](../tests/swfs/fonts/_results/results.md) |
| from_avmplus | 1567 | 5 | 2 | 1574 | 99.6% | 99.9% | [details](../tests/swfs/from_avmplus/_results/results.md) |
| from_gnash/actionscript.all | 193 | 47 | 3 | 243 | 79.4% | 98.8% | [details](../tests/swfs/from_gnash/actionscript.all/_results/results.md) |
| from_gnash/misc-ming.all | 77 | 27 | 7 | 111 | 69.4% | 93.7% | [details](../tests/swfs/from_gnash/misc-ming.all/_results/results.md) |
| from_gnash/misc-mtasc.all | 7 | 2 | 0 | 9 | 77.8% | 100% | [details](../tests/swfs/from_gnash/misc-mtasc.all/_results/results.md) |
| from_gnash/misc-swfc.all | 17 | 3 | 1 | 21 | 81.0% | 95.2% | [details](../tests/swfs/from_gnash/misc-swfc.all/_results/results.md) |
| from_gnash/misc-swfmill.all | 20 | 0 | 0 | 20 | 100% | 100% | [details](../tests/swfs/from_gnash/misc-swfmill.all/_results/results.md) |
| from_shumway | 218 | 10 | 1 | 229 | 95.2% | 99.6% | [details](../tests/swfs/from_shumway/_results/results.md) |
| from_shumway/avm1 *(inside from_shumway; not added to Total)* | 47 | 0 | 0 | 47 | 100% | 100% | [details](../tests/swfs/from_shumway/avm1/_results/results.md) |
| import_assets | 3 | 0 | 0 | 3 | 100% | 100% | [details](../tests/swfs/import_assets/_results/results.md) |
| mixed_avm | 10 | 1 | 1 | 12 | 83.3% | 91.7% | [details](../tests/swfs/mixed_avm/_results/results.md) |
| regression | 347 | 0 | 0 | 347 | 100% | 100% | [details](../tests/swfs/regression/_results/results.md) |
| stage3d | 8 | 0 | 0 | 8 | 100% | 100% | [details](../tests/swfs/stage3d/_results/results.md) |
| swf | 7 | 0 | 0 | 7 | 100% | 100% | [details](../tests/swfs/swf/_results/results.md) |
| text | 12 | 0 | 0 | 12 | 100% | 100% | [details](../tests/swfs/text/_results/results.md) |
| timeline | 19 | 1 | 1 | 21 | 90.5% | 95.2% | [details](../tests/swfs/timeline/_results/results.md) |
| visual | 149 | 2 | 0 | 151 | 98.7% | 100% | [details](../tests/swfs/visual/_results/results.md) |
| **Upstream corpus** (all but regression) | **4418** | **130** | **36** | **4584** | **96.4%** | **99.2%** | |
| **Total** (upstream + this project's own suite) | **4765** | **130** | **36** | **4931** | **96.6%** | **99.3%** | |

*Rows marked "inside" are subdirectories whose tests are already in their parent suite's row; they are listed but not added to the totals.*

## Line-Level Accuracy

| Suite | Matching | Expected | Accuracy |
|-------|--------:|---------:|---------:|
| audio | 18 | 24 | 75.0% |
| avm1 | 127,305 | 137,915 | 92.3% |
| avm2 | 163,091 | 164,521 | 99.1% |
| fonts | 363 | 377 | 96.3% |
| from_avmplus | 85,956 | 85,996 | 99.95% |
| from_gnash/actionscript.all | 31,367 | 38,791 | 80.9% |
| from_gnash/misc-ming.all | 4,403 | 5,248 | 83.9% |
| from_gnash/misc-mtasc.all | 215 | 231 | 93.1% |
| from_gnash/misc-swfc.all | 565 | 603 | 93.7% |
| from_gnash/misc-swfmill.all | 95 | 95 | 100% |
| from_shumway | 2,414 | 2,484 | 97.2% |
| from_shumway/avm1 *(nested)* | 491 | 491 | 100% |
| import_assets | 14 | 14 | 100% |
| mixed_avm | 57 | 79 | 72.2% |
| regression | 3,770 | 3,770 | 100% |
| stage3d | 216 | 216 | 100% |
| swf | 94 | 94 | 100% |
| text | 979 | 979 | 100% |
| timeline | 425 | 432 | 98.4% |
| visual | 301 | 350 | 86.0% |
| **Total** | **421,648** | **442,219** | **95.3%** |

## Failure Breakdown

| Suite | output_mismatch |
|-------|-----------------:|
| audio | 1 |
| avm1 | 12 |
| avm2 | 7 |
| fonts | - |
| from_avmplus | 2 |
| from_gnash/actionscript.all | 3 |
| from_gnash/misc-ming.all | 7 |
| from_gnash/misc-mtasc.all | - |
| from_gnash/misc-swfc.all | 1 |
| from_gnash/misc-swfmill.all | - |
| from_shumway | 1 |
| from_shumway/avm1 | - |
| import_assets | - |
| mixed_avm | 1 |
| regression | - |
| stage3d | - |
| swf | - |
| text | - |
| timeline | 1 |
| visual | - |
| **Total** | **36** |

## Near-Passing Tests (≥80% line match)

Tests with `output_mismatch` status but ≥80% of expected lines matching.

| Suite | Test | Match Rate |
|-------|------|----------:|
| avm1 | date | 99% |
| avm1 | movieclip_hittest_shapeflag | 99% |
| avm1 | bitmap_data_thorough/pixelDissolve | 99% |
| avm2 | loader_load | 98% |
| avm2 | shared_object | 90% |
| from_gnash/misc-swfc.all | matrix_accuracy_test1 | 83% |

## Changes Since Last Run

| Suite | Newly Passing | Newly Failing | Lines Improved | Lines Regressed |
|-------|-------------:|-------------:|--------------:|----------------:|
| avm2 | - | - | 8 | - |

**avm2 — newly passing:** `matrix3d_recompose_edge_cases`

*Comparing `3dfab12779f5` → `644c4861f07a`*

## Flash-Spec Results

Tests verified against Flash's actual output (`output.flash.txt`).

| Suite | Pass | Total | Rate |
|-------|-----:|------:|-----:|
| avm1 | 0 | 3 | 0% |

## Per-Suite Details

### audio

- **Pass:** 4/5 (80.0%)
- **Duration:** 1m21s across 30 shards
- **Lines:** 18/24 matching (75.0%)
- **Avg test duration:** 16.3s — slowest: `g711_event_mulaw` (26.0s)

### avm1

- **Pass:** 777/795 (97.7%)
- **Duration:** 1h14m32s across 30 shards
- **Lines:** 127,305/137,915 matching (92.3%)
- **Avg test duration:** 5.6s — slowest: `define_font_glyph_table_order` (38.5s)

### avm2

- **Pass:** 1322/1354 (97.6%)
- **Duration:** 3h50m16s across 30 shards
- **Lines:** 163,091/164,521 matching (99.1%)
- **Avg test duration:** 10.2s — slowest: `away3d_advanced_shallow_water_demo` (76.2s)

### fonts

- **Pass:** 8/9 (88.9%)
- **Duration:** 2m45s across 30 shards
- **Lines:** 363/377 matching (96.3%)
- **Avg test duration:** 18.4s — slowest: `device_font_kerning` (32.0s)

### from_avmplus

- **Pass:** 1567/1574 (99.6%)
- **Duration:** 2h59m02s across 30 shards
- **Lines:** 85,956/85,996 matching (99.95%)
- **Avg test duration:** 6.8s — slowest: `ecma3/Statements/eregress_74474_003` (59.1s)

### from_gnash/actionscript.all

- **Pass:** 193/243 (79.4%)
- **Duration:** 28m17s across 30 shards
- **Lines:** 31,367/38,791 matching (80.9%)
- **Avg test duration:** 7.0s — slowest: `MovieClip-v8` (44.8s)

### from_gnash/misc-ming.all

- **Pass:** 77/111 (69.4%)
- **Duration:** 34m40s across 30 shards
- **Lines:** 4,403/5,248 matching (83.9%)
- **Avg test duration:** 18.7s — slowest: `matrix_test` (119.0s)

### from_gnash/misc-mtasc.all

- **Pass:** 7/9 (77.8%)
- **Duration:** 1m57s across 30 shards
- **Lines:** 215/231 matching (93.1%)
- **Avg test duration:** 13.0s — slowest: `function_test` (27.2s)

### from_gnash/misc-swfc.all

- **Pass:** 17/21 (81.0%)
- **Duration:** 5m36s across 30 shards
- **Lines:** 565/603 matching (93.7%)
- **Avg test duration:** 16.0s — slowest: `edittext_test1` (27.7s)

### from_gnash/misc-swfmill.all

- **Pass:** 20/20 (100%)
- **Duration:** 6m47s across 30 shards
- **Lines:** 95/95 matching (100%)
- **Avg test duration:** 20.3s — slowest: `dict_cross` (27.0s)

### from_shumway

- **Pass:** 218/229 (95.2%)
- **Duration:** 45m50s across 30 shards
- **Lines:** 2,414/2,484 matching (97.2%)
- **Avg test duration:** 12.0s — slowest: `esc` (79.3s)

### from_shumway/avm1

- **Pass:** 47/47 (100%)
- **Duration:** 2m14s across 30 shards
- **Lines:** 491/491 matching (100%)
- **Avg test duration:** 2.8s — slowest: `text-bind` (24.8s)

### import_assets

- **Pass:** 3/3 (100%)
- **Duration:** 47s across 30 shards
- **Lines:** 14/14 matching (100%)
- **Avg test duration:** 15.6s — slowest: `avm1_non_swf_import` (25.6s)

### mixed_avm

- **Pass:** 10/12 (83.3%)
- **Duration:** 1m21s across 30 shards
- **Lines:** 57/79 matching (72.2%)
- **Avg test duration:** 6.8s — slowest: `avm1_sprite_sc_ignored` (26.3s)

### regression

- **Pass:** 347/347 (100%)
- **Duration:** 1h11m07s across 30 shards
- **Lines:** 3,770/3,770 matching (100%)
- **Avg test duration:** 12.3s — slowest: `avm2_parent_child_symbolclass_domain` (47.0s)

### stage3d

- **Pass:** 8/8 (100%)
- **Duration:** 1m26s across 30 shards
- **Lines:** 216/216 matching (100%)
- **Avg test duration:** 10.8s — slowest: `draw_to_bitmap_data_unconfigured` (25.4s)

### swf

- **Pass:** 7/7 (100%)
- **Duration:** 1m36s across 30 shards
- **Lines:** 94/94 matching (100%)
- **Avg test duration:** 13.8s — slowest: `swf_length_too_long` (26.3s)

### text

- **Pass:** 12/12 (100%)
- **Duration:** 3m26s across 30 shards
- **Lines:** 979/979 matching (100%)
- **Avg test duration:** 17.2s — slowest: `text_caret_placement_scroll` (33.4s)

### timeline

- **Pass:** 19/21 (90.5%)
- **Duration:** 6m49s across 30 shards
- **Lines:** 425/432 matching (98.4%)
- **Avg test duration:** 19.5s — slowest: `frame_script_cleanup` (34.1s)

### visual

- **Pass:** 149/151 (98.7%)
- **Duration:** 33m30s across 30 shards
- **Lines:** 301/350 matching (86.0%)
- **Avg test duration:** 13.3s — slowest: `definefont4` (114.2s)
