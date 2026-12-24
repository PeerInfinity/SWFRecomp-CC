# Graphics vs Trace Mode Differences

Trace: 10/11 passing | Graphics: 8/11 passing

## Graphics Regressions (2 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `embed_name_font_info_brute_force` | Output Mismatch | 561/801 lines match |
| 2 | `embed_name_font_info_priority` | Output Mismatch | 6/10 lines match |

## Graphics Improvements (0 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

No improvements.
