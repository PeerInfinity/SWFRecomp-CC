# Ruffle Test Results Diff

**Previous:** `ac363c83e466` (2026-12-25T00:48:10.028418+00:00)
**Current:** `2ef4a2be87bf` (2026-12-25T03:00:43.264048+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 242 | 244 | +2 |
| Total | 371 | 371 | 0 |
| Pass rate | 65.2% | 65.8% | +0.6% |
| Mismatched lines | 40501 | 33602 | -6899 |
|   Decreased | | | -7151 |
|   Increased | | | +252 |

## Newly Passing (2)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `TextFormat-v7` | ruffle_matched | 136/174 | 174/174 |
| `TextFormat-v8` | ruffle_matched | 136/172 | 172/172 |

## Status Changed (3)

| Test | Previous | Current | Lines (prev) | Lines (now) |
|------|----------|---------|--------------|-------------|
| `argstest-v6` | output_mismatch | ruffle_matched | 821/2192 | 1673/2192 |
| `argstest-v7` | output_mismatch | ruffle_matched | 813/2061 | 1533/2061 |
| `argstest-v8` | output_mismatch | ruffle_matched | 225/2434 | 1906/2434 |

## Line Count Changed (17)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `argstest-v8__fp13` | output_mismatch | 119/2433 | 1126/2433 | -1007 |
| `argstest-v8__fp18` | output_mismatch | 119/2433 | 1126/2433 | -1007 |
| `argstest-v7__fp13` | output_mismatch | 228/2060 | 755/2060 | -527 |
| `argstest-v7__fp18` | output_mismatch | 228/2060 | 755/2060 | -527 |
| `argstest-v6__fp13` | output_mismatch | 412/2191 | 757/2191 | -345 |
| `argstest-v6__fp18` | output_mismatch | 412/2191 | 757/2191 | -345 |
| `TextFormat-v8__fp9` | ruffle_matched | 136/172 | 160/172 | -24 |
| `argstest-v7__fp11` | output_mismatch | 62/2102 | 83/2102 | -21 |
| `argstest-v7__fp14` | output_mismatch | 62/2102 | 83/2102 | -21 |
| `argstest-v7__fp9` | output_mismatch | 67/1996 | 58/1996 | +9 |
| `argstest-v6__fp9` | output_mismatch | 95/2114 | 77/2114 | +18 |
| `argstest-v6__fp10` | output_mismatch | 141/2184 | 118/2184 | +23 |
| `argstest-v6__fp11` | output_mismatch | 115/2231 | 89/2231 | +26 |
| `argstest-v6__fp14` | output_mismatch | 115/2231 | 89/2231 | +26 |
| `argstest-v8__fp11` | output_mismatch | 121/2479 | 77/2479 | +44 |
| `argstest-v8__fp14` | output_mismatch | 121/2479 | 77/2479 | +44 |
| `argstest-v7__fp10` | output_mismatch | 127/2058 | 65/2058 | +62 |
