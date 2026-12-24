# Graphics vs Trace Mode Differences

Trace: 1569/1574 passing | Graphics: 1571/1574 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (2 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `as3/Array/length_mods` | Ruffle Matched | 15/20 lines match |
| 2 | `regress/bug_539328` | Ruffle Matched | 12/15 lines match |
