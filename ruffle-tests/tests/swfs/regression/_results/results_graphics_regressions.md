# Graphics vs Trace Mode Differences

Trace: 634/635 passing | Graphics: 611/616 passing

## Graphics Regressions (4 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `avm1_translucent_bitmap_high` | Output Mismatch | 37/49 lines match |
| 2 | `avm1_translucent_bitmap_low` | Output Mismatch | 37/49 lines match |
| 3 | `avm2_translucent_bitmap_high` | Output Mismatch | 37/49 lines match |
| 4 | `avm2_translucent_bitmap_low` | Output Mismatch | 37/49 lines match |

## Graphics Improvements (0 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

No improvements.
