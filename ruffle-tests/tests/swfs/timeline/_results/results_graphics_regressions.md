# Graphics vs Trace Mode Differences

Trace: 21/21 passing | Graphics: 19/21 passing

## Graphics Regressions (2 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `frame_script_button_order` | Ruffle Matched | 13/15 lines match |
| 2 | `frame_script_cleanup_replace_then_goto` | Output Mismatch | 9/15 lines match |

## Graphics Improvements (0 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

No improvements.
