# Graphics vs Trace Mode Differences

Trace: 102/120 passing | Graphics: 105/120 passing

## Graphics Regressions (1 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `PrototypeEventListeners__fp10` | Output Mismatch | 9/32 lines match |

## Graphics Improvements (4 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `DragDropTest` | Ruffle Matched | 40/44 lines match |
| 2 | `NetStream-SquareTest` | Ruffle Matched | 137/216 lines match |
| 3 | `PrototypeEventListeners` | Ruffle Matched | 9/32 lines match |
| 4 | `key_event_test` | Ruffle Matched | 61/66 lines match |
