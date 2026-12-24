# Graphics vs Trace Mode Differences

Trace: 869/882 passing | Graphics: 874/882 passing

## Graphics Regressions (1 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `netconnection_deserialize_amf0/array_constructor_unavailable` | Output Mismatch | 20/22 lines match |

## Graphics Improvements (6 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `date` | Output Mismatch | 6289/6335 lines match |
| 2 | `edittext_onscroller` | Ruffle Matched | 6/14 lines match |
| 3 | `global_proto_decls` | Output Mismatch | 1610/4562 lines match |
| 4 | `set_property_values/swf4` | Output Mismatch | 346/1743 lines match |
| 5 | `target_paths/swf5` | Ruffle Matched | 200/854 lines match |
| 6 | `target_paths/swf6` | Ruffle Matched | 200/854 lines match |
