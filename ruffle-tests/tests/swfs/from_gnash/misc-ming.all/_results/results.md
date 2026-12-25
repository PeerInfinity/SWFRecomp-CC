# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 11:24 UTC

**Git SHA**: `0b350c1826`

**Run Duration**: 7m 4s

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
| 1 | `BeginBitmapFill` | 1 | 2.7s |  |
| 2 | `BitmapDataDraw` | 56 | 6.0s |  |
| 3 | `ButtonEventsTest` | 679 | 6.0s |  |
| 4 | `DefineEditTextTest` | 153 | 9.9s |  |
| 5 | `DefineEditTextVariableNameTest` | 72 | 6.7s |  |
| 6 | `DefineEditTextVariableNameTest2` | 39 | 5.2s |  |
| 7 | `DepthLimitsTest` | 20 | 3.8s |  |
| 8 | `DragDropTest` | 44 | 3.1s |  |
| 9 | `DrawingApiTest` | 93 | 5.8s |  |
| 10 | `EmbeddedFontTest` | 87 | 7.5s |  |
| 11 | `GradientFillTest` | 278 | 2.5s |  |
| 12 | `GradientFillTest__fp9` | 278 | 0.3s |  |
| 13 | `NetStream-SquareTest` | 216 | 13.0s |  |
| 14 | `PlaceObject2Test` | 9 | 1.9s |  |
| 15 | `PrototypeEventListeners` | 32 | 1.7s |  |
| 16 | `ResolveEventsTest` | 15 | 2.0s |  |
| 17 | `RollOverOutTest` | 5 | 2.3s |  |
| 18 | `TextSnapshotTest` | 132 | 7.5s |  |
| 19 | `VarAndCharClashTest` | 13 | 1.4s |  |
| 20 | `Version4Loader` | 11 | 1.4s |  |
| 21 | `Video-EmbedSquareTest` | 2 | 1.7s |  |
| 22 | `action_order/ActionOrderTest3` | 62 | 3.3s |  |
| 23 | `action_order/ActionOrderTest4` | 64 | 3.3s |  |
| 24 | `action_order/ActionOrderTest5` | 51 | 2.7s |  |
| 25 | `action_order/PlaceAndRemove` | 96 | 1.5s |  |
| 26 | `action_order/action_execution_order_extend_test` | 32 | 3.3s |  |
| 27 | `action_order/action_execution_order_test` | 19 | 2.8s |  |
| 28 | `action_order/action_execution_order_test1` | 10 | 2.1s |  |
| 29 | `action_order/action_execution_order_test11` | 32 | 3.1s |  |
| 30 | `action_order/action_execution_order_test2` | 5 | 2.1s |  |
| 31 | `action_order/action_execution_order_test3` | 4 | 1.9s |  |
| 32 | `action_order/action_execution_order_test4` | 26 | 2.7s |  |
| 33 | `action_order/action_execution_order_test5` | 35 | 2.5s |  |
| 34 | `action_order/action_execution_order_test6` | 24 | 2.6s |  |
| 35 | `action_order/action_execution_order_test7` | 7 | 1.6s |  |
| 36 | `action_order/action_execution_order_test8-v5` | 11 | 1.7s |  |
| 37 | `action_order/action_execution_order_test8-v6` | 11 | 0.4s |  |
| 38 | `action_order/action_execution_order_test9` | 4 | 1.1s |  |
| 39 | `attachExtImported` | 2 | 2.5s |  |
| 40 | `attachImported` | 2 | 1.2s |  |
| 41 | `attachMovieLoopingTest` | 41 | 1.4s |  |
| 42 | `attachMovieTest` | 12 | 1.8s |  |
| 43 | `callFunction_test` | 11 | 2.0s |  |
| 44 | `consecutive_goto_frame_test` | 12 | 1.4s |  |
| 45 | `displaylist_depths/displaylist_depths_test` | 111 | 6.8s |  |
| 46 | `displaylist_depths/displaylist_depths_test10` | 10 | 1.2s |  |
| 47 | `displaylist_depths/displaylist_depths_test11` | 15 | 1.8s |  |
| 48 | `displaylist_depths/displaylist_depths_test2` | 31 | 1.9s |  |
| 49 | `displaylist_depths/displaylist_depths_test3` | 32 | 1.6s |  |
| 50 | `displaylist_depths/displaylist_depths_test4` | 26 | 1.6s |  |
| 51 | `displaylist_depths/displaylist_depths_test5` | 25 | 1.7s |  |
| 52 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.1s |  |
| 53 | `displaylist_depths/displaylist_depths_test7` | 14 | 1.1s |  |
| 54 | `displaylist_depths/displaylist_depths_test8` | 15 | 1.6s |  |
| 55 | `displaylist_depths/displaylist_depths_test9` | 23 | 3.2s |  |
| 56 | `duplicate_movie_clip_test` | 33 | 3.9s |  |
| 57 | `duplicate_movie_clip_test2` | 21 | 3.4s |  |
| 58 | `event_handler_scope_test` | 16 | 2.4s |  |
| 59 | `frame_label_test` | 17 | 3.6s |  |
| 60 | `getTimer_test` | 8 | 2.1s |  |
| 61 | `get_frame_number_test` | 31 | 4.6s |  |
| 62 | `gotoFrame2Test` | 9 | 1.9s |  |
| 63 | `goto_frame_test` | 15 | 2.4s |  |
| 64 | `init_action/InitActionTest` | 17 | 2.1s |  |
| 65 | `init_action/InitActionTest2` | 29 | 3.2s |  |
| 66 | `instanceNameTest` | 5 | 1.6s |  |
| 67 | `key_event_test` | 66 | 3.3s |  |
| 68 | `loading/LoadBitmapTest` | 17 | 2.8s |  |
| 69 | `loading/LoadVarsTest` | 36 | 5.8s |  |
| 70 | `loading/loadMovieTest` | 80 | 6.8s |  |
| 71 | `loop/loop_test` | 21 | 2.0s |  |
| 72 | `loop/loop_test10` | 28 | 2.9s |  |
| 73 | `loop/loop_test2` | 15 | 1.8s |  |
| 74 | `loop/loop_test3` | 16 | 1.7s |  |
| 75 | `loop/loop_test4` | 22 | 2.6s |  |
| 76 | `loop/loop_test5` | 24 | 2.8s |  |
| 77 | `loop/loop_test6` | 23 | 2.6s |  |
| 78 | `loop/loop_test7` | 15 | 1.6s |  |
| 79 | `loop/loop_test8` | 38 | 2.8s |  |
| 80 | `loop/loop_test9` | 15 | 1.3s |  |
| 81 | `loop/simple_loop_test` | 0 | 0.8s |  |
| 82 | `masks_test` | 175 | 12.4s |  |
| 83 | `masks_test2` | 10 | 1.8s |  |
| 84 | `matrix_test` | 1086 | 91.6s |  |
| 85 | `morph_test1` | 0 | 1.6s |  |
| 86 | `move_object_test` | 11 | 1.7s |  |
| 87 | `multi_doactions_and_goto_frame_test` | 6 | 1.6s |  |
| 88 | `new_child_in_unload_test` | 11 | 1.7s |  |
| 89 | `opcode_guard_test` | 18 | 1.9s |  |
| 90 | `path_format_test` | 28 | 3.9s |  |
| 91 | `place_and_remove_object_insane_test` | 22 | 2.0s |  |
| 92 | `place_and_remove_object_test` | 13 | 1.6s |  |
| 93 | `place_object_test` | 12 | 1.9s |  |
| 94 | `place_object_test2` | 19 | 2.0s |  |
| 95 | `register_class/RegisterClassTest3` | 12 | 2.1s |  |
| 96 | `register_class/RegisterClassTest4` | 42 | 2.7s |  |
| 97 | `register_class/registerClassTest` | 51 | 4.3s |  |
| 98 | `register_class/registerClassTest2` | 44 | 3.4s |  |
| 99 | `replace_buttons1test` | 18 | 2.2s |  |
| 100 | `replace_shapes1test` | 23 | 2.2s |  |
| 101 | `replace_sprites1test` | 21 | 2.2s |  |
| 102 | `reverse_execute_PlaceObject2_test1` | 8 | 1.3s |  |
| 103 | `reverse_execute_PlaceObject2_test2` | 10 | 1.4s |  |
| 104 | `runtime_vm_stack_test` | 9 | 1.5s |  |
| 105 | `shape_test` | 21 | 2.2s |  |
| 106 | `static_vs_dynamic1` | 17 | 1.5s |  |
| 107 | `static_vs_dynamic2` | 18 | 2.0s |  |
| 108 | `timeline_var_test` | 11 | 1.7s |  |
| 109 | `unload_movieclip_test1` | 6 | 1.4s |  |

## Ruffle-Matched Tests

**7 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 0.6s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 0.6s |  |
| 3 | `ButtonPropertiesTest` | 11 | 20 | 1.5s |  |
| 4 | `DefineTextTest` | 3 | 4 | 2.2s |  |
| 5 | `KeyEventOrder` | 21 | 23 | 2.3s |  |
| 6 | `TextSnapshotTest__fp9` | 12 | 90 | 9.3s |  |
| 7 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 0.5s |  |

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
