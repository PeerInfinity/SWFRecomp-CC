# Graphics vs Trace Mode Differences

Trace: 155/157 passing | Graphics: 153/157 passing

## Graphics Regressions (2 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `avm1_beginfill_undefined` | Output Mismatch | 22/37 lines match |
| 2 | `avm2_fill_u32max` | Output Mismatch | 13/28 lines match |

## Graphics Improvements (0 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

No improvements.
