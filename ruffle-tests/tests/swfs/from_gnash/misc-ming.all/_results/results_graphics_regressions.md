# Graphics vs Trace Mode Differences

Trace: 96/120 passing | Graphics: 102/120 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (6 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `DrawingApiTest` | Ruffle Matched | 92/93 lines match |
| 2 | `TextSnapshotTest` | Ruffle Matched | 51/132 lines match |
| 3 | `init_action/InitActionTest` | Ruffle Matched | 11/17 lines match |
| 4 | `loading/LoadBitmapTest` | Ruffle Matched | 15/17 lines match |
| 5 | `loop/loop_test10` | Ruffle Matched | 5/28 lines match |
| 6 | `masks_test` | Ruffle Matched | 159/175 lines match |
