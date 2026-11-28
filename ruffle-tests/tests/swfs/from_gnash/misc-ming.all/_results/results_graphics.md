# Ruffle Test Results (Unfiltered)

**Date**: 2026-11-28 21:46 UTC

**Git SHA**: `c0386d0b36`

**Run Duration**: 29m 38s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 111 |
| Passing | **77** (69.4%) |
| Ruffle-matched | 27 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **104** (93.7%) |
| Failing | 7 |
| Total expected lines | 5248 |
| Matching lines | 4403 (83.9%) |
| Mismatched lines | 845 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 7 | 100.0% |

## Passing Tests

**77 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 22.5s |  |
| 2 | `BitmapDataDraw` | 56 | 24.2s |  |
| 3 | `DefineEditTextTest` | 153 | 38.8s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 34.7s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 30.3s |  |
| 6 | `DepthLimitsTest` | 20 | 22.0s |  |
| 7 | `EmbeddedFontTest` | 87 | 24.0s |  |
| 8 | `PlaceObject2Test` | 9 | 27.2s |  |
| 9 | `ResolveEventsTest` | 15 | 28.8s |  |
| 10 | `RollOverOutTest` | 5 | 4.2s |  |
| 11 | `VarAndCharClashTest` | 13 | 2.2s |  |
| 12 | `Version4Loader` | 11 | 2.2s |  |
| 13 | `Video-EmbedSquareTest` | 2 | 21.4s |  |
| 14 | `action_order/action_execution_order_test1` | 10 | 20.1s |  |
| 15 | `action_order/action_execution_order_test11` | 32 | 3.0s |  |
| 16 | `action_order/action_execution_order_test2` | 5 | 20.2s |  |
| 17 | `action_order/action_execution_order_test3` | 4 | 2.2s |  |
| 18 | `action_order/action_execution_order_test4` | 26 | 20.6s |  |
| 19 | `action_order/action_execution_order_test5` | 35 | 2.7s |  |
| 20 | `action_order/action_execution_order_test7` | 7 | 20.0s |  |
| 21 | `action_order/action_execution_order_test8-v5` | 11 | 2.5s |  |
| 22 | `action_order/action_execution_order_test8-v6` | 11 | 1.0s |  |
| 23 | `action_order/action_execution_order_test9` | 4 | 2.1s |  |
| 24 | `attachExtImported` | 2 | 28.1s |  |
| 25 | `attachImported` | 2 | 3.3s |  |
| 26 | `attachMovieLoopingTest` | 41 | 27.3s |  |
| 27 | `attachMovieTest` | 12 | 28.1s |  |
| 28 | `consecutive_goto_frame_test` | 12 | 20.4s |  |
| 29 | `displaylist_depths/displaylist_depths_test10` | 10 | 20.1s |  |
| 30 | `displaylist_depths/displaylist_depths_test11` | 15 | 2.3s |  |
| 31 | `displaylist_depths/displaylist_depths_test4` | 26 | 2.4s |  |
| 32 | `displaylist_depths/displaylist_depths_test5` | 25 | 20.2s |  |
| 33 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.2s |  |
| 34 | `displaylist_depths/displaylist_depths_test7` | 14 | 1.8s |  |
| 35 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.1s |  |
| 36 | `displaylist_depths/displaylist_depths_test9` | 23 | 20.9s |  |
| 37 | `duplicate_movie_clip_test2` | 21 | 3.0s |  |
| 38 | `event_handler_scope_test` | 16 | 2.5s |  |
| 39 | `frame_label_test` | 17 | 4.1s |  |
| 40 | `getTimer_test` | 8 | 21.4s |  |
| 41 | `get_frame_number_test` | 31 | 23.8s |  |
| 42 | `gotoFrame2Test` | 9 | 21.3s |  |
| 43 | `goto_frame_test` | 15 | 27.9s |  |
| 44 | `init_action/InitActionTest2` | 29 | 29.0s |  |
| 45 | `instanceNameTest` | 5 | 3.4s |  |
| 46 | `loading/LoadVarsTest` | 36 | 23.8s |  |
| 47 | `loop/loop_test` | 21 | 27.4s |  |
| 48 | `loop/loop_test2` | 15 | 3.3s |  |
| 49 | `loop/loop_test3` | 16 | 3.3s |  |
| 50 | `loop/loop_test4` | 22 | 3.1s |  |
| 51 | `loop/loop_test5` | 24 | 3.2s |  |
| 52 | `loop/loop_test8` | 38 | 3.8s |  |
| 53 | `loop/loop_test9` | 15 | 20.9s |  |
| 54 | `loop/simple_loop_test` | 0 | 21.9s |  |
| 55 | `masks_test2` | 10 | 21.7s |  |
| 56 | `matrix_test` | 1086 | 87.6s |  |
| 57 | `morph_test1` | 0 | 23.3s |  |
| 58 | `move_object_test` | 11 | 27.5s |  |
| 59 | `multi_doactions_and_goto_frame_test` | 6 | 27.8s |  |
| 60 | `new_child_in_unload_test` | 11 | 27.3s |  |
| 61 | `opcode_guard_test` | 18 | 20.9s |  |
| 62 | `place_and_remove_object_insane_test` | 22 | 20.9s |  |
| 63 | `place_and_remove_object_test` | 13 | 21.0s |  |
| 64 | `place_object_test` | 12 | 21.6s |  |
| 65 | `place_object_test2` | 19 | 21.4s |  |
| 66 | `register_class/RegisterClassTest3` | 12 | 28.6s |  |
| 67 | `register_class/registerClassTest` | 51 | 31.0s |  |
| 68 | `replace_shapes1test` | 23 | 1.6s |  |
| 69 | `replace_sprites1test` | 21 | 1.7s |  |
| 70 | `reverse_execute_PlaceObject2_test1` | 8 | 1.5s |  |
| 71 | `reverse_execute_PlaceObject2_test2` | 10 | 20.2s |  |
| 72 | `runtime_vm_stack_test` | 9 | 26.9s |  |
| 73 | `shape_test` | 21 | 28.7s |  |
| 74 | `static_vs_dynamic1` | 17 | 3.2s |  |
| 75 | `static_vs_dynamic2` | 18 | 1.0s |  |
| 76 | `timeline_var_test` | 11 | 1.0s |  |
| 77 | `unload_movieclip_test1` | 6 | 1.1s |  |

## Ruffle-Matched Tests

**27 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `ButtonEventsTest` | 13 | 642 | 25.2s |  |
| 2 | `ButtonPropertiesTest` | 19 | 20 | 20.9s |  |
| 3 | `DefineTextTest` | 4 | 4 | 3.8s |  |
| 4 | `DragDropTest` | 4 | 4 | 3.1s |  |
| 5 | `DrawingApiTest` | 1 | 14 | 5.6s |  |
| 6 | `KeyEventOrder` | 20 | 23 | 3.5s |  |
| 7 | `NetStream-SquareTest` | 79 | 92 | 36.8s |  |
| 8 | `PrototypeEventListeners` | 23 | 23 | 28.0s |  |
| 9 | `TextSnapshotTest` | 81 | 90 | 38.2s |  |
| 10 | `action_order/action_execution_order_test` | 12 | 12 | 2.6s |  |
| 11 | `action_order/action_execution_order_test6` | 5 | 21 | 20.8s |  |
| 12 | `callFunction_test` | 6 | 11 | 2.8s |  |
| 13 | `displaylist_depths/displaylist_depths_test` | 7 | 7 | 25.6s |  |
| 14 | `displaylist_depths/displaylist_depths_test2` | 14 | 14 | 21.0s |  |
| 15 | `displaylist_depths/displaylist_depths_test3` | 13 | 13 | 2.4s |  |
| 16 | `duplicate_movie_clip_test` | 4 | 4 | 3.2s |  |
| 17 | `init_action/InitActionTest` | 6 | 17 | 27.7s |  |
| 18 | `key_event_test` | 5 | 6 | 22.8s |  |
| 19 | `loading/LoadBitmapTest` | 2 | 3 | 22.1s |  |
| 20 | `loading/loadMovieTest` | 9 | 9 | 3.9s |  |
| 21 | `loop/loop_test10` | 23 | 23 | 28.3s |  |
| 22 | `loop/loop_test6` | 11 | 12 | 21.9s |  |
| 23 | `loop/loop_test7` | 1 | 8 | 2.6s |  |
| 24 | `masks_test` | 16 | 16 | 28.6s |  |
| 25 | `path_format_test` | 7 | 28 | 4.1s |  |
| 26 | `register_class/registerClassTest2` | 8 | 28 | 21.4s |  |
| 27 | `replace_buttons1test` | 3 | 3 | 1.5s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**0 tests** within reach

No tests above 50% match threshold.

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**7 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `GradientFillTest` | 44.2% | 123/278 | 278 | 278 |  |
| 2 | `action_order/action_execution_order_extend_test` | 21.9% | 7/32 | 30 | 32 |  |
| 3 | `action_order/ActionOrderTest4` | 16.7% | 14/84 | 84 | 64 |  |
| 4 | `action_order/PlaceAndRemove` | 15.6% | 15/96 | 15 | 96 |  |
| 5 | `action_order/ActionOrderTest5` | 13.7% | 7/51 | 48 | 51 |  |
| 6 | `register_class/RegisterClassTest4` | 13.0% | 7/54 | 54 | 42 |  |
| 7 | `action_order/ActionOrderTest3` | 4.1% | 3/73 | 73 | 62 |  |
