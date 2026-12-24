# Graphics vs Trace Mode Differences

Trace: 1320/1373 passing | Graphics: 1326/1391 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (5 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `allow_networking` | Output Mismatch | 87/90 lines match |
| 2 | `allow_networking__internal` | Output Mismatch | 93/96 lines match |
| 3 | `allow_networking__none` | Output Mismatch | 118/144 lines match |
| 4 | `audio_computespectrum` | Output Mismatch | 0/118 lines match |
| 5 | `shared_object` | Output Mismatch | 18/20 lines match |
