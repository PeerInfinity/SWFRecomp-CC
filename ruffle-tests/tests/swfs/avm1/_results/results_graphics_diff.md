# Ruffle Test Results Diff

**Previous:** `12953aa24a8f` (2026-12-24T00:32:33.257852+00:00)
**Current:** `0d4c9e000d0e` (2026-12-24T01:56:51.260965+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 823 | 855 | +32 |
| Total | 882 | 882 | 0 |
| Pass rate | 93.3% | 96.9% | +3.6% |
| Mismatched lines | 10784 | 10310 | -474 |
|   Decreased | | | -474 |

## Newly Passing (32)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `bitmapdata_copypixels_alpha_point` | output_mismatch | 95/145 | 145/145 |
| `bitmapdata_copypixels_alpha_point_properties` | output_mismatch | 20/33 | 33/33 |
| `bitmapdata_generatefilterrect` | output_mismatch | 8/52 | 52/52 |
| `displacementmapfilter_components` | output_mismatch | 24/50 | 50/50 |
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
| `rotation_table` | output_mismatch | 4/36 | 36/36 |
| `shared_object_serialize_amf0_xml_array_stringification_error` | output_mismatch | 4/6 | 6/6 |
| `shared_object_serialize_amf0_xml_stringification_error` | output_mismatch | 4/6 | 6/6 |
| `shared_object_serialize_amf0_xml_stringification_error_persists` | output_mismatch | 3/5 | 5/5 |
| `xml_stringification_error_stops_later_attribute_conversions` | output_mismatch | 9/13 | 13/13 |

## Line Count Changed (1)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `global_instance_decls` | ruffle_matched | 427/758 | 427/758 | 0 |
