# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-26 09:34 UTC

**Git SHA**: `38475b7f0d`

**Run Duration**: 11m 31s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 120 |
| Passing | **111** (92.5%) |
| Ruffle-matched | 5 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **116** (96.7%) |
| Failing | 4 |
| Total expected lines | 5953 |
| Matching lines | 5881 (98.8%) |
| Mismatched lines | 72 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 4 | 100.0% |

## Passing Tests

**111 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 6.3s |  |
| 2 | `BitmapDataDraw` | 56 | 8.1s |  |
| 3 | `ButtonEventsTest` | 679 | 10.5s |  |
| 4 | `DefineEditTextTest` | 153 | 15.8s |  |
| 5 | `DefineEditTextVariableNameTest` | 72 | 11.5s |  |
| 6 | `DefineEditTextVariableNameTest2` | 39 | 8.1s |  |
| 7 | `DefineTextTest` | 16 | 4.7s |  |
| 8 | `DepthLimitsTest` | 20 | 6.5s |  |
| 9 | `DragDropTest` | 44 | 5.6s |  |
| 10 | `DrawingApiTest` | 93 | 7.4s |  |
| 11 | `EmbeddedFontTest` | 87 | 8.4s |  |
| 12 | `GradientFillTest` | 278 | 4.7s |  |
| 13 | `GradientFillTest__fp9` | 278 | 3.2s |  |
| 14 | `KeyEventOrder` | 26 | 4.2s |  |
| 15 | `NetStream-SquareTest` | 216 | 14.1s |  |
| 16 | `PlaceObject2Test` | 9 | 3.9s |  |
| 17 | `PrototypeEventListeners` | 32 | 3.7s |  |
| 18 | `ResolveEventsTest` | 15 | 4.7s |  |
| 19 | `RollOverOutTest` | 5 | 5.0s |  |
| 20 | `TextSnapshotTest` | 132 | 12.7s |  |
| 21 | `VarAndCharClashTest` | 13 | 4.0s |  |
| 22 | `Version4Loader` | 11 | 4.0s |  |
| 23 | `Video-EmbedSquareTest` | 2 | 4.4s |  |
| 24 | `action_order/ActionOrderTest3` | 62 | 4.3s |  |
| 25 | `action_order/ActionOrderTest4` | 64 | 4.1s |  |
| 26 | `action_order/ActionOrderTest5` | 51 | 3.8s |  |
| 27 | `action_order/PlaceAndRemove` | 96 | 3.0s |  |
| 28 | `action_order/action_execution_order_extend_test` | 32 | 4.9s |  |
| 29 | `action_order/action_execution_order_test` | 19 | 4.4s |  |
| 30 | `action_order/action_execution_order_test1` | 10 | 4.0s |  |
| 31 | `action_order/action_execution_order_test11` | 32 | 5.0s |  |
| 32 | `action_order/action_execution_order_test2` | 5 | 4.1s |  |
| 33 | `action_order/action_execution_order_test3` | 4 | 3.8s |  |
| 34 | `action_order/action_execution_order_test4` | 26 | 4.1s |  |
| 35 | `action_order/action_execution_order_test5` | 35 | 3.8s |  |
| 36 | `action_order/action_execution_order_test6` | 24 | 4.1s |  |
| 37 | `action_order/action_execution_order_test7` | 7 | 3.2s |  |
| 38 | `action_order/action_execution_order_test8-v5` | 11 | 4.7s |  |
| 39 | `action_order/action_execution_order_test8-v6` | 11 | 3.0s |  |
| 40 | `action_order/action_execution_order_test9` | 4 | 3.9s |  |
| 41 | `attachExtImported` | 2 | 4.6s |  |
| 42 | `attachImported` | 2 | 3.3s |  |
| 43 | `attachMovieLoopingTest` | 41 | 3.5s |  |
| 44 | `attachMovieTest` | 12 | 3.9s |  |
| 45 | `callFunction_test` | 11 | 4.2s |  |
| 46 | `consecutive_goto_frame_test` | 12 | 3.5s |  |
| 47 | `displaylist_depths/displaylist_depths_test` | 111 | 10.6s |  |
| 48 | `displaylist_depths/displaylist_depths_test10` | 10 | 3.1s |  |
| 49 | `displaylist_depths/displaylist_depths_test11` | 15 | 4.3s |  |
| 50 | `displaylist_depths/displaylist_depths_test2` | 31 | 4.5s |  |
| 51 | `displaylist_depths/displaylist_depths_test3` | 32 | 4.2s |  |
| 52 | `displaylist_depths/displaylist_depths_test4` | 26 | 4.2s |  |
| 53 | `displaylist_depths/displaylist_depths_test5` | 25 | 3.2s |  |
| 54 | `displaylist_depths/displaylist_depths_test6` | 13 | 3.1s |  |
| 55 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.5s |  |
| 56 | `displaylist_depths/displaylist_depths_test8` | 15 | 3.0s |  |
| 57 | `displaylist_depths/displaylist_depths_test9` | 23 | 5.7s |  |
| 58 | `duplicate_movie_clip_test` | 33 | 6.2s |  |
| 59 | `duplicate_movie_clip_test2` | 21 | 5.7s |  |
| 60 | `event_handler_scope_test` | 16 | 4.7s |  |
| 61 | `frame_label_test` | 17 | 6.0s |  |
| 62 | `getTimer_test` | 8 | 4.5s |  |
| 63 | `get_frame_number_test` | 31 | 7.2s |  |
| 64 | `gotoFrame2Test` | 9 | 4.3s |  |
| 65 | `goto_frame_test` | 15 | 3.4s |  |
| 66 | `init_action/InitActionTest` | 17 | 3.2s |  |
| 67 | `init_action/InitActionTest2` | 29 | 4.1s |  |
| 68 | `instanceNameTest` | 5 | 2.7s |  |
| 69 | `key_event_test` | 66 | 7.3s |  |
| 70 | `loading/LoadBitmapTest` | 17 | 6.0s |  |
| 71 | `loading/LoadVarsTest` | 36 | 8.8s |  |
| 72 | `loading/loadMovieTest` | 80 | 9.7s |  |
| 73 | `loop/loop_test` | 21 | 4.7s |  |
| 74 | `loop/loop_test10` | 28 | 5.7s |  |
| 75 | `loop/loop_test2` | 15 | 4.5s |  |
| 76 | `loop/loop_test3` | 16 | 3.1s |  |
| 77 | `loop/loop_test4` | 22 | 3.7s |  |
| 78 | `loop/loop_test5` | 24 | 3.8s |  |
| 79 | `loop/loop_test6` | 23 | 3.7s |  |
| 80 | `loop/loop_test7` | 15 | 4.9s |  |
| 81 | `loop/loop_test8` | 38 | 6.8s |  |
| 82 | `loop/loop_test9` | 15 | 4.3s |  |
| 83 | `loop/simple_loop_test` | 0 | 5.2s |  |
| 84 | `masks_test` | 175 | 11.9s |  |
| 85 | `masks_test2` | 10 | 3.3s |  |
| 86 | `matrix_test` | 1086 | 78.5s |  |
| 87 | `morph_test1` | 0 | 3.5s |  |
| 88 | `move_object_test` | 11 | 4.7s |  |
| 89 | `multi_doactions_and_goto_frame_test` | 6 | 4.5s |  |
| 90 | `new_child_in_unload_test` | 11 | 4.7s |  |
| 91 | `opcode_guard_test` | 18 | 5.0s |  |
| 92 | `path_format_test` | 28 | 5.4s |  |
| 93 | `place_and_remove_object_insane_test` | 22 | 3.5s |  |
| 94 | `place_and_remove_object_test` | 13 | 3.2s |  |
| 95 | `place_object_test` | 12 | 3.2s |  |
| 96 | `place_object_test2` | 19 | 4.2s |  |
| 97 | `register_class/RegisterClassTest3` | 12 | 4.5s |  |
| 98 | `register_class/RegisterClassTest4` | 42 | 5.3s |  |
| 99 | `register_class/registerClassTest` | 51 | 6.9s |  |
| 100 | `register_class/registerClassTest2` | 44 | 6.4s |  |
| 101 | `replace_buttons1test` | 18 | 4.9s |  |
| 102 | `replace_shapes1test` | 23 | 5.0s |  |
| 103 | `replace_sprites1test` | 21 | 4.9s |  |
| 104 | `reverse_execute_PlaceObject2_test1` | 8 | 4.5s |  |
| 105 | `reverse_execute_PlaceObject2_test2` | 10 | 4.8s |  |
| 106 | `runtime_vm_stack_test` | 9 | 4.9s |  |
| 107 | `shape_test` | 21 | 6.2s |  |
| 108 | `static_vs_dynamic1` | 17 | 3.8s |  |
| 109 | `static_vs_dynamic2` | 18 | 4.2s |  |
| 110 | `timeline_var_test` | 11 | 3.9s |  |
| 111 | `unload_movieclip_test1` | 6 | 3.7s |  |

## Ruffle-Matched Tests

**5 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 2.8s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 2.8s |  |
| 3 | `ButtonPropertiesTest` | 11 | 20 | 4.4s |  |
| 4 | `TextSnapshotTest__fp9` | 12 | 90 | 14.0s |  |
| 5 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 2.5s |  |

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

**4 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `action_order/PlaceAndRemove__fp9` | 94.8% | 91/96 | 96 | 91 |  |
| 2 | `loading/LoadBitmapTest__fp9` | 94.1% | 16/17 | 17 | 17 |  |
| 3 | `action_order/action_execution_order_test__fp9` | 36.8% | 7/19 | 19 | 18 |  |
| 4 | `PrototypeEventListeners__fp10` | 28.1% | 9/32 | 32 | 25 |  |
