# Ruffle Test Results Diff

**Previous:** `b2dad8083129` (2026-12-24T22:59:20.322207+00:00)
**Current:** `ac363c83e466` (2026-12-25T00:32:52.827795+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 239 | 242 | +3 |
| Total | 371 | 371 | 0 |
| Pass rate | 64.4% | 65.2% | +0.8% |
| Mismatched lines | 41022 | 40501 | -521 |
|   Decreased | | | -1222 |
|   Increased | | | +701 |

## Newly Passing (3)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `Stage-v6` | ruffle_matched | 50/64 | 62/62 |
| `Stage-v7` | ruffle_matched | 50/64 | 62/62 |
| `Stage-v8` | ruffle_matched | 50/64 | 62/62 |

## Line Count Changed (31)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `argstest-v6` | output_mismatch | 507/2192 | 821/2192 | -314 |
| `argstest-v7` | output_mismatch | 517/2061 | 813/2061 | -296 |
| `argstest-v6__fp13` | output_mismatch | 169/2191 | 412/2191 | -243 |
| `argstest-v6__fp18` | output_mismatch | 169/2191 | 412/2191 | -243 |
| `argstest-v6__fp10` | output_mismatch | 109/2184 | 141/2184 | -32 |
| `argstest-v7__fp13` | output_mismatch | 216/2060 | 228/2060 | -12 |
| `argstest-v7__fp18` | output_mismatch | 216/2060 | 228/2060 | -12 |
| `Stage-v6__fp9` | ruffle_matched | 50/62 | 58/62 | -8 |
| `Stage-v7__fp9` | ruffle_matched | 50/62 | 58/62 | -8 |
| `Stage-v8__fp9` | ruffle_matched | 50/62 | 58/62 | -8 |
| `argstest-v8__fp11` | output_mismatch | 119/2479 | 121/2479 | -2 |
| `argstest-v8__fp14` | output_mismatch | 119/2479 | 121/2479 | -2 |
| `Stage-v6__fp10` | ruffle_matched | 50/63 | 50/63 | 0 |
| `Stage-v7__fp10` | ruffle_matched | 50/63 | 50/63 | 0 |
| `Stage-v8__fp10` | ruffle_matched | 50/63 | 50/63 | 0 |
| `getvariable-v6` | pass | 64/64 | 65/65 | 0 |
| `getvariable-v7` | pass | 64/64 | 66/66 | 0 |
| `getvariable-v8` | pass | 64/64 | 66/66 | 0 |
| `argstest-v6__fp9` | output_mismatch | 111/2114 | 95/2114 | +16 |
| `argstest-v7__fp9` | output_mismatch | 86/1996 | 67/1996 | +19 |
| `argstest-v6__fp11` | output_mismatch | 150/2231 | 115/2231 | +35 |
| `argstest-v6__fp14` | output_mismatch | 150/2231 | 115/2231 | +35 |
| `argstest-v7__fp10` | output_mismatch | 168/2058 | 127/2058 | +41 |
| `getvariable-v6__fp9` | output_mismatch | 61/64 | 14/64 | +47 |
| `getvariable-v7__fp9` | output_mismatch | 61/64 | 14/64 | +47 |
| `getvariable-v8__fp9` | output_mismatch | 61/64 | 14/64 | +47 |
| `argstest-v8` | output_mismatch | 273/2434 | 225/2434 | +48 |
| `argstest-v8__fp13` | output_mismatch | 198/2433 | 119/2433 | +79 |
| `argstest-v8__fp18` | output_mismatch | 198/2433 | 119/2433 | +79 |
| `argstest-v7__fp11` | output_mismatch | 166/2102 | 62/2102 | +104 |
| `argstest-v7__fp14` | output_mismatch | 166/2102 | 62/2102 | +104 |
