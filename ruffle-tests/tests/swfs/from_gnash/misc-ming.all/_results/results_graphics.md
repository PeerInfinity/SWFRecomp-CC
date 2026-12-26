# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-26 00:41 UTC

**Git SHA**: `a9af2899bb`

**Run Duration**: 10m 40s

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
| 1 | `BeginBitmapFill` | 1 | 4.5s |  |
| 2 | `BitmapDataDraw` | 56 | 6.4s |  |
| 3 | `ButtonEventsTest` | 679 | 6.8s |  |
| 4 | `DefineEditTextTest` | 153 | 10.8s |  |
| 5 | `DefineEditTextVariableNameTest` | 72 | 7.9s |  |
| 6 | `DefineEditTextVariableNameTest2` | 39 | 5.3s |  |
| 7 | `DefineTextTest` | 16 | 3.1s |  |
| 8 | `DepthLimitsTest` | 20 | 4.2s |  |
| 9 | `DragDropTest` | 44 | 3.9s |  |
| 10 | `DrawingApiTest` | 93 | 7.9s |  |
| 11 | `EmbeddedFontTest` | 87 | 9.0s |  |
| 12 | `GradientFillTest` | 278 | 5.2s |  |
| 13 | `GradientFillTest__fp9` | 278 | 3.5s |  |
| 14 | `KeyEventOrder` | 26 | 3.1s |  |
| 15 | `NetStream-SquareTest` | 216 | 10.8s |  |
| 16 | `PlaceObject2Test` | 9 | 3.0s |  |
| 17 | `PrototypeEventListeners` | 32 | 2.8s |  |
| 18 | `ResolveEventsTest` | 15 | 4.7s |  |
| 19 | `RollOverOutTest` | 5 | 5.0s |  |
| 20 | `TextSnapshotTest` | 132 | 12.9s |  |
| 21 | `VarAndCharClashTest` | 13 | 3.0s |  |
| 22 | `Version4Loader` | 11 | 3.0s |  |
| 23 | `Video-EmbedSquareTest` | 2 | 3.3s |  |
| 24 | `action_order/ActionOrderTest3` | 62 | 4.7s |  |
| 25 | `action_order/ActionOrderTest4` | 64 | 4.4s |  |
| 26 | `action_order/ActionOrderTest5` | 51 | 4.1s |  |
| 27 | `action_order/PlaceAndRemove` | 96 | 3.3s |  |
| 28 | `action_order/action_execution_order_extend_test` | 32 | 3.6s |  |
| 29 | `action_order/action_execution_order_test` | 19 | 3.2s |  |
| 30 | `action_order/action_execution_order_test1` | 10 | 4.3s |  |
| 31 | `action_order/action_execution_order_test11` | 32 | 5.4s |  |
| 32 | `action_order/action_execution_order_test2` | 5 | 4.3s |  |
| 33 | `action_order/action_execution_order_test3` | 4 | 4.1s |  |
| 34 | `action_order/action_execution_order_test4` | 26 | 3.9s |  |
| 35 | `action_order/action_execution_order_test5` | 35 | 3.5s |  |
| 36 | `action_order/action_execution_order_test6` | 24 | 3.8s |  |
| 37 | `action_order/action_execution_order_test7` | 7 | 2.9s |  |
| 38 | `action_order/action_execution_order_test8-v5` | 11 | 4.3s |  |
| 39 | `action_order/action_execution_order_test8-v6` | 11 | 2.7s |  |
| 40 | `action_order/action_execution_order_test9` | 4 | 3.5s |  |
| 41 | `attachExtImported` | 2 | 4.8s |  |
| 42 | `attachImported` | 2 | 3.4s |  |
| 43 | `attachMovieLoopingTest` | 41 | 3.7s |  |
| 44 | `attachMovieTest` | 12 | 4.4s |  |
| 45 | `callFunction_test` | 11 | 5.2s |  |
| 46 | `consecutive_goto_frame_test` | 12 | 4.3s |  |
| 47 | `displaylist_depths/displaylist_depths_test` | 111 | 13.0s |  |
| 48 | `displaylist_depths/displaylist_depths_test10` | 10 | 4.1s |  |
| 49 | `displaylist_depths/displaylist_depths_test11` | 15 | 4.2s |  |
| 50 | `displaylist_depths/displaylist_depths_test2` | 31 | 4.5s |  |
| 51 | `displaylist_depths/displaylist_depths_test3` | 32 | 4.1s |  |
| 52 | `displaylist_depths/displaylist_depths_test4` | 26 | 4.1s |  |
| 53 | `displaylist_depths/displaylist_depths_test5` | 25 | 3.2s |  |
| 54 | `displaylist_depths/displaylist_depths_test6` | 13 | 3.0s |  |
| 55 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.3s |  |
| 56 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.9s |  |
| 57 | `displaylist_depths/displaylist_depths_test9` | 23 | 5.0s |  |
| 58 | `duplicate_movie_clip_test` | 33 | 5.4s |  |
| 59 | `duplicate_movie_clip_test2` | 21 | 5.2s |  |
| 60 | `event_handler_scope_test` | 16 | 4.2s |  |
| 61 | `frame_label_test` | 17 | 4.0s |  |
| 62 | `getTimer_test` | 8 | 3.0s |  |
| 63 | `get_frame_number_test` | 31 | 4.8s |  |
| 64 | `gotoFrame2Test` | 9 | 3.0s |  |
| 65 | `goto_frame_test` | 15 | 3.5s |  |
| 66 | `init_action/InitActionTest` | 17 | 3.3s |  |
| 67 | `init_action/InitActionTest2` | 29 | 4.1s |  |
| 68 | `instanceNameTest` | 5 | 2.8s |  |
| 69 | `key_event_test` | 66 | 5.8s |  |
| 70 | `loading/LoadBitmapTest` | 17 | 4.8s |  |
| 71 | `loading/LoadVarsTest` | 36 | 8.0s |  |
| 72 | `loading/loadMovieTest` | 80 | 6.3s |  |
| 73 | `loop/loop_test` | 21 | 3.1s |  |
| 74 | `loop/loop_test10` | 28 | 3.8s |  |
| 75 | `loop/loop_test2` | 15 | 3.0s |  |
| 76 | `loop/loop_test3` | 16 | 2.8s |  |
| 77 | `loop/loop_test4` | 22 | 3.8s |  |
| 78 | `loop/loop_test5` | 24 | 3.8s |  |
| 79 | `loop/loop_test6` | 23 | 3.6s |  |
| 80 | `loop/loop_test7` | 15 | 4.8s |  |
| 81 | `loop/loop_test8` | 38 | 6.7s |  |
| 82 | `loop/loop_test9` | 15 | 4.2s |  |
| 83 | `loop/simple_loop_test` | 0 | 5.0s |  |
| 84 | `masks_test` | 175 | 13.5s |  |
| 85 | `masks_test2` | 10 | 3.7s |  |
| 86 | `matrix_test` | 1086 | 85.7s |  |
| 87 | `morph_test1` | 0 | 4.5s |  |
| 88 | `move_object_test` | 11 | 4.5s |  |
| 89 | `multi_doactions_and_goto_frame_test` | 6 | 4.4s |  |
| 90 | `new_child_in_unload_test` | 11 | 4.5s |  |
| 91 | `opcode_guard_test` | 18 | 4.9s |  |
| 92 | `path_format_test` | 28 | 7.7s |  |
| 93 | `place_and_remove_object_insane_test` | 22 | 5.0s |  |
| 94 | `place_and_remove_object_test` | 13 | 4.5s |  |
| 95 | `place_object_test` | 12 | 4.5s |  |
| 96 | `place_object_test2` | 19 | 5.1s |  |
| 97 | `register_class/RegisterClassTest3` | 12 | 5.1s |  |
| 98 | `register_class/RegisterClassTest4` | 42 | 6.0s |  |
| 99 | `register_class/registerClassTest` | 51 | 8.0s |  |
| 100 | `register_class/registerClassTest2` | 44 | 4.1s |  |
| 101 | `replace_buttons1test` | 18 | 3.1s |  |
| 102 | `replace_shapes1test` | 23 | 3.2s |  |
| 103 | `replace_sprites1test` | 21 | 3.2s |  |
| 104 | `reverse_execute_PlaceObject2_test1` | 8 | 3.4s |  |
| 105 | `reverse_execute_PlaceObject2_test2` | 10 | 3.7s |  |
| 106 | `runtime_vm_stack_test` | 9 | 3.8s |  |
| 107 | `shape_test` | 21 | 4.8s |  |
| 108 | `static_vs_dynamic1` | 17 | 4.2s |  |
| 109 | `static_vs_dynamic2` | 18 | 4.7s |  |
| 110 | `timeline_var_test` | 11 | 4.4s |  |
| 111 | `unload_movieclip_test1` | 6 | 4.0s |  |

## Ruffle-Matched Tests

**5 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 2.2s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 2.1s |  |
| 3 | `ButtonPropertiesTest` | 11 | 20 | 2.9s |  |
| 4 | `TextSnapshotTest__fp9` | 12 | 90 | 10.7s |  |
| 5 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 1.8s |  |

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
