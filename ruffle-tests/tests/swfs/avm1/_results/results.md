# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-20 09:47 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 49m 29s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 864 |
| Passing | **798** (92.4%) |
| Ruffle-matched | 7 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **805** (93.2%) |
| Failing | 59 |
| Total expected lines | 139323 |
| Matching lines | 127829 (91.8%) |
| Mismatched lines | 11494 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 59 | 100.0% |

## Passing Tests

**798 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `access_unnamed_shape` | 1 | 2.1s |  |
| 2 | `action_to_integer` | 28 | 3.2s |  |
| 3 | `add` | 28 | 1.2s |  |
| 4 | `add2` | 354 | 1.4s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/add2.md) |
| 5 | `add_property` | 15 | 1.4s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 6 | `add_swf4` | 28 | 0.4s |  |
| 7 | `add_swf5` | 28 | 0.4s |  |
| 8 | `allow_networking_import_assets` | 4 | 1.4s |  |
| 9 | `allow_networking_import_assets2` | 4 | 1.2s |  |
| 10 | `allow_networking_import_assets2__internal` | 4 | 0.9s |  |
| 11 | `allow_networking_import_assets2__none` | 0 | 0.9s |  |
| 12 | `allow_networking_import_assets__internal` | 4 | 1.0s |  |
| 13 | `allow_networking_import_assets__none` | 0 | 0.9s |  |
| 14 | `amf0_array_matrix` | 50 | 1.4s |  |
| 15 | `amf0_serde_suite` | 144 | 1.7s |  |
| 16 | `amf0_utf8_probe` | 14 | 1.4s |  |
| 17 | `amf_array_indices` | 32 | 1.3s |  |
| 18 | `amf_array_serialization` | 10 | 1.3s |  |
| 19 | `amf_serialize_typed_objects` | 6 | 1.5s |  |
| 20 | `amf_sharedobject_strict_array_serialization` | 3 | 1.3s |  |
| 21 | `amf_strict_array_serialization` | 7 | 1.3s |  |
| 22 | `amf_swf6_case_insensitive_typed_objects` | 6 | 1.3s |  |
| 23 | `amf_swf6_serialize_typed_objects` | 6 | 1.2s |  |
| 24 | `amf_swf8_case_sensitive_typed_objects` | 6 | 1.2s |  |
| 25 | `arguments` | 127 | 1.2s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 26 | `array_call_method` | 9 | 1.3s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 27 | `array_concat` | 98 | 1.8s |  |
| 28 | `array_constructor` | 53 | 1.8s |  |
| 29 | `array_enumerate` | 4 | 2.5s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 30 | `array_length` | 42 | 1.7s |  |
| 31 | `array_properties` | 36 | 1.6s |  |
| 32 | `array_prototyping` | 12 | 1.6s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 33 | `array_reverse` | 226 | 1.6s |  |
| 34 | `array_shift` | 216 | 1.7s |  |
| 35 | `array_slice` | 34 | 1.6s |  |
| 36 | `array_sort` | 161 | 2.7s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 37 | `array_sort_random` | 443 | 1.8s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 38 | `array_splice` | 207 | 1.8s |  |
| 39 | `array_trivial` | 209 | 1.7s |  |
| 40 | `array_truncation_non_canonical_keys` | 37 | 1.7s |  |
| 41 | `array_unshift` | 146 | 1.6s |  |
| 42 | `as1_constructor_v6` | 35 | 1.6s |  |
| 43 | `as1_constructor_v7` | 35 | 1.6s |  |
| 44 | `as2_oop` | 13 | 1.9s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 45 | `as2_super_and_this_v6` | 97 | 2.0s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 46 | `as2_super_and_this_v8` | 85 | 2.2s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 47 | `as2_super_via_manual_prototype` | 40 | 1.9s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 48 | `as_broadcaster` | 312 | 2.6s | [3](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASBROADCASTER_PLAN.md) |
| 49 | `as_set_prop_flags` | 79 | 1.7s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 50 | `as_set_prop_flags_version` | 31 | 1.6s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 51 | `as_set_prop_flags_version_swf5` | 1 | 1.6s |  |
| 52 | `as_set_prop_flags_version_swf6` | 1 | 1.6s |  |
| 53 | `as_set_prop_flags_version_swf7` | 1 | 0.6s |  |
| 54 | `as_set_prop_flags_version_swf8` | 1 | 1.5s |  |
| 55 | `as_set_prop_flags_version_swf9` | 1 | 0.6s |  |
| 56 | `as_setup_error` | 52 | 2.4s |  |
| 57 | `as_transformed_flag` | 20 | 3.5s |  |
| 58 | `asfunction` | 11 | 1.7s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) |
| 59 | `asnative` | 34 | 1.3s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) |
| 60 | `asnative_sweep` | 74 | 1.5s |  |
| 61 | `asnew` | 34 | 1.4s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) |
| 62 | `assetnative` | 81 | 1.4s |  |
| 63 | `assetnative_ids` | 10 | 1.3s |  |
| 64 | `assetnativeaccessor` | 81 | 1.4s | [5](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) |
| 65 | `assetnativeaccessor_ids` | 21 | 1.1s | [5](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) |
| 66 | `attach_movie` | 59 | 1.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 67 | `attach_movie_export_not_yet_run` | 2 | 20.8s |  |
| 68 | `attach_movie_stop` | 3 | 1.4s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 69 | `bad_placeobject_clipaction` | 2 | 1.3s |  |
| 70 | `bad_swf_tag_past_eof` | 0 | 1.2s |  |
| 71 | `bitand` | 1058 | 4.0s |  |
| 72 | `bitmap_data` | 1126 | 3.7s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 73 | `bitmap_data_colortransform` | 0 | 1.6s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 74 | `bitmap_data_compare` | 40 | 1.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 75 | `bitmap_data_copypixels` | 17 | 21.5s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 76 | `bitmap_data_draw_cliprect` | 13 | 1.5s |  |
| 77 | `bitmap_data_draw_return_value` | 9 | 1.3s |  |
| 78 | `bitmap_data_draw_string_target` | 40 | 1.3s |  |
| 79 | `bitmap_data_fillrect` | 0 | 1.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 80 | `bitmap_data_hittest` | 132 | 1.8s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 81 | `bitmap_data_max_size_swf10` | 12 | 1.3s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 82 | `bitmap_data_max_size_swf9` | 10 | 1.3s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 83 | `bitmap_data_noise` | 631 | 1.5s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 84 | `bitmap_data_perlinnoise` | 0 | 26.8s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 85 | `bitmap_data_pixeldissolve` | 1075 | 3.0s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 86 | `bitmap_data_pixeldissolve_image` | 0 | 25.3s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 87 | `bitmap_data_thorough/colorTransform` | 279 | 2.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 88 | `bitmap_data_thorough/compare` | 69 | 2.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 89 | `bitmap_data_thorough/constructor` | 313 | 2.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 90 | `bitmap_data_thorough/copyChannel` | 2715 | 2.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 91 | `bitmap_data_thorough/copyPixels` | 1203 | 2.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 92 | `bitmap_data_thorough/fillRect` | 342 | 2.0s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 93 | `bitmap_data_thorough/floodFill` | 867 | 2.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 94 | `bitmap_data_thorough/getColorBoundsRect` | 285 | 2.3s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 95 | `bitmap_data_thorough/getPixel` | 141 | 1.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 96 | `bitmap_data_thorough/getPixel32` | 141 | 1.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 97 | `bitmap_data_thorough/hitTest` | 519 | 2.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 98 | `bitmap_data_thorough/merge` | 1203 | 2.0s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 99 | `bitmap_data_thorough/noise` | 1518 | 2.0s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 100 | `bitmap_data_thorough/paletteMap` | 951 | 2.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 101 | `bitmap_data_thorough/perlinNoise` | 8481 | 2.5s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 102 | `bitmap_data_thorough/scroll` | 384 | 2.1s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 103 | `bitmap_data_thorough/setPixel` | 531 | 1.8s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 104 | `bitmap_data_thorough/setPixel32` | 531 | 1.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 105 | `bitmap_data_thorough/threshold` | 1308 | 2.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 106 | `bitmap_data_threshold` | 176 | 2.0s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 107 | `bitmap_filters` | 548 | 3.1s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [8](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTER_CLONE_PLAN.md) [9](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_MCFILTERS_PLAN.md) [10](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_PLAN.md) [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 108 | `bitmapdata_applyfilter_colormatrix` | 0 | 1.5s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 109 | `bitmapdata_channels` | 19 | 1.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 110 | `bitmapdata_copypixels_self` | 612 | 1.5s |  |
| 111 | `bitmapdata_custom_rectangle` | 42 | 1.5s |  |
| 112 | `bitmapdata_hittest_default_threshold` | 4 | 1.5s |  |
| 113 | `bitmapdata_hittest_threshold` | 6 | 2.6s |  |
| 114 | `bitmapdata_palettemap_values` | 19 | 1.9s |  |
| 115 | `bitor` | 1058 | 4.6s |  |
| 116 | `biturshift` | 14 | 1.4s |  |
| 117 | `biturshift_swf8` | 14 | 1.1s |  |
| 118 | `bitxor` | 1058 | 4.6s |  |
| 119 | `boxed_primitives` | 24 | 1.6s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 120 | `button_children` | 8 | 1.5s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 121 | `button_goto` | 4 | 1.7s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 122 | `button_key_events` | 14 | 2.0s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 123 | `button_key_events_special` | 45 | 3.5s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 124 | `button_keypress` | 3 | 1.7s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 125 | `button_keypress_vs_press` | 25 | 1.9s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 126 | `button_keypress_vs_tab` | 20 | 2.0s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 127 | `button_keypress_vs_textinput` | 4 | 2.2s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 128 | `button_order` | 2 | 1.5s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 129 | `button_properties_special_cases` | 22 | 1.9s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 130 | `button_v5` | 18 | 1.2s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 131 | `button_v6` | 18 | 0.5s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 132 | `call` | 62 | 25.6s | [16](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CALL_SEMANTICS_PLAN.md) |
| 133 | `call_method_empty_name` | 1 | 1.4s |  |
| 134 | `capabilities_resolution` | 8 | 25.0s |  |
| 135 | `catch_references_registers` | 2 | 1.4s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 136 | `click_block` | 5 | 25.4s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 137 | `clip_constructors` | 8 | 1.7s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 138 | `clip_event_propagation_order` | 17 | 19.2s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 139 | `clip_events` | 19 | 1.6s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 140 | `clone_sprite_edittext` | 94 | 1.3s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 141 | `clone_sprite_edittext_dynamic` | 86 | 1.3s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 142 | `clone_sprite_types` | 24 | 0.9s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 143 | `closure_scope` | 7 | 1.1s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 144 | `coerce_to_object_monkeypatch` | 129 | 18.7s | [109](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TYPE_COERCION_ADVANCED_PLAN.md) |
| 145 | `coerce_to_primitive_resolve` | 22 | 1.0s | [78](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PRIMITIVE_COERCION_ADDPROPERTY_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 146 | `color` | 57 | 1.2s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) [82](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_CXFORM_GPU_PLAN.md) [84](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_TRANSFORM_GPU_PLAN.md) |
| 147 | `color_transform` | 48 | 1.0s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 148 | `conflicting_instance_names` | 23 | 18.9s |  |
| 149 | `constructor_function` | 2 | 0.9s |  |
| 150 | `context_menu` | 128 | 1.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 151 | `context_menu_item` | 96 | 1.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 152 | `context_menu_swf6` | 14 | 0.9s |  |
| 153 | `create_empty_movie_clip` | 3 | 0.9s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 154 | `cross_movie_root` | 10 | 18.7s | [57](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_MULTI_SWF_PLAN.md) |
| 155 | `custom_clip_methods` | 4 | 1.1s | [25](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CUSTOM_CLIP_METHODS_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 156 | `default_names` | 52 | 1.1s | [27](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEFAULT_NAMES_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 157 | `define_font_glyph_table_order` | 0 | 23.3s |  |
| 158 | `define_font_glyph_table_overlap` | 0 | 0.4s |  |
| 159 | `define_function2` | 8 | 0.9s |  |
| 160 | `define_function2_preload` | 13 | 0.9s |  |
| 161 | `define_function2_preload_order` | 4 | 0.9s |  |
| 162 | `define_function_case_sensitive` | 2 | 0.9s |  |
| 163 | `define_local` | 27 | 0.9s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 164 | `define_local_with_paths` | 54 | 1.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 165 | `delete` | 3 | 1.1s |  |
| 166 | `delete2` | 74 | 3.7s |  |
| 167 | `depth_replacement_audio_unloading` | 3 | 1.5s | [28](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEPTH_REPLACEMENT_AUDIO_UNLOADING_PLAN.md) |
| 168 | `depth_replacement_referencing` | 1 | 1.4s |  |
| 169 | `device_font_spacing` | 91 | 19.8s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 170 | `displacement_map_filter_disposed_map` | 5 | 1.1s |  |
| 171 | `displacementmapfilter_mappoint_throw_error` | 13 | 1.0s | [30](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DISPLACEMENTMAPFILTER_PLAN.md) [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 172 | `display_object_properties` | 2 | 1.0s | [82](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_CXFORM_GPU_PLAN.md) [84](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_TRANSFORM_GPU_PLAN.md) |
| 173 | `divide_swf4` | 107 | 1.0s |  |
| 174 | `do_init_action` | 3 | 1.0s |  |
| 175 | `do_init_action_child` | 12 | 1.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 176 | `drag_drop` | 10 | 1.0s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 177 | `drag_over_from_outside` | 1 | 19.1s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 178 | `drag_over_without_startdrag` | 1 | 1.1s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 179 | `duplicate_movie_clip` | 20 | 1.0s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 180 | `duplicate_movie_clip_drawing` | 2 | 0.9s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 181 | `edittext_align` | 60 | 1.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 182 | `edittext_align_trailing_spaces_swf7` | 576 | 19.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 183 | `edittext_align_trailing_spaces_swf8` | 576 | 0.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 184 | `edittext_antialiastype` | 296 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 185 | `edittext_asfunction_case_insensitive` | 1 | 0.9s |  |
| 186 | `edittext_autosize` | 71 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 187 | `edittext_autosize_setter` | 20 | 1.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 188 | `edittext_bullet` | 30 | 1.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 189 | `edittext_default_format` | 221 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 190 | `edittext_default_format_empty` | 100 | 1.0s | [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 191 | `edittext_default_format_font_style` | 335 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 192 | `edittext_drag_select` | 9 | 19.2s | [34](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_DRAG_SELECT_PLAN.md) [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 193 | `edittext_focus_selection` | 2 | 0.9s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 194 | `edittext_font_size` | 45 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 195 | `edittext_hscroll` | 27 | 1.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 196 | `edittext_html_align_swf7` | 52 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 197 | `edittext_html_align_swf8` | 52 | 0.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 198 | `edittext_html_color` | 114 | 3.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 199 | `edittext_html_condensewhite_swf7` | 311 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 200 | `edittext_html_condensewhite_swf8` | 311 | 0.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 201 | `edittext_html_duplicate_attributes` | 247 | 1.5s |  |
| 202 | `edittext_html_entity` | 4 | 1.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 203 | `edittext_html_roundtrip` | 17 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 204 | `edittext_html_swf6` | 5377 | 3.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 205 | `edittext_html_swf7` | 5377 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 206 | `edittext_html_swf8` | 5377 | 0.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 207 | `edittext_ime_focus_lost` | 7 | 25.5s | [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 208 | `edittext_input` | 1 | 25.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 209 | `edittext_input_newlines` | 9 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 210 | `edittext_leading` | 9 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 211 | `edittext_letter_spacing` | 15 | 1.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 212 | `edittext_margins` | 25 | 1.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 213 | `edittext_newline_stripping` | 64 | 7.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 214 | `edittext_newlines` | 30 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 215 | `edittext_password` | 5 | 1.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 216 | `edittext_password_copy` | 4 | 1.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 217 | `edittext_paste_empty` | 2 | 1.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 218 | `edittext_place_caret` | 2 | 25.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 219 | `edittext_programmatic_focus` | 12 | 1.4s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 220 | `edittext_restrict` | 191 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 221 | `edittext_restrict_paste` | 5 | 1.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 222 | `edittext_scroll` | 54 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 223 | `edittext_set_text_same` | 70 | 1.9s |  |
| 224 | `edittext_set_text_same_after_edits` | 98 | 1.7s |  |
| 225 | `edittext_stylesheet` | 325 | 27.6s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [29](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEVICE_FONT_RENDERING_PLAN.md) [35](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_STYLESHEET_REMAINING_PLAN.md) [95](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STYLESHEET_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 226 | `edittext_tab_focus` | 13 | 26.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 227 | `edittext_tab_stops` | 60 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 228 | `edittext_tag_indent` | 31 | 26.1s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [29](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEVICE_FONT_RENDERING_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 229 | `edittext_text_height_leading` | 20 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 230 | `edittext_underline` | 40 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 231 | `edittext_width_height` | 103 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 232 | `empty_movieclip_can_attach_movies` | 11 | 1.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 233 | `enumerate` | 64 | 1.6s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 234 | `equals` | 32 | 1.6s |  |
| 235 | `equals2_swf5` | 926 | 3.4s |  |
| 236 | `equals2_swf6` | 926 | 0.5s |  |
| 237 | `equals2_swf7` | 926 | 0.5s |  |
| 238 | `equals_swf4` | 665 | 2.4s |  |
| 239 | `equals_swf4_alt` | 32 | 0.5s |  |
| 240 | `equals_swf5` | 32 | 0.5s |  |
| 241 | `error` | 58 | 1.5s |  |
| 242 | `escape` | 14 | 1.4s |  |
| 243 | `execution_order1` | 5 | 1.7s |  |
| 244 | `execution_order2` | 7 | 1.8s |  |
| 245 | `execution_order3` | 4 | 1.6s |  |
| 246 | `execution_order4` | 12 | 2.0s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 247 | `export_assets` | 3 | 1.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 248 | `extends_chain` | 134 | 2.2s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 249 | `extends_native_type` | 11 | 1.6s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 250 | `external_interface` | 84 | 1.7s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 251 | `external_interface_escapexml` | 26 | 2.5s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 252 | `external_interface_jsquotestring` | 21 | 1.0s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 253 | `external_interface_toas_basic` | 354 | 1.6s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 254 | `external_interface_toxml_array` | 25 | 1.0s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 255 | `external_interface_toxml_basic` | 179 | 1.1s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 256 | `external_interface_unescapexml` | 40 | 1.0s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 257 | `file_reference_browse_cancel` | 21 | 1.0s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 258 | `file_reference_download_cancel` | 7 | 1.0s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 259 | `file_reference_download_httperror_dns_error` | 13 | 1.0s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 260 | `file_reference_download_httperror_status_code` | 23 | 0.9s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 261 | `file_reference_download_success` | 34 | 1.0s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 262 | `file_reference_list_asbroadcaster` | 9 | 0.9s |  |
| 263 | `file_reference_list_browse_cancel` | 4 | 0.9s |  |
| 264 | `file_reference_list_browse_invalid_filters` | 36 | 1.2s |  |
| 265 | `file_reference_list_browse_select` | 7 | 0.9s |  |
| 266 | `file_reference_listeners_per_instance` | 20 | 1.0s |  |
| 267 | `file_reference_upload_httperror_dns_error` | 18 | 0.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 268 | `file_reference_upload_httperror_status_code` | 23 | 0.9s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 269 | `file_reference_upload_request` | 158 | 1.0s |  |
| 270 | `file_reference_upload_success` | 23 | 1.0s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 271 | `focus_keyboard_press` | 60 | 1.3s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 272 | `focus_mouse` | 45 | 1.1s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 273 | `focus_mouse_focusable` | 8 | 19.6s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 274 | `focus_mouse_rollout` | 4 | 1.1s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 275 | `focus_remove` | 33 | 19.3s |  |
| 276 | `focus_root_movie` | 2 | 26.4s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 277 | `focus_visibility_change` | 45 | 1.6s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 278 | `focusrect_focuslost` | 4 | 1.6s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 279 | `focusrect_mouse_swf8` | 0 | 2.6s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) |
| 280 | `focusrect_mouse_swf9` | 0 | 0.8s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) |
| 281 | `focusrect_property_swf5` | 1237 | 2.1s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 282 | `focusrect_property_swf6` | 1237 | 1.4s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 283 | `focusrect_property_swf7` | 1237 | 0.7s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 284 | `focusrect_swf5` | 6 | 28.5s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 285 | `focusrect_swf6` | 42 | 2.0s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 286 | `form_loader_encoding_1` | 1 | 1.5s |  |
| 287 | `form_loader_encoding_2` | 3 | 1.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 288 | `form_loader_encoding_3` | 3 | 1.5s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 289 | `form_loader_encoding_4` | 3 | 1.5s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 290 | `frame_size_translated_negative` | 21 | 1.6s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) |
| 291 | `frame_size_translated_positive` | 21 | 25.7s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) |
| 292 | `function_as_function` | 35 | 1.5s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) |
| 293 | `function_base_clip` | 8 | 1.6s |  |
| 294 | `function_base_clip_readded` | 11 | 25.4s |  |
| 295 | `function_base_clip_removed` | 25 | 1.7s |  |
| 296 | `function_suppress_and_preload` | 28 | 25.2s |  |
| 297 | `funky_function_calls` | 56 | 1.6s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) |
| 298 | `get_bytes_total` | 4 | 25.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 299 | `get_variable_in_scope` | 29 | 1.5s |  |
| 300 | `getproperty` | 28 | 1.5s |  |
| 301 | `getproperty_swf4` | 28 | 0.5s |  |
| 302 | `getproperty_swf5` | 28 | 0.5s |  |
| 303 | `gettextextent` | 56 | 1.7s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 304 | `geturl` | 7 | 26.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 305 | `geturl_opcode_target_normalize` | 45 | 26.6s |  |
| 306 | `geturl_target_normalize` | 89 | 25.0s |  |
| 307 | `global_array` | 3 | 1.4s |  |
| 308 | `global_is_bare` | 7 | 1.4s |  |
| 309 | `global_swf5_6_7_8_9` | 1145 | 25.9s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 310 | `global_swf6_7_8` | 15 | 2.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 311 | `globals_swf5` | 304 | 1.8s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 312 | `globals_swf6` | 304 | 0.5s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 313 | `globals_swf7` | 304 | 0.5s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 314 | `globals_swf8` | 304 | 1.1s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 315 | `goto_advance1` | 6 | 1.5s |  |
| 316 | `goto_advance2` | 2 | 1.6s |  |
| 317 | `goto_both_ways1` | 3 | 1.6s |  |
| 318 | `goto_both_ways2` | 3 | 24.8s |  |
| 319 | `goto_execution_order` | 2 | 1.5s |  |
| 320 | `goto_execution_order2` | 2 | 1.6s |  |
| 321 | `goto_frame` | 12 | 1.9s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 322 | `goto_frame2` | 44 | 25.8s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 323 | `goto_frame_number` | 3 | 25.7s |  |
| 324 | `goto_label` | 17 | 25.9s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 325 | `goto_methods` | 40 | 1.7s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 326 | `goto_rewind1` | 1 | 1.5s |  |
| 327 | `goto_rewind2` | 3 | 1.5s |  |
| 328 | `goto_rewind3` | 2 | 1.6s |  |
| 329 | `goto_rewind_movieclip_replace` | 7 | 25.9s |  |
| 330 | `greater_swf6` | 1175 | 4.3s |  |
| 331 | `greater_swf7` | 1175 | 2.4s |  |
| 332 | `greaterthan_swf5` | 1 | 1.3s |  |
| 333 | `greaterthan_swf8` | 1 | 1.3s |  |
| 334 | `has_own_property` | 32 | 1.3s |  |
| 335 | `hitarea_lazy_getter` | 6 | 1.5s |  |
| 336 | `hitarea_remove_owner_drag` | 10 | 1.5s |  |
| 337 | `hitarea_remove_sibling` | 4 | 1.4s |  |
| 338 | `hitarea_sweep` | 33 | 26.9s |  |
| 339 | `hittest_lockroot` | 15 | 1.6s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 340 | `hittest_morph` | 70 | 1.5s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [64](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MORPH_INTERPOLATION_PLAN.md) |
| 341 | `hittest_morph_input` | 1 | 1.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 342 | `hittest_winding_rule` | 12 | 1.6s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 343 | `html_text_img_numeric_attributes` | 3 | 1.3s |  |
| 344 | `html_text_img_parsing_swf5` | 517 | 1.7s |  |
| 345 | `html_text_img_parsing_swf6` | 517 | 0.4s |  |
| 346 | `html_text_img_parsing_swf7` | 517 | 1.6s |  |
| 347 | `html_text_img_parsing_swf8` | 517 | 0.4s |  |
| 348 | `infinite_recursion_function` | 4 | 1.3s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 349 | `infinite_recursion_function_in_setter` | 131 | 1.3s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 350 | `infinite_recursion_virtual_property` | 67 | 1.2s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 351 | `init_array_invalid` | 4 | 24.8s |  |
| 352 | `init_object_invalid` | 4 | 0.2s |  |
| 353 | `init_object_order` | 15 | 1.5s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 354 | `input_dead_keys_windows` | 15 | 1.7s | [53](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INPUT_DEAD_KEYS_PLAN.md) |
| 355 | `instanceof_coercions` | 88 | 1.9s | [109](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TYPE_COERCION_ADVANCED_PLAN.md) |
| 356 | `interface_implements_op` | 47 | 2.1s | [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 357 | `is_finite` | 49 | 1.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 358 | `is_finite_swf6` | 49 | 0.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 359 | `is_prototype_of` | 89 | 1.4s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 360 | `issue_1086` | 1 | 1.5s |  |
| 361 | `issue_1104` | 2 | 3.4s | [36](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENTERFRAME_DISPATCH_PLAN.md) |
| 362 | `issue_1671` | 0 | 1.0s |  |
| 363 | `issue_1906` | 4 | 1.0s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 364 | `issue_2030` | 4 | 0.9s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 365 | `issue_2084` | 16 | 1.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 366 | `issue_2166` | 9 | 0.9s |  |
| 367 | `issue_2870` | 3 | 1.1s | [57](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_MULTI_SWF_PLAN.md) |
| 368 | `issue_3169` | 2 | 1.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 369 | `issue_3446` | 1 | 0.9s |  |
| 370 | `issue_3522` | 2 | 1.0s |  |
| 371 | `issue_4377` | 2 | 0.9s |  |
| 372 | `issue_710` | 4 | 0.9s |  |
| 373 | `issue_768` | 3 | 0.9s | [55](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/issue_768.md) |
| 374 | `issue_9327` | 2 | 1.0s |  |
| 375 | `issue_9885` | 2 | 1.0s |  |
| 376 | `key_isToggled` | 9 | 0.9s |  |
| 377 | `lazy_prototype_shared` | 8 | 1.0s |  |
| 378 | `lessthan` | 41 | 0.9s |  |
| 379 | `lessthan2_swf5` | 1226 | 2.4s |  |
| 380 | `lessthan2_swf6` | 1226 | 0.3s |  |
| 381 | `lessthan2_swf7` | 1226 | 0.3s |  |
| 382 | `lessthan_swf4` | 902 | 1.8s |  |
| 383 | `lessthan_swf4_alt` | 41 | 0.3s |  |
| 384 | `lessthan_swf5` | 41 | 0.3s |  |
| 385 | `load_cancel_via_removemovieclip` | 4 | 1.0s |  |
| 386 | `load_cancel_via_unloadclip` | 3 | 1.0s |  |
| 387 | `load_cancel_via_unloadmovie` | 5 | 2.5s |  |
| 388 | `load_vars` | 35 | 3.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 389 | `loadmovie` | 2 | 1.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 390 | `loadmovie_fail` | 2 | 1.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 391 | `loadmovie_flashvars` | 4 | 1.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 392 | `loadmovie_method` | 2 | 1.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 393 | `loadmovie_registerclass` | 30 | 1.8s | [24](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CROSS_MOVIE_EXPORT_ISOLATION_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 394 | `loadmovie_replace_root` | 6 | 1.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 395 | `loadmovie_var_persistence` | 8 | 1.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) |
| 396 | `loadmovienum` | 3 | 1.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 397 | `loadmovienum_cross_version_prototype` | 9 | 1.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) |
| 398 | `loadvariables` | 2 | 1.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 399 | `loadvariables2` | 8 | 22.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 400 | `loadvariables_method` | 7 | 21.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 401 | `loadvariablesnum` | 2 | 1.5s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 402 | `loadvars_tostring` | 5 | 1.3s |  |
| 403 | `local_connection_hidden_date_constructor` | 1 | 1.4s |  |
| 404 | `local_to_global` | 49 | 1.1s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 405 | `localconnection` | 579 | 2.4s | [61](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/LOCALCONNECTION_PLAN.md) [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 406 | `localconnection_array_constructor_failure` | 10 | 1.4s |  |
| 407 | `localconnection_array_constructor_null` | 7 | 1.5s |  |
| 408 | `localconnection_array_constructor_throws` | 8 | 1.3s |  |
| 409 | `localconnection_properties` | 8 | 3.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 410 | `localconnection_reference_identity` | 5 | 1.8s |  |
| 411 | `localconnection_serialize_function_array_elements` | 20 | 1.6s |  |
| 412 | `localconnection_serialize_inherited_array_indices` | 12 | 1.5s |  |
| 413 | `localconnection_serialize_inherited_throwing_getter` | 5 | 1.5s |  |
| 414 | `localconnection_serialize_sparse_array_getters` | 26 | 1.6s |  |
| 415 | `localconnection_serialize_undefined_array_elements` | 24 | 1.5s |  |
| 416 | `localconnection_top_level` | 7 | 26.3s |  |
| 417 | `localconnection_xml` | 14 | 1.6s |  |
| 418 | `localconnection_xml_reference_receive_cache` | 3 | 1.5s |  |
| 419 | `localconnection_xml_unavailable` | 23 | 1.6s |  |
| 420 | `lock_root` | 1 | 1.6s |  |
| 421 | `logical_ops_swf4` | 90 | 1.5s |  |
| 422 | `logical_ops_swf8` | 108 | 1.3s |  |
| 423 | `looping` | 6 | 1.5s |  |
| 424 | `looping_child_swf32` | 141 | 27.5s |  |
| 425 | `looping_child_swf5` | 141 | 2.0s |  |
| 426 | `looping_child_swf9` | 141 | 0.7s |  |
| 427 | `looping_real_1_declared_1` | 1 | 1.5s |  |
| 428 | `looping_real_1_declared_2` | 1 | 0.5s |  |
| 429 | `looping_real_2_declared_1` | 5 | 0.5s |  |
| 430 | `looping_real_2_declared_2` | 5 | 2.9s |  |
| 431 | `malformed_actions/constant_pool_overlong` | 2 | 0.9s |  |
| 432 | `malformed_actions/constant_pool_overspill` | 11 | 0.9s |  |
| 433 | `malformed_actions/push_overspill` | 4 | 1.4s |  |
| 434 | `mask_reapply` | 0 | 19.5s | [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 435 | `mask_with_drawing` | 0 | 1.0s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 436 | `math_min_max` | 101 | 1.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 437 | `math_swf6` | 530 | 20.0s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 438 | `math_swf7` | 530 | 0.3s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 439 | `math_swf8` | 530 | 0.3s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 440 | `matrix` | 810 | 2.2s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 441 | `mcl_as_broadcaster` | 12 | 1.0s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 442 | `mcl_events_swf_version` | 232 | 1.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 443 | `mcl_getprogress` | 30 | 20.0s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 444 | `mcl_loadclip` | 189 | 1.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 445 | `mcl_loadclip_properties` | 6 | 1.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 446 | `mcl_loadclip_replace_root` | 1 | 1.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 447 | `mcl_mislabeled_target` | 7 | 1.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 448 | `mcl_replace_root_swf7_to_swf5` | 57 | 1.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 449 | `mcl_replace_root_swf7_to_swf6` | 57 | 0.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 450 | `mcl_target_gif87a` | 7 | 1.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 451 | `mcl_target_gif89a` | 7 | 0.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 452 | `mcl_target_jpg` | 7 | 0.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 453 | `mcl_target_png` | 7 | 0.9s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 454 | `mcl_unloadclip` | 6 | 1.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 455 | `mouse_events` | 8 | 20.1s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 456 | `mouse_events_visible_enabled` | 12 | 1.3s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 457 | `mouse_hover_events_while_dragging` | 1 | 1.1s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 458 | `mouse_listeners` | 67 | 1.0s |  |
| 459 | `mouse_pos` | 665 | 21.8s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 460 | `mouse_pos_with_scale_factor` | 260 | 20.7s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 461 | `mouse_wheel_enabled` | 2 | 1.2s |  |
| 462 | `movieclip_begin_gradient_fill` | 0 | 21.6s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) |
| 463 | `movieclip_blend_mode_property` | 35 | 1.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 464 | `movieclip_create_text_field` | 90 | 21.1s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 465 | `movieclip_default_state` | 69 | 1.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 466 | `movieclip_depth_methods` | 98 | 1.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 467 | `movieclip_focusenabled` | 99 | 1.3s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 468 | `movieclip_get_instance_at_depth` | 28 | 1.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 469 | `movieclip_getbounds` | 191 | 1.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 470 | `movieclip_gettextsnapshot` | 112 | 1.5s | [48](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GETTEXTSNAPSHOT_CONSTRUCTOR_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 471 | `movieclip_hittest` | 92 | 1.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 472 | `movieclip_in_removed_button` | 4 | 21.2s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 473 | `movieclip_init_object` | 5 | 1.4s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 474 | `movieclip_invalid_get_bounds_1` | 75 | 2.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 475 | `movieclip_invalid_get_bounds_2` | 75 | 1.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 476 | `movieclip_invalid_get_bounds_3` | 13 | 1.7s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 477 | `movieclip_invalid_get_bounds_4` | 13 | 1.5s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 478 | `movieclip_invalid_get_bounds_5` | 11 | 1.6s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 479 | `movieclip_invalid_get_bounds_6` | 10 | 22.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 480 | `movieclip_invalid_get_bounds_7` | 10 | 22.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 481 | `movieclip_invalid_get_bounds_8` | 11 | 1.6s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 482 | `movieclip_line_gradient_style` | 0 | 1.7s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) |
| 483 | `movieclip_lockroot` | 29 | 1.6s | [62](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOCKROOT_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 484 | `movieclip_methods_with_loaded_image` | 4 | 21.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 485 | `movieclip_name_from_timeline` | 13 | 1.1s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 486 | `movieclip_onconstruct` | 20 | 1.7s |  |
| 487 | `movieclip_prototype_extension` | 5 | 1.2s |  |
| 488 | `movieclip_setmask` | 14 | 20.8s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 489 | `movieclip_state_values` | 114 | 2.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 490 | `moviecliploader_flashvars` | 4 | 1.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 491 | `mutable_this` | 18 | 1.2s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 492 | `named_shapes` | 14 | 21.0s |  |
| 493 | `nan_scale` | 9 | 1.3s |  |
| 494 | `native_double_construct` | 12 | 1.3s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 495 | `native_objects_swf6` | 115 | 2.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 496 | `native_objects_swf7` | 115 | 0.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 497 | `native_objects_swf8` | 115 | 0.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 498 | `native_subclasses` | 191 | 1.6s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 499 | `nested_textfields_in_buttons` | 0 | 1.4s |  |
| 500 | `netconnection_close` | 39 | 1.4s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [70](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETCONNECTION_PLAN.md) |
| 501 | `netconnection_deserialize_amf0/malformed_xml` | 14 | 1.3s |  |
| 502 | `netconnection_deserialize_amf0/unsupported_value` | 8 | 1.5s |  |
| 503 | `netconnection_deserialize_strict_array_undefined` | 17 | 1.4s |  |
| 504 | `netconnection_send_remote` | 50 | 1.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [70](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETCONNECTION_PLAN.md) |
| 505 | `netconnection_serialize_arrays` | 6 | 1.3s |  |
| 506 | `netconnection_serialize_top_level_primitives` | 6 | 1.3s |  |
| 507 | `netstream_play_flv` | 21 | 2.1s | [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [71](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_IMAGE_PLAN.md) |
| 508 | `netstream_play_flv_screen` | 0 | 41.0s | [20](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md) [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [72](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_SCREEN_RENDERING_PLAN.md) |
| 509 | `netstream_seek_flv` | 25 | 1.9s | [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 510 | `new_class_prototype_getter` | 6 | 1.4s |  |
| 511 | `new_method_wrap` | 4 | 24.5s |  |
| 512 | `new_object_enumerate` | 7 | 1.4s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 513 | `new_object_wrap` | 4 | 1.4s |  |
| 514 | `o` | 3 | 1.4s |  |
| 515 | `object_constructor` | 33 | 1.4s |  |
| 516 | `object_function` | 32 | 1.4s |  |
| 517 | `object_properties` | 31 | 1.6s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 518 | `object_prototypes` | 74 | 1.5s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 519 | `object_resolve` | 38 | 1.6s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 520 | `object_string_coerce_swf5` | 62 | 1.5s | [73](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/object_string_coerce.md) |
| 521 | `object_string_coerce_swf6` | 68 | 1.5s | [73](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/object_string_coerce.md) |
| 522 | `on_construct` | 25 | 1.7s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [20](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 523 | `parse_float` | 74 | 1.5s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 524 | `parse_int` | 64 | 24.9s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 525 | `path_string` | 301 | 1.7s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 526 | `place_and_lookup` | 30 | 1.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 527 | `placeobject_all_event_flags` | 10 | 1.9s |  |
| 528 | `placeobject_occupied_depth` | 6 | 1.7s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 529 | `point` | 329 | 2.4s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 530 | `primitive_instanceof` | 37 | 1.4s |  |
| 531 | `primitive_type_globals` | 557 | 1.6s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 532 | `printjob_props_swf5` | 45 | 1.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 533 | `printjob_props_swf6` | 45 | 1.1s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 534 | `printjob_props_swf7` | 45 | 3.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 535 | `property_invalid_base_clip` | 35 | 2.0s |  |
| 536 | `prototype_delete` | 12 | 3.0s |  |
| 537 | `prototype_enumerate` | 5 | 1.0s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 538 | `prototype_properties` | 17 | 0.9s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 539 | `rectangle` | 629 | 2.0s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 540 | `recursive_prototypes` | 0 | 0.9s |  |
| 541 | `register_and_init_order` | 231 | 1.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 542 | `register_class` | 66 | 1.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 543 | `register_class_return_value` | 16 | 1.1s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 544 | `register_class_swf6` | 37 | 1.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 545 | `register_class_with_sound` | 11 | 1.1s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [87](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_CLASS_PLAN.md) |
| 546 | `register_globals_across_frames` | 15 | 0.9s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 547 | `register_underflow` | 26 | 0.9s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 548 | `remove_different_level` | 3 | 0.9s |  |
| 549 | `remove_movie_clip` | 29 | 1.1s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 550 | `removed_base_clip_tell_target` | 1 | 1.0s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 551 | `removed_clip_function_scope` | 12 | 1.1s |  |
| 552 | `removed_clip_halts_script` | 15 | 16.0s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [85](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SCRIPT_HALTING_PLAN.md) |
| 553 | `removed_target_clip_scope` | 35 | 1.2s | [16](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CALL_SEMANTICS_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 554 | `resolve_different_root` | 2 | 1.1s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 555 | `rewind_depth` | 30 | 15.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 556 | `root_button_mode` | 10 | 15.0s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 557 | `root_global_parent` | 6 | 1.1s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 558 | `root_onload` | 1 | 0.9s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 559 | `root_onload_loaded_level` | 4 | 1.1s |  |
| 560 | `sandbox_type_local_file` | 1 | 15.1s |  |
| 561 | `sandbox_type_local_network` | 1 | 0.7s |  |
| 562 | `selection` | 454 | 1.2s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) |
| 563 | `selection_asbroadcaster` | 9 | 0.9s |  |
| 564 | `selection_handlers` | 27 | 15.6s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) |
| 565 | `set_interval` | 27 | 1.0s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 566 | `set_property_values/swf5` | 1743 | 0.9s |  |
| 567 | `set_property_values/swf6` | 1743 | 0.3s |  |
| 568 | `set_property_values/swf7` | 1743 | 0.4s |  |
| 569 | `set_target_2_swf5` | 13 | 1.1s |  |
| 570 | `set_target_2_swf6` | 13 | 1.0s |  |
| 571 | `set_target_2_swf7` | 13 | 0.3s |  |
| 572 | `set_variable_scope` | 58 | 1.0s |  |
| 573 | `shared_object_deserialize_amf0_date_constructor_fallbacks` | 4 | 1.1s |  |
| 574 | `shared_object_deserialize_amf0_date_lookup_without_date` | 5 | 1.0s |  |
| 575 | `shared_object_deserialize_amf0_native_date_constructor_declines` | 1 | 1.0s |  |
| 576 | `shared_object_deserialize_amf0_native_date_without_constructor` | 1 | 1.0s |  |
| 577 | `shared_object_deserialize_amf0_strict_array_date_detection` | 4 | 1.0s |  |
| 578 | `shared_object_members_swf5` | 32 | 1.0s |  |
| 579 | `shared_object_secure` | 20 | 1.0s |  |
| 580 | `shared_object_self_ref` | 1 | 0.8s |  |
| 581 | `shared_object_serialize_amf0_xml_attribute_throw` | 5 | 1.0s |  |
| 582 | `shared_object_serialize_typed_objects` | 1 | 2.6s |  |
| 583 | `shared_object_serialize_xml_node_unsupported` | 2 | 3.8s |  |
| 584 | `shared_stack` | 16 | 1.7s |  |
| 585 | `single_frame` | 1 | 1.2s |  |
| 586 | `slash_syntax` | 14 | 1.3s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 587 | `sound` | 628 | 1.6s | [87](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_CLASS_PLAN.md) |
| 588 | `sound_duration_position_props` | 290 | 1.4s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [88](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_DURATION_POSITION_PLAN.md) |
| 589 | `sound_getters` | 99 | 1.3s |  |
| 590 | `sound_gettransform_props` | 4 | 1.3s |  |
| 591 | `sound_id3` | 633 | 1.5s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [89](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_ID3_PLAN.md) |
| 592 | `sound_id3_prop` | 138 | 1.4s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [89](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_ID3_PLAN.md) |
| 593 | `sound_load_multiple_instances` | 19 | 24.8s |  |
| 594 | `sound_load_multiple_remote` | 6 | 1.4s |  |
| 595 | `sound_load_props` | 111 | 1.4s |  |
| 596 | `sound_load_start` | 6 | 1.3s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [90](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_LOADING_PLAN.md) |
| 597 | `sound_load_start_remote` | 1 | 1.3s |  |
| 598 | `sound_load_stops_when_dereferenced` | 0 | 1.3s |  |
| 599 | `sound_load_streaming_stop_remote` | 3 | 1.2s |  |
| 600 | `sound_mixed_attach_load` | 13 | 24.8s |  |
| 601 | `sound_multiple_load` | 1 | 1.3s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [90](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_LOADING_PLAN.md) |
| 602 | `sound_nested_clips` | 10 | 1.4s |  |
| 603 | `sound_owner_reference` | 12 | 1.1s |  |
| 604 | `sound_owner_tostring_fail` | 9 | 1.3s |  |
| 605 | `sound_props_swf5` | 68 | 1.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 606 | `sound_props_swf6` | 68 | 1.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 607 | `sound_setters` | 43 | 1.4s | [54](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INSTANCE_NAME_VS_VARIABLE_BINDING_PLAN.md) |
| 608 | `sound_start_load` | 0 | 1.3s |  |
| 609 | `sound_start_stop` | 44 | 24.0s |  |
| 610 | `sparse_array_truncation_non_canonical_keys` | 43 | 1.5s |  |
| 611 | `stage_display_state` | 16 | 1.6s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 612 | `stage_object_children` | 83 | 1.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 613 | `stage_object_enumerate` | 4 | 1.7s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 614 | `stage_object_properties` | 241 | 18.0s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 615 | `stage_object_properties_get_var` | 5 | 1.0s |  |
| 616 | `stage_object_properties_swf6` | 231 | 1.4s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 617 | `stage_property_representation` | 586 | 1.1s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 618 | `stage_scale_mode` | 39 | 16.9s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 619 | `strictequals_swf6` | 902 | 2.5s |  |
| 620 | `strictly_equals` | 7 | 1.1s |  |
| 621 | `string_coercion` | 117 | 1.4s | [93](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/string_coercion.md) |
| 622 | `string_methods` | 285 | 1.3s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 623 | `string_methods_negative_args` | 240 | 17.6s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 624 | `string_methods_swfv5` | 275 | 1.5s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 625 | `string_ops_swf6` | 95 | 1.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 626 | `string_paths_basic` | 4 | 1.0s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 627 | `string_paths_eval` | 4 | 1.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 628 | `string_paths_eval2` | 7 | 1.2s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 629 | `string_paths_hidden` | 54 | 1.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 630 | `string_paths_keyevents` | 0 | 1.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 631 | `string_paths_other` | 36 | 1.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 632 | `string_paths_reference_launder` | 2 | 1.2s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 633 | `string_paths_timer` | 0 | 1.0s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 634 | `string_paths_unload` | 1 | 1.0s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 635 | `string_paths_variable_alias` | 4 | 1.0s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 636 | `string_paths_variable_scopes` | 5 | 1.1s | [36](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENTERFRAME_DISPATCH_PLAN.md) [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 637 | `string_relational_compare` | 4 | 1.0s | [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) |
| 638 | `stylesheet` | 283 | 1.6s |  |
| 639 | `stylesheet_load` | 49 | 1.2s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 640 | `stylesheet_transform` | 750 | 3.0s |  |
| 641 | `super_edge_cases` | 39 | 1.4s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 642 | `swf4_actions_bool` | 96 | 1.7s |  |
| 643 | `swf4_actions_coercion_order` | 157 | 2.5s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 644 | `swf4_bool` | 4 | 1.2s |  |
| 645 | `swf4_function_calls` | 7 | 1.4s |  |
| 646 | `swf4_vars` | 25 | 1.3s |  |
| 647 | `swf5_encoding` | 3 | 1.2s |  |
| 648 | `swf5_global_funcs` | 232 | 1.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 649 | `swf5_no_closure` | 19 | 1.4s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 650 | `swf5_to_6_cross_call` | 29 | 1.4s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 651 | `swf5_xml_event_handler_context` | 2 | 1.4s | [97](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md) [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 652 | `swf6_case_insensitive` | 42 | 1.2s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 653 | `swf6_global_funcs` | 232 | 0.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 654 | `swf6_string_as_bool` | 15 | 1.2s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 655 | `swf6_to_5_cross_call` | 29 | 1.3s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 656 | `swf7_case_sensitive` | 44 | 0.4s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 657 | `swf7_global_funcs` | 232 | 0.5s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 658 | `tab_ordering_automatic_basic` | 92 | 1.6s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 659 | `tab_ordering_automatic_order_grid` | 21 | 1.3s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 660 | `tab_ordering_automatic_order_same_position` | 12 | 1.3s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 661 | `tab_ordering_children` | 208 | 1.6s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 662 | `tab_ordering_custom_basic` | 71 | 1.5s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 663 | `tab_ordering_custom_duplicate_index` | 22 | 1.4s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 664 | `tab_ordering_custom_i32_vs_u32` | 12 | 3.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 665 | `tab_ordering_custom_m1` | 29 | 1.2s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 666 | `tab_ordering_events` | 150 | 2.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 667 | `tab_ordering_events_mouse` | 65 | 2.2s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 668 | `tab_ordering_movieclip_enabled_default` | 462 | 1.5s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 669 | `tab_ordering_properties` | 293 | 1.6s | [100](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PROPERTIES_PLAN.md) |
| 670 | `tab_ordering_properties_tab_index_edge_case` | 4 | 1.1s |  |
| 671 | `tab_ordering_reverse` | 51 | 1.1s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 672 | `tab_ordering_tabbable` | 47 | 1.1s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 673 | `target_clip_removed` | 5 | 1.0s | [85](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SCRIPT_HALTING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 674 | `target_clip_swf5` | 2 | 0.9s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 675 | `target_clip_swf6` | 2 | 0.7s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 676 | `target_path` | 14 | 0.9s |  |
| 677 | `target_paths/swf4` | 818 | 2.0s |  |
| 678 | `tell_target` | 34 | 1.1s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 679 | `tell_target_invalid` | 5 | 18.8s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 680 | `tell_target_invalid_swf6` | 4 | 0.3s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 681 | `text_blocks_clicks` | 4 | 1.0s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 682 | `text_format` | 1146 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 683 | `text_format_display` | 21 | 0.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 684 | `text_format_font_max_length` | 2 | 0.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 685 | `text_format_get_text_extent_own` | 19 | 1.0s |  |
| 686 | `text_format_get_text_extent_undefined_width` | 10 | 0.9s |  |
| 687 | `text_format_prototype_lazy` | 35 | 1.1s |  |
| 688 | `text_format_rounding_swf7` | 840 | 1.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 689 | `text_format_rounding_swf8` | 840 | 0.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 690 | `textfield_asbroadcaster` | 14 | 0.9s |  |
| 691 | `textfield_background_color` | 11 | 2.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 692 | `textfield_border_color` | 11 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 693 | `textfield_cache_as_bitmap` | 1 | 3.2s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 694 | `textfield_get_text_format_args` | 269 | 2.8s |  |
| 695 | `textfield_maxchars` | 3 | 1.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 696 | `textfield_properties` | 44 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 697 | `textfield_props_swf5` | 175 | 1.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 698 | `textfield_props_swf6` | 210 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 699 | `textfield_props_swf7` | 210 | 0.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 700 | `textfield_props_swf8` | 210 | 0.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 701 | `textfield_set_text_format_args` | 232 | 1.7s |  |
| 702 | `textfield_set_text_format_text_change` | 37 | 1.6s |  |
| 703 | `textfield_text` | 7 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 704 | `textfield_variable` | 81 | 22.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 705 | `textsnapshot_available_text` | 20 | 1.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 706 | `textsnapshot_findtext` | 44 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 707 | `textsnapshot_gettext` | 55 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 708 | `textsnapshot_props_swf5` | 56 | 1.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 709 | `textsnapshot_props_swf6` | 56 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 710 | `textsnapshot_text_order` | 1 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 711 | `this_scoping` | 52 | 1.4s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 712 | `this_swf5` | 41 | 1.2s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 713 | `this_swf6` | 41 | 1.0s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 714 | `this_swf7` | 41 | 0.4s | [105](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/this_swf7.md) |
| 715 | `timeline_function_def` | 7 | 1.8s |  |
| 716 | `timeout` | 0 | 6.2s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 717 | `timer_run_actions` | 18 | 0.7s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 718 | `timer_tie_order` | 56 | 0.7s |  |
| 719 | `trace` | 8 | 3.4s |  |
| 720 | `transform` | 70 | 1.3s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 721 | `try_catch_finally` | 118 | 0.6s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 722 | `try_catch_stack` | 16 | 1.0s | [108](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_STACK_PLAN.md) |
| 723 | `try_finally_simple` | 16 | 1.4s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 724 | `typeof` | 22 | 1.5s |  |
| 725 | `typeof_globals` | 7 | 0.4s |  |
| 726 | `uncaught_exception` | 1 | 0.4s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 727 | `uncaught_exception_bubbled` | 1 | 0.6s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 728 | `undefined_to_string_swf6` | 4 | 0.6s |  |
| 729 | `unescape` | 43 | 0.5s |  |
| 730 | `unload` | 52 | 0.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 731 | `unload_clip_event` | 4 | 0.4s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 732 | `unload_movie_no_target` | 4 | 0.8s |  |
| 733 | `unload_movie_removed_clip` | 5 | 0.7s |  |
| 734 | `unload_nested_child` | 5 | 0.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 735 | `unloadmovie` | 4 | 0.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 736 | `unloadmovie_method` | 3 | 0.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 737 | `unloadmovienum` | 13 | 0.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 738 | `use_hand_cursor` | 8 | 0.4s |  |
| 739 | `variable_args` | 5 | 0.6s |  |
| 740 | `video_prototype_lazy` | 21 | 0.5s |  |
| 741 | `video_prototype_lazy_swf6_child` | 8 | 0.4s |  |
| 742 | `video_width_height` | 19 | 0.4s |  |
| 743 | `virtual_property_recursion_double_swf6` | 11 | 0.5s |  |
| 744 | `virtual_property_recursion_double_swf7` | 523 | 0.8s |  |
| 745 | `virtual_property_recursion_scope` | 11 | 0.4s |  |
| 746 | `virtual_property_recursion_swf6` | 6 | 3.1s |  |
| 747 | `virtual_property_recursion_swf7` | 262 | 0.9s |  |
| 748 | `waitforframe` | 7 | 1.1s |  |
| 749 | `waitforframe2` | 16 | 1.4s |  |
| 750 | `watch` | 117 | 1.2s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 751 | `watch_infinite_recursion` | 1 | 0.9s |  |
| 752 | `watch_proto_recursion` | 1 | 0.9s |  |
| 753 | `watch_recursion_double_swf6` | 46 | 1.0s |  |
| 754 | `watch_recursion_double_swf7` | 3118 | 1.0s |  |
| 755 | `watch_recursion_swf6` | 18 | 0.9s |  |
| 756 | `watch_recursion_swf7` | 1042 | 0.4s |  |
| 757 | `watch_textfield` | 12 | 1.0s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 758 | `watch_virtual_property` | 60 | 0.9s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 759 | `watch_virtual_property_proto` | 2 | 1.0s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 760 | `with` | 46 | 1.0s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 761 | `with_return` | 2 | 0.9s |  |
| 762 | `with_variable_scopes` | 43 | 1.0s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 763 | `xml` | 15 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 764 | `xml_append_child` | 28 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 765 | `xml_append_child_with_parent` | 20 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 766 | `xml_attributes_read` | 4 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 767 | `xml_cdata` | 11 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 768 | `xml_child_nodes_edge_cases` | 4 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 769 | `xml_clone_expandos` | 19 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 770 | `xml_constructor_stored_ignore_white` | 6 | 0.9s |  |
| 771 | `xml_first_last_child` | 8 | 0.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 772 | `xml_getbytes` | 17 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 773 | `xml_has_child_nodes` | 3 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 774 | `xml_idmap` | 21 | 2.5s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 775 | `xml_ignore_comments` | 21 | 1.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 776 | `xml_ignore_white` | 34 | 1.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 777 | `xml_insert_before` | 20 | 1.3s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 778 | `xml_inspect_createmethods` | 15 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 779 | `xml_inspect_doctype` | 7 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 780 | `xml_inspect_parsexml` | 62 | 1.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 781 | `xml_inspect_xmldecl` | 7 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 782 | `xml_load` | 2 | 0.9s | [97](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md) [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 783 | `xml_namespaces` | 203 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 784 | `xml_parent_and_child` | 5 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 785 | `xml_remove_node` | 22 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 786 | `xml_reparenting` | 14 | 1.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 787 | `xml_siblings` | 10 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 788 | `xml_socket` | 8 | 1.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 789 | `xml_socket_close_in_handler` | 6 | 1.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 790 | `xml_socket_connect_null` | 12 | 20.5s |  |
| 791 | `xml_socket_on_data` | 7 | 1.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 792 | `xml_socket_segmented` | 29 | 0.1s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 793 | `xml_status_mismatched_tags` | 63 | 0.9s |  |
| 794 | `xml_stringify_utf16` | 4 | 1.0s |  |
| 795 | `xml_to_string` | 13 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 796 | `xml_to_string_comment` | 1 | 0.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 797 | `xml_unescaping` | 23 | 1.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 798 | `xmlnode_proto` | 1 | 1.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |

## Ruffle-Matched Tests

**7 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `asnative_instrument` | 172 | 172 | 1.3s |  |
| 2 | `edittext_onscroller` | 8 | 8 | 1.4s |  |
| 3 | `global_instance_decls` | 719 | 808 | 1.9s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 4 | `movieclip_library_state_values` | 2 | 9 | 1.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 5 | `netstream_prototype_lazy` | 3 | 3 | 1.7s |  |
| 6 | `target_paths/swf5` | 654 | 654 | 0.3s |  |
| 7 | `target_paths/swf6` | 654 | 654 | 0.3s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**29 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `date` | 99.3% | 6289 | 6335 | 46 | [26](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DATE_PLAN.md) |
| 2 | `movieclip_hittest_shapeflag` | 98.8% | 334 | 338 | 4 | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [112](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/VECTOR_PATH_HITTEST_PLAN.md) |
| 3 | `bitmap_data_thorough/pixelDissolve` | 98.5% | 1351 | 1371 | 20 | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 4 | `localconnection_serialize_xml_node_array` | 92.3% | 12 | 13 | 1 |  |
| 5 | `netconnection_deserialize_amf0/array_constructor_unavailable` | 90.9% | 20 | 22 | 2 |  |
| 6 | `localconnection_deserialize_amf0_date_constructor_throwing_callback` | 87.5% | 7 | 8 | 1 |  |
| 7 | `netconnection_serialize_xml_node` | 87.5% | 7 | 8 | 1 |  |
| 8 | `unload_movie_removed_clip_targets` | 85.7% | 12 | 14 | 2 |  |
| 9 | `button_nested` | 84.2% | 16 | 19 | 3 |  |
| 10 | `localconnection_serialize_top_level_array_references` | 80.0% | 8 | 10 | 2 |  |
| 11 | `netconnection_deserialize_amf0/ecma_array_length` | 80.0% | 8 | 10 | 2 |  |
| 12 | `localconnection_xml_reference_slot_behavior` | 79.1% | 34 | 43 | 9 |  |
| 13 | `shared_object` | 75.0% | 3 | 4 | 1 |  |
| 14 | `xml_stringification_error_stops_later_attribute_conversions` | 69.2% | 9 | 13 | 4 |  |
| 15 | `localconnection_serialize_deep_prototype_error` | 66.7% | 4 | 6 | 2 |  |
| 16 | `localconnection_sibling_reference_state` | 66.7% | 4 | 6 | 2 |  |
| 17 | `netconnection_serialize_strict_array_xml_stringification_error` | 66.7% | 8 | 12 | 4 |  |
| 18 | `shared_object_serialize_amf0_xml_array_stringification_error` | 66.7% | 4 | 6 | 2 |  |
| 19 | `shared_object_serialize_amf0_xml_stringification_error` | 66.7% | 4 | 6 | 2 |  |
| 20 | `xml_loaded` | 64.1% | 50 | 78 | 28 |  |
| 21 | `xml_prototype_lazy` | 62.5% | 5 | 8 | 3 |  |
| 22 | `localconnection_shared_reference_table` | 60.0% | 9 | 15 | 6 |  |
| 23 | `shared_object_deserialize_amf0_hidden_date_binding` | 60.0% | 3 | 5 | 2 |  |
| 24 | `shared_object_serialize_amf0_xml_stringification_error_persists` | 60.0% | 3 | 5 | 2 |  |
| 25 | `localconnection_deserialize_amf0_date_native_constructor` | 57.1% | 4 | 7 | 3 |  |
| 26 | `text_field_movie_clip_loader_own_listeners` | 53.6% | 15 | 28 | 13 |  |
| 27 | `file_reference_download_cancel_request` | 50.0% | 7 | 14 | 7 |  |
| 28 | `print_job_prototype_lazy` | 50.0% | 3 | 6 | 3 |  |
| 29 | `system_capabilities_player_type` | 50.0% | 1 | 2 | 1 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**59 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `date` | 99.3% | 6289/6335 | 6335 | 6335 | [26](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DATE_PLAN.md) |
| 2 | `movieclip_hittest_shapeflag` | 98.8% | 334/338 | 338 | 338 | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [112](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/VECTOR_PATH_HITTEST_PLAN.md) |
| 3 | `bitmap_data_thorough/pixelDissolve` | 98.5% | 1351/1371 | 1371 | 1371 | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 4 | `localconnection_serialize_xml_node_array` | 92.3% | 12/13 | 13 | 13 |  |
| 5 | `netconnection_deserialize_amf0/array_constructor_unavailable` | 90.9% | 20/22 | 22 | 22 |  |
| 6 | `localconnection_deserialize_amf0_date_constructor_throwing_callback` | 87.5% | 7/8 | 8 | 8 |  |
| 7 | `netconnection_serialize_xml_node` | 87.5% | 7/8 | 8 | 8 |  |
| 8 | `unload_movie_removed_clip_targets` | 85.7% | 12/14 | 14 | 14 |  |
| 9 | `button_nested` | 84.2% | 16/19 | 19 | 19 |  |
| 10 | `localconnection_serialize_top_level_array_references` | 80.0% | 8/10 | 10 | 10 |  |
| 11 | `netconnection_deserialize_amf0/ecma_array_length` | 80.0% | 8/10 | 10 | 10 |  |
| 12 | `localconnection_xml_reference_slot_behavior` | 79.1% | 34/43 | 43 | 43 |  |
| 13 | `shared_object` | 75.0% | 3/4 | 4 | 4 |  |
| 14 | `xml_stringification_error_stops_later_attribute_conversions` | 69.2% | 9/13 | 13 | 13 |  |
| 15 | `localconnection_serialize_deep_prototype_error` | 66.7% | 4/6 | 6 | 6 |  |
| 16 | `localconnection_sibling_reference_state` | 66.7% | 4/6 | 6 | 6 |  |
| 17 | `netconnection_serialize_strict_array_xml_stringification_error` | 66.7% | 8/12 | 12 | 12 |  |
| 18 | `shared_object_serialize_amf0_xml_array_stringification_error` | 66.7% | 4/6 | 6 | 6 |  |
| 19 | `shared_object_serialize_amf0_xml_stringification_error` | 66.7% | 4/6 | 6 | 6 |  |
| 20 | `xml_loaded` | 64.1% | 50/78 | 78 | 78 |  |
| 21 | `xml_prototype_lazy` | 62.5% | 5/8 | 8 | 8 |  |
| 22 | `localconnection_shared_reference_table` | 60.0% | 9/15 | 15 | 15 |  |
| 23 | `shared_object_deserialize_amf0_hidden_date_binding` | 60.0% | 3/5 | 5 | 5 |  |
| 24 | `shared_object_serialize_amf0_xml_stringification_error_persists` | 60.0% | 3/5 | 5 | 5 |  |
| 25 | `localconnection_deserialize_amf0_date_native_constructor` | 57.1% | 4/7 | 7 | 7 |  |
| 26 | `text_field_movie_clip_loader_own_listeners` | 53.6% | 15/28 | 28 | 28 |  |
| 27 | `file_reference_download_cancel_request` | 50.0% | 7/14 | 11 | 14 |  |
| 28 | `print_job_prototype_lazy` | 50.0% | 3/6 | 6 | 6 |  |
| 29 | `system_capabilities_player_type` | 50.0% | 1/2 | 1 | 2 |  |
| 30 | `displacementmapfilter_components` | 48.0% | 24/50 | 50 | 50 |  |
| 31 | `text_field_prototype_lazy` | 44.4% | 4/9 | 9 | 9 |  |
| 32 | `netconnection_deserialize_amf0/date_xml_edge_cases` | 42.9% | 27/63 | 63 | 62 |  |
| 33 | `localconnection_serialize_strict_array_xml_stringification_error` | 34.6% | 9/26 | 26 | 26 |  |
| 34 | `global_proto_decls` | 33.8% | 1543/4562 | 4512 | 4562 | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 35 | `localconnection_serialize_xml_node` | 33.3% | 2/6 | 6 | 6 |  |
| 36 | `sandbox_type_remote` | 33.3% | 1/3 | 1 | 3 | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 37 | `button_prototype_lazy` | 28.6% | 2/7 | 7 | 7 |  |
| 38 | `localconnection_deserialize_amf0_date_constructor_throws` | 25.0% | 3/12 | 7 | 12 |  |
| 39 | `file_reference_post_data` | 23.1% | 3/13 | 13 | 13 |  |
| 40 | `netconnection_deserialize_amf0/constructor_probe` | 20.6% | 13/63 | 61 | 63 |  |
| 41 | `localconnection_deserialize_amf0_date_mutating_global_getter` | 20.0% | 2/10 | 7 | 10 |  |
| 42 | `set_property_values/swf4` | 19.9% | 346/1743 | 1743 | 1571 |  |
| 43 | `netconnection_deserialize_amf0/date_constructor_throws` | 18.4% | 9/49 | 42 | 49 |  |
| 44 | `globals_monkeypatch` | 16.0% | 49/306 | 222 | 306 |  |
| 45 | `bitmapdata_generatefilterrect` | 15.4% | 8/52 | 52 | 52 |  |
| 46 | `allow_networking__none` | 15.2% | 14/92 | 92 | 81 |  |
| 47 | `localconnection_deserialize_date_invalid_binding` | 14.3% | 2/14 | 4 | 14 |  |
| 48 | `netconnection_serialize_argument_order` | 14.3% | 2/14 | 10 | 14 |  |
| 49 | `lazy_prototype_primitive` | 14.0% | 6/43 | 43 | 43 |  |
| 50 | `localconnection_deserialize_amf0_constructor_probe` | 12.3% | 7/57 | 55 | 57 |  |
| 51 | `allow_networking` | 11.8% | 16/136 | 92 | 136 |  |
| 52 | `global_proto_decls_delete` | 11.6% | 481/4158 | 4104 | 4158 | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 53 | `localconnection_deserialize_amf0_date_argument_order` | 10.0% | 3/30 | 16 | 30 |  |
| 54 | `shared_object_deserialize_amf0_strict_array_date_fallback` | 8.3% | 1/12 | 5 | 12 |  |
| 55 | `file_reference_download_request` | 7.7% | 6/78 | 43 | 78 |  |
| 56 | `allow_networking__internal` | 6.2% | 8/130 | 92 | 130 |  |
| 57 | `external_interface_monkeypatch` | 2.9% | 4/139 | 65 | 139 |  |
| 58 | `shared_object_deserialize_amf0_date_reference_limit` | 0.0% | 0/4 | 4 | 4 |  |
| 59 | `shared_object_localhost_network` | 0.0% | 0/2 | 0 | 2 |  |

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
| | *(tests not in any document)* | 365 | 307 | 58 |
