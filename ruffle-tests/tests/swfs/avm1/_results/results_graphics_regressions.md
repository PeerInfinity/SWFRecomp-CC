# Graphics vs Trace Mode Differences

Trace: 798/864 passing | Graphics: 823/882 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (12 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `allow_networking` | Output Mismatch | 16/136 lines match |
| 2 | `allow_networking__internal` | Output Mismatch | 8/130 lines match |
| 3 | `allow_networking__none` | Output Mismatch | 14/92 lines match |
| 4 | `file_reference_download_cancel_request` | Output Mismatch | 7/14 lines match |
| 5 | `file_reference_download_request` | Output Mismatch | 6/78 lines match |
| 6 | `file_reference_post_data` | Output Mismatch | 3/13 lines match |
| 7 | `shared_object` | Output Mismatch | 3/4 lines match |
| 8 | `shared_object_deserialize_amf0_date_reference_limit` | Output Mismatch | 0/4 lines match |
| 9 | `shared_object_deserialize_amf0_hidden_date_binding` | Output Mismatch | 3/5 lines match |
| 10 | `shared_object_deserialize_amf0_strict_array_date_fallback` | Output Mismatch | 1/12 lines match |
| 11 | `shared_object_localhost_network` | Output Mismatch | 0/2 lines match |
| 12 | `system_capabilities_player_type` | Output Mismatch | 1/2 lines match |
