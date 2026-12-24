# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 01:56 UTC

**Git SHA**: `0d4c9e000d`

**Run Duration**: 99m 31s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 882 |
| Passing | **855** (96.9%) |
| Ruffle-matched | 8 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **863** (97.8%) |
| Failing | 19 |
| Total expected lines | 139752 |
| Matching lines | 129442 (92.6%) |
| Mismatched lines | 10310 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 19 | 100.0% |

## Passing Tests

**855 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `access_unnamed_shape` | 1 | 45.2s |  |
| 2 | `action_to_integer` | 28 | 2.2s |  |
| 3 | `add` | 28 | 2.1s |  |
| 4 | `add2` | 354 | 2.4s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/add2.md) |
| 5 | `add_property` | 15 | 2.2s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 6 | `add_swf4` | 28 | 1.2s |  |
| 7 | `add_swf5` | 28 | 1.2s |  |
| 8 | `allow_networking` | 136 | 26.9s |  |
| 9 | `allow_networking__internal` | 126 | 25.0s |  |
| 10 | `allow_networking__none` | 81 | 25.2s |  |
| 11 | `allow_networking_import_assets` | 4 | 2.2s |  |
| 12 | `allow_networking_import_assets2` | 4 | 2.1s |  |
| 13 | `allow_networking_import_assets2__internal` | 4 | 1.9s |  |
| 14 | `allow_networking_import_assets2__none` | 0 | 1.9s |  |
| 15 | `allow_networking_import_assets__internal` | 4 | 1.9s |  |
| 16 | `allow_networking_import_assets__none` | 0 | 1.9s |  |
| 17 | `amf0_array_matrix` | 50 | 2.3s |  |
| 18 | `amf0_serde_suite` | 144 | 2.6s |  |
| 19 | `amf0_utf8_probe` | 14 | 2.2s |  |
| 20 | `amf_array_indices` | 32 | 2.2s |  |
| 21 | `amf_array_serialization` | 10 | 2.2s |  |
| 22 | `amf_serialize_typed_objects` | 6 | 2.5s |  |
| 23 | `amf_sharedobject_strict_array_serialization` | 3 | 2.2s |  |
| 24 | `amf_strict_array_serialization` | 7 | 2.2s |  |
| 25 | `amf_swf6_case_insensitive_typed_objects` | 6 | 2.2s |  |
| 26 | `amf_swf6_serialize_typed_objects` | 6 | 2.2s |  |
| 27 | `amf_swf8_case_sensitive_typed_objects` | 6 | 2.2s |  |
| 28 | `arguments` | 127 | 2.1s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 29 | `array_call_method` | 9 | 2.1s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 30 | `array_concat` | 98 | 2.1s |  |
| 31 | `array_constructor` | 53 | 37.1s |  |
| 32 | `array_enumerate` | 4 | 1.6s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 33 | `array_length` | 42 | 1.7s |  |
| 34 | `array_properties` | 36 | 1.6s |  |
| 35 | `array_prototyping` | 12 | 1.6s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 36 | `array_reverse` | 226 | 1.7s |  |
| 37 | `array_shift` | 216 | 1.7s |  |
| 38 | `array_slice` | 34 | 1.7s |  |
| 39 | `array_sort` | 161 | 2.3s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 40 | `array_sort_random` | 443 | 1.7s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 41 | `array_splice` | 207 | 1.8s |  |
| 42 | `array_trivial` | 209 | 1.8s |  |
| 43 | `array_truncation_non_canonical_keys` | 37 | 1.7s |  |
| 44 | `array_unshift` | 146 | 1.7s |  |
| 45 | `as1_constructor_v6` | 35 | 1.7s |  |
| 46 | `as1_constructor_v7` | 35 | 1.6s |  |
| 47 | `as2_oop` | 13 | 1.8s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 48 | `as2_super_and_this_v6` | 97 | 1.9s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 49 | `as2_super_and_this_v8` | 85 | 1.7s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 50 | `as2_super_via_manual_prototype` | 40 | 1.9s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 51 | `as_broadcaster` | 312 | 2.3s | [3](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASBROADCASTER_PLAN.md) |
| 52 | `as_set_prop_flags` | 79 | 1.8s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 53 | `as_set_prop_flags_version` | 31 | 1.6s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 54 | `as_set_prop_flags_version_swf5` | 1 | 1.6s |  |
| 55 | `as_set_prop_flags_version_swf6` | 1 | 1.6s |  |
| 56 | `as_set_prop_flags_version_swf7` | 1 | 1.0s |  |
| 57 | `as_set_prop_flags_version_swf8` | 1 | 1.6s |  |
| 58 | `as_set_prop_flags_version_swf9` | 1 | 1.0s |  |
| 59 | `as_setup_error` | 52 | 1.8s |  |
| 60 | `as_transformed_flag` | 20 | 20.8s |  |
| 61 | `asfunction` | 11 | 6.2s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) |
| 62 | `asnative` | 34 | 1.6s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) |
| 63 | `asnative_sweep` | 74 | 1.8s |  |
| 64 | `asnew` | 34 | 20.1s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) |
| 65 | `assetnative` | 81 | 1.8s |  |
| 66 | `assetnative_ids` | 10 | 1.6s |  |
| 67 | `assetnativeaccessor` | 81 | 1.8s | [5](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) |
| 68 | `assetnativeaccessor_ids` | 21 | 1.6s | [5](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) |
| 69 | `attach_movie` | 59 | 2.0s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 70 | `attach_movie_export_not_yet_run` | 2 | 20.2s |  |
| 71 | `attach_movie_stop` | 3 | 1.7s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 72 | `bad_placeobject_clipaction` | 2 | 1.7s |  |
| 73 | `bad_swf_tag_past_eof` | 0 | 1.5s |  |
| 74 | `bitand` | 1058 | 3.6s |  |
| 75 | `bitmap_data` | 1126 | 3.5s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 76 | `bitmap_data_colortransform` | 0 | 20.9s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 77 | `bitmap_data_compare` | 40 | 1.8s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 78 | `bitmap_data_copypixels` | 17 | 21.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 79 | `bitmap_data_draw_cliprect` | 13 | 1.9s |  |
| 80 | `bitmap_data_draw_return_value` | 9 | 4.8s |  |
| 81 | `bitmap_data_draw_string_target` | 40 | 1.7s |  |
| 82 | `bitmap_data_fillrect` | 0 | 1.9s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 83 | `bitmap_data_hittest` | 132 | 2.2s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 84 | `bitmap_data_max_size_swf10` | 12 | 1.6s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 85 | `bitmap_data_max_size_swf9` | 10 | 1.7s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 86 | `bitmap_data_noise` | 631 | 1.9s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 87 | `bitmap_data_perlinnoise` | 0 | 21.6s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 88 | `bitmap_data_pixeldissolve` | 1075 | 2.7s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 89 | `bitmap_data_pixeldissolve_image` | 0 | 21.0s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 90 | `bitmap_data_thorough/colorTransform` | 279 | 43.7s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 91 | `bitmap_data_thorough/compare` | 69 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 92 | `bitmap_data_thorough/constructor` | 313 | 3.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 93 | `bitmap_data_thorough/copyChannel` | 2715 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 94 | `bitmap_data_thorough/copyPixels` | 1203 | 3.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 95 | `bitmap_data_thorough/fillRect` | 342 | 3.0s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 96 | `bitmap_data_thorough/floodFill` | 867 | 3.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 97 | `bitmap_data_thorough/getColorBoundsRect` | 285 | 3.3s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 98 | `bitmap_data_thorough/getPixel` | 141 | 2.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 99 | `bitmap_data_thorough/getPixel32` | 141 | 2.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 100 | `bitmap_data_thorough/hitTest` | 519 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 101 | `bitmap_data_thorough/merge` | 1203 | 3.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 102 | `bitmap_data_thorough/noise` | 1518 | 3.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 103 | `bitmap_data_thorough/paletteMap` | 951 | 3.3s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 104 | `bitmap_data_thorough/perlinNoise` | 8481 | 3.6s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 105 | `bitmap_data_thorough/scroll` | 384 | 3.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 106 | `bitmap_data_thorough/setPixel` | 531 | 2.8s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 107 | `bitmap_data_thorough/setPixel32` | 531 | 2.8s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 108 | `bitmap_data_thorough/threshold` | 1308 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 109 | `bitmap_data_threshold` | 176 | 3.0s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 110 | `bitmap_filters` | 548 | 5.2s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [8](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTER_CLONE_PLAN.md) [9](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_MCFILTERS_PLAN.md) [10](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_PLAN.md) [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 111 | `bitmapdata_applyfilter_colormatrix` | 0 | 32.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 112 | `bitmapdata_channels` | 19 | 2.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 113 | `bitmapdata_copypixels_alpha_point` | 145 | 2.9s |  |
| 114 | `bitmapdata_copypixels_alpha_point_infinity` | 8 | 2.6s |  |
| 115 | `bitmapdata_copypixels_alpha_point_properties` | 33 | 2.7s |  |
| 116 | `bitmapdata_copypixels_self` | 612 | 2.8s |  |
| 117 | `bitmapdata_custom_rectangle` | 42 | 2.5s |  |
| 118 | `bitmapdata_generatefilterrect` | 52 | 3.0s |  |
| 119 | `bitmapdata_hittest_default_threshold` | 4 | 36.5s |  |
| 120 | `bitmapdata_hittest_threshold` | 6 | 2.2s |  |
| 121 | `bitmapdata_palettemap_values` | 19 | 3.4s |  |
| 122 | `bitor` | 1058 | 5.2s |  |
| 123 | `biturshift` | 14 | 2.2s |  |
| 124 | `biturshift_swf8` | 14 | 1.9s |  |
| 125 | `bitxor` | 1058 | 5.1s |  |
| 126 | `boxed_primitives` | 24 | 22.9s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 127 | `button_children` | 8 | 2.9s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 128 | `button_goto` | 4 | 22.9s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 129 | `button_key_events` | 14 | 2.7s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 130 | `button_key_events_special` | 45 | 4.4s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 131 | `button_keypress` | 3 | 2.6s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 132 | `button_keypress_vs_press` | 25 | 2.7s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 133 | `button_keypress_vs_tab` | 20 | 2.7s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 134 | `button_keypress_vs_textinput` | 4 | 3.0s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 135 | `button_order` | 2 | 2.3s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 136 | `button_properties_special_cases` | 22 | 23.2s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 137 | `button_v5` | 18 | 2.3s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 138 | `button_v6` | 18 | 1.2s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 139 | `call` | 62 | 22.7s | [16](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CALL_SEMANTICS_PLAN.md) |
| 140 | `call_method_empty_name` | 1 | 2.2s |  |
| 141 | `capabilities_resolution` | 8 | 22.9s |  |
| 142 | `catch_references_registers` | 2 | 2.2s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 143 | `click_block` | 5 | 23.1s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 144 | `clip_constructors` | 8 | 2.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 145 | `clip_event_propagation_order` | 17 | 23.2s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 146 | `clip_events` | 19 | 23.2s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 147 | `clone_sprite_edittext` | 94 | 43.2s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 148 | `clone_sprite_edittext_dynamic` | 86 | 3.0s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 149 | `clone_sprite_types` | 24 | 2.4s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 150 | `closure_scope` | 7 | 25.0s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 151 | `coerce_to_object_monkeypatch` | 129 | 25.0s | [109](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TYPE_COERCION_ADVANCED_PLAN.md) |
| 152 | `coerce_to_primitive_resolve` | 22 | 2.5s | [78](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PRIMITIVE_COERCION_ADDPROPERTY_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 153 | `color` | 57 | 30.9s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) [82](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_CXFORM_GPU_PLAN.md) [84](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_TRANSFORM_GPU_PLAN.md) |
| 154 | `color_transform` | 48 | 2.5s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 155 | `conflicting_instance_names` | 23 | 24.8s |  |
| 156 | `constructor_function` | 2 | 2.3s |  |
| 157 | `context_menu` | 128 | 2.7s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 158 | `context_menu_item` | 96 | 2.5s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 159 | `context_menu_swf6` | 14 | 2.4s |  |
| 160 | `create_empty_movie_clip` | 3 | 2.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 161 | `cross_movie_root` | 10 | 24.7s | [57](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_MULTI_SWF_PLAN.md) |
| 162 | `custom_clip_methods` | 4 | 2.6s | [25](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CUSTOM_CLIP_METHODS_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 163 | `default_names` | 52 | 3.3s | [27](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEFAULT_NAMES_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 164 | `define_font_glyph_table_order` | 0 | 46.6s |  |
| 165 | `define_font_glyph_table_overlap` | 0 | 1.4s |  |
| 166 | `define_function2` | 8 | 2.3s |  |
| 167 | `define_function2_preload` | 13 | 2.3s |  |
| 168 | `define_function2_preload_order` | 4 | 2.4s |  |
| 169 | `define_function_case_sensitive` | 2 | 24.7s |  |
| 170 | `define_local` | 27 | 2.3s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 171 | `define_local_with_paths` | 54 | 2.4s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 172 | `delete` | 3 | 2.6s |  |
| 173 | `delete2` | 74 | 2.4s |  |
| 174 | `depth_replacement_audio_unloading` | 3 | 25.4s | [28](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEPTH_REPLACEMENT_AUDIO_UNLOADING_PLAN.md) |
| 175 | `depth_replacement_referencing` | 1 | 2.3s |  |
| 176 | `device_font_spacing` | 91 | 36.1s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 177 | `displacement_map_filter_disposed_map` | 5 | 23.2s |  |
| 178 | `displacementmapfilter_components` | 50 | 1.7s |  |
| 179 | `displacementmapfilter_mappoint_throw_error` | 13 | 1.7s | [30](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DISPLACEMENTMAPFILTER_PLAN.md) [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 180 | `display_object_properties` | 2 | 1.8s | [82](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_CXFORM_GPU_PLAN.md) [84](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_TRANSFORM_GPU_PLAN.md) |
| 181 | `divide_swf4` | 107 | 1.7s |  |
| 182 | `do_init_action` | 3 | 19.9s |  |
| 183 | `do_init_action_child` | 12 | 1.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 184 | `drag_drop` | 10 | 1.7s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 185 | `drag_over_from_outside` | 1 | 20.1s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 186 | `drag_over_without_startdrag` | 1 | 1.7s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 187 | `duplicate_movie_clip` | 20 | 1.7s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 188 | `duplicate_movie_clip_drawing` | 2 | 1.6s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 189 | `edittext_align` | 60 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 190 | `edittext_align_trailing_spaces_swf7` | 576 | 20.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 191 | `edittext_align_trailing_spaces_swf8` | 576 | 0.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 192 | `edittext_antialiastype` | 296 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 193 | `edittext_asfunction_case_insensitive` | 1 | 1.6s |  |
| 194 | `edittext_autosize` | 71 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 195 | `edittext_autosize_setter` | 20 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 196 | `edittext_bullet` | 30 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 197 | `edittext_default_format` | 221 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 198 | `edittext_default_format_empty` | 100 | 1.7s | [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 199 | `edittext_default_format_font_style` | 335 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 200 | `edittext_drag_select` | 9 | 20.5s | [34](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_DRAG_SELECT_PLAN.md) [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 201 | `edittext_focus_selection` | 2 | 1.6s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 202 | `edittext_font_size` | 45 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 203 | `edittext_hscroll` | 27 | 1.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 204 | `edittext_html_align_swf7` | 52 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 205 | `edittext_html_align_swf8` | 52 | 1.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 206 | `edittext_html_color` | 114 | 25.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 207 | `edittext_html_condensewhite_swf7` | 311 | 2.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 208 | `edittext_html_condensewhite_swf8` | 311 | 1.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 209 | `edittext_html_duplicate_attributes` | 247 | 1.9s |  |
| 210 | `edittext_html_entity` | 4 | 2.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 211 | `edittext_html_roundtrip` | 17 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 212 | `edittext_html_swf6` | 5377 | 2.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 213 | `edittext_html_swf7` | 5377 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 214 | `edittext_html_swf8` | 5377 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 215 | `edittext_ime_focus_lost` | 7 | 16.8s | [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 216 | `edittext_input` | 1 | 16.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 217 | `edittext_input_newlines` | 9 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 218 | `edittext_leading` | 9 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 219 | `edittext_letter_spacing` | 15 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 220 | `edittext_margins` | 25 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 221 | `edittext_newline_stripping` | 64 | 10.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 222 | `edittext_newlines` | 30 | 2.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 223 | `edittext_password` | 5 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 224 | `edittext_password_copy` | 4 | 1.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 225 | `edittext_paste_empty` | 2 | 1.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 226 | `edittext_place_caret` | 2 | 16.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 227 | `edittext_programmatic_focus` | 12 | 1.7s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 228 | `edittext_restrict` | 191 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 229 | `edittext_restrict_paste` | 5 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 230 | `edittext_scroll` | 54 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 231 | `edittext_set_text_same` | 70 | 2.0s |  |
| 232 | `edittext_set_text_same_after_edits` | 98 | 2.3s |  |
| 233 | `edittext_stylesheet` | 325 | 4.8s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [29](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEVICE_FONT_RENDERING_PLAN.md) [35](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_STYLESHEET_REMAINING_PLAN.md) [95](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STYLESHEET_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 234 | `edittext_tab_focus` | 13 | 1.6s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 235 | `edittext_tab_stops` | 60 | 39.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 236 | `edittext_tag_indent` | 31 | 23.6s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [29](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEVICE_FONT_RENDERING_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 237 | `edittext_text_height_leading` | 20 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 238 | `edittext_underline` | 40 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 239 | `edittext_width_height` | 103 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 240 | `empty_movieclip_can_attach_movies` | 11 | 1.7s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 241 | `enumerate` | 64 | 1.8s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 242 | `equals` | 32 | 1.7s |  |
| 243 | `equals2_swf5` | 926 | 3.0s |  |
| 244 | `equals2_swf6` | 926 | 1.0s |  |
| 245 | `equals2_swf7` | 926 | 1.0s |  |
| 246 | `equals_swf4` | 665 | 2.3s |  |
| 247 | `equals_swf4_alt` | 32 | 0.9s |  |
| 248 | `equals_swf5` | 32 | 0.9s |  |
| 249 | `error` | 58 | 1.7s |  |
| 250 | `escape` | 14 | 1.6s |  |
| 251 | `execution_order1` | 5 | 20.6s |  |
| 252 | `execution_order2` | 7 | 20.7s |  |
| 253 | `execution_order3` | 4 | 1.7s |  |
| 254 | `execution_order4` | 12 | 1.9s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 255 | `export_assets` | 3 | 1.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 256 | `extends_chain` | 134 | 2.1s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 257 | `extends_native_type` | 11 | 1.7s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 258 | `external_interface` | 84 | 1.8s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 259 | `external_interface_escapexml` | 26 | 1.7s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 260 | `external_interface_jsquotestring` | 21 | 1.6s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 261 | `external_interface_toas_basic` | 354 | 1.9s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 262 | `external_interface_toxml_array` | 25 | 1.6s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 263 | `external_interface_toxml_basic` | 179 | 1.8s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 264 | `external_interface_unescapexml` | 40 | 43.2s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 265 | `file_reference_browse_cancel` | 21 | 2.7s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 266 | `file_reference_download_cancel` | 7 | 2.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 267 | `file_reference_download_cancel_request` | 14 | 27.8s |  |
| 268 | `file_reference_download_httperror_dns_error` | 13 | 2.5s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 269 | `file_reference_download_httperror_status_code` | 23 | 2.5s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 270 | `file_reference_download_request` | 78 | 2.7s |  |
| 271 | `file_reference_download_success` | 34 | 2.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 272 | `file_reference_list_asbroadcaster` | 9 | 2.5s |  |
| 273 | `file_reference_list_browse_cancel` | 4 | 2.5s |  |
| 274 | `file_reference_list_browse_invalid_filters` | 36 | 2.7s |  |
| 275 | `file_reference_list_browse_select` | 7 | 2.5s |  |
| 276 | `file_reference_listeners_per_instance` | 20 | 2.6s |  |
| 277 | `file_reference_post_data` | 13 | 2.6s |  |
| 278 | `file_reference_upload_httperror_dns_error` | 18 | 2.5s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 279 | `file_reference_upload_httperror_status_code` | 23 | 2.5s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 280 | `file_reference_upload_request` | 158 | 2.6s |  |
| 281 | `file_reference_upload_success` | 23 | 2.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 282 | `focus_keyboard_press` | 60 | 5.0s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 283 | `focus_mouse` | 45 | 2.9s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 284 | `focus_mouse_focusable` | 8 | 27.3s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 285 | `focus_mouse_rollout` | 4 | 2.9s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 286 | `focus_remove` | 33 | 27.0s |  |
| 287 | `focus_root_movie` | 2 | 2.6s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 288 | `focus_visibility_change` | 45 | 2.5s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 289 | `focusrect_focuslost` | 4 | 33.0s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 290 | `focusrect_mouse_swf8` | 0 | 3.0s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) |
| 291 | `focusrect_mouse_swf9` | 0 | 1.7s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) |
| 292 | `focusrect_property_swf5` | 1237 | 3.5s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 293 | `focusrect_property_swf6` | 1237 | 2.6s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 294 | `focusrect_property_swf7` | 1237 | 47.7s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 295 | `focusrect_swf5` | 6 | 35.7s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 296 | `focusrect_swf6` | 42 | 28.8s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 297 | `form_loader_encoding_1` | 1 | 2.8s |  |
| 298 | `form_loader_encoding_2` | 3 | 28.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 299 | `form_loader_encoding_3` | 3 | 2.5s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 300 | `form_loader_encoding_4` | 3 | 2.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 301 | `frame_size_translated_negative` | 21 | 31.9s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) |
| 302 | `frame_size_translated_positive` | 21 | 27.9s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) |
| 303 | `function_as_function` | 35 | 2.6s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) |
| 304 | `function_base_clip` | 8 | 27.6s |  |
| 305 | `function_base_clip_readded` | 11 | 28.3s |  |
| 306 | `function_base_clip_removed` | 25 | 2.9s |  |
| 307 | `function_suppress_and_preload` | 28 | 28.7s |  |
| 308 | `funky_function_calls` | 56 | 2.8s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) |
| 309 | `get_bytes_total` | 4 | 28.3s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 310 | `get_variable_in_scope` | 29 | 2.6s |  |
| 311 | `getproperty` | 28 | 2.7s |  |
| 312 | `getproperty_swf4` | 28 | 1.5s |  |
| 313 | `getproperty_swf5` | 28 | 1.5s |  |
| 314 | `gettextextent` | 56 | 3.5s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 315 | `geturl` | 7 | 29.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 316 | `geturl_opcode_target_normalize` | 45 | 28.6s |  |
| 317 | `geturl_target_normalize` | 89 | 28.4s |  |
| 318 | `global_array` | 3 | 2.5s |  |
| 319 | `global_is_bare` | 7 | 2.7s |  |
| 320 | `global_swf5_6_7_8_9` | 1145 | 3.6s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 321 | `global_swf6_7_8` | 15 | 6.6s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 322 | `globals_swf5` | 304 | 3.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 323 | `globals_swf6` | 304 | 1.5s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 324 | `globals_swf7` | 304 | 1.4s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 325 | `globals_swf8` | 304 | 2.4s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 326 | `goto_advance1` | 6 | 28.5s |  |
| 327 | `goto_advance2` | 2 | 2.6s |  |
| 328 | `goto_both_ways1` | 3 | 2.7s |  |
| 329 | `goto_both_ways2` | 3 | 27.5s |  |
| 330 | `goto_execution_order` | 2 | 2.6s |  |
| 331 | `goto_execution_order2` | 2 | 2.7s |  |
| 332 | `goto_frame` | 12 | 3.0s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 333 | `goto_frame2` | 44 | 28.7s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 334 | `goto_frame_number` | 3 | 2.8s |  |
| 335 | `goto_label` | 17 | 27.8s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 336 | `goto_methods` | 40 | 2.7s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 337 | `goto_rewind1` | 1 | 2.5s |  |
| 338 | `goto_rewind2` | 3 | 2.6s |  |
| 339 | `goto_rewind3` | 2 | 2.8s |  |
| 340 | `goto_rewind_movieclip_replace` | 7 | 2.9s |  |
| 341 | `greater_swf6` | 1175 | 4.9s |  |
| 342 | `greater_swf7` | 1175 | 1.4s |  |
| 343 | `greaterthan_swf5` | 1 | 2.6s |  |
| 344 | `greaterthan_swf8` | 1 | 2.4s |  |
| 345 | `has_own_property` | 32 | 2.5s |  |
| 346 | `hitarea_lazy_getter` | 6 | 2.7s |  |
| 347 | `hitarea_remove_owner_drag` | 10 | 2.7s |  |
| 348 | `hitarea_remove_sibling` | 4 | 2.7s |  |
| 349 | `hitarea_sweep` | 33 | 29.0s |  |
| 350 | `hittest_lockroot` | 15 | 45.0s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 351 | `hittest_morph` | 70 | 2.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [64](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MORPH_INTERPOLATION_PLAN.md) |
| 352 | `hittest_morph_input` | 1 | 2.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 353 | `hittest_winding_rule` | 12 | 26.7s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 354 | `html_text_img_numeric_attributes` | 3 | 3.0s |  |
| 355 | `html_text_img_parsing_swf5` | 517 | 2.6s |  |
| 356 | `html_text_img_parsing_swf6` | 517 | 1.4s |  |
| 357 | `html_text_img_parsing_swf7` | 517 | 2.6s |  |
| 358 | `html_text_img_parsing_swf8` | 517 | 1.3s |  |
| 359 | `infinite_recursion_function` | 4 | 2.2s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 360 | `infinite_recursion_function_in_setter` | 131 | 2.2s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 361 | `infinite_recursion_virtual_property` | 67 | 2.1s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 362 | `init_array_invalid` | 4 | 26.4s |  |
| 363 | `init_object_invalid` | 4 | 1.0s |  |
| 364 | `init_object_order` | 15 | 2.4s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 365 | `input_dead_keys_windows` | 15 | 2.6s | [53](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INPUT_DEAD_KEYS_PLAN.md) |
| 366 | `instanceof_coercions` | 88 | 2.7s | [109](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TYPE_COERCION_ADVANCED_PLAN.md) |
| 367 | `interface_implements_op` | 47 | 3.0s | [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 368 | `is_finite` | 49 | 2.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 369 | `is_finite_swf6` | 49 | 1.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 370 | `is_prototype_of` | 89 | 2.3s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 371 | `issue_1086` | 1 | 2.1s |  |
| 372 | `issue_1104` | 2 | 26.5s | [36](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENTERFRAME_DISPATCH_PLAN.md) |
| 373 | `issue_1671` | 0 | 26.5s |  |
| 374 | `issue_1906` | 4 | 2.3s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 375 | `issue_2030` | 4 | 2.6s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 376 | `issue_2084` | 16 | 27.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 377 | `issue_2166` | 9 | 2.2s |  |
| 378 | `issue_2870` | 3 | 26.8s | [57](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_MULTI_SWF_PLAN.md) |
| 379 | `issue_3169` | 2 | 10.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 380 | `issue_3446` | 1 | 3.0s |  |
| 381 | `issue_3522` | 2 | 3.1s |  |
| 382 | `issue_4377` | 2 | 2.2s |  |
| 383 | `issue_710` | 4 | 2.3s |  |
| 384 | `issue_768` | 3 | 2.2s | [55](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/issue_768.md) |
| 385 | `issue_9327` | 2 | 2.5s |  |
| 386 | `issue_9885` | 2 | 5.2s |  |
| 387 | `key_isToggled` | 9 | 2.2s |  |
| 388 | `lazy_prototype_shared` | 8 | 2.5s |  |
| 389 | `lessthan` | 41 | 2.4s |  |
| 390 | `lessthan2_swf5` | 1226 | 4.5s |  |
| 391 | `lessthan2_swf6` | 1226 | 1.2s |  |
| 392 | `lessthan2_swf7` | 1226 | 1.2s |  |
| 393 | `lessthan_swf4` | 902 | 3.5s |  |
| 394 | `lessthan_swf4_alt` | 41 | 1.2s |  |
| 395 | `lessthan_swf5` | 41 | 1.3s |  |
| 396 | `load_cancel_via_removemovieclip` | 4 | 2.4s |  |
| 397 | `load_cancel_via_unloadclip` | 3 | 2.3s |  |
| 398 | `load_cancel_via_unloadmovie` | 5 | 2.3s |  |
| 399 | `load_vars` | 35 | 2.4s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 400 | `load_vars_allow_networking` | 48 | 24.5s |  |
| 401 | `load_vars_allow_networking__internal` | 43 | 23.9s |  |
| 402 | `load_vars_allow_networking__none` | 35 | 23.3s |  |
| 403 | `loadmovie` | 2 | 2.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 404 | `loadmovie_fail` | 2 | 2.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 405 | `loadmovie_flashvars` | 4 | 44.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 406 | `loadmovie_method` | 2 | 2.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 407 | `loadmovie_registerclass` | 30 | 3.6s | [24](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CROSS_MOVIE_EXPORT_ISOLATION_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 408 | `loadmovie_replace_root` | 6 | 2.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 409 | `loadmovie_var_persistence` | 8 | 2.9s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) |
| 410 | `loadmovienum` | 3 | 2.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 411 | `loadmovienum_cross_version_prototype` | 9 | 28.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) |
| 412 | `loadvariables` | 2 | 27.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 413 | `loadvariables2` | 8 | 27.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 414 | `loadvariables_method` | 7 | 28.0s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 415 | `loadvariablesnum` | 2 | 2.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 416 | `loadvars_tostring` | 5 | 2.7s |  |
| 417 | `local_connection_hidden_date_constructor` | 1 | 2.6s |  |
| 418 | `local_to_global` | 49 | 2.6s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 419 | `localconnection` | 579 | 4.0s | [61](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/LOCALCONNECTION_PLAN.md) [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 420 | `localconnection_array_constructor_failure` | 10 | 2.6s |  |
| 421 | `localconnection_array_constructor_null` | 7 | 2.6s |  |
| 422 | `localconnection_array_constructor_throws` | 8 | 2.6s |  |
| 423 | `localconnection_deserialize_amf0_constructor_probe` | 57 | 3.0s |  |
| 424 | `localconnection_deserialize_amf0_date_argument_order` | 30 | 2.8s |  |
| 425 | `localconnection_deserialize_amf0_date_constructor_throwing_callback` | 8 | 2.7s |  |
| 426 | `localconnection_deserialize_amf0_date_constructor_throws` | 12 | 2.7s |  |
| 427 | `localconnection_deserialize_amf0_date_mutating_global_getter` | 10 | 2.7s |  |
| 428 | `localconnection_deserialize_amf0_date_native_constructor` | 7 | 2.6s |  |
| 429 | `localconnection_deserialize_date_invalid_binding` | 14 | 2.7s |  |
| 430 | `localconnection_properties` | 8 | 2.6s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 431 | `localconnection_reference_identity` | 5 | 2.6s |  |
| 432 | `localconnection_serialize_deep_prototype_error` | 6 | 2.5s |  |
| 433 | `localconnection_serialize_function_array_elements` | 20 | 2.7s |  |
| 434 | `localconnection_serialize_inherited_array_indices` | 12 | 3.9s |  |
| 435 | `localconnection_serialize_inherited_throwing_getter` | 5 | 1.9s |  |
| 436 | `localconnection_serialize_sparse_array_getters` | 26 | 2.0s |  |
| 437 | `localconnection_serialize_strict_array_xml_stringification_error` | 26 | 2.0s |  |
| 438 | `localconnection_serialize_top_level_array_references` | 10 | 1.9s |  |
| 439 | `localconnection_serialize_undefined_array_elements` | 24 | 1.9s |  |
| 440 | `localconnection_serialize_xml_node` | 6 | 1.9s |  |
| 441 | `localconnection_serialize_xml_node_array` | 13 | 1.9s |  |
| 442 | `localconnection_shared_reference_table` | 15 | 2.0s |  |
| 443 | `localconnection_sibling_reference_state` | 6 | 1.9s |  |
| 444 | `localconnection_top_level` | 7 | 22.8s |  |
| 445 | `localconnection_xml` | 14 | 2.0s |  |
| 446 | `localconnection_xml_reference_receive_cache` | 3 | 1.9s |  |
| 447 | `localconnection_xml_reference_slot_behavior` | 43 | 2.0s |  |
| 448 | `localconnection_xml_unavailable` | 23 | 2.0s |  |
| 449 | `lock_root` | 1 | 2.0s |  |
| 450 | `logical_ops_swf4` | 90 | 1.9s |  |
| 451 | `logical_ops_swf8` | 108 | 1.9s |  |
| 452 | `looping` | 6 | 2.0s |  |
| 453 | `looping_child_swf32` | 141 | 24.2s |  |
| 454 | `looping_child_swf5` | 141 | 2.5s |  |
| 455 | `looping_child_swf9` | 141 | 1.3s |  |
| 456 | `looping_real_1_declared_1` | 1 | 1.9s |  |
| 457 | `looping_real_1_declared_2` | 1 | 1.1s |  |
| 458 | `looping_real_2_declared_1` | 5 | 1.9s |  |
| 459 | `looping_real_2_declared_2` | 5 | 1.1s |  |
| 460 | `malformed_actions/constant_pool_overlong` | 2 | 2.1s |  |
| 461 | `malformed_actions/constant_pool_overspill` | 11 | 2.0s |  |
| 462 | `malformed_actions/push_overspill` | 4 | 2.0s |  |
| 463 | `mask_reapply` | 0 | 33.1s | [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 464 | `mask_with_drawing` | 0 | 20.2s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 465 | `math_min_max` | 101 | 23.1s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 466 | `math_swf6` | 530 | 20.8s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 467 | `math_swf7` | 530 | 1.0s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 468 | `math_swf8` | 530 | 1.0s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 469 | `matrix` | 810 | 2.9s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 470 | `mcl_as_broadcaster` | 12 | 1.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 471 | `mcl_events_swf_version` | 232 | 2.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 472 | `mcl_getprogress` | 30 | 20.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 473 | `mcl_loadclip` | 189 | 20.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 474 | `mcl_loadclip_properties` | 6 | 1.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 475 | `mcl_loadclip_replace_root` | 1 | 1.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 476 | `mcl_mislabeled_target` | 7 | 2.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 477 | `mcl_replace_root_swf7_to_swf5` | 57 | 1.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 478 | `mcl_replace_root_swf7_to_swf6` | 57 | 0.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 479 | `mcl_target_gif87a` | 7 | 25.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 480 | `mcl_target_gif89a` | 7 | 1.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 481 | `mcl_target_jpg` | 7 | 1.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 482 | `mcl_target_png` | 7 | 1.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 483 | `mcl_unloadclip` | 6 | 1.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 484 | `mouse_events` | 8 | 21.1s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 485 | `mouse_events_visible_enabled` | 12 | 21.6s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 486 | `mouse_hover_events_while_dragging` | 1 | 1.8s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 487 | `mouse_listeners` | 67 | 1.7s |  |
| 488 | `mouse_pos` | 665 | 23.4s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 489 | `mouse_pos_with_scale_factor` | 260 | 20.8s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 490 | `mouse_wheel_enabled` | 2 | 1.7s |  |
| 491 | `movieclip_begin_gradient_fill` | 0 | 21.7s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) |
| 492 | `movieclip_blend_mode_property` | 35 | 38.8s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 493 | `movieclip_create_text_field` | 90 | 27.2s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 494 | `movieclip_default_state` | 69 | 2.4s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 495 | `movieclip_depth_methods` | 98 | 21.7s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 496 | `movieclip_focusenabled` | 99 | 2.3s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 497 | `movieclip_get_instance_at_depth` | 28 | 2.4s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 498 | `movieclip_getbounds` | 191 | 2.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 499 | `movieclip_gettextsnapshot` | 112 | 2.3s | [48](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GETTEXTSNAPSHOT_CONSTRUCTOR_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 500 | `movieclip_hittest` | 92 | 2.2s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 501 | `movieclip_in_removed_button` | 4 | 21.5s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 502 | `movieclip_init_object` | 5 | 2.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 503 | `movieclip_invalid_get_bounds_1` | 75 | 3.2s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 504 | `movieclip_invalid_get_bounds_2` | 75 | 2.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 505 | `movieclip_invalid_get_bounds_3` | 13 | 2.6s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 506 | `movieclip_invalid_get_bounds_4` | 13 | 2.6s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 507 | `movieclip_invalid_get_bounds_5` | 11 | 2.6s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 508 | `movieclip_invalid_get_bounds_6` | 10 | 22.8s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 509 | `movieclip_invalid_get_bounds_7` | 10 | 22.7s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 510 | `movieclip_invalid_get_bounds_8` | 11 | 2.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 511 | `movieclip_line_gradient_style` | 0 | 22.3s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) |
| 512 | `movieclip_lockroot` | 29 | 2.5s | [62](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOCKROOT_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 513 | `movieclip_methods_with_loaded_image` | 4 | 22.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 514 | `movieclip_name_from_timeline` | 13 | 2.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 515 | `movieclip_onconstruct` | 20 | 2.2s |  |
| 516 | `movieclip_prototype_extension` | 5 | 2.1s |  |
| 517 | `movieclip_setmask` | 14 | 22.7s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 518 | `movieclip_state_values` | 114 | 3.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 519 | `moviecliploader_flashvars` | 4 | 40.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 520 | `mutable_this` | 18 | 2.6s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 521 | `named_shapes` | 14 | 23.1s |  |
| 522 | `nan_scale` | 9 | 2.7s |  |
| 523 | `native_double_construct` | 12 | 23.4s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 524 | `native_objects_swf6` | 115 | 2.9s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 525 | `native_objects_swf7` | 115 | 1.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 526 | `native_objects_swf8` | 115 | 1.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 527 | `native_subclasses` | 191 | 2.5s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 528 | `nested_textfields_in_buttons` | 0 | 3.0s |  |
| 529 | `netconnection_close` | 39 | 2.2s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [70](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETCONNECTION_PLAN.md) |
| 530 | `netconnection_deserialize_amf0/array_constructor_unavailable` | 22 | 23.4s |  |
| 531 | `netconnection_deserialize_amf0/constructor_probe` | 63 | 2.4s |  |
| 532 | `netconnection_deserialize_amf0/date_constructor_throws` | 49 | 2.3s |  |
| 533 | `netconnection_deserialize_amf0/date_xml_edge_cases` | 62 | 2.3s |  |
| 534 | `netconnection_deserialize_amf0/ecma_array_length` | 10 | 2.2s |  |
| 535 | `netconnection_deserialize_amf0/malformed_xml` | 14 | 2.3s |  |
| 536 | `netconnection_deserialize_amf0/unsupported_value` | 8 | 2.4s |  |
| 537 | `netconnection_deserialize_strict_array_undefined` | 17 | 2.2s |  |
| 538 | `netconnection_send_remote` | 50 | 2.5s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [70](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETCONNECTION_PLAN.md) |
| 539 | `netconnection_serialize_argument_order` | 14 | 2.3s |  |
| 540 | `netconnection_serialize_arrays` | 6 | 2.3s |  |
| 541 | `netconnection_serialize_strict_array_xml_stringification_error` | 12 | 2.2s |  |
| 542 | `netconnection_serialize_top_level_primitives` | 6 | 2.1s |  |
| 543 | `netconnection_serialize_xml_node` | 8 | 2.2s |  |
| 544 | `netstream_play_flv` | 21 | 28.2s | [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [71](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_IMAGE_PLAN.md) |
| 545 | `netstream_play_flv_screen` | 0 | 36.9s | [20](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md) [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [72](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_SCREEN_RENDERING_PLAN.md) |
| 546 | `netstream_seek_flv` | 25 | 25.6s | [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 547 | `new_class_prototype_getter` | 6 | 35.2s |  |
| 548 | `new_method_wrap` | 4 | 23.1s |  |
| 549 | `new_object_enumerate` | 7 | 2.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 550 | `new_object_wrap` | 4 | 2.2s |  |
| 551 | `o` | 3 | 2.2s |  |
| 552 | `object_constructor` | 33 | 2.2s |  |
| 553 | `object_function` | 32 | 2.2s |  |
| 554 | `object_properties` | 31 | 2.4s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 555 | `object_prototypes` | 74 | 2.3s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 556 | `object_resolve` | 38 | 22.4s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 557 | `object_string_coerce_swf5` | 62 | 2.2s | [73](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/object_string_coerce.md) |
| 558 | `object_string_coerce_swf6` | 68 | 2.2s | [73](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/object_string_coerce.md) |
| 559 | `on_construct` | 25 | 2.4s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [20](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 560 | `parse_float` | 74 | 2.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 561 | `parse_int` | 64 | 23.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 562 | `path_string` | 301 | 2.9s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 563 | `place_and_lookup` | 30 | 2.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 564 | `placeobject_all_event_flags` | 10 | 23.7s |  |
| 565 | `placeobject_occupied_depth` | 6 | 23.4s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 566 | `point` | 329 | 3.2s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 567 | `primitive_instanceof` | 37 | 2.2s |  |
| 568 | `primitive_type_globals` | 557 | 2.5s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 569 | `printjob_props_swf5` | 45 | 2.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 570 | `printjob_props_swf6` | 45 | 2.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 571 | `printjob_props_swf7` | 45 | 1.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 572 | `property_invalid_base_clip` | 35 | 2.6s |  |
| 573 | `prototype_delete` | 12 | 2.2s |  |
| 574 | `prototype_enumerate` | 5 | 2.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 575 | `prototype_properties` | 17 | 33.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 576 | `rectangle` | 629 | 4.0s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 577 | `recursive_prototypes` | 0 | 2.0s |  |
| 578 | `register_and_init_order` | 231 | 22.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 579 | `register_class` | 66 | 2.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 580 | `register_class_return_value` | 16 | 21.6s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 581 | `register_class_swf6` | 37 | 2.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 582 | `register_class_with_sound` | 11 | 2.4s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [87](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_CLASS_PLAN.md) |
| 583 | `register_globals_across_frames` | 15 | 2.1s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 584 | `register_underflow` | 26 | 2.1s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 585 | `remove_different_level` | 3 | 2.2s |  |
| 586 | `remove_movie_clip` | 29 | 2.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 587 | `removed_base_clip_tell_target` | 1 | 21.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 588 | `removed_clip_function_scope` | 12 | 21.5s |  |
| 589 | `removed_clip_halts_script` | 15 | 22.1s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [85](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SCRIPT_HALTING_PLAN.md) |
| 590 | `removed_target_clip_scope` | 35 | 2.4s | [16](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CALL_SEMANTICS_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 591 | `resolve_different_root` | 2 | 2.4s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 592 | `rewind_depth` | 30 | 21.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 593 | `root_button_mode` | 10 | 21.8s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 594 | `root_global_parent` | 6 | 2.3s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 595 | `root_onload` | 1 | 2.1s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 596 | `root_onload_loaded_level` | 4 | 2.4s |  |
| 597 | `rotation_table` | 36 | 2.4s |  |
| 598 | `sandbox_type_local_file` | 1 | 21.2s |  |
| 599 | `sandbox_type_local_network` | 1 | 1.9s |  |
| 600 | `selection` | 454 | 3.0s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) |
| 601 | `selection_asbroadcaster` | 9 | 2.1s |  |
| 602 | `selection_handlers` | 27 | 2.2s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) |
| 603 | `set_interval` | 27 | 4.1s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 604 | `set_property_values/swf5` | 1743 | 1.0s |  |
| 605 | `set_property_values/swf6` | 1743 | 1.0s |  |
| 606 | `set_property_values/swf7` | 1743 | 1.0s |  |
| 607 | `set_target_2_swf5` | 13 | 1.7s |  |
| 608 | `set_target_2_swf6` | 13 | 1.6s |  |
| 609 | `set_target_2_swf7` | 13 | 0.9s |  |
| 610 | `set_variable_scope` | 58 | 2.0s |  |
| 611 | `shared_object` | 4 | 1.8s |  |
| 612 | `shared_object__reload` | 20 | 0.7s |  |
| 613 | `shared_object_deserialize_amf0_date_constructor_fallbacks` | 4 | 1.7s |  |
| 614 | `shared_object_deserialize_amf0_date_constructor_fallbacks__reload` | 23 | 0.8s |  |
| 615 | `shared_object_deserialize_amf0_date_lookup_without_date` | 5 | 1.6s |  |
| 616 | `shared_object_deserialize_amf0_date_lookup_without_date__reload` | 5 | 0.8s |  |
| 617 | `shared_object_deserialize_amf0_date_reference_limit` | 4 | 2.5s |  |
| 618 | `shared_object_deserialize_amf0_hidden_date_binding` | 5 | 1.6s |  |
| 619 | `shared_object_deserialize_amf0_native_date_constructor_declines` | 1 | 1.6s |  |
| 620 | `shared_object_deserialize_amf0_native_date_constructor_declines__reload` | 4 | 0.8s |  |
| 621 | `shared_object_deserialize_amf0_native_date_without_constructor` | 1 | 1.6s |  |
| 622 | `shared_object_deserialize_amf0_native_date_without_constructor__reload` | 4 | 0.8s |  |
| 623 | `shared_object_deserialize_amf0_strict_array_date_detection` | 4 | 1.7s |  |
| 624 | `shared_object_deserialize_amf0_strict_array_date_detection__reload` | 12 | 0.8s |  |
| 625 | `shared_object_deserialize_amf0_strict_array_date_fallback` | 12 | 1.7s |  |
| 626 | `shared_object_localhost_network` | 2 | 1.7s |  |
| 627 | `shared_object_members_swf5` | 32 | 1.6s |  |
| 628 | `shared_object_secure` | 20 | 1.7s |  |
| 629 | `shared_object_self_ref` | 1 | 1.5s |  |
| 630 | `shared_object_self_ref__reload` | 6 | 0.8s |  |
| 631 | `shared_object_serialize_amf0_xml_array_stringification_error` | 6 | 14.5s |  |
| 632 | `shared_object_serialize_amf0_xml_attribute_throw` | 5 | 2.2s |  |
| 633 | `shared_object_serialize_amf0_xml_stringification_error` | 6 | 2.1s |  |
| 634 | `shared_object_serialize_amf0_xml_stringification_error_persists` | 5 | 2.1s |  |
| 635 | `shared_object_serialize_typed_objects` | 1 | 2.1s |  |
| 636 | `shared_object_serialize_xml_node_unsupported` | 2 | 2.0s |  |
| 637 | `shared_object_serialize_xml_node_unsupported__reload` | 5 | 0.9s |  |
| 638 | `shared_stack` | 16 | 2.8s |  |
| 639 | `single_frame` | 1 | 2.2s |  |
| 640 | `slash_syntax` | 14 | 2.5s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 641 | `sound` | 628 | 2.6s | [87](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_CLASS_PLAN.md) |
| 642 | `sound_duration_position_props` | 290 | 2.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [88](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_DURATION_POSITION_PLAN.md) |
| 643 | `sound_getters` | 99 | 3.2s |  |
| 644 | `sound_gettransform_props` | 4 | 2.1s |  |
| 645 | `sound_id3` | 633 | 2.3s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [89](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_ID3_PLAN.md) |
| 646 | `sound_id3_prop` | 138 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [89](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_ID3_PLAN.md) |
| 647 | `sound_load_multiple_instances` | 19 | 22.6s |  |
| 648 | `sound_load_multiple_remote` | 6 | 2.1s |  |
| 649 | `sound_load_props` | 111 | 2.4s |  |
| 650 | `sound_load_start` | 6 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [90](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_LOADING_PLAN.md) |
| 651 | `sound_load_start_remote` | 1 | 2.1s |  |
| 652 | `sound_load_stops_when_dereferenced` | 0 | 2.2s |  |
| 653 | `sound_load_streaming_stop_remote` | 3 | 2.1s |  |
| 654 | `sound_mixed_attach_load` | 13 | 22.1s |  |
| 655 | `sound_multiple_load` | 1 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [90](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_LOADING_PLAN.md) |
| 656 | `sound_nested_clips` | 10 | 2.2s |  |
| 657 | `sound_owner_reference` | 12 | 2.1s |  |
| 658 | `sound_owner_tostring_fail` | 9 | 2.1s |  |
| 659 | `sound_props_swf5` | 68 | 2.1s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 660 | `sound_props_swf6` | 68 | 42.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 661 | `sound_setters` | 43 | 2.3s | [54](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INSTANCE_NAME_VS_VARIABLE_BINDING_PLAN.md) |
| 662 | `sound_start_load` | 0 | 2.6s |  |
| 663 | `sound_start_stop` | 44 | 25.9s |  |
| 664 | `sparse_array_truncation_non_canonical_keys` | 43 | 2.5s |  |
| 665 | `stage_display_state` | 16 | 2.1s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 666 | `stage_object_children` | 83 | 26.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 667 | `stage_object_enumerate` | 4 | 2.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 668 | `stage_object_properties` | 241 | 26.0s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 669 | `stage_object_properties_get_var` | 5 | 2.1s |  |
| 670 | `stage_object_properties_swf6` | 231 | 26.0s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 671 | `stage_property_representation` | 586 | 2.2s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 672 | `stage_scale_mode` | 39 | 25.5s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 673 | `strictequals_swf6` | 902 | 3.6s |  |
| 674 | `strictly_equals` | 7 | 2.1s |  |
| 675 | `string_coercion` | 117 | 2.5s | [93](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/string_coercion.md) |
| 676 | `string_methods` | 285 | 2.6s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 677 | `string_methods_negative_args` | 240 | 25.7s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 678 | `string_methods_swfv5` | 275 | 2.9s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 679 | `string_ops_swf6` | 95 | 2.2s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 680 | `string_paths_basic` | 4 | 2.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 681 | `string_paths_eval` | 4 | 2.2s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 682 | `string_paths_eval2` | 7 | 25.5s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 683 | `string_paths_hidden` | 54 | 2.3s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 684 | `string_paths_keyevents` | 0 | 2.1s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 685 | `string_paths_other` | 36 | 2.3s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 686 | `string_paths_reference_launder` | 2 | 2.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 687 | `string_paths_timer` | 0 | 2.1s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 688 | `string_paths_unload` | 1 | 2.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 689 | `string_paths_variable_alias` | 4 | 34.7s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 690 | `string_paths_variable_scopes` | 5 | 2.4s | [36](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENTERFRAME_DISPATCH_PLAN.md) [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 691 | `string_relational_compare` | 4 | 23.1s | [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) |
| 692 | `stylesheet` | 283 | 2.7s |  |
| 693 | `stylesheet_load` | 49 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 694 | `stylesheet_transform` | 750 | 2.7s |  |
| 695 | `super_edge_cases` | 39 | 2.0s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 696 | `swf4_actions_bool` | 96 | 1.9s |  |
| 697 | `swf4_actions_coercion_order` | 157 | 2.0s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 698 | `swf4_bool` | 4 | 1.8s |  |
| 699 | `swf4_function_calls` | 7 | 1.8s |  |
| 700 | `swf4_vars` | 25 | 1.9s |  |
| 701 | `swf5_encoding` | 3 | 1.8s |  |
| 702 | `swf5_global_funcs` | 232 | 1.9s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 703 | `swf5_no_closure` | 19 | 1.9s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 704 | `swf5_to_6_cross_call` | 29 | 2.1s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 705 | `swf5_xml_event_handler_context` | 2 | 22.8s | [97](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md) [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 706 | `swf6_case_insensitive` | 42 | 1.9s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 707 | `swf6_global_funcs` | 232 | 1.1s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 708 | `swf6_string_as_bool` | 15 | 1.9s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 709 | `swf6_to_5_cross_call` | 29 | 2.0s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 710 | `swf7_case_sensitive` | 44 | 1.1s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 711 | `swf7_global_funcs` | 232 | 1.1s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 712 | `system_capabilities_player_type` | 2 | 39.1s |  |
| 713 | `system_capabilities_player_type__air` | 2 | 25.8s |  |
| 714 | `tab_ordering_automatic_basic` | 92 | 2.7s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 715 | `tab_ordering_automatic_order_grid` | 21 | 2.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 716 | `tab_ordering_automatic_order_same_position` | 12 | 2.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 717 | `tab_ordering_children` | 208 | 2.5s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 718 | `tab_ordering_custom_basic` | 71 | 10.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 719 | `tab_ordering_custom_duplicate_index` | 22 | 2.7s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 720 | `tab_ordering_custom_i32_vs_u32` | 12 | 3.1s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 721 | `tab_ordering_custom_m1` | 29 | 2.6s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 722 | `tab_ordering_events` | 150 | 3.8s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 723 | `tab_ordering_events_mouse` | 65 | 3.5s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 724 | `tab_ordering_movieclip_enabled_default` | 462 | 3.3s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 725 | `tab_ordering_properties` | 293 | 2.8s | [100](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PROPERTIES_PLAN.md) |
| 726 | `tab_ordering_properties_tab_index_edge_case` | 4 | 2.5s |  |
| 727 | `tab_ordering_reverse` | 51 | 3.2s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 728 | `tab_ordering_tabbable` | 47 | 3.7s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 729 | `target_clip_removed` | 5 | 2.7s | [85](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SCRIPT_HALTING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 730 | `target_clip_swf5` | 2 | 2.6s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 731 | `target_clip_swf6` | 2 | 2.3s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 732 | `target_path` | 14 | 2.6s |  |
| 733 | `target_paths/swf4` | 818 | 32.6s |  |
| 734 | `tell_target` | 34 | 2.9s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 735 | `tell_target_invalid` | 5 | 2.9s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 736 | `tell_target_invalid_swf6` | 4 | 1.4s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 737 | `text_blocks_clicks` | 4 | 2.7s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 738 | `text_format` | 1146 | 2.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 739 | `text_format_display` | 21 | 2.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 740 | `text_format_font_max_length` | 2 | 2.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 741 | `text_format_get_text_extent_own` | 19 | 2.7s |  |
| 742 | `text_format_get_text_extent_undefined_width` | 10 | 2.5s |  |
| 743 | `text_format_prototype_lazy` | 35 | 43.8s |  |
| 744 | `text_format_rounding_swf7` | 840 | 2.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 745 | `text_format_rounding_swf8` | 840 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 746 | `textfield_asbroadcaster` | 14 | 3.2s |  |
| 747 | `textfield_background_color` | 11 | 3.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 748 | `textfield_border_color` | 11 | 2.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 749 | `textfield_cache_as_bitmap` | 1 | 3.2s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 750 | `textfield_get_text_format_args` | 269 | 2.9s |  |
| 751 | `textfield_maxchars` | 3 | 2.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 752 | `textfield_properties` | 44 | 2.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 753 | `textfield_props_swf5` | 175 | 2.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 754 | `textfield_props_swf6` | 210 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 755 | `textfield_props_swf7` | 210 | 1.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 756 | `textfield_props_swf8` | 210 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 757 | `textfield_set_text_format_args` | 232 | 2.9s |  |
| 758 | `textfield_set_text_format_text_change` | 37 | 2.6s |  |
| 759 | `textfield_text` | 7 | 2.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 760 | `textfield_variable` | 81 | 26.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 761 | `textsnapshot_available_text` | 20 | 2.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 762 | `textsnapshot_findtext` | 44 | 3.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 763 | `textsnapshot_gettext` | 55 | 2.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 764 | `textsnapshot_props_swf5` | 56 | 2.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 765 | `textsnapshot_props_swf6` | 56 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 766 | `textsnapshot_text_order` | 1 | 2.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 767 | `this_scoping` | 52 | 26.9s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 768 | `this_swf5` | 41 | 2.5s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 769 | `this_swf6` | 41 | 2.2s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 770 | `this_swf7` | 41 | 1.3s | [105](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/this_swf7.md) |
| 771 | `timeline_function_def` | 7 | 26.8s |  |
| 772 | `timeout` | 0 | 37.6s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 773 | `timer_run_actions` | 18 | 1.6s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 774 | `timer_tie_order` | 56 | 1.8s |  |
| 775 | `trace` | 8 | 1.5s |  |
| 776 | `transform` | 70 | 2.0s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 777 | `try_catch_finally` | 118 | 1.6s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 778 | `try_catch_stack` | 16 | 1.5s | [108](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_STACK_PLAN.md) |
| 779 | `try_finally_simple` | 16 | 1.4s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 780 | `typeof` | 22 | 1.6s |  |
| 781 | `typeof_globals` | 7 | 1.5s |  |
| 782 | `uncaught_exception` | 1 | 1.4s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 783 | `uncaught_exception_bubbled` | 1 | 1.4s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 784 | `undefined_to_string_swf6` | 4 | 1.5s |  |
| 785 | `unescape` | 43 | 1.5s |  |
| 786 | `unload` | 52 | 20.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 787 | `unload_clip_event` | 4 | 20.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 788 | `unload_movie_no_target` | 4 | 1.9s |  |
| 789 | `unload_movie_removed_clip` | 5 | 1.6s |  |
| 790 | `unload_nested_child` | 5 | 20.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 791 | `unloadmovie` | 4 | 1.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 792 | `unloadmovie_method` | 3 | 1.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 793 | `unloadmovienum` | 13 | 1.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 794 | `use_hand_cursor` | 8 | 1.5s |  |
| 795 | `variable_args` | 5 | 1.7s |  |
| 796 | `video_prototype_lazy` | 21 | 1.8s |  |
| 797 | `video_prototype_lazy_swf6_child` | 8 | 1.7s |  |
| 798 | `video_width_height` | 19 | 24.7s |  |
| 799 | `virtual_property_recursion_double_swf6` | 11 | 1.5s |  |
| 800 | `virtual_property_recursion_double_swf7` | 523 | 36.5s |  |
| 801 | `virtual_property_recursion_scope` | 11 | 1.7s |  |
| 802 | `virtual_property_recursion_swf6` | 6 | 1.6s |  |
| 803 | `virtual_property_recursion_swf7` | 262 | 1.6s |  |
| 804 | `waitforframe` | 7 | 2.0s |  |
| 805 | `waitforframe2` | 16 | 1.6s |  |
| 806 | `watch` | 117 | 1.9s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 807 | `watch_infinite_recursion` | 1 | 1.6s |  |
| 808 | `watch_proto_recursion` | 1 | 1.6s |  |
| 809 | `watch_recursion_double_swf6` | 46 | 1.7s |  |
| 810 | `watch_recursion_double_swf7` | 3118 | 1.7s |  |
| 811 | `watch_recursion_swf6` | 18 | 1.6s |  |
| 812 | `watch_recursion_swf7` | 1042 | 1.0s |  |
| 813 | `watch_textfield` | 12 | 2.3s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 814 | `watch_virtual_property` | 60 | 1.7s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 815 | `watch_virtual_property_proto` | 2 | 19.9s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 816 | `with` | 46 | 1.6s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 817 | `with_return` | 2 | 1.6s |  |
| 818 | `with_variable_scopes` | 43 | 1.6s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 819 | `xml` | 15 | 1.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 820 | `xml_append_child` | 28 | 1.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 821 | `xml_append_child_with_parent` | 20 | 1.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 822 | `xml_attributes_read` | 4 | 1.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 823 | `xml_cdata` | 11 | 1.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 824 | `xml_child_nodes_edge_cases` | 4 | 1.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 825 | `xml_clone_expandos` | 19 | 1.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 826 | `xml_constructor_stored_ignore_white` | 6 | 1.6s |  |
| 827 | `xml_first_last_child` | 8 | 1.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 828 | `xml_getbytes` | 17 | 1.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 829 | `xml_has_child_nodes` | 3 | 27.2s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 830 | `xml_idmap` | 21 | 1.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 831 | `xml_ignore_comments` | 21 | 1.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 832 | `xml_ignore_white` | 34 | 1.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 833 | `xml_insert_before` | 20 | 2.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 834 | `xml_inspect_createmethods` | 15 | 1.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 835 | `xml_inspect_doctype` | 7 | 1.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 836 | `xml_inspect_parsexml` | 62 | 2.1s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 837 | `xml_inspect_xmldecl` | 7 | 1.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 838 | `xml_load` | 2 | 1.8s | [97](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md) [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 839 | `xml_namespaces` | 203 | 1.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 840 | `xml_parent_and_child` | 5 | 1.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 841 | `xml_remove_node` | 22 | 1.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 842 | `xml_reparenting` | 14 | 18.2s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 843 | `xml_siblings` | 10 | 1.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 844 | `xml_socket` | 8 | 1.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 845 | `xml_socket_close_in_handler` | 6 | 1.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 846 | `xml_socket_connect_null` | 12 | 18.4s |  |
| 847 | `xml_socket_on_data` | 7 | 1.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 848 | `xml_socket_segmented` | 29 | 0.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 849 | `xml_status_mismatched_tags` | 63 | 1.7s |  |
| 850 | `xml_stringification_error_stops_later_attribute_conversions` | 13 | 1.8s |  |
| 851 | `xml_stringify_utf16` | 4 | 1.9s |  |
| 852 | `xml_to_string` | 13 | 1.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 853 | `xml_to_string_comment` | 1 | 1.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 854 | `xml_unescaping` | 23 | 1.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 855 | `xmlnode_proto` | 1 | 1.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |

## Ruffle-Matched Tests

**8 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `asnative_instrument` | 172 | 172 | 1.8s |  |
| 2 | `edittext_onscroller` | 8 | 8 | 1.7s |  |
| 3 | `global_instance_decls` | 331 | 808 | 3.2s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 4 | `jump_to_header` | 1 | 1 | 23.2s |  |
| 5 | `movieclip_library_state_values` | 2 | 9 | 2.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 6 | `netstream_prototype_lazy` | 3 | 3 | 2.3s |  |
| 7 | `target_paths/swf5` | 654 | 654 | 1.4s |  |
| 8 | `target_paths/swf6` | 654 | 654 | 1.4s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**10 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `date` | 99.3% | 6289 | 6335 | 46 | [26](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DATE_PLAN.md) |
| 2 | `movieclip_hittest_shapeflag` | 98.8% | 334 | 338 | 4 | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [112](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/VECTOR_PATH_HITTEST_PLAN.md) |
| 3 | `bitmap_data_thorough/pixelDissolve` | 98.5% | 1351 | 1371 | 20 | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 4 | `unload_movie_removed_clip_targets` | 85.7% | 12 | 14 | 2 |  |
| 5 | `button_nested` | 84.2% | 16 | 19 | 3 |  |
| 6 | `xml_loaded` | 64.1% | 50 | 78 | 28 |  |
| 7 | `xml_prototype_lazy` | 62.5% | 5 | 8 | 3 |  |
| 8 | `text_field_movie_clip_loader_own_listeners` | 53.6% | 15 | 28 | 13 |  |
| 9 | `jump_to_unknown_tag` | 50.0% | 1 | 2 | 1 |  |
| 10 | `print_job_prototype_lazy` | 50.0% | 3 | 6 | 3 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**19 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `date` | 99.3% | 6289/6335 | 6335 | 6335 | [26](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DATE_PLAN.md) |
| 2 | `movieclip_hittest_shapeflag` | 98.8% | 334/338 | 338 | 338 | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [112](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/VECTOR_PATH_HITTEST_PLAN.md) |
| 3 | `bitmap_data_thorough/pixelDissolve` | 98.5% | 1351/1371 | 1371 | 1371 | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 4 | `unload_movie_removed_clip_targets` | 85.7% | 12/14 | 14 | 14 |  |
| 5 | `button_nested` | 84.2% | 16/19 | 19 | 19 |  |
| 6 | `xml_loaded` | 64.1% | 50/78 | 78 | 78 |  |
| 7 | `xml_prototype_lazy` | 62.5% | 5/8 | 8 | 8 |  |
| 8 | `text_field_movie_clip_loader_own_listeners` | 53.6% | 15/28 | 28 | 28 |  |
| 9 | `jump_to_unknown_tag` | 50.0% | 1/2 | 1 | 2 |  |
| 10 | `print_job_prototype_lazy` | 50.0% | 3/6 | 6 | 6 |  |
| 11 | `text_field_prototype_lazy` | 44.4% | 4/9 | 9 | 9 |  |
| 12 | `global_proto_decls` | 33.8% | 1543/4562 | 4512 | 4562 | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 13 | `sandbox_type_remote` | 33.3% | 1/3 | 2 | 3 | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 14 | `button_prototype_lazy` | 28.6% | 2/7 | 7 | 7 |  |
| 15 | `set_property_values/swf4` | 19.9% | 346/1743 | 1743 | 1571 |  |
| 16 | `globals_monkeypatch` | 16.0% | 49/306 | 222 | 306 |  |
| 17 | `lazy_prototype_primitive` | 14.0% | 6/43 | 43 | 43 |  |
| 18 | `global_proto_decls_delete` | 11.6% | 481/4158 | 4104 | 4158 | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 19 | `external_interface_monkeypatch` | 2.9% | 4/139 | 65 | 139 |  |

## Investigation Documents

| # | Document | Tests | Passing | Failing |
|---|----------|-------|---------|---------|
| 1 | [add2.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/add2.md) | 1 | 1 | 0 |
| 2 | [ARRAY_METHODS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) | 4 | 4 | 0 |
| 3 | [ASBROADCASTER_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASBROADCASTER_PLAN.md) | 1 | 1 | 0 |
| 4 | [ASNATIVE_ASNEW_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) | 2 | 2 | 0 |
| 5 | [ASSETNATIVEACCESSOR_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) | 2 | 2 | 0 |
| 6 | [BITMAP_DATA_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) | 17 | 17 | 0 |
| 7 | [BITMAP_DATA_THOROUGH_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) | 20 | 19 | 1 |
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
| 26 | [DATE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DATE_PLAN.md) | 1 | 0 | 1 |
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
| 49 | [GLOBALS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) | 31 | 28 | 3 |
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
| 110 | [UNCOVERED_SMALL_TESTS_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) | 16 | 15 | 1 |
| 111 | [UNLOAD_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) | 12 | 12 | 0 |
| 112 | [VECTOR_PATH_HITTEST_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/VECTOR_PATH_HITTEST_PLAN.md) | 1 | 0 | 1 |
| 113 | [WITH_SCOPE_GRADIENT_FILL_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_GRADIENT_FILL_PLAN.md) | 0 | 0 | 0 |
| 114 | [WITH_SCOPE_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) | 5 | 5 | 0 |
| 115 | [XML_PLAN.md](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) | 33 | 33 | 0 |
| | *(tests not in any document)* | 383 | 364 | 19 |
