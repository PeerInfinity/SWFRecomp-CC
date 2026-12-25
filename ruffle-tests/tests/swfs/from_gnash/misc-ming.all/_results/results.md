# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 03:00 UTC

**Git SHA**: `2ef4a2be87`

**Run Duration**: 27m 47s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 120 |
| Passing | **106** (88.3%) |
| Ruffle-matched | 9 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **115** (95.8%) |
| Failing | 5 |
| Total expected lines | 5953 |
| Matching lines | 5843 (98.2%) |
| Mismatched lines | 110 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 5 | 100.0% |

## Passing Tests

**106 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `BeginBitmapFill` | 1 | 19.9s |  |
| 2 | `BitmapDataDraw` | 56 | 23.5s |  |
| 3 | `DefineEditTextTest` | 153 | 38.6s |  |
| 4 | `DefineEditTextVariableNameTest` | 72 | 34.9s |  |
| 5 | `DefineEditTextVariableNameTest2` | 39 | 24.0s |  |
| 6 | `DepthLimitsTest` | 20 | 2.9s |  |
| 7 | `DragDropTest` | 44 | 2.6s |  |
| 8 | `DrawingApiTest` | 93 | 5.6s |  |
| 9 | `EmbeddedFontTest` | 87 | 7.1s |  |
| 10 | `GradientFillTest__fp9` | 278 | 0.9s |  |
| 11 | `NetStream-SquareTest` | 216 | 11.6s |  |
| 12 | `PlaceObject2Test` | 9 | 23.4s |  |
| 13 | `PrototypeEventListeners` | 32 | 23.2s |  |
| 14 | `ResolveEventsTest` | 15 | 2.8s |  |
| 15 | `RollOverOutTest` | 5 | 2.9s |  |
| 16 | `TextSnapshotTest` | 132 | 9.5s |  |
| 17 | `VarAndCharClashTest` | 13 | 2.0s |  |
| 18 | `Version4Loader` | 11 | 2.7s |  |
| 19 | `Video-EmbedSquareTest` | 2 | 23.3s |  |
| 20 | `action_order/ActionOrderTest3` | 62 | 5.0s |  |
| 21 | `action_order/ActionOrderTest4` | 64 | 4.9s |  |
| 22 | `action_order/ActionOrderTest5` | 51 | 4.3s |  |
| 23 | `action_order/PlaceAndRemove` | 96 | 2.5s |  |
| 24 | `action_order/action_execution_order_extend_test` | 32 | 22.9s |  |
| 25 | `action_order/action_execution_order_test` | 19 | 22.6s |  |
| 26 | `action_order/action_execution_order_test1` | 10 | 3.0s |  |
| 27 | `action_order/action_execution_order_test11` | 32 | 26.8s |  |
| 28 | `action_order/action_execution_order_test2` | 5 | 24.8s |  |
| 29 | `action_order/action_execution_order_test3` | 4 | 23.9s |  |
| 30 | `action_order/action_execution_order_test4` | 26 | 34.6s |  |
| 31 | `action_order/action_execution_order_test5` | 35 | 3.6s |  |
| 32 | `action_order/action_execution_order_test6` | 24 | 34.4s |  |
| 33 | `action_order/action_execution_order_test7` | 7 | 2.6s |  |
| 34 | `action_order/action_execution_order_test8-v5` | 11 | 29.9s |  |
| 35 | `action_order/action_execution_order_test8-v6` | 11 | 0.6s |  |
| 36 | `action_order/action_execution_order_test9` | 4 | 2.4s |  |
| 37 | `attachExtImported` | 2 | 18.3s |  |
| 38 | `attachImported` | 2 | 1.6s |  |
| 39 | `attachMovieLoopingTest` | 41 | 1.6s |  |
| 40 | `attachMovieTest` | 12 | 17.7s |  |
| 41 | `callFunction_test` | 11 | 22.6s |  |
| 42 | `consecutive_goto_frame_test` | 12 | 22.2s |  |
| 43 | `displaylist_depths/displaylist_depths_test` | 111 | 27.4s |  |
| 44 | `displaylist_depths/displaylist_depths_test10` | 10 | 22.2s |  |
| 45 | `displaylist_depths/displaylist_depths_test11` | 15 | 2.4s |  |
| 46 | `displaylist_depths/displaylist_depths_test2` | 31 | 2.7s |  |
| 47 | `displaylist_depths/displaylist_depths_test3` | 32 | 2.5s |  |
| 48 | `displaylist_depths/displaylist_depths_test4` | 26 | 2.4s |  |
| 49 | `displaylist_depths/displaylist_depths_test5` | 25 | 2.5s |  |
| 50 | `displaylist_depths/displaylist_depths_test6` | 13 | 2.5s |  |
| 51 | `displaylist_depths/displaylist_depths_test7` | 14 | 1.8s |  |
| 52 | `displaylist_depths/displaylist_depths_test8` | 15 | 2.4s |  |
| 53 | `displaylist_depths/displaylist_depths_test9` | 23 | 2.3s |  |
| 54 | `duplicate_movie_clip_test` | 33 | 23.2s |  |
| 55 | `duplicate_movie_clip_test2` | 21 | 2.5s |  |
| 56 | `event_handler_scope_test` | 16 | 1.9s |  |
| 57 | `frame_label_test` | 17 | 23.0s |  |
| 58 | `getTimer_test` | 8 | 22.0s |  |
| 59 | `get_frame_number_test` | 31 | 23.5s |  |
| 60 | `gotoFrame2Test` | 9 | 22.0s |  |
| 61 | `goto_frame_test` | 15 | 19.1s |  |
| 62 | `init_action/InitActionTest` | 17 | 2.1s |  |
| 63 | `init_action/InitActionTest2` | 29 | 20.3s |  |
| 64 | `instanceNameTest` | 5 | 1.7s |  |
| 65 | `key_event_test` | 66 | 29.3s |  |
| 66 | `loading/LoadBitmapTest` | 17 | 3.4s |  |
| 67 | `loading/LoadVarsTest` | 36 | 31.8s |  |
| 68 | `loop/loop_test` | 21 | 2.5s |  |
| 69 | `loop/loop_test10` | 28 | 30.1s |  |
| 70 | `loop/loop_test2` | 15 | 29.4s |  |
| 71 | `loop/loop_test3` | 16 | 2.4s |  |
| 72 | `loop/loop_test4` | 22 | 29.1s |  |
| 73 | `loop/loop_test5` | 24 | 3.6s |  |
| 74 | `loop/loop_test6` | 23 | 3.5s |  |
| 75 | `loop/loop_test7` | 15 | 2.5s |  |
| 76 | `loop/loop_test8` | 38 | 25.7s |  |
| 77 | `loop/loop_test9` | 15 | 2.1s |  |
| 78 | `loop/simple_loop_test` | 0 | 22.8s |  |
| 79 | `masks_test` | 175 | 30.1s |  |
| 80 | `masks_test2` | 10 | 1.9s |  |
| 81 | `matrix_test` | 1086 | 83.1s |  |
| 82 | `morph_test1` | 0 | 21.9s |  |
| 83 | `move_object_test` | 11 | 24.5s |  |
| 84 | `multi_doactions_and_goto_frame_test` | 6 | 2.2s |  |
| 85 | `new_child_in_unload_test` | 11 | 24.4s |  |
| 86 | `opcode_guard_test` | 18 | 25.1s |  |
| 87 | `path_format_test` | 28 | 4.8s |  |
| 88 | `place_and_remove_object_insane_test` | 22 | 2.5s |  |
| 89 | `place_and_remove_object_test` | 13 | 2.2s |  |
| 90 | `place_object_test` | 12 | 23.9s |  |
| 91 | `place_object_test2` | 19 | 2.8s |  |
| 92 | `register_class/RegisterClassTest3` | 12 | 2.9s |  |
| 93 | `register_class/RegisterClassTest4` | 42 | 3.5s |  |
| 94 | `register_class/registerClassTest` | 51 | 29.0s |  |
| 95 | `register_class/registerClassTest2` | 44 | 21.7s |  |
| 96 | `replace_buttons1test` | 18 | 2.1s |  |
| 97 | `replace_shapes1test` | 23 | 2.4s |  |
| 98 | `replace_sprites1test` | 21 | 2.1s |  |
| 99 | `reverse_execute_PlaceObject2_test1` | 8 | 22.6s |  |
| 100 | `reverse_execute_PlaceObject2_test2` | 10 | 2.3s |  |
| 101 | `runtime_vm_stack_test` | 9 | 2.4s |  |
| 102 | `shape_test` | 21 | 23.9s |  |
| 103 | `static_vs_dynamic1` | 17 | 24.2s |  |
| 104 | `static_vs_dynamic2` | 18 | 25.2s |  |
| 105 | `timeline_var_test` | 11 | 24.8s |  |
| 106 | `unload_movieclip_test1` | 6 | 2.0s |  |

## Ruffle-Matched Tests

**9 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `BitmapDataDraw__fp11` | 3 | 25 | 2.0s |  |
| 2 | `BitmapDataDraw__fp9` | 3 | 25 | 2.1s |  |
| 3 | `ButtonEventsTest` | 3 | 642 | 34.0s |  |
| 4 | `ButtonPropertiesTest` | 11 | 20 | 28.7s |  |
| 5 | `DefineTextTest` | 3 | 4 | 1.9s |  |
| 6 | `KeyEventOrder` | 21 | 23 | 23.9s |  |
| 7 | `TextSnapshotTest__fp9` | 12 | 90 | 11.6s |  |
| 8 | `action_order/action_execution_order_extend_test__fp9` | 16 | 23 | 1.1s |  |
| 9 | `loading/loadMovieTest` | 9 | 9 | 33.6s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**3 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `GradientFillTest` | 99.3% | 276 | 278 | 2 |  |
| 2 | `action_order/PlaceAndRemove__fp9` | 94.8% | 91 | 96 | 5 |  |
| 3 | `loading/LoadBitmapTest__fp9` | 94.1% | 16 | 17 | 1 |  |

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
| 1 | `GradientFillTest` | 99.3% | 276/278 | 278 | 278 |  |
| 2 | `action_order/PlaceAndRemove__fp9` | 94.8% | 91/96 | 96 | 91 |  |
| 3 | `loading/LoadBitmapTest__fp9` | 94.1% | 16/17 | 17 | 17 |  |
| 4 | `action_order/action_execution_order_test__fp9` | 36.8% | 7/19 | 19 | 18 |  |
| 5 | `PrototypeEventListeners__fp10` | 28.1% | 9/32 | 32 | 25 |  |
