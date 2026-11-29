# Ruffle Test Results (Unfiltered)

**Date**: 2026-11-29 20:58 UTC

**Git SHA**: `a15ab994e2`

**Run Duration**: 39m 47s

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
| 1 | `BeginBitmapFill` | 1 | 22.0s |  |
| 2 | `BitmapDataDraw` | 56 | 23.5s |  |
| 3 | `DefineEditTextTest` | 153 | 38.3s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 33.9s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 28.8s |  |
| 6 | `DepthLimitsTest` | 20 | 24.9s |  |
| 7 | `EmbeddedFontTest` | 87 | 25.2s |  |
| 8 | `PlaceObject2Test` | 9 | 21.4s |  |
| 9 | `PrototypeEventListeners__fp10` | 25 | 26.7s |  |
| 10 | `ResolveEventsTest` | 15 | 27.9s |  |
| 11 | `RollOverOutTest` | 5 | 27.6s |  |
| 12 | `VarAndCharClashTest` | 13 | 2.2s |  |
| 13 | `Version4Loader` | 11 | 2.1s |  |
| 14 | `Video-EmbedSquareTest` | 2 | 21.1s |  |
| 15 | `action_order/action_execution_order_test1` | 10 | 20.8s |  |
| 16 | `action_order/action_execution_order_test11` | 32 | 21.8s |  |
| 17 | `action_order/action_execution_order_test2` | 5 | 21.3s |  |
| 18 | `action_order/action_execution_order_test3` | 4 | 21.1s |  |
| 19 | `action_order/action_execution_order_test4` | 26 | 22.0s |  |
| 20 | `action_order/action_execution_order_test5` | 35 | 2.9s |  |
| 21 | `action_order/action_execution_order_test7` | 7 | 2.3s |  |
| 22 | `action_order/action_execution_order_test8-v5` | 11 | 21.9s |  |
| 23 | `action_order/action_execution_order_test8-v6` | 11 | 1.1s |  |
| 24 | `action_order/action_execution_order_test9` | 4 | 2.3s |  |
| 25 | `action_order/action_execution_order_test__fp9` | 18 | 22.0s |  |
| 26 | `attachExtImported` | 2 | 25.7s |  |
| 27 | `attachImported` | 2 | 2.9s |  |
| 28 | `attachMovieLoopingTest` | 41 | 25.1s |  |
| 29 | `attachMovieTest` | 12 | 25.2s |  |
| 30 | `consecutive_goto_frame_test` | 12 | 17.8s |  |
| 31 | `displaylist_depths/displaylist_depths_test10` | 10 | 17.8s |  |
| 32 | `displaylist_depths/displaylist_depths_test11` | 15 | 25.6s |  |
| 33 | `displaylist_depths/displaylist_depths_test4` | 26 | 3.3s |  |
| 34 | `displaylist_depths/displaylist_depths_test5` | 25 | 27.2s |  |
| 35 | `displaylist_depths/displaylist_depths_test6` | 13 | 3.5s |  |
| 36 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.9s |  |
| 37 | `displaylist_depths/displaylist_depths_test8` | 15 | 3.4s |  |
| 38 | `displaylist_depths/displaylist_depths_test9` | 23 | 27.6s |  |
| 39 | `duplicate_movie_clip_test2` | 21 | 28.0s |  |
| 40 | `event_handler_scope_test` | 16 | 3.7s |  |
| 41 | `frame_label_test` | 17 | 25.7s |  |
| 42 | `getTimer_test` | 8 | 24.6s |  |
| 43 | `get_frame_number_test` | 31 | 26.8s |  |
| 44 | `gotoFrame2Test` | 9 | 24.4s |  |
| 45 | `goto_frame_test` | 15 | 21.6s |  |
| 46 | `init_action/InitActionTest2` | 29 | 22.2s |  |
| 47 | `instanceNameTest` | 5 | 2.2s |  |
| 48 | `loading/LoadVarsTest` | 36 | 23.8s |  |
| 49 | `loop/loop_test` | 21 | 26.7s |  |
| 50 | `loop/loop_test2` | 15 | 26.7s |  |
| 51 | `loop/loop_test3` | 16 | 22.5s |  |
| 52 | `loop/loop_test4` | 22 | 23.3s |  |
| 53 | `loop/loop_test5` | 24 | 3.9s |  |
| 54 | `loop/loop_test8` | 38 | 22.3s |  |
| 55 | `loop/loop_test9` | 15 | 20.7s |  |
| 56 | `loop/simple_loop_test` | 0 | 22.2s |  |
| 57 | `masks_test2` | 10 | 27.7s |  |
| 58 | `matrix_test` | 1086 | 124.1s |  |
| 59 | `morph_test1` | 0 | 29.3s |  |
| 60 | `move_object_test` | 11 | 20.5s |  |
| 61 | `multi_doactions_and_goto_frame_test` | 6 | 20.1s |  |
| 62 | `new_child_in_unload_test` | 11 | 20.4s |  |
| 63 | `opcode_guard_test` | 18 | 20.4s |  |
| 64 | `place_and_remove_object_insane_test` | 22 | 21.2s |  |
| 65 | `place_and_remove_object_test` | 13 | 2.4s |  |
| 66 | `place_object_test` | 12 | 22.6s |  |
| 67 | `place_object_test2` | 19 | 19.7s |  |
| 68 | `register_class/RegisterClassTest3` | 12 | 19.8s |  |
| 69 | `register_class/registerClassTest` | 51 | 22.9s |  |
| 70 | `replace_shapes1test` | 23 | 4.0s |  |
| 71 | `replace_sprites1test` | 21 | 4.1s |  |
| 72 | `reverse_execute_PlaceObject2_test1` | 8 | 26.6s |  |
| 73 | `reverse_execute_PlaceObject2_test2` | 10 | 26.9s |  |
| 74 | `runtime_vm_stack_test` | 9 | 26.7s |  |
| 75 | `shape_test` | 21 | 33.8s |  |
| 76 | `static_vs_dynamic1` | 17 | 20.0s |  |
| 77 | `static_vs_dynamic2` | 18 | 19.9s |  |
| 78 | `timeline_var_test` | 11 | 20.1s |  |
| 79 | `unload_movieclip_test1` | 6 | 0.9s |  |

## Ruffle-Matched Tests

**30 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 2.3s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 2.3s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 33.4s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 27.7s |  |
| 5 | `DefineTextTest` | 4 | 4 | 23.0s |  |
| 6 | `DragDropTest` | 4 | 4 | 4.0s |  |
| 7 | `DrawingApiTest` | 1 | 14 | 6.1s |  |
| 8 | `KeyEventOrder` | 20 | 23 | 21.7s |  |
| 9 | `NetStream-SquareTest` | 79 | 92 | 31.0s |  |
| 10 | `PrototypeEventListeners` | 23 | 23 | 21.2s |  |
| 11 | `TextSnapshotTest` | 81 | 90 | 36.9s |  |
| 12 | `TextSnapshotTest__fp9` | 81 | 90 | 28.0s |  |
| 13 | `action_order/action_execution_order_test` | 12 | 12 | 20.5s |  |
| 14 | `action_order/action_execution_order_test6` | 5 | 21 | 22.0s |  |
| 15 | `callFunction_test` | 6 | 11 | 17.9s |  |
| 16 | `displaylist_depths/displaylist_depths_test` | 7 | 7 | 24.1s |  |
| 17 | `displaylist_depths/displaylist_depths_test2` | 14 | 14 | 26.0s |  |
| 18 | `displaylist_depths/displaylist_depths_test3` | 13 | 13 | 3.4s |  |
| 19 | `duplicate_movie_clip_test` | 4 | 4 | 28.3s |  |
| 20 | `init_action/InitActionTest` | 6 | 17 | 21.5s |  |
| 21 | `key_event_test` | 5 | 6 | 22.5s |  |
| 22 | `loading/LoadBitmapTest` | 2 | 3 | 21.9s |  |
| 23 | `loading/loadMovieTest` | 9 | 9 | 29.0s |  |
| 24 | `loop/loop_test10` | 23 | 23 | 27.8s |  |
| 25 | `loop/loop_test6` | 11 | 12 | 22.9s |  |
| 26 | `loop/loop_test7` | 1 | 8 | 21.6s |  |
| 27 | `masks_test` | 16 | 16 | 39.6s |  |
| 28 | `path_format_test` | 7 | 28 | 22.8s |  |
| 29 | `register_class/registerClassTest2` | 8 | 28 | 29.2s |  |
| 30 | `replace_buttons1test` | 3 | 3 | 27.7s |  |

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
