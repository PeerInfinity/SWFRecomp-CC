# Ruffle Test Results Diff

**Previous:** `a15ab994e2e1` (2026-11-29T20:58:42.595080+00:00)
**Current:** `627aab5cee57` (2026-12-02T19:18:28.234108+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 1321 | 1320 | -1 |
| Total | 1354 | 1355 | +1 |
| Pass rate | 97.6% | 97.4% | -0.2% |
| Mismatched lines | 1318 | 1347 | +29 |
|   Increased | | | +15 |

## Newly Failing (1)

| Test | New Status | Lines (prev) | Lines (now) |
|------|-----------|--------------|-------------|
| `allow_networking__none` | output_mismatch | 122/122 | 118/133 |

## Added Tests (1)

| Test | Status | Lines |
|------|--------|-------|
| `displacementmapfilter_components` | output_mismatch | 34/48 |

## Line Count Changed (2)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `allow_networking` | pass | 75/75 | 81/81 | 0 |
| `allow_networking__internal` | pass | 81/81 | 87/87 | 0 |
