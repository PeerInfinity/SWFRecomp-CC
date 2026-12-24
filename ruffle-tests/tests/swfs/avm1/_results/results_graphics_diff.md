# Ruffle Test Results Diff

**Previous:** `6d130077c6ca` (2026-12-24T21:56:56.861833+00:00)
**Current:** `b2dad8083129` (2026-12-24T22:59:20.172084+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 869 | 874 | +5 |
| Total | 882 | 882 | 0 |
| Pass rate | 98.5% | 99.1% | +0.6% |
| Mismatched lines | 10512 | 4181 | -6331 |
|   Decreased | | | -6345 |
|   Increased | | | +14 |

## Newly Passing (6)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `date` | output_mismatch | 6289/6335 | 6335/6335 |
| `edittext_onscroller` | ruffle_matched | 6/14 | 14/14 |
| `global_proto_decls` | output_mismatch | 1610/4562 | 4562/4562 |
| `set_property_values/swf4` | output_mismatch | 346/1571 | 1571/1571 |
| `target_paths/swf5` | ruffle_matched | 200/854 | 854/854 |
| `target_paths/swf6` | ruffle_matched | 200/854 | 854/854 |

## Newly Failing (1)

| Test | New Status | Lines (prev) | Lines (now) |
|------|-----------|--------------|-------------|
| `netconnection_deserialize_amf0/array_constructor_unavailable` | output_mismatch | 22/22 | 20/22 |

## Status Changed (1)

| Test | Previous | Current | Lines (prev) | Lines (now) |
|------|----------|---------|--------------|-------------|
| `global_proto_decls_delete` | output_mismatch | ruffle_matched | 476/4158 | 1282/4158 |

## Line Count Changed (1)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `global_instance_decls` | ruffle_matched | 37/758 | 25/758 | +12 |
