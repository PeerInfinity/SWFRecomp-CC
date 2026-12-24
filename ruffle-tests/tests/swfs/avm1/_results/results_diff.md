# Ruffle Test Results Diff

**Previous:** `48f6ca5978c0` (2026-12-20T09:47:39.297000+00:00)
**Current:** `0d4c9e000d0e` (2026-12-24T00:35:24.571600+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 798 | 855 | +57 |
| Total | 864 | 882 | +18 |
| Pass rate | 92.4% | 96.9% | +4.5% |
| Mismatched lines | 11494 | 10310 | -1184 |
|   Decreased | | | -1186 |

## Newly Passing (41)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `allow_networking` | output_mismatch | 16/136 | 136/136 |
| `allow_networking__internal` | output_mismatch | 8/130 | 126/126 |
| `allow_networking__none` | output_mismatch | 14/81 | 81/81 |
| `bitmapdata_generatefilterrect` | output_mismatch | 8/52 | 52/52 |
| `displacementmapfilter_components` | output_mismatch | 24/50 | 50/50 |
| `file_reference_download_cancel_request` | output_mismatch | 7/14 | 14/14 |
| `file_reference_download_request` | output_mismatch | 6/78 | 78/78 |
| `file_reference_post_data` | output_mismatch | 3/13 | 13/13 |
| `localconnection_deserialize_amf0_constructor_probe` | output_mismatch | 7/57 | 57/57 |
| `localconnection_deserialize_amf0_date_argument_order` | output_mismatch | 3/30 | 30/30 |
| `localconnection_deserialize_amf0_date_constructor_throwing_callback` | output_mismatch | 7/8 | 8/8 |
| `localconnection_deserialize_amf0_date_constructor_throws` | output_mismatch | 3/12 | 12/12 |
| `localconnection_deserialize_amf0_date_mutating_global_getter` | output_mismatch | 2/10 | 10/10 |
| `localconnection_deserialize_amf0_date_native_constructor` | output_mismatch | 4/7 | 7/7 |
| `localconnection_deserialize_date_invalid_binding` | output_mismatch | 2/14 | 14/14 |
| `localconnection_serialize_deep_prototype_error` | output_mismatch | 4/6 | 6/6 |
| `localconnection_serialize_strict_array_xml_stringification_error` | output_mismatch | 9/26 | 26/26 |
| `localconnection_serialize_top_level_array_references` | output_mismatch | 8/10 | 10/10 |
| `localconnection_serialize_xml_node` | output_mismatch | 2/6 | 6/6 |
| `localconnection_serialize_xml_node_array` | output_mismatch | 12/13 | 13/13 |
| `localconnection_shared_reference_table` | output_mismatch | 9/15 | 15/15 |
| `localconnection_sibling_reference_state` | output_mismatch | 4/6 | 6/6 |
| `localconnection_xml_reference_slot_behavior` | output_mismatch | 34/43 | 43/43 |
| `netconnection_deserialize_amf0/array_constructor_unavailable` | output_mismatch | 20/22 | 22/22 |
| `netconnection_deserialize_amf0/constructor_probe` | output_mismatch | 13/63 | 63/63 |
| `netconnection_deserialize_amf0/date_constructor_throws` | output_mismatch | 9/49 | 49/49 |
| `netconnection_deserialize_amf0/date_xml_edge_cases` | output_mismatch | 27/62 | 62/62 |
| `netconnection_deserialize_amf0/ecma_array_length` | output_mismatch | 8/10 | 10/10 |
| `netconnection_serialize_argument_order` | output_mismatch | 2/14 | 14/14 |
| `netconnection_serialize_strict_array_xml_stringification_error` | output_mismatch | 8/12 | 12/12 |
| `netconnection_serialize_xml_node` | output_mismatch | 7/8 | 8/8 |
| `shared_object` | output_mismatch | 3/4 | 4/4 |
| `shared_object_deserialize_amf0_date_reference_limit` | output_mismatch | 0/4 | 4/4 |
| `shared_object_deserialize_amf0_hidden_date_binding` | output_mismatch | 3/5 | 5/5 |
| `shared_object_deserialize_amf0_strict_array_date_fallback` | output_mismatch | 1/12 | 12/12 |
| `shared_object_localhost_network` | output_mismatch | 0/2 | 2/2 |
| `shared_object_serialize_amf0_xml_array_stringification_error` | output_mismatch | 4/6 | 6/6 |
| `shared_object_serialize_amf0_xml_stringification_error` | output_mismatch | 4/6 | 6/6 |
| `shared_object_serialize_amf0_xml_stringification_error_persists` | output_mismatch | 3/5 | 5/5 |
| `system_capabilities_player_type` | output_mismatch | 1/2 | 2/2 |
| `xml_stringification_error_stops_later_attribute_conversions` | output_mismatch | 9/13 | 13/13 |

## Added Tests (18)

| Test | Status | Lines |
|------|--------|-------|
| `bitmapdata_copypixels_alpha_point` | pass | 145/145 |
| `bitmapdata_copypixels_alpha_point_infinity` | pass | 8/8 |
| `bitmapdata_copypixels_alpha_point_properties` | pass | 33/33 |
| `jump_to_header` | ruffle_matched | 1/2 |
| `jump_to_unknown_tag` | output_mismatch | 1/2 |
| `load_vars_allow_networking` | pass | 48/48 |
| `load_vars_allow_networking__internal` | pass | 43/43 |
| `load_vars_allow_networking__none` | pass | 35/35 |
| `rotation_table` | pass | 36/36 |
| `shared_object__reload` | pass | 20/20 |
| `shared_object_deserialize_amf0_date_constructor_fallbacks__reload` | pass | 23/23 |
| `shared_object_deserialize_amf0_date_lookup_without_date__reload` | pass | 5/5 |
| `shared_object_deserialize_amf0_native_date_constructor_declines__reload` | pass | 4/4 |
| `shared_object_deserialize_amf0_native_date_without_constructor__reload` | pass | 4/4 |
| `shared_object_deserialize_amf0_strict_array_date_detection__reload` | pass | 12/12 |
| `shared_object_self_ref__reload` | pass | 6/6 |
| `shared_object_serialize_xml_node_unsupported__reload` | pass | 5/5 |
| `system_capabilities_player_type__air` | pass | 2/2 |

## Line Count Changed (2)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `global_instance_decls` | ruffle_matched | 39/758 | 427/758 | -388 |
| `sandbox_type_remote` | output_mismatch | 1/3 | 1/3 | 0 |
