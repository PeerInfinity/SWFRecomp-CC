# Graphics vs Trace Mode Differences

Trace: 1320/1373 passing | Graphics: 1320/1355 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (5 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `allow_networking` | Output Mismatch | 87/90 lines match |
| 2 | `allow_networking__internal` | Output Mismatch | 93/96 lines match |
| 3 | `audio_computespectrum` | Output Mismatch | 0/118 lines match |
| 4 | `get_qualified_class_name` | Output Mismatch | 22/24 lines match |
| 5 | `get_qualified_super_class_name` | Output Mismatch | 18/22 lines match |
