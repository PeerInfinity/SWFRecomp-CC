# Ruffle Test Results Diff

**Previous:** `6d130077c6ca` (2026-12-24T21:56:57.082141+00:00)
**Current:** `b2dad8083129` (2026-12-24T22:59:20.334755+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 102 | 105 | +3 |
| Total | 120 | 120 | 0 |
| Pass rate | 85.0% | 87.5% | +2.5% |
| Mismatched lines | 531 | 419 | -112 |
|   Decreased | | | -129 |
|   Increased | | | +17 |

## Newly Passing (4)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `DragDropTest` | ruffle_matched | 40/44 | 44/44 |
| `NetStream-SquareTest` | ruffle_matched | 137/216 | 216/216 |
| `PrototypeEventListeners` | ruffle_matched | 9/32 | 32/32 |
| `key_event_test` | ruffle_matched | 61/66 | 66/66 |

## Newly Failing (1)

| Test | New Status | Lines (prev) | Lines (now) |
|------|-----------|--------------|-------------|
| `PrototypeEventListeners__fp10` | output_mismatch | 25/25 | 9/25 |

## Line Count Changed (3)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `ButtonEventsTest` | ruffle_matched | 666/679 | 676/679 | -10 |
| `ButtonPropertiesTest` | ruffle_matched | 4/23 | 12/23 | -8 |
| `KeyEventOrder` | ruffle_matched | 6/26 | 5/26 | +1 |
