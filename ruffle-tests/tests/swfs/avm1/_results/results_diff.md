# Ruffle Test Results Diff

**Previous:** `b2dad8083129` (2026-12-24T23:14:15.256515+00:00)
**Current:** `ac363c83e466` (2026-12-25T00:48:09.884835+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 874 | 876 | +2 |
| Total | 882 | 882 | 0 |
| Pass rate | 99.1% | 99.3% | +0.2% |
| Mismatched lines | 4181 | 3841 | -340 |
|   Decreased | | | -368 |
|   Increased | | | +28 |

## Newly Passing (3)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `asnative_instrument` | ruffle_matched | 1/173 | 173/173 |
| `external_interface_monkeypatch` | output_mismatch | 4/139 | 139/139 |
| `netconnection_deserialize_amf0/array_constructor_unavailable` | output_mismatch | 20/22 | 22/22 |

## Newly Failing (1)

| Test | New Status | Lines (prev) | Lines (now) |
|------|-----------|--------------|-------------|
| `get_variable_in_scope` | output_mismatch | 29/29 | 1/29 |

## Line Count Changed (2)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `global_instance_decls` | ruffle_matched | 25/758 | 80/758 | -55 |
| `globals_monkeypatch` | output_mismatch | 49/306 | 53/306 | -4 |
