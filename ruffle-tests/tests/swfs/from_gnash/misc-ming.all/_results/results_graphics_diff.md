# Ruffle Test Results Diff

**Previous:** `12953aa24a8f` (2026-12-24T00:32:33.384729+00:00)
**Current:** `0d4c9e000d0e` (2026-12-24T01:56:51.389835+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 84 | 96 | +12 |
| Total | 120 | 120 | 0 |
| Pass rate | 70.0% | 80.0% | +10.0% |
| Mismatched lines | 1160 | 731 | -429 |
|   Decreased | | | -440 |
|   Increased | | | +11 |

## Newly Passing (13)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `action_order/ActionOrderTest3` | output_mismatch | 3/62 | 62/62 |
| `action_order/ActionOrderTest4` | output_mismatch | 14/64 | 64/64 |
| `action_order/ActionOrderTest5` | output_mismatch | 7/51 | 51/51 |
| `action_order/PlaceAndRemove` | output_mismatch | 15/96 | 96/96 |
| `action_order/action_execution_order_extend_test` | output_mismatch | 7/32 | 32/32 |
| `action_order/action_execution_order_test` | ruffle_matched | 7/19 | 19/19 |
| `action_order/action_execution_order_test6` | ruffle_matched | 19/24 | 24/24 |
| `displaylist_depths/displaylist_depths_test2` | ruffle_matched | 17/31 | 31/31 |
| `displaylist_depths/displaylist_depths_test3` | ruffle_matched | 19/32 | 32/32 |
| `loop/loop_test6` | ruffle_matched | 12/23 | 23/23 |
| `loop/loop_test7` | ruffle_matched | 14/15 | 15/15 |
| `register_class/RegisterClassTest4` | output_mismatch | 7/42 | 42/42 |
| `register_class/registerClassTest2` | ruffle_matched | 36/44 | 44/44 |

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
