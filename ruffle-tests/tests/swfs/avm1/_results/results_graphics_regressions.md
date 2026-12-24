# Graphics vs Trace Mode Differences

Trace: 855/882 passing | Graphics: 823/882 passing

## Graphics Regressions (32 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `bitmapdata_copypixels_alpha_point` | Output Mismatch | 95/145 lines match |
| 2 | `bitmapdata_copypixels_alpha_point_properties` | Output Mismatch | 20/33 lines match |
| 3 | `bitmapdata_generatefilterrect` | Output Mismatch | 8/52 lines match |
| 4 | `displacementmapfilter_components` | Output Mismatch | 24/50 lines match |
| 5 | `localconnection_deserialize_amf0_constructor_probe` | Output Mismatch | 7/57 lines match |
| 6 | `localconnection_deserialize_amf0_date_argument_order` | Output Mismatch | 3/30 lines match |
| 7 | `localconnection_deserialize_amf0_date_constructor_throwing_callback` | Output Mismatch | 7/8 lines match |
| 8 | `localconnection_deserialize_amf0_date_constructor_throws` | Output Mismatch | 3/12 lines match |
| 9 | `localconnection_deserialize_amf0_date_mutating_global_getter` | Output Mismatch | 2/10 lines match |
| 10 | `localconnection_deserialize_amf0_date_native_constructor` | Output Mismatch | 4/7 lines match |
| 11 | `localconnection_deserialize_date_invalid_binding` | Output Mismatch | 2/14 lines match |
| 12 | `localconnection_serialize_deep_prototype_error` | Output Mismatch | 4/6 lines match |
| 13 | `localconnection_serialize_strict_array_xml_stringification_error` | Output Mismatch | 9/26 lines match |
| 14 | `localconnection_serialize_top_level_array_references` | Output Mismatch | 8/10 lines match |
| 15 | `localconnection_serialize_xml_node` | Output Mismatch | 2/6 lines match |
| 16 | `localconnection_serialize_xml_node_array` | Output Mismatch | 12/13 lines match |
| 17 | `localconnection_shared_reference_table` | Output Mismatch | 9/15 lines match |
| 18 | `localconnection_sibling_reference_state` | Output Mismatch | 4/6 lines match |
| 19 | `localconnection_xml_reference_slot_behavior` | Output Mismatch | 34/43 lines match |
| 20 | `netconnection_deserialize_amf0/array_constructor_unavailable` | Output Mismatch | 20/22 lines match |
| 21 | `netconnection_deserialize_amf0/constructor_probe` | Output Mismatch | 13/63 lines match |
| 22 | `netconnection_deserialize_amf0/date_constructor_throws` | Output Mismatch | 9/49 lines match |
| 23 | `netconnection_deserialize_amf0/date_xml_edge_cases` | Output Mismatch | 27/63 lines match |
| 24 | `netconnection_deserialize_amf0/ecma_array_length` | Output Mismatch | 8/10 lines match |
| 25 | `netconnection_serialize_argument_order` | Output Mismatch | 2/14 lines match |
| 26 | `netconnection_serialize_strict_array_xml_stringification_error` | Output Mismatch | 8/12 lines match |
| 27 | `netconnection_serialize_xml_node` | Output Mismatch | 7/8 lines match |
| 28 | `rotation_table` | Output Mismatch | 4/36 lines match |
| 29 | `shared_object_serialize_amf0_xml_array_stringification_error` | Output Mismatch | 4/6 lines match |
| 30 | `shared_object_serialize_amf0_xml_stringification_error` | Output Mismatch | 4/6 lines match |
| 31 | `shared_object_serialize_amf0_xml_stringification_error_persists` | Output Mismatch | 3/5 lines match |
| 32 | `xml_stringification_error_stops_later_attribute_conversions` | Output Mismatch | 9/13 lines match |

## Graphics Improvements (0 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

No improvements.
