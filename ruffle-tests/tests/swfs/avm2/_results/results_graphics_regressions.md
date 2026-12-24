# Graphics vs Trace Mode Differences

Trace: 1372/1391 passing | Graphics: 1382/1391 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (10 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `array_sort_swf10_64bit` | Ruffle Matched | 0/1 lines match |
| 2 | `audio_computespectrum` | Output Mismatch | 0/118 lines match |
| 3 | `blend_transform` | Ruffle Matched | 0/1 lines match |
| 4 | `coerce_to_primitive_side_effects_with_nulls` | Ruffle Matched | 33/37 lines match |
| 5 | `dictionary_weak_keys` | Ruffle Matched | 1/2 lines match |
| 6 | `error_1034_debug_string` | Ruffle Matched | 11/30 lines match |
| 7 | `loader_events_2` | Ruffle Matched | 5/35 lines match |
| 8 | `primitive_bound_methods` | Ruffle Matched | 10/11 lines match |
| 9 | `soundchannel_soundcomplete` | Ruffle Matched | 6/16 lines match |
| 10 | `uncaught_errors_stringified` | Ruffle Matched | 3/18 lines match |
