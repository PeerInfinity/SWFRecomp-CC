# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 09:22 UTC

**Git SHA**: `da34708475`

**Run Duration**: 42m 53s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 120 |
| Passing | **102** (85.0%) |
| Ruffle-matched | 13 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **115** (95.8%) |
| Failing | 5 |
| Total expected lines | 5952 |
| Matching lines | 5421 (91.1%) |
| Mismatched lines | 531 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 5 | 100.0% |

## Passing Tests

**102 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 24.9s |  |
| 2 | `BitmapDataDraw` | 56 | 27.9s |  |
| 3 | `DefineEditTextTest` | 153 | 39.7s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 35.6s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 33.3s |  |
| 6 | `DepthLimitsTest` | 20 | 31.6s |  |
| 7 | `DrawingApiTest` | 93 | 8.2s |  |
| 8 | `EmbeddedFontTest` | 87 | 34.6s |  |
| 9 | `PlaceObject2Test` | 9 | 30.2s |  |
| 10 | `PrototypeEventListeners__fp10` | 25 | 30.3s |  |
| 11 | `ResolveEventsTest` | 15 | 32.7s |  |
| 12 | `RollOverOutTest` | 5 | 32.5s |  |
| 13 | `TextSnapshotTest` | 132 | 40.2s |  |
| 14 | `VarAndCharClashTest` | 13 | 3.7s |  |
| 15 | `Version4Loader` | 11 | 3.6s |  |
| 16 | `Video-EmbedSquareTest` | 2 | 29.8s |  |
| 17 | `action_order/ActionOrderTest3` | 62 | 26.0s |  |
| 18 | `action_order/ActionOrderTest4` | 64 | 5.0s |  |
| 19 | `action_order/ActionOrderTest5` | 51 | 4.9s |  |
| 20 | `action_order/PlaceAndRemove` | 96 | 3.7s |  |
| 21 | `action_order/action_execution_order_extend_test` | 32 | 24.2s |  |
| 22 | `action_order/action_execution_order_test` | 19 | 23.9s |  |
| 23 | `action_order/action_execution_order_test1` | 10 | 22.4s |  |
| 24 | `action_order/action_execution_order_test11` | 32 | 23.2s |  |
| 25 | `action_order/action_execution_order_test2` | 5 | 22.4s |  |
| 26 | `action_order/action_execution_order_test3` | 4 | 22.5s |  |
| 27 | `action_order/action_execution_order_test4` | 26 | 20.9s |  |
| 28 | `action_order/action_execution_order_test5` | 35 | 3.5s |  |
| 29 | `action_order/action_execution_order_test6` | 24 | 21.2s |  |
| 30 | `action_order/action_execution_order_test7` | 7 | 2.7s |  |
| 31 | `action_order/action_execution_order_test8-v5` | 11 | 29.5s |  |
| 32 | `action_order/action_execution_order_test8-v6` | 11 | 1.8s |  |
| 33 | `action_order/action_execution_order_test9` | 4 | 3.6s |  |
| 34 | `attachExtImported` | 2 | 21.4s |  |
| 35 | `attachImported` | 2 | 2.9s |  |
| 36 | `attachMovieLoopingTest` | 41 | 21.1s |  |
| 37 | `attachMovieTest` | 12 | 20.6s |  |
| 38 | `callFunction_test` | 11 | 18.4s |  |
| 39 | `consecutive_goto_frame_test` | 12 | 17.5s |  |
| 40 | `displaylist_depths/displaylist_depths_test` | 111 | 23.2s |  |
| 41 | `displaylist_depths/displaylist_depths_test10` | 10 | 17.6s |  |
| 42 | `displaylist_depths/displaylist_depths_test11` | 15 | 23.5s |  |
| 43 | `displaylist_depths/displaylist_depths_test2` | 31 | 23.7s |  |
| 44 | `displaylist_depths/displaylist_depths_test3` | 32 | 3.2s |  |
| 45 | `displaylist_depths/displaylist_depths_test4` | 26 | 3.1s |  |
| 46 | `displaylist_depths/displaylist_depths_test5` | 25 | 22.2s |  |
| 47 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.5s |  |
| 48 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.0s |  |
| 49 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.5s |  |
| 50 | `displaylist_depths/displaylist_depths_test9` | 23 | 25.4s |  |
| 51 | `duplicate_movie_clip_test` | 33 | 25.9s |  |
| 52 | `duplicate_movie_clip_test2` | 21 | 26.7s |  |
| 53 | `event_handler_scope_test` | 16 | 3.5s |  |
| 54 | `frame_label_test` | 17 | 29.5s |  |
| 55 | `getTimer_test` | 8 | 28.2s |  |
| 56 | `get_frame_number_test` | 31 | 30.9s |  |
| 57 | `gotoFrame2Test` | 9 | 28.0s |  |
| 58 | `goto_frame_test` | 15 | 24.1s |  |
| 59 | `init_action/InitActionTest` | 17 | 23.9s |  |
| 60 | `init_action/InitActionTest2` | 29 | 25.0s |  |
| 61 | `instanceNameTest` | 5 | 3.0s |  |
| 62 | `loading/LoadBitmapTest` | 17 | 24.5s |  |
| 63 | `loading/LoadVarsTest` | 36 | 26.6s |  |
| 64 | `loop/loop_test` | 21 | 22.4s |  |
| 65 | `loop/loop_test10` | 28 | 22.5s |  |
| 66 | `loop/loop_test2` | 15 | 21.8s |  |
| 67 | `loop/loop_test3` | 16 | 20.2s |  |
| 68 | `loop/loop_test4` | 22 | 21.7s |  |
| 69 | `loop/loop_test5` | 24 | 4.0s |  |
| 70 | `loop/loop_test6` | 23 | 21.6s |  |
| 71 | `loop/loop_test7` | 15 | 23.7s |  |
| 72 | `loop/loop_test8` | 38 | 25.7s |  |
| 73 | `loop/loop_test9` | 15 | 23.7s |  |
| 74 | `loop/simple_loop_test` | 0 | 25.1s |  |
| 75 | `masks_test` | 175 | 32.2s |  |
| 76 | `masks_test2` | 10 | 22.9s |  |
| 77 | `matrix_test` | 1086 | 101.7s |  |
| 78 | `morph_test1` | 0 | 24.8s |  |
| 79 | `move_object_test` | 11 | 27.3s |  |
| 80 | `multi_doactions_and_goto_frame_test` | 6 | 29.6s |  |
| 81 | `new_child_in_unload_test` | 11 | 28.3s |  |
| 82 | `opcode_guard_test` | 18 | 26.9s |  |
| 83 | `path_format_test` | 27 | 24.5s |  |
| 84 | `place_and_remove_object_insane_test` | 22 | 23.2s |  |
| 85 | `place_and_remove_object_test` | 13 | 2.7s |  |
| 86 | `place_object_test` | 12 | 24.0s |  |
| 87 | `place_object_test2` | 19 | 29.4s |  |
| 88 | `register_class/RegisterClassTest3` | 12 | 29.4s |  |
| 89 | `register_class/RegisterClassTest4` | 42 | 30.1s |  |
| 90 | `register_class/registerClassTest` | 51 | 32.0s |  |
| 91 | `register_class/registerClassTest2` | 44 | 22.7s |  |
| 92 | `replace_buttons1test` | 18 | 22.0s |  |
| 93 | `replace_shapes1test` | 23 | 2.7s |  |
| 94 | `replace_sprites1test` | 21 | 2.7s |  |
| 95 | `reverse_execute_PlaceObject2_test1` | 8 | 30.3s |  |
| 96 | `reverse_execute_PlaceObject2_test2` | 10 | 31.5s |  |
| 97 | `runtime_vm_stack_test` | 9 | 30.8s |  |
| 98 | `shape_test` | 21 | 33.3s |  |
| 99 | `static_vs_dynamic1` | 17 | 22.9s |  |
| 100 | `static_vs_dynamic2` | 18 | 23.4s |  |
| 101 | `timeline_var_test` | 11 | 22.6s |  |
| 102 | `unload_movieclip_test1` | 6 | 2.4s |  |

## Ruffle-Matched Tests

**13 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 3.6s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 3.5s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 35.6s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 29.6s |  |
| 5 | `DefineTextTest` | 4 | 4 | 29.9s |  |
| 6 | `DragDropTest` | 4 | 4 | 5.2s |  |
| 7 | `KeyEventOrder` | 20 | 23 | 30.1s |  |
| 8 | `NetStream-SquareTest` | 79 | 91 | 41.2s |  |
| 9 | `PrototypeEventListeners` | 23 | 23 | 30.4s |  |
| 10 | `TextSnapshotTest__fp9` | 12 | 90 | 41.0s |  |
| 11 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 2.6s |  |
| 12 | `key_event_test` | 5 | 6 | 25.1s |  |
| 13 | `loading/loadMovieTest` | 9 | 9 | 25.1s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**2 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `action_order/PlaceAndRemove__fp9` | 94.8% | 91 | 96 | 5 |  |
| 2 | `loading/LoadBitmapTest__fp9` | 94.1% | 16 | 17 | 1 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**5 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `action_order/PlaceAndRemove__fp9` | 94.8% | 91/96 | 96 | 91 |  |
| 2 | `loading/LoadBitmapTest__fp9` | 94.1% | 16/17 | 17 | 17 |  |
| 3 | `GradientFillTest` | 44.2% | 123/278 | 278 | 278 |  |
| 4 | `GradientFillTest__fp9` | 44.2% | 123/278 | 278 | 278 |  |
| 5 | `action_order/action_execution_order_test__fp9` | 36.8% | 7/19 | 19 | 18 |  |
