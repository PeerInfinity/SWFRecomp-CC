# Graphics vs Trace Mode Differences

Trace: 1322/1354 passing | Graphics: 1320/1355 passing

## Graphics Regressions (3 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `allow_networking__none` | Output Mismatch | 118/133 lines match |
| 2 | `loader_applicationDomain` | Output Mismatch | 0/4 lines match |
| 3 | `swz` | Output Mismatch | 0/2 lines match |

## Graphics Improvements (1 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `audio_computespectrum` | Output Mismatch | 0/118 lines match |
