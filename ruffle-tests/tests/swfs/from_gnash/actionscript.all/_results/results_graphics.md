# Ruffle Test Results (Unfiltered)

**Date**: 2026-11-29 06:02 UTC

**Git SHA**: `e67d069f45`

**Run Duration**: 37m 42s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **197** (53.1%) |
| Ruffle-matched | 112 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **309** (83.3%) |
| Failing | 62 |
| Total expected lines | 124052 |
| Matching lines | 79616 (64.2%) |
| Mismatched lines | 44436 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 62 | 100.0% |

## Passing Tests

**197 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `Accessibility-v5` | 15 | 2.4s |  |
| 2 | `Accessibility-v6` | 19 | 2.4s |  |
| 3 | `Accessibility-v7` | 19 | 2.1s |  |
| 4 | `Accessibility-v8` | 19 | 1.8s |  |
| 5 | `AsBroadcaster-v5` | 11 | 2.3s |  |
| 6 | `AsBroadcaster-v6` | 121 | 4.6s |  |
| 7 | `AsBroadcaster-v7` | 121 | 4.4s |  |
| 8 | `AsBroadcaster-v8` | 121 | 2.0s |  |
| 9 | `BitmapData-v5` | 7 | 2.3s |  |
| 10 | `BitmapData-v6` | 7 | 26.4s |  |
| 11 | `BitmapData-v7` | 7 | 2.9s |  |
| 12 | `Boolean-v5` | 38 | 3.9s |  |
| 13 | `Boolean-v6` | 38 | 3.3s |  |
| 14 | `Boolean-v7` | 38 | 3.9s |  |
| 15 | `Boolean-v8` | 38 | 2.8s |  |
| 16 | `Camera-v5` | 7 | 3.3s |  |
| 17 | `Color-v5` | 140 | 6.9s |  |
| 18 | `Color-v6` | 171 | 8.0s |  |
| 19 | `Color-v7` | 161 | 27.1s |  |
| 20 | `Color-v8` | 161 | 2.5s |  |
| 21 | `ColorTransform-v5` | 7 | 2.9s |  |
| 22 | `ColorTransform-v6` | 7 | 1.4s |  |
| 23 | `ColorTransform-v7` | 7 | 2.6s |  |
| 24 | `ColorTransform-v8` | 55 | 4.1s |  |
| 25 | `ContextMenu-v5` | 7 | 3.0s |  |
| 26 | `ContextMenu-v6` | 7 | 1.4s |  |
| 27 | `ContextMenu-v7` | 131 | 5.8s |  |
| 28 | `ContextMenu-v8` | 131 | 2.5s |  |
| 29 | `Error-v5` | 28 | 2.7s |  |
| 30 | `Error-v6` | 31 | 2.7s |  |
| 31 | `Error-v7` | 31 | 2.4s |  |
| 32 | `Error-v8` | 31 | 1.9s |  |
| 33 | `ExternalInterface-v5` | 7 | 2.3s |  |
| 34 | `ExternalInterface-v6` | 55 | 3.0s |  |
| 35 | `ExternalInterface-v7` | 55 | 2.7s |  |
| 36 | `ExternalInterface-v8` | 118 | 4.6s |  |
| 37 | `Function-v6` | 271 | 9.1s |  |
| 38 | `Function-v7` | 272 | 9.4s |  |
| 39 | `Function-v8` | 272 | 3.1s |  |
| 40 | `Global-v5` | 172 | 6.5s |  |
| 41 | `Global-v6` | 210 | 7.8s |  |
| 42 | `Global-v7` | 182 | 7.0s |  |
| 43 | `Global-v8` | 169 | 6.5s |  |
| 44 | `HitTest-v6` | 88 | 4.8s |  |
| 45 | `HitTest-v7` | 88 | 22.5s |  |
| 46 | `Instance-v5` | 52 | 2.9s |  |
| 47 | `Instance-v6` | 52 | 1.9s |  |
| 48 | `Instance-v7` | 52 | 2.7s |  |
| 49 | `Instance-v8` | 52 | 1.9s |  |
| 50 | `Key-v5` | 51 | 2.9s |  |
| 51 | `Key-v6` | 55 | 2.9s |  |
| 52 | `Key-v7` | 55 | 2.7s |  |
| 53 | `Key-v8` | 55 | 20.7s |  |
| 54 | `LoadVars-v5` | 8 | 2.2s |  |
| 55 | `LoadVars-v6` | 152 | 4.7s |  |
| 56 | `LoadVars-v7` | 152 | 4.5s |  |
| 57 | `LoadVars-v8` | 152 | 2.5s |  |
| 58 | `LocalConnection-v5` | 7 | 2.2s |  |
| 59 | `LocalConnection-v6` | 58 | 3.0s |  |
| 60 | `LocalConnection-v7` | 58 | 2.8s |  |
| 61 | `LocalConnection-v8` | 58 | 1.8s |  |
| 62 | `Matrix-v5` | 7 | 20.6s |  |
| 63 | `Matrix-v6` | 168 | 6.3s |  |
| 64 | `Matrix-v7` | 168 | 6.5s |  |
| 65 | `Matrix-v8` | 168 | 2.0s |  |
| 66 | `Microphone-v5` | 6 | 2.2s |  |
| 67 | `Mouse-v5` | 13 | 2.3s |  |
| 68 | `Mouse-v6` | 21 | 2.4s |  |
| 69 | `Mouse-v7` | 21 | 2.2s |  |
| 70 | `Mouse-v8` | 21 | 1.8s |  |
| 71 | `MovieClip-v5` | 363 | 11.4s |  |
| 72 | `MovieClip-v6` | 936 | 53.5s |  |
| 73 | `MovieClip-v7` | 969 | 40.0s |  |
| 74 | `MovieClip-v8` | 1087 | 56.4s |  |
| 75 | `MovieClipLoader-v5` | 6 | 2.5s |  |
| 76 | `MovieClipLoader-v6` | 6 | 1.2s |  |
| 77 | `NetConnection-v5` | 7 | 2.4s |  |
| 78 | `NetStream-v5` | 6 | 2.4s |  |
| 79 | `NetStream-v6` | 80 | 3.8s |  |
| 80 | `NetStream-v7` | 80 | 3.5s |  |
| 81 | `NetStream-v8` | 80 | 21.2s |  |
| 82 | `Number-v5` | 244 | 7.1s |  |
| 83 | `Number-v6` | 239 | 6.9s |  |
| 84 | `Number-v7` | 237 | 6.9s |  |
| 85 | `Number-v8` | 237 | 1.9s |  |
| 86 | `Object-v5` | 145 | 4.7s |  |
| 87 | `Object-v5__fp18` | 145 | 1.6s |  |
| 88 | `Object-v6` | 333 | 9.9s |  |
| 89 | `Object-v6__fp18` | 333 | 1.6s |  |
| 90 | `Object-v7` | 333 | 14.6s |  |
| 91 | `Object-v7__fp18` | 333 | 2.2s |  |
| 92 | `Object-v8` | 333 | 3.3s |  |
| 93 | `Object-v8__fp18` | 333 | 2.2s |  |
| 94 | `Point-v5` | 7 | 3.0s |  |
| 95 | `Point-v6` | 7 | 1.5s |  |
| 96 | `Point-v7` | 7 | 2.7s |  |
| 97 | `Point-v8` | 193 | 33.8s |  |
| 98 | `Random-v5` | 30 | 3.6s |  |
| 99 | `Random-v6` | 30 | 1.5s |  |
| 100 | `Random-v7` | 30 | 3.2s |  |
| 101 | `Random-v8` | 30 | 2.7s |  |
| 102 | `Rectangle-v5` | 7 | 3.1s |  |
| 103 | `Rectangle-v6` | 7 | 2.2s |  |
| 104 | `Rectangle-v7` | 7 | 3.0s |  |
| 105 | `Rectangle-v8` | 166 | 8.4s |  |
| 106 | `Selection-v5` | 21 | 3.4s |  |
| 107 | `Selection-v6` | 125 | 6.6s |  |
| 108 | `Selection-v7` | 125 | 6.2s |  |
| 109 | `Selection-v8` | 125 | 30.9s |  |
| 110 | `Sound-v5` | 100 | 6.5s |  |
| 111 | `Sound-v6` | 121 | 7.0s |  |
| 112 | `Sound-v7` | 121 | 6.4s |  |
| 113 | `Sound-v8` | 121 | 3.0s |  |
| 114 | `Stage-v5` | 38 | 3.7s |  |
| 115 | `String-v6` | 377 | 15.0s |  |
| 116 | `String-v7` | 377 | 14.5s |  |
| 117 | `String-v8` | 377 | 2.2s |  |
| 118 | `System-v5` | 67 | 3.3s |  |
| 119 | `System-v6` | 100 | 3.9s |  |
| 120 | `System-v7` | 101 | 3.9s |  |
| 121 | `System-v8` | 101 | 1.9s |  |
| 122 | `TextField-v5` | 12 | 2.4s |  |
| 123 | `TextFieldHTML-v5` | 6 | 2.2s |  |
| 124 | `TextFieldHTML-v6` | 37 | 2.8s |  |
| 125 | `TextFieldHTML-v7` | 37 | 2.5s |  |
| 126 | `TextFieldHTML-v8` | 37 | 1.9s |  |
| 127 | `TextFormat-v5` | 128 | 4.8s |  |
| 128 | `TextFormat-v6` | 128 | 1.2s |  |
| 129 | `TextSnapshot-v5` | 7 | 21.2s |  |
| 130 | `TextSnapshot-v6` | 173 | 7.2s |  |
| 131 | `TextSnapshot-v7` | 173 | 6.9s |  |
| 132 | `TextSnapshot-v8` | 173 | 2.0s |  |
| 133 | `Transform-v5` | 7 | 2.3s |  |
| 134 | `Transform-v6` | 7 | 1.9s |  |
| 135 | `Transform-v7` | 7 | 2.0s |  |
| 136 | `Try-v5` | 20 | 3.1s |  |
| 137 | `Try-v6` | 20 | 1.2s |  |
| 138 | `Try-v7` | 20 | 2.9s |  |
| 139 | `Try-v8` | 20 | 22.0s |  |
| 140 | `Video-v5` | 7 | 2.3s |  |
| 141 | `Video-v6` | 85 | 3.4s |  |
| 142 | `Video-v7` | 85 | 3.2s |  |
| 143 | `Video-v8` | 85 | 1.9s |  |
| 144 | `XML-v6` | 486 | 13.6s |  |
| 145 | `XML-v7` | 486 | 13.6s |  |
| 146 | `XMLNode-v5` | 207 | 6.8s |  |
| 147 | `XMLNode-v6` | 207 | 6.8s |  |
| 148 | `XMLNode-v7` | 207 | 6.0s |  |
| 149 | `XMLNode-v8` | 207 | 1.9s |  |
| 150 | `XMLSocket-v5` | 35 | 21.0s |  |
| 151 | `XMLSocket-v6` | 35 | 2.8s |  |
| 152 | `XMLSocket-v7` | 35 | 2.5s |  |
| 153 | `XMLSocket-v8` | 35 | 2.0s |  |
| 154 | `argstest-v5` | 4 | 2.4s |  |
| 155 | `case-v5` | 39 | 2.8s |  |
| 156 | `case-v6` | 73 | 3.5s |  |
| 157 | `case-v7` | 67 | 3.4s |  |
| 158 | `case-v8` | 67 | 1.9s |  |
| 159 | `delete-v5` | 61 | 3.1s |  |
| 160 | `delete-v6` | 61 | 2.7s |  |
| 161 | `delete-v7` | 61 | 2.8s |  |
| 162 | `delete-v8` | 61 | 2.0s |  |
| 163 | `enumerate-v5` | 6 | 20.8s |  |
| 164 | `enumerate-v6` | 49 | 3.1s |  |
| 165 | `enumerate-v7` | 49 | 2.8s |  |
| 166 | `enumerate-v8` | 49 | 1.9s |  |
| 167 | `flash-v5` | 10 | 1.4s |  |
| 168 | `flash-v6` | 10 | 1.5s |  |
| 169 | `flash-v7` | 10 | 1.4s |  |
| 170 | `flash-v8` | 41 | 2.4s |  |
| 171 | `getvariable-v5` | 58 | 1.8s |  |
| 172 | `getvariable-v6` | 64 | 2.0s |  |
| 173 | `getvariable-v7` | 64 | 2.2s |  |
| 174 | `getvariable-v8` | 64 | 2.2s |  |
| 175 | `ops-v5` | 260 | 10.8s |  |
| 176 | `ops-v6` | 260 | 10.3s |  |
| 177 | `ops-v7` | 262 | 11.2s |  |
| 178 | `ops-v8` | 262 | 2.5s |  |
| 179 | `setProperty-v5` | 52 | 29.0s |  |
| 180 | `setProperty-v6` | 52 | 4.7s |  |
| 181 | `setProperty-v7` | 52 | 4.3s |  |
| 182 | `setProperty-v8` | 52 | 2.8s |  |
| 183 | `swap-v5` | 7 | 3.5s |  |
| 184 | `swap-v6` | 7 | 1.7s |  |
| 185 | `swap-v7` | 7 | 3.2s |  |
| 186 | `swap-v8` | 7 | 2.9s |  |
| 187 | `targetPath-v5` | 12 | 21.5s |  |
| 188 | `targetPath-v6` | 23 | 2.5s |  |
| 189 | `targetPath-v7` | 23 | 2.2s |  |
| 190 | `targetPath-v8` | 23 | 1.9s |  |
| 191 | `toString_valueOf-v6` | 155 | 0.9s |  |
| 192 | `toString_valueOf-v7` | 155 | 0.9s |  |
| 193 | `toString_valueOf-v8` | 155 | 0.9s |  |
| 194 | `with-v5` | 49 | 0.9s |  |
| 195 | `with-v6` | 107 | 0.9s |  |
| 196 | `with-v7` | 107 | 1.0s |  |
| 197 | `with-v8` | 107 | 0.9s |  |

## Ruffle-Matched Tests

**112 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `ASnative-v5` | 34 | 35 | 23.0s |  |
| 2 | `ASnative-v6` | 39 | 40 | 5.0s |  |
| 3 | `ASnative-v7` | 39 | 40 | 4.8s |  |
| 4 | `ASnative-v8` | 39 | 40 | 2.0s |  |
| 5 | `BitmapData-v8` | 8 | 8 | 49.4s |  |
| 6 | `Camera-v6` | 57 | 57 | 5.5s |  |
| 7 | `Camera-v7` | 57 | 57 | 5.2s |  |
| 8 | `Camera-v8` | 57 | 57 | 2.9s |  |
| 9 | `Date-v5` | 6 | 7 | 14.3s |  |
| 10 | `Date-v5__fp9` | 11 | 12 | 2.5s |  |
| 11 | `Date-v6` | 6 | 6 | 15.8s |  |
| 12 | `Date-v6__fp9` | 11 | 11 | 32.1s |  |
| 13 | `Date-v7` | 6 | 6 | 14.1s |  |
| 14 | `Date-v7__fp9` | 11 | 11 | 1.8s |  |
| 15 | `Date-v8` | 6 | 6 | 2.2s |  |
| 16 | `Date-v8__fp9` | 11 | 11 | 1.8s |  |
| 17 | `Function-v5` | 4 | 25 | 25.1s |  |
| 18 | `Function-v5__fp13` | 4 | 25 | 1.8s |  |
| 19 | `Global-v5__fp10` | 1 | 4 | 1.7s |  |
| 20 | `Global-v5__fp9` | 2 | 5 | 1.7s |  |
| 21 | `HitTest-v8` | 3 | 9 | 4.0s |  |
| 22 | `Inheritance-v5` | 1 | 17 | 4.1s |  |
| 23 | `Inheritance-v6` | 9 | 13 | 5.6s |  |
| 24 | `Inheritance-v7` | 5 | 7 | 5.8s |  |
| 25 | `Inheritance-v8` | 5 | 7 | 2.3s |  |
| 26 | `Math-v5` | 5 | 5 | 11.0s |  |
| 27 | `Math-v6` | 5 | 5 | 1.2s |  |
| 28 | `Math-v7` | 5 | 5 | 11.8s |  |
| 29 | `Math-v8` | 5 | 5 | 2.0s |  |
| 30 | `Microphone-v6` | 31 | 31 | 3.4s |  |
| 31 | `Microphone-v7` | 31 | 31 | 3.2s |  |
| 32 | `Microphone-v8` | 31 | 31 | 1.9s |  |
| 33 | `MovieClip-v6__fp10` | 3 | 61 | 2.2s |  |
| 34 | `MovieClip-v6__fp14` | 3 | 61 | 2.2s |  |
| 35 | `MovieClip-v6__fp19` | 636 | 641 | 2.1s |  |
| 36 | `MovieClip-v6__fp9` | 2 | 62 | 2.2s |  |
| 37 | `MovieClip-v7__fp10` | 3 | 65 | 2.1s |  |
| 38 | `MovieClip-v7__fp14` | 3 | 65 | 2.1s |  |
| 39 | `MovieClip-v7__fp19` | 663 | 668 | 63.3s |  |
| 40 | `MovieClip-v7__fp9` | 2 | 66 | 2.1s |  |
| 41 | `MovieClip-v8__fp10` | 3 | 69 | 2.2s |  |
| 42 | `MovieClip-v8__fp14` | 3 | 69 | 2.2s |  |
| 43 | `MovieClip-v8__fp19` | 781 | 786 | 2.3s |  |
| 44 | `MovieClip-v8__fp9` | 10 | 72 | 2.2s |  |
| 45 | `MovieClipLoader-v7` | 118 | 118 | 23.5s |  |
| 46 | `MovieClipLoader-v8` | 118 | 118 | 2.9s |  |
| 47 | `NetConnection-v6` | 4 | 49 | 5.1s |  |
| 48 | `NetConnection-v6__fp9` | 7 | 50 | 1.7s |  |
| 49 | `NetConnection-v7` | 4 | 45 | 5.1s |  |
| 50 | `NetConnection-v7__fp9` | 7 | 46 | 1.8s |  |
| 51 | `NetConnection-v8` | 4 | 45 | 2.1s |  |
| 52 | `NetConnection-v8__fp9` | 7 | 46 | 1.8s |  |
| 53 | `Object-v5__fp19` | 5 | 7 | 1.6s |  |
| 54 | `Object-v5__fp9` | 5 | 7 | 1.6s |  |
| 55 | `Object-v6__fp19` | 5 | 24 | 1.6s |  |
| 56 | `Object-v6__fp9` | 5 | 24 | 37.7s |  |
| 57 | `Object-v7__fp19` | 5 | 15 | 2.3s |  |
| 58 | `Object-v7__fp9` | 5 | 15 | 2.3s |  |
| 59 | `Object-v8__fp19` | 5 | 15 | 2.3s |  |
| 60 | `Object-v8__fp9` | 5 | 15 | 2.2s |  |
| 61 | `Stage-v6` | 14 | 14 | 4.2s |  |
| 62 | `Stage-v6__fp10` | 13 | 13 | 2.2s |  |
| 63 | `Stage-v6__fp9` | 12 | 12 | 2.2s |  |
| 64 | `Stage-v7` | 14 | 14 | 4.1s |  |
| 65 | `Stage-v7__fp10` | 13 | 13 | 2.2s |  |
| 66 | `Stage-v7__fp9` | 12 | 12 | 2.2s |  |
| 67 | `Stage-v8` | 14 | 14 | 21.6s |  |
| 68 | `Stage-v8__fp10` | 13 | 13 | 1.6s |  |
| 69 | `Stage-v8__fp9` | 12 | 12 | 1.6s |  |
| 70 | `String-v5` | 8 | 21 | 14.1s |  |
| 71 | `TextField-v6` | 15 | 57 | 38.7s |  |
| 72 | `TextField-v6__fp13` | 15 | 57 | 1.9s |  |
| 73 | `TextField-v6__fp14` | 17 | 59 | 1.9s |  |
| 74 | `TextField-v6__fp16` | 17 | 59 | 1.9s |  |
| 75 | `TextField-v6__fp9` | 17 | 59 | 1.9s |  |
| 76 | `TextField-v7` | 15 | 73 | 21.5s |  |
| 77 | `TextField-v7__fp13` | 15 | 73 | 1.9s |  |
| 78 | `TextField-v7__fp14` | 17 | 75 | 1.9s |  |
| 79 | `TextField-v7__fp16` | 17 | 75 | 1.9s |  |
| 80 | `TextField-v7__fp9` | 17 | 75 | 1.9s |  |
| 81 | `TextField-v8` | 14 | 72 | 21.6s |  |
| 82 | `TextField-v8__fp13` | 14 | 72 | 1.9s |  |
| 83 | `TextField-v8__fp14` | 16 | 74 | 40.7s |  |
| 84 | `TextField-v8__fp16` | 16 | 74 | 1.8s |  |
| 85 | `TextField-v8__fp9` | 16 | 74 | 1.9s |  |
| 86 | `TextFormat-v7` | 38 | 38 | 6.3s |  |
| 87 | `TextFormat-v8` | 36 | 36 | 6.3s |  |
| 88 | `TextFormat-v8__fp9` | 36 | 36 | 1.7s |  |
| 89 | `Transform-v8` | 7 | 7 | 4.8s |  |
| 90 | `Transform-v8__fp9` | 7 | 7 | 1.7s |  |
| 91 | `XML-v5` | 9 | 79 | 12.1s |  |
| 92 | `XML-v8` | 21 | 116 | 4.4s |  |
| 93 | `XMLNode-v5__fp10` | 21 | 41 | 1.6s |  |
| 94 | `XMLNode-v5__fp9` | 22 | 41 | 1.6s |  |
| 95 | `XMLNode-v6__fp10` | 21 | 41 | 1.6s |  |
| 96 | `XMLNode-v6__fp9` | 22 | 41 | 1.6s |  |
| 97 | `XMLNode-v7__fp10` | 21 | 41 | 1.1s |  |
| 98 | `XMLNode-v7__fp9` | 22 | 41 | 1.1s |  |
| 99 | `XMLNode-v8__fp9` | 3 | 22 | 1.6s |  |
| 100 | `array-v5` | 5 | 17 | 45.4s |  |
| 101 | `array-v6` | 6 | 25 | 30.1s |  |
| 102 | `array-v7` | 5 | 23 | 31.2s |  |
| 103 | `array-v8` | 5 | 23 | 3.6s |  |
| 104 | `flash-v8__fp9` | 4 | 5 | 1.6s |  |
| 105 | `ops-v5__fp9` | 12 | 19 | 2.3s |  |
| 106 | `ops-v6__fp9` | 12 | 21 | 2.3s |  |
| 107 | `ops-v7__fp9` | 12 | 21 | 2.2s |  |
| 108 | `setProperty-v5__fp9` | 6 | 49 | 2.5s |  |
| 109 | `setProperty-v6__fp9` | 6 | 49 | 2.5s |  |
| 110 | `setProperty-v7__fp9` | 6 | 49 | 2.5s |  |
| 111 | `setProperty-v8__fp9` | 6 | 49 | 2.6s |  |
| 112 | `toString_valueOf-v5` | 12 | 34 | 1.0s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**43 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `MovieClip-v8__fp13` | 99.5% | 1082 | 1087 | 5 |  |
| 2 | `MovieClip-v8__fp16` | 99.5% | 1082 | 1087 | 5 |  |
| 3 | `MovieClip-v8__fp21` | 99.5% | 1082 | 1087 | 5 |  |
| 4 | `MovieClip-v7__fp13` | 99.5% | 964 | 969 | 5 |  |
| 5 | `MovieClip-v7__fp16` | 99.5% | 964 | 969 | 5 |  |
| 6 | `MovieClip-v7__fp21` | 99.5% | 964 | 969 | 5 |  |
| 7 | `MovieClip-v6__fp13` | 99.5% | 931 | 936 | 5 |  |
| 8 | `MovieClip-v6__fp16` | 99.5% | 931 | 936 | 5 |  |
| 9 | `MovieClip-v6__fp21` | 99.5% | 931 | 936 | 5 |  |
| 10 | `array-v7__fp13` | 99.1% | 648 | 654 | 6 |  |
| 11 | `array-v7__fp17` | 99.1% | 648 | 654 | 6 |  |
| 12 | `array-v8__fp13` | 99.1% | 648 | 654 | 6 |  |
| 13 | `array-v8__fp17` | 99.1% | 648 | 654 | 6 |  |
| 14 | `array-v6__fp13` | 98.9% | 637 | 644 | 7 |  |
| 15 | `array-v6__fp17` | 98.9% | 637 | 644 | 7 |  |
| 16 | `Function-v7__fp13` | 98.9% | 269 | 272 | 3 |  |
| 17 | `Function-v7__fp18` | 98.9% | 269 | 272 | 3 |  |
| 18 | `Function-v8__fp13` | 98.9% | 269 | 272 | 3 |  |
| 19 | `Function-v8__fp18` | 98.9% | 269 | 272 | 3 |  |
| 20 | `Function-v6__fp13` | 98.9% | 268 | 271 | 3 |  |
| 21 | `Function-v6__fp18` | 98.9% | 268 | 271 | 3 |  |
| 22 | `XML-v6__fp9` | 98.4% | 478 | 486 | 8 |  |
| 23 | `XML-v7__fp9` | 98.4% | 478 | 486 | 8 |  |
| 24 | `array-v7__fp14` | 97.9% | 640 | 654 | 14 |  |
| 25 | `array-v7__fp9` | 97.9% | 640 | 654 | 14 |  |
| 26 | `array-v8__fp14` | 97.9% | 640 | 654 | 14 |  |
| 27 | `array-v8__fp9` | 97.9% | 640 | 654 | 14 |  |
| 28 | `array-v6__fp14` | 97.7% | 629 | 644 | 15 |  |
| 29 | `array-v6__fp9` | 97.7% | 629 | 644 | 15 |  |
| 30 | `Function-v7__fp14` | 96.7% | 263 | 272 | 9 |  |
| 31 | `Function-v7__fp9` | 96.7% | 263 | 272 | 9 |  |
| 32 | `Function-v8__fp14` | 96.7% | 263 | 272 | 9 |  |
| 33 | `Function-v8__fp9` | 96.7% | 263 | 272 | 9 |  |
| 34 | `Function-v6__fp14` | 96.7% | 262 | 271 | 9 |  |
| 35 | `Function-v6__fp9` | 96.7% | 262 | 271 | 9 |  |
| 36 | `XML-v5__fp9` | 96.7% | 434 | 449 | 15 |  |
| 37 | `getvariable-v6__fp9` | 95.3% | 61 | 64 | 3 |  |
| 38 | `getvariable-v7__fp9` | 95.3% | 61 | 64 | 3 |  |
| 39 | `getvariable-v8__fp9` | 95.3% | 61 | 64 | 3 |  |
| 40 | `getvariable-v5__fp9` | 94.8% | 55 | 58 | 3 |  |
| 41 | `XML-v8__fp9` | 94.2% | 458 | 486 | 28 |  |
| 42 | `Function-v5__fp14` | 93.7% | 148 | 158 | 10 |  |
| 43 | `Function-v5__fp9` | 93.7% | 148 | 158 | 10 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**62 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `MovieClip-v8__fp13` | 99.5% | 1082/1087 | 1087 | 1087 |  |
| 2 | `MovieClip-v8__fp16` | 99.5% | 1082/1087 | 1087 | 1087 |  |
| 3 | `MovieClip-v8__fp21` | 99.5% | 1082/1087 | 1087 | 1087 |  |
| 4 | `MovieClip-v7__fp13` | 99.5% | 964/969 | 969 | 969 |  |
| 5 | `MovieClip-v7__fp16` | 99.5% | 964/969 | 969 | 969 |  |
| 6 | `MovieClip-v7__fp21` | 99.5% | 964/969 | 969 | 969 |  |
| 7 | `MovieClip-v6__fp13` | 99.5% | 931/936 | 936 | 936 |  |
| 8 | `MovieClip-v6__fp16` | 99.5% | 931/936 | 936 | 936 |  |
| 9 | `MovieClip-v6__fp21` | 99.5% | 931/936 | 936 | 936 |  |
| 10 | `array-v7__fp13` | 99.1% | 648/654 | 654 | 654 |  |
| 11 | `array-v7__fp17` | 99.1% | 648/654 | 654 | 654 |  |
| 12 | `array-v8__fp13` | 99.1% | 648/654 | 654 | 654 |  |
| 13 | `array-v8__fp17` | 99.1% | 648/654 | 654 | 654 |  |
| 14 | `array-v6__fp13` | 98.9% | 637/644 | 644 | 644 |  |
| 15 | `array-v6__fp17` | 98.9% | 637/644 | 644 | 644 |  |
| 16 | `Function-v7__fp13` | 98.9% | 269/272 | 272 | 272 |  |
| 17 | `Function-v7__fp18` | 98.9% | 269/272 | 272 | 272 |  |
| 18 | `Function-v8__fp13` | 98.9% | 269/272 | 272 | 272 |  |
| 19 | `Function-v8__fp18` | 98.9% | 269/272 | 272 | 272 |  |
| 20 | `Function-v6__fp13` | 98.9% | 268/271 | 271 | 271 |  |
| 21 | `Function-v6__fp18` | 98.9% | 268/271 | 271 | 271 |  |
| 22 | `XML-v6__fp9` | 98.4% | 478/486 | 486 | 486 |  |
| 23 | `XML-v7__fp9` | 98.4% | 478/486 | 486 | 486 |  |
| 24 | `array-v7__fp14` | 97.9% | 640/654 | 654 | 654 |  |
| 25 | `array-v7__fp9` | 97.9% | 640/654 | 654 | 654 |  |
| 26 | `array-v8__fp14` | 97.9% | 640/654 | 654 | 654 |  |
| 27 | `array-v8__fp9` | 97.9% | 640/654 | 654 | 654 |  |
| 28 | `array-v6__fp14` | 97.7% | 629/644 | 644 | 644 |  |
| 29 | `array-v6__fp9` | 97.7% | 629/644 | 644 | 644 |  |
| 30 | `Function-v7__fp14` | 96.7% | 263/272 | 272 | 272 |  |
| 31 | `Function-v7__fp9` | 96.7% | 263/272 | 272 | 272 |  |
| 32 | `Function-v8__fp14` | 96.7% | 263/272 | 272 | 272 |  |
| 33 | `Function-v8__fp9` | 96.7% | 263/272 | 272 | 272 |  |
| 34 | `Function-v6__fp14` | 96.7% | 262/271 | 271 | 271 |  |
| 35 | `Function-v6__fp9` | 96.7% | 262/271 | 271 | 271 |  |
| 36 | `XML-v5__fp9` | 96.7% | 434/449 | 449 | 449 |  |
| 37 | `getvariable-v6__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 38 | `getvariable-v7__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 39 | `getvariable-v8__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 40 | `getvariable-v5__fp9` | 94.8% | 55/58 | 58 | 58 |  |
| 41 | `XML-v8__fp9` | 94.2% | 458/486 | 486 | 465 |  |
| 42 | `Function-v5__fp14` | 93.7% | 148/158 | 158 | 158 |  |
| 43 | `Function-v5__fp9` | 93.7% | 148/158 | 158 | 158 |  |
| 44 | `argstest-v7__fp13` | 3.1% | 101/3307 | 3307 | 2060 |  |
| 45 | `argstest-v7__fp18` | 3.1% | 101/3307 | 3307 | 2060 |  |
| 46 | `argstest-v6__fp9` | 3.0% | 100/3307 | 3307 | 2114 |  |
| 47 | `argstest-v7__fp10` | 2.9% | 95/3307 | 3307 | 2058 |  |
| 48 | `argstest-v6__fp11` | 2.8% | 94/3307 | 3307 | 2231 |  |
| 49 | `argstest-v6__fp14` | 2.8% | 94/3307 | 3307 | 2231 |  |
| 50 | `argstest-v6__fp10` | 2.7% | 89/3307 | 3307 | 2184 |  |
| 51 | `argstest-v7__fp11` | 2.5% | 83/3307 | 3307 | 2102 |  |
| 52 | `argstest-v7__fp14` | 2.5% | 83/3307 | 3307 | 2102 |  |
| 53 | `argstest-v6__fp13` | 2.3% | 77/3307 | 3307 | 2191 |  |
| 54 | `argstest-v6__fp18` | 2.3% | 77/3307 | 3307 | 2191 |  |
| 55 | `argstest-v6` | 2.3% | 75/3307 | 3307 | 2192 |  |
| 56 | `argstest-v7` | 2.1% | 71/3307 | 3307 | 2061 |  |
| 57 | `argstest-v8` | 2.0% | 72/3659 | 3659 | 2434 |  |
| 58 | `argstest-v8__fp13` | 1.6% | 60/3659 | 3659 | 2433 |  |
| 59 | `argstest-v8__fp18` | 1.6% | 60/3659 | 3659 | 2433 |  |
| 60 | `argstest-v7__fp9` | 1.5% | 51/3307 | 3307 | 1996 |  |
| 61 | `argstest-v8__fp11` | 1.1% | 42/3659 | 3659 | 2479 |  |
| 62 | `argstest-v8__fp14` | 1.1% | 42/3659 | 3659 | 2479 |  |
