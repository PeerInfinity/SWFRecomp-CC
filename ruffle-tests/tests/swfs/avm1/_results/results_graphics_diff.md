# Ruffle Test Results Diff

**Previous:** `48f6ca5978c0` (2026-12-23T21:13:53.417145+00:00)
**Current:** `12953aa24a8f` (2026-12-23T23:04:29.947206+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 799 | 823 | +24 |
| Total | 873 | 882 | +9 |
| Pass rate | 91.5% | 93.3% | +1.8% |
| Mismatched lines | 11683 | 10784 | -899 |
|   Decreased | | | -899 |

## Newly Passing (15)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `allow_networking` | output_mismatch | 16/136 | 136/136 |
| `allow_networking__internal` | output_mismatch | 35/126 | 126/126 |
| `allow_networking__none` | output_mismatch | 14/81 | 81/81 |
| `file_reference_download_cancel_request` | output_mismatch | 7/14 | 14/14 |
| `file_reference_download_request` | output_mismatch | 6/78 | 78/78 |
| `file_reference_post_data` | output_mismatch | 3/13 | 13/13 |
| `load_vars_allow_networking` | output_mismatch | 1/48 | 48/48 |
| `load_vars_allow_networking__internal` | output_mismatch | 1/43 | 43/43 |
| `load_vars_allow_networking__none` | output_mismatch | 1/35 | 35/35 |
| `shared_object` | output_mismatch | 3/4 | 4/4 |
| `shared_object_deserialize_amf0_date_reference_limit` | output_mismatch | 0/4 | 4/4 |
| `shared_object_deserialize_amf0_hidden_date_binding` | output_mismatch | 3/5 | 5/5 |
| `shared_object_deserialize_amf0_strict_array_date_fallback` | output_mismatch | 1/12 | 12/12 |
| `shared_object_localhost_network` | output_mismatch | 0/2 | 2/2 |
| `system_capabilities_player_type` | output_mismatch | 1/2 | 2/2 |

## Added Tests (9)

| Test | Status | Lines |
|------|--------|-------|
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
