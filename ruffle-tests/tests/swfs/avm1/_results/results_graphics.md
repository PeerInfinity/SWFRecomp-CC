# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-23 23:04 UTC

**Git SHA**: `12953aa24a`

**Run Duration**: 105m 1s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 882 |
| Passing | **823** (93.3%) |
| Ruffle-matched | 8 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **831** (94.2%) |
| Failing | 51 |
| Total expected lines | 139752 |
| Matching lines | 128968 (92.3%) |
| Mismatched lines | 10784 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 51 | 100.0% |

## Passing Tests

**823 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `access_unnamed_shape` | 1 | 42.3s |  |
| 2 | `action_to_integer` | 28 | 2.5s |  |
| 3 | `add` | 28 | 2.4s |  |
| 4 | `add2` | 354 | 2.6s | [1](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/add2.md) |
| 5 | `add_property` | 15 | 2.4s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 6 | `add_swf4` | 28 | 1.3s |  |
| 7 | `add_swf5` | 28 | 1.3s |  |
| 8 | `allow_networking` | 136 | 29.0s |  |
| 9 | `allow_networking__internal` | 126 | 27.1s |  |
| 10 | `allow_networking__none` | 81 | 27.1s |  |
| 11 | `allow_networking_import_assets` | 4 | 2.5s |  |
| 12 | `allow_networking_import_assets2` | 4 | 2.3s |  |
| 13 | `allow_networking_import_assets2__internal` | 4 | 2.1s |  |
| 14 | `allow_networking_import_assets2__none` | 0 | 2.1s |  |
| 15 | `allow_networking_import_assets__internal` | 4 | 2.1s |  |
| 16 | `allow_networking_import_assets__none` | 0 | 2.1s |  |
| 17 | `amf0_array_matrix` | 50 | 2.5s |  |
| 18 | `amf0_serde_suite` | 144 | 2.9s |  |
| 19 | `amf0_utf8_probe` | 14 | 2.5s |  |
| 20 | `amf_array_indices` | 32 | 2.5s |  |
| 21 | `amf_array_serialization` | 10 | 2.5s |  |
| 22 | `amf_serialize_typed_objects` | 6 | 2.8s |  |
| 23 | `amf_sharedobject_strict_array_serialization` | 3 | 2.5s |  |
| 24 | `amf_strict_array_serialization` | 7 | 2.5s |  |
| 25 | `amf_swf6_case_insensitive_typed_objects` | 6 | 2.4s |  |
| 26 | `amf_swf6_serialize_typed_objects` | 6 | 2.4s |  |
| 27 | `amf_swf8_case_sensitive_typed_objects` | 6 | 2.4s |  |
| 28 | `arguments` | 127 | 2.4s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 29 | `array_call_method` | 9 | 2.4s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 30 | `array_concat` | 98 | 2.4s |  |
| 31 | `array_constructor` | 53 | 33.1s |  |
| 32 | `array_enumerate` | 4 | 1.7s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 33 | `array_length` | 42 | 1.8s |  |
| 34 | `array_properties` | 36 | 1.7s |  |
| 35 | `array_prototyping` | 12 | 1.7s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 36 | `array_reverse` | 226 | 1.8s |  |
| 37 | `array_shift` | 216 | 1.8s |  |
| 38 | `array_slice` | 34 | 1.8s |  |
| 39 | `array_sort` | 161 | 2.4s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 40 | `array_sort_random` | 443 | 1.8s | [2](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ARRAY_METHODS_PLAN.md) |
| 41 | `array_splice` | 207 | 1.9s |  |
| 42 | `array_trivial` | 209 | 1.8s |  |
| 43 | `array_truncation_non_canonical_keys` | 37 | 1.8s |  |
| 44 | `array_unshift` | 146 | 1.8s |  |
| 45 | `as1_constructor_v6` | 35 | 1.8s |  |
| 46 | `as1_constructor_v7` | 35 | 1.8s |  |
| 47 | `as2_oop` | 13 | 2.0s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 48 | `as2_super_and_this_v6` | 97 | 2.0s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 49 | `as2_super_and_this_v8` | 85 | 1.7s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 50 | `as2_super_via_manual_prototype` | 40 | 2.0s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 51 | `as_broadcaster` | 312 | 2.4s | [3](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASBROADCASTER_PLAN.md) |
| 52 | `as_set_prop_flags` | 79 | 1.8s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 53 | `as_set_prop_flags_version` | 31 | 1.7s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 54 | `as_set_prop_flags_version_swf5` | 1 | 1.8s |  |
| 55 | `as_set_prop_flags_version_swf6` | 1 | 1.7s |  |
| 56 | `as_set_prop_flags_version_swf7` | 1 | 1.0s |  |
| 57 | `as_set_prop_flags_version_swf8` | 1 | 1.7s |  |
| 58 | `as_set_prop_flags_version_swf9` | 1 | 1.1s |  |
| 59 | `as_setup_error` | 52 | 1.9s |  |
| 60 | `as_transformed_flag` | 20 | 21.6s |  |
| 61 | `asfunction` | 11 | 35.9s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) |
| 62 | `asnative` | 34 | 2.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) |
| 63 | `asnative_sweep` | 74 | 2.8s |  |
| 64 | `asnew` | 34 | 26.9s | [4](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASNATIVE_ASNEW_PLAN.md) |
| 65 | `assetnative` | 81 | 2.8s |  |
| 66 | `assetnative_ids` | 10 | 2.6s |  |
| 67 | `assetnativeaccessor` | 81 | 2.8s | [5](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) |
| 68 | `assetnativeaccessor_ids` | 21 | 2.7s | [5](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md) |
| 69 | `attach_movie` | 59 | 3.4s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 70 | `attach_movie_export_not_yet_run` | 2 | 28.3s |  |
| 71 | `attach_movie_stop` | 3 | 28.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 72 | `bad_placeobject_clipaction` | 2 | 2.8s |  |
| 73 | `bad_swf_tag_past_eof` | 0 | 2.7s |  |
| 74 | `bitand` | 1058 | 6.4s |  |
| 75 | `bitmap_data` | 1126 | 5.9s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 76 | `bitmap_data_colortransform` | 0 | 33.5s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 77 | `bitmap_data_compare` | 40 | 3.0s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 78 | `bitmap_data_copypixels` | 17 | 29.8s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 79 | `bitmap_data_draw_cliprect` | 13 | 29.4s |  |
| 80 | `bitmap_data_draw_return_value` | 9 | 7.2s |  |
| 81 | `bitmap_data_draw_string_target` | 40 | 2.9s |  |
| 82 | `bitmap_data_fillrect` | 0 | 3.2s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 83 | `bitmap_data_hittest` | 132 | 3.6s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 84 | `bitmap_data_max_size_swf10` | 12 | 2.9s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 85 | `bitmap_data_max_size_swf9` | 10 | 2.9s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 86 | `bitmap_data_noise` | 631 | 3.0s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 87 | `bitmap_data_perlinnoise` | 0 | 31.2s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 88 | `bitmap_data_pixeldissolve` | 1075 | 4.4s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 89 | `bitmap_data_pixeldissolve_image` | 0 | 31.0s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 90 | `bitmap_data_thorough/colorTransform` | 279 | 37.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 91 | `bitmap_data_thorough/compare` | 69 | 3.3s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 92 | `bitmap_data_thorough/constructor` | 313 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 93 | `bitmap_data_thorough/copyChannel` | 2715 | 3.4s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 94 | `bitmap_data_thorough/copyPixels` | 1203 | 3.3s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 95 | `bitmap_data_thorough/fillRect` | 342 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 96 | `bitmap_data_thorough/floodFill` | 867 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 97 | `bitmap_data_thorough/getColorBoundsRect` | 285 | 3.4s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 98 | `bitmap_data_thorough/getPixel` | 141 | 3.0s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 99 | `bitmap_data_thorough/getPixel32` | 141 | 3.0s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 100 | `bitmap_data_thorough/hitTest` | 519 | 3.3s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 101 | `bitmap_data_thorough/merge` | 1203 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 102 | `bitmap_data_thorough/noise` | 1518 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 103 | `bitmap_data_thorough/paletteMap` | 951 | 3.4s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 104 | `bitmap_data_thorough/perlinNoise` | 8481 | 3.7s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 105 | `bitmap_data_thorough/scroll` | 384 | 3.2s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 106 | `bitmap_data_thorough/setPixel` | 531 | 3.0s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 107 | `bitmap_data_thorough/setPixel32` | 531 | 2.9s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 108 | `bitmap_data_thorough/threshold` | 1308 | 3.4s | [7](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md) |
| 109 | `bitmap_data_threshold` | 176 | 3.2s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 110 | `bitmap_filters` | 548 | 5.6s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [8](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTER_CLONE_PLAN.md) [9](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_MCFILTERS_PLAN.md) [10](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_FILTERS_PLAN.md) [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 111 | `bitmapdata_applyfilter_colormatrix` | 0 | 32.2s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [14](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAPDATA_RENDERING_PLAN.md) |
| 112 | `bitmapdata_channels` | 19 | 2.6s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) |
| 113 | `bitmapdata_copypixels_alpha_point_infinity` | 8 | 2.8s |  |
| 114 | `bitmapdata_copypixels_self` | 612 | 2.9s |  |
| 115 | `bitmapdata_custom_rectangle` | 42 | 2.7s |  |
| 116 | `bitmapdata_hittest_default_threshold` | 4 | 36.2s |  |
| 117 | `bitmapdata_hittest_threshold` | 6 | 2.6s |  |
| 118 | `bitmapdata_palettemap_values` | 19 | 3.0s |  |
| 119 | `bitor` | 1058 | 5.9s |  |
| 120 | `biturshift` | 14 | 2.6s |  |
| 121 | `biturshift_swf8` | 14 | 2.2s |  |
| 122 | `bitxor` | 1058 | 5.8s |  |
| 123 | `boxed_primitives` | 24 | 27.1s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 124 | `button_children` | 8 | 3.3s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 125 | `button_goto` | 4 | 26.6s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 126 | `button_key_events` | 14 | 3.0s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 127 | `button_key_events_special` | 45 | 4.5s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 128 | `button_keypress` | 3 | 2.7s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 129 | `button_keypress_vs_press` | 25 | 2.9s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 130 | `button_keypress_vs_tab` | 20 | 3.0s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 131 | `button_keypress_vs_textinput` | 4 | 3.1s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 132 | `button_order` | 2 | 2.5s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 133 | `button_properties_special_cases` | 22 | 26.6s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 134 | `button_v5` | 18 | 2.5s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 135 | `button_v6` | 18 | 1.4s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 136 | `call` | 62 | 26.1s | [16](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CALL_SEMANTICS_PLAN.md) |
| 137 | `call_method_empty_name` | 1 | 2.4s |  |
| 138 | `capabilities_resolution` | 8 | 25.9s |  |
| 139 | `catch_references_registers` | 2 | 2.4s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 140 | `click_block` | 5 | 26.7s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 141 | `clip_constructors` | 8 | 2.8s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 142 | `clip_event_propagation_order` | 17 | 26.1s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 143 | `clip_events` | 19 | 29.9s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 144 | `clone_sprite_edittext` | 94 | 42.2s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 145 | `clone_sprite_edittext_dynamic` | 86 | 2.9s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 146 | `clone_sprite_types` | 24 | 2.3s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 147 | `closure_scope` | 7 | 26.6s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 148 | `coerce_to_object_monkeypatch` | 129 | 26.7s | [109](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TYPE_COERCION_ADVANCED_PLAN.md) |
| 149 | `coerce_to_primitive_resolve` | 22 | 2.4s | [78](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PRIMITIVE_COERCION_ADDPROPERTY_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 150 | `color` | 57 | 30.7s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) [82](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_CXFORM_GPU_PLAN.md) [84](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_TRANSFORM_GPU_PLAN.md) |
| 151 | `color_transform` | 48 | 2.4s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 152 | `conflicting_instance_names` | 23 | 26.3s |  |
| 153 | `constructor_function` | 2 | 2.2s |  |
| 154 | `context_menu` | 128 | 2.6s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 155 | `context_menu_item` | 96 | 2.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 156 | `context_menu_swf6` | 14 | 2.2s |  |
| 157 | `create_empty_movie_clip` | 3 | 2.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 158 | `cross_movie_root` | 10 | 26.2s | [57](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_MULTI_SWF_PLAN.md) |
| 159 | `custom_clip_methods` | 4 | 2.5s | [25](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CUSTOM_CLIP_METHODS_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 160 | `default_names` | 52 | 3.0s | [27](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEFAULT_NAMES_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 161 | `define_font_glyph_table_order` | 0 | 39.1s |  |
| 162 | `define_font_glyph_table_overlap` | 0 | 1.4s |  |
| 163 | `define_function2` | 8 | 2.2s |  |
| 164 | `define_function2_preload` | 13 | 2.3s |  |
| 165 | `define_function2_preload_order` | 4 | 2.3s |  |
| 166 | `define_function_case_sensitive` | 2 | 26.3s |  |
| 167 | `define_local` | 27 | 2.2s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 168 | `define_local_with_paths` | 54 | 2.3s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 169 | `delete` | 3 | 2.5s |  |
| 170 | `delete2` | 74 | 2.3s |  |
| 171 | `depth_replacement_audio_unloading` | 3 | 26.8s | [28](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEPTH_REPLACEMENT_AUDIO_UNLOADING_PLAN.md) |
| 172 | `depth_replacement_referencing` | 1 | 2.2s |  |
| 173 | `device_font_spacing` | 91 | 25.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 174 | `displacement_map_filter_disposed_map` | 5 | 22.4s |  |
| 175 | `displacementmapfilter_mappoint_throw_error` | 13 | 2.0s | [30](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DISPLACEMENTMAPFILTER_PLAN.md) [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 176 | `display_object_properties` | 2 | 2.1s | [82](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_CXFORM_GPU_PLAN.md) [84](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_TRANSFORM_GPU_PLAN.md) |
| 177 | `divide_swf4` | 107 | 2.0s |  |
| 178 | `do_init_action` | 3 | 19.9s |  |
| 179 | `do_init_action_child` | 12 | 2.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 180 | `drag_drop` | 10 | 2.2s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 181 | `drag_over_from_outside` | 1 | 20.0s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 182 | `drag_over_without_startdrag` | 1 | 2.1s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 183 | `duplicate_movie_clip` | 20 | 2.0s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 184 | `duplicate_movie_clip_drawing` | 2 | 1.8s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 185 | `edittext_align` | 60 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 186 | `edittext_align_trailing_spaces_swf7` | 576 | 19.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 187 | `edittext_align_trailing_spaces_swf8` | 576 | 1.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 188 | `edittext_antialiastype` | 296 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 189 | `edittext_asfunction_case_insensitive` | 1 | 1.9s |  |
| 190 | `edittext_autosize` | 71 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 191 | `edittext_autosize_setter` | 20 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 192 | `edittext_bullet` | 30 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 193 | `edittext_default_format` | 221 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 194 | `edittext_default_format_empty` | 100 | 2.0s | [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 195 | `edittext_default_format_font_style` | 335 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 196 | `edittext_drag_select` | 9 | 19.4s | [34](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_DRAG_SELECT_PLAN.md) [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 197 | `edittext_focus_selection` | 2 | 2.0s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 198 | `edittext_font_size` | 45 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 199 | `edittext_hscroll` | 27 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 200 | `edittext_html_align_swf7` | 52 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 201 | `edittext_html_align_swf8` | 52 | 1.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 202 | `edittext_html_color` | 114 | 37.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 203 | `edittext_html_condensewhite_swf7` | 311 | 3.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 204 | `edittext_html_condensewhite_swf8` | 311 | 1.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 205 | `edittext_html_duplicate_attributes` | 247 | 2.4s |  |
| 206 | `edittext_html_entity` | 4 | 2.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 207 | `edittext_html_roundtrip` | 17 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 208 | `edittext_html_swf6` | 5377 | 3.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 209 | `edittext_html_swf7` | 5377 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 210 | `edittext_html_swf8` | 5377 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 211 | `edittext_ime_focus_lost` | 7 | 25.3s | [77](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PIXEL_TEXT_LAYOUT_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 212 | `edittext_input` | 1 | 25.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 213 | `edittext_input_newlines` | 9 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 214 | `edittext_leading` | 9 | 2.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 215 | `edittext_letter_spacing` | 15 | 2.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 216 | `edittext_margins` | 25 | 2.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 217 | `edittext_newline_stripping` | 64 | 7.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 218 | `edittext_newlines` | 30 | 2.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 219 | `edittext_password` | 5 | 2.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 220 | `edittext_password_copy` | 4 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 221 | `edittext_paste_empty` | 2 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 222 | `edittext_place_caret` | 2 | 25.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 223 | `edittext_programmatic_focus` | 12 | 2.1s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 224 | `edittext_restrict` | 191 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 225 | `edittext_restrict_paste` | 5 | 2.1s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 226 | `edittext_scroll` | 54 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 227 | `edittext_set_text_same` | 70 | 2.5s |  |
| 228 | `edittext_set_text_same_after_edits` | 98 | 2.3s |  |
| 229 | `edittext_stylesheet` | 325 | 6.8s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [29](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEVICE_FONT_RENDERING_PLAN.md) [35](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EDITTEXT_STYLESHEET_REMAINING_PLAN.md) [95](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STYLESHEET_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 230 | `edittext_tab_focus` | 13 | 2.1s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 231 | `edittext_tab_stops` | 60 | 29.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 232 | `edittext_tag_indent` | 31 | 23.9s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [29](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DEVICE_FONT_RENDERING_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 233 | `edittext_text_height_leading` | 20 | 2.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 234 | `edittext_underline` | 40 | 2.3s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 235 | `edittext_width_height` | 103 | 2.2s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 236 | `empty_movieclip_can_attach_movies` | 11 | 2.1s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 237 | `enumerate` | 64 | 2.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 238 | `equals` | 32 | 2.1s |  |
| 239 | `equals2_swf5` | 926 | 3.6s |  |
| 240 | `equals2_swf6` | 926 | 1.1s |  |
| 241 | `equals2_swf7` | 926 | 1.2s |  |
| 242 | `equals_swf4` | 665 | 2.8s |  |
| 243 | `equals_swf4_alt` | 32 | 1.1s |  |
| 244 | `equals_swf5` | 32 | 1.1s |  |
| 245 | `error` | 58 | 2.8s |  |
| 246 | `escape` | 14 | 2.2s |  |
| 247 | `execution_order1` | 5 | 22.3s |  |
| 248 | `execution_order2` | 7 | 22.1s |  |
| 249 | `execution_order3` | 4 | 2.2s |  |
| 250 | `execution_order4` | 12 | 2.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 251 | `export_assets` | 3 | 2.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 252 | `extends_chain` | 134 | 2.7s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 253 | `extends_native_type` | 11 | 2.2s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 254 | `external_interface` | 84 | 2.3s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 255 | `external_interface_escapexml` | 26 | 2.2s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 256 | `external_interface_jsquotestring` | 21 | 2.1s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 257 | `external_interface_toas_basic` | 354 | 2.6s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 258 | `external_interface_toxml_array` | 25 | 2.1s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 259 | `external_interface_toxml_basic` | 179 | 2.4s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 260 | `external_interface_unescapexml` | 40 | 22.7s | [38](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/EXTERNAL_INTERFACE_PLAN.md) |
| 261 | `file_reference_browse_cancel` | 21 | 1.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 262 | `file_reference_download_cancel` | 7 | 1.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 263 | `file_reference_download_cancel_request` | 14 | 18.3s |  |
| 264 | `file_reference_download_httperror_dns_error` | 13 | 1.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 265 | `file_reference_download_httperror_status_code` | 23 | 1.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 266 | `file_reference_download_request` | 78 | 1.7s |  |
| 267 | `file_reference_download_success` | 34 | 1.7s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 268 | `file_reference_list_asbroadcaster` | 9 | 1.7s |  |
| 269 | `file_reference_list_browse_cancel` | 4 | 1.7s |  |
| 270 | `file_reference_list_browse_invalid_filters` | 36 | 1.8s |  |
| 271 | `file_reference_list_browse_select` | 7 | 1.7s |  |
| 272 | `file_reference_listeners_per_instance` | 20 | 1.7s |  |
| 273 | `file_reference_post_data` | 13 | 1.7s |  |
| 274 | `file_reference_upload_httperror_dns_error` | 18 | 1.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 275 | `file_reference_upload_httperror_status_code` | 23 | 1.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 276 | `file_reference_upload_request` | 158 | 2.1s |  |
| 277 | `file_reference_upload_success` | 23 | 1.7s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 278 | `focus_keyboard_press` | 60 | 2.8s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 279 | `focus_mouse` | 45 | 1.9s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 280 | `focus_mouse_focusable` | 8 | 16.7s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 281 | `focus_mouse_rollout` | 4 | 1.8s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 282 | `focus_remove` | 33 | 16.4s |  |
| 283 | `focus_root_movie` | 2 | 1.7s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 284 | `focus_visibility_change` | 45 | 1.6s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 285 | `focusrect_focuslost` | 4 | 19.0s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) |
| 286 | `focusrect_mouse_swf8` | 0 | 2.0s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) |
| 287 | `focusrect_mouse_swf9` | 0 | 1.1s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) |
| 288 | `focusrect_property_swf5` | 1237 | 2.5s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 289 | `focusrect_property_swf6` | 1237 | 1.7s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 290 | `focusrect_property_swf7` | 1237 | 35.3s | [42](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_FOCUSRECT_PLAN.md) |
| 291 | `focusrect_swf5` | 6 | 30.4s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 292 | `focusrect_swf6` | 42 | 26.0s | [43](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_RECT_RENDERING_PLAN.md) [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 293 | `form_loader_encoding_1` | 1 | 2.2s |  |
| 294 | `form_loader_encoding_2` | 3 | 25.9s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 295 | `form_loader_encoding_3` | 3 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 296 | `form_loader_encoding_4` | 3 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 297 | `frame_size_translated_negative` | 21 | 29.3s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) |
| 298 | `frame_size_translated_positive` | 21 | 25.7s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) |
| 299 | `function_as_function` | 35 | 2.1s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) |
| 300 | `function_base_clip` | 8 | 25.7s |  |
| 301 | `function_base_clip_readded` | 11 | 25.8s |  |
| 302 | `function_base_clip_removed` | 25 | 2.3s |  |
| 303 | `function_suppress_and_preload` | 28 | 26.0s |  |
| 304 | `funky_function_calls` | 56 | 2.2s | [46](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FUNCTION_EDGE_CASES_PLAN.md) |
| 305 | `get_bytes_total` | 4 | 26.1s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 306 | `get_variable_in_scope` | 29 | 2.2s |  |
| 307 | `getproperty` | 28 | 2.1s |  |
| 308 | `getproperty_swf4` | 28 | 1.2s |  |
| 309 | `getproperty_swf5` | 28 | 1.2s |  |
| 310 | `gettextextent` | 56 | 2.8s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 311 | `geturl` | 7 | 26.7s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 312 | `geturl_opcode_target_normalize` | 45 | 26.0s |  |
| 313 | `geturl_target_normalize` | 89 | 26.1s |  |
| 314 | `global_array` | 3 | 2.1s |  |
| 315 | `global_is_bare` | 7 | 2.1s |  |
| 316 | `global_swf5_6_7_8_9` | 1145 | 3.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 317 | `global_swf6_7_8` | 15 | 31.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 318 | `globals_swf5` | 304 | 22.7s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 319 | `globals_swf6` | 304 | 1.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 320 | `globals_swf7` | 304 | 1.2s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 321 | `globals_swf8` | 304 | 2.0s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 322 | `goto_advance1` | 6 | 22.6s |  |
| 323 | `goto_advance2` | 2 | 2.3s |  |
| 324 | `goto_both_ways1` | 3 | 2.3s |  |
| 325 | `goto_both_ways2` | 3 | 22.2s |  |
| 326 | `goto_execution_order` | 2 | 22.1s |  |
| 327 | `goto_execution_order2` | 2 | 2.2s |  |
| 328 | `goto_frame` | 12 | 2.6s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 329 | `goto_frame2` | 44 | 23.2s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 330 | `goto_frame_number` | 3 | 21.4s |  |
| 331 | `goto_label` | 17 | 22.6s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 332 | `goto_methods` | 40 | 2.5s | [45](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FRAME_NAVIGATION_PLAN.md) |
| 333 | `goto_rewind1` | 1 | 2.1s |  |
| 334 | `goto_rewind2` | 3 | 2.1s |  |
| 335 | `goto_rewind3` | 2 | 2.3s |  |
| 336 | `goto_rewind_movieclip_replace` | 7 | 22.4s |  |
| 337 | `greater_swf6` | 1175 | 4.1s |  |
| 338 | `greater_swf7` | 1175 | 1.2s |  |
| 339 | `greaterthan_swf5` | 1 | 2.2s |  |
| 340 | `greaterthan_swf8` | 1 | 2.0s |  |
| 341 | `has_own_property` | 32 | 2.5s |  |
| 342 | `hitarea_lazy_getter` | 6 | 2.2s |  |
| 343 | `hitarea_remove_owner_drag` | 10 | 2.2s |  |
| 344 | `hitarea_remove_sibling` | 4 | 2.3s |  |
| 345 | `hitarea_sweep` | 33 | 23.5s |  |
| 346 | `hittest_lockroot` | 15 | 29.8s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 347 | `hittest_morph` | 70 | 2.8s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [64](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MORPH_INTERPOLATION_PLAN.md) |
| 348 | `hittest_morph_input` | 1 | 1.9s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 349 | `hittest_winding_rule` | 12 | 22.3s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 350 | `html_text_img_numeric_attributes` | 3 | 2.2s |  |
| 351 | `html_text_img_parsing_swf5` | 517 | 2.2s |  |
| 352 | `html_text_img_parsing_swf6` | 517 | 1.1s |  |
| 353 | `html_text_img_parsing_swf7` | 517 | 2.3s |  |
| 354 | `html_text_img_parsing_swf8` | 517 | 1.1s |  |
| 355 | `infinite_recursion_function` | 4 | 1.8s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 356 | `infinite_recursion_function_in_setter` | 131 | 1.9s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 357 | `infinite_recursion_virtual_property` | 67 | 1.8s | [52](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/infinite_recursion_function.md) |
| 358 | `init_array_invalid` | 4 | 22.1s |  |
| 359 | `init_object_invalid` | 4 | 0.9s |  |
| 360 | `init_object_order` | 15 | 2.0s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 361 | `input_dead_keys_windows` | 15 | 2.2s | [53](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INPUT_DEAD_KEYS_PLAN.md) |
| 362 | `instanceof_coercions` | 88 | 2.3s | [109](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TYPE_COERCION_ADVANCED_PLAN.md) |
| 363 | `interface_implements_op` | 47 | 2.5s | [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 364 | `is_finite` | 49 | 1.9s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 365 | `is_finite_swf6` | 49 | 1.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 366 | `is_prototype_of` | 89 | 1.9s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 367 | `issue_1086` | 1 | 1.8s |  |
| 368 | `issue_1104` | 2 | 22.3s | [36](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENTERFRAME_DISPATCH_PLAN.md) |
| 369 | `issue_1671` | 0 | 22.3s |  |
| 370 | `issue_1906` | 4 | 1.9s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 371 | `issue_2030` | 4 | 2.2s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 372 | `issue_2084` | 16 | 22.6s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 373 | `issue_2166` | 9 | 1.8s |  |
| 374 | `issue_2870` | 3 | 22.3s | [57](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_MULTI_SWF_PLAN.md) |
| 375 | `issue_3169` | 2 | 40.9s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 376 | `issue_3446` | 1 | 3.3s |  |
| 377 | `issue_3522` | 2 | 27.8s |  |
| 378 | `issue_4377` | 2 | 2.5s |  |
| 379 | `issue_710` | 4 | 2.6s |  |
| 380 | `issue_768` | 3 | 2.5s | [55](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/issue_768.md) |
| 381 | `issue_9327` | 2 | 26.9s |  |
| 382 | `issue_9885` | 2 | 2.7s |  |
| 383 | `key_isToggled` | 9 | 2.5s |  |
| 384 | `lazy_prototype_shared` | 8 | 2.7s |  |
| 385 | `lessthan` | 41 | 2.5s |  |
| 386 | `lessthan2_swf5` | 1226 | 4.8s |  |
| 387 | `lessthan2_swf6` | 1226 | 1.4s |  |
| 388 | `lessthan2_swf7` | 1226 | 1.4s |  |
| 389 | `lessthan_swf4` | 902 | 3.8s |  |
| 390 | `lessthan_swf4_alt` | 41 | 1.4s |  |
| 391 | `lessthan_swf5` | 41 | 1.4s |  |
| 392 | `load_cancel_via_removemovieclip` | 4 | 2.6s |  |
| 393 | `load_cancel_via_unloadclip` | 3 | 2.6s |  |
| 394 | `load_cancel_via_unloadmovie` | 5 | 2.5s |  |
| 395 | `load_vars` | 35 | 2.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 396 | `load_vars_allow_networking` | 48 | 27.4s |  |
| 397 | `load_vars_allow_networking__internal` | 43 | 26.1s |  |
| 398 | `load_vars_allow_networking__none` | 35 | 26.7s |  |
| 399 | `loadmovie` | 2 | 2.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 400 | `loadmovie_fail` | 2 | 2.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 401 | `loadmovie_flashvars` | 4 | 23.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 402 | `loadmovie_method` | 2 | 1.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 403 | `loadmovie_registerclass` | 30 | 2.3s | [24](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CROSS_MOVIE_EXPORT_ISOLATION_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 404 | `loadmovie_replace_root` | 6 | 1.9s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 405 | `loadmovie_var_persistence` | 8 | 2.0s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) |
| 406 | `loadmovienum` | 3 | 2.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 407 | `loadmovienum_cross_version_prototype` | 9 | 18.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) |
| 408 | `loadvariables` | 2 | 18.0s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 409 | `loadvariables2` | 8 | 18.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 410 | `loadvariables_method` | 7 | 19.0s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 411 | `loadvariablesnum` | 2 | 1.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [60](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADVARIABLES_PLAN.md) |
| 412 | `loadvars_tostring` | 5 | 1.9s |  |
| 413 | `local_connection_hidden_date_constructor` | 1 | 1.8s |  |
| 414 | `local_to_global` | 49 | 2.0s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 415 | `localconnection` | 579 | 2.8s | [61](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/LOCALCONNECTION_PLAN.md) [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 416 | `localconnection_array_constructor_failure` | 10 | 1.8s |  |
| 417 | `localconnection_array_constructor_null` | 7 | 1.7s |  |
| 418 | `localconnection_array_constructor_throws` | 8 | 1.8s |  |
| 419 | `localconnection_properties` | 8 | 1.7s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 420 | `localconnection_reference_identity` | 5 | 1.8s |  |
| 421 | `localconnection_serialize_function_array_elements` | 20 | 1.8s |  |
| 422 | `localconnection_serialize_inherited_array_indices` | 12 | 39.0s |  |
| 423 | `localconnection_serialize_inherited_throwing_getter` | 5 | 2.3s |  |
| 424 | `localconnection_serialize_sparse_array_getters` | 26 | 3.6s |  |
| 425 | `localconnection_serialize_undefined_array_elements` | 24 | 2.3s |  |
| 426 | `localconnection_top_level` | 7 | 27.1s |  |
| 427 | `localconnection_xml` | 14 | 2.3s |  |
| 428 | `localconnection_xml_reference_receive_cache` | 3 | 2.2s |  |
| 429 | `localconnection_xml_unavailable` | 23 | 2.3s |  |
| 430 | `lock_root` | 1 | 2.3s |  |
| 431 | `logical_ops_swf4` | 90 | 2.2s |  |
| 432 | `logical_ops_swf8` | 108 | 2.2s |  |
| 433 | `looping` | 6 | 26.1s |  |
| 434 | `looping_child_swf32` | 141 | 27.0s |  |
| 435 | `looping_child_swf5` | 141 | 2.6s |  |
| 436 | `looping_child_swf9` | 141 | 1.3s |  |
| 437 | `looping_real_1_declared_1` | 1 | 2.1s |  |
| 438 | `looping_real_1_declared_2` | 1 | 1.1s |  |
| 439 | `looping_real_2_declared_1` | 5 | 2.1s |  |
| 440 | `looping_real_2_declared_2` | 5 | 1.2s |  |
| 441 | `malformed_actions/constant_pool_overlong` | 2 | 2.1s |  |
| 442 | `malformed_actions/constant_pool_overspill` | 11 | 2.1s |  |
| 443 | `malformed_actions/push_overspill` | 4 | 2.1s |  |
| 444 | `mask_reapply` | 0 | 36.4s | [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 445 | `mask_with_drawing` | 0 | 25.2s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 446 | `math_min_max` | 101 | 28.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 447 | `math_swf6` | 530 | 25.5s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 448 | `math_swf7` | 530 | 1.2s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 449 | `math_swf8` | 530 | 1.2s | [63](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MATH_PLAN.md) |
| 450 | `matrix` | 810 | 3.6s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 451 | `mcl_as_broadcaster` | 12 | 2.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 452 | `mcl_events_swf_version` | 232 | 3.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 453 | `mcl_getprogress` | 30 | 25.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 454 | `mcl_loadclip` | 189 | 25.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 455 | `mcl_loadclip_properties` | 6 | 2.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 456 | `mcl_loadclip_replace_root` | 1 | 2.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 457 | `mcl_mislabeled_target` | 7 | 2.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 458 | `mcl_replace_root_swf7_to_swf5` | 57 | 2.3s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 459 | `mcl_replace_root_swf7_to_swf6` | 57 | 1.0s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) [81](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ROOT_REPLACEMENT_PLAN.md) |
| 460 | `mcl_target_gif87a` | 7 | 29.1s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 461 | `mcl_target_gif89a` | 7 | 1.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 462 | `mcl_target_jpg` | 7 | 1.4s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 463 | `mcl_target_png` | 7 | 2.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 464 | `mcl_unloadclip` | 6 | 2.2s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 465 | `mouse_events` | 8 | 25.3s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 466 | `mouse_events_visible_enabled` | 12 | 25.8s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 467 | `mouse_hover_events_while_dragging` | 1 | 2.2s | [31](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/DRAG_DROP_PLAN.md) |
| 468 | `mouse_listeners` | 67 | 2.1s |  |
| 469 | `mouse_pos` | 665 | 28.1s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 470 | `mouse_pos_with_scale_factor` | 260 | 24.7s | [65](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOUSE_EVENTS_PLAN.md) |
| 471 | `mouse_wheel_enabled` | 2 | 2.1s |  |
| 472 | `movieclip_begin_gradient_fill` | 0 | 25.6s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) |
| 473 | `movieclip_blend_mode_property` | 35 | 24.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 474 | `movieclip_create_text_field` | 90 | 19.7s | [23](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CREATETEXTFIELD_RENDERING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 475 | `movieclip_default_state` | 69 | 1.9s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 476 | `movieclip_depth_methods` | 98 | 18.0s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 477 | `movieclip_focusenabled` | 99 | 1.8s | [44](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FOCUS_SYSTEM_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 478 | `movieclip_get_instance_at_depth` | 28 | 1.9s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 479 | `movieclip_getbounds` | 191 | 1.8s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 480 | `movieclip_gettextsnapshot` | 112 | 1.9s | [48](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GETTEXTSNAPSHOT_CONSTRUCTOR_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 481 | `movieclip_hittest` | 92 | 1.9s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 482 | `movieclip_in_removed_button` | 4 | 19.6s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) |
| 483 | `movieclip_init_object` | 5 | 2.0s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 484 | `movieclip_invalid_get_bounds_1` | 75 | 2.7s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 485 | `movieclip_invalid_get_bounds_2` | 75 | 2.1s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 486 | `movieclip_invalid_get_bounds_3` | 13 | 2.4s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 487 | `movieclip_invalid_get_bounds_4` | 13 | 2.1s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 488 | `movieclip_invalid_get_bounds_5` | 11 | 2.1s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 489 | `movieclip_invalid_get_bounds_6` | 10 | 18.5s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 490 | `movieclip_invalid_get_bounds_7` | 10 | 18.0s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 491 | `movieclip_invalid_get_bounds_8` | 11 | 2.1s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 492 | `movieclip_line_gradient_style` | 0 | 18.9s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) |
| 493 | `movieclip_lockroot` | 29 | 2.2s | [62](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOCKROOT_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 494 | `movieclip_methods_with_loaded_image` | 4 | 19.0s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 495 | `movieclip_name_from_timeline` | 13 | 2.0s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 496 | `movieclip_onconstruct` | 20 | 1.9s |  |
| 497 | `movieclip_prototype_extension` | 5 | 1.8s |  |
| 498 | `movieclip_setmask` | 14 | 19.5s | [32](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/DRAWING_API_RENDERING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [83](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/RUNTIME_SETMASK_PLAN.md) |
| 499 | `movieclip_state_values` | 114 | 2.6s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 500 | `moviecliploader_flashvars` | 4 | 33.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [67](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIPLOADER_PLAN.md) |
| 501 | `mutable_this` | 18 | 2.1s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 502 | `named_shapes` | 14 | 25.1s |  |
| 503 | `nan_scale` | 9 | 2.7s |  |
| 504 | `native_double_construct` | 12 | 25.2s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 505 | `native_objects_swf6` | 115 | 2.9s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 506 | `native_objects_swf7` | 115 | 1.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 507 | `native_objects_swf8` | 115 | 1.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [69](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_OBJECTS_UPDATED_PLAN.md) |
| 508 | `native_subclasses` | 191 | 2.5s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) |
| 509 | `nested_textfields_in_buttons` | 0 | 3.0s |  |
| 510 | `netconnection_close` | 39 | 2.1s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [70](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETCONNECTION_PLAN.md) |
| 511 | `netconnection_deserialize_amf0/malformed_xml` | 14 | 2.1s |  |
| 512 | `netconnection_deserialize_amf0/unsupported_value` | 8 | 2.1s |  |
| 513 | `netconnection_deserialize_strict_array_undefined` | 17 | 2.1s |  |
| 514 | `netconnection_send_remote` | 50 | 2.4s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [70](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETCONNECTION_PLAN.md) |
| 515 | `netconnection_serialize_arrays` | 6 | 2.2s |  |
| 516 | `netconnection_serialize_top_level_primitives` | 6 | 2.1s |  |
| 517 | `netstream_play_flv` | 21 | 29.6s | [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [71](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_IMAGE_PLAN.md) |
| 518 | `netstream_play_flv_screen` | 0 | 41.9s | [20](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md) [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [72](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NETSTREAM_PLAY_FLV_SCREEN_RENDERING_PLAN.md) |
| 519 | `netstream_seek_flv` | 25 | 29.3s | [41](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLV_PLAYBACK_PLAN.md) [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 520 | `new_class_prototype_getter` | 6 | 34.0s |  |
| 521 | `new_method_wrap` | 4 | 25.6s |  |
| 522 | `new_object_enumerate` | 7 | 2.4s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) |
| 523 | `new_object_wrap` | 4 | 2.4s |  |
| 524 | `o` | 3 | 2.4s |  |
| 525 | `object_constructor` | 33 | 2.4s |  |
| 526 | `object_function` | 32 | 2.4s |  |
| 527 | `object_properties` | 31 | 2.6s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 528 | `object_prototypes` | 74 | 2.5s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 529 | `object_resolve` | 38 | 25.8s | [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 530 | `object_string_coerce_swf5` | 62 | 2.5s | [73](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/object_string_coerce.md) |
| 531 | `object_string_coerce_swf6` | 68 | 2.5s | [73](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/object_string_coerce.md) |
| 532 | `on_construct` | 25 | 2.6s | [17](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLONE_DUPLICATE_PLAN.md) [20](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 533 | `parse_float` | 74 | 2.5s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 534 | `parse_int` | 64 | 25.8s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) [76](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PARSING_FUNCTIONS_PLAN.md) |
| 535 | `path_string` | 301 | 3.4s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 536 | `place_and_lookup` | 30 | 2.5s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 537 | `placeobject_all_event_flags` | 10 | 26.1s |  |
| 538 | `placeobject_occupied_depth` | 6 | 25.8s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 539 | `point` | 329 | 3.3s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 540 | `primitive_instanceof` | 37 | 2.4s |  |
| 541 | `primitive_type_globals` | 557 | 2.6s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 542 | `printjob_props_swf5` | 45 | 2.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 543 | `printjob_props_swf6` | 45 | 2.2s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 544 | `printjob_props_swf7` | 45 | 1.4s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 545 | `property_invalid_base_clip` | 35 | 2.6s |  |
| 546 | `prototype_delete` | 12 | 2.5s |  |
| 547 | `prototype_enumerate` | 5 | 2.4s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 548 | `prototype_properties` | 17 | 32.3s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [79](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/PROTOTYPE_OBJECT_PLAN.md) |
| 549 | `rectangle` | 629 | 2.8s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) |
| 550 | `recursive_prototypes` | 0 | 1.6s |  |
| 551 | `register_and_init_order` | 231 | 20.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 552 | `register_class` | 66 | 1.9s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 553 | `register_class_return_value` | 16 | 19.8s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 554 | `register_class_swf6` | 37 | 1.9s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 555 | `register_class_with_sound` | 11 | 1.8s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) [87](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_CLASS_PLAN.md) |
| 556 | `register_globals_across_frames` | 15 | 1.6s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 557 | `register_underflow` | 26 | 1.6s | [80](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/REGISTERCLASS_PLAN.md) |
| 558 | `remove_different_level` | 3 | 1.7s |  |
| 559 | `remove_movie_clip` | 29 | 1.8s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 560 | `removed_base_clip_tell_target` | 1 | 20.1s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 561 | `removed_clip_function_scope` | 12 | 20.1s |  |
| 562 | `removed_clip_halts_script` | 15 | 20.6s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [85](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SCRIPT_HALTING_PLAN.md) |
| 563 | `removed_target_clip_scope` | 35 | 1.8s | [16](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CALL_SEMANTICS_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 564 | `resolve_different_root` | 2 | 1.8s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 565 | `rewind_depth` | 30 | 20.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 566 | `root_button_mode` | 10 | 20.2s | [15](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BUTTON_PLAN.md) [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) |
| 567 | `root_global_parent` | 6 | 1.8s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 568 | `root_onload` | 1 | 1.6s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 569 | `root_onload_loaded_level` | 4 | 1.8s |  |
| 570 | `sandbox_type_local_file` | 1 | 19.9s |  |
| 571 | `sandbox_type_local_network` | 1 | 1.4s |  |
| 572 | `selection` | 454 | 2.5s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) |
| 573 | `selection_asbroadcaster` | 9 | 1.6s |  |
| 574 | `selection_handlers` | 27 | 1.7s | [86](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SELECTION_PLAN.md) |
| 575 | `set_interval` | 27 | 34.3s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 576 | `set_property_values/swf5` | 1743 | 1.4s |  |
| 577 | `set_property_values/swf6` | 1743 | 1.4s |  |
| 578 | `set_property_values/swf7` | 1743 | 1.4s |  |
| 579 | `set_target_2_swf5` | 13 | 2.7s |  |
| 580 | `set_target_2_swf6` | 13 | 2.5s |  |
| 581 | `set_target_2_swf7` | 13 | 1.3s |  |
| 582 | `set_variable_scope` | 58 | 3.2s |  |
| 583 | `shared_object` | 4 | 2.7s |  |
| 584 | `shared_object__reload` | 20 | 1.1s |  |
| 585 | `shared_object_deserialize_amf0_date_constructor_fallbacks` | 4 | 2.6s |  |
| 586 | `shared_object_deserialize_amf0_date_constructor_fallbacks__reload` | 23 | 1.1s |  |
| 587 | `shared_object_deserialize_amf0_date_lookup_without_date` | 5 | 2.5s |  |
| 588 | `shared_object_deserialize_amf0_date_lookup_without_date__reload` | 5 | 1.1s |  |
| 589 | `shared_object_deserialize_amf0_date_reference_limit` | 4 | 3.7s |  |
| 590 | `shared_object_deserialize_amf0_hidden_date_binding` | 5 | 2.5s |  |
| 591 | `shared_object_deserialize_amf0_native_date_constructor_declines` | 1 | 2.5s |  |
| 592 | `shared_object_deserialize_amf0_native_date_constructor_declines__reload` | 4 | 1.1s |  |
| 593 | `shared_object_deserialize_amf0_native_date_without_constructor` | 1 | 2.5s |  |
| 594 | `shared_object_deserialize_amf0_native_date_without_constructor__reload` | 4 | 1.1s |  |
| 595 | `shared_object_deserialize_amf0_strict_array_date_detection` | 4 | 2.5s |  |
| 596 | `shared_object_deserialize_amf0_strict_array_date_detection__reload` | 12 | 1.1s |  |
| 597 | `shared_object_deserialize_amf0_strict_array_date_fallback` | 12 | 2.5s |  |
| 598 | `shared_object_localhost_network` | 2 | 2.6s |  |
| 599 | `shared_object_members_swf5` | 32 | 2.5s |  |
| 600 | `shared_object_secure` | 20 | 2.6s |  |
| 601 | `shared_object_self_ref` | 1 | 2.4s |  |
| 602 | `shared_object_self_ref__reload` | 6 | 1.1s |  |
| 603 | `shared_object_serialize_amf0_xml_attribute_throw` | 5 | 1.6s |  |
| 604 | `shared_object_serialize_typed_objects` | 1 | 1.6s |  |
| 605 | `shared_object_serialize_xml_node_unsupported` | 2 | 1.6s |  |
| 606 | `shared_object_serialize_xml_node_unsupported__reload` | 5 | 0.7s |  |
| 607 | `shared_stack` | 16 | 16.1s |  |
| 608 | `single_frame` | 1 | 1.6s |  |
| 609 | `slash_syntax` | 14 | 1.9s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 610 | `sound` | 628 | 1.8s | [87](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_CLASS_PLAN.md) |
| 611 | `sound_duration_position_props` | 290 | 1.9s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [88](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_DURATION_POSITION_PLAN.md) |
| 612 | `sound_getters` | 99 | 1.6s |  |
| 613 | `sound_gettransform_props` | 4 | 1.6s |  |
| 614 | `sound_id3` | 633 | 1.7s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [89](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_ID3_PLAN.md) |
| 615 | `sound_id3_prop` | 138 | 1.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [89](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_ID3_PLAN.md) |
| 616 | `sound_load_multiple_instances` | 19 | 16.5s |  |
| 617 | `sound_load_multiple_remote` | 6 | 1.6s |  |
| 618 | `sound_load_props` | 111 | 1.7s |  |
| 619 | `sound_load_start` | 6 | 1.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [90](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_LOADING_PLAN.md) |
| 620 | `sound_load_start_remote` | 1 | 1.6s |  |
| 621 | `sound_load_stops_when_dereferenced` | 0 | 1.6s |  |
| 622 | `sound_load_streaming_stop_remote` | 3 | 1.6s |  |
| 623 | `sound_mixed_attach_load` | 13 | 16.4s |  |
| 624 | `sound_multiple_load` | 1 | 1.6s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) [90](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SOUND_LOADING_PLAN.md) |
| 625 | `sound_nested_clips` | 10 | 1.6s |  |
| 626 | `sound_owner_reference` | 12 | 1.6s |  |
| 627 | `sound_owner_tostring_fail` | 9 | 1.6s |  |
| 628 | `sound_props_swf5` | 68 | 1.6s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 629 | `sound_props_swf6` | 68 | 39.0s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 630 | `sound_setters` | 43 | 2.7s | [54](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/INSTANCE_NAME_VS_VARIABLE_BINDING_PLAN.md) |
| 631 | `sound_start_load` | 0 | 3.0s |  |
| 632 | `sound_start_stop` | 44 | 27.6s |  |
| 633 | `sparse_array_truncation_non_canonical_keys` | 43 | 3.0s |  |
| 634 | `stage_display_state` | 16 | 2.5s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 635 | `stage_object_children` | 83 | 27.9s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 636 | `stage_object_enumerate` | 4 | 2.6s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 637 | `stage_object_properties` | 241 | 27.9s | [37](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENUMERATION_PLAN.md) [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 638 | `stage_object_properties_get_var` | 5 | 2.5s |  |
| 639 | `stage_object_properties_swf6` | 231 | 27.7s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 640 | `stage_property_representation` | 586 | 2.6s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 641 | `stage_scale_mode` | 39 | 27.4s | [91](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_FRAME_PROPS_PLAN.md) [92](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STAGE_PLAN.md) |
| 642 | `strictequals_swf6` | 902 | 4.3s |  |
| 643 | `strictly_equals` | 7 | 2.6s |  |
| 644 | `string_coercion` | 117 | 3.1s | [93](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/string_coercion.md) |
| 645 | `string_methods` | 285 | 3.1s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 646 | `string_methods_negative_args` | 240 | 27.4s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 647 | `string_methods_swfv5` | 275 | 3.4s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 648 | `string_ops_swf6` | 95 | 2.6s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) |
| 649 | `string_paths_basic` | 4 | 2.5s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 650 | `string_paths_eval` | 4 | 2.6s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 651 | `string_paths_eval2` | 7 | 27.8s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 652 | `string_paths_hidden` | 54 | 2.7s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 653 | `string_paths_keyevents` | 0 | 2.5s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 654 | `string_paths_other` | 36 | 2.8s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 655 | `string_paths_reference_launder` | 2 | 2.6s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 656 | `string_paths_timer` | 0 | 2.6s | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 657 | `string_paths_unload` | 1 | 2.6s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 658 | `string_paths_variable_alias` | 4 | 31.5s | [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 659 | `string_paths_variable_scopes` | 5 | 2.0s | [36](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/ENTERFRAME_DISPATCH_PLAN.md) [94](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/STRING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 660 | `string_relational_compare` | 4 | 20.2s | [40](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/FLASH_CORRECT_REGRESSIONS_PLAN.md) |
| 661 | `stylesheet` | 283 | 2.4s |  |
| 662 | `stylesheet_load` | 49 | 1.8s | [51](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/IGNORED_INFRASTRUCTURE_TESTS.md) |
| 663 | `stylesheet_transform` | 750 | 2.3s |  |
| 664 | `super_edge_cases` | 39 | 1.8s | [68](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/NATIVE_INTROSPECTION_PLAN.md) [75](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OOP_SUPER_EXTENDS_PLAN.md) |
| 665 | `swf4_actions_bool` | 96 | 1.7s |  |
| 666 | `swf4_actions_coercion_order` | 157 | 1.7s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 667 | `swf4_bool` | 4 | 1.6s |  |
| 668 | `swf4_function_calls` | 7 | 1.6s |  |
| 669 | `swf4_vars` | 25 | 1.6s |  |
| 670 | `swf5_encoding` | 3 | 1.6s |  |
| 671 | `swf5_global_funcs` | 232 | 1.7s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 672 | `swf5_no_closure` | 19 | 1.7s | [18](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/CLOSURE_CAPTURE_PLAN.md) [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 673 | `swf5_to_6_cross_call` | 29 | 1.8s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 674 | `swf5_xml_event_handler_context` | 2 | 20.5s | [97](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md) [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 675 | `swf6_case_insensitive` | 42 | 1.7s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 676 | `swf6_global_funcs` | 232 | 0.9s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 677 | `swf6_string_as_bool` | 15 | 1.6s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 678 | `swf6_to_5_cross_call` | 29 | 1.7s | [98](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF_VERSION_SEMANTICS_PLAN.md) |
| 679 | `swf7_case_sensitive` | 44 | 0.9s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 680 | `swf7_global_funcs` | 232 | 0.9s | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 681 | `system_capabilities_player_type` | 2 | 27.5s |  |
| 682 | `system_capabilities_player_type__air` | 2 | 23.0s |  |
| 683 | `tab_ordering_automatic_basic` | 92 | 2.2s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 684 | `tab_ordering_automatic_order_grid` | 21 | 1.7s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 685 | `tab_ordering_automatic_order_same_position` | 12 | 1.7s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 686 | `tab_ordering_children` | 208 | 2.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 687 | `tab_ordering_custom_basic` | 71 | 25.5s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 688 | `tab_ordering_custom_duplicate_index` | 22 | 1.9s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 689 | `tab_ordering_custom_i32_vs_u32` | 12 | 2.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 690 | `tab_ordering_custom_m1` | 29 | 1.8s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 691 | `tab_ordering_events` | 150 | 3.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 692 | `tab_ordering_events_mouse` | 65 | 2.2s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 693 | `tab_ordering_movieclip_enabled_default` | 462 | 2.1s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 694 | `tab_ordering_properties` | 293 | 2.4s | [100](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PROPERTIES_PLAN.md) |
| 695 | `tab_ordering_properties_tab_index_edge_case` | 4 | 1.8s |  |
| 696 | `tab_ordering_reverse` | 51 | 2.0s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 697 | `tab_ordering_tabbable` | 47 | 2.3s | [99](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TAB_ORDERING_PLAN.md) |
| 698 | `target_clip_removed` | 5 | 18.6s | [85](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SCRIPT_HALTING_PLAN.md) [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 699 | `target_clip_swf5` | 2 | 1.8s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 700 | `target_clip_swf6` | 2 | 1.7s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 701 | `target_path` | 14 | 2.0s |  |
| 702 | `target_paths/swf4` | 818 | 19.8s |  |
| 703 | `tell_target` | 34 | 2.0s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 704 | `tell_target_invalid` | 5 | 18.5s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 705 | `tell_target_invalid_swf6` | 4 | 1.0s | [101](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TELLTARGET_PLAN.md) |
| 706 | `text_blocks_clicks` | 4 | 1.9s | [50](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/blocked/HIT_TESTING_PLAN.md) |
| 707 | `text_format` | 1146 | 1.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 708 | `text_format_display` | 21 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 709 | `text_format_font_max_length` | 2 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 710 | `text_format_get_text_extent_own` | 19 | 1.8s |  |
| 711 | `text_format_get_text_extent_undefined_width` | 10 | 1.8s |  |
| 712 | `text_format_prototype_lazy` | 35 | 33.3s |  |
| 713 | `text_format_rounding_swf7` | 840 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 714 | `text_format_rounding_swf8` | 840 | 0.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 715 | `textfield_asbroadcaster` | 14 | 2.0s |  |
| 716 | `textfield_background_color` | 11 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 717 | `textfield_border_color` | 11 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 718 | `textfield_cache_as_bitmap` | 1 | 2.1s | [6](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_PLAN.md) [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 719 | `textfield_get_text_format_args` | 269 | 1.9s |  |
| 720 | `textfield_maxchars` | 3 | 1.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 721 | `textfield_properties` | 44 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 722 | `textfield_props_swf5` | 175 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 723 | `textfield_props_swf6` | 210 | 1.5s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 724 | `textfield_props_swf7` | 210 | 0.9s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 725 | `textfield_props_swf8` | 210 | 1.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 726 | `textfield_set_text_format_args` | 232 | 2.0s |  |
| 727 | `textfield_set_text_format_text_change` | 37 | 1.7s |  |
| 728 | `textfield_text` | 7 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 729 | `textfield_variable` | 81 | 20.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 730 | `textsnapshot_available_text` | 20 | 1.8s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 731 | `textsnapshot_findtext` | 44 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 732 | `textsnapshot_gettext` | 55 | 2.0s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 733 | `textsnapshot_props_swf5` | 56 | 1.6s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 734 | `textsnapshot_props_swf6` | 56 | 1.4s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) |
| 735 | `textsnapshot_text_order` | 1 | 1.7s | [102](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTFIELD_PLAN.md) [103](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TEXTSNAPSHOT_PLAN.md) |
| 736 | `this_scoping` | 52 | 20.2s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 737 | `this_swf5` | 41 | 1.6s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 738 | `this_swf6` | 41 | 1.4s | [104](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/THIS_BINDING_PLAN.md) |
| 739 | `this_swf7` | 41 | 0.9s | [105](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/this_swf7.md) |
| 740 | `timeline_function_def` | 7 | 20.5s |  |
| 741 | `timeout` | 0 | 40.6s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 742 | `timer_run_actions` | 18 | 1.8s | [106](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TIMER_PLAN.md) |
| 743 | `timer_tie_order` | 56 | 1.9s |  |
| 744 | `trace` | 8 | 1.6s |  |
| 745 | `transform` | 70 | 2.2s | [19](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/COLOR_OBJECT_PLAN.md) |
| 746 | `try_catch_finally` | 118 | 1.8s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 747 | `try_catch_stack` | 16 | 1.6s | [108](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_STACK_PLAN.md) |
| 748 | `try_finally_simple` | 16 | 1.6s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 749 | `typeof` | 22 | 1.7s |  |
| 750 | `typeof_globals` | 7 | 1.6s |  |
| 751 | `uncaught_exception` | 1 | 1.7s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 752 | `uncaught_exception_bubbled` | 1 | 1.6s | [107](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_FINALLY_PLAN.md) |
| 753 | `undefined_to_string_swf6` | 4 | 1.6s |  |
| 754 | `unescape` | 43 | 1.6s |  |
| 755 | `unload` | 52 | 24.7s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 756 | `unload_clip_event` | 4 | 24.3s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 757 | `unload_movie_no_target` | 4 | 2.0s |  |
| 758 | `unload_movie_removed_clip` | 5 | 1.7s |  |
| 759 | `unload_nested_child` | 5 | 24.2s | [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 760 | `unloadmovie` | 4 | 1.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 761 | `unloadmovie_method` | 3 | 1.7s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 762 | `unloadmovienum` | 13 | 1.8s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [111](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNLOAD_PLAN.md) |
| 763 | `use_hand_cursor` | 8 | 1.7s |  |
| 764 | `variable_args` | 5 | 1.8s |  |
| 765 | `video_prototype_lazy` | 21 | 2.0s |  |
| 766 | `video_prototype_lazy_swf6_child` | 8 | 1.8s |  |
| 767 | `video_width_height` | 19 | 27.3s |  |
| 768 | `virtual_property_recursion_double_swf6` | 11 | 1.6s |  |
| 769 | `virtual_property_recursion_double_swf7` | 523 | 36.7s |  |
| 770 | `virtual_property_recursion_scope` | 11 | 2.6s |  |
| 771 | `virtual_property_recursion_swf6` | 6 | 2.5s |  |
| 772 | `virtual_property_recursion_swf7` | 262 | 2.4s |  |
| 773 | `waitforframe` | 7 | 3.2s |  |
| 774 | `waitforframe2` | 16 | 2.5s |  |
| 775 | `watch` | 117 | 2.8s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 776 | `watch_infinite_recursion` | 1 | 2.5s |  |
| 777 | `watch_proto_recursion` | 1 | 2.5s |  |
| 778 | `watch_recursion_double_swf6` | 46 | 2.6s |  |
| 779 | `watch_recursion_double_swf7` | 3118 | 2.6s |  |
| 780 | `watch_recursion_swf6` | 18 | 2.5s |  |
| 781 | `watch_recursion_swf7` | 1042 | 1.5s |  |
| 782 | `watch_textfield` | 12 | 3.5s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 783 | `watch_virtual_property` | 60 | 2.5s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 784 | `watch_virtual_property_proto` | 2 | 26.1s | [74](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/OBJECT_WATCH_PLAN.md) |
| 785 | `with` | 46 | 2.5s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 786 | `with_return` | 2 | 2.4s |  |
| 787 | `with_variable_scopes` | 43 | 2.6s | [114](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/WITH_SCOPE_PLAN.md) |
| 788 | `xml` | 15 | 2.5s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 789 | `xml_append_child` | 28 | 2.5s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 790 | `xml_append_child_with_parent` | 20 | 2.5s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 791 | `xml_attributes_read` | 4 | 2.4s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 792 | `xml_cdata` | 11 | 2.4s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 793 | `xml_child_nodes_edge_cases` | 4 | 2.4s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 794 | `xml_clone_expandos` | 19 | 2.4s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 795 | `xml_constructor_stored_ignore_white` | 6 | 2.5s |  |
| 796 | `xml_first_last_child` | 8 | 2.4s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 797 | `xml_getbytes` | 17 | 2.5s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 798 | `xml_has_child_nodes` | 3 | 43.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 799 | `xml_idmap` | 21 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 800 | `xml_ignore_comments` | 21 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 801 | `xml_ignore_white` | 34 | 2.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 802 | `xml_insert_before` | 20 | 2.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 803 | `xml_inspect_createmethods` | 15 | 2.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 804 | `xml_inspect_doctype` | 7 | 2.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 805 | `xml_inspect_parsexml` | 62 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 806 | `xml_inspect_xmldecl` | 7 | 2.5s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 807 | `xml_load` | 2 | 2.6s | [97](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN.md) [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 808 | `xml_namespaces` | 203 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 809 | `xml_parent_and_child` | 5 | 2.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 810 | `xml_remove_node` | 22 | 2.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 811 | `xml_reparenting` | 14 | 27.0s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 812 | `xml_siblings` | 10 | 2.6s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 813 | `xml_socket` | 8 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 814 | `xml_socket_close_in_handler` | 6 | 2.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 815 | `xml_socket_connect_null` | 12 | 28.2s |  |
| 816 | `xml_socket_on_data` | 7 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 817 | `xml_socket_segmented` | 29 | 1.2s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 818 | `xml_status_mismatched_tags` | 63 | 2.8s |  |
| 819 | `xml_stringify_utf16` | 4 | 2.9s |  |
| 820 | `xml_to_string` | 13 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 821 | `xml_to_string_comment` | 1 | 2.7s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 822 | `xml_unescaping` | 23 | 2.9s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |
| 823 | `xmlnode_proto` | 1 | 2.8s | [115](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/XML_PLAN.md) |

## Ruffle-Matched Tests

**8 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `asnative_instrument` | 172 | 172 | 2.7s |  |
| 2 | `edittext_onscroller` | 8 | 8 | 2.2s |  |
| 3 | `global_instance_decls` | 331 | 808 | 2.6s | [47](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GEOMETRY_CLASSES_PLAN.md) [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 4 | `jump_to_header` | 1 | 1 | 26.3s |  |
| 5 | `movieclip_library_state_values` | 2 | 9 | 2.0s | [58](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_PLAN.md) [59](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/LOADMOVIE_REMAINING_PLAN.md) [66](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/MOVIECLIP_PLAN.md) |
| 6 | `netstream_prototype_lazy` | 3 | 3 | 2.3s |  |
| 7 | `target_paths/swf5` | 654 | 654 | 1.0s |  |
| 8 | `target_paths/swf6` | 654 | 654 | 1.0s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**28 tests** within reach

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
| 13 | `xml_stringification_error_stops_later_attribute_conversions` | 69.2% | 9 | 13 | 4 |  |
| 14 | `localconnection_serialize_deep_prototype_error` | 66.7% | 4 | 6 | 2 |  |
| 15 | `localconnection_sibling_reference_state` | 66.7% | 4 | 6 | 2 |  |
| 16 | `netconnection_serialize_strict_array_xml_stringification_error` | 66.7% | 8 | 12 | 4 |  |
| 17 | `shared_object_serialize_amf0_xml_array_stringification_error` | 66.7% | 4 | 6 | 2 |  |
| 18 | `shared_object_serialize_amf0_xml_stringification_error` | 66.7% | 4 | 6 | 2 |  |
| 19 | `bitmapdata_copypixels_alpha_point` | 65.5% | 95 | 145 | 50 |  |
| 20 | `xml_loaded` | 64.1% | 50 | 78 | 28 |  |
| 21 | `xml_prototype_lazy` | 62.5% | 5 | 8 | 3 |  |
| 22 | `bitmapdata_copypixels_alpha_point_properties` | 60.6% | 20 | 33 | 13 |  |
| 23 | `localconnection_shared_reference_table` | 60.0% | 9 | 15 | 6 |  |
| 24 | `shared_object_serialize_amf0_xml_stringification_error_persists` | 60.0% | 3 | 5 | 2 |  |
| 25 | `localconnection_deserialize_amf0_date_native_constructor` | 57.1% | 4 | 7 | 3 |  |
| 26 | `text_field_movie_clip_loader_own_listeners` | 53.6% | 15 | 28 | 13 |  |
| 27 | `jump_to_unknown_tag` | 50.0% | 1 | 2 | 1 |  |
| 28 | `print_job_prototype_lazy` | 50.0% | 3 | 6 | 3 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**51 tests** with output mismatch, sorted by match rate (best first)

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
| 13 | `xml_stringification_error_stops_later_attribute_conversions` | 69.2% | 9/13 | 13 | 13 |  |
| 14 | `localconnection_serialize_deep_prototype_error` | 66.7% | 4/6 | 6 | 6 |  |
| 15 | `localconnection_sibling_reference_state` | 66.7% | 4/6 | 6 | 6 |  |
| 16 | `netconnection_serialize_strict_array_xml_stringification_error` | 66.7% | 8/12 | 12 | 12 |  |
| 17 | `shared_object_serialize_amf0_xml_array_stringification_error` | 66.7% | 4/6 | 6 | 6 |  |
| 18 | `shared_object_serialize_amf0_xml_stringification_error` | 66.7% | 4/6 | 6 | 6 |  |
| 19 | `bitmapdata_copypixels_alpha_point` | 65.5% | 95/145 | 140 | 145 |  |
| 20 | `xml_loaded` | 64.1% | 50/78 | 78 | 78 |  |
| 21 | `xml_prototype_lazy` | 62.5% | 5/8 | 8 | 8 |  |
| 22 | `bitmapdata_copypixels_alpha_point_properties` | 60.6% | 20/33 | 33 | 33 |  |
| 23 | `localconnection_shared_reference_table` | 60.0% | 9/15 | 15 | 15 |  |
| 24 | `shared_object_serialize_amf0_xml_stringification_error_persists` | 60.0% | 3/5 | 5 | 5 |  |
| 25 | `localconnection_deserialize_amf0_date_native_constructor` | 57.1% | 4/7 | 7 | 7 |  |
| 26 | `text_field_movie_clip_loader_own_listeners` | 53.6% | 15/28 | 28 | 28 |  |
| 27 | `jump_to_unknown_tag` | 50.0% | 1/2 | 1 | 2 |  |
| 28 | `print_job_prototype_lazy` | 50.0% | 3/6 | 6 | 6 |  |
| 29 | `displacementmapfilter_components` | 48.0% | 24/50 | 50 | 50 |  |
| 30 | `text_field_prototype_lazy` | 44.4% | 4/9 | 9 | 9 |  |
| 31 | `netconnection_deserialize_amf0/date_xml_edge_cases` | 42.9% | 27/63 | 63 | 62 |  |
| 32 | `localconnection_serialize_strict_array_xml_stringification_error` | 34.6% | 9/26 | 26 | 26 |  |
| 33 | `global_proto_decls` | 33.8% | 1543/4562 | 4512 | 4562 | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 34 | `localconnection_serialize_xml_node` | 33.3% | 2/6 | 6 | 6 |  |
| 35 | `sandbox_type_remote` | 33.3% | 1/3 | 2 | 3 | [110](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/UNCOVERED_SMALL_TESTS_PLAN.md) |
| 36 | `button_prototype_lazy` | 28.6% | 2/7 | 7 | 7 |  |
| 37 | `localconnection_deserialize_amf0_date_constructor_throws` | 25.0% | 3/12 | 7 | 12 |  |
| 38 | `netconnection_deserialize_amf0/constructor_probe` | 20.6% | 13/63 | 61 | 63 |  |
| 39 | `localconnection_deserialize_amf0_date_mutating_global_getter` | 20.0% | 2/10 | 7 | 10 |  |
| 40 | `set_property_values/swf4` | 19.9% | 346/1743 | 1743 | 1571 |  |
| 41 | `netconnection_deserialize_amf0/date_constructor_throws` | 18.4% | 9/49 | 42 | 49 |  |
| 42 | `globals_monkeypatch` | 16.0% | 49/306 | 222 | 306 |  |
| 43 | `bitmapdata_generatefilterrect` | 15.4% | 8/52 | 52 | 52 |  |
| 44 | `localconnection_deserialize_date_invalid_binding` | 14.3% | 2/14 | 4 | 14 |  |
| 45 | `netconnection_serialize_argument_order` | 14.3% | 2/14 | 10 | 14 |  |
| 46 | `lazy_prototype_primitive` | 14.0% | 6/43 | 43 | 43 |  |
| 47 | `localconnection_deserialize_amf0_constructor_probe` | 12.3% | 7/57 | 55 | 57 |  |
| 48 | `global_proto_decls_delete` | 11.6% | 481/4158 | 4104 | 4158 | [49](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_PLAN.md) |
| 49 | `rotation_table` | 11.1% | 4/36 | 36 | 36 |  |
| 50 | `localconnection_deserialize_amf0_date_argument_order` | 10.0% | 3/30 | 16 | 30 |  |
| 51 | `external_interface_monkeypatch` | 2.9% | 4/139 | 65 | 139 |  |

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
| | *(tests not in any document)* | 383 | 332 | 51 |
