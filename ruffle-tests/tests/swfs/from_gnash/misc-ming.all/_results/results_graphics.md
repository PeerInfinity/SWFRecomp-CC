# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 01:56 UTC

**Git SHA**: `0d4c9e000d`

**Run Duration**: 38m 1s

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
| 1 | `BeginBitmapFill` | 1 | 27.7s |  |
| 2 | `BitmapDataDraw` | 56 | 30.1s |  |
| 3 | `DefineEditTextTest` | 153 | 27.4s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 25.0s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 23.2s |  |
| 6 | `DepthLimitsTest` | 20 | 22.2s |  |
| 7 | `EmbeddedFontTest` | 87 | 33.1s |  |
| 8 | `PlaceObject2Test` | 9 | 23.9s |  |
| 9 | `PrototypeEventListeners__fp10` | 25 | 25.8s |  |
| 10 | `ResolveEventsTest` | 15 | 26.9s |  |
| 11 | `RollOverOutTest` | 5 | 27.1s |  |
| 12 | `VarAndCharClashTest` | 13 | 2.4s |  |
| 13 | `Version4Loader` | 11 | 2.3s |  |
| 14 | `Video-EmbedSquareTest` | 2 | 21.4s |  |
| 15 | `action_order/ActionOrderTest3` | 62 | 18.4s |  |
| 16 | `action_order/ActionOrderTest4` | 64 | 3.7s |  |
| 17 | `action_order/ActionOrderTest5` | 51 | 3.3s |  |
| 18 | `action_order/PlaceAndRemove` | 96 | 2.5s |  |
| 19 | `action_order/action_execution_order_extend_test` | 32 | 21.3s |  |
| 20 | `action_order/action_execution_order_test` | 19 | 21.0s |  |
| 21 | `action_order/action_execution_order_test1` | 10 | 28.0s |  |
| 22 | `action_order/action_execution_order_test11` | 32 | 29.3s |  |
| 23 | `action_order/action_execution_order_test2` | 5 | 28.1s |  |
| 24 | `action_order/action_execution_order_test3` | 4 | 27.8s |  |
| 25 | `action_order/action_execution_order_test4` | 26 | 29.2s |  |
| 26 | `action_order/action_execution_order_test5` | 35 | 4.6s |  |
| 27 | `action_order/action_execution_order_test6` | 24 | 29.2s |  |
| 28 | `action_order/action_execution_order_test7` | 7 | 3.6s |  |
| 29 | `action_order/action_execution_order_test8-v5` | 11 | 4.2s |  |
| 30 | `action_order/action_execution_order_test8-v6` | 11 | 1.6s |  |
| 31 | `action_order/action_execution_order_test9` | 4 | 3.4s |  |
| 32 | `attachExtImported` | 2 | 28.9s |  |
| 33 | `attachImported` | 2 | 3.3s |  |
| 34 | `attachMovieLoopingTest` | 41 | 27.8s |  |
| 35 | `attachMovieTest` | 12 | 28.3s |  |
| 36 | `callFunction_test` | 11 | 4.1s |  |
| 37 | `consecutive_goto_frame_test` | 12 | 25.4s |  |
| 38 | `displaylist_depths/displaylist_depths_test` | 111 | 33.1s |  |
| 39 | `displaylist_depths/displaylist_depths_test10` | 10 | 24.1s |  |
| 40 | `displaylist_depths/displaylist_depths_test11` | 15 | 29.2s |  |
| 41 | `displaylist_depths/displaylist_depths_test2` | 31 | 29.4s |  |
| 42 | `displaylist_depths/displaylist_depths_test3` | 32 | 3.7s |  |
| 43 | `displaylist_depths/displaylist_depths_test4` | 26 | 3.6s |  |
| 44 | `displaylist_depths/displaylist_depths_test5` | 25 | 22.4s |  |
| 45 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.7s |  |
| 46 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.1s |  |
| 47 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.6s |  |
| 48 | `displaylist_depths/displaylist_depths_test9` | 23 | 22.1s |  |
| 49 | `duplicate_movie_clip_test` | 33 | 22.1s |  |
| 50 | `duplicate_movie_clip_test2` | 21 | 22.1s |  |
| 51 | `event_handler_scope_test` | 16 | 2.7s |  |
| 52 | `frame_label_test` | 17 | 23.8s |  |
| 53 | `getTimer_test` | 8 | 22.6s |  |
| 54 | `get_frame_number_test` | 31 | 25.0s |  |
| 55 | `gotoFrame2Test` | 9 | 23.1s |  |
| 56 | `goto_frame_test` | 15 | 23.9s |  |
| 57 | `init_action/InitActionTest2` | 29 | 24.6s |  |
| 58 | `instanceNameTest` | 5 | 2.9s |  |
| 59 | `loading/LoadVarsTest` | 36 | 27.4s |  |
| 60 | `loop/loop_test` | 21 | 22.0s |  |
| 61 | `loop/loop_test2` | 15 | 21.8s |  |
| 62 | `loop/loop_test3` | 16 | 2.4s |  |
| 63 | `loop/loop_test4` | 22 | 3.1s |  |
| 64 | `loop/loop_test5` | 24 | 3.2s |  |
| 65 | `loop/loop_test6` | 23 | 22.2s |  |
| 66 | `loop/loop_test7` | 15 | 23.6s |  |
| 67 | `loop/loop_test8` | 38 | 6.7s |  |
| 68 | `loop/loop_test9` | 15 | 22.4s |  |
| 69 | `loop/simple_loop_test` | 0 | 24.1s |  |
| 70 | `masks_test2` | 10 | 26.3s |  |
| 71 | `matrix_test` | 1086 | 105.6s |  |
| 72 | `morph_test1` | 0 | 28.5s |  |
| 73 | `move_object_test` | 11 | 23.6s |  |
| 74 | `multi_doactions_and_goto_frame_test` | 6 | 23.4s |  |
| 75 | `new_child_in_unload_test` | 11 | 23.5s |  |
| 76 | `opcode_guard_test` | 18 | 23.9s |  |
| 77 | `path_format_test` | 27 | 6.5s |  |
| 78 | `place_and_remove_object_insane_test` | 22 | 32.1s |  |
| 79 | `place_and_remove_object_test` | 13 | 3.7s |  |
| 80 | `place_object_test` | 12 | 33.2s |  |
| 81 | `place_object_test2` | 19 | 28.4s |  |
| 82 | `register_class/RegisterClassTest3` | 12 | 28.4s |  |
| 83 | `register_class/RegisterClassTest4` | 42 | 29.4s |  |
| 84 | `register_class/registerClassTest` | 51 | 31.8s |  |
| 85 | `register_class/registerClassTest2` | 44 | 22.8s |  |
| 86 | `replace_buttons1test` | 18 | 21.7s |  |
| 87 | `replace_shapes1test` | 23 | 2.6s |  |
| 88 | `replace_sprites1test` | 21 | 2.6s |  |
| 89 | `reverse_execute_PlaceObject2_test1` | 8 | 21.0s |  |
| 90 | `reverse_execute_PlaceObject2_test2` | 10 | 21.2s |  |
| 91 | `runtime_vm_stack_test` | 9 | 21.3s |  |
| 92 | `shape_test` | 21 | 22.5s |  |
| 93 | `static_vs_dynamic1` | 17 | 20.2s |  |
| 94 | `static_vs_dynamic2` | 18 | 20.1s |  |
| 95 | `timeline_var_test` | 11 | 18.8s |  |
| 96 | `unload_movieclip_test1` | 6 | 2.4s |  |

## Ruffle-Matched Tests

**19 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 3.1s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 3.1s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 24.3s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 20.9s |  |
| 5 | `DefineTextTest` | 4 | 4 | 2.5s |  |
| 6 | `DragDropTest` | 4 | 4 | 3.3s |  |
| 7 | `DrawingApiTest` | 1 | 14 | 7.8s |  |
| 8 | `KeyEventOrder` | 20 | 23 | 22.9s |  |
| 9 | `NetStream-SquareTest` | 79 | 91 | 32.8s |  |
| 10 | `PrototypeEventListeners` | 23 | 23 | 23.2s |  |
| 11 | `TextSnapshotTest` | 81 | 90 | 35.6s |  |
| 12 | `TextSnapshotTest__fp9` | 81 | 90 | 27.7s |  |
| 13 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 1.8s |  |
| 14 | `init_action/InitActionTest` | 6 | 17 | 23.7s |  |
| 15 | `key_event_test` | 5 | 6 | 27.1s |  |
| 16 | `loading/LoadBitmapTest` | 2 | 3 | 26.9s |  |
| 17 | `loading/loadMovieTest` | 9 | 9 | 25.4s |  |
| 18 | `loop/loop_test10` | 23 | 23 | 22.9s |  |
| 19 | `masks_test` | 16 | 16 | 35.8s |  |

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
