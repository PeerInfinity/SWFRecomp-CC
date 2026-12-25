# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 16:45 UTC

**Git SHA**: `fb87127078`

**Run Duration**: 9m 33s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 120 |
| Passing | **109** (90.8%) |
| Ruffle-matched | 7 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **116** (96.7%) |
| Failing | 4 |
| Total expected lines | 5953 |
| Matching lines | 5857 (98.4%) |
| Mismatched lines | 96 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 4 | 100.0% |

## Passing Tests

**109 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 4.4s |  |
| 2 | `BitmapDataDraw` | 56 | 6.1s |  |
| 3 | `ButtonEventsTest` | 679 | 9.8s |  |
| 4 | `DefineEditTextTest` | 153 | 14.9s |  |
| 5 | `DefineEditTextVariableNameTest` | 72 | 10.6s |  |
| 6 | `DefineEditTextVariableNameTest2` | 39 | 7.0s |  |
| 7 | `DepthLimitsTest` | 20 | 5.6s |  |
| 8 | `DragDropTest` | 44 | 4.8s |  |
| 9 | `DrawingApiTest` | 93 | 7.4s |  |
| 10 | `EmbeddedFontTest` | 87 | 8.3s |  |
| 11 | `GradientFillTest` | 278 | 4.8s |  |
| 12 | `GradientFillTest__fp9` | 278 | 3.0s |  |
| 13 | `NetStream-SquareTest` | 216 | 10.4s |  |
| 14 | `PlaceObject2Test` | 9 | 2.7s |  |
| 15 | `PrototypeEventListeners` | 32 | 2.5s |  |
| 16 | `ResolveEventsTest` | 15 | 4.5s |  |
| 17 | `RollOverOutTest` | 5 | 4.9s |  |
| 18 | `TextSnapshotTest` | 132 | 12.4s |  |
| 19 | `VarAndCharClashTest` | 13 | 3.2s |  |
| 20 | `Version4Loader` | 11 | 3.2s |  |
| 21 | `Video-EmbedSquareTest` | 2 | 3.5s |  |
| 22 | `action_order/ActionOrderTest3` | 62 | 6.1s |  |
| 23 | `action_order/ActionOrderTest4` | 64 | 5.8s |  |
| 24 | `action_order/ActionOrderTest5` | 51 | 5.3s |  |
| 25 | `action_order/PlaceAndRemove` | 96 | 4.3s |  |
| 26 | `action_order/action_execution_order_extend_test` | 32 | 3.6s |  |
| 27 | `action_order/action_execution_order_test` | 19 | 3.2s |  |
| 28 | `action_order/action_execution_order_test1` | 10 | 4.2s |  |
| 29 | `action_order/action_execution_order_test11` | 32 | 5.3s |  |
| 30 | `action_order/action_execution_order_test2` | 5 | 4.1s |  |
| 31 | `action_order/action_execution_order_test3` | 4 | 4.0s |  |
| 32 | `action_order/action_execution_order_test4` | 26 | 3.6s |  |
| 33 | `action_order/action_execution_order_test5` | 35 | 3.2s |  |
| 34 | `action_order/action_execution_order_test6` | 24 | 3.5s |  |
| 35 | `action_order/action_execution_order_test7` | 7 | 2.6s |  |
| 36 | `action_order/action_execution_order_test8-v5` | 11 | 3.2s |  |
| 37 | `action_order/action_execution_order_test8-v6` | 11 | 1.9s |  |
| 38 | `action_order/action_execution_order_test9` | 4 | 2.5s |  |
| 39 | `attachExtImported` | 2 | 5.8s |  |
| 40 | `attachImported` | 2 | 3.8s |  |
| 41 | `attachMovieLoopingTest` | 41 | 4.2s |  |
| 42 | `attachMovieTest` | 12 | 4.9s |  |
| 43 | `callFunction_test` | 11 | 3.3s |  |
| 44 | `consecutive_goto_frame_test` | 12 | 2.7s |  |
| 45 | `displaylist_depths/displaylist_depths_test` | 111 | 7.9s |  |
| 46 | `displaylist_depths/displaylist_depths_test10` | 10 | 2.6s |  |
| 47 | `displaylist_depths/displaylist_depths_test11` | 15 | 3.8s |  |
| 48 | `displaylist_depths/displaylist_depths_test2` | 31 | 4.0s |  |
| 49 | `displaylist_depths/displaylist_depths_test3` | 32 | 3.6s |  |
| 50 | `displaylist_depths/displaylist_depths_test4` | 26 | 3.6s |  |
| 51 | `displaylist_depths/displaylist_depths_test5` | 25 | 3.3s |  |
| 52 | `displaylist_depths/displaylist_depths_test6` | 13 | 3.2s |  |
| 53 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.5s |  |
| 54 | `displaylist_depths/displaylist_depths_test8` | 15 | 3.1s |  |
| 55 | `displaylist_depths/displaylist_depths_test9` | 23 | 3.8s |  |
| 56 | `duplicate_movie_clip_test` | 33 | 4.1s |  |
| 57 | `duplicate_movie_clip_test2` | 21 | 4.0s |  |
| 58 | `event_handler_scope_test` | 16 | 3.1s |  |
| 59 | `frame_label_test` | 17 | 3.7s |  |
| 60 | `getTimer_test` | 8 | 2.7s |  |
| 61 | `get_frame_number_test` | 31 | 4.4s |  |
| 62 | `gotoFrame2Test` | 9 | 2.6s |  |
| 63 | `goto_frame_test` | 15 | 3.4s |  |
| 64 | `init_action/InitActionTest` | 17 | 3.0s |  |
| 65 | `init_action/InitActionTest2` | 29 | 4.0s |  |
| 66 | `instanceNameTest` | 5 | 2.5s |  |
| 67 | `key_event_test` | 66 | 4.5s |  |
| 68 | `loading/LoadBitmapTest` | 17 | 3.6s |  |
| 69 | `loading/LoadVarsTest` | 36 | 5.2s |  |
| 70 | `loading/loadMovieTest` | 80 | 6.1s |  |
| 71 | `loop/loop_test` | 21 | 2.8s |  |
| 72 | `loop/loop_test10` | 28 | 3.4s |  |
| 73 | `loop/loop_test2` | 15 | 2.7s |  |
| 74 | `loop/loop_test3` | 16 | 2.5s |  |
| 75 | `loop/loop_test4` | 22 | 3.4s |  |
| 76 | `loop/loop_test5` | 24 | 3.6s |  |
| 77 | `loop/loop_test6` | 23 | 3.4s |  |
| 78 | `loop/loop_test7` | 15 | 3.2s |  |
| 79 | `loop/loop_test8` | 38 | 4.4s |  |
| 80 | `loop/loop_test9` | 15 | 2.7s |  |
| 81 | `loop/simple_loop_test` | 0 | 3.4s |  |
| 82 | `masks_test` | 175 | 10.3s |  |
| 83 | `masks_test2` | 10 | 2.9s |  |
| 84 | `matrix_test` | 1086 | 66.6s |  |
| 85 | `morph_test1` | 0 | 3.7s |  |
| 86 | `move_object_test` | 11 | 2.8s |  |
| 87 | `multi_doactions_and_goto_frame_test` | 6 | 2.7s |  |
| 88 | `new_child_in_unload_test` | 11 | 2.8s |  |
| 89 | `opcode_guard_test` | 18 | 3.0s |  |
| 90 | `path_format_test` | 28 | 4.8s |  |
| 91 | `place_and_remove_object_insane_test` | 22 | 3.2s |  |
| 92 | `place_and_remove_object_test` | 13 | 2.8s |  |
| 93 | `place_object_test` | 12 | 3.0s |  |
| 94 | `place_object_test2` | 19 | 3.7s |  |
| 95 | `register_class/RegisterClassTest3` | 12 | 3.8s |  |
| 96 | `register_class/RegisterClassTest4` | 42 | 4.5s |  |
| 97 | `register_class/registerClassTest` | 51 | 6.1s |  |
| 98 | `register_class/registerClassTest2` | 44 | 3.9s |  |
| 99 | `replace_buttons1test` | 18 | 3.0s |  |
| 100 | `replace_shapes1test` | 23 | 3.0s |  |
| 101 | `replace_sprites1test` | 21 | 3.0s |  |
| 102 | `reverse_execute_PlaceObject2_test1` | 8 | 4.1s |  |
| 103 | `reverse_execute_PlaceObject2_test2` | 10 | 4.3s |  |
| 104 | `runtime_vm_stack_test` | 9 | 4.4s |  |
| 105 | `shape_test` | 21 | 6.2s |  |
| 106 | `static_vs_dynamic1` | 17 | 2.6s |  |
| 107 | `static_vs_dynamic2` | 18 | 3.0s |  |
| 108 | `timeline_var_test` | 11 | 2.8s |  |
| 109 | `unload_movieclip_test1` | 6 | 2.4s |  |

## Ruffle-Matched Tests

**7 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 1.8s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 1.8s |  |
| 3 | `ButtonPropertiesTest` | 11 | 20 | 3.9s |  |
| 4 | `DefineTextTest` | 3 | 4 | 4.0s |  |
| 5 | `KeyEventOrder` | 21 | 23 | 3.0s |  |
| 6 | `TextSnapshotTest__fp9` | 12 | 90 | 12.5s |  |
| 7 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 1.8s |  |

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
