# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 00:35 UTC

**Git SHA**: `0d4c9e000d`

**Run Duration**: 37m 34s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 120 |
| Passing | **96** (80.0%) |
| Ruffle-matched | 19 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **115** (95.8%) |
| Failing | 5 |
| Total expected lines | 5952 |
| Matching lines | 5221 (87.7%) |
| Mismatched lines | 731 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 5 | 100.0% |

## Passing Tests

**96 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 26.1s |  |
| 2 | `BitmapDataDraw` | 56 | 28.9s |  |
| 3 | `DefineEditTextTest` | 153 | 24.4s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 21.2s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 22.2s |  |
| 6 | `DepthLimitsTest` | 20 | 21.4s |  |
| 7 | `EmbeddedFontTest` | 87 | 28.8s |  |
| 8 | `PlaceObject2Test` | 9 | 16.1s |  |
| 9 | `PrototypeEventListeners__fp10` | 25 | 26.0s |  |
| 10 | `ResolveEventsTest` | 15 | 27.2s |  |
| 11 | `RollOverOutTest` | 5 | 27.5s |  |
| 12 | `VarAndCharClashTest` | 13 | 1.5s |  |
| 13 | `Version4Loader` | 11 | 1.5s |  |
| 14 | `Video-EmbedSquareTest` | 2 | 19.6s |  |
| 15 | `action_order/ActionOrderTest3` | 62 | 28.0s |  |
| 16 | `action_order/ActionOrderTest4` | 64 | 4.3s |  |
| 17 | `action_order/ActionOrderTest5` | 51 | 3.9s |  |
| 18 | `action_order/PlaceAndRemove` | 96 | 2.4s |  |
| 19 | `action_order/action_execution_order_extend_test` | 32 | 21.2s |  |
| 20 | `action_order/action_execution_order_test` | 19 | 20.7s |  |
| 21 | `action_order/action_execution_order_test1` | 10 | 26.3s |  |
| 22 | `action_order/action_execution_order_test11` | 32 | 27.3s |  |
| 23 | `action_order/action_execution_order_test2` | 5 | 26.2s |  |
| 24 | `action_order/action_execution_order_test3` | 4 | 26.0s |  |
| 25 | `action_order/action_execution_order_test4` | 26 | 20.8s |  |
| 26 | `action_order/action_execution_order_test5` | 35 | 2.1s |  |
| 27 | `action_order/action_execution_order_test6` | 24 | 20.8s |  |
| 28 | `action_order/action_execution_order_test7` | 7 | 1.6s |  |
| 29 | `action_order/action_execution_order_test8-v5` | 11 | 20.5s |  |
| 30 | `action_order/action_execution_order_test8-v6` | 11 | 0.4s |  |
| 31 | `action_order/action_execution_order_test9` | 4 | 1.5s |  |
| 32 | `attachExtImported` | 2 | 20.8s |  |
| 33 | `attachImported` | 2 | 1.6s |  |
| 34 | `attachMovieLoopingTest` | 41 | 19.8s |  |
| 35 | `attachMovieTest` | 12 | 20.2s |  |
| 36 | `callFunction_test` | 11 | 29.2s |  |
| 37 | `consecutive_goto_frame_test` | 12 | 28.3s |  |
| 38 | `displaylist_depths/displaylist_depths_test` | 111 | 36.1s |  |
| 39 | `displaylist_depths/displaylist_depths_test10` | 10 | 28.3s |  |
| 40 | `displaylist_depths/displaylist_depths_test11` | 15 | 21.6s |  |
| 41 | `displaylist_depths/displaylist_depths_test2` | 31 | 21.4s |  |
| 42 | `displaylist_depths/displaylist_depths_test3` | 32 | 2.1s |  |
| 43 | `displaylist_depths/displaylist_depths_test4` | 26 | 2.0s |  |
| 44 | `displaylist_depths/displaylist_depths_test5` | 25 | 27.2s |  |
| 45 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.6s |  |
| 46 | `displaylist_depths/displaylist_depths_test7` | 14 | 1.8s |  |
| 47 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.5s |  |
| 48 | `displaylist_depths/displaylist_depths_test9` | 23 | 20.8s |  |
| 49 | `duplicate_movie_clip_test` | 33 | 21.4s |  |
| 50 | `duplicate_movie_clip_test2` | 21 | 20.9s |  |
| 51 | `event_handler_scope_test` | 16 | 1.8s |  |
| 52 | `frame_label_test` | 17 | 29.0s |  |
| 53 | `getTimer_test` | 8 | 27.6s |  |
| 54 | `get_frame_number_test` | 31 | 30.4s |  |
| 55 | `gotoFrame2Test` | 9 | 27.6s |  |
| 56 | `goto_frame_test` | 15 | 21.2s |  |
| 57 | `init_action/InitActionTest2` | 29 | 22.1s |  |
| 58 | `instanceNameTest` | 5 | 1.6s |  |
| 59 | `loading/LoadVarsTest` | 36 | 25.1s |  |
| 60 | `loop/loop_test` | 21 | 19.6s |  |
| 61 | `loop/loop_test2` | 15 | 19.6s |  |
| 62 | `loop/loop_test3` | 16 | 25.8s |  |
| 63 | `loop/loop_test4` | 22 | 26.7s |  |
| 64 | `loop/loop_test5` | 24 | 3.2s |  |
| 65 | `loop/loop_test6` | 23 | 26.4s |  |
| 66 | `loop/loop_test7` | 15 | 20.7s |  |
| 67 | `loop/loop_test8` | 38 | 22.1s |  |
| 68 | `loop/loop_test9` | 15 | 20.7s |  |
| 69 | `loop/simple_loop_test` | 0 | 20.4s |  |
| 70 | `masks_test2` | 10 | 22.7s |  |
| 71 | `matrix_test` | 1086 | 110.0s |  |
| 72 | `morph_test1` | 0 | 21.4s |  |
| 73 | `move_object_test` | 11 | 20.0s |  |
| 74 | `multi_doactions_and_goto_frame_test` | 6 | 19.4s |  |
| 75 | `new_child_in_unload_test` | 11 | 19.7s |  |
| 76 | `opcode_guard_test` | 18 | 20.4s |  |
| 77 | `path_format_test` | 27 | 27.6s |  |
| 78 | `place_and_remove_object_insane_test` | 22 | 25.4s |  |
| 79 | `place_and_remove_object_test` | 13 | 2.5s |  |
| 80 | `place_object_test` | 12 | 2.8s |  |
| 81 | `place_object_test2` | 19 | 21.9s |  |
| 82 | `register_class/RegisterClassTest3` | 12 | 22.3s |  |
| 83 | `register_class/RegisterClassTest4` | 42 | 22.6s |  |
| 84 | `register_class/registerClassTest` | 51 | 24.0s |  |
| 85 | `register_class/registerClassTest2` | 44 | 29.4s |  |
| 86 | `replace_buttons1test` | 18 | 28.2s |  |
| 87 | `replace_shapes1test` | 23 | 2.9s |  |
| 88 | `replace_sprites1test` | 21 | 3.0s |  |
| 89 | `reverse_execute_PlaceObject2_test1` | 8 | 22.0s |  |
| 90 | `reverse_execute_PlaceObject2_test2` | 10 | 22.3s |  |
| 91 | `runtime_vm_stack_test` | 9 | 22.3s |  |
| 92 | `shape_test` | 21 | 22.9s |  |
| 93 | `static_vs_dynamic1` | 17 | 27.3s |  |
| 94 | `static_vs_dynamic2` | 18 | 27.8s |  |
| 95 | `timeline_var_test` | 11 | 27.5s |  |
| 96 | `unload_movieclip_test1` | 6 | 2.2s |  |

## Ruffle-Matched Tests

**19 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 2.1s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 2.1s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 20.8s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 16.7s |  |
| 5 | `DefineTextTest` | 4 | 4 | 20.3s |  |
| 6 | `DragDropTest` | 4 | 4 | 2.5s |  |
| 7 | `DrawingApiTest` | 1 | 14 | 6.5s |  |
| 8 | `KeyEventOrder` | 20 | 23 | 16.3s |  |
| 9 | `NetStream-SquareTest` | 79 | 91 | 23.5s |  |
| 10 | `PrototypeEventListeners` | 23 | 23 | 16.2s |  |
| 11 | `TextSnapshotTest` | 81 | 90 | 36.0s |  |
| 12 | `TextSnapshotTest__fp9` | 81 | 90 | 25.7s |  |
| 13 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 1.0s |  |
| 14 | `init_action/InitActionTest` | 6 | 17 | 21.0s |  |
| 15 | `key_event_test` | 5 | 6 | 23.1s |  |
| 16 | `loading/LoadBitmapTest` | 2 | 3 | 22.6s |  |
| 17 | `loading/loadMovieTest` | 9 | 9 | 22.3s |  |
| 18 | `loop/loop_test10` | 23 | 23 | 20.2s |  |
| 19 | `masks_test` | 16 | 16 | 34.5s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**2 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `action_order/PlaceAndRemove__fp9` | 94.8% | 91 | 96 | 5 |  |
| 2 | `loading/LoadBitmapTest__fp9` | 82.4% | 14 | 17 | 3 |  |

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
| 2 | `loading/LoadBitmapTest__fp9` | 82.4% | 14/17 | 17 | 17 |  |
| 3 | `GradientFillTest` | 44.2% | 123/278 | 278 | 278 |  |
| 4 | `GradientFillTest__fp9` | 44.2% | 123/278 | 278 | 278 |  |
| 5 | `action_order/action_execution_order_test__fp9` | 36.8% | 7/19 | 19 | 18 |  |
