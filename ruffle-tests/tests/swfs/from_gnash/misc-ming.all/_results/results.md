# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 22:30 UTC

**Git SHA**: `0d31a7b947`

**Run Duration**: 6m 41s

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
| 1 | `BeginBitmapFill` | 1 | 2.7s |  |
| 2 | `BitmapDataDraw` | 56 | 5.7s |  |
| 3 | `ButtonEventsTest` | 679 | 5.1s |  |
| 4 | `DefineEditTextTest` | 153 | 8.5s |  |
| 5 | `DefineEditTextVariableNameTest` | 72 | 5.8s |  |
| 6 | `DefineEditTextVariableNameTest2` | 39 | 3.5s |  |
| 7 | `DefineTextTest` | 16 | 1.5s |  |
| 8 | `DepthLimitsTest` | 20 | 2.6s |  |
| 9 | `DragDropTest` | 44 | 2.2s |  |
| 10 | `DrawingApiTest` | 93 | 5.8s |  |
| 11 | `EmbeddedFontTest` | 87 | 7.0s |  |
| 12 | `GradientFillTest` | 278 | 2.9s |  |
| 13 | `GradientFillTest__fp9` | 278 | 0.3s |  |
| 14 | `KeyEventOrder` | 26 | 2.6s |  |
| 15 | `NetStream-SquareTest` | 216 | 14.1s |  |
| 16 | `PlaceObject2Test` | 9 | 2.2s |  |
| 17 | `PrototypeEventListeners` | 32 | 2.0s |  |
| 18 | `ResolveEventsTest` | 15 | 2.5s |  |
| 19 | `RollOverOutTest` | 5 | 2.8s |  |
| 20 | `TextSnapshotTest` | 132 | 9.7s |  |
| 21 | `VarAndCharClashTest` | 13 | 1.8s |  |
| 22 | `Version4Loader` | 11 | 1.7s |  |
| 23 | `Video-EmbedSquareTest` | 2 | 2.1s |  |
| 24 | `action_order/ActionOrderTest3` | 62 | 3.9s |  |
| 25 | `action_order/ActionOrderTest4` | 64 | 3.5s |  |
| 26 | `action_order/ActionOrderTest5` | 51 | 3.0s |  |
| 27 | `action_order/PlaceAndRemove` | 96 | 1.7s |  |
| 28 | `action_order/action_execution_order_extend_test` | 32 | 2.5s |  |
| 29 | `action_order/action_execution_order_test` | 19 | 0.4s |  |
| 30 | `action_order/action_execution_order_test1` | 10 | 1.5s |  |
| 31 | `action_order/action_execution_order_test11` | 32 | 2.1s |  |
| 32 | `action_order/action_execution_order_test2` | 5 | 1.4s |  |
| 33 | `action_order/action_execution_order_test3` | 4 | 1.4s |  |
| 34 | `action_order/action_execution_order_test4` | 26 | 3.4s |  |
| 35 | `action_order/action_execution_order_test5` | 35 | 2.9s |  |
| 36 | `action_order/action_execution_order_test6` | 24 | 3.1s |  |
| 37 | `action_order/action_execution_order_test7` | 7 | 1.9s |  |
| 38 | `action_order/action_execution_order_test8-v5` | 11 | 1.7s |  |
| 39 | `action_order/action_execution_order_test8-v6` | 11 | 0.4s |  |
| 40 | `action_order/action_execution_order_test9` | 4 | 1.1s |  |
| 41 | `attachExtImported` | 2 | 3.2s |  |
| 42 | `attachImported` | 2 | 1.6s |  |
| 43 | `attachMovieLoopingTest` | 41 | 1.8s |  |
| 44 | `attachMovieTest` | 12 | 2.4s |  |
| 45 | `callFunction_test` | 11 | 1.9s |  |
| 46 | `consecutive_goto_frame_test` | 12 | 1.4s |  |
| 47 | `displaylist_depths/displaylist_depths_test` | 111 | 6.6s |  |
| 48 | `displaylist_depths/displaylist_depths_test10` | 10 | 1.2s |  |
| 49 | `displaylist_depths/displaylist_depths_test11` | 15 | 1.3s |  |
| 50 | `displaylist_depths/displaylist_depths_test2` | 31 | 1.4s |  |
| 51 | `displaylist_depths/displaylist_depths_test3` | 32 | 1.2s |  |
| 52 | `displaylist_depths/displaylist_depths_test4` | 26 | 1.2s |  |
| 53 | `displaylist_depths/displaylist_depths_test5` | 25 | 1.4s |  |
| 54 | `displaylist_depths/displaylist_depths_test6` | 13 | 1.3s |  |
| 55 | `displaylist_depths/displaylist_depths_test7` | 14 | 0.7s |  |
| 56 | `displaylist_depths/displaylist_depths_test8` | 15 | 1.2s |  |
| 57 | `displaylist_depths/displaylist_depths_test9` | 23 | 3.0s |  |
| 58 | `duplicate_movie_clip_test` | 33 | 3.5s |  |
| 59 | `duplicate_movie_clip_test2` | 21 | 3.2s |  |
| 60 | `event_handler_scope_test` | 16 | 2.3s |  |
| 61 | `frame_label_test` | 17 | 2.4s |  |
| 62 | `getTimer_test` | 8 | 1.4s |  |
| 63 | `get_frame_number_test` | 31 | 3.0s |  |
| 64 | `gotoFrame2Test` | 9 | 1.3s |  |
| 65 | `goto_frame_test` | 15 | 2.3s |  |
| 66 | `init_action/InitActionTest` | 17 | 2.0s |  |
| 67 | `init_action/InitActionTest2` | 29 | 3.7s |  |
| 68 | `instanceNameTest` | 5 | 1.4s |  |
| 69 | `key_event_test` | 66 | 3.8s |  |
| 70 | `loading/LoadBitmapTest` | 17 | 3.4s |  |
| 71 | `loading/LoadVarsTest` | 36 | 6.0s |  |
| 72 | `loading/loadMovieTest` | 80 | 4.6s |  |
| 73 | `loop/loop_test` | 21 | 1.4s |  |
| 74 | `loop/loop_test10` | 28 | 1.9s |  |
| 75 | `loop/loop_test2` | 15 | 1.2s |  |
| 76 | `loop/loop_test3` | 16 | 1.3s |  |
| 77 | `loop/loop_test4` | 22 | 2.0s |  |
| 78 | `loop/loop_test5` | 24 | 2.0s |  |
| 79 | `loop/loop_test6` | 23 | 1.9s |  |
| 80 | `loop/loop_test7` | 15 | 2.2s |  |
| 81 | `loop/loop_test8` | 38 | 4.0s |  |
| 82 | `loop/loop_test9` | 15 | 1.7s |  |
| 83 | `loop/simple_loop_test` | 0 | 1.2s |  |
| 84 | `masks_test` | 175 | 11.3s |  |
| 85 | `masks_test2` | 10 | 1.8s |  |
| 86 | `matrix_test` | 1086 | 84.0s |  |
| 87 | `morph_test1` | 0 | 1.6s |  |
| 88 | `move_object_test` | 11 | 1.4s |  |
| 89 | `multi_doactions_and_goto_frame_test` | 6 | 1.3s |  |
| 90 | `new_child_in_unload_test` | 11 | 1.4s |  |
| 91 | `opcode_guard_test` | 18 | 1.6s |  |
| 92 | `path_format_test` | 28 | 3.9s |  |
| 93 | `place_and_remove_object_insane_test` | 22 | 1.9s |  |
| 94 | `place_and_remove_object_test` | 13 | 1.6s |  |
| 95 | `place_object_test` | 12 | 1.9s |  |
| 96 | `place_object_test2` | 19 | 1.7s |  |
| 97 | `register_class/RegisterClassTest3` | 12 | 1.7s |  |
| 98 | `register_class/RegisterClassTest4` | 42 | 2.2s |  |
| 99 | `register_class/registerClassTest` | 51 | 3.4s |  |
| 100 | `register_class/registerClassTest2` | 44 | 2.5s |  |
| 101 | `replace_buttons1test` | 18 | 1.6s |  |
| 102 | `replace_shapes1test` | 23 | 1.6s |  |
| 103 | `replace_sprites1test` | 21 | 1.7s |  |
| 104 | `reverse_execute_PlaceObject2_test1` | 8 | 1.8s |  |
| 105 | `reverse_execute_PlaceObject2_test2` | 10 | 2.0s |  |
| 106 | `runtime_vm_stack_test` | 9 | 2.1s |  |
| 107 | `shape_test` | 21 | 3.2s |  |
| 108 | `static_vs_dynamic1` | 17 | 1.9s |  |
| 109 | `static_vs_dynamic2` | 18 | 2.5s |  |
| 110 | `timeline_var_test` | 11 | 2.1s |  |
| 111 | `unload_movieclip_test1` | 6 | 1.8s |  |

## Ruffle-Matched Tests

**5 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 0.5s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 0.5s |  |
| 3 | `ButtonPropertiesTest` | 11 | 20 | 1.4s |  |
| 4 | `TextSnapshotTest__fp9` | 12 | 90 | 12.4s |  |
| 5 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 0.4s |  |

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
