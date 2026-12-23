# Ruffle Test Results Diff

**Previous:** `48f6ca5978c0` (2026-12-23T21:13:53.573664+00:00)
**Current:** `12953aa24a8f` (2026-12-23T23:04:30.065278+00:00)
**⚠️ Incomplete run: 29/30 shards produced results (1 missing).** Tests absent from results are likely from failed shards, not intentional removals.

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 198 | 201 | +3 |
| Total | 371 | 359 | -12 |
| Pass rate | 53.4% | 56.0% | +2.6% |
| Mismatched lines | 44433 | 43976 | -457 |
|   Decreased | | | -218 |
|   Increased | | | +30 |

## Newly Passing (7)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `Function-v5` | ruffle_matched | 154/158 | 158/158 |
| `Function-v5__fp13` | ruffle_matched | 154/158 | 158/158 |
| `array-v5` | ruffle_matched | 555/560 | 560/560 |
| `array-v6` | ruffle_matched | 638/644 | 644/644 |
| `array-v7` | ruffle_matched | 649/654 | 654/654 |
| `array-v8` | ruffle_matched | 649/654 | 654/654 |
| `toString_valueOf-v5` | ruffle_matched | 125/137 | 137/137 |

## Missing Tests — Shard Failure (12)

These tests were in the previous run but absent from this run due to missing shards. This is **not** a regression — the tests were not executed.

- 4 were previously passing
- 8 were previously failing

<details><summary>Show all missing tests</summary>

| Test | Previous Status | Lines |
|------|----------------|-------|
| `MovieClipLoader-v7` | ruffle_matched | 47/165 |
| `MovieClipLoader-v8` | ruffle_matched | 47/165 |
| `NetConnection-v5` | pass | 7/7 |
| `NetConnection-v6` | ruffle_matched | 122/126 |
| `NetConnection-v6__fp9` | ruffle_matched | 119/126 |
| `NetConnection-v7` | ruffle_matched | 122/126 |
| `NetConnection-v7__fp9` | ruffle_matched | 119/126 |
| `NetConnection-v8` | ruffle_matched | 122/126 |
| `NetConnection-v8__fp9` | ruffle_matched | 119/126 |
| `NetStream-v5` | pass | 6/6 |
| `NetStream-v6` | pass | 80/80 |
| `NetStream-v7` | pass | 80/80 |

</details>

## Line Count Changed (22)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `argstest-v8__fp11` | output_mismatch | 42/2479 | 95/2479 | -53 |
| `argstest-v8__fp14` | output_mismatch | 42/2479 | 95/2479 | -53 |
| `argstest-v8` | output_mismatch | 72/2434 | 83/2434 | -11 |
| `Inheritance-v6` | ruffle_matched | 173/181 | 181/181 | -8 |
| `Inheritance-v7` | ruffle_matched | 177/181 | 181/181 | -4 |
| `Inheritance-v8` | ruffle_matched | 177/181 | 181/181 | -4 |
| `array-v6__fp13` | output_mismatch | 637/644 | 641/644 | -4 |
| `array-v6__fp14` | output_mismatch | 629/644 | 633/644 | -4 |
| `array-v6__fp17` | output_mismatch | 637/644 | 641/644 | -4 |
| `array-v6__fp9` | output_mismatch | 629/644 | 633/644 | -4 |
| `array-v7__fp13` | output_mismatch | 648/654 | 651/654 | -3 |
| `array-v7__fp14` | output_mismatch | 640/654 | 643/654 | -3 |
| `array-v7__fp17` | output_mismatch | 648/654 | 651/654 | -3 |
| `array-v7__fp9` | output_mismatch | 640/654 | 643/654 | -3 |
| `array-v8__fp13` | output_mismatch | 648/654 | 651/654 | -3 |
| `array-v8__fp14` | output_mismatch | 640/654 | 643/654 | -3 |
| `array-v8__fp17` | output_mismatch | 648/654 | 651/654 | -3 |
| `array-v8__fp9` | output_mismatch | 640/654 | 643/654 | -3 |
| `Function-v5__fp14` | output_mismatch | 148/158 | 150/158 | -2 |
| `Function-v5__fp9` | output_mismatch | 148/158 | 150/158 | -2 |
| `argstest-v8__fp13` | output_mismatch | 60/2433 | 45/2433 | +15 |
| `argstest-v8__fp18` | output_mismatch | 60/2433 | 45/2433 | +15 |
