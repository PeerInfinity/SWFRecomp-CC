# Ruffle Test Results Diff

**Previous:** `48f6ca5978c0` (2026-12-23T21:13:53.587175+00:00)
**Current:** `12953aa24a8f` (2026-12-23T23:04:30.074720+00:00)
**⚠️ Incomplete run: 29/30 shards produced results (1 missing).** Tests absent from results are likely from failed shards, not intentional removals.

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 79 | 80 | +1 |
| Total | 120 | 116 | -4 |
| Pass rate | 65.8% | 69.0% | +3.2% |
| Mismatched lines | 1187 | 1160 | -27 |
|   Decreased | | | -27 |

## Newly Passing (5)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `callFunction_test` | ruffle_matched | 5/11 | 11/11 |
| `displaylist_depths/displaylist_depths_test` | ruffle_matched | 104/111 | 111/111 |
| `duplicate_movie_clip_test` | ruffle_matched | 29/33 | 33/33 |
| `path_format_test` | ruffle_matched | 20/27 | 27/27 |
| `replace_buttons1test` | ruffle_matched | 15/18 | 18/18 |

## Missing Tests — Shard Failure (4)

These tests were in the previous run but absent from this run due to missing shards. This is **not** a regression — the tests were not executed.

- 4 were previously passing
- 0 were previously failing

<details><summary>Show all missing tests</summary>

| Test | Previous Status | Lines |
|------|----------------|-------|
| `action_order/action_execution_order_test8-v5` | pass | 11/11 |
| `action_order/action_execution_order_test8-v6` | pass | 11/11 |
| `action_order/action_execution_order_test9` | pass | 4/4 |
| `action_order/action_execution_order_test__fp9` | pass | 18/18 |

</details>
