# Graphics vs Trace Mode Differences

Trace: 874/882 passing | Graphics: 876/882 passing

## Graphics Regressions (1 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `get_variable_in_scope` | Output Mismatch | 1/30 lines match |

## Graphics Improvements (3 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `asnative_instrument` | Ruffle Matched | 1/173 lines match |
| 2 | `external_interface_monkeypatch` | Output Mismatch | 4/139 lines match |
| 3 | `netconnection_deserialize_amf0/array_constructor_unavailable` | Output Mismatch | 20/22 lines match |
