# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 05:25 UTC

**Git SHA**: `28748fbfa7`

**Run Duration**: 42m 57s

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
| 1 | `BeginBitmapFill` | 1 | 22.4s |  |
| 2 | `BitmapDataDraw` | 56 | 25.4s |  |
| 3 | `DefineEditTextTest` | 153 | 33.5s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 30.6s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 26.2s |  |
| 6 | `DepthLimitsTest` | 20 | 25.3s |  |
| 7 | `DrawingApiTest` | 93 | 8.3s |  |
| 8 | `EmbeddedFontTest` | 87 | 35.2s |  |
| 9 | `PlaceObject2Test` | 9 | 22.0s |  |
| 10 | `PrototypeEventListeners__fp10` | 25 | 27.7s |  |
| 11 | `ResolveEventsTest` | 15 | 29.0s |  |
| 12 | `RollOverOutTest` | 5 | 29.2s |  |
| 13 | `TextSnapshotTest` | 132 | 37.9s |  |
| 14 | `VarAndCharClashTest` | 13 | 3.3s |  |
| 15 | `Version4Loader` | 11 | 3.0s |  |
| 16 | `Video-EmbedSquareTest` | 2 | 24.9s |  |
| 17 | `action_order/ActionOrderTest3` | 62 | 29.4s |  |
| 18 | `action_order/ActionOrderTest4` | 64 | 4.9s |  |
| 19 | `action_order/ActionOrderTest5` | 51 | 4.5s |  |
| 20 | `action_order/PlaceAndRemove` | 96 | 3.6s |  |
| 21 | `action_order/action_execution_order_extend_test` | 32 | 29.6s |  |
| 22 | `action_order/action_execution_order_test` | 19 | 29.1s |  |
| 23 | `action_order/action_execution_order_test1` | 10 | 28.0s |  |
| 24 | `action_order/action_execution_order_test11` | 32 | 29.3s |  |
| 25 | `action_order/action_execution_order_test2` | 5 | 28.0s |  |
| 26 | `action_order/action_execution_order_test3` | 4 | 28.0s |  |
| 27 | `action_order/action_execution_order_test4` | 26 | 24.8s |  |
| 28 | `action_order/action_execution_order_test5` | 35 | 4.1s |  |
| 29 | `action_order/action_execution_order_test6` | 24 | 24.8s |  |
| 30 | `action_order/action_execution_order_test7` | 7 | 3.1s |  |
| 31 | `action_order/action_execution_order_test8-v5` | 11 | 21.9s |  |
| 32 | `action_order/action_execution_order_test8-v6` | 11 | 1.1s |  |
| 33 | `action_order/action_execution_order_test9` | 4 | 2.2s |  |
| 34 | `attachExtImported` | 2 | 29.6s |  |
| 35 | `attachImported` | 2 | 3.6s |  |
| 36 | `attachMovieLoopingTest` | 41 | 28.3s |  |
| 37 | `attachMovieTest` | 12 | 29.5s |  |
| 38 | `callFunction_test` | 11 | 30.1s |  |
| 39 | `consecutive_goto_frame_test` | 12 | 29.2s |  |
| 40 | `displaylist_depths/displaylist_depths_test` | 111 | 38.2s |  |
| 41 | `displaylist_depths/displaylist_depths_test10` | 10 | 29.2s |  |
| 42 | `displaylist_depths/displaylist_depths_test11` | 15 | 24.4s |  |
| 43 | `displaylist_depths/displaylist_depths_test2` | 31 | 24.8s |  |
| 44 | `displaylist_depths/displaylist_depths_test3` | 32 | 3.3s |  |
| 45 | `displaylist_depths/displaylist_depths_test4` | 26 | 3.1s |  |
| 46 | `displaylist_depths/displaylist_depths_test5` | 25 | 28.8s |  |
| 47 | `displaylist_depths/displaylist_depths_test6` | 13 | 3.6s |  |
| 48 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.9s |  |
| 49 | `displaylist_depths/displaylist_depths_test8` | 15 | 3.5s |  |
| 50 | `displaylist_depths/displaylist_depths_test9` | 23 | 17.8s |  |
| 51 | `duplicate_movie_clip_test` | 33 | 18.5s |  |
| 52 | `duplicate_movie_clip_test2` | 21 | 18.0s |  |
| 53 | `event_handler_scope_test` | 16 | 2.5s |  |
| 54 | `frame_label_test` | 17 | 28.5s |  |
| 55 | `getTimer_test` | 8 | 27.2s |  |
| 56 | `get_frame_number_test` | 31 | 29.6s |  |
| 57 | `gotoFrame2Test` | 9 | 27.2s |  |
| 58 | `goto_frame_test` | 15 | 30.9s |  |
| 59 | `init_action/InitActionTest` | 17 | 28.7s |  |
| 60 | `init_action/InitActionTest2` | 29 | 29.0s |  |
| 61 | `instanceNameTest` | 5 | 3.4s |  |
| 62 | `loading/LoadBitmapTest` | 17 | 20.8s |  |
| 63 | `loading/LoadVarsTest` | 36 | 22.2s |  |
| 64 | `loop/loop_test` | 21 | 22.0s |  |
| 65 | `loop/loop_test10` | 28 | 22.7s |  |
| 66 | `loop/loop_test2` | 15 | 22.0s |  |
| 67 | `loop/loop_test3` | 16 | 29.1s |  |
| 68 | `loop/loop_test4` | 22 | 30.4s |  |
| 69 | `loop/loop_test5` | 24 | 5.0s |  |
| 70 | `loop/loop_test6` | 23 | 30.2s |  |
| 71 | `loop/loop_test7` | 15 | 21.9s |  |
| 72 | `loop/loop_test8` | 38 | 23.4s |  |
| 73 | `loop/loop_test9` | 15 | 22.2s |  |
| 74 | `loop/simple_loop_test` | 0 | 22.9s |  |
| 75 | `masks_test` | 175 | 37.2s |  |
| 76 | `masks_test2` | 10 | 27.1s |  |
| 77 | `matrix_test` | 1086 | 114.8s |  |
| 78 | `morph_test1` | 0 | 27.5s |  |
| 79 | `move_object_test` | 11 | 28.7s |  |
| 80 | `multi_doactions_and_goto_frame_test` | 6 | 28.5s |  |
| 81 | `new_child_in_unload_test` | 11 | 28.6s |  |
| 82 | `opcode_guard_test` | 18 | 29.5s |  |
| 83 | `path_format_test` | 27 | 28.1s |  |
| 84 | `place_and_remove_object_insane_test` | 22 | 26.2s |  |
| 85 | `place_and_remove_object_test` | 13 | 3.0s |  |
| 86 | `place_object_test` | 12 | 27.4s |  |
| 87 | `place_object_test2` | 19 | 24.1s |  |
| 88 | `register_class/RegisterClassTest3` | 12 | 24.1s |  |
| 89 | `register_class/RegisterClassTest4` | 42 | 24.9s |  |
| 90 | `register_class/registerClassTest` | 51 | 26.9s |  |
| 91 | `register_class/registerClassTest2` | 44 | 26.0s |  |
| 92 | `replace_buttons1test` | 18 | 25.8s |  |
| 93 | `replace_shapes1test` | 23 | 1.5s |  |
| 94 | `replace_sprites1test` | 21 | 1.5s |  |
| 95 | `reverse_execute_PlaceObject2_test1` | 8 | 27.9s |  |
| 96 | `reverse_execute_PlaceObject2_test2` | 10 | 28.7s |  |
| 97 | `runtime_vm_stack_test` | 9 | 28.9s |  |
| 98 | `shape_test` | 21 | 31.1s |  |
| 99 | `static_vs_dynamic1` | 17 | 21.3s |  |
| 100 | `static_vs_dynamic2` | 18 | 21.3s |  |
| 101 | `timeline_var_test` | 11 | 20.6s |  |
| 102 | `unload_movieclip_test1` | 6 | 2.6s |  |

## Ruffle-Matched Tests

**13 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 3.2s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 3.3s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 29.0s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 23.8s |  |
| 5 | `DefineTextTest` | 4 | 4 | 23.6s |  |
| 6 | `DragDropTest` | 4 | 4 | 4.4s |  |
| 7 | `KeyEventOrder` | 20 | 23 | 22.0s |  |
| 8 | `NetStream-SquareTest` | 79 | 91 | 29.0s |  |
| 9 | `PrototypeEventListeners` | 23 | 23 | 21.8s |  |
| 10 | `TextSnapshotTest__fp9` | 12 | 90 | 33.0s |  |
| 11 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 2.6s |  |
| 12 | `key_event_test` | 5 | 6 | 22.5s |  |
| 13 | `loading/loadMovieTest` | 9 | 9 | 24.9s |  |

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
