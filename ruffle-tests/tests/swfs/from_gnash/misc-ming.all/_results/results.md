# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-20 09:47 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 25m 55s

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
| 1 | `BeginBitmapFill` | 1 | 21.4s |  |
| 2 | `BitmapDataDraw` | 56 | 24.2s |  |
| 3 | `DefineEditTextTest` | 153 | 37.4s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 33.9s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 23.3s |  |
| 6 | `DepthLimitsTest` | 20 | 22.6s |  |
| 7 | `EmbeddedFontTest` | 87 | 30.4s |  |
| 8 | `PlaceObject2Test` | 9 | 2.5s |  |
| 9 | `PrototypeEventListeners__fp10` | 25 | 19.2s |  |
| 10 | `ResolveEventsTest` | 15 | 19.6s |  |
| 11 | `RollOverOutTest` | 5 | 1.9s |  |
| 12 | `VarAndCharClashTest` | 13 | 1.4s |  |
| 13 | `Version4Loader` | 11 | 1.4s |  |
| 14 | `Video-EmbedSquareTest` | 2 | 20.0s |  |
| 15 | `action_order/action_execution_order_test1` | 10 | 19.9s |  |
| 16 | `action_order/action_execution_order_test11` | 32 | 20.6s |  |
| 17 | `action_order/action_execution_order_test2` | 5 | 19.9s |  |
| 18 | `action_order/action_execution_order_test3` | 4 | 1.6s |  |
| 19 | `action_order/action_execution_order_test4` | 26 | 27.4s |  |
| 20 | `action_order/action_execution_order_test5` | 35 | 3.2s |  |
| 21 | `action_order/action_execution_order_test7` | 7 | 2.3s |  |
| 22 | `action_order/action_execution_order_test8-v5` | 11 | 34.6s |  |
| 23 | `action_order/action_execution_order_test8-v6` | 11 | 0.7s |  |
| 24 | `action_order/action_execution_order_test9` | 4 | 2.6s |  |
| 25 | `action_order/action_execution_order_test__fp9` | 18 | 3.2s |  |
| 26 | `attachExtImported` | 2 | 26.2s |  |
| 27 | `attachImported` | 2 | 2.0s |  |
| 28 | `attachMovieLoopingTest` | 41 | 25.2s |  |
| 29 | `attachMovieTest` | 12 | 25.6s |  |
| 30 | `consecutive_goto_frame_test` | 12 | 15.5s |  |
| 31 | `displaylist_depths/displaylist_depths_test10` | 10 | 1.4s |  |
| 32 | `displaylist_depths/displaylist_depths_test11` | 15 | 1.9s |  |
| 33 | `displaylist_depths/displaylist_depths_test4` | 26 | 1.9s |  |
| 34 | `displaylist_depths/displaylist_depths_test5` | 25 | 2.4s |  |
| 35 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.4s |  |
| 36 | `displaylist_depths/displaylist_depths_test7` | 14 | 1.7s |  |
| 37 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.2s |  |
| 38 | `displaylist_depths/displaylist_depths_test9` | 23 | 21.2s |  |
| 39 | `duplicate_movie_clip_test2` | 21 | 2.4s |  |
| 40 | `event_handler_scope_test` | 16 | 1.8s |  |
| 41 | `frame_label_test` | 17 | 3.2s |  |
| 42 | `getTimer_test` | 8 | 21.2s |  |
| 43 | `get_frame_number_test` | 31 | 4.5s |  |
| 44 | `gotoFrame2Test` | 9 | 21.0s |  |
| 45 | `goto_frame_test` | 15 | 22.3s |  |
| 46 | `init_action/InitActionTest2` | 29 | 22.9s |  |
| 47 | `instanceNameTest` | 5 | 1.8s |  |
| 48 | `loading/LoadVarsTest` | 36 | 30.2s |  |
| 49 | `loop/loop_test` | 21 | 15.4s |  |
| 50 | `loop/loop_test2` | 15 | 1.4s |  |
| 51 | `loop/loop_test3` | 16 | 1.4s |  |
| 52 | `loop/loop_test4` | 22 | 2.2s |  |
| 53 | `loop/loop_test5` | 24 | 2.2s |  |
| 54 | `loop/loop_test8` | 38 | 3.9s |  |
| 55 | `loop/loop_test9` | 15 | 24.3s |  |
| 56 | `loop/simple_loop_test` | 0 | 1.5s |  |
| 57 | `masks_test2` | 10 | 18.7s |  |
| 58 | `matrix_test` | 1086 | 88.9s |  |
| 59 | `morph_test1` | 0 | 18.4s |  |
| 60 | `move_object_test` | 11 | 20.2s |  |
| 61 | `multi_doactions_and_goto_frame_test` | 6 | 20.1s |  |
| 62 | `new_child_in_unload_test` | 11 | 21.0s |  |
| 63 | `opcode_guard_test` | 18 | 2.2s |  |
| 64 | `place_and_remove_object_insane_test` | 22 | 19.6s |  |
| 65 | `place_and_remove_object_test` | 13 | 1.5s |  |
| 66 | `place_object_test` | 12 | 1.7s |  |
| 67 | `place_object_test2` | 19 | 2.6s |  |
| 68 | `register_class/RegisterClassTest3` | 12 | 23.9s |  |
| 69 | `register_class/registerClassTest` | 51 | 26.5s |  |
| 70 | `replace_shapes1test` | 23 | 0.3s |  |
| 71 | `replace_sprites1test` | 21 | 0.5s |  |
| 72 | `reverse_execute_PlaceObject2_test1` | 8 | 1.4s |  |
| 73 | `reverse_execute_PlaceObject2_test2` | 10 | 1.6s |  |
| 74 | `runtime_vm_stack_test` | 9 | 19.5s |  |
| 75 | `shape_test` | 21 | 20.3s |  |
| 76 | `static_vs_dynamic1` | 17 | 1.4s |  |
| 77 | `static_vs_dynamic2` | 18 | 20.2s |  |
| 78 | `timeline_var_test` | 11 | 1.6s |  |
| 79 | `unload_movieclip_test1` | 6 | 1.4s |  |

## Ruffle-Matched Tests

**30 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 2.1s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 2.1s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 8.1s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 26.7s |  |
| 5 | `DefineTextTest` | 4 | 4 | 2.1s |  |
| 6 | `DragDropTest` | 4 | 4 | 2.9s |  |
| 7 | `DrawingApiTest` | 1 | 14 | 6.9s |  |
| 8 | `KeyEventOrder` | 20 | 23 | 2.7s |  |
| 9 | `NetStream-SquareTest` | 79 | 91 | 36.6s |  |
| 10 | `PrototypeEventListeners` | 23 | 23 | 25.4s |  |
| 11 | `TextSnapshotTest` | 81 | 90 | 25.2s |  |
| 12 | `TextSnapshotTest__fp9` | 81 | 90 | 26.2s |  |
| 13 | `action_order/action_execution_order_test` | 12 | 12 | 3.0s |  |
| 14 | `action_order/action_execution_order_test6` | 5 | 21 | 27.1s |  |
| 15 | `callFunction_test` | 6 | 11 | 2.0s |  |
| 16 | `displaylist_depths/displaylist_depths_test` | 7 | 7 | 20.8s |  |
| 17 | `displaylist_depths/displaylist_depths_test2` | 14 | 14 | 2.0s |  |
| 18 | `displaylist_depths/displaylist_depths_test3` | 13 | 13 | 2.1s |  |
| 19 | `duplicate_movie_clip_test` | 4 | 4 | 21.6s |  |
| 20 | `init_action/InitActionTest` | 6 | 17 | 21.6s |  |
| 21 | `key_event_test` | 5 | 6 | 29.0s |  |
| 22 | `loading/LoadBitmapTest` | 2 | 3 | 28.0s |  |
| 23 | `loading/loadMovieTest` | 9 | 9 | 16.9s |  |
| 24 | `loop/loop_test10` | 23 | 23 | 16.1s |  |
| 25 | `loop/loop_test6` | 11 | 12 | 16.7s |  |
| 26 | `loop/loop_test7` | 1 | 8 | 24.7s |  |
| 27 | `masks_test` | 16 | 16 | 27.1s |  |
| 28 | `path_format_test` | 7 | 28 | 3.1s |  |
| 29 | `register_class/registerClassTest2` | 8 | 28 | 0.3s |  |
| 30 | `replace_buttons1test` | 3 | 3 | 0.4s |  |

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
