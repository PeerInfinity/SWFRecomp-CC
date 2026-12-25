# Graphics vs Trace Mode Differences

Trace: 109/120 passing | Graphics: 106/120 passing

## Graphics Regressions (3 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `ButtonEventsTest` | Ruffle Matched | 676/679 lines match |
| 2 | `GradientFillTest` | Output Mismatch | 276/278 lines match |
| 3 | `loading/loadMovieTest` | Ruffle Matched | 71/80 lines match |

## Graphics Improvements (0 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

No improvements.
