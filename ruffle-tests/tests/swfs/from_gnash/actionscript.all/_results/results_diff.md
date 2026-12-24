# Ruffle Test Results Diff

**Previous:** `4ac92a1551ff` (2026-12-24T13:10:15.936879+00:00)
**Current:** `b2dad8083129` (2026-12-24T23:14:15.390228+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 212 | 239 | +27 |
| Total | 371 | 371 | 0 |
| Pass rate | 57.1% | 64.4% | +7.3% |
| Mismatched lines | 44474 | 41022 | -3452 |
|   Decreased | | | -3468 |
|   Increased | | | +16 |

## Newly Passing (27)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `ASnative-v5` | ruffle_matched | 73/107 | 107/107 |
| `ASnative-v6` | ruffle_matched | 71/110 | 110/110 |
| `ASnative-v7` | ruffle_matched | 71/110 | 110/110 |
| `ASnative-v8` | ruffle_matched | 71/110 | 110/110 |
| `Camera-v6` | ruffle_matched | 33/90 | 90/90 |
| `Camera-v7` | ruffle_matched | 33/90 | 90/90 |
| `Camera-v8` | ruffle_matched | 33/90 | 90/90 |
| `Date-v5` | ruffle_matched | 309/315 | 315/315 |
| `Date-v6` | ruffle_matched | 351/357 | 357/357 |
| `Date-v7` | ruffle_matched | 351/357 | 357/357 |
| `Date-v8` | ruffle_matched | 351/357 | 357/357 |
| `Math-v5` | ruffle_matched | 273/278 | 278/278 |
| `Math-v6` | ruffle_matched | 273/278 | 278/278 |
| `Math-v7` | ruffle_matched | 282/287 | 287/287 |
| `Math-v8` | ruffle_matched | 282/287 | 287/287 |
| `Microphone-v6` | ruffle_matched | 48/79 | 79/79 |
| `Microphone-v7` | ruffle_matched | 48/79 | 79/79 |
| `Microphone-v8` | ruffle_matched | 48/79 | 79/79 |
| `MovieClipLoader-v7` | ruffle_matched | 47/165 | 165/165 |
| `MovieClipLoader-v8` | ruffle_matched | 47/165 | 165/165 |
| `TextField-v6` | ruffle_matched | 532/545 | 545/545 |
| `TextField-v6__fp13` | ruffle_matched | 532/545 | 545/545 |
| `TextField-v7` | ruffle_matched | 557/570 | 570/570 |
| `TextField-v7__fp13` | ruffle_matched | 557/570 | 570/570 |
| `TextField-v8` | ruffle_matched | 559/571 | 571/571 |
| `TextField-v8__fp13` | ruffle_matched | 559/571 | 571/571 |
| `XML-v8` | ruffle_matched | 465/465 | 465/465 |

## Line Count Changed (33)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `argstest-v7` | output_mismatch | 45/2061 | 517/2061 | -472 |
| `argstest-v6` | output_mismatch | 82/2192 | 507/2192 | -425 |
| `argstest-v8` | output_mismatch | 63/2434 | 273/2434 | -210 |
| `argstest-v7__fp13` | output_mismatch | 45/2060 | 216/2060 | -171 |
| `argstest-v7__fp18` | output_mismatch | 45/2060 | 216/2060 | -171 |
| `argstest-v7__fp11` | output_mismatch | 34/2102 | 166/2102 | -132 |
| `argstest-v7__fp14` | output_mismatch | 34/2102 | 166/2102 | -132 |
| `argstest-v7__fp10` | output_mismatch | 46/2058 | 168/2058 | -122 |
| `argstest-v6__fp13` | output_mismatch | 48/2191 | 169/2191 | -121 |
| `argstest-v6__fp18` | output_mismatch | 48/2191 | 169/2191 | -121 |
| `argstest-v8__fp13` | output_mismatch | 80/2433 | 198/2433 | -118 |
| `argstest-v8__fp18` | output_mismatch | 80/2433 | 198/2433 | -118 |
| `argstest-v6__fp9` | output_mismatch | 36/2114 | 111/2114 | -75 |
| `argstest-v6__fp11` | output_mismatch | 77/2231 | 150/2231 | -73 |
| `argstest-v6__fp14` | output_mismatch | 77/2231 | 150/2231 | -73 |
| `argstest-v7__fp9` | output_mismatch | 53/1996 | 86/1996 | -33 |
| `argstest-v6__fp10` | output_mismatch | 85/2184 | 109/2184 | -24 |
| `TextField-v6__fp16` | ruffle_matched | 530/545 | 543/545 | -13 |
| `TextField-v7__fp16` | ruffle_matched | 555/570 | 568/570 | -13 |
| `TextField-v8__fp16` | ruffle_matched | 557/571 | 569/571 | -12 |
| `TextField-v6__fp14` | ruffle_matched | 530/545 | 541/545 | -11 |
| `TextField-v6__fp9` | ruffle_matched | 530/545 | 541/545 | -11 |
| `TextField-v7__fp14` | ruffle_matched | 555/570 | 566/570 | -11 |
| `TextField-v7__fp9` | ruffle_matched | 555/570 | 566/570 | -11 |
| `TextField-v8__fp14` | ruffle_matched | 557/571 | 567/571 | -10 |
| `TextField-v8__fp9` | ruffle_matched | 557/571 | 567/571 | -10 |
| `Date-v5__fp9` | ruffle_matched | 304/315 | 305/315 | -1 |
| `Date-v6__fp9` | ruffle_matched | 346/357 | 347/357 | -1 |
| `Date-v7__fp9` | ruffle_matched | 346/357 | 347/357 | -1 |
| `Date-v8__fp9` | ruffle_matched | 346/357 | 347/357 | -1 |
| `XML-v8__fp9` | output_mismatch | 458/465 | 458/465 | 0 |
| `argstest-v8__fp11` | output_mismatch | 127/2479 | 119/2479 | +8 |
| `argstest-v8__fp14` | output_mismatch | 127/2479 | 119/2479 | +8 |
