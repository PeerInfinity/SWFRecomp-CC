# Ruffle Test Results Diff

**Previous:** `4ac92a1551ff` (2026-12-24T13:10:15.847531+00:00)
**Current:** `b2dad8083129` (2026-12-24T23:14:15.276641+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 1372 | 1381 | +9 |
| Total | 1391 | 1391 | 0 |
| Pass rate | 98.6% | 99.3% | +0.7% |
| Mismatched lines | 364 | 269 | -95 |
|   Decreased | | | -95 |

## Newly Passing (9)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `array_sort_swf10_64bit` | ruffle_matched | 0/1 | 1/1 |
| `blend_transform` | ruffle_matched | 0/1 | 1/1 |
| `coerce_to_primitive_side_effects_with_nulls` | ruffle_matched | 33/37 | 37/37 |
| `dictionary_weak_keys` | ruffle_matched | 1/2 | 2/2 |
| `error_1034_debug_string` | ruffle_matched | 11/30 | 30/30 |
| `loader_events_2` | ruffle_matched | 5/35 | 35/35 |
| `primitive_bound_methods` | ruffle_matched | 10/11 | 11/11 |
| `soundchannel_soundcomplete` | ruffle_matched | 6/16 | 16/16 |
| `uncaught_errors_stringified` | ruffle_matched | 3/18 | 18/18 |

## Line Count Changed (2)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `edittext_device_transform_layout` | ruffle_matched | 268/288 | 280/288 | -12 |
| `sprite_dropTarget` | ruffle_matched | 6/19 | 7/19 | -1 |
