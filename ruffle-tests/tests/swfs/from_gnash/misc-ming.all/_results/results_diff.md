# Ruffle Test Results Diff

**Previous:** `a6c2271e396e` (2026-12-24T01:57:13.733512+00:00)
**Current:** `662097b285bd` (2026-12-24T03:37:00.766752+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 96 | 102 | +6 |
| Total | 120 | 120 | 0 |
| Pass rate | 80.0% | 85.0% | +5.0% |
| Mismatched lines | 731 | 531 | -200 |
|   Decreased | | | -200 |

## Newly Passing (6)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `DrawingApiTest` | ruffle_matched | 92/93 | 93/93 |
| `TextSnapshotTest` | ruffle_matched | 51/132 | 132/132 |
| `init_action/InitActionTest` | ruffle_matched | 11/17 | 17/17 |
| `loading/LoadBitmapTest` | ruffle_matched | 15/17 | 17/17 |
| `loop/loop_test10` | ruffle_matched | 5/28 | 28/28 |
| `masks_test` | ruffle_matched | 159/175 | 175/175 |

## Line Count Changed (2)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `TextSnapshotTest__fp9` | ruffle_matched | 51/132 | 120/132 | -69 |
| `loading/LoadBitmapTest__fp9` | output_mismatch | 14/17 | 16/17 | -2 |
