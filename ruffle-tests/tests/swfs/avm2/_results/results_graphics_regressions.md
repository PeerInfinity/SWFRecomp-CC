# Graphics vs Trace Mode Differences

Trace: 1358/1391 passing | Graphics: 1370/1391 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (12 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `all_classes/display/swf10` | Output Mismatch | 933/2571 lines match |
| 2 | `all_classes/display/swf11` | Output Mismatch | 936/2595 lines match |
| 3 | `all_classes/display/swf12` | Output Mismatch | 936/2595 lines match |
| 4 | `all_classes/display/swf13` | Output Mismatch | 948/2673 lines match |
| 5 | `all_classes/display/swf30` | Output Mismatch | 1157/2938 lines match |
| 6 | `audio_computespectrum` | Output Mismatch | 0/118 lines match |
| 7 | `bytearray_read_write_bytes` | Ruffle Matched | 694/1466 lines match |
| 8 | `edittext_tab_stops` | Ruffle Matched | 54/60 lines match |
| 9 | `number_convert_errors` | Ruffle Matched | 165/871 lines match |
| 10 | `sandbox_type_remote` | Output Mismatch | 1/3 lines match |
| 11 | `textblock_line_changes` | Ruffle Matched | 439/481 lines match |
| 12 | `textblock_recreateline` | Ruffle Matched | 42/179 lines match |
