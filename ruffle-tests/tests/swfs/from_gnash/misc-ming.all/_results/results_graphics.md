# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-23 21:13 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 38m 26s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 120 |
| Passing | **79** (65.8%) |
| Ruffle-matched | 30 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **109** (90.8%) |
| Failing | 11 |
| Total expected lines | 5952 |
| Matching lines | 4765 (80.1%) |
| Mismatched lines | 1187 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 11 | 100.0% |

## Passing Tests

**79 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 29.1s |  |
| 2 | `BitmapDataDraw` | 56 | 31.7s |  |
| 3 | `DefineEditTextTest` | 153 | 26.8s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 24.5s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 21.8s |  |
| 6 | `DepthLimitsTest` | 20 | 21.3s |  |
| 7 | `EmbeddedFontTest` | 87 | 27.6s |  |
| 8 | `PlaceObject2Test` | 9 | 27.8s |  |
| 9 | `PrototypeEventListeners__fp10` | 25 | 20.2s |  |
| 10 | `ResolveEventsTest` | 15 | 20.9s |  |
| 11 | `RollOverOutTest` | 5 | 20.6s |  |
| 12 | `VarAndCharClashTest` | 13 | 2.9s |  |
| 13 | `Version4Loader` | 11 | 2.8s |  |
| 14 | `Video-EmbedSquareTest` | 2 | 26.5s |  |
| 15 | `action_order/action_execution_order_test1` | 10 | 19.4s |  |
| 16 | `action_order/action_execution_order_test11` | 32 | 20.9s |  |
| 17 | `action_order/action_execution_order_test2` | 5 | 20.0s |  |
| 18 | `action_order/action_execution_order_test3` | 4 | 19.5s |  |
| 19 | `action_order/action_execution_order_test4` | 26 | 29.0s |  |
| 20 | `action_order/action_execution_order_test5` | 35 | 4.6s |  |
| 21 | `action_order/action_execution_order_test7` | 7 | 3.5s |  |
| 22 | `action_order/action_execution_order_test8-v5` | 11 | 27.3s |  |
| 23 | `action_order/action_execution_order_test8-v6` | 11 | 1.6s |  |
| 24 | `action_order/action_execution_order_test9` | 4 | 3.3s |  |
| 25 | `action_order/action_execution_order_test__fp9` | 18 | 27.9s |  |
| 26 | `attachExtImported` | 2 | 24.0s |  |
| 27 | `attachImported` | 2 | 3.0s |  |
| 28 | `attachMovieLoopingTest` | 41 | 23.2s |  |
| 29 | `attachMovieTest` | 12 | 23.6s |  |
| 30 | `consecutive_goto_frame_test` | 12 | 27.3s |  |
| 31 | `displaylist_depths/displaylist_depths_test10` | 10 | 27.4s |  |
| 32 | `displaylist_depths/displaylist_depths_test11` | 15 | 20.1s |  |
| 33 | `displaylist_depths/displaylist_depths_test4` | 26 | 2.2s |  |
| 34 | `displaylist_depths/displaylist_depths_test5` | 25 | 26.5s |  |
| 35 | `displaylist_depths/displaylist_depths_test6` | 13 | 3.3s |  |
| 36 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.7s |  |
| 37 | `displaylist_depths/displaylist_depths_test8` | 15 | 3.2s |  |
| 38 | `displaylist_depths/displaylist_depths_test9` | 23 | 17.7s |  |
| 39 | `duplicate_movie_clip_test2` | 21 | 17.9s |  |
| 40 | `event_handler_scope_test` | 16 | 2.6s |  |
| 41 | `frame_label_test` | 17 | 21.8s |  |
| 42 | `getTimer_test` | 8 | 20.8s |  |
| 43 | `get_frame_number_test` | 31 | 22.9s |  |
| 44 | `gotoFrame2Test` | 9 | 20.7s |  |
| 45 | `goto_frame_test` | 15 | 27.3s |  |
| 46 | `init_action/InitActionTest2` | 29 | 28.6s |  |
| 47 | `instanceNameTest` | 5 | 3.2s |  |
| 48 | `loading/LoadVarsTest` | 36 | 23.6s |  |
| 49 | `loop/loop_test` | 21 | 20.5s |  |
| 50 | `loop/loop_test2` | 15 | 19.9s |  |
| 51 | `loop/loop_test3` | 16 | 23.0s |  |
| 52 | `loop/loop_test4` | 22 | 23.7s |  |
| 53 | `loop/loop_test5` | 24 | 3.4s |  |
| 54 | `loop/loop_test8` | 38 | 24.9s |  |
| 55 | `loop/loop_test9` | 15 | 22.2s |  |
| 56 | `loop/simple_loop_test` | 0 | 23.9s |  |
| 57 | `masks_test2` | 10 | 21.6s |  |
| 58 | `matrix_test` | 1086 | 102.9s |  |
| 59 | `morph_test1` | 0 | 24.0s |  |
| 60 | `move_object_test` | 11 | 20.8s |  |
| 61 | `multi_doactions_and_goto_frame_test` | 6 | 20.8s |  |
| 62 | `new_child_in_unload_test` | 11 | 20.8s |  |
| 63 | `opcode_guard_test` | 18 | 21.0s |  |
| 64 | `place_and_remove_object_insane_test` | 22 | 21.6s |  |
| 65 | `place_and_remove_object_test` | 13 | 2.3s |  |
| 66 | `place_object_test` | 12 | 22.5s |  |
| 67 | `place_object_test2` | 19 | 20.4s |  |
| 68 | `register_class/RegisterClassTest3` | 12 | 20.6s |  |
| 69 | `register_class/registerClassTest` | 51 | 22.3s |  |
| 70 | `replace_shapes1test` | 23 | 2.8s |  |
| 71 | `replace_sprites1test` | 21 | 2.6s |  |
| 72 | `reverse_execute_PlaceObject2_test1` | 8 | 22.7s |  |
| 73 | `reverse_execute_PlaceObject2_test2` | 10 | 23.4s |  |
| 74 | `runtime_vm_stack_test` | 9 | 22.0s |  |
| 75 | `shape_test` | 21 | 23.4s |  |
| 76 | `static_vs_dynamic1` | 17 | 24.2s |  |
| 77 | `static_vs_dynamic2` | 18 | 24.5s |  |
| 78 | `timeline_var_test` | 11 | 25.6s |  |
| 79 | `unload_movieclip_test1` | 6 | 3.0s |  |

## Ruffle-Matched Tests

**30 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 3.7s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 3.7s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 24.0s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 20.3s |  |
| 5 | `DefineTextTest` | 4 | 4 | 20.3s |  |
| 6 | `DragDropTest` | 4 | 4 | 3.1s |  |
| 7 | `DrawingApiTest` | 1 | 14 | 7.3s |  |
| 8 | `KeyEventOrder` | 20 | 23 | 28.9s |  |
| 9 | `NetStream-SquareTest` | 79 | 91 | 40.2s |  |
| 10 | `PrototypeEventListeners` | 23 | 23 | 27.7s |  |
| 11 | `TextSnapshotTest` | 81 | 90 | 26.4s |  |
| 12 | `TextSnapshotTest__fp9` | 81 | 90 | 35.7s |  |
| 13 | `action_order/action_execution_order_test` | 12 | 12 | 20.8s |  |
| 14 | `action_order/action_execution_order_test6` | 5 | 21 | 29.5s |  |
| 15 | `callFunction_test` | 6 | 11 | 28.2s |  |
| 16 | `displaylist_depths/displaylist_depths_test` | 7 | 7 | 35.0s |  |
| 17 | `displaylist_depths/displaylist_depths_test2` | 14 | 14 | 20.4s |  |
| 18 | `displaylist_depths/displaylist_depths_test3` | 13 | 13 | 2.3s |  |
| 19 | `duplicate_movie_clip_test` | 4 | 4 | 18.0s |  |
| 20 | `init_action/InitActionTest` | 6 | 17 | 27.1s |  |
| 21 | `key_event_test` | 5 | 6 | 20.1s |  |
| 22 | `loading/LoadBitmapTest` | 2 | 3 | 20.8s |  |
| 23 | `loading/loadMovieTest` | 9 | 9 | 21.5s |  |
| 24 | `loop/loop_test10` | 23 | 23 | 21.1s |  |
| 25 | `loop/loop_test6` | 11 | 12 | 23.9s |  |
| 26 | `loop/loop_test7` | 1 | 8 | 22.9s |  |
| 27 | `masks_test` | 16 | 16 | 31.1s |  |
| 28 | `path_format_test` | 7 | 28 | 23.2s |  |
| 29 | `register_class/registerClassTest2` | 8 | 28 | 19.4s |  |
| 30 | `replace_buttons1test` | 3 | 3 | 18.8s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**1 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `loading/LoadBitmapTest__fp9` | 82.4% | 14 | 17 | 3 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**11 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `loading/LoadBitmapTest__fp9` | 82.4% | 14/17 | 17 | 17 |  |
| 2 | `GradientFillTest` | 44.2% | 123/278 | 278 | 278 |  |
| 3 | `GradientFillTest__fp9` | 44.2% | 123/278 | 278 | 278 |  |
| 4 | `action_order/action_execution_order_extend_test__fp9` | 32.3% | 10/31 | 30 | 31 |  |
| 5 | `action_order/action_execution_order_extend_test` | 21.9% | 7/32 | 30 | 32 |  |
| 6 | `action_order/ActionOrderTest4` | 16.7% | 14/84 | 84 | 64 |  |
| 7 | `action_order/PlaceAndRemove__fp9` | 16.5% | 15/91 | 15 | 91 |  |
| 8 | `action_order/PlaceAndRemove` | 15.6% | 15/96 | 15 | 96 |  |
| 9 | `action_order/ActionOrderTest5` | 13.7% | 7/51 | 48 | 51 |  |
| 10 | `register_class/RegisterClassTest4` | 13.0% | 7/54 | 54 | 42 |  |
| 11 | `action_order/ActionOrderTest3` | 4.1% | 3/73 | 73 | 62 |  |
