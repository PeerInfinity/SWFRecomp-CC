# Ruffle Test Results Diff

**Previous:** `48f6ca5978c0` (2026-12-20T09:47:39.466185+00:00)
**Current:** `0d4c9e000d0e` (2026-12-24T00:35:24.739620+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 198 | 208 | +10 |
| Total | 371 | 371 | 0 |
| Pass rate | 53.4% | 56.1% | +2.7% |
| Mismatched lines | 44433 | 44227 | -206 |
|   Decreased | | | -236 |
|   Increased | | | +30 |

## Newly Passing (10)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `Function-v5` | ruffle_matched | 154/158 | 158/158 |
| `Function-v5__fp13` | ruffle_matched | 154/158 | 158/158 |
| `NetConnection-v6` | ruffle_matched | 122/126 | 126/126 |
| `NetConnection-v7` | ruffle_matched | 122/126 | 126/126 |
| `NetConnection-v8` | ruffle_matched | 122/126 | 126/126 |
| `array-v5` | ruffle_matched | 555/560 | 560/560 |
| `array-v6` | ruffle_matched | 638/644 | 644/644 |
| `array-v7` | ruffle_matched | 649/654 | 654/654 |
| `array-v8` | ruffle_matched | 649/654 | 654/654 |
| `toString_valueOf-v5` | ruffle_matched | 125/137 | 137/137 |

## Line Count Changed (39)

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
| `NetConnection-v6__fp9` | ruffle_matched | 119/126 | 121/126 | -2 |
| `NetConnection-v7__fp9` | ruffle_matched | 119/126 | 121/126 | -2 |
| `NetConnection-v8__fp9` | ruffle_matched | 119/126 | 121/126 | -2 |
| `argstest-v6` | output_mismatch | 75/2192 | 75/2192 | 0 |
| `argstest-v6__fp10` | output_mismatch | 89/2184 | 89/2184 | 0 |
| `argstest-v6__fp11` | output_mismatch | 94/2231 | 94/2231 | 0 |
| `argstest-v6__fp13` | output_mismatch | 77/2191 | 77/2191 | 0 |
| `argstest-v6__fp14` | output_mismatch | 94/2231 | 94/2231 | 0 |
| `argstest-v6__fp18` | output_mismatch | 77/2191 | 77/2191 | 0 |
| `argstest-v6__fp9` | output_mismatch | 100/2114 | 100/2114 | 0 |
| `argstest-v7` | output_mismatch | 71/2061 | 71/2061 | 0 |
| `argstest-v7__fp10` | output_mismatch | 95/2058 | 95/2058 | 0 |
| `argstest-v7__fp11` | output_mismatch | 83/2102 | 83/2102 | 0 |
| `argstest-v7__fp13` | output_mismatch | 101/2060 | 101/2060 | 0 |
| `argstest-v7__fp14` | output_mismatch | 83/2102 | 83/2102 | 0 |
| `argstest-v7__fp18` | output_mismatch | 101/2060 | 101/2060 | 0 |
| `argstest-v7__fp9` | output_mismatch | 51/1996 | 51/1996 | 0 |
| `argstest-v8__fp13` | output_mismatch | 60/2433 | 45/2433 | +15 |
| `argstest-v8__fp18` | output_mismatch | 60/2433 | 45/2433 | +15 |
