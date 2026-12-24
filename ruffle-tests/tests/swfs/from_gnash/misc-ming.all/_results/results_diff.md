# Ruffle Test Results Diff

**Previous:** `48f6ca5978c0` (2026-12-20T09:47:39.483207+00:00)
**Current:** `0d4c9e000d0e` (2026-12-24T00:35:24.757352+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 79 | 96 | +17 |
| Total | 120 | 120 | 0 |
| Pass rate | 65.8% | 80.0% | +14.2% |
| Mismatched lines | 1187 | 731 | -456 |
|   Decreased | | | -467 |
|   Increased | | | +11 |

## Newly Passing (18)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `action_order/ActionOrderTest3` | output_mismatch | 3/62 | 62/62 |
| `action_order/ActionOrderTest4` | output_mismatch | 14/64 | 64/64 |
| `action_order/ActionOrderTest5` | output_mismatch | 7/51 | 51/51 |
| `action_order/PlaceAndRemove` | output_mismatch | 15/96 | 96/96 |
| `action_order/action_execution_order_extend_test` | output_mismatch | 7/32 | 32/32 |
| `action_order/action_execution_order_test` | ruffle_matched | 7/19 | 19/19 |
| `action_order/action_execution_order_test6` | ruffle_matched | 19/24 | 24/24 |
| `callFunction_test` | ruffle_matched | 5/11 | 11/11 |
| `displaylist_depths/displaylist_depths_test` | ruffle_matched | 104/111 | 111/111 |
| `displaylist_depths/displaylist_depths_test2` | ruffle_matched | 17/31 | 31/31 |
| `displaylist_depths/displaylist_depths_test3` | ruffle_matched | 19/32 | 32/32 |
| `duplicate_movie_clip_test` | ruffle_matched | 29/33 | 33/33 |
| `loop/loop_test6` | ruffle_matched | 12/23 | 23/23 |
| `loop/loop_test7` | ruffle_matched | 14/15 | 15/15 |
| `path_format_test` | ruffle_matched | 20/27 | 27/27 |
| `register_class/RegisterClassTest4` | output_mismatch | 7/42 | 42/42 |
| `register_class/registerClassTest2` | ruffle_matched | 36/44 | 44/44 |
| `replace_buttons1test` | ruffle_matched | 15/18 | 18/18 |

## Newly Failing (1)

| Test | New Status | Lines (prev) | Lines (now) |
|------|-----------|--------------|-------------|
| `action_order/action_execution_order_test__fp9` | output_mismatch | 18/18 | 7/18 |

## Status Changed (1)

| Test | Previous | Current | Lines (prev) | Lines (now) |
|------|----------|---------|--------------|-------------|
| `action_order/action_execution_order_extend_test__fp9` | output_mismatch | ruffle_matched | 10/31 | 16/31 |

## Line Count Changed (1)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `action_order/PlaceAndRemove__fp9` | output_mismatch | 15/91 | 91/91 | -76 |
