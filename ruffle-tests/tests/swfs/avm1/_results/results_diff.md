# Ruffle Test Results Diff

**Previous:** `b00e795b9675` (2026-12-06T08:54:00.264411+00:00)
**Current:** `48f6ca5978c0` (2026-12-13T08:57:57.274388+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 777 | 791 | +14 |
| Total | 809 | 838 | +29 |
| Pass rate | 96.0% | 94.4% | -1.6% |
| Mismatched lines | 11093 | 11346 | +253 |

## Added Tests (29)

| Test | Status | Lines |
|------|--------|-------|
| `depth_replacement_referencing` | pass | 1/1 |
| `local_connection_hidden_date_constructor` | pass | 1/1 |
| `localconnection_array_constructor_failure` | pass | 5/5 |
| `localconnection_array_constructor_null` | pass | 7/7 |
| `localconnection_array_constructor_throws` | pass | 8/8 |
| `localconnection_deserialize_amf0_constructor_probe` | output_mismatch | 7/57 |
| `localconnection_deserialize_amf0_date_argument_order` | output_mismatch | 3/30 |
| `localconnection_deserialize_amf0_date_constructor_throwing_callback` | output_mismatch | 7/8 |
| `localconnection_deserialize_amf0_date_constructor_throws` | output_mismatch | 3/12 |
| `localconnection_deserialize_amf0_date_mutating_global_getter` | output_mismatch | 2/10 |
| `localconnection_deserialize_amf0_date_native_constructor` | output_mismatch | 4/7 |
| `localconnection_deserialize_date_invalid_binding` | output_mismatch | 2/14 |
| `netconnection_deserialize_amf0/array_constructor_unavailable` | output_mismatch | 20/22 |
| `netconnection_deserialize_amf0/constructor_probe` | output_mismatch | 13/63 |
| `netconnection_deserialize_amf0/date_constructor_throws` | output_mismatch | 9/49 |
| `netconnection_deserialize_amf0/date_xml_edge_cases` | output_mismatch | 27/62 |
| `netconnection_deserialize_amf0/malformed_xml` | pass | 14/14 |
| `shared_object_deserialize_amf0_date_constructor_fallbacks` | pass | 4/4 |
| `shared_object_deserialize_amf0_date_lookup_without_date` | pass | 5/5 |
| `shared_object_deserialize_amf0_hidden_date_binding` | output_mismatch | 3/5 |
| `shared_object_deserialize_amf0_native_date_constructor_declines` | pass | 1/1 |
| `shared_object_deserialize_amf0_native_date_without_constructor` | pass | 1/1 |
| `shared_object_deserialize_amf0_strict_array_date_detection` | pass | 4/4 |
| `shared_object_deserialize_amf0_strict_array_date_fallback` | output_mismatch | 1/12 |
| `system_capabilities_player_type` | output_mismatch | 1/2 |
| `unload_movie_no_target` | pass | 4/4 |
| `unload_movie_removed_clip` | pass | 5/5 |
| `unload_movie_removed_clip_targets` | output_mismatch | 12/14 |
| `xml_constructor_stored_ignore_white` | pass | 6/6 |

## Line Count Changed (1)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `button_nested` | output_mismatch | 13/16 | 16/19 | 0 |
