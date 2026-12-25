# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 00:32 UTC

**Git SHA**: `ac363c83e4`

**Run Duration**: 119m 16s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 882 |
| Passing | **876** (99.3%) |
| Ruffle-matched | 3 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **879** (99.7%) |
| Failing | 3 |
| Total expected lines | 139752 |
| Matching lines | 135911 (97.3%) |
| Mismatched lines | 3841 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 3 | 100.0% |

## Passing Tests

**876 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `access_unnamed_shape` | 1 | 35.4s |  |
| 2 | `action_to_integer` | 28 | 2.1s |  |
| 3 | `add` | 28 | 2.2s |  |
| 4 | `add2` | 354 | 2.4s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/add2.md) |
| 5 | `add_property` | 15 | 2.2s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 6 | `add_swf4` | 28 | 1.4s |  |
| 7 | `add_swf5` | 28 | 1.4s |  |
| 8 | `allow_networking` | 136 | 25.2s |  |
| 9 | `allow_networking__internal` | 126 | 22.6s |  |
| 10 | `allow_networking__none` | 81 | 23.1s |  |
| 11 | `allow_networking_import_assets` | 4 | 2.3s |  |
| 12 | `allow_networking_import_assets2` | 4 | 2.1s |  |
| 13 | `allow_networking_import_assets2__internal` | 4 | 2.0s |  |
| 14 | `allow_networking_import_assets2__none` | 0 | 2.0s |  |
| 15 | `allow_networking_import_assets__internal` | 4 | 2.0s |  |
| 16 | `allow_networking_import_assets__none` | 0 | 2.0s |  |
| 17 | `amf0_array_matrix` | 50 | 2.3s |  |
| 18 | `amf0_serde_suite` | 144 | 2.6s |  |
| 19 | `amf0_utf8_probe` | 14 | 2.3s |  |
| 20 | `amf_array_indices` | 32 | 2.3s |  |
| 21 | `amf_array_serialization` | 10 | 2.3s |  |
| 22 | `amf_serialize_typed_objects` | 6 | 2.5s |  |
| 23 | `amf_sharedobject_strict_array_serialization` | 3 | 2.2s |  |
| 24 | `amf_strict_array_serialization` | 7 | 2.2s |  |
| 25 | `amf_swf6_case_insensitive_typed_objects` | 6 | 2.2s |  |
| 26 | `amf_swf6_serialize_typed_objects` | 6 | 2.2s |  |
| 27 | `amf_swf8_case_sensitive_typed_objects` | 6 | 2.2s |  |
| 28 | `arguments` | 127 | 2.2s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 29 | `array_call_method` | 9 | 2.2s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 30 | `array_concat` | 98 | 2.2s |  |
| 31 | `array_constructor` | 53 | 38.6s |  |
| 32 | `array_enumerate` | 4 | 3.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 33 | `array_length` | 42 | 3.3s |  |
| 34 | `array_properties` | 36 | 3.2s |  |
| 35 | `array_prototyping` | 12 | 3.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 36 | `array_reverse` | 226 | 3.3s |  |
| 37 | `array_shift` | 216 | 3.3s |  |
| 38 | `array_slice` | 34 | 3.3s |  |
| 39 | `array_sort` | 161 | 4.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 40 | `array_sort_random` | 443 | 3.3s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 41 | `array_splice` | 207 | 3.4s |  |
| 42 | `array_trivial` | 209 | 3.4s |  |
| 43 | `array_truncation_non_canonical_keys` | 37 | 3.3s |  |
| 44 | `array_unshift` | 146 | 3.2s |  |
| 45 | `as1_constructor_v6` | 35 | 3.2s |  |
| 46 | `as1_constructor_v7` | 35 | 3.1s |  |
| 47 | `as2_oop` | 13 | 3.5s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 48 | `as2_super_and_this_v6` | 97 | 3.5s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 49 | `as2_super_and_this_v8` | 85 | 3.2s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 50 | `as2_super_via_manual_prototype` | 40 | 3.5s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 51 | `as_broadcaster` | 312 | 4.1s | [3](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASBROADCASTER_PLAN.md) |
| 52 | `as_set_prop_flags` | 79 | 3.3s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 53 | `as_set_prop_flags_version` | 31 | 3.2s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 54 | `as_set_prop_flags_version_swf5` | 1 | 3.2s |  |
| 55 | `as_set_prop_flags_version_swf6` | 1 | 3.2s |  |
| 56 | `as_set_prop_flags_version_swf7` | 1 | 2.1s |  |
| 57 | `as_set_prop_flags_version_swf8` | 1 | 3.1s |  |
| 58 | `as_set_prop_flags_version_swf9` | 1 | 2.1s |  |
| 59 | `as_setup_error` | 52 | 3.3s |  |
| 60 | `as_transformed_flag` | 20 | 32.3s |  |
| 61 | `asfunction` | 11 | 35.0s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) |
| 62 | `asnative` | 34 | 2.3s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) |
| 63 | `asnative_instrument` | 173 | 2.4s |  |
| 64 | `asnative_sweep` | 74 | 2.6s |  |
| 65 | `asnew` | 34 | 21.8s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) |
| 66 | `assetnative` | 81 | 2.5s |  |
| 67 | `assetnative_ids` | 10 | 2.4s |  |
| 68 | `assetnativeaccessor` | 81 | 2.4s | [5](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) |
| 69 | `assetnativeaccessor_ids` | 21 | 2.4s | [5](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) |
| 70 | `attach_movie` | 59 | 3.7s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 71 | `attach_movie_export_not_yet_run` | 2 | 21.1s |  |
| 72 | `attach_movie_stop` | 3 | 21.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 73 | `bad_placeobject_clipaction` | 2 | 2.4s |  |
| 74 | `bad_swf_tag_past_eof` | 0 | 2.2s |  |
| 75 | `bitand` | 1058 | 4.6s |  |
| 76 | `bitmap_data` | 1126 | 4.3s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 77 | `bitmap_data_colortransform` | 0 | 26.8s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 78 | `bitmap_data_compare` | 40 | 2.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 79 | `bitmap_data_copypixels` | 17 | 21.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 80 | `bitmap_data_draw_cliprect` | 13 | 21.0s |  |
| 81 | `bitmap_data_draw_return_value` | 9 | 5.0s |  |
| 82 | `bitmap_data_draw_string_target` | 40 | 2.4s |  |
| 83 | `bitmap_data_fillrect` | 0 | 2.3s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 84 | `bitmap_data_hittest` | 132 | 2.7s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 85 | `bitmap_data_max_size_swf10` | 12 | 2.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 86 | `bitmap_data_max_size_swf9` | 10 | 2.3s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 87 | `bitmap_data_noise` | 631 | 2.6s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 88 | `bitmap_data_perlinnoise` | 0 | 22.2s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 89 | `bitmap_data_pixeldissolve` | 1075 | 3.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 90 | `bitmap_data_pixeldissolve_image` | 0 | 21.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 91 | `bitmap_data_thorough/colorTransform` | 279 | 40.8s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 92 | `bitmap_data_thorough/compare` | 69 | 3.8s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 93 | `bitmap_data_thorough/constructor` | 313 | 3.8s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 94 | `bitmap_data_thorough/copyChannel` | 2715 | 3.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 95 | `bitmap_data_thorough/copyPixels` | 1203 | 3.8s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 96 | `bitmap_data_thorough/fillRect` | 342 | 3.6s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 97 | `bitmap_data_thorough/floodFill` | 867 | 3.7s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 98 | `bitmap_data_thorough/getColorBoundsRect` | 285 | 3.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 99 | `bitmap_data_thorough/getPixel` | 141 | 3.5s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 100 | `bitmap_data_thorough/getPixel32` | 141 | 3.5s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 101 | `bitmap_data_thorough/hitTest` | 519 | 3.8s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 102 | `bitmap_data_thorough/merge` | 1203 | 3.7s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 103 | `bitmap_data_thorough/noise` | 1518 | 3.6s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 104 | `bitmap_data_thorough/paletteMap` | 951 | 3.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 105 | `bitmap_data_thorough/perlinNoise` | 8481 | 4.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 106 | `bitmap_data_thorough/pixelDissolve` | 1371 | 3.6s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 107 | `bitmap_data_thorough/scroll` | 384 | 3.7s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 108 | `bitmap_data_thorough/setPixel` | 531 | 3.5s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 109 | `bitmap_data_thorough/setPixel32` | 531 | 3.5s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 110 | `bitmap_data_thorough/threshold` | 1308 | 3.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 111 | `bitmap_data_threshold` | 176 | 3.7s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 112 | `bitmap_filters` | 548 | 7.5s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [8](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTER_CLONE_PLAN.md) [9](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_MCFILTERS_PLAN.md) [10](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_PLAN.md) [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 113 | `bitmapdata_applyfilter_colormatrix` | 0 | 36.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 114 | `bitmapdata_channels` | 19 | 3.1s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 115 | `bitmapdata_copypixels_alpha_point` | 145 | 3.5s |  |
| 116 | `bitmapdata_copypixels_alpha_point_infinity` | 8 | 3.2s |  |
| 117 | `bitmapdata_copypixels_alpha_point_properties` | 33 | 3.3s |  |
| 118 | `bitmapdata_copypixels_self` | 612 | 3.4s |  |
| 119 | `bitmapdata_custom_rectangle` | 42 | 3.2s |  |
| 120 | `bitmapdata_generatefilterrect` | 52 | 3.7s |  |
| 121 | `bitmapdata_hittest_default_threshold` | 4 | 40.0s |  |
| 122 | `bitmapdata_hittest_threshold` | 6 | 3.1s |  |
| 123 | `bitmapdata_palettemap_values` | 19 | 3.4s |  |
| 124 | `bitor` | 1058 | 6.4s |  |
| 125 | `biturshift` | 14 | 3.0s |  |
| 126 | `biturshift_swf8` | 14 | 3.3s |  |
| 127 | `bitxor` | 1058 | 6.0s |  |
| 128 | `boxed_primitives` | 24 | 31.4s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 129 | `button_children` | 8 | 5.5s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 130 | `button_goto` | 4 | 30.9s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 131 | `button_key_events` | 14 | 3.4s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 132 | `button_key_events_special` | 45 | 5.0s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 133 | `button_keypress` | 3 | 3.2s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 134 | `button_keypress_vs_press` | 25 | 3.3s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 135 | `button_keypress_vs_tab` | 20 | 3.4s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 136 | `button_keypress_vs_textinput` | 4 | 5.0s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 137 | `button_nested` | 19 | 3.2s |  |
| 138 | `button_order` | 2 | 3.1s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 139 | `button_properties_special_cases` | 22 | 32.3s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 140 | `button_prototype_lazy` | 7 | 3.2s |  |
| 141 | `button_v5` | 18 | 2.9s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 142 | `button_v6` | 18 | 2.0s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 143 | `call` | 62 | 30.9s | [16](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CALL_SEMANTICS_PLAN.md) |
| 144 | `call_method_empty_name` | 1 | 3.1s |  |
| 145 | `capabilities_resolution` | 8 | 30.5s |  |
| 146 | `catch_references_registers` | 2 | 3.1s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 147 | `click_block` | 5 | 32.7s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 148 | `clip_constructors` | 8 | 3.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 149 | `clip_event_propagation_order` | 17 | 31.2s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 150 | `clip_events` | 19 | 31.5s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 151 | `clone_sprite_edittext` | 94 | 33.1s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 152 | `clone_sprite_edittext_dynamic` | 86 | 3.7s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 153 | `clone_sprite_types` | 24 | 2.2s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 154 | `closure_scope` | 7 | 22.6s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 155 | `coerce_to_object_monkeypatch` | 129 | 22.6s | [109](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TYPE_COERCION_ADVANCED_PLAN.md) |
| 156 | `coerce_to_primitive_resolve` | 22 | 2.2s | [78](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PRIMITIVE_COERCION_ADDPROPERTY_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 157 | `color` | 57 | 28.3s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) [82](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_CXFORM_GPU_PLAN.md) [84](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_TRANSFORM_GPU_PLAN.md) |
| 158 | `color_transform` | 48 | 2.2s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 159 | `conflicting_instance_names` | 23 | 22.7s |  |
| 160 | `constructor_function` | 2 | 2.1s |  |
| 161 | `context_menu` | 128 | 2.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 162 | `context_menu_item` | 96 | 2.3s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 163 | `context_menu_swf6` | 14 | 2.1s |  |
| 164 | `create_empty_movie_clip` | 3 | 2.1s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 165 | `cross_movie_root` | 10 | 22.4s | [57](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_MULTI_SWF_PLAN.md) |
| 166 | `custom_clip_methods` | 4 | 2.2s | [25](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CUSTOM_CLIP_METHODS_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 167 | `date` | 6335 | 3.3s | [26](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DATE_PLAN.md) |
| 168 | `default_names` | 52 | 3.7s | [27](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEFAULT_NAMES_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 169 | `define_font_glyph_table_order` | 0 | 48.6s |  |
| 170 | `define_font_glyph_table_overlap` | 0 | 1.5s |  |
| 171 | `define_function2` | 8 | 2.0s |  |
| 172 | `define_function2_preload` | 13 | 2.0s |  |
| 173 | `define_function2_preload_order` | 4 | 2.1s |  |
| 174 | `define_function_case_sensitive` | 2 | 22.5s |  |
| 175 | `define_local` | 27 | 2.1s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 176 | `define_local_with_paths` | 54 | 2.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 177 | `delete` | 3 | 2.3s |  |
| 178 | `delete2` | 74 | 2.1s |  |
| 179 | `depth_replacement_audio_unloading` | 3 | 22.9s | [28](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEPTH_REPLACEMENT_AUDIO_UNLOADING_PLAN.md) |
| 180 | `depth_replacement_referencing` | 1 | 2.1s |  |
| 181 | `device_font_spacing` | 91 | 48.1s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 182 | `displacement_map_filter_disposed_map` | 5 | 35.3s |  |
| 183 | `displacementmapfilter_components` | 50 | 3.3s |  |
| 184 | `displacementmapfilter_mappoint_throw_error` | 13 | 3.3s | [30](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DISPLACEMENTMAPFILTER_PLAN.md) [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 185 | `display_object_properties` | 2 | 3.4s | [82](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_CXFORM_GPU_PLAN.md) [84](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_TRANSFORM_GPU_PLAN.md) |
| 186 | `divide_swf4` | 107 | 3.2s |  |
| 187 | `do_init_action` | 3 | 30.2s |  |
| 188 | `do_init_action_child` | 12 | 3.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 189 | `drag_drop` | 10 | 3.4s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 190 | `drag_over_from_outside` | 1 | 30.0s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 191 | `drag_over_without_startdrag` | 1 | 3.3s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 192 | `duplicate_movie_clip` | 20 | 3.3s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 193 | `duplicate_movie_clip_drawing` | 2 | 3.1s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 194 | `edittext_align` | 60 | 3.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 195 | `edittext_align_trailing_spaces_swf7` | 576 | 30.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 196 | `edittext_align_trailing_spaces_swf8` | 576 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 197 | `edittext_antialiastype` | 296 | 3.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 198 | `edittext_asfunction_case_insensitive` | 1 | 3.1s |  |
| 199 | `edittext_autosize` | 71 | 3.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 200 | `edittext_autosize_setter` | 20 | 3.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 201 | `edittext_bullet` | 30 | 3.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 202 | `edittext_default_format` | 221 | 3.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 203 | `edittext_default_format_empty` | 100 | 3.4s | [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 204 | `edittext_default_format_font_style` | 335 | 3.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 205 | `edittext_drag_select` | 9 | 31.6s | [34](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_DRAG_SELECT_PLAN.md) [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 206 | `edittext_focus_selection` | 2 | 3.3s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 207 | `edittext_font_size` | 45 | 3.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 208 | `edittext_hscroll` | 27 | 3.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 209 | `edittext_html_align_swf7` | 52 | 4.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 210 | `edittext_html_align_swf8` | 52 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 211 | `edittext_html_color` | 114 | 24.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 212 | `edittext_html_condensewhite_swf7` | 311 | 4.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 213 | `edittext_html_condensewhite_swf8` | 311 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 214 | `edittext_html_duplicate_attributes` | 247 | 2.2s |  |
| 215 | `edittext_html_entity` | 4 | 2.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 216 | `edittext_html_roundtrip` | 17 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 217 | `edittext_html_swf6` | 5377 | 3.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 218 | `edittext_html_swf7` | 5377 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 219 | `edittext_html_swf8` | 5377 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 220 | `edittext_ime_focus_lost` | 7 | 18.1s | [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 221 | `edittext_input` | 1 | 18.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 222 | `edittext_input_newlines` | 9 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 223 | `edittext_leading` | 9 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 224 | `edittext_letter_spacing` | 15 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 225 | `edittext_margins` | 25 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 226 | `edittext_newline_stripping` | 64 | 10.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 227 | `edittext_newlines` | 30 | 2.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 228 | `edittext_onscroller` | 14 | 2.1s |  |
| 229 | `edittext_password` | 5 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 230 | `edittext_password_copy` | 4 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 231 | `edittext_paste_empty` | 2 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 232 | `edittext_place_caret` | 2 | 18.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 233 | `edittext_programmatic_focus` | 12 | 2.0s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 234 | `edittext_restrict` | 191 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 235 | `edittext_restrict_paste` | 5 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 236 | `edittext_scroll` | 54 | 2.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 237 | `edittext_set_text_same` | 70 | 2.2s |  |
| 238 | `edittext_set_text_same_after_edits` | 98 | 2.2s |  |
| 239 | `edittext_stylesheet` | 325 | 5.2s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [29](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEVICE_FONT_RENDERING_PLAN.md) [35](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_STYLESHEET_REMAINING_PLAN.md) [95](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STYLESHEET_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 240 | `edittext_tab_focus` | 13 | 2.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 241 | `edittext_tab_stops` | 60 | 38.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 242 | `edittext_tag_indent` | 31 | 27.1s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [29](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEVICE_FONT_RENDERING_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 243 | `edittext_text_height_leading` | 20 | 2.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 244 | `edittext_underline` | 40 | 3.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 245 | `edittext_width_height` | 103 | 3.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 246 | `empty_movieclip_can_attach_movies` | 11 | 2.7s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 247 | `enumerate` | 64 | 2.8s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 248 | `equals` | 32 | 2.7s |  |
| 249 | `equals2_swf5` | 926 | 4.2s |  |
| 250 | `equals2_swf6` | 926 | 1.7s |  |
| 251 | `equals2_swf7` | 926 | 1.7s |  |
| 252 | `equals_swf4` | 665 | 3.4s |  |
| 253 | `equals_swf4_alt` | 32 | 1.6s |  |
| 254 | `equals_swf5` | 32 | 1.6s |  |
| 255 | `error` | 58 | 2.6s |  |
| 256 | `escape` | 14 | 2.6s |  |
| 257 | `execution_order1` | 5 | 24.1s |  |
| 258 | `execution_order2` | 7 | 24.0s |  |
| 259 | `execution_order3` | 4 | 2.8s |  |
| 260 | `execution_order4` | 12 | 3.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 261 | `export_assets` | 3 | 2.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 262 | `extends_chain` | 134 | 3.2s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 263 | `extends_native_type` | 11 | 2.8s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 264 | `external_interface` | 84 | 2.9s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 265 | `external_interface_escapexml` | 26 | 2.7s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 266 | `external_interface_jsquotestring` | 21 | 2.6s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 267 | `external_interface_monkeypatch` | 139 | 2.9s |  |
| 268 | `external_interface_toas_basic` | 354 | 3.0s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 269 | `external_interface_toxml_array` | 25 | 2.7s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 270 | `external_interface_toxml_basic` | 179 | 2.8s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 271 | `external_interface_unescapexml` | 40 | 34.5s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 272 | `file_reference_browse_cancel` | 21 | 2.3s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 273 | `file_reference_download_cancel` | 7 | 2.2s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 274 | `file_reference_download_cancel_request` | 14 | 24.0s |  |
| 275 | `file_reference_download_httperror_dns_error` | 13 | 2.2s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 276 | `file_reference_download_httperror_status_code` | 23 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 277 | `file_reference_download_request` | 78 | 2.3s |  |
| 278 | `file_reference_download_success` | 34 | 2.2s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 279 | `file_reference_list_asbroadcaster` | 9 | 2.1s |  |
| 280 | `file_reference_list_browse_cancel` | 4 | 2.2s |  |
| 281 | `file_reference_list_browse_invalid_filters` | 36 | 2.3s |  |
| 282 | `file_reference_list_browse_select` | 7 | 2.1s |  |
| 283 | `file_reference_listeners_per_instance` | 20 | 2.2s |  |
| 284 | `file_reference_post_data` | 13 | 2.2s |  |
| 285 | `file_reference_upload_httperror_dns_error` | 18 | 2.2s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 286 | `file_reference_upload_httperror_status_code` | 23 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 287 | `file_reference_upload_request` | 158 | 2.2s |  |
| 288 | `file_reference_upload_success` | 23 | 2.2s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 289 | `focus_keyboard_press` | 60 | 7.0s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 290 | `focus_mouse` | 45 | 2.4s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 291 | `focus_mouse_focusable` | 8 | 23.5s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 292 | `focus_mouse_rollout` | 4 | 2.4s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 293 | `focus_remove` | 33 | 23.2s |  |
| 294 | `focus_root_movie` | 2 | 2.2s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 295 | `focus_visibility_change` | 45 | 2.2s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 296 | `focusrect_focuslost` | 4 | 28.5s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 297 | `focusrect_mouse_swf8` | 0 | 2.1s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) |
| 298 | `focusrect_mouse_swf9` | 0 | 1.2s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) |
| 299 | `focusrect_property_swf5` | 1237 | 2.7s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 300 | `focusrect_property_swf6` | 1237 | 2.2s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 301 | `focusrect_property_swf7` | 1237 | 43.5s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 302 | `focusrect_swf5` | 6 | 36.8s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 303 | `focusrect_swf6` | 42 | 29.1s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 304 | `form_loader_encoding_1` | 1 | 2.8s |  |
| 305 | `form_loader_encoding_2` | 3 | 28.9s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 306 | `form_loader_encoding_3` | 3 | 2.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 307 | `form_loader_encoding_4` | 3 | 2.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 308 | `frame_size_translated_negative` | 21 | 32.8s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) |
| 309 | `frame_size_translated_positive` | 21 | 29.1s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) |
| 310 | `function_as_function` | 35 | 2.8s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) |
| 311 | `function_base_clip` | 8 | 29.1s |  |
| 312 | `function_base_clip_readded` | 11 | 29.5s |  |
| 313 | `function_base_clip_removed` | 25 | 3.0s |  |
| 314 | `function_suppress_and_preload` | 28 | 29.2s |  |
| 315 | `funky_function_calls` | 56 | 2.9s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) |
| 316 | `get_bytes_total` | 4 | 29.4s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 317 | `getproperty` | 28 | 2.8s |  |
| 318 | `getproperty_swf4` | 28 | 1.8s |  |
| 319 | `getproperty_swf5` | 28 | 1.8s |  |
| 320 | `gettextextent` | 56 | 5.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 321 | `geturl` | 7 | 30.1s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 322 | `geturl_opcode_target_normalize` | 45 | 29.3s |  |
| 323 | `geturl_target_normalize` | 89 | 29.0s |  |
| 324 | `global_array` | 3 | 2.7s |  |
| 325 | `global_is_bare` | 7 | 2.8s |  |
| 326 | `global_proto_decls` | 4562 | 3.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 327 | `global_swf5_6_7_8_9` | 1145 | 3.7s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 328 | `global_swf6_7_8` | 15 | 37.6s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 329 | `globals_swf5` | 304 | 28.6s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 330 | `globals_swf6` | 304 | 1.9s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 331 | `globals_swf7` | 304 | 1.9s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 332 | `globals_swf8` | 304 | 2.9s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 333 | `goto_advance1` | 6 | 29.7s |  |
| 334 | `goto_advance2` | 2 | 3.1s |  |
| 335 | `goto_both_ways1` | 3 | 3.3s |  |
| 336 | `goto_both_ways2` | 3 | 28.6s |  |
| 337 | `goto_execution_order` | 2 | 28.5s |  |
| 338 | `goto_execution_order2` | 2 | 3.3s |  |
| 339 | `goto_frame` | 12 | 3.6s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 340 | `goto_frame2` | 44 | 29.7s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 341 | `goto_frame_number` | 3 | 28.5s |  |
| 342 | `goto_label` | 17 | 28.7s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 343 | `goto_methods` | 40 | 3.3s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 344 | `goto_rewind1` | 1 | 3.1s |  |
| 345 | `goto_rewind2` | 3 | 3.1s |  |
| 346 | `goto_rewind3` | 2 | 3.2s |  |
| 347 | `goto_rewind_movieclip_replace` | 7 | 28.7s |  |
| 348 | `greater_swf6` | 1175 | 5.4s |  |
| 349 | `greater_swf7` | 1175 | 2.0s |  |
| 350 | `greaterthan_swf5` | 1 | 3.1s |  |
| 351 | `greaterthan_swf8` | 1 | 3.0s |  |
| 352 | `has_own_property` | 32 | 3.1s |  |
| 353 | `hitarea_lazy_getter` | 6 | 3.2s |  |
| 354 | `hitarea_remove_owner_drag` | 10 | 3.2s |  |
| 355 | `hitarea_remove_sibling` | 4 | 3.2s |  |
| 356 | `hitarea_sweep` | 33 | 32.8s |  |
| 357 | `hittest_lockroot` | 15 | 40.2s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 358 | `hittest_morph` | 70 | 2.2s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [64](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MORPH_INTERPOLATION_PLAN.md) |
| 359 | `hittest_morph_input` | 1 | 2.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 360 | `hittest_winding_rule` | 12 | 29.8s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 361 | `html_text_img_numeric_attributes` | 3 | 3.7s |  |
| 362 | `html_text_img_parsing_swf5` | 517 | 2.3s |  |
| 363 | `html_text_img_parsing_swf6` | 517 | 2.1s |  |
| 364 | `html_text_img_parsing_swf7` | 517 | 2.4s |  |
| 365 | `html_text_img_parsing_swf8` | 517 | 2.1s |  |
| 366 | `infinite_recursion_function` | 4 | 2.2s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 367 | `infinite_recursion_function_in_setter` | 131 | 2.2s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 368 | `infinite_recursion_virtual_property` | 67 | 2.2s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 369 | `init_array_invalid` | 4 | 29.2s |  |
| 370 | `init_object_invalid` | 4 | 1.8s |  |
| 371 | `init_object_order` | 15 | 2.2s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 372 | `input_dead_keys_windows` | 15 | 2.3s | [53](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INPUT_DEAD_KEYS_PLAN.md) |
| 373 | `instanceof_coercions` | 88 | 2.3s | [109](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TYPE_COERCION_ADVANCED_PLAN.md) |
| 374 | `interface_implements_op` | 47 | 2.3s | [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 375 | `is_finite` | 49 | 2.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 376 | `is_finite_swf6` | 49 | 1.9s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 377 | `is_prototype_of` | 89 | 2.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 378 | `issue_1086` | 1 | 2.2s |  |
| 379 | `issue_1104` | 2 | 28.3s | [36](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENTERFRAME_DISPATCH_PLAN.md) |
| 380 | `issue_1671` | 0 | 28.0s |  |
| 381 | `issue_1906` | 4 | 2.2s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 382 | `issue_2030` | 4 | 4.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 383 | `issue_2084` | 16 | 27.9s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 384 | `issue_2166` | 9 | 2.1s |  |
| 385 | `issue_2870` | 3 | 28.1s | [57](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_MULTI_SWF_PLAN.md) |
| 386 | `issue_3169` | 2 | 33.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 387 | `issue_3446` | 1 | 4.3s |  |
| 388 | `issue_3522` | 2 | 27.0s |  |
| 389 | `issue_4377` | 2 | 2.6s |  |
| 390 | `issue_710` | 4 | 2.6s |  |
| 391 | `issue_768` | 3 | 2.6s | [55](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/issue_768.md) |
| 392 | `issue_9327` | 2 | 24.2s |  |
| 393 | `issue_9885` | 2 | 2.8s |  |
| 394 | `jump_to_header` | 2 | 24.2s |  |
| 395 | `jump_to_unknown_tag` | 2 | 2.6s |  |
| 396 | `key_isToggled` | 9 | 2.6s |  |
| 397 | `lazy_prototype_primitive` | 43 | 2.8s |  |
| 398 | `lazy_prototype_shared` | 8 | 2.8s |  |
| 399 | `lessthan` | 41 | 2.7s |  |
| 400 | `lessthan2_swf5` | 1226 | 4.7s |  |
| 401 | `lessthan2_swf6` | 1226 | 1.7s |  |
| 402 | `lessthan2_swf7` | 1226 | 1.7s |  |
| 403 | `lessthan_swf4` | 902 | 3.7s |  |
| 404 | `lessthan_swf4_alt` | 41 | 1.7s |  |
| 405 | `lessthan_swf5` | 41 | 1.6s |  |
| 406 | `load_cancel_via_removemovieclip` | 4 | 2.7s |  |
| 407 | `load_cancel_via_unloadclip` | 3 | 2.7s |  |
| 408 | `load_cancel_via_unloadmovie` | 5 | 2.5s |  |
| 409 | `load_vars` | 35 | 2.7s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 410 | `load_vars_allow_networking` | 48 | 24.6s |  |
| 411 | `load_vars_allow_networking__internal` | 43 | 23.5s |  |
| 412 | `load_vars_allow_networking__none` | 35 | 23.6s |  |
| 413 | `loadmovie` | 2 | 2.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 414 | `loadmovie_fail` | 2 | 2.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 415 | `loadmovie_flashvars` | 4 | 35.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 416 | `loadmovie_method` | 2 | 2.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 417 | `loadmovie_registerclass` | 30 | 4.0s | [24](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CROSS_MOVIE_EXPORT_ISOLATION_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 418 | `loadmovie_replace_root` | 6 | 2.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 419 | `loadmovie_var_persistence` | 8 | 2.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) |
| 420 | `loadmovienum` | 3 | 2.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 421 | `loadmovienum_cross_version_prototype` | 9 | 23.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) |
| 422 | `loadvariables` | 2 | 23.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 423 | `loadvariables2` | 8 | 22.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 424 | `loadvariables_method` | 7 | 23.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 425 | `loadvariablesnum` | 2 | 2.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 426 | `loadvars_tostring` | 5 | 2.2s |  |
| 427 | `local_connection_hidden_date_constructor` | 1 | 2.2s |  |
| 428 | `local_to_global` | 49 | 2.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 429 | `localconnection` | 579 | 3.2s | [61](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/LOCALCONNECTION_PLAN.md) [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 430 | `localconnection_array_constructor_failure` | 10 | 2.2s |  |
| 431 | `localconnection_array_constructor_null` | 7 | 2.2s |  |
| 432 | `localconnection_array_constructor_throws` | 8 | 2.2s |  |
| 433 | `localconnection_deserialize_amf0_constructor_probe` | 57 | 2.5s |  |
| 434 | `localconnection_deserialize_amf0_date_argument_order` | 30 | 2.3s |  |
| 435 | `localconnection_deserialize_amf0_date_constructor_throwing_callback` | 8 | 2.2s |  |
| 436 | `localconnection_deserialize_amf0_date_constructor_throws` | 12 | 2.3s |  |
| 437 | `localconnection_deserialize_amf0_date_mutating_global_getter` | 10 | 2.2s |  |
| 438 | `localconnection_deserialize_amf0_date_native_constructor` | 7 | 2.2s |  |
| 439 | `localconnection_deserialize_date_invalid_binding` | 14 | 2.2s |  |
| 440 | `localconnection_properties` | 8 | 2.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 441 | `localconnection_reference_identity` | 5 | 2.2s |  |
| 442 | `localconnection_serialize_deep_prototype_error` | 6 | 2.2s |  |
| 443 | `localconnection_serialize_function_array_elements` | 20 | 2.2s |  |
| 444 | `localconnection_serialize_inherited_array_indices` | 12 | 32.0s |  |
| 445 | `localconnection_serialize_inherited_throwing_getter` | 5 | 2.1s |  |
| 446 | `localconnection_serialize_sparse_array_getters` | 26 | 2.1s |  |
| 447 | `localconnection_serialize_strict_array_xml_stringification_error` | 26 | 2.2s |  |
| 448 | `localconnection_serialize_top_level_array_references` | 10 | 2.1s |  |
| 449 | `localconnection_serialize_undefined_array_elements` | 24 | 2.1s |  |
| 450 | `localconnection_serialize_xml_node` | 6 | 2.1s |  |
| 451 | `localconnection_serialize_xml_node_array` | 13 | 2.1s |  |
| 452 | `localconnection_shared_reference_table` | 15 | 2.1s |  |
| 453 | `localconnection_sibling_reference_state` | 6 | 2.1s |  |
| 454 | `localconnection_top_level` | 7 | 23.1s |  |
| 455 | `localconnection_xml` | 14 | 2.1s |  |
| 456 | `localconnection_xml_reference_receive_cache` | 3 | 2.1s |  |
| 457 | `localconnection_xml_reference_slot_behavior` | 43 | 2.2s |  |
| 458 | `localconnection_xml_unavailable` | 23 | 2.2s |  |
| 459 | `lock_root` | 1 | 2.1s |  |
| 460 | `logical_ops_swf4` | 90 | 2.1s |  |
| 461 | `logical_ops_swf8` | 108 | 2.1s |  |
| 462 | `looping` | 6 | 22.7s |  |
| 463 | `looping_child_swf32` | 141 | 24.0s |  |
| 464 | `looping_child_swf5` | 141 | 2.6s |  |
| 465 | `looping_child_swf9` | 141 | 1.5s |  |
| 466 | `looping_real_1_declared_1` | 1 | 2.1s |  |
| 467 | `looping_real_1_declared_2` | 1 | 1.4s |  |
| 468 | `looping_real_2_declared_1` | 5 | 2.1s |  |
| 469 | `looping_real_2_declared_2` | 5 | 1.4s |  |
| 470 | `malformed_actions/constant_pool_overlong` | 2 | 2.1s |  |
| 471 | `malformed_actions/constant_pool_overspill` | 11 | 2.0s |  |
| 472 | `malformed_actions/push_overspill` | 4 | 2.1s |  |
| 473 | `mask_reapply` | 0 | 44.1s | [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 474 | `mask_with_drawing` | 0 | 28.6s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 475 | `math_min_max` | 101 | 32.1s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 476 | `math_swf6` | 530 | 28.5s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 477 | `math_swf7` | 530 | 1.8s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 478 | `math_swf8` | 530 | 1.8s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 479 | `matrix` | 810 | 4.2s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 480 | `mcl_as_broadcaster` | 12 | 2.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 481 | `mcl_events_swf_version` | 232 | 3.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 482 | `mcl_getprogress` | 30 | 28.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 483 | `mcl_loadclip` | 189 | 28.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 484 | `mcl_loadclip_properties` | 6 | 2.9s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 485 | `mcl_loadclip_replace_root` | 1 | 2.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 486 | `mcl_mislabeled_target` | 7 | 4.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 487 | `mcl_replace_root_swf7_to_swf5` | 57 | 2.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 488 | `mcl_replace_root_swf7_to_swf6` | 57 | 1.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 489 | `mcl_target_gif87a` | 7 | 35.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 490 | `mcl_target_gif89a` | 7 | 1.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 491 | `mcl_target_jpg` | 7 | 1.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 492 | `mcl_target_png` | 7 | 2.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 493 | `mcl_unloadclip` | 6 | 2.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 494 | `mouse_events` | 8 | 29.3s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 495 | `mouse_events_visible_enabled` | 12 | 28.3s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 496 | `mouse_hover_events_while_dragging` | 1 | 2.8s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 497 | `mouse_listeners` | 67 | 2.7s |  |
| 498 | `mouse_pos` | 665 | 30.7s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 499 | `mouse_pos_with_scale_factor` | 260 | 27.3s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 500 | `mouse_wheel_enabled` | 2 | 2.6s |  |
| 501 | `movieclip_begin_gradient_fill` | 0 | 28.5s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) |
| 502 | `movieclip_blend_mode_property` | 35 | 43.8s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 503 | `movieclip_create_text_field` | 90 | 36.4s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 504 | `movieclip_default_state` | 69 | 3.4s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 505 | `movieclip_depth_methods` | 98 | 29.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 506 | `movieclip_focusenabled` | 99 | 3.2s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 507 | `movieclip_get_instance_at_depth` | 28 | 4.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 508 | `movieclip_getbounds` | 191 | 3.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 509 | `movieclip_gettextsnapshot` | 112 | 3.3s | [48](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GETTEXTSNAPSHOT_CONSTRUCTOR_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 510 | `movieclip_hittest` | 92 | 3.2s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 511 | `movieclip_in_removed_button` | 4 | 28.9s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 512 | `movieclip_init_object` | 5 | 3.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 513 | `movieclip_invalid_get_bounds_1` | 75 | 4.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 514 | `movieclip_invalid_get_bounds_2` | 75 | 3.5s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 515 | `movieclip_invalid_get_bounds_3` | 13 | 3.7s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 516 | `movieclip_invalid_get_bounds_4` | 13 | 3.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 517 | `movieclip_invalid_get_bounds_5` | 11 | 3.5s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 518 | `movieclip_invalid_get_bounds_6` | 10 | 28.6s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 519 | `movieclip_invalid_get_bounds_7` | 10 | 28.7s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 520 | `movieclip_invalid_get_bounds_8` | 11 | 3.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 521 | `movieclip_line_gradient_style` | 0 | 29.2s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) |
| 522 | `movieclip_lockroot` | 29 | 3.5s | [62](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOCKROOT_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 523 | `movieclip_methods_with_loaded_image` | 4 | 29.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 524 | `movieclip_name_from_timeline` | 13 | 3.1s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 525 | `movieclip_onconstruct` | 20 | 3.2s |  |
| 526 | `movieclip_prototype_extension` | 5 | 3.0s |  |
| 527 | `movieclip_setmask` | 14 | 30.0s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 528 | `movieclip_state_values` | 114 | 4.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 529 | `moviecliploader_flashvars` | 4 | 34.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 530 | `mutable_this` | 18 | 2.1s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 531 | `named_shapes` | 14 | 22.5s |  |
| 532 | `nan_scale` | 9 | 3.7s |  |
| 533 | `native_double_construct` | 12 | 22.6s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 534 | `native_objects_swf6` | 115 | 2.7s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 535 | `native_objects_swf7` | 115 | 1.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 536 | `native_objects_swf8` | 115 | 1.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 537 | `native_subclasses` | 191 | 2.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 538 | `nested_textfields_in_buttons` | 0 | 4.9s |  |
| 539 | `netconnection_close` | 39 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [70](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETCONNECTION_PLAN.md) |
| 540 | `netconnection_deserialize_amf0/array_constructor_unavailable` | 22 | 23.3s |  |
| 541 | `netconnection_deserialize_amf0/constructor_probe` | 63 | 2.4s |  |
| 542 | `netconnection_deserialize_amf0/date_constructor_throws` | 49 | 2.3s |  |
| 543 | `netconnection_deserialize_amf0/date_xml_edge_cases` | 62 | 2.2s |  |
| 544 | `netconnection_deserialize_amf0/ecma_array_length` | 10 | 2.1s |  |
| 545 | `netconnection_deserialize_amf0/malformed_xml` | 14 | 2.1s |  |
| 546 | `netconnection_deserialize_amf0/unsupported_value` | 8 | 2.1s |  |
| 547 | `netconnection_deserialize_strict_array_undefined` | 17 | 2.1s |  |
| 548 | `netconnection_send_remote` | 50 | 2.3s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [70](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETCONNECTION_PLAN.md) |
| 549 | `netconnection_serialize_argument_order` | 14 | 2.1s |  |
| 550 | `netconnection_serialize_arrays` | 6 | 2.1s |  |
| 551 | `netconnection_serialize_strict_array_xml_stringification_error` | 12 | 2.1s |  |
| 552 | `netconnection_serialize_top_level_primitives` | 6 | 2.1s |  |
| 553 | `netconnection_serialize_xml_node` | 8 | 2.1s |  |
| 554 | `netstream_play_flv` | 21 | 27.9s | [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [71](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_IMAGE_PLAN.md) |
| 555 | `netstream_play_flv_screen` | 0 | 34.3s | [20](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md) [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [72](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_SCREEN_RENDERING_PLAN.md) |
| 556 | `netstream_prototype_lazy` | 9 | 2.2s |  |
| 557 | `netstream_seek_flv` | 25 | 24.6s | [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 558 | `new_class_prototype_getter` | 6 | 32.4s |  |
| 559 | `new_method_wrap` | 4 | 22.6s |  |
| 560 | `new_object_enumerate` | 7 | 2.1s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 561 | `new_object_wrap` | 4 | 2.1s |  |
| 562 | `o` | 3 | 2.1s |  |
| 563 | `object_constructor` | 33 | 2.1s |  |
| 564 | `object_function` | 32 | 2.1s |  |
| 565 | `object_properties` | 31 | 2.2s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 566 | `object_prototypes` | 74 | 2.1s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 567 | `object_resolve` | 38 | 22.6s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 568 | `object_string_coerce_swf5` | 62 | 2.1s | [73](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/object_string_coerce.md) |
| 569 | `object_string_coerce_swf6` | 68 | 2.1s | [73](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/object_string_coerce.md) |
| 570 | `on_construct` | 25 | 2.2s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [20](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 571 | `parse_float` | 74 | 2.1s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 572 | `parse_int` | 64 | 22.7s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 573 | `path_string` | 301 | 3.8s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 574 | `place_and_lookup` | 30 | 2.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 575 | `placeobject_all_event_flags` | 10 | 23.1s |  |
| 576 | `placeobject_occupied_depth` | 6 | 23.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 577 | `point` | 329 | 2.9s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 578 | `primitive_instanceof` | 37 | 2.2s |  |
| 579 | `primitive_type_globals` | 557 | 2.3s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 580 | `print_job_prototype_lazy` | 6 | 2.3s |  |
| 581 | `printjob_props_swf5` | 45 | 2.1s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 582 | `printjob_props_swf6` | 45 | 2.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 583 | `printjob_props_swf7` | 45 | 1.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 584 | `property_invalid_base_clip` | 35 | 2.2s |  |
| 585 | `prototype_delete` | 12 | 2.2s |  |
| 586 | `prototype_enumerate` | 5 | 2.1s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 587 | `prototype_properties` | 17 | 33.8s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 588 | `rectangle` | 629 | 3.4s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 589 | `recursive_prototypes` | 0 | 2.1s |  |
| 590 | `register_and_init_order` | 231 | 24.8s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 591 | `register_class` | 66 | 2.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 592 | `register_class_return_value` | 16 | 22.8s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 593 | `register_class_swf6` | 37 | 2.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 594 | `register_class_with_sound` | 11 | 2.3s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [87](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_CLASS_PLAN.md) |
| 595 | `register_globals_across_frames` | 15 | 2.1s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 596 | `register_underflow` | 26 | 2.1s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 597 | `remove_different_level` | 3 | 2.2s |  |
| 598 | `remove_movie_clip` | 29 | 2.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 599 | `removed_base_clip_tell_target` | 1 | 22.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 600 | `removed_clip_function_scope` | 12 | 22.6s |  |
| 601 | `removed_clip_halts_script` | 15 | 22.9s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [85](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SCRIPT_HALTING_PLAN.md) |
| 602 | `removed_target_clip_scope` | 35 | 2.3s | [16](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CALL_SEMANTICS_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 603 | `resolve_different_root` | 2 | 2.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 604 | `rewind_depth` | 30 | 22.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 605 | `root_button_mode` | 10 | 22.3s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 606 | `root_global_parent` | 6 | 2.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 607 | `root_onload` | 1 | 2.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 608 | `root_onload_loaded_level` | 4 | 2.2s |  |
| 609 | `rotation_table` | 36 | 2.4s |  |
| 610 | `sandbox_type_local_file` | 1 | 22.1s |  |
| 611 | `sandbox_type_local_network` | 1 | 2.0s |  |
| 612 | `sandbox_type_remote` | 3 | 2.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 613 | `selection` | 454 | 5.0s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) |
| 614 | `selection_asbroadcaster` | 9 | 2.1s |  |
| 615 | `selection_handlers` | 27 | 2.2s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) |
| 616 | `set_interval` | 27 | 41.6s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 617 | `set_property_values/swf4` | 1571 | 17.3s |  |
| 618 | `set_property_values/swf5` | 1743 | 1.9s |  |
| 619 | `set_property_values/swf6` | 1743 | 1.9s |  |
| 620 | `set_property_values/swf7` | 1743 | 1.9s |  |
| 621 | `set_target_2_swf5` | 13 | 3.0s |  |
| 622 | `set_target_2_swf6` | 13 | 2.9s |  |
| 623 | `set_target_2_swf7` | 13 | 1.8s |  |
| 624 | `set_variable_scope` | 58 | 4.8s |  |
| 625 | `shared_object` | 4 | 3.0s |  |
| 626 | `shared_object__reload` | 20 | 1.6s |  |
| 627 | `shared_object_deserialize_amf0_date_constructor_fallbacks` | 4 | 2.9s |  |
| 628 | `shared_object_deserialize_amf0_date_constructor_fallbacks__reload` | 23 | 1.6s |  |
| 629 | `shared_object_deserialize_amf0_date_lookup_without_date` | 5 | 2.8s |  |
| 630 | `shared_object_deserialize_amf0_date_lookup_without_date__reload` | 5 | 1.5s |  |
| 631 | `shared_object_deserialize_amf0_date_reference_limit` | 4 | 3.9s |  |
| 632 | `shared_object_deserialize_amf0_hidden_date_binding` | 5 | 2.9s |  |
| 633 | `shared_object_deserialize_amf0_native_date_constructor_declines` | 1 | 2.8s |  |
| 634 | `shared_object_deserialize_amf0_native_date_constructor_declines__reload` | 4 | 1.6s |  |
| 635 | `shared_object_deserialize_amf0_native_date_without_constructor` | 1 | 2.8s |  |
| 636 | `shared_object_deserialize_amf0_native_date_without_constructor__reload` | 4 | 1.6s |  |
| 637 | `shared_object_deserialize_amf0_strict_array_date_detection` | 4 | 2.9s |  |
| 638 | `shared_object_deserialize_amf0_strict_array_date_detection__reload` | 12 | 1.6s |  |
| 639 | `shared_object_deserialize_amf0_strict_array_date_fallback` | 12 | 2.9s |  |
| 640 | `shared_object_localhost_network` | 2 | 3.0s |  |
| 641 | `shared_object_members_swf5` | 32 | 2.9s |  |
| 642 | `shared_object_secure` | 20 | 3.0s |  |
| 643 | `shared_object_self_ref` | 1 | 2.9s |  |
| 644 | `shared_object_self_ref__reload` | 6 | 1.6s |  |
| 645 | `shared_object_serialize_amf0_xml_array_stringification_error` | 6 | 37.5s |  |
| 646 | `shared_object_serialize_amf0_xml_attribute_throw` | 5 | 2.7s |  |
| 647 | `shared_object_serialize_amf0_xml_stringification_error` | 6 | 2.8s |  |
| 648 | `shared_object_serialize_amf0_xml_stringification_error_persists` | 5 | 2.7s |  |
| 649 | `shared_object_serialize_typed_objects` | 1 | 2.8s |  |
| 650 | `shared_object_serialize_xml_node_unsupported` | 2 | 2.8s |  |
| 651 | `shared_object_serialize_xml_node_unsupported__reload` | 5 | 1.5s |  |
| 652 | `shared_stack` | 16 | 29.0s |  |
| 653 | `single_frame` | 1 | 2.7s |  |
| 654 | `slash_syntax` | 14 | 4.8s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 655 | `sound` | 628 | 3.1s | [87](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_CLASS_PLAN.md) |
| 656 | `sound_duration_position_props` | 290 | 3.4s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [88](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_DURATION_POSITION_PLAN.md) |
| 657 | `sound_getters` | 99 | 2.8s |  |
| 658 | `sound_gettransform_props` | 4 | 2.7s |  |
| 659 | `sound_id3` | 633 | 2.9s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [89](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_ID3_PLAN.md) |
| 660 | `sound_id3_prop` | 138 | 2.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [89](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_ID3_PLAN.md) |
| 661 | `sound_load_multiple_instances` | 19 | 29.6s |  |
| 662 | `sound_load_multiple_remote` | 6 | 2.8s |  |
| 663 | `sound_load_props` | 111 | 2.9s |  |
| 664 | `sound_load_start` | 6 | 2.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [90](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_LOADING_PLAN.md) |
| 665 | `sound_load_start_remote` | 1 | 2.8s |  |
| 666 | `sound_load_stops_when_dereferenced` | 0 | 2.8s |  |
| 667 | `sound_load_streaming_stop_remote` | 3 | 2.7s |  |
| 668 | `sound_mixed_attach_load` | 13 | 29.2s |  |
| 669 | `sound_multiple_load` | 1 | 2.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [90](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_LOADING_PLAN.md) |
| 670 | `sound_nested_clips` | 10 | 2.8s |  |
| 671 | `sound_owner_reference` | 12 | 2.8s |  |
| 672 | `sound_owner_tostring_fail` | 9 | 2.8s |  |
| 673 | `sound_props_swf5` | 68 | 2.8s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 674 | `sound_props_swf6` | 68 | 42.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 675 | `sound_setters` | 43 | 3.1s | [54](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INSTANCE_NAME_VS_VARIABLE_BINDING_PLAN.md) |
| 676 | `sound_start_load` | 0 | 3.6s |  |
| 677 | `sound_start_stop` | 44 | 28.9s |  |
| 678 | `sparse_array_truncation_non_canonical_keys` | 43 | 3.4s |  |
| 679 | `stage_display_state` | 16 | 3.0s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 680 | `stage_object_children` | 83 | 31.1s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 681 | `stage_object_enumerate` | 4 | 3.1s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 682 | `stage_object_properties` | 241 | 29.8s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 683 | `stage_object_properties_get_var` | 5 | 3.0s |  |
| 684 | `stage_object_properties_swf6` | 231 | 29.8s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 685 | `stage_property_representation` | 586 | 3.1s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 686 | `stage_scale_mode` | 39 | 29.4s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 687 | `strictequals_swf6` | 902 | 4.8s |  |
| 688 | `strictly_equals` | 7 | 3.1s |  |
| 689 | `string_coercion` | 117 | 3.5s | [93](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/string_coercion.md) |
| 690 | `string_methods` | 285 | 3.7s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 691 | `string_methods_negative_args` | 240 | 29.6s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 692 | `string_methods_swfv5` | 275 | 3.9s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 693 | `string_ops_swf6` | 95 | 3.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 694 | `string_paths_basic` | 4 | 3.0s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 695 | `string_paths_eval` | 4 | 3.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 696 | `string_paths_eval2` | 7 | 29.0s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 697 | `string_paths_hidden` | 54 | 3.2s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 698 | `string_paths_keyevents` | 0 | 3.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 699 | `string_paths_other` | 36 | 3.2s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 700 | `string_paths_reference_launder` | 2 | 3.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 701 | `string_paths_timer` | 0 | 3.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 702 | `string_paths_unload` | 1 | 3.0s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 703 | `string_paths_variable_alias` | 4 | 40.7s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 704 | `string_paths_variable_scopes` | 5 | 5.6s | [36](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENTERFRAME_DISPATCH_PLAN.md) [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 705 | `string_relational_compare` | 4 | 29.5s | [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) |
| 706 | `stylesheet` | 283 | 4.1s |  |
| 707 | `stylesheet_load` | 49 | 3.4s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 708 | `stylesheet_transform` | 750 | 4.2s |  |
| 709 | `super_edge_cases` | 39 | 3.4s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 710 | `swf4_actions_bool` | 96 | 3.2s |  |
| 711 | `swf4_actions_coercion_order` | 157 | 3.2s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 712 | `swf4_bool` | 4 | 3.1s |  |
| 713 | `swf4_function_calls` | 7 | 3.1s |  |
| 714 | `swf4_vars` | 25 | 3.2s |  |
| 715 | `swf5_encoding` | 3 | 3.1s |  |
| 716 | `swf5_global_funcs` | 232 | 3.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 717 | `swf5_no_closure` | 19 | 3.2s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 718 | `swf5_to_6_cross_call` | 29 | 3.4s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 719 | `swf5_xml_event_handler_context` | 2 | 29.8s | [97](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md) [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 720 | `swf6_case_insensitive` | 42 | 3.2s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 721 | `swf6_global_funcs` | 232 | 2.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 722 | `swf6_string_as_bool` | 15 | 3.2s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 723 | `swf6_to_5_cross_call` | 29 | 3.3s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 724 | `swf7_case_sensitive` | 44 | 2.0s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 725 | `swf7_global_funcs` | 232 | 2.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 726 | `system_capabilities_player_type` | 2 | 61.7s |  |
| 727 | `system_capabilities_player_type__air` | 2 | 33.2s |  |
| 728 | `tab_ordering_automatic_basic` | 92 | 5.3s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 729 | `tab_ordering_automatic_order_grid` | 21 | 3.3s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 730 | `tab_ordering_automatic_order_same_position` | 12 | 3.2s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 731 | `tab_ordering_children` | 208 | 3.9s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 732 | `tab_ordering_custom_basic` | 71 | 25.6s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 733 | `tab_ordering_custom_duplicate_index` | 22 | 2.1s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 734 | `tab_ordering_custom_i32_vs_u32` | 12 | 2.4s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 735 | `tab_ordering_custom_m1` | 29 | 2.1s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 736 | `tab_ordering_events` | 150 | 3.4s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 737 | `tab_ordering_events_mouse` | 65 | 2.3s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 738 | `tab_ordering_movieclip_enabled_default` | 462 | 2.4s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 739 | `tab_ordering_properties` | 293 | 2.2s | [100](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PROPERTIES_PLAN.md) |
| 740 | `tab_ordering_properties_tab_index_edge_case` | 4 | 2.0s |  |
| 741 | `tab_ordering_reverse` | 51 | 2.3s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 742 | `tab_ordering_tabbable` | 47 | 3.4s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 743 | `target_clip_removed` | 5 | 18.1s | [85](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SCRIPT_HALTING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 744 | `target_clip_swf5` | 2 | 2.1s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 745 | `target_clip_swf6` | 2 | 1.9s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 746 | `target_path` | 14 | 2.1s |  |
| 747 | `target_paths/swf4` | 818 | 18.9s |  |
| 748 | `target_paths/swf5` | 854 | 1.3s |  |
| 749 | `target_paths/swf6` | 854 | 1.3s |  |
| 750 | `tell_target` | 34 | 2.2s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 751 | `tell_target_invalid` | 5 | 18.1s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 752 | `tell_target_invalid_swf6` | 4 | 1.3s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 753 | `text_blocks_clicks` | 4 | 2.1s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 754 | `text_field_movie_clip_loader_own_listeners` | 28 | 2.0s |  |
| 755 | `text_field_prototype_lazy` | 9 | 2.2s |  |
| 756 | `text_format` | 1146 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 757 | `text_format_display` | 21 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 758 | `text_format_font_max_length` | 2 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 759 | `text_format_get_text_extent_own` | 19 | 2.0s |  |
| 760 | `text_format_get_text_extent_undefined_width` | 10 | 2.0s |  |
| 761 | `text_format_prototype_lazy` | 35 | 34.5s |  |
| 762 | `text_format_rounding_swf7` | 840 | 2.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 763 | `text_format_rounding_swf8` | 840 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 764 | `textfield_asbroadcaster` | 14 | 4.2s |  |
| 765 | `textfield_background_color` | 11 | 5.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 766 | `textfield_border_color` | 11 | 2.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 767 | `textfield_cache_as_bitmap` | 1 | 4.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 768 | `textfield_get_text_format_args` | 269 | 3.1s |  |
| 769 | `textfield_maxchars` | 3 | 2.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 770 | `textfield_properties` | 44 | 2.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 771 | `textfield_props_swf5` | 175 | 3.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 772 | `textfield_props_swf6` | 210 | 2.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 773 | `textfield_props_swf7` | 210 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 774 | `textfield_props_swf8` | 210 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 775 | `textfield_set_text_format_args` | 232 | 3.1s |  |
| 776 | `textfield_set_text_format_text_change` | 37 | 3.0s |  |
| 777 | `textfield_text` | 7 | 3.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 778 | `textfield_variable` | 81 | 25.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 779 | `textsnapshot_available_text` | 20 | 3.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 780 | `textsnapshot_findtext` | 44 | 3.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 781 | `textsnapshot_gettext` | 55 | 3.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 782 | `textsnapshot_props_swf5` | 56 | 2.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 783 | `textsnapshot_props_swf6` | 56 | 2.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 784 | `textsnapshot_text_order` | 1 | 2.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 785 | `this_scoping` | 52 | 25.8s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 786 | `this_swf5` | 41 | 2.8s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 787 | `this_swf6` | 41 | 2.7s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 788 | `this_swf7` | 41 | 1.7s | [105](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/this_swf7.md) |
| 789 | `timeline_function_def` | 7 | 26.1s |  |
| 790 | `timeout` | 0 | 40.4s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 791 | `timer_run_actions` | 18 | 2.2s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 792 | `timer_tie_order` | 56 | 2.4s |  |
| 793 | `trace` | 8 | 2.0s |  |
| 794 | `transform` | 70 | 3.7s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 795 | `try_catch_finally` | 118 | 2.2s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 796 | `try_catch_stack` | 16 | 2.1s | [108](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_STACK_PLAN.md) |
| 797 | `try_finally_simple` | 16 | 2.1s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 798 | `typeof` | 22 | 2.2s |  |
| 799 | `typeof_globals` | 7 | 2.1s |  |
| 800 | `uncaught_exception` | 1 | 2.0s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 801 | `uncaught_exception_bubbled` | 1 | 2.1s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 802 | `undefined_to_string_swf6` | 4 | 2.1s |  |
| 803 | `unescape` | 43 | 2.1s |  |
| 804 | `unload` | 52 | 23.0s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 805 | `unload_clip_event` | 4 | 22.8s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 806 | `unload_movie_no_target` | 4 | 2.5s |  |
| 807 | `unload_movie_removed_clip` | 5 | 2.3s |  |
| 808 | `unload_movie_removed_clip_targets` | 14 | 2.5s |  |
| 809 | `unload_nested_child` | 5 | 22.8s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 810 | `unloadmovie` | 4 | 2.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 811 | `unloadmovie_method` | 3 | 2.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 812 | `unloadmovienum` | 13 | 2.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 813 | `use_hand_cursor` | 8 | 2.1s |  |
| 814 | `variable_args` | 5 | 2.3s |  |
| 815 | `video_prototype_lazy` | 21 | 2.4s |  |
| 816 | `video_prototype_lazy_swf6_child` | 8 | 2.3s |  |
| 817 | `video_width_height` | 19 | 28.2s |  |
| 818 | `virtual_property_recursion_double_swf6` | 11 | 2.1s |  |
| 819 | `virtual_property_recursion_double_swf7` | 523 | 34.5s |  |
| 820 | `virtual_property_recursion_scope` | 11 | 2.8s |  |
| 821 | `virtual_property_recursion_swf6` | 6 | 2.8s |  |
| 822 | `virtual_property_recursion_swf7` | 262 | 2.9s |  |
| 823 | `waitforframe` | 7 | 4.3s |  |
| 824 | `waitforframe2` | 16 | 2.7s |  |
| 825 | `watch` | 117 | 3.0s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 826 | `watch_infinite_recursion` | 1 | 2.8s |  |
| 827 | `watch_proto_recursion` | 1 | 2.8s |  |
| 828 | `watch_recursion_double_swf6` | 46 | 2.9s |  |
| 829 | `watch_recursion_double_swf7` | 3118 | 2.9s |  |
| 830 | `watch_recursion_swf6` | 18 | 2.8s |  |
| 831 | `watch_recursion_swf7` | 1042 | 2.1s |  |
| 832 | `watch_textfield` | 12 | 5.9s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 833 | `watch_virtual_property` | 60 | 3.2s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 834 | `watch_virtual_property_proto` | 2 | 25.6s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 835 | `with` | 46 | 2.8s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 836 | `with_return` | 2 | 2.7s |  |
| 837 | `with_variable_scopes` | 43 | 2.9s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 838 | `xml` | 15 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 839 | `xml_append_child` | 28 | 2.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 840 | `xml_append_child_with_parent` | 20 | 2.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 841 | `xml_attributes_read` | 4 | 2.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 842 | `xml_cdata` | 11 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 843 | `xml_child_nodes_edge_cases` | 4 | 2.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 844 | `xml_clone_expandos` | 19 | 2.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 845 | `xml_constructor_stored_ignore_white` | 6 | 2.8s |  |
| 846 | `xml_first_last_child` | 8 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 847 | `xml_getbytes` | 17 | 2.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 848 | `xml_has_child_nodes` | 3 | 26.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 849 | `xml_idmap` | 21 | 2.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 850 | `xml_ignore_comments` | 21 | 3.1s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 851 | `xml_ignore_white` | 34 | 2.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 852 | `xml_insert_before` | 20 | 2.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 853 | `xml_inspect_createmethods` | 15 | 2.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 854 | `xml_inspect_doctype` | 7 | 2.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 855 | `xml_inspect_parsexml` | 62 | 2.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 856 | `xml_inspect_xmldecl` | 7 | 2.2s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 857 | `xml_load` | 2 | 2.3s | [97](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md) [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 858 | `xml_loaded` | 78 | 2.5s |  |
| 859 | `xml_namespaces` | 203 | 2.2s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 860 | `xml_parent_and_child` | 5 | 2.2s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 861 | `xml_prototype_lazy` | 8 | 2.4s |  |
| 862 | `xml_remove_node` | 22 | 2.2s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 863 | `xml_reparenting` | 14 | 21.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 864 | `xml_siblings` | 10 | 2.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 865 | `xml_socket` | 8 | 2.4s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 866 | `xml_socket_close_in_handler` | 6 | 2.4s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 867 | `xml_socket_connect_null` | 12 | 22.3s |  |
| 868 | `xml_socket_on_data` | 7 | 2.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 869 | `xml_socket_segmented` | 29 | 1.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 870 | `xml_status_mismatched_tags` | 63 | 2.3s |  |
| 871 | `xml_stringification_error_stops_later_attribute_conversions` | 13 | 2.5s |  |
| 872 | `xml_stringify_utf16` | 4 | 2.5s |  |
| 873 | `xml_to_string` | 13 | 2.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 874 | `xml_to_string_comment` | 1 | 2.2s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 875 | `xml_unescaping` | 23 | 2.4s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 876 | `xmlnode_proto` | 1 | 2.4s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |

## Ruffle-Matched Tests

**3 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `global_instance_decls` | 678 | 808 | 3.3s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 2 | `global_proto_decls_delete` | 2876 | 4028 | 3.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 3 | `movieclip_library_state_values` | 2 | 9 | 3.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**1 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `movieclip_hittest_shapeflag` | 98.8% | 334 | 338 | 4 | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [112](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/VECTOR_PATH_HITTEST_PLAN.md) |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**3 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `movieclip_hittest_shapeflag` | 98.8% | 334/338 | 338 | 338 | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [112](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/VECTOR_PATH_HITTEST_PLAN.md) |
| 2 | `globals_monkeypatch` | 17.3% | 53/306 | 264 | 306 |  |
| 3 | `get_variable_in_scope` | 3.3% | 1/30 | 30 | 29 |  |

## Investigation Documents

| # | Document | Tests | Passing | Failing |
|---|----------|-------|---------|---------|
| 1 | [add2.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/add2.md) | 1 | 1 | 0 |
| 2 | [ARRAY_METHODS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) | 4 | 4 | 0 |
| 3 | [ASBROADCASTER_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASBROADCASTER_PLAN.md) | 1 | 1 | 0 |
| 4 | [ASNATIVE_ASNEW_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) | 2 | 2 | 0 |
| 5 | [ASSETNATIVEACCESSOR_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) | 2 | 2 | 0 |
| 6 | [BITMAP_DATA_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) | 17 | 17 | 0 |
| 7 | [BITMAP_DATA_THOROUGH_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) | 20 | 20 | 0 |
| 8 | [BITMAP_FILTER_CLONE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTER_CLONE_PLAN.md) | 1 | 1 | 0 |
| 9 | [BITMAP_FILTERS_MCFILTERS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_MCFILTERS_PLAN.md) | 1 | 1 | 0 |
| 10 | [BITMAP_FILTERS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_PLAN.md) | 1 | 1 | 0 |
| 11 | [BITMAPDATA_APPLYFILTER_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_APPLYFILTER_PLAN.md) | 0 | 0 | 0 |
| 12 | [BITMAPDATA_PERLINNOISE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_PERLINNOISE_PLAN.md) | 0 | 0 | 0 |
| 13 | [BITMAPDATA_PIXELDISSOLVE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_PIXELDISSOLVE_PLAN.md) | 0 | 0 | 0 |
| 14 | [BITMAPDATA_RENDERING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) | 6 | 6 | 0 |
| 15 | [BUTTON_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) | 14 | 14 | 0 |
| 16 | [CALL_SEMANTICS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CALL_SEMANTICS_PLAN.md) | 2 | 2 | 0 |
| 17 | [CLONE_DUPLICATE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) | 8 | 8 | 0 |
| 18 | [CLOSURE_CAPTURE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) | 4 | 4 | 0 |
| 19 | [COLOR_OBJECT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) | 5 | 5 | 0 |
| 20 | [CONSTRUCT_PARAMETER_REPLAY_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md) | 2 | 2 | 0 |
| 21 | [COPYPIXELS_ALPHA_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COPYPIXELS_ALPHA_PLAN.md) | 0 | 0 | 0 |
| 22 | [CPU_GRADIENT_RASTERIZER_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CPU_GRADIENT_RASTERIZER_PLAN.md) | 0 | 0 | 0 |
| 23 | [CREATETEXTFIELD_RENDERING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) | 5 | 5 | 0 |
| 24 | [CROSS_MOVIE_EXPORT_ISOLATION_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CROSS_MOVIE_EXPORT_ISOLATION_PLAN.md) | 1 | 1 | 0 |
| 25 | [CUSTOM_CLIP_METHODS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CUSTOM_CLIP_METHODS_PLAN.md) | 1 | 1 | 0 |
| 26 | [DATE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DATE_PLAN.md) | 1 | 1 | 0 |
| 27 | [DEFAULT_NAMES_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEFAULT_NAMES_PLAN.md) | 1 | 1 | 0 |
| 28 | [DEPTH_REPLACEMENT_AUDIO_UNLOADING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEPTH_REPLACEMENT_AUDIO_UNLOADING_PLAN.md) | 1 | 1 | 0 |
| 29 | [DEVICE_FONT_RENDERING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEVICE_FONT_RENDERING_PLAN.md) | 2 | 2 | 0 |
| 30 | [DISPLACEMENTMAPFILTER_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DISPLACEMENTMAPFILTER_PLAN.md) | 1 | 1 | 0 |
| 31 | [DRAG_DROP_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) | 4 | 4 | 0 |
| 32 | [DRAWING_API_RENDERING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) | 4 | 4 | 0 |
| 33 | [DYNAMIC_MC_DRAWING_TRANSFORM_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DYNAMIC_MC_DRAWING_TRANSFORM_PLAN.md) | 0 | 0 | 0 |
| 34 | [EDITTEXT_DRAG_SELECT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_DRAG_SELECT_PLAN.md) | 1 | 1 | 0 |
| 35 | [EDITTEXT_STYLESHEET_REMAINING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_STYLESHEET_REMAINING_PLAN.md) | 1 | 1 | 0 |
| 36 | [ENTERFRAME_DISPATCH_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENTERFRAME_DISPATCH_PLAN.md) | 2 | 2 | 0 |
| 37 | [ENUMERATION_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) | 14 | 14 | 0 |
| 38 | [EXTERNAL_INTERFACE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) | 7 | 7 | 0 |
| 39 | [FILLRECT_COLOR_CONSTANT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FILLRECT_COLOR_CONSTANT_PLAN.md) | 0 | 0 | 0 |
| 40 | [FLASH_CORRECT_REGRESSIONS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) | 3 | 3 | 0 |
| 41 | [FLV_PLAYBACK_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) | 3 | 3 | 0 |
| 42 | [FOCUS_FOCUSRECT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) | 4 | 4 | 0 |
| 43 | [FOCUS_RECT_RENDERING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) | 5 | 5 | 0 |
| 44 | [FOCUS_SYSTEM_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) | 7 | 7 | 0 |
| 45 | [FRAME_NAVIGATION_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) | 4 | 4 | 0 |
| 46 | [FUNCTION_EDGE_CASES_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) | 3 | 3 | 0 |
| 47 | [GEOMETRY_CLASSES_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) | 7 | 6 | 1 |
| 48 | [GETTEXTSNAPSHOT_CONSTRUCTOR_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GETTEXTSNAPSHOT_CONSTRUCTOR_PLAN.md) | 1 | 1 | 0 |
| 49 | [GLOBALS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) | 31 | 29 | 2 |
| 50 | [HIT_TESTING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) | 17 | 16 | 1 |
| 51 | [IGNORED_INFRASTRUCTURE_TESTS.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) | 23 | 23 | 0 |
| 52 | [infinite_recursion_function.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) | 3 | 3 | 0 |
| 53 | [INPUT_DEAD_KEYS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INPUT_DEAD_KEYS_PLAN.md) | 1 | 1 | 0 |
| 54 | [INSTANCE_NAME_VS_VARIABLE_BINDING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INSTANCE_NAME_VS_VARIABLE_BINDING_PLAN.md) | 1 | 1 | 0 |
| 55 | [issue_768.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/issue_768.md) | 1 | 1 | 0 |
| 56 | [LOADBITMAP_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADBITMAP_PLAN.md) | 0 | 0 | 0 |
| 57 | [LOADMOVIE_MULTI_SWF_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_MULTI_SWF_PLAN.md) | 2 | 2 | 0 |
| 58 | [LOADMOVIE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) | 48 | 47 | 1 |
| 59 | [LOADMOVIE_REMAINING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) | 5 | 4 | 1 |
| 60 | [LOADVARIABLES_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) | 4 | 4 | 0 |
| 61 | [LOCALCONNECTION_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/LOCALCONNECTION_PLAN.md) | 1 | 1 | 0 |
| 62 | [LOCKROOT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOCKROOT_PLAN.md) | 1 | 1 | 0 |
| 63 | [MATH_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) | 4 | 4 | 0 |
| 64 | [MORPH_INTERPOLATION_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MORPH_INTERPOLATION_PLAN.md) | 1 | 1 | 0 |
| 65 | [MOUSE_EVENTS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) | 5 | 5 | 0 |
| 66 | [MOVIECLIP_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) | 58 | 56 | 2 |
| 67 | [MOVIECLIPLOADER_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) | 16 | 16 | 0 |
| 68 | [NATIVE_INTROSPECTION_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) | 17 | 17 | 0 |
| 69 | [NATIVE_OBJECTS_UPDATED_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) | 3 | 3 | 0 |
| 70 | [NETCONNECTION_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETCONNECTION_PLAN.md) | 2 | 2 | 0 |
| 71 | [NETSTREAM_PLAY_FLV_IMAGE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_IMAGE_PLAN.md) | 1 | 1 | 0 |
| 72 | [NETSTREAM_PLAY_FLV_SCREEN_RENDERING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_SCREEN_RENDERING_PLAN.md) | 1 | 1 | 0 |
| 73 | [object_string_coerce.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/object_string_coerce.md) | 2 | 2 | 0 |
| 74 | [OBJECT_WATCH_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) | 4 | 4 | 0 |
| 75 | [OOP_SUPER_EXTENDS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) | 8 | 8 | 0 |
| 76 | [PARSING_FUNCTIONS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) | 3 | 3 | 0 |
| 77 | [PIXEL_TEXT_LAYOUT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) | 3 | 3 | 0 |
| 78 | [PRIMITIVE_COERCION_ADDPROPERTY_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PRIMITIVE_COERCION_ADDPROPERTY_PLAN.md) | 1 | 1 | 0 |
| 79 | [PROTOTYPE_OBJECT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) | 12 | 12 | 0 |
| 80 | [REGISTERCLASS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) | 15 | 15 | 0 |
| 81 | [ROOT_REPLACEMENT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) | 4 | 4 | 0 |
| 82 | [RUNTIME_CXFORM_GPU_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_CXFORM_GPU_PLAN.md) | 2 | 2 | 0 |
| 83 | [RUNTIME_SETMASK_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) | 3 | 3 | 0 |
| 84 | [RUNTIME_TRANSFORM_GPU_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_TRANSFORM_GPU_PLAN.md) | 2 | 2 | 0 |
| 85 | [SCRIPT_HALTING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SCRIPT_HALTING_PLAN.md) | 2 | 2 | 0 |
| 86 | [SELECTION_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) | 4 | 4 | 0 |
| 87 | [SOUND_CLASS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_CLASS_PLAN.md) | 2 | 2 | 0 |
| 88 | [SOUND_DURATION_POSITION_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_DURATION_POSITION_PLAN.md) | 1 | 1 | 0 |
| 89 | [SOUND_ID3_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_ID3_PLAN.md) | 2 | 2 | 0 |
| 90 | [SOUND_LOADING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_LOADING_PLAN.md) | 2 | 2 | 0 |
| 91 | [STAGE_FRAME_PROPS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) | 9 | 9 | 0 |
| 92 | [STAGE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) | 7 | 7 | 0 |
| 93 | [string_coercion.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/string_coercion.md) | 1 | 1 | 0 |
| 94 | [STRING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) | 13 | 13 | 0 |
| 95 | [STYLESHEET_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STYLESHEET_PLAN.md) | 1 | 1 | 0 |
| 96 | [SUBTESTS_HARNESS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SUBTESTS_HARNESS_PLAN.md) | 0 | 0 | 0 |
| 97 | [SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md) | 2 | 2 | 0 |
| 98 | [SWF_VERSION_SEMANTICS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) | 5 | 5 | 0 |
| 99 | [TAB_ORDERING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) | 16 | 16 | 0 |
| 100 | [TAB_ORDERING_PROPERTIES_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PROPERTIES_PLAN.md) | 1 | 1 | 0 |
| 101 | [TELLTARGET_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) | 19 | 19 | 0 |
| 102 | [TEXTFIELD_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) | 70 | 70 | 0 |
| 103 | [TEXTSNAPSHOT_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) | 4 | 4 | 0 |
| 104 | [THIS_BINDING_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) | 5 | 5 | 0 |
| 105 | [this_swf7.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/this_swf7.md) | 1 | 1 | 0 |
| 106 | [TIMER_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) | 3 | 3 | 0 |
| 107 | [TRY_CATCH_FINALLY_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) | 5 | 5 | 0 |
| 108 | [TRY_CATCH_STACK_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_STACK_PLAN.md) | 1 | 1 | 0 |
| 109 | [TYPE_COERCION_ADVANCED_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TYPE_COERCION_ADVANCED_PLAN.md) | 2 | 2 | 0 |
| 110 | [UNCOVERED_SMALL_TESTS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) | 16 | 16 | 0 |
| 111 | [UNLOAD_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) | 12 | 12 | 0 |
| 112 | [VECTOR_PATH_HITTEST_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/VECTOR_PATH_HITTEST_PLAN.md) | 1 | 0 | 1 |
| 113 | [WITH_SCOPE_GRADIENT_FILL_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_GRADIENT_FILL_PLAN.md) | 0 | 0 | 0 |
| 114 | [WITH_SCOPE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) | 5 | 5 | 0 |
| 115 | [XML_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) | 33 | 33 | 0 |
| | *(tests not in any document)* | 383 | 381 | 2 |
