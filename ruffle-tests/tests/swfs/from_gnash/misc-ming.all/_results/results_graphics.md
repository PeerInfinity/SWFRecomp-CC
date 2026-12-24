# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 21:56 UTC

**Git SHA**: `6d130077c6`

**Run Duration**: 52m 27s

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
| 1 | `BeginBitmapFill` | 1 | 23.6s |  |
| 2 | `BitmapDataDraw` | 56 | 25.4s |  |
| 3 | `DefineEditTextTest` | 153 | 30.2s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 27.4s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 32.9s |  |
| 6 | `DepthLimitsTest` | 20 | 31.8s |  |
| 7 | `DrawingApiTest` | 93 | 33.4s |  |
| 8 | `EmbeddedFontTest` | 87 | 35.0s |  |
| 9 | `PlaceObject2Test` | 9 | 25.5s |  |
| 10 | `PrototypeEventListeners__fp10` | 25 | 28.6s |  |
| 11 | `ResolveEventsTest` | 15 | 29.8s |  |
| 12 | `RollOverOutTest` | 5 | 30.1s |  |
| 13 | `TextSnapshotTest` | 132 | 38.8s |  |
| 14 | `VarAndCharClashTest` | 13 | 23.9s |  |
| 15 | `Version4Loader` | 11 | 23.6s |  |
| 16 | `Video-EmbedSquareTest` | 2 | 23.6s |  |
| 17 | `action_order/ActionOrderTest3` | 62 | 23.7s |  |
| 18 | `action_order/ActionOrderTest4` | 64 | 23.3s |  |
| 19 | `action_order/ActionOrderTest5` | 51 | 23.0s |  |
| 20 | `action_order/PlaceAndRemove` | 96 | 22.5s |  |
| 21 | `action_order/action_execution_order_extend_test` | 32 | 18.4s |  |
| 22 | `action_order/action_execution_order_test` | 19 | 17.9s |  |
| 23 | `action_order/action_execution_order_test1` | 10 | 24.2s |  |
| 24 | `action_order/action_execution_order_test11` | 32 | 25.3s |  |
| 25 | `action_order/action_execution_order_test2` | 5 | 24.9s |  |
| 26 | `action_order/action_execution_order_test3` | 4 | 24.8s |  |
| 27 | `action_order/action_execution_order_test4` | 26 | 29.9s |  |
| 28 | `action_order/action_execution_order_test5` | 35 | 29.4s |  |
| 29 | `action_order/action_execution_order_test6` | 24 | 29.7s |  |
| 30 | `action_order/action_execution_order_test7` | 7 | 28.2s |  |
| 31 | `action_order/action_execution_order_test8-v5` | 11 | 22.6s |  |
| 32 | `action_order/action_execution_order_test8-v6` | 11 | 1.2s |  |
| 33 | `action_order/action_execution_order_test9` | 4 | 22.1s |  |
| 34 | `attachExtImported` | 2 | 32.8s |  |
| 35 | `attachImported` | 2 | 31.5s |  |
| 36 | `attachMovieLoopingTest` | 41 | 31.4s |  |
| 37 | `attachMovieTest` | 12 | 32.1s |  |
| 38 | `callFunction_test` | 11 | 29.6s |  |
| 39 | `consecutive_goto_frame_test` | 12 | 28.8s |  |
| 40 | `displaylist_depths/displaylist_depths_test` | 111 | 36.6s |  |
| 41 | `displaylist_depths/displaylist_depths_test10` | 10 | 28.6s |  |
| 42 | `displaylist_depths/displaylist_depths_test11` | 15 | 29.7s |  |
| 43 | `displaylist_depths/displaylist_depths_test2` | 31 | 29.9s |  |
| 44 | `displaylist_depths/displaylist_depths_test3` | 32 | 29.7s |  |
| 45 | `displaylist_depths/displaylist_depths_test4` | 26 | 29.8s |  |
| 46 | `displaylist_depths/displaylist_depths_test5` | 25 | 28.9s |  |
| 47 | `displaylist_depths/displaylist_depths_test6` | 13 | 29.1s |  |
| 48 | `displaylist_depths/displaylist_depths_test7` | 14 | 28.4s |  |
| 49 | `displaylist_depths/displaylist_depths_test8` | 15 | 28.8s |  |
| 50 | `displaylist_depths/displaylist_depths_test9` | 23 | 24.1s |  |
| 51 | `duplicate_movie_clip_test` | 33 | 25.3s |  |
| 52 | `duplicate_movie_clip_test2` | 21 | 24.8s |  |
| 53 | `event_handler_scope_test` | 16 | 23.4s |  |
| 54 | `frame_label_test` | 17 | 23.2s |  |
| 55 | `getTimer_test` | 8 | 22.4s |  |
| 56 | `get_frame_number_test` | 31 | 24.1s |  |
| 57 | `gotoFrame2Test` | 9 | 22.3s |  |
| 58 | `goto_frame_test` | 15 | 29.4s |  |
| 59 | `init_action/InitActionTest` | 17 | 28.8s |  |
| 60 | `init_action/InitActionTest2` | 29 | 30.1s |  |
| 61 | `instanceNameTest` | 5 | 28.3s |  |
| 62 | `loading/LoadBitmapTest` | 17 | 22.9s |  |
| 63 | `loading/LoadVarsTest` | 36 | 24.4s |  |
| 64 | `loop/loop_test` | 21 | 24.2s |  |
| 65 | `loop/loop_test10` | 28 | 25.8s |  |
| 66 | `loop/loop_test2` | 15 | 26.1s |  |
| 67 | `loop/loop_test3` | 16 | 29.2s |  |
| 68 | `loop/loop_test4` | 22 | 30.2s |  |
| 69 | `loop/loop_test5` | 24 | 30.4s |  |
| 70 | `loop/loop_test6` | 23 | 30.1s |  |
| 71 | `loop/loop_test7` | 15 | 29.6s |  |
| 72 | `loop/loop_test8` | 38 | 31.7s |  |
| 73 | `loop/loop_test9` | 15 | 29.1s |  |
| 74 | `loop/simple_loop_test` | 0 | 31.1s |  |
| 75 | `masks_test` | 175 | 37.8s |  |
| 76 | `masks_test2` | 10 | 28.4s |  |
| 77 | `matrix_test` | 1086 | 111.5s |  |
| 78 | `morph_test1` | 0 | 30.1s |  |
| 79 | `move_object_test` | 11 | 18.1s |  |
| 80 | `multi_doactions_and_goto_frame_test` | 6 | 18.1s |  |
| 81 | `new_child_in_unload_test` | 11 | 19.0s |  |
| 82 | `opcode_guard_test` | 18 | 18.8s |  |
| 83 | `path_format_test` | 27 | 27.6s |  |
| 84 | `place_and_remove_object_insane_test` | 22 | 25.7s |  |
| 85 | `place_and_remove_object_test` | 13 | 25.5s |  |
| 86 | `place_object_test` | 12 | 26.0s |  |
| 87 | `place_object_test2` | 19 | 24.2s |  |
| 88 | `register_class/RegisterClassTest3` | 12 | 23.9s |  |
| 89 | `register_class/RegisterClassTest4` | 42 | 25.5s |  |
| 90 | `register_class/registerClassTest` | 51 | 26.5s |  |
| 91 | `register_class/registerClassTest2` | 44 | 25.9s |  |
| 92 | `replace_buttons1test` | 18 | 25.1s |  |
| 93 | `replace_shapes1test` | 23 | 24.9s |  |
| 94 | `replace_sprites1test` | 21 | 25.5s |  |
| 95 | `reverse_execute_PlaceObject2_test1` | 8 | 19.7s |  |
| 96 | `reverse_execute_PlaceObject2_test2` | 10 | 19.9s |  |
| 97 | `runtime_vm_stack_test` | 9 | 20.6s |  |
| 98 | `shape_test` | 21 | 22.0s |  |
| 99 | `static_vs_dynamic1` | 17 | 23.1s |  |
| 100 | `static_vs_dynamic2` | 18 | 23.7s |  |
| 101 | `timeline_var_test` | 11 | 23.4s |  |
| 102 | `unload_movieclip_test1` | 6 | 23.1s |  |

## Ruffle-Matched Tests

**13 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 2.8s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 2.9s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 26.6s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 23.0s |  |
| 5 | `DefineTextTest` | 4 | 4 | 29.7s |  |
| 6 | `DragDropTest` | 4 | 4 | 30.5s |  |
| 7 | `KeyEventOrder` | 20 | 23 | 25.3s |  |
| 8 | `NetStream-SquareTest` | 79 | 91 | 35.3s |  |
| 9 | `PrototypeEventListeners` | 23 | 23 | 25.1s |  |
| 10 | `TextSnapshotTest__fp9` | 12 | 90 | 33.4s |  |
| 11 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 2.0s |  |
| 12 | `key_event_test` | 5 | 6 | 23.9s |  |
| 13 | `loading/loadMovieTest` | 9 | 9 | 29.0s |  |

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
