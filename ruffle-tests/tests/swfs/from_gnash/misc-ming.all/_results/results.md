# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-13 08:57 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 30m 7s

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
| 1 | `BeginBitmapFill` | 1 | 27.9s |  |
| 2 | `BitmapDataDraw` | 56 | 31.4s |  |
| 3 | `DefineEditTextTest` | 153 | 28.6s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 25.5s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 25.0s |  |
| 6 | `DepthLimitsTest` | 20 | 24.6s |  |
| 7 | `EmbeddedFontTest` | 87 | 21.2s |  |
| 8 | `PlaceObject2Test` | 9 | 19.8s |  |
| 9 | `PrototypeEventListeners__fp10` | 25 | 19.6s |  |
| 10 | `ResolveEventsTest` | 15 | 20.3s |  |
| 11 | `RollOverOutTest` | 5 | 2.0s |  |
| 12 | `VarAndCharClashTest` | 13 | 2.1s |  |
| 13 | `Version4Loader` | 11 | 2.0s |  |
| 14 | `Video-EmbedSquareTest` | 2 | 26.0s |  |
| 15 | `action_order/action_execution_order_test1` | 10 | 20.7s |  |
| 16 | `action_order/action_execution_order_test11` | 32 | 21.6s |  |
| 17 | `action_order/action_execution_order_test2` | 5 | 20.6s |  |
| 18 | `action_order/action_execution_order_test3` | 4 | 1.9s |  |
| 19 | `action_order/action_execution_order_test4` | 26 | 26.2s |  |
| 20 | `action_order/action_execution_order_test5` | 35 | 2.8s |  |
| 21 | `action_order/action_execution_order_test7` | 7 | 2.0s |  |
| 22 | `action_order/action_execution_order_test8-v5` | 11 | 19.9s |  |
| 23 | `action_order/action_execution_order_test8-v6` | 11 | 0.3s |  |
| 24 | `action_order/action_execution_order_test9` | 4 | 1.4s |  |
| 25 | `action_order/action_execution_order_test__fp9` | 18 | 1.9s |  |
| 26 | `attachExtImported` | 2 | 26.3s |  |
| 27 | `attachImported` | 2 | 2.0s |  |
| 28 | `attachMovieLoopingTest` | 41 | 25.7s |  |
| 29 | `attachMovieTest` | 12 | 26.1s |  |
| 30 | `consecutive_goto_frame_test` | 12 | 18.9s |  |
| 31 | `displaylist_depths/displaylist_depths_test10` | 10 | 19.0s |  |
| 32 | `displaylist_depths/displaylist_depths_test11` | 15 | 1.5s |  |
| 33 | `displaylist_depths/displaylist_depths_test4` | 26 | 1.6s |  |
| 34 | `displaylist_depths/displaylist_depths_test5` | 25 | 19.2s |  |
| 35 | `displaylist_depths/displaylist_depths_test6` | 13 | 1.4s |  |
| 36 | `displaylist_depths/displaylist_depths_test7` | 14 | 1.0s |  |
| 37 | `displaylist_depths/displaylist_depths_test8` | 15 | 1.4s |  |
| 38 | `displaylist_depths/displaylist_depths_test9` | 23 | 26.8s |  |
| 39 | `duplicate_movie_clip_test2` | 21 | 3.6s |  |
| 40 | `event_handler_scope_test` | 16 | 2.7s |  |
| 41 | `frame_label_test` | 17 | 3.5s |  |
| 42 | `getTimer_test` | 8 | 26.4s |  |
| 43 | `get_frame_number_test` | 31 | 28.4s |  |
| 44 | `gotoFrame2Test` | 9 | 27.4s |  |
| 45 | `goto_frame_test` | 15 | 20.2s |  |
| 46 | `init_action/InitActionTest2` | 29 | 20.9s |  |
| 47 | `instanceNameTest` | 5 | 1.5s |  |
| 48 | `loading/LoadVarsTest` | 36 | 21.5s |  |
| 49 | `loop/loop_test` | 21 | 19.8s |  |
| 50 | `loop/loop_test2` | 15 | 1.4s |  |
| 51 | `loop/loop_test3` | 16 | 1.7s |  |
| 52 | `loop/loop_test4` | 22 | 22.3s |  |
| 53 | `loop/loop_test5` | 24 | 2.6s |  |
| 54 | `loop/loop_test8` | 38 | 27.9s |  |
| 55 | `loop/loop_test9` | 15 | 26.4s |  |
| 56 | `loop/simple_loop_test` | 0 | 1.6s |  |
| 57 | `masks_test2` | 10 | 19.5s |  |
| 58 | `matrix_test` | 1086 | 94.9s |  |
| 59 | `morph_test1` | 0 | 20.2s |  |
| 60 | `move_object_test` | 11 | 19.7s |  |
| 61 | `multi_doactions_and_goto_frame_test` | 6 | 19.6s |  |
| 62 | `new_child_in_unload_test` | 11 | 19.9s |  |
| 63 | `opcode_guard_test` | 18 | 20.0s |  |
| 64 | `place_and_remove_object_insane_test` | 22 | 25.8s |  |
| 65 | `place_and_remove_object_test` | 13 | 2.3s |  |
| 66 | `place_object_test` | 12 | 2.6s |  |
| 67 | `place_object_test2` | 19 | 16.1s |  |
| 68 | `register_class/RegisterClassTest3` | 12 | 16.4s |  |
| 69 | `register_class/registerClassTest` | 51 | 18.2s |  |
| 70 | `replace_shapes1test` | 23 | 0.3s |  |
| 71 | `replace_sprites1test` | 21 | 0.3s |  |
| 72 | `reverse_execute_PlaceObject2_test1` | 8 | 19.9s |  |
| 73 | `reverse_execute_PlaceObject2_test2` | 10 | 20.1s |  |
| 74 | `runtime_vm_stack_test` | 9 | 20.1s |  |
| 75 | `shape_test` | 21 | 21.0s |  |
| 76 | `static_vs_dynamic1` | 17 | 1.4s |  |
| 77 | `static_vs_dynamic2` | 18 | 19.9s |  |
| 78 | `timeline_var_test` | 11 | 19.8s |  |
| 79 | `unload_movieclip_test1` | 6 | 1.4s |  |

## Ruffle-Matched Tests

**30 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 2.6s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 2.6s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 26.0s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 20.5s |  |
| 5 | `DefineTextTest` | 4 | 4 | 2.0s |  |
| 6 | `DragDropTest` | 4 | 4 | 2.8s |  |
| 7 | `DrawingApiTest` | 1 | 14 | 4.9s |  |
| 8 | `KeyEventOrder` | 20 | 23 | 19.9s |  |
| 9 | `NetStream-SquareTest` | 79 | 91 | 26.7s |  |
| 10 | `PrototypeEventListeners` | 23 | 23 | 19.7s |  |
| 11 | `TextSnapshotTest` | 81 | 90 | 25.7s |  |
| 12 | `TextSnapshotTest__fp9` | 81 | 90 | 35.9s |  |
| 13 | `action_order/action_execution_order_test` | 12 | 12 | 3.2s |  |
| 14 | `action_order/action_execution_order_test6` | 5 | 21 | 26.0s |  |
| 15 | `callFunction_test` | 6 | 11 | 2.5s |  |
| 16 | `displaylist_depths/displaylist_depths_test` | 7 | 7 | 26.1s |  |
| 17 | `displaylist_depths/displaylist_depths_test2` | 14 | 14 | 20.2s |  |
| 18 | `displaylist_depths/displaylist_depths_test3` | 13 | 13 | 1.6s |  |
| 19 | `duplicate_movie_clip_test` | 4 | 4 | 27.5s |  |
| 20 | `init_action/InitActionTest` | 6 | 17 | 19.9s |  |
| 21 | `key_event_test` | 5 | 6 | 20.3s |  |
| 22 | `loading/LoadBitmapTest` | 2 | 3 | 20.1s |  |
| 23 | `loading/loadMovieTest` | 9 | 9 | 21.4s |  |
| 24 | `loop/loop_test10` | 23 | 23 | 20.3s |  |
| 25 | `loop/loop_test6` | 11 | 12 | 22.3s |  |
| 26 | `loop/loop_test7` | 1 | 8 | 26.4s |  |
| 27 | `masks_test` | 16 | 16 | 27.5s |  |
| 28 | `path_format_test` | 7 | 28 | 5.0s |  |
| 29 | `register_class/registerClassTest2` | 8 | 28 | 0.4s |  |
| 30 | `replace_buttons1test` | 3 | 3 | 0.3s |  |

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
