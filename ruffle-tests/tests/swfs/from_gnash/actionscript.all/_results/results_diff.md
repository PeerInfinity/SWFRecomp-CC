# Ruffle Test Results Diff

**Previous:** `644c4861f07a` (2026-11-28T23:58:17.471303+00:00)
**Current:** `d3415956ccb1` (2026-11-29T08:55:43.766339+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 193 | 197 | +4 |
| Total | 243 | 371 | +128 |
| Pass rate | 79.4% | 53.1% | -26.3% |
| Mismatched lines | 7424 | 44436 | +37012 |

## Added Tests (128)

| Test | Status | Lines |
|------|--------|-------|
| `Date-v5__fp9` | ruffle_matched | 304/315 |
| `Date-v6__fp9` | ruffle_matched | 346/357 |
| `Date-v7__fp9` | ruffle_matched | 346/357 |
| `Date-v8__fp9` | ruffle_matched | 346/357 |
| `Function-v5__fp13` | ruffle_matched | 154/158 |
| `Function-v5__fp14` | output_mismatch | 148/158 |
| `Function-v5__fp9` | output_mismatch | 148/158 |
| `Function-v6__fp13` | output_mismatch | 268/271 |
| `Function-v6__fp14` | output_mismatch | 262/271 |
| `Function-v6__fp18` | output_mismatch | 268/271 |
| `Function-v6__fp9` | output_mismatch | 262/271 |
| `Function-v7__fp13` | output_mismatch | 269/272 |
| `Function-v7__fp14` | output_mismatch | 263/272 |
| `Function-v7__fp18` | output_mismatch | 269/272 |
| `Function-v7__fp9` | output_mismatch | 263/272 |
| `Function-v8__fp13` | output_mismatch | 269/272 |
| `Function-v8__fp14` | output_mismatch | 263/272 |
| `Function-v8__fp18` | output_mismatch | 269/272 |
| `Function-v8__fp9` | output_mismatch | 263/272 |
| `Global-v5__fp10` | ruffle_matched | 171/172 |
| `Global-v5__fp9` | ruffle_matched | 170/172 |
| `MovieClip-v6__fp10` | ruffle_matched | 933/936 |
| `MovieClip-v6__fp13` | output_mismatch | 931/936 |
| `MovieClip-v6__fp14` | ruffle_matched | 933/936 |
| `MovieClip-v6__fp16` | output_mismatch | 931/936 |
| `MovieClip-v6__fp19` | ruffle_matched | 303/939 |
| `MovieClip-v6__fp21` | output_mismatch | 931/936 |
| `MovieClip-v6__fp9` | ruffle_matched | 934/936 |
| `MovieClip-v7__fp10` | ruffle_matched | 966/969 |
| `MovieClip-v7__fp13` | output_mismatch | 964/969 |
| `MovieClip-v7__fp14` | ruffle_matched | 966/969 |
| `MovieClip-v7__fp16` | output_mismatch | 964/969 |
| `MovieClip-v7__fp19` | ruffle_matched | 309/972 |
| `MovieClip-v7__fp21` | output_mismatch | 964/969 |
| `MovieClip-v7__fp9` | ruffle_matched | 967/969 |
| `MovieClip-v8__fp10` | ruffle_matched | 1084/1087 |
| `MovieClip-v8__fp13` | output_mismatch | 1082/1087 |
| `MovieClip-v8__fp14` | ruffle_matched | 1084/1087 |
| `MovieClip-v8__fp16` | output_mismatch | 1082/1087 |
| `MovieClip-v8__fp19` | ruffle_matched | 309/1090 |
| `MovieClip-v8__fp21` | output_mismatch | 1082/1087 |
| `MovieClip-v8__fp9` | ruffle_matched | 1077/1087 |
| `NetConnection-v6__fp9` | ruffle_matched | 119/126 |
| `NetConnection-v7__fp9` | ruffle_matched | 119/126 |
| `NetConnection-v8__fp9` | ruffle_matched | 119/126 |
| `Object-v5__fp18` | pass | 145/145 |
| `Object-v5__fp19` | ruffle_matched | 140/145 |
| `Object-v5__fp9` | ruffle_matched | 140/145 |
| `Object-v6__fp18` | pass | 333/333 |
| `Object-v6__fp19` | ruffle_matched | 328/333 |
| `Object-v6__fp9` | ruffle_matched | 328/333 |
| `Object-v7__fp18` | pass | 333/333 |
| `Object-v7__fp19` | ruffle_matched | 328/333 |
| `Object-v7__fp9` | ruffle_matched | 328/333 |
| `Object-v8__fp18` | pass | 333/333 |
| `Object-v8__fp19` | ruffle_matched | 328/333 |
| `Object-v8__fp9` | ruffle_matched | 328/333 |
| `Stage-v6__fp10` | ruffle_matched | 50/63 |
| `Stage-v6__fp9` | ruffle_matched | 50/62 |
| `Stage-v7__fp10` | ruffle_matched | 50/63 |
| `Stage-v7__fp9` | ruffle_matched | 50/62 |
| `Stage-v8__fp10` | ruffle_matched | 50/63 |
| `Stage-v8__fp9` | ruffle_matched | 50/62 |
| `TextField-v6__fp13` | ruffle_matched | 530/545 |
| `TextField-v6__fp14` | ruffle_matched | 528/545 |
| `TextField-v6__fp16` | ruffle_matched | 528/545 |
| `TextField-v6__fp9` | ruffle_matched | 528/545 |
| `TextField-v7__fp13` | ruffle_matched | 555/570 |
| `TextField-v7__fp14` | ruffle_matched | 553/570 |
| `TextField-v7__fp16` | ruffle_matched | 553/570 |
| `TextField-v7__fp9` | ruffle_matched | 553/570 |
| `TextField-v8__fp13` | ruffle_matched | 557/571 |
| `TextField-v8__fp14` | ruffle_matched | 555/571 |
| `TextField-v8__fp16` | ruffle_matched | 555/571 |
| `TextField-v8__fp9` | ruffle_matched | 555/571 |
| `TextFormat-v8__fp9` | ruffle_matched | 136/172 |
| `Transform-v8__fp9` | ruffle_matched | 94/101 |
| `XML-v5__fp9` | output_mismatch | 434/449 |
| `XML-v6__fp9` | output_mismatch | 478/486 |
| `XML-v7__fp9` | output_mismatch | 478/486 |
| `XML-v8__fp9` | output_mismatch | 458/465 |
| `XMLNode-v5__fp10` | ruffle_matched | 186/186 |
| `XMLNode-v5__fp9` | ruffle_matched | 185/186 |
| `XMLNode-v6__fp10` | ruffle_matched | 186/186 |
| `XMLNode-v6__fp9` | ruffle_matched | 185/186 |
| `XMLNode-v7__fp10` | ruffle_matched | 186/186 |
| `XMLNode-v7__fp9` | ruffle_matched | 185/186 |
| `XMLNode-v8__fp9` | ruffle_matched | 204/207 |
| `argstest-v6__fp10` | output_mismatch | 89/2184 |
| `argstest-v6__fp11` | output_mismatch | 94/2231 |
| `argstest-v6__fp13` | output_mismatch | 77/2191 |
| `argstest-v6__fp14` | output_mismatch | 94/2231 |
| `argstest-v6__fp18` | output_mismatch | 77/2191 |
| `argstest-v6__fp9` | output_mismatch | 100/2114 |
| `argstest-v7__fp10` | output_mismatch | 95/2058 |
| `argstest-v7__fp11` | output_mismatch | 83/2102 |
| `argstest-v7__fp13` | output_mismatch | 101/2060 |
| `argstest-v7__fp14` | output_mismatch | 83/2102 |
| `argstest-v7__fp18` | output_mismatch | 101/2060 |
| `argstest-v7__fp9` | output_mismatch | 51/1996 |
| `argstest-v8__fp11` | output_mismatch | 42/2479 |
| `argstest-v8__fp13` | output_mismatch | 60/2433 |
| `argstest-v8__fp14` | output_mismatch | 42/2479 |
| `argstest-v8__fp18` | output_mismatch | 60/2433 |
| `array-v6__fp13` | output_mismatch | 637/644 |
| `array-v6__fp14` | output_mismatch | 629/644 |
| `array-v6__fp17` | output_mismatch | 637/644 |
| `array-v6__fp9` | output_mismatch | 629/644 |
| `array-v7__fp13` | output_mismatch | 648/654 |
| `array-v7__fp14` | output_mismatch | 640/654 |
| `array-v7__fp17` | output_mismatch | 648/654 |
| `array-v7__fp9` | output_mismatch | 640/654 |
| `array-v8__fp13` | output_mismatch | 648/654 |
| `array-v8__fp14` | output_mismatch | 640/654 |
| `array-v8__fp17` | output_mismatch | 648/654 |
| `array-v8__fp9` | output_mismatch | 640/654 |
| `flash-v8__fp9` | ruffle_matched | 37/41 |
| `getvariable-v5__fp9` | output_mismatch | 55/58 |
| `getvariable-v6__fp9` | output_mismatch | 61/64 |
| `getvariable-v7__fp9` | output_mismatch | 61/64 |
| `getvariable-v8__fp9` | output_mismatch | 61/64 |
| `ops-v5__fp9` | ruffle_matched | 248/260 |
| `ops-v6__fp9` | ruffle_matched | 248/260 |
| `ops-v7__fp9` | ruffle_matched | 250/262 |
| `setProperty-v5__fp9` | ruffle_matched | 46/52 |
| `setProperty-v6__fp9` | ruffle_matched | 46/52 |
| `setProperty-v7__fp9` | ruffle_matched | 46/52 |
| `setProperty-v8__fp9` | ruffle_matched | 46/52 |
