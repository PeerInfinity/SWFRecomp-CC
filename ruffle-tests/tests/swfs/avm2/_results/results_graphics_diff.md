# Ruffle Test Results Diff

**Previous:** `48f6ca5978c0` (2026-12-23T21:13:53.439485+00:00)
**Current:** `12953aa24a8f` (2026-12-23T23:04:29.965168+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 1321 | 1326 | +5 |
| Total | 1390 | 1391 | +1 |
| Pass rate | 95.0% | 95.3% | +0.3% |
| Mismatched lines | 6375 | 6341 | -34 |
|   Decreased | | | -34 |

## Newly Passing (4)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `allow_networking` | output_mismatch | 87/90 | 90/90 |
| `allow_networking__internal` | output_mismatch | 93/96 | 96/96 |
| `allow_networking__none` | output_mismatch | 118/144 | 144/144 |
| `shared_object` | output_mismatch | 18/20 | 20/20 |

## Added Tests (1)

| Test | Status | Lines |
|------|--------|-------|
| `shared_object__reload` | pass | 41/41 |
