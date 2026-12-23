# Ruffle Test Results Diff

**Previous:** `627aab5cee57` (2026-12-02T19:18:28.219824+00:00)
**Current:** `48f6ca5978c0` (2026-12-23T21:13:53.417145+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 777 | 799 | +22 |
| Total | 802 | 873 | +71 |
| Pass rate | 96.9% | 91.5% | -5.4% |
| Mismatched lines | 10692 | 11683 | +991 |

## Status Changed (1)

| Test | Previous | Current | Lines (prev) | Lines (now) |
|------|----------|---------|--------------|-------------|
| `global_instance_decls` | output_mismatch | ruffle_matched | 39/758 | 39/758 |

## Added Tests (71)

| Test | Status | Lines |
|------|--------|-------|
| `allow_networking` | output_mismatch | 16/136 |
| `allow_networking__internal` | output_mismatch | 35/126 |
| `allow_networking__none` | output_mismatch | 14/81 |
| `bitmapdata_copypixels_alpha_point` | output_mismatch | 95/145 |
| `bitmapdata_copypixels_alpha_point_infinity` | pass | 8/8 |
| `bitmapdata_copypixels_alpha_point_properties` | output_mismatch | 20/33 |
| `bitmapdata_generatefilterrect` | output_mismatch | 8/52 |
| `button_nested` | output_mismatch | 16/19 |
| `depth_replacement_referencing` | pass | 1/1 |
| `displacement_map_filter_disposed_map` | pass | 5/5 |
| `file_reference_download_cancel_request` | output_mismatch | 7/14 |
| `file_reference_download_request` | output_mismatch | 6/78 |
| `file_reference_post_data` | output_mismatch | 3/13 |
| `jump_to_header` | ruffle_matched | 1/2 |
| `jump_to_unknown_tag` | output_mismatch | 1/2 |
| `load_vars_allow_networking` | output_mismatch | 1/48 |
| `load_vars_allow_networking__internal` | output_mismatch | 1/43 |
| `load_vars_allow_networking__none` | output_mismatch | 1/35 |
| `local_connection_hidden_date_constructor` | pass | 1/1 |
| `localconnection_array_constructor_failure` | pass | 10/10 |
| `localconnection_array_constructor_null` | pass | 7/7 |
| `localconnection_array_constructor_throws` | pass | 8/8 |
| `localconnection_deserialize_amf0_constructor_probe` | output_mismatch | 7/57 |
| `localconnection_deserialize_amf0_date_argument_order` | output_mismatch | 3/30 |
| `localconnection_deserialize_amf0_date_constructor_throwing_callback` | output_mismatch | 7/8 |
| `localconnection_deserialize_amf0_date_constructor_throws` | output_mismatch | 3/12 |
| `localconnection_deserialize_amf0_date_mutating_global_getter` | output_mismatch | 2/10 |
| `localconnection_deserialize_amf0_date_native_constructor` | output_mismatch | 4/7 |
| `localconnection_deserialize_date_invalid_binding` | output_mismatch | 2/14 |
| `localconnection_serialize_deep_prototype_error` | output_mismatch | 4/6 |
| `localconnection_serialize_inherited_throwing_getter` | pass | 5/5 |
| `localconnection_serialize_strict_array_xml_stringification_error` | output_mismatch | 9/26 |
| `localconnection_serialize_top_level_array_references` | output_mismatch | 8/10 |
| `localconnection_serialize_xml_node` | output_mismatch | 2/6 |
| `localconnection_serialize_xml_node_array` | output_mismatch | 12/13 |
| `localconnection_shared_reference_table` | output_mismatch | 9/15 |
| `localconnection_sibling_reference_state` | output_mismatch | 4/6 |
| `localconnection_xml_reference_receive_cache` | pass | 3/3 |
| `localconnection_xml_reference_slot_behavior` | output_mismatch | 34/43 |
| `netconnection_deserialize_amf0/array_constructor_unavailable` | output_mismatch | 20/22 |
| `netconnection_deserialize_amf0/constructor_probe` | output_mismatch | 13/63 |
| `netconnection_deserialize_amf0/date_constructor_throws` | output_mismatch | 9/49 |
| `netconnection_deserialize_amf0/date_xml_edge_cases` | output_mismatch | 27/62 |
| `netconnection_deserialize_amf0/ecma_array_length` | output_mismatch | 8/10 |
| `netconnection_deserialize_amf0/malformed_xml` | pass | 14/14 |
| `netconnection_deserialize_amf0/unsupported_value` | pass | 8/8 |
| `netconnection_serialize_argument_order` | output_mismatch | 2/14 |
| `netconnection_serialize_strict_array_xml_stringification_error` | output_mismatch | 8/12 |
| `netconnection_serialize_top_level_primitives` | pass | 6/6 |
| `netconnection_serialize_xml_node` | output_mismatch | 7/8 |
| `rotation_table` | output_mismatch | 4/36 |
| `shared_object_deserialize_amf0_date_constructor_fallbacks` | pass | 4/4 |
| `shared_object_deserialize_amf0_date_lookup_without_date` | pass | 5/5 |
| `shared_object_deserialize_amf0_date_reference_limit` | output_mismatch | 0/4 |
| `shared_object_deserialize_amf0_hidden_date_binding` | output_mismatch | 3/5 |
| `shared_object_deserialize_amf0_native_date_constructor_declines` | pass | 1/1 |
| `shared_object_deserialize_amf0_native_date_without_constructor` | pass | 1/1 |
| `shared_object_deserialize_amf0_strict_array_date_detection` | pass | 4/4 |
| `shared_object_deserialize_amf0_strict_array_date_fallback` | output_mismatch | 1/12 |
| `shared_object_serialize_amf0_xml_array_stringification_error` | output_mismatch | 4/6 |
| `shared_object_serialize_amf0_xml_attribute_throw` | pass | 5/5 |
| `shared_object_serialize_amf0_xml_stringification_error` | output_mismatch | 4/6 |
| `shared_object_serialize_amf0_xml_stringification_error_persists` | output_mismatch | 3/5 |
| `shared_object_serialize_xml_node_unsupported` | pass | 2/2 |
| `system_capabilities_player_type` | output_mismatch | 1/2 |
| `unload_movie_no_target` | pass | 4/4 |
| `unload_movie_removed_clip` | pass | 5/5 |
| `unload_movie_removed_clip_targets` | output_mismatch | 12/14 |
| `xml_constructor_stored_ignore_white` | pass | 6/6 |
| `xml_loaded` | output_mismatch | 50/78 |
| `xml_stringification_error_stops_later_attribute_conversions` | output_mismatch | 9/13 |
