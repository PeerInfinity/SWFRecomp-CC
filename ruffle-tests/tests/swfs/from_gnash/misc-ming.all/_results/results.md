# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 23:14 UTC

**Git SHA**: `b2dad80831`

**Run Duration**: 31m 21s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 120 |
| Passing | **105** (87.5%) |
| Ruffle-matched | 9 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **114** (95.0%) |
| Failing | 6 |
| Total expected lines | 5952 |
| Matching lines | 5533 (93.0%) |
| Mismatched lines | 419 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 6 | 100.0% |

## Passing Tests

**105 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 21.8s |  |
| 2 | `BitmapDataDraw` | 56 | 4.4s |  |
| 3 | `DefineEditTextTest` | 153 | 26.8s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 24.4s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 24.9s |  |
| 6 | `DepthLimitsTest` | 20 | 23.9s |  |
| 7 | `DragDropTest` | 44 | 3.0s |  |
| 8 | `DrawingApiTest` | 93 | 6.1s |  |
| 9 | `EmbeddedFontTest` | 87 | 27.6s |  |
| 10 | `NetStream-SquareTest` | 216 | 29.0s |  |
| 11 | `PlaceObject2Test` | 9 | 22.2s |  |
| 12 | `PrototypeEventListeners` | 32 | 22.1s |  |
| 13 | `ResolveEventsTest` | 15 | 29.7s |  |
| 14 | `RollOverOutTest` | 5 | 4.1s |  |
| 15 | `TextSnapshotTest` | 132 | 38.3s |  |
| 16 | `VarAndCharClashTest` | 13 | 1.8s |  |
| 17 | `Version4Loader` | 11 | 1.8s |  |
| 18 | `Video-EmbedSquareTest` | 2 | 25.3s |  |
| 19 | `action_order/ActionOrderTest3` | 62 | 3.8s |  |
| 20 | `action_order/ActionOrderTest4` | 64 | 3.6s |  |
| 21 | `action_order/ActionOrderTest5` | 51 | 3.3s |  |
| 22 | `action_order/PlaceAndRemove` | 96 | 2.1s |  |
| 23 | `action_order/action_execution_order_extend_test` | 32 | 3.8s |  |
| 24 | `action_order/action_execution_order_test` | 19 | 3.3s |  |
| 25 | `action_order/action_execution_order_test1` | 10 | 23.0s |  |
| 26 | `action_order/action_execution_order_test11` | 32 | 23.9s |  |
| 27 | `action_order/action_execution_order_test2` | 5 | 2.3s |  |
| 28 | `action_order/action_execution_order_test3` | 4 | 2.3s |  |
| 29 | `action_order/action_execution_order_test4` | 26 | 18.5s |  |
| 30 | `action_order/action_execution_order_test5` | 35 | 2.2s |  |
| 31 | `action_order/action_execution_order_test6` | 24 | 17.9s |  |
| 32 | `action_order/action_execution_order_test7` | 7 | 1.6s |  |
| 33 | `action_order/action_execution_order_test8-v5` | 11 | 23.4s |  |
| 34 | `action_order/action_execution_order_test8-v6` | 11 | 0.5s |  |
| 35 | `action_order/action_execution_order_test9` | 4 | 1.9s |  |
| 36 | `attachExtImported` | 2 | 22.6s |  |
| 37 | `attachImported` | 2 | 1.7s |  |
| 38 | `attachMovieLoopingTest` | 41 | 21.6s |  |
| 39 | `attachMovieTest` | 12 | 22.1s |  |
| 40 | `callFunction_test` | 11 | 3.4s |  |
| 41 | `consecutive_goto_frame_test` | 12 | 2.5s |  |
| 42 | `displaylist_depths/displaylist_depths_test` | 111 | 37.8s |  |
| 43 | `displaylist_depths/displaylist_depths_test10` | 10 | 30.9s |  |
| 44 | `displaylist_depths/displaylist_depths_test11` | 15 | 1.6s |  |
| 45 | `displaylist_depths/displaylist_depths_test2` | 31 | 22.1s |  |
| 46 | `displaylist_depths/displaylist_depths_test3` | 32 | 1.7s |  |
| 47 | `displaylist_depths/displaylist_depths_test4` | 26 | 1.6s |  |
| 48 | `displaylist_depths/displaylist_depths_test5` | 25 | 20.9s |  |
| 49 | `displaylist_depths/displaylist_depths_test6` | 13 | 1.6s |  |
| 50 | `displaylist_depths/displaylist_depths_test7` | 14 | 1.1s |  |
| 51 | `displaylist_depths/displaylist_depths_test8` | 15 | 1.5s |  |
| 52 | `displaylist_depths/displaylist_depths_test9` | 23 | 22.8s |  |
| 53 | `duplicate_movie_clip_test` | 33 | 23.5s |  |
| 54 | `duplicate_movie_clip_test2` | 21 | 3.0s |  |
| 55 | `event_handler_scope_test` | 16 | 2.2s |  |
| 56 | `frame_label_test` | 17 | 2.7s |  |
| 57 | `getTimer_test` | 8 | 1.8s |  |
| 58 | `get_frame_number_test` | 31 | 23.5s |  |
| 59 | `gotoFrame2Test` | 9 | 22.1s |  |
| 60 | `goto_frame_test` | 15 | 29.0s |  |
| 61 | `init_action/InitActionTest` | 17 | 28.5s |  |
| 62 | `init_action/InitActionTest2` | 29 | 29.8s |  |
| 63 | `instanceNameTest` | 5 | 2.2s |  |
| 64 | `key_event_test` | 66 | 19.3s |  |
| 65 | `loading/LoadBitmapTest` | 17 | 19.1s |  |
| 66 | `loading/LoadVarsTest` | 36 | 21.4s |  |
| 67 | `loop/loop_test` | 21 | 29.3s |  |
| 68 | `loop/loop_test10` | 28 | 30.8s |  |
| 69 | `loop/loop_test2` | 15 | 29.8s |  |
| 70 | `loop/loop_test3` | 16 | 28.4s |  |
| 71 | `loop/loop_test4` | 22 | 29.4s |  |
| 72 | `loop/loop_test5` | 24 | 3.8s |  |
| 73 | `loop/loop_test6` | 23 | 29.3s |  |
| 74 | `loop/loop_test7` | 15 | 2.9s |  |
| 75 | `loop/loop_test8` | 38 | 24.3s |  |
| 76 | `loop/loop_test9` | 15 | 22.5s |  |
| 77 | `loop/simple_loop_test` | 0 | 22.2s |  |
| 78 | `masks_test` | 175 | 32.9s |  |
| 79 | `masks_test2` | 10 | 23.2s |  |
| 80 | `matrix_test` | 1086 | 107.2s |  |
| 81 | `morph_test1` | 0 | 22.4s |  |
| 82 | `move_object_test` | 11 | 30.2s |  |
| 83 | `multi_doactions_and_goto_frame_test` | 6 | 29.7s |  |
| 84 | `new_child_in_unload_test` | 11 | 2.5s |  |
| 85 | `opcode_guard_test` | 18 | 2.8s |  |
| 86 | `path_format_test` | 27 | 5.3s |  |
| 87 | `place_and_remove_object_insane_test` | 22 | 27.7s |  |
| 88 | `place_and_remove_object_test` | 13 | 2.5s |  |
| 89 | `place_object_test` | 12 | 27.8s |  |
| 90 | `place_object_test2` | 19 | 28.8s |  |
| 91 | `register_class/RegisterClassTest3` | 12 | 2.9s |  |
| 92 | `register_class/RegisterClassTest4` | 42 | 3.6s |  |
| 93 | `register_class/registerClassTest` | 51 | 31.8s |  |
| 94 | `register_class/registerClassTest2` | 44 | 22.7s |  |
| 95 | `replace_buttons1test` | 18 | 2.0s |  |
| 96 | `replace_shapes1test` | 23 | 2.0s |  |
| 97 | `replace_sprites1test` | 21 | 2.0s |  |
| 98 | `reverse_execute_PlaceObject2_test1` | 8 | 17.4s |  |
| 99 | `reverse_execute_PlaceObject2_test2` | 10 | 17.6s |  |
| 100 | `runtime_vm_stack_test` | 9 | 1.9s |  |
| 101 | `shape_test` | 21 | 18.7s |  |
| 102 | `static_vs_dynamic1` | 17 | 2.3s |  |
| 103 | `static_vs_dynamic2` | 18 | 28.7s |  |
| 104 | `timeline_var_test` | 11 | 28.5s |  |
| 105 | `unload_movieclip_test1` | 6 | 2.0s |  |

## Ruffle-Matched Tests

**9 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 1.5s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 1.5s |  |
| 3 | `ButtonEventsTest` | 3 | 642 | 23.8s |  |
| 4 | `ButtonPropertiesTest` | 11 | 20 | 20.0s |  |
| 5 | `DefineTextTest` | 4 | 4 | 2.3s |  |
| 6 | `KeyEventOrder` | 21 | 23 | 22.1s |  |
| 7 | `TextSnapshotTest__fp9` | 12 | 90 | 32.8s |  |
| 8 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 1.7s |  |
| 9 | `loading/loadMovieTest` | 9 | 9 | 33.3s |  |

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

**6 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `action_order/PlaceAndRemove__fp9` | 94.8% | 91/96 | 96 | 91 |  |
| 2 | `loading/LoadBitmapTest__fp9` | 94.1% | 16/17 | 17 | 17 |  |
| 3 | `GradientFillTest` | 44.2% | 123/278 | 278 | 278 |  |
| 4 | `GradientFillTest__fp9` | 44.2% | 123/278 | 278 | 278 |  |
| 5 | `action_order/action_execution_order_test__fp9` | 36.8% | 7/19 | 19 | 18 |  |
| 6 | `PrototypeEventListeners__fp10` | 28.1% | 9/32 | 32 | 25 |  |
