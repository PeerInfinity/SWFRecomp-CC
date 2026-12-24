# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 18:15 UTC

**Git SHA**: `5922d822eb`

**Run Duration**: 36m 35s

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
| 1 | `BeginBitmapFill` | 1 | 1.7s |  |
| 2 | `BitmapDataDraw` | 56 | 1.6s |  |
| 3 | `DefineEditTextTest` | 153 | 9.9s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 26.8s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 37.2s |  |
| 6 | `DepthLimitsTest` | 20 | 34.0s |  |
| 7 | `DrawingApiTest` | 93 | 5.6s |  |
| 8 | `EmbeddedFontTest` | 87 | 22.8s |  |
| 9 | `PlaceObject2Test` | 9 | 25.5s |  |
| 10 | `PrototypeEventListeners__fp10` | 25 | 23.2s |  |
| 11 | `ResolveEventsTest` | 15 | 24.2s |  |
| 12 | `RollOverOutTest` | 5 | 24.3s |  |
| 13 | `TextSnapshotTest` | 132 | 31.8s |  |
| 14 | `VarAndCharClashTest` | 13 | 2.5s |  |
| 15 | `Version4Loader` | 11 | 2.5s |  |
| 16 | `Video-EmbedSquareTest` | 2 | 22.7s |  |
| 17 | `action_order/ActionOrderTest3` | 62 | 5.9s |  |
| 18 | `action_order/ActionOrderTest4` | 64 | 5.8s |  |
| 19 | `action_order/ActionOrderTest5` | 51 | 5.3s |  |
| 20 | `action_order/PlaceAndRemove` | 96 | 4.2s |  |
| 21 | `action_order/action_execution_order_extend_test` | 32 | 4.5s |  |
| 22 | `action_order/action_execution_order_test` | 19 | 28.1s |  |
| 23 | `action_order/action_execution_order_test1` | 10 | 22.2s |  |
| 24 | `action_order/action_execution_order_test11` | 32 | 23.5s |  |
| 25 | `action_order/action_execution_order_test2` | 5 | 3.2s |  |
| 26 | `action_order/action_execution_order_test3` | 4 | 21.6s |  |
| 27 | `action_order/action_execution_order_test4` | 26 | 4.8s |  |
| 28 | `action_order/action_execution_order_test5` | 35 | 4.3s |  |
| 29 | `action_order/action_execution_order_test6` | 24 | 25.7s |  |
| 30 | `action_order/action_execution_order_test7` | 7 | 3.2s |  |
| 31 | `action_order/action_execution_order_test8-v5` | 11 | 24.8s |  |
| 32 | `action_order/action_execution_order_test8-v6` | 11 | 1.4s |  |
| 33 | `action_order/action_execution_order_test9` | 4 | 2.7s |  |
| 34 | `attachExtImported` | 2 | 23.0s |  |
| 35 | `attachImported` | 2 | 2.6s |  |
| 36 | `attachMovieLoopingTest` | 41 | 22.1s |  |
| 37 | `attachMovieTest` | 12 | 22.3s |  |
| 38 | `callFunction_test` | 11 | 29.7s |  |
| 39 | `consecutive_goto_frame_test` | 12 | 3.9s |  |
| 40 | `displaylist_depths/displaylist_depths_test` | 111 | 37.4s |  |
| 41 | `displaylist_depths/displaylist_depths_test10` | 10 | 28.5s |  |
| 42 | `displaylist_depths/displaylist_depths_test11` | 15 | 22.2s |  |
| 43 | `displaylist_depths/displaylist_depths_test2` | 31 | 22.5s |  |
| 44 | `displaylist_depths/displaylist_depths_test3` | 32 | 2.6s |  |
| 45 | `displaylist_depths/displaylist_depths_test4` | 26 | 2.5s |  |
| 46 | `displaylist_depths/displaylist_depths_test5` | 25 | 22.3s |  |
| 47 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.6s |  |
| 48 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.1s |  |
| 49 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.5s |  |
| 50 | `displaylist_depths/displaylist_depths_test9` | 23 | 27.4s |  |
| 51 | `duplicate_movie_clip_test` | 33 | 28.7s |  |
| 52 | `duplicate_movie_clip_test2` | 21 | 27.7s |  |
| 53 | `event_handler_scope_test` | 16 | 3.9s |  |
| 54 | `frame_label_test` | 17 | 33.1s |  |
| 55 | `getTimer_test` | 8 | 4.5s |  |
| 56 | `get_frame_number_test` | 31 | 35.1s |  |
| 57 | `gotoFrame2Test` | 9 | 31.5s |  |
| 58 | `goto_frame_test` | 15 | 22.7s |  |
| 59 | `init_action/InitActionTest` | 17 | 22.4s |  |
| 60 | `init_action/InitActionTest2` | 29 | 3.7s |  |
| 61 | `instanceNameTest` | 5 | 2.4s |  |
| 62 | `loading/LoadBitmapTest` | 17 | 23.1s |  |
| 63 | `loading/LoadVarsTest` | 36 | 24.5s |  |
| 64 | `loop/loop_test` | 21 | 22.8s |  |
| 65 | `loop/loop_test10` | 28 | 23.9s |  |
| 66 | `loop/loop_test2` | 15 | 23.6s |  |
| 67 | `loop/loop_test3` | 16 | 18.8s |  |
| 68 | `loop/loop_test4` | 22 | 19.7s |  |
| 69 | `loop/loop_test5` | 24 | 3.4s |  |
| 70 | `loop/loop_test6` | 23 | 3.3s |  |
| 71 | `loop/loop_test7` | 15 | 2.9s |  |
| 72 | `loop/loop_test8` | 38 | 24.2s |  |
| 73 | `loop/loop_test9` | 15 | 22.4s |  |
| 74 | `loop/simple_loop_test` | 0 | 23.2s |  |
| 75 | `masks_test` | 175 | 39.1s |  |
| 76 | `masks_test2` | 10 | 27.9s |  |
| 77 | `matrix_test` | 1086 | 122.6s |  |
| 78 | `morph_test1` | 0 | 29.8s |  |
| 79 | `move_object_test` | 11 | 21.7s |  |
| 80 | `multi_doactions_and_goto_frame_test` | 6 | 21.7s |  |
| 81 | `new_child_in_unload_test` | 11 | 2.6s |  |
| 82 | `opcode_guard_test` | 18 | 22.0s |  |
| 83 | `path_format_test` | 27 | 20.6s |  |
| 84 | `place_and_remove_object_insane_test` | 22 | 18.3s |  |
| 85 | `place_and_remove_object_test` | 13 | 2.5s |  |
| 86 | `place_object_test` | 12 | 18.7s |  |
| 87 | `place_object_test2` | 19 | 29.0s |  |
| 88 | `register_class/RegisterClassTest3` | 12 | 4.5s |  |
| 89 | `register_class/RegisterClassTest4` | 42 | 30.0s |  |
| 90 | `register_class/registerClassTest` | 51 | 31.9s |  |
| 91 | `register_class/registerClassTest2` | 44 | 36.4s |  |
| 92 | `replace_buttons1test` | 18 | 34.1s |  |
| 93 | `replace_shapes1test` | 23 | 4.9s |  |
| 94 | `replace_sprites1test` | 21 | 4.9s |  |
| 95 | `reverse_execute_PlaceObject2_test1` | 8 | 20.0s |  |
| 96 | `reverse_execute_PlaceObject2_test2` | 10 | 19.9s |  |
| 97 | `runtime_vm_stack_test` | 9 | 3.0s |  |
| 98 | `shape_test` | 21 | 22.6s |  |
| 99 | `static_vs_dynamic1` | 17 | 28.5s |  |
| 100 | `static_vs_dynamic2` | 18 | 29.1s |  |
| 101 | `timeline_var_test` | 11 | 28.9s |  |
| 102 | `unload_movieclip_test1` | 6 | 3.4s |  |

## Ruffle-Matched Tests

**13 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 1.5s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 1.5s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 26.4s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 22.6s |  |
| 5 | `DefineTextTest` | 4 | 4 | 34.1s |  |
| 6 | `DragDropTest` | 4 | 4 | 5.5s |  |
| 7 | `KeyEventOrder` | 20 | 23 | 27.1s |  |
| 8 | `NetStream-SquareTest` | 79 | 91 | 37.1s |  |
| 9 | `PrototypeEventListeners` | 23 | 23 | 24.1s |  |
| 10 | `TextSnapshotTest__fp9` | 12 | 90 | 28.9s |  |
| 11 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 2.7s |  |
| 12 | `key_event_test` | 5 | 6 | 24.1s |  |
| 13 | `loading/loadMovieTest` | 9 | 9 | 24.8s |  |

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
