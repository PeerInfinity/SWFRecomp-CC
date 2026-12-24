# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 00:32 UTC

**Git SHA**: `12953aa24a`

**Run Duration**: 40m 36s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 120 |
| Passing | **84** (70.0%) |
| Ruffle-matched | 25 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **109** (90.8%) |
| Failing | 11 |
| Total expected lines | 5952 |
| Matching lines | 4792 (80.5%) |
| Mismatched lines | 1160 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 11 | 100.0% |

## Passing Tests

**84 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 29.5s |  |
| 2 | `BitmapDataDraw` | 56 | 32.2s |  |
| 3 | `DefineEditTextTest` | 153 | 28.3s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 25.5s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 30.8s |  |
| 6 | `DepthLimitsTest` | 20 | 29.5s |  |
| 7 | `EmbeddedFontTest` | 87 | 34.0s |  |
| 8 | `PlaceObject2Test` | 9 | 29.0s |  |
| 9 | `PrototypeEventListeners__fp10` | 25 | 27.1s |  |
| 10 | `ResolveEventsTest` | 15 | 28.2s |  |
| 11 | `RollOverOutTest` | 5 | 27.9s |  |
| 12 | `VarAndCharClashTest` | 13 | 2.4s |  |
| 13 | `Version4Loader` | 11 | 2.3s |  |
| 14 | `Video-EmbedSquareTest` | 2 | 20.4s |  |
| 15 | `action_order/action_execution_order_test1` | 10 | 17.5s |  |
| 16 | `action_order/action_execution_order_test11` | 32 | 18.1s |  |
| 17 | `action_order/action_execution_order_test2` | 5 | 17.2s |  |
| 18 | `action_order/action_execution_order_test3` | 4 | 17.8s |  |
| 19 | `action_order/action_execution_order_test4` | 26 | 27.5s |  |
| 20 | `action_order/action_execution_order_test5` | 35 | 3.8s |  |
| 21 | `action_order/action_execution_order_test7` | 7 | 3.0s |  |
| 22 | `action_order/action_execution_order_test8-v5` | 11 | 21.3s |  |
| 23 | `action_order/action_execution_order_test8-v6` | 11 | 1.0s |  |
| 24 | `action_order/action_execution_order_test9` | 4 | 2.2s |  |
| 25 | `action_order/action_execution_order_test__fp9` | 18 | 2.7s |  |
| 26 | `attachExtImported` | 2 | 23.4s |  |
| 27 | `attachImported` | 2 | 2.5s |  |
| 28 | `attachMovieLoopingTest` | 41 | 22.8s |  |
| 29 | `attachMovieTest` | 12 | 23.2s |  |
| 30 | `callFunction_test` | 11 | 28.2s |  |
| 31 | `consecutive_goto_frame_test` | 12 | 27.7s |  |
| 32 | `displaylist_depths/displaylist_depths_test` | 111 | 36.1s |  |
| 33 | `displaylist_depths/displaylist_depths_test10` | 10 | 27.5s |  |
| 34 | `displaylist_depths/displaylist_depths_test11` | 15 | 18.2s |  |
| 35 | `displaylist_depths/displaylist_depths_test4` | 26 | 2.3s |  |
| 36 | `displaylist_depths/displaylist_depths_test5` | 25 | 26.9s |  |
| 37 | `displaylist_depths/displaylist_depths_test6` | 13 | 3.0s |  |
| 38 | `displaylist_depths/displaylist_depths_test7` | 14 | 2.7s |  |
| 39 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.8s |  |
| 40 | `displaylist_depths/displaylist_depths_test9` | 23 | 26.0s |  |
| 41 | `duplicate_movie_clip_test` | 33 | 26.4s |  |
| 42 | `duplicate_movie_clip_test2` | 21 | 26.1s |  |
| 43 | `event_handler_scope_test` | 16 | 3.1s |  |
| 44 | `frame_label_test` | 17 | 19.8s |  |
| 45 | `getTimer_test` | 8 | 18.4s |  |
| 46 | `get_frame_number_test` | 31 | 20.1s |  |
| 47 | `gotoFrame2Test` | 9 | 17.2s |  |
| 48 | `goto_frame_test` | 15 | 26.8s |  |
| 49 | `init_action/InitActionTest2` | 29 | 27.5s |  |
| 50 | `instanceNameTest` | 5 | 2.8s |  |
| 51 | `loading/LoadVarsTest` | 36 | 30.2s |  |
| 52 | `loop/loop_test` | 21 | 20.3s |  |
| 53 | `loop/loop_test2` | 15 | 20.3s |  |
| 54 | `loop/loop_test3` | 16 | 26.9s |  |
| 55 | `loop/loop_test4` | 22 | 28.2s |  |
| 56 | `loop/loop_test5` | 24 | 4.6s |  |
| 57 | `loop/loop_test8` | 38 | 18.0s |  |
| 58 | `loop/loop_test9` | 15 | 16.5s |  |
| 59 | `loop/simple_loop_test` | 0 | 17.6s |  |
| 60 | `masks_test2` | 10 | 29.2s |  |
| 61 | `matrix_test` | 1086 | 131.1s |  |
| 62 | `morph_test1` | 0 | 31.9s |  |
| 63 | `move_object_test` | 11 | 21.3s |  |
| 64 | `multi_doactions_and_goto_frame_test` | 6 | 21.4s |  |
| 65 | `new_child_in_unload_test` | 11 | 21.4s |  |
| 66 | `opcode_guard_test` | 18 | 21.3s |  |
| 67 | `path_format_test` | 27 | 19.6s |  |
| 68 | `place_and_remove_object_insane_test` | 22 | 18.3s |  |
| 69 | `place_and_remove_object_test` | 13 | 2.4s |  |
| 70 | `place_object_test` | 12 | 18.6s |  |
| 71 | `place_object_test2` | 19 | 21.3s |  |
| 72 | `register_class/RegisterClassTest3` | 12 | 21.2s |  |
| 73 | `register_class/registerClassTest` | 51 | 23.1s |  |
| 74 | `replace_buttons1test` | 18 | 25.7s |  |
| 75 | `replace_shapes1test` | 23 | 3.3s |  |
| 76 | `replace_sprites1test` | 21 | 3.4s |  |
| 77 | `reverse_execute_PlaceObject2_test1` | 8 | 27.0s |  |
| 78 | `reverse_execute_PlaceObject2_test2` | 10 | 27.2s |  |
| 79 | `runtime_vm_stack_test` | 9 | 27.3s |  |
| 80 | `shape_test` | 21 | 29.4s |  |
| 81 | `static_vs_dynamic1` | 17 | 29.6s |  |
| 82 | `static_vs_dynamic2` | 18 | 30.5s |  |
| 83 | `timeline_var_test` | 11 | 30.1s |  |
| 84 | `unload_movieclip_test1` | 6 | 3.6s |  |

## Ruffle-Matched Tests

**25 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 3.5s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 3.5s |  |
| 3 | `ButtonEventsTest` | 13 | 642 | 24.9s |  |
| 4 | `ButtonPropertiesTest` | 19 | 20 | 21.1s |  |
| 5 | `DefineTextTest` | 4 | 4 | 28.5s |  |
| 6 | `DragDropTest` | 4 | 4 | 4.7s |  |
| 7 | `DrawingApiTest` | 1 | 14 | 8.4s |  |
| 8 | `KeyEventOrder` | 20 | 23 | 27.9s |  |
| 9 | `NetStream-SquareTest` | 79 | 91 | 39.3s |  |
| 10 | `PrototypeEventListeners` | 23 | 23 | 30.0s |  |
| 11 | `TextSnapshotTest` | 81 | 90 | 36.5s |  |
| 12 | `TextSnapshotTest__fp9` | 81 | 90 | 27.9s |  |
| 13 | `action_order/action_execution_order_test` | 12 | 12 | 22.6s |  |
| 14 | `action_order/action_execution_order_test6` | 5 | 21 | 27.9s |  |
| 15 | `displaylist_depths/displaylist_depths_test2` | 14 | 14 | 17.7s |  |
| 16 | `displaylist_depths/displaylist_depths_test3` | 13 | 13 | 2.3s |  |
| 17 | `init_action/InitActionTest` | 6 | 17 | 26.8s |  |
| 18 | `key_event_test` | 5 | 6 | 29.1s |  |
| 19 | `loading/LoadBitmapTest` | 2 | 3 | 27.8s |  |
| 20 | `loading/loadMovieTest` | 9 | 9 | 21.6s |  |
| 21 | `loop/loop_test10` | 23 | 23 | 20.9s |  |
| 22 | `loop/loop_test6` | 11 | 12 | 28.1s |  |
| 23 | `loop/loop_test7` | 1 | 8 | 16.6s |  |
| 24 | `masks_test` | 16 | 16 | 41.7s |  |
| 25 | `register_class/registerClassTest2` | 8 | 28 | 26.8s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**1 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `loading/LoadBitmapTest__fp9` | 82.4% | 14 | 17 | 3 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**11 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `loading/LoadBitmapTest__fp9` | 82.4% | 14/17 | 17 | 17 |  |
| 2 | `GradientFillTest` | 44.2% | 123/278 | 278 | 278 |  |
| 3 | `GradientFillTest__fp9` | 44.2% | 123/278 | 278 | 278 |  |
| 4 | `action_order/action_execution_order_extend_test__fp9` | 32.3% | 10/31 | 30 | 31 |  |
| 5 | `action_order/action_execution_order_extend_test` | 21.9% | 7/32 | 30 | 32 |  |
| 6 | `action_order/ActionOrderTest4` | 16.7% | 14/84 | 84 | 64 |  |
| 7 | `action_order/PlaceAndRemove__fp9` | 16.5% | 15/91 | 15 | 91 |  |
| 8 | `action_order/PlaceAndRemove` | 15.6% | 15/96 | 15 | 96 |  |
| 9 | `action_order/ActionOrderTest5` | 13.7% | 7/51 | 48 | 51 |  |
| 10 | `register_class/RegisterClassTest4` | 13.0% | 7/54 | 54 | 42 |  |
| 11 | `action_order/ActionOrderTest3` | 4.1% | 3/73 | 73 | 62 |  |
