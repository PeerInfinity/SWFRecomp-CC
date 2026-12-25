# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 23:33 UTC

**Git SHA**: `e9ecbed1fb`

**Run Duration**: 7m 5s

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
| 1 | `BeginBitmapFill` | 1 | 2.0s |  |
| 2 | `BitmapDataDraw` | 56 | 4.1s |  |
| 3 | `ButtonEventsTest` | 679 | 7.8s |  |
| 4 | `DefineEditTextTest` | 153 | 13.3s |  |
| 5 | `DefineEditTextVariableNameTest` | 72 | 9.1s |  |
| 6 | `DefineEditTextVariableNameTest2` | 39 | 5.6s |  |
| 7 | `DefineTextTest` | 16 | 2.2s |  |
| 8 | `DepthLimitsTest` | 20 | 4.0s |  |
| 9 | `DragDropTest` | 44 | 3.2s |  |
| 10 | `DrawingApiTest` | 93 | 4.6s |  |
| 11 | `EmbeddedFontTest` | 87 | 5.3s |  |
| 12 | `GradientFillTest` | 278 | 2.2s |  |
| 13 | `GradientFillTest__fp9` | 278 | 0.3s |  |
| 14 | `KeyEventOrder` | 26 | 1.6s |  |
| 15 | `NetStream-SquareTest` | 216 | 8.7s |  |
| 16 | `PlaceObject2Test` | 9 | 1.4s |  |
| 17 | `PrototypeEventListeners` | 32 | 1.3s |  |
| 18 | `ResolveEventsTest` | 15 | 2.1s |  |
| 19 | `RollOverOutTest` | 5 | 2.4s |  |
| 20 | `TextSnapshotTest` | 132 | 8.0s |  |
| 21 | `VarAndCharClashTest` | 13 | 1.5s |  |
| 22 | `Version4Loader` | 11 | 1.4s |  |
| 23 | `Video-EmbedSquareTest` | 2 | 1.8s |  |
| 24 | `action_order/ActionOrderTest3` | 62 | 2.9s |  |
| 25 | `action_order/ActionOrderTest4` | 64 | 2.7s |  |
| 26 | `action_order/ActionOrderTest5` | 51 | 2.4s |  |
| 27 | `action_order/PlaceAndRemove` | 96 | 1.3s |  |
| 28 | `action_order/action_execution_order_extend_test` | 32 | 3.4s |  |
| 29 | `action_order/action_execution_order_test` | 19 | 2.8s |  |
| 30 | `action_order/action_execution_order_test1` | 10 | 1.5s |  |
| 31 | `action_order/action_execution_order_test11` | 32 | 2.3s |  |
| 32 | `action_order/action_execution_order_test2` | 5 | 1.4s |  |
| 33 | `action_order/action_execution_order_test3` | 4 | 1.3s |  |
| 34 | `action_order/action_execution_order_test4` | 26 | 2.8s |  |
| 35 | `action_order/action_execution_order_test5` | 35 | 2.4s |  |
| 36 | `action_order/action_execution_order_test6` | 24 | 2.7s |  |
| 37 | `action_order/action_execution_order_test7` | 7 | 1.6s |  |
| 38 | `action_order/action_execution_order_test8-v5` | 11 | 1.5s |  |
| 39 | `action_order/action_execution_order_test8-v6` | 11 | 0.4s |  |
| 40 | `action_order/action_execution_order_test9` | 4 | 1.0s |  |
| 41 | `attachExtImported` | 2 | 2.2s |  |
| 42 | `attachImported` | 2 | 1.1s |  |
| 43 | `attachMovieLoopingTest` | 41 | 1.3s |  |
| 44 | `attachMovieTest` | 12 | 1.7s |  |
| 45 | `callFunction_test` | 11 | 2.7s |  |
| 46 | `consecutive_goto_frame_test` | 12 | 1.9s |  |
| 47 | `displaylist_depths/displaylist_depths_test` | 111 | 9.3s |  |
| 48 | `displaylist_depths/displaylist_depths_test10` | 10 | 1.6s |  |
| 49 | `displaylist_depths/displaylist_depths_test11` | 15 | 1.9s |  |
| 50 | `displaylist_depths/displaylist_depths_test2` | 31 | 2.1s |  |
| 51 | `displaylist_depths/displaylist_depths_test3` | 32 | 1.8s |  |
| 52 | `displaylist_depths/displaylist_depths_test4` | 26 | 1.8s |  |
| 53 | `displaylist_depths/displaylist_depths_test5` | 25 | 2.1s |  |
| 54 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.0s |  |
| 55 | `displaylist_depths/displaylist_depths_test7` | 14 | 1.0s |  |
| 56 | `displaylist_depths/displaylist_depths_test8` | 15 | 1.9s |  |
| 57 | `displaylist_depths/displaylist_depths_test9` | 23 | 2.8s |  |
| 58 | `duplicate_movie_clip_test` | 33 | 3.0s |  |
| 59 | `duplicate_movie_clip_test2` | 21 | 2.8s |  |
| 60 | `event_handler_scope_test` | 16 | 2.5s |  |
| 61 | `frame_label_test` | 17 | 2.3s |  |
| 62 | `getTimer_test` | 8 | 1.3s |  |
| 63 | `get_frame_number_test` | 31 | 3.0s |  |
| 64 | `gotoFrame2Test` | 9 | 1.2s |  |
| 65 | `goto_frame_test` | 15 | 2.4s |  |
| 66 | `init_action/InitActionTest` | 17 | 2.2s |  |
| 67 | `init_action/InitActionTest2` | 29 | 3.1s |  |
| 68 | `instanceNameTest` | 5 | 1.5s |  |
| 69 | `key_event_test` | 66 | 2.5s |  |
| 70 | `loading/LoadBitmapTest` | 17 | 2.2s |  |
| 71 | `loading/LoadVarsTest` | 36 | 3.7s |  |
| 72 | `loading/loadMovieTest` | 80 | 7.0s |  |
| 73 | `loop/loop_test` | 21 | 2.1s |  |
| 74 | `loop/loop_test10` | 28 | 3.0s |  |
| 75 | `loop/loop_test2` | 15 | 1.9s |  |
| 76 | `loop/loop_test3` | 16 | 1.4s |  |
| 77 | `loop/loop_test4` | 22 | 2.2s |  |
| 78 | `loop/loop_test5` | 24 | 2.3s |  |
| 79 | `loop/loop_test6` | 23 | 2.2s |  |
| 80 | `loop/loop_test7` | 15 | 1.7s |  |
| 81 | `loop/loop_test8` | 38 | 2.9s |  |
| 82 | `loop/loop_test9` | 15 | 1.3s |  |
| 83 | `loop/simple_loop_test` | 0 | 0.8s |  |
| 84 | `masks_test` | 175 | 13.4s |  |
| 85 | `masks_test2` | 10 | 2.1s |  |
| 86 | `matrix_test` | 1086 | 99.2s |  |
| 87 | `morph_test1` | 0 | 2.0s |  |
| 88 | `move_object_test` | 11 | 1.4s |  |
| 89 | `multi_doactions_and_goto_frame_test` | 6 | 1.3s |  |
| 90 | `new_child_in_unload_test` | 11 | 1.4s |  |
| 91 | `opcode_guard_test` | 18 | 1.6s |  |
| 92 | `path_format_test` | 28 | 4.5s |  |
| 93 | `place_and_remove_object_insane_test` | 22 | 2.1s |  |
| 94 | `place_and_remove_object_test` | 13 | 1.9s |  |
| 95 | `place_object_test` | 12 | 2.3s |  |
| 96 | `place_object_test2` | 19 | 2.1s |  |
| 97 | `register_class/RegisterClassTest3` | 12 | 2.3s |  |
| 98 | `register_class/RegisterClassTest4` | 42 | 2.9s |  |
| 99 | `register_class/registerClassTest` | 51 | 4.6s |  |
| 100 | `register_class/registerClassTest2` | 44 | 4.0s |  |
| 101 | `replace_buttons1test` | 18 | 2.4s |  |
| 102 | `replace_shapes1test` | 23 | 2.5s |  |
| 103 | `replace_sprites1test` | 21 | 2.5s |  |
| 104 | `reverse_execute_PlaceObject2_test1` | 8 | 1.3s |  |
| 105 | `reverse_execute_PlaceObject2_test2` | 10 | 1.5s |  |
| 106 | `runtime_vm_stack_test` | 9 | 1.6s |  |
| 107 | `shape_test` | 21 | 2.3s |  |
| 108 | `static_vs_dynamic1` | 17 | 1.9s |  |
| 109 | `static_vs_dynamic2` | 18 | 2.5s |  |
| 110 | `timeline_var_test` | 11 | 2.2s |  |
| 111 | `unload_movieclip_test1` | 6 | 1.8s |  |

## Ruffle-Matched Tests

**5 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 0.4s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 0.4s |  |
| 3 | `ButtonPropertiesTest` | 11 | 20 | 2.0s |  |
| 4 | `TextSnapshotTest__fp9` | 12 | 90 | 10.7s |  |
| 5 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 0.5s |  |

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
