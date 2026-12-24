# Graphics vs Trace Mode Differences

Trace: 1569/1574 passing | Graphics: 1567/1574 passing

## Graphics Regressions (2 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `as3/Array/bug_535446` | Ruffle Matched | 6/10 lines match |
| 2 | `e4x/XML/setNotification` | Ruffle Matched | 6/19 lines match |

## Graphics Improvements (0 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

No improvements.
