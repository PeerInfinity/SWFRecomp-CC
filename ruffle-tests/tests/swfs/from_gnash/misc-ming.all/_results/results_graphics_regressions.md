# Graphics vs Trace Mode Differences

Trace: 96/120 passing | Graphics: 84/120 passing

## Graphics Regressions (13 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `action_order/ActionOrderTest3` | Output Mismatch | 3/73 lines match |
| 2 | `action_order/ActionOrderTest4` | Output Mismatch | 14/84 lines match |
| 3 | `action_order/ActionOrderTest5` | Output Mismatch | 7/51 lines match |
| 4 | `action_order/PlaceAndRemove` | Output Mismatch | 15/96 lines match |
| 5 | `action_order/action_execution_order_extend_test` | Output Mismatch | 7/32 lines match |
| 6 | `action_order/action_execution_order_test` | Ruffle Matched | 7/19 lines match |
| 7 | `action_order/action_execution_order_test6` | Ruffle Matched | 19/24 lines match |
| 8 | `displaylist_depths/displaylist_depths_test2` | Ruffle Matched | 17/31 lines match |
| 9 | `displaylist_depths/displaylist_depths_test3` | Ruffle Matched | 19/32 lines match |
| 10 | `loop/loop_test6` | Ruffle Matched | 12/23 lines match |
| 11 | `loop/loop_test7` | Ruffle Matched | 14/15 lines match |
| 12 | `register_class/RegisterClassTest4` | Output Mismatch | 7/54 lines match |
| 13 | `register_class/registerClassTest2` | Ruffle Matched | 36/44 lines match |

## Graphics Improvements (1 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `action_order/action_execution_order_test__fp9` | Output Mismatch | 7/19 lines match |
