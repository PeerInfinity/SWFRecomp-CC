# Graphics vs Trace Mode Differences

Trace: 533/535 passing | Graphics: 536/536 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (2 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `avm2_graphics_runtime` | Output Mismatch | 6/7 lines match |
| 2 | `avm2_timeline_gradients` | Output Mismatch | 6/7 lines match |
