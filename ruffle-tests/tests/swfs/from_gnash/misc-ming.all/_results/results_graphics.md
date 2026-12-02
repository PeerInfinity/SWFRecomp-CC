# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-02 19:18 UTC

**Git SHA**: `627aab5cee`

**Run Duration**: 37m 13s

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
| 1 | `BeginBitmapFill` | 1 | 28.3s |  |
| 2 | `BitmapDataDraw` | 56 | 30.9s |  |
| 3 | `DefineEditTextTest` | 153 | 37.0s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 33.0s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 29.7s |  |
| 6 | `DepthLimitsTest` | 20 | 28.9s |  |
| 7 | `EmbeddedFontTest` | 87 | 28.0s |  |
| 8 | `PlaceObject2Test` | 9 | 19.5s |  |
| 9 | `PrototypeEventListeners__fp10` | 25 | 21.1s |  |
| 10 | `ResolveEventsTest` | 15 | 21.9s |  |
| 11 | `RollOverOutTest` | 5 | 21.9s |  |
| 12 | `VarAndCharClashTest` | 13 | 3.2s |  |
| 13 | `Version4Loader` | 11 | 3.2s |  |
| 14 | `Video-EmbedSquareTest` | 2 | 27.1s |  |
| 15 | `action_order/action_execution_order_test1` | 10 | 20.4s |  |
| 16 | `action_order/action_execution_order_test11` | 32 | 21.4s |  |
| 17 | `action_order/action_execution_order_test2` | 5 | 20.1s |  |
| 18 | `action_order/action_execution_order_test3` | 4 | 20.7s |  |
| 19 | `action_order/action_execution_order_test4` | 26 | 21.1s |  |
| 20 | `action_order/action_execution_order_test5` | 35 | 2.8s |  |
| 21 | `action_order/action_execution_order_test7` | 7 | 2.2s |  |
| 22 | `action_order/action_execution_order_test8-v5` | 11 | 21.3s |  |
| 23 | `action_order/action_execution_order_test8-v6` | 11 | 1.1s |  |
| 24 | `action_order/action_execution_order_test9` | 4 | 2.3s |  |
| 25 | `action_order/action_execution_order_test__fp9` | 18 | 21.6s |  |
| 26 | `attachExtImported` | 2 | 21.9s |  |
| 27 | `attachImported` | 2 | 2.3s |  |
| 28 | `attachMovieLoopingTest` | 41 | 21.5s |  |
| 29 | `attachMovieTest` | 12 | 22.0s |  |
| 30 | `consecutive_goto_frame_test` | 12 | 20.5s |  |
| 31 | `displaylist_depths/displaylist_depths_test10` | 10 | 20.5s |  |
| 32 | `displaylist_depths/displaylist_depths_test11` | 15 | 21.6s |  |
| 33 | `displaylist_depths/displaylist_depths_test4` | 26 | 2.9s |  |
| 34 | `displaylist_depths/displaylist_depths_test5` | 25 | 20.4s |  |
| 35 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.2s |  |
| 36 | `displaylist_depths/displaylist_depths_test7` | 14 | 1.8s |  |
| 37 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.2s |  |
| 38 | `displaylist_depths/displaylist_depths_test9` | 23 | 21.3s |  |
| 39 | `duplicate_movie_clip_test2` | 21 | 21.2s |  |
| 40 | `event_handler_scope_test` | 16 | 2.5s |  |
| 41 | `frame_label_test` | 17 | 21.4s |  |
| 42 | `getTimer_test` | 8 | 20.6s |  |
| 43 | `get_frame_number_test` | 31 | 22.3s |  |
| 44 | `gotoFrame2Test` | 9 | 20.2s |  |
| 45 | `goto_frame_test` | 15 | 21.3s |  |
| 46 | `init_action/InitActionTest2` | 29 | 22.2s |  |
| 47 | `instanceNameTest` | 5 | 2.2s |  |
| 48 | `loading/LoadVarsTest` | 36 | 23.1s |  |
| 49 | `loop/loop_test` | 21 | 20.4s |  |
| 50 | `loop/loop_test2` | 15 | 20.4s |  |
| 51 | `loop/loop_test3` | 16 | 20.2s |  |
| 52 | `loop/loop_test4` | 22 | 21.1s |  |
| 53 | `loop/loop_test5` | 24 | 3.0s |  |
| 54 | `loop/loop_test8` | 38 | 22.4s |  |
| 55 | `loop/loop_test9` | 15 | 20.9s |  |
| 56 | `loop/simple_loop_test` | 0 | 21.9s |  |
| 57 | `masks_test2` | 10 | 21.8s |  |
| 58 | `matrix_test` | 1086 | 104.0s |  |
| 59 | `morph_test1` | 0 | 24.4s |  |
| 60 | `move_object_test` | 11 | 20.2s |  |
| 61 | `multi_doactions_and_goto_frame_test` | 6 | 20.4s |  |
| 62 | `new_child_in_unload_test` | 11 | 20.6s |  |
| 63 | `opcode_guard_test` | 18 | 20.9s |  |
| 64 | `place_and_remove_object_insane_test` | 22 | 16.8s |  |
| 65 | `place_and_remove_object_test` | 13 | 2.3s |  |
| 66 | `place_object_test` | 12 | 17.8s |  |
| 67 | `place_object_test2` | 19 | 26.6s |  |
| 68 | `register_class/RegisterClassTest3` | 12 | 26.5s |  |
| 69 | `register_class/registerClassTest` | 51 | 29.4s |  |
| 70 | `replace_shapes1test` | 23 | 2.5s |  |
| 71 | `replace_sprites1test` | 21 | 2.6s |  |
| 72 | `reverse_execute_PlaceObject2_test1` | 8 | 20.6s |  |
| 73 | `reverse_execute_PlaceObject2_test2` | 10 | 20.7s |  |
| 74 | `runtime_vm_stack_test` | 9 | 20.8s |  |
| 75 | `shape_test` | 21 | 26.8s |  |
| 76 | `static_vs_dynamic1` | 17 | 17.6s |  |
| 77 | `static_vs_dynamic2` | 18 | 18.3s |  |
| 78 | `timeline_var_test` | 11 | 17.7s |  |
| 79 | `unload_movieclip_test1` | 6 | 1.9s |  |

## Ruffle-Matched Tests

**30 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 3.7s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 3.7s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 33.6s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 27.8s |  |
| 5 | `DefineTextTest` | 4 | 4 | 26.9s |  |
| 6 | `DragDropTest` | 4 | 4 | 4.6s |  |
| 7 | `DrawingApiTest` | 1 | 14 | 7.5s |  |
| 8 | `KeyEventOrder` | 20 | 23 | 19.7s |  |
| 9 | `NetStream-SquareTest` | 79 | 91 | 26.6s |  |
| 10 | `PrototypeEventListeners` | 23 | 23 | 20.2s |  |
| 11 | `TextSnapshotTest` | 81 | 90 | 28.1s |  |
| 12 | `TextSnapshotTest__fp9` | 81 | 90 | 37.1s |  |
| 13 | `action_order/action_execution_order_test` | 12 | 12 | 29.2s |  |
| 14 | `action_order/action_execution_order_test6` | 5 | 21 | 21.0s |  |
| 15 | `callFunction_test` | 6 | 11 | 21.1s |  |
| 16 | `displaylist_depths/displaylist_depths_test` | 7 | 7 | 26.1s |  |
| 17 | `displaylist_depths/displaylist_depths_test2` | 14 | 14 | 22.4s |  |
| 18 | `displaylist_depths/displaylist_depths_test3` | 13 | 13 | 3.0s |  |
| 19 | `duplicate_movie_clip_test` | 4 | 4 | 21.6s |  |
| 20 | `init_action/InitActionTest` | 6 | 17 | 21.2s |  |
| 21 | `key_event_test` | 5 | 6 | 22.3s |  |
| 22 | `loading/LoadBitmapTest` | 2 | 3 | 21.4s |  |
| 23 | `loading/loadMovieTest` | 9 | 9 | 21.8s |  |
| 24 | `loop/loop_test10` | 23 | 23 | 21.1s |  |
| 25 | `loop/loop_test6` | 11 | 12 | 21.3s |  |
| 26 | `loop/loop_test7` | 1 | 8 | 21.1s |  |
| 27 | `masks_test` | 16 | 16 | 31.3s |  |
| 28 | `path_format_test` | 7 | 28 | 19.1s |  |
| 29 | `register_class/registerClassTest2` | 8 | 28 | 21.8s |  |
| 30 | `replace_buttons1test` | 3 | 3 | 20.8s |  |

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
