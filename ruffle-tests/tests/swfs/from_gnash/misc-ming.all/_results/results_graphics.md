# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 10:36 UTC

**Git SHA**: `d1d5ee7ae2`

**Run Duration**: 41m 41s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 120 |
| Passing | **102** (85.0%) |
| Ruffle-matched | 13 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **115** (95.8%) |
| Failing | 5 |
| Total expected lines | 5952 |
| Matching lines | 5421 (91.1%) |
| Mismatched lines | 531 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 5 | 100.0% |

## Passing Tests

**102 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 28.3s |  |
| 2 | `BitmapDataDraw` | 56 | 31.9s |  |
| 3 | `DefineEditTextTest` | 153 | 40.3s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 36.0s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 25.1s |  |
| 6 | `DepthLimitsTest` | 20 | 23.3s |  |
| 7 | `DrawingApiTest` | 93 | 7.2s |  |
| 8 | `EmbeddedFontTest` | 87 | 28.9s |  |
| 9 | `PlaceObject2Test` | 9 | 21.6s |  |
| 10 | `PrototypeEventListeners__fp10` | 25 | 21.6s |  |
| 11 | `ResolveEventsTest` | 15 | 22.0s |  |
| 12 | `RollOverOutTest` | 5 | 22.3s |  |
| 13 | `TextSnapshotTest` | 132 | 27.6s |  |
| 14 | `VarAndCharClashTest` | 13 | 2.6s |  |
| 15 | `Version4Loader` | 11 | 2.6s |  |
| 16 | `Video-EmbedSquareTest` | 2 | 20.0s |  |
| 17 | `action_order/ActionOrderTest3` | 62 | 24.2s |  |
| 18 | `action_order/ActionOrderTest4` | 64 | 3.9s |  |
| 19 | `action_order/ActionOrderTest5` | 51 | 3.6s |  |
| 20 | `action_order/PlaceAndRemove` | 96 | 2.9s |  |
| 21 | `action_order/action_execution_order_extend_test` | 32 | 32.1s |  |
| 22 | `action_order/action_execution_order_test` | 19 | 31.6s |  |
| 23 | `action_order/action_execution_order_test1` | 10 | 24.0s |  |
| 24 | `action_order/action_execution_order_test11` | 32 | 24.8s |  |
| 25 | `action_order/action_execution_order_test2` | 5 | 23.4s |  |
| 26 | `action_order/action_execution_order_test3` | 4 | 23.3s |  |
| 27 | `action_order/action_execution_order_test4` | 26 | 25.2s |  |
| 28 | `action_order/action_execution_order_test5` | 35 | 4.1s |  |
| 29 | `action_order/action_execution_order_test6` | 24 | 26.3s |  |
| 30 | `action_order/action_execution_order_test7` | 7 | 3.3s |  |
| 31 | `action_order/action_execution_order_test8-v5` | 11 | 23.0s |  |
| 32 | `action_order/action_execution_order_test8-v6` | 11 | 1.3s |  |
| 33 | `action_order/action_execution_order_test9` | 4 | 2.5s |  |
| 34 | `attachExtImported` | 2 | 23.1s |  |
| 35 | `attachImported` | 2 | 2.5s |  |
| 36 | `attachMovieLoopingTest` | 41 | 22.2s |  |
| 37 | `attachMovieTest` | 12 | 22.4s |  |
| 38 | `callFunction_test` | 11 | 23.1s |  |
| 39 | `consecutive_goto_frame_test` | 12 | 22.2s |  |
| 40 | `displaylist_depths/displaylist_depths_test` | 111 | 27.2s |  |
| 41 | `displaylist_depths/displaylist_depths_test10` | 10 | 21.8s |  |
| 42 | `displaylist_depths/displaylist_depths_test11` | 15 | 30.0s |  |
| 43 | `displaylist_depths/displaylist_depths_test2` | 31 | 29.1s |  |
| 44 | `displaylist_depths/displaylist_depths_test3` | 32 | 3.8s |  |
| 45 | `displaylist_depths/displaylist_depths_test4` | 26 | 3.8s |  |
| 46 | `displaylist_depths/displaylist_depths_test5` | 25 | 22.1s |  |
| 47 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.6s |  |
| 48 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.0s |  |
| 49 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.5s |  |
| 50 | `displaylist_depths/displaylist_depths_test9` | 23 | 25.6s |  |
| 51 | `duplicate_movie_clip_test` | 33 | 25.4s |  |
| 52 | `duplicate_movie_clip_test2` | 21 | 24.8s |  |
| 53 | `event_handler_scope_test` | 16 | 3.8s |  |
| 54 | `frame_label_test` | 17 | 22.9s |  |
| 55 | `getTimer_test` | 8 | 21.9s |  |
| 56 | `get_frame_number_test` | 31 | 23.6s |  |
| 57 | `gotoFrame2Test` | 9 | 21.9s |  |
| 58 | `goto_frame_test` | 15 | 24.2s |  |
| 59 | `init_action/InitActionTest` | 17 | 24.3s |  |
| 60 | `init_action/InitActionTest2` | 29 | 25.0s |  |
| 61 | `instanceNameTest` | 5 | 3.3s |  |
| 62 | `loading/LoadBitmapTest` | 17 | 24.2s |  |
| 63 | `loading/LoadVarsTest` | 36 | 26.4s |  |
| 64 | `loop/loop_test` | 21 | 22.6s |  |
| 65 | `loop/loop_test10` | 28 | 23.4s |  |
| 66 | `loop/loop_test2` | 15 | 22.8s |  |
| 67 | `loop/loop_test3` | 16 | 29.5s |  |
| 68 | `loop/loop_test4` | 22 | 30.6s |  |
| 69 | `loop/loop_test5` | 24 | 5.1s |  |
| 70 | `loop/loop_test6` | 23 | 30.6s |  |
| 71 | `loop/loop_test7` | 15 | 25.6s |  |
| 72 | `loop/loop_test8` | 38 | 26.7s |  |
| 73 | `loop/loop_test9` | 15 | 24.8s |  |
| 74 | `loop/simple_loop_test` | 0 | 25.8s |  |
| 75 | `masks_test` | 175 | 41.2s |  |
| 76 | `masks_test2` | 10 | 30.1s |  |
| 77 | `matrix_test` | 1086 | 129.2s |  |
| 78 | `morph_test1` | 0 | 31.3s |  |
| 79 | `move_object_test` | 11 | 22.7s |  |
| 80 | `multi_doactions_and_goto_frame_test` | 6 | 22.6s |  |
| 81 | `new_child_in_unload_test` | 11 | 22.1s |  |
| 82 | `opcode_guard_test` | 18 | 22.3s |  |
| 83 | `path_format_test` | 27 | 26.3s |  |
| 84 | `place_and_remove_object_insane_test` | 22 | 23.6s |  |
| 85 | `place_and_remove_object_test` | 13 | 3.2s |  |
| 86 | `place_object_test` | 12 | 24.5s |  |
| 87 | `place_object_test2` | 19 | 28.7s |  |
| 88 | `register_class/RegisterClassTest3` | 12 | 28.9s |  |
| 89 | `register_class/RegisterClassTest4` | 42 | 29.6s |  |
| 90 | `register_class/registerClassTest` | 51 | 31.5s |  |
| 91 | `register_class/registerClassTest2` | 44 | 25.5s |  |
| 92 | `replace_buttons1test` | 18 | 24.5s |  |
| 93 | `replace_shapes1test` | 23 | 3.5s |  |
| 94 | `replace_sprites1test` | 21 | 3.6s |  |
| 95 | `reverse_execute_PlaceObject2_test1` | 8 | 24.4s |  |
| 96 | `reverse_execute_PlaceObject2_test2` | 10 | 24.7s |  |
| 97 | `runtime_vm_stack_test` | 9 | 24.2s |  |
| 98 | `shape_test` | 21 | 26.9s |  |
| 99 | `static_vs_dynamic1` | 17 | 20.4s |  |
| 100 | `static_vs_dynamic2` | 18 | 21.0s |  |
| 101 | `timeline_var_test` | 11 | 20.6s |  |
| 102 | `unload_movieclip_test1` | 6 | 2.7s |  |

## Ruffle-Matched Tests

**13 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 3.8s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 4.0s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 35.1s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 28.9s |  |
| 5 | `DefineTextTest` | 4 | 4 | 22.2s |  |
| 6 | `DragDropTest` | 4 | 4 | 3.5s |  |
| 7 | `KeyEventOrder` | 20 | 23 | 22.3s |  |
| 8 | `NetStream-SquareTest` | 79 | 91 | 30.3s |  |
| 9 | `PrototypeEventListeners` | 23 | 23 | 20.9s |  |
| 10 | `TextSnapshotTest__fp9` | 12 | 90 | 27.3s |  |
| 11 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 3.4s |  |
| 12 | `key_event_test` | 5 | 6 | 25.7s |  |
| 13 | `loading/loadMovieTest` | 9 | 9 | 26.0s |  |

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

**5 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `action_order/PlaceAndRemove__fp9` | 94.8% | 91/96 | 96 | 91 |  |
| 2 | `loading/LoadBitmapTest__fp9` | 94.1% | 16/17 | 17 | 17 |  |
| 3 | `GradientFillTest` | 44.2% | 123/278 | 278 | 278 |  |
| 4 | `GradientFillTest__fp9` | 44.2% | 123/278 | 278 | 278 |  |
| 5 | `action_order/action_execution_order_test__fp9` | 36.8% | 7/19 | 19 | 18 |  |
