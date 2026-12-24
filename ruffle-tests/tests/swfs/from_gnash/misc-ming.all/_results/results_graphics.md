# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 22:59 UTC

**Git SHA**: `b2dad80831`

**Run Duration**: 40m 55s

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
| 1 | `BeginBitmapFill` | 1 | 18.9s |  |
| 2 | `BitmapDataDraw` | 56 | 21.4s |  |
| 3 | `DefineEditTextTest` | 153 | 33.6s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 30.1s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 25.0s |  |
| 6 | `DepthLimitsTest` | 20 | 24.2s |  |
| 7 | `DragDropTest` | 44 | 3.8s |  |
| 8 | `DrawingApiTest` | 93 | 8.1s |  |
| 9 | `EmbeddedFontTest` | 87 | 35.1s |  |
| 10 | `NetStream-SquareTest` | 216 | 29.8s |  |
| 11 | `PlaceObject2Test` | 9 | 22.5s |  |
| 12 | `PrototypeEventListeners` | 32 | 22.0s |  |
| 13 | `ResolveEventsTest` | 15 | 22.1s |  |
| 14 | `RollOverOutTest` | 5 | 22.0s |  |
| 15 | `TextSnapshotTest` | 132 | 28.6s |  |
| 16 | `VarAndCharClashTest` | 13 | 2.7s |  |
| 17 | `Version4Loader` | 11 | 2.6s |  |
| 18 | `Video-EmbedSquareTest` | 2 | 20.0s |  |
| 19 | `action_order/ActionOrderTest3` | 62 | 32.5s |  |
| 20 | `action_order/ActionOrderTest4` | 64 | 6.3s |  |
| 21 | `action_order/ActionOrderTest5` | 51 | 5.9s |  |
| 22 | `action_order/PlaceAndRemove` | 96 | 4.7s |  |
| 23 | `action_order/action_execution_order_extend_test` | 32 | 28.1s |  |
| 24 | `action_order/action_execution_order_test` | 19 | 26.6s |  |
| 25 | `action_order/action_execution_order_test1` | 10 | 30.8s |  |
| 26 | `action_order/action_execution_order_test11` | 32 | 31.8s |  |
| 27 | `action_order/action_execution_order_test2` | 5 | 30.6s |  |
| 28 | `action_order/action_execution_order_test3` | 4 | 30.4s |  |
| 29 | `action_order/action_execution_order_test4` | 26 | 19.3s |  |
| 30 | `action_order/action_execution_order_test5` | 35 | 3.3s |  |
| 31 | `action_order/action_execution_order_test6` | 24 | 20.1s |  |
| 32 | `action_order/action_execution_order_test7` | 7 | 2.8s |  |
| 33 | `action_order/action_execution_order_test8-v5` | 11 | 23.0s |  |
| 34 | `action_order/action_execution_order_test8-v6` | 11 | 1.5s |  |
| 35 | `action_order/action_execution_order_test9` | 4 | 2.6s |  |
| 36 | `attachExtImported` | 2 | 20.8s |  |
| 37 | `attachImported` | 2 | 2.9s |  |
| 38 | `attachMovieLoopingTest` | 41 | 20.3s |  |
| 39 | `attachMovieTest` | 12 | 19.8s |  |
| 40 | `callFunction_test` | 11 | 24.8s |  |
| 41 | `consecutive_goto_frame_test` | 12 | 23.9s |  |
| 42 | `displaylist_depths/displaylist_depths_test` | 111 | 31.2s |  |
| 43 | `displaylist_depths/displaylist_depths_test10` | 10 | 23.8s |  |
| 44 | `displaylist_depths/displaylist_depths_test11` | 15 | 22.5s |  |
| 45 | `displaylist_depths/displaylist_depths_test2` | 31 | 22.5s |  |
| 46 | `displaylist_depths/displaylist_depths_test3` | 32 | 3.1s |  |
| 47 | `displaylist_depths/displaylist_depths_test4` | 26 | 3.2s |  |
| 48 | `displaylist_depths/displaylist_depths_test5` | 25 | 24.6s |  |
| 49 | `displaylist_depths/displaylist_depths_test6` | 13 | 3.5s |  |
| 50 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.9s |  |
| 51 | `displaylist_depths/displaylist_depths_test8` | 15 | 3.5s |  |
| 52 | `displaylist_depths/displaylist_depths_test9` | 23 | 26.4s |  |
| 53 | `duplicate_movie_clip_test` | 33 | 26.8s |  |
| 54 | `duplicate_movie_clip_test2` | 21 | 26.5s |  |
| 55 | `event_handler_scope_test` | 16 | 3.6s |  |
| 56 | `frame_label_test` | 17 | 24.6s |  |
| 57 | `getTimer_test` | 8 | 23.4s |  |
| 58 | `get_frame_number_test` | 31 | 25.4s |  |
| 59 | `gotoFrame2Test` | 9 | 23.5s |  |
| 60 | `goto_frame_test` | 15 | 27.1s |  |
| 61 | `init_action/InitActionTest` | 17 | 27.0s |  |
| 62 | `init_action/InitActionTest2` | 29 | 28.0s |  |
| 63 | `instanceNameTest` | 5 | 3.6s |  |
| 64 | `key_event_test` | 66 | 25.0s |  |
| 65 | `loading/LoadBitmapTest` | 17 | 24.3s |  |
| 66 | `loading/LoadVarsTest` | 36 | 26.0s |  |
| 67 | `loop/loop_test` | 21 | 19.2s |  |
| 68 | `loop/loop_test10` | 28 | 20.5s |  |
| 69 | `loop/loop_test2` | 15 | 19.2s |  |
| 70 | `loop/loop_test3` | 16 | 29.8s |  |
| 71 | `loop/loop_test4` | 22 | 31.7s |  |
| 72 | `loop/loop_test5` | 24 | 5.6s |  |
| 73 | `loop/loop_test6` | 23 | 31.4s |  |
| 74 | `loop/loop_test7` | 15 | 25.1s |  |
| 75 | `loop/loop_test8` | 38 | 27.0s |  |
| 76 | `loop/loop_test9` | 15 | 24.4s |  |
| 77 | `loop/simple_loop_test` | 0 | 25.6s |  |
| 78 | `masks_test` | 175 | 29.2s |  |
| 79 | `masks_test2` | 10 | 21.9s |  |
| 80 | `matrix_test` | 1086 | 81.6s |  |
| 81 | `morph_test1` | 0 | 23.6s |  |
| 82 | `move_object_test` | 11 | 22.8s |  |
| 83 | `multi_doactions_and_goto_frame_test` | 6 | 22.7s |  |
| 84 | `new_child_in_unload_test` | 11 | 22.6s |  |
| 85 | `opcode_guard_test` | 18 | 23.0s |  |
| 86 | `path_format_test` | 27 | 26.7s |  |
| 87 | `place_and_remove_object_insane_test` | 22 | 24.6s |  |
| 88 | `place_and_remove_object_test` | 13 | 3.6s |  |
| 89 | `place_object_test` | 12 | 25.6s |  |
| 90 | `place_object_test2` | 19 | 27.4s |  |
| 91 | `register_class/RegisterClassTest3` | 12 | 27.0s |  |
| 92 | `register_class/RegisterClassTest4` | 42 | 27.9s |  |
| 93 | `register_class/registerClassTest` | 51 | 29.8s |  |
| 94 | `register_class/registerClassTest2` | 44 | 27.2s |  |
| 95 | `replace_buttons1test` | 18 | 25.8s |  |
| 96 | `replace_shapes1test` | 23 | 3.8s |  |
| 97 | `replace_sprites1test` | 21 | 3.8s |  |
| 98 | `reverse_execute_PlaceObject2_test1` | 8 | 27.3s |  |
| 99 | `reverse_execute_PlaceObject2_test2` | 10 | 27.1s |  |
| 100 | `runtime_vm_stack_test` | 9 | 26.7s |  |
| 101 | `shape_test` | 21 | 28.2s |  |
| 102 | `static_vs_dynamic1` | 17 | 30.8s |  |
| 103 | `static_vs_dynamic2` | 18 | 31.6s |  |
| 104 | `timeline_var_test` | 11 | 31.1s |  |
| 105 | `unload_movieclip_test1` | 6 | 3.9s |  |

## Ruffle-Matched Tests

**9 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 2.8s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 2.8s |  |
| 3 | `ButtonEventsTest` | 3 | 642 | 29.5s |  |
| 4 | `ButtonPropertiesTest` | 11 | 20 | 24.3s |  |
| 5 | `DefineTextTest` | 4 | 4 | 23.0s |  |
| 6 | `KeyEventOrder` | 21 | 23 | 22.3s |  |
| 7 | `TextSnapshotTest__fp9` | 12 | 90 | 27.2s |  |
| 8 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 3.0s |  |
| 9 | `loading/loadMovieTest` | 9 | 9 | 21.8s |  |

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
