# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 03:00 UTC

**Git SHA**: `2ef4a2be87`

**Run Duration**: 33m 31s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **244** (65.8%) |
| Ruffle-matched | 68 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **312** (84.1%) |
| Failing | 59 |
| Total expected lines | 124051 |
| Matching lines | 90449 (72.9%) |
| Mismatched lines | 33602 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 59 | 100.0% |

## Passing Tests

**244 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `ASnative-v5` | 107 | 22.6s |  |
| 2 | `ASnative-v6` | 110 | 4.6s |  |
| 3 | `ASnative-v7` | 110 | 4.3s |  |
| 4 | `ASnative-v8` | 110 | 1.5s |  |
| 5 | `Accessibility-v5` | 15 | 1.8s |  |
| 6 | `Accessibility-v6` | 19 | 1.9s |  |
| 7 | `Accessibility-v7` | 19 | 1.7s |  |
| 8 | `Accessibility-v8` | 19 | 1.4s |  |
| 9 | `AsBroadcaster-v5` | 11 | 1.8s |  |
| 10 | `AsBroadcaster-v6` | 121 | 4.2s |  |
| 11 | `AsBroadcaster-v7` | 121 | 3.9s |  |
| 12 | `AsBroadcaster-v8` | 121 | 1.4s |  |
| 13 | `BitmapData-v5` | 7 | 1.8s |  |
| 14 | `BitmapData-v6` | 7 | 28.9s |  |
| 15 | `BitmapData-v7` | 7 | 1.9s |  |
| 16 | `BitmapData-v8` | 417 | 50.1s |  |
| 17 | `Boolean-v5` | 38 | 2.9s |  |
| 18 | `Boolean-v6` | 38 | 2.2s |  |
| 19 | `Boolean-v7` | 38 | 3.0s |  |
| 20 | `Boolean-v8` | 38 | 1.7s |  |
| 21 | `Camera-v5` | 7 | 2.3s |  |
| 22 | `Camera-v6` | 90 | 4.5s |  |
| 23 | `Camera-v7` | 90 | 4.0s |  |
| 24 | `Camera-v8` | 90 | 1.7s |  |
| 25 | `Color-v5` | 140 | 5.9s |  |
| 26 | `Color-v6` | 171 | 6.9s |  |
| 27 | `Color-v7` | 161 | 4.8s |  |
| 28 | `Color-v8` | 161 | 1.3s |  |
| 29 | `ColorTransform-v5` | 7 | 1.7s |  |
| 30 | `ColorTransform-v6` | 7 | 0.5s |  |
| 31 | `ColorTransform-v7` | 7 | 1.3s |  |
| 32 | `ColorTransform-v8` | 55 | 2.6s |  |
| 33 | `ContextMenu-v5` | 7 | 1.7s |  |
| 34 | `ContextMenu-v6` | 7 | 0.5s |  |
| 35 | `ContextMenu-v7` | 131 | 3.7s |  |
| 36 | `ContextMenu-v8` | 131 | 1.2s |  |
| 37 | `Date-v5` | 315 | 11.2s |  |
| 38 | `Date-v6` | 357 | 12.1s |  |
| 39 | `Date-v7` | 357 | 14.1s |  |
| 40 | `Date-v8` | 357 | 1.7s |  |
| 41 | `Error-v5` | 28 | 2.2s |  |
| 42 | `Error-v6` | 31 | 2.5s |  |
| 43 | `Error-v7` | 31 | 1.9s |  |
| 44 | `Error-v8` | 31 | 1.3s |  |
| 45 | `ExternalInterface-v5` | 7 | 2.0s |  |
| 46 | `ExternalInterface-v6` | 55 | 2.6s |  |
| 47 | `ExternalInterface-v7` | 55 | 2.2s |  |
| 48 | `ExternalInterface-v8` | 118 | 4.4s |  |
| 49 | `Function-v5` | 158 | 26.8s |  |
| 50 | `Function-v5__fp13` | 158 | 1.2s |  |
| 51 | `Function-v6` | 271 | 9.4s |  |
| 52 | `Function-v7` | 272 | 9.8s |  |
| 53 | `Function-v8` | 272 | 2.5s |  |
| 54 | `Global-v5` | 172 | 6.7s |  |
| 55 | `Global-v6` | 210 | 7.5s |  |
| 56 | `Global-v7` | 182 | 6.7s |  |
| 57 | `Global-v8` | 169 | 6.1s |  |
| 58 | `HitTest-v6` | 88 | 4.3s |  |
| 59 | `HitTest-v7` | 88 | 5.4s |  |
| 60 | `HitTest-v8` | 88 | 4.8s |  |
| 61 | `Instance-v5` | 52 | 3.2s |  |
| 62 | `Instance-v6` | 52 | 1.8s |  |
| 63 | `Instance-v7` | 52 | 2.9s |  |
| 64 | `Instance-v8` | 52 | 1.6s |  |
| 65 | `Key-v5` | 51 | 3.1s |  |
| 66 | `Key-v6` | 55 | 3.0s |  |
| 67 | `Key-v7` | 55 | 2.9s |  |
| 68 | `Key-v8` | 55 | 3.7s |  |
| 69 | `LoadVars-v5` | 8 | 2.7s |  |
| 70 | `LoadVars-v6` | 152 | 6.5s |  |
| 71 | `LoadVars-v7` | 152 | 6.1s |  |
| 72 | `LoadVars-v8` | 152 | 2.9s |  |
| 73 | `LocalConnection-v5` | 7 | 2.6s |  |
| 74 | `LocalConnection-v6` | 58 | 4.0s |  |
| 75 | `LocalConnection-v7` | 58 | 3.5s |  |
| 76 | `LocalConnection-v8` | 58 | 2.0s |  |
| 77 | `Math-v5` | 278 | 16.7s |  |
| 78 | `Math-v6` | 278 | 1.1s |  |
| 79 | `Math-v7` | 287 | 17.3s |  |
| 80 | `Math-v8` | 287 | 2.4s |  |
| 81 | `Matrix-v5` | 7 | 22.2s |  |
| 82 | `Matrix-v6` | 168 | 5.9s |  |
| 83 | `Matrix-v7` | 168 | 5.9s |  |
| 84 | `Matrix-v8` | 168 | 1.3s |  |
| 85 | `Microphone-v5` | 6 | 1.7s |  |
| 86 | `Microphone-v6` | 79 | 2.8s |  |
| 87 | `Microphone-v7` | 79 | 2.5s |  |
| 88 | `Microphone-v8` | 79 | 1.2s |  |
| 89 | `Mouse-v5` | 13 | 1.8s |  |
| 90 | `Mouse-v6` | 21 | 1.9s |  |
| 91 | `Mouse-v7` | 21 | 1.5s |  |
| 92 | `Mouse-v8` | 21 | 1.2s |  |
| 93 | `MovieClip-v5` | 363 | 11.0s |  |
| 94 | `MovieClip-v6` | 936 | 69.0s |  |
| 95 | `MovieClip-v7` | 969 | 48.0s |  |
| 96 | `MovieClip-v8` | 1087 | 76.9s |  |
| 97 | `MovieClipLoader-v5` | 6 | 2.8s |  |
| 98 | `MovieClipLoader-v6` | 6 | 0.9s |  |
| 99 | `MovieClipLoader-v7` | 165 | 32.1s |  |
| 100 | `MovieClipLoader-v8` | 165 | 3.2s |  |
| 101 | `NetConnection-v5` | 7 | 2.8s |  |
| 102 | `NetConnection-v6` | 126 | 6.2s |  |
| 103 | `NetConnection-v7` | 126 | 6.3s |  |
| 104 | `NetConnection-v8` | 126 | 2.1s |  |
| 105 | `NetStream-v5` | 6 | 2.6s |  |
| 106 | `NetStream-v6` | 80 | 4.5s |  |
| 107 | `NetStream-v7` | 80 | 3.9s |  |
| 108 | `NetStream-v8` | 80 | 18.5s |  |
| 109 | `Number-v5` | 244 | 6.9s |  |
| 110 | `Number-v6` | 239 | 6.7s |  |
| 111 | `Number-v7` | 237 | 6.6s |  |
| 112 | `Number-v8` | 237 | 1.3s |  |
| 113 | `Object-v5` | 145 | 4.2s |  |
| 114 | `Object-v5__fp18` | 145 | 0.9s |  |
| 115 | `Object-v6` | 333 | 9.3s |  |
| 116 | `Object-v6__fp18` | 333 | 1.0s |  |
| 117 | `Object-v7` | 333 | 10.8s |  |
| 118 | `Object-v7__fp18` | 333 | 1.0s |  |
| 119 | `Object-v8` | 333 | 1.8s |  |
| 120 | `Object-v8__fp18` | 333 | 1.0s |  |
| 121 | `Point-v5` | 7 | 1.7s |  |
| 122 | `Point-v6` | 7 | 0.5s |  |
| 123 | `Point-v7` | 7 | 1.3s |  |
| 124 | `Point-v8` | 193 | 8.7s |  |
| 125 | `Random-v5` | 30 | 3.1s |  |
| 126 | `Random-v6` | 30 | 0.8s |  |
| 127 | `Random-v7` | 30 | 2.6s |  |
| 128 | `Random-v8` | 30 | 1.9s |  |
| 129 | `Rectangle-v5` | 7 | 2.6s |  |
| 130 | `Rectangle-v6` | 7 | 0.8s |  |
| 131 | `Rectangle-v7` | 7 | 2.1s |  |
| 132 | `Rectangle-v8` | 166 | 7.6s |  |
| 133 | `Selection-v5` | 21 | 2.8s |  |
| 134 | `Selection-v6` | 125 | 6.0s |  |
| 135 | `Selection-v7` | 125 | 5.5s |  |
| 136 | `Selection-v8` | 125 | 6.0s |  |
| 137 | `Sound-v5` | 100 | 5.8s |  |
| 138 | `Sound-v6` | 121 | 5.9s |  |
| 139 | `Sound-v7` | 121 | 5.5s |  |
| 140 | `Sound-v8` | 121 | 2.4s |  |
| 141 | `Stage-v5` | 38 | 3.1s |  |
| 142 | `Stage-v6` | 62 | 29.5s |  |
| 143 | `Stage-v7` | 62 | 3.2s |  |
| 144 | `Stage-v8` | 62 | 23.2s |  |
| 145 | `String-v5` | 358 | 13.3s |  |
| 146 | `String-v6` | 377 | 14.3s |  |
| 147 | `String-v7` | 377 | 13.8s |  |
| 148 | `String-v8` | 377 | 1.6s |  |
| 149 | `System-v5` | 67 | 2.6s |  |
| 150 | `System-v6` | 100 | 3.2s |  |
| 151 | `System-v7` | 101 | 3.3s |  |
| 152 | `System-v8` | 101 | 1.3s |  |
| 153 | `TextField-v5` | 12 | 1.8s |  |
| 154 | `TextField-v6` | 545 | 39.5s |  |
| 155 | `TextField-v6__fp13` | 545 | 1.1s |  |
| 156 | `TextField-v7` | 570 | 20.6s |  |
| 157 | `TextField-v7__fp13` | 570 | 1.1s |  |
| 158 | `TextField-v8` | 571 | 20.6s |  |
| 159 | `TextField-v8__fp13` | 571 | 1.1s |  |
| 160 | `TextFieldHTML-v5` | 6 | 1.7s |  |
| 161 | `TextFieldHTML-v6` | 37 | 2.1s |  |
| 162 | `TextFieldHTML-v7` | 37 | 1.8s |  |
| 163 | `TextFieldHTML-v8` | 37 | 1.2s |  |
| 164 | `TextFormat-v5` | 128 | 4.0s |  |
| 165 | `TextFormat-v6` | 128 | 0.6s |  |
| 166 | `TextFormat-v7` | 174 | 5.2s |  |
| 167 | `TextFormat-v8` | 172 | 5.2s |  |
| 168 | `TextSnapshot-v5` | 7 | 2.3s |  |
| 169 | `TextSnapshot-v6` | 173 | 7.8s |  |
| 170 | `TextSnapshot-v7` | 173 | 7.3s |  |
| 171 | `TextSnapshot-v8` | 173 | 1.7s |  |
| 172 | `Transform-v5` | 7 | 2.2s |  |
| 173 | `Transform-v6` | 7 | 1.6s |  |
| 174 | `Transform-v7` | 7 | 1.8s |  |
| 175 | `Transform-v8` | 101 | 5.0s |  |
| 176 | `Try-v5` | 20 | 3.2s |  |
| 177 | `Try-v6` | 20 | 0.7s |  |
| 178 | `Try-v7` | 20 | 2.8s |  |
| 179 | `Try-v8` | 20 | 30.5s |  |
| 180 | `Video-v5` | 7 | 2.5s |  |
| 181 | `Video-v6` | 85 | 4.0s |  |
| 182 | `Video-v7` | 85 | 3.6s |  |
| 183 | `Video-v8` | 85 | 1.8s |  |
| 184 | `XML-v5` | 449 | 15.9s |  |
| 185 | `XML-v6` | 486 | 17.6s |  |
| 186 | `XML-v7` | 486 | 17.4s |  |
| 187 | `XML-v8` | 465 | 5.3s |  |
| 188 | `XMLNode-v5` | 207 | 9.3s |  |
| 189 | `XMLNode-v6` | 207 | 9.3s |  |
| 190 | `XMLNode-v7` | 207 | 7.9s |  |
| 191 | `XMLNode-v8` | 207 | 2.1s |  |
| 192 | `XMLSocket-v5` | 35 | 2.7s |  |
| 193 | `XMLSocket-v6` | 35 | 2.6s |  |
| 194 | `XMLSocket-v7` | 35 | 2.5s |  |
| 195 | `XMLSocket-v8` | 35 | 1.6s |  |
| 196 | `argstest-v5` | 4 | 2.2s |  |
| 197 | `array-v5` | 560 | 48.9s |  |
| 198 | `array-v6` | 644 | 31.8s |  |
| 199 | `array-v7` | 654 | 33.2s |  |
| 200 | `array-v8` | 654 | 3.2s |  |
| 201 | `case-v5` | 39 | 2.6s |  |
| 202 | `case-v6` | 73 | 3.5s |  |
| 203 | `case-v7` | 67 | 3.6s |  |
| 204 | `case-v8` | 67 | 1.7s |  |
| 205 | `delete-v5` | 61 | 3.0s |  |
| 206 | `delete-v6` | 61 | 2.4s |  |
| 207 | `delete-v7` | 61 | 2.7s |  |
| 208 | `delete-v8` | 61 | 1.8s |  |
| 209 | `enumerate-v5` | 6 | 2.4s |  |
| 210 | `enumerate-v6` | 49 | 3.4s |  |
| 211 | `enumerate-v7` | 49 | 2.9s |  |
| 212 | `enumerate-v8` | 49 | 1.6s |  |
| 213 | `flash-v5` | 10 | 2.5s |  |
| 214 | `flash-v6` | 10 | 2.4s |  |
| 215 | `flash-v7` | 10 | 1.8s |  |
| 216 | `flash-v8` | 41 | 3.0s |  |
| 217 | `getvariable-v5` | 58 | 3.5s |  |
| 218 | `getvariable-v6` | 65 | 3.7s |  |
| 219 | `getvariable-v7` | 66 | 3.1s |  |
| 220 | `getvariable-v8` | 66 | 1.4s |  |
| 221 | `ops-v5` | 260 | 8.1s |  |
| 222 | `ops-v6` | 260 | 7.6s |  |
| 223 | `ops-v7` | 262 | 8.2s |  |
| 224 | `ops-v8` | 262 | 1.4s |  |
| 225 | `setProperty-v5` | 52 | 3.0s |  |
| 226 | `setProperty-v6` | 52 | 2.9s |  |
| 227 | `setProperty-v7` | 52 | 2.6s |  |
| 228 | `setProperty-v8` | 52 | 1.8s |  |
| 229 | `swap-v5` | 7 | 2.0s |  |
| 230 | `swap-v6` | 7 | 0.7s |  |
| 231 | `swap-v7` | 7 | 1.7s |  |
| 232 | `swap-v8` | 7 | 1.5s |  |
| 233 | `targetPath-v5` | 12 | 25.2s |  |
| 234 | `targetPath-v6` | 23 | 2.5s |  |
| 235 | `targetPath-v7` | 23 | 2.2s |  |
| 236 | `targetPath-v8` | 23 | 1.7s |  |
| 237 | `toString_valueOf-v5` | 137 | 5.5s |  |
| 238 | `toString_valueOf-v6` | 155 | 6.0s |  |
| 239 | `toString_valueOf-v7` | 155 | 5.5s |  |
| 240 | `toString_valueOf-v8` | 155 | 1.7s |  |
| 241 | `with-v5` | 49 | 3.5s |  |
| 242 | `with-v6` | 107 | 4.9s |  |
| 243 | `with-v7` | 107 | 4.5s |  |
| 244 | `with-v8` | 107 | 1.8s |  |

## Ruffle-Matched Tests

**68 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `Date-v5__fp9` | 10 | 12 | 0.9s |  |
| 2 | `Date-v6__fp9` | 10 | 11 | 14.3s |  |
| 3 | `Date-v7__fp9` | 10 | 11 | 1.1s |  |
| 4 | `Date-v8__fp9` | 10 | 11 | 1.1s |  |
| 5 | `Global-v5__fp10` | 1 | 4 | 1.1s |  |
| 6 | `Global-v5__fp9` | 2 | 5 | 1.1s |  |
| 7 | `Inheritance-v5` | 1 | 17 | 5.2s |  |
| 8 | `Inheritance-v6` | 1 | 11 | 7.2s |  |
| 9 | `Inheritance-v7` | 1 | 5 | 7.4s |  |
| 10 | `Inheritance-v8` | 1 | 5 | 2.3s |  |
| 11 | `MovieClip-v6__fp10` | 3 | 61 | 1.7s |  |
| 12 | `MovieClip-v6__fp14` | 3 | 61 | 1.7s |  |
| 13 | `MovieClip-v6__fp19` | 636 | 641 | 1.8s |  |
| 14 | `MovieClip-v6__fp9` | 2 | 62 | 1.7s |  |
| 15 | `MovieClip-v7__fp10` | 3 | 65 | 1.8s |  |
| 16 | `MovieClip-v7__fp14` | 3 | 65 | 2.0s |  |
| 17 | `MovieClip-v7__fp19` | 663 | 668 | 90.8s |  |
| 18 | `MovieClip-v7__fp9` | 2 | 66 | 2.0s |  |
| 19 | `MovieClip-v8__fp10` | 3 | 66 | 2.1s |  |
| 20 | `MovieClip-v8__fp14` | 3 | 66 | 2.1s |  |
| 21 | `MovieClip-v8__fp19` | 781 | 786 | 2.1s |  |
| 22 | `MovieClip-v8__fp9` | 10 | 69 | 2.1s |  |
| 23 | `NetConnection-v6__fp9` | 5 | 50 | 1.5s |  |
| 24 | `NetConnection-v7__fp9` | 5 | 46 | 1.5s |  |
| 25 | `NetConnection-v8__fp9` | 5 | 46 | 1.5s |  |
| 26 | `Object-v5__fp19` | 5 | 7 | 0.9s |  |
| 27 | `Object-v5__fp9` | 5 | 7 | 0.9s |  |
| 28 | `Object-v6__fp19` | 5 | 24 | 0.9s |  |
| 29 | `Object-v6__fp9` | 5 | 24 | 31.4s |  |
| 30 | `Object-v7__fp19` | 5 | 15 | 1.0s |  |
| 31 | `Object-v7__fp9` | 5 | 15 | 1.0s |  |
| 32 | `Object-v8__fp19` | 5 | 15 | 1.0s |  |
| 33 | `Object-v8__fp9` | 5 | 15 | 1.0s |  |
| 34 | `Stage-v6__fp10` | 13 | 13 | 1.4s |  |
| 35 | `Stage-v6__fp9` | 4 | 12 | 1.4s |  |
| 36 | `Stage-v7__fp10` | 13 | 13 | 1.4s |  |
| 37 | `Stage-v7__fp9` | 4 | 12 | 1.4s |  |
| 38 | `Stage-v8__fp10` | 13 | 13 | 0.9s |  |
| 39 | `Stage-v8__fp9` | 4 | 12 | 0.9s |  |
| 40 | `TextField-v6__fp14` | 4 | 57 | 1.1s |  |
| 41 | `TextField-v6__fp16` | 2 | 57 | 1.1s |  |
| 42 | `TextField-v6__fp9` | 4 | 57 | 1.1s |  |
| 43 | `TextField-v7__fp14` | 4 | 47 | 1.1s |  |
| 44 | `TextField-v7__fp16` | 2 | 47 | 1.1s |  |
| 45 | `TextField-v7__fp9` | 4 | 47 | 1.1s |  |
| 46 | `TextField-v8__fp14` | 4 | 46 | 35.7s |  |
| 47 | `TextField-v8__fp16` | 2 | 46 | 1.1s |  |
| 48 | `TextField-v8__fp9` | 4 | 46 | 1.1s |  |
| 49 | `TextFormat-v8__fp9` | 12 | 36 | 1.0s |  |
| 50 | `Transform-v8__fp9` | 1 | 7 | 1.2s |  |
| 51 | `XMLNode-v5__fp10` | 21 | 41 | 1.5s |  |
| 52 | `XMLNode-v5__fp9` | 22 | 41 | 1.5s |  |
| 53 | `XMLNode-v6__fp10` | 21 | 41 | 1.5s |  |
| 54 | `XMLNode-v6__fp9` | 22 | 41 | 1.5s |  |
| 55 | `XMLNode-v7__fp10` | 21 | 41 | 0.9s |  |
| 56 | `XMLNode-v7__fp9` | 22 | 41 | 0.9s |  |
| 57 | `XMLNode-v8__fp9` | 3 | 22 | 1.4s |  |
| 58 | `argstest-v6` | 519 | 2125 | 2.1s |  |
| 59 | `argstest-v7` | 528 | 2004 | 2.4s |  |
| 60 | `argstest-v8` | 528 | 2358 | 1.8s |  |
| 61 | `flash-v8__fp9` | 4 | 5 | 1.5s |  |
| 62 | `ops-v5__fp9` | 12 | 19 | 1.0s |  |
| 63 | `ops-v6__fp9` | 12 | 21 | 1.1s |  |
| 64 | `ops-v7__fp9` | 12 | 21 | 1.0s |  |
| 65 | `setProperty-v5__fp9` | 6 | 49 | 1.1s |  |
| 66 | `setProperty-v6__fp9` | 6 | 49 | 1.1s |  |
| 67 | `setProperty-v7__fp9` | 6 | 49 | 1.1s |  |
| 68 | `setProperty-v8__fp9` | 6 | 49 | 1.1s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**40 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `array-v7__fp13` | 99.5% | 651 | 654 | 3 |  |
| 2 | `array-v7__fp17` | 99.5% | 651 | 654 | 3 |  |
| 3 | `array-v8__fp13` | 99.5% | 651 | 654 | 3 |  |
| 4 | `array-v8__fp17` | 99.5% | 651 | 654 | 3 |  |
| 5 | `MovieClip-v8__fp13` | 99.5% | 1082 | 1087 | 5 |  |
| 6 | `MovieClip-v8__fp16` | 99.5% | 1082 | 1087 | 5 |  |
| 7 | `MovieClip-v8__fp21` | 99.5% | 1082 | 1087 | 5 |  |
| 8 | `array-v6__fp13` | 99.5% | 641 | 644 | 3 |  |
| 9 | `array-v6__fp17` | 99.5% | 641 | 644 | 3 |  |
| 10 | `MovieClip-v7__fp13` | 99.5% | 964 | 969 | 5 |  |
| 11 | `MovieClip-v7__fp16` | 99.5% | 964 | 969 | 5 |  |
| 12 | `MovieClip-v7__fp21` | 99.5% | 964 | 969 | 5 |  |
| 13 | `MovieClip-v6__fp13` | 99.5% | 931 | 936 | 5 |  |
| 14 | `MovieClip-v6__fp16` | 99.5% | 931 | 936 | 5 |  |
| 15 | `MovieClip-v6__fp21` | 99.5% | 931 | 936 | 5 |  |
| 16 | `Function-v7__fp13` | 98.9% | 269 | 272 | 3 |  |
| 17 | `Function-v7__fp18` | 98.9% | 269 | 272 | 3 |  |
| 18 | `Function-v8__fp13` | 98.9% | 269 | 272 | 3 |  |
| 19 | `Function-v8__fp18` | 98.9% | 269 | 272 | 3 |  |
| 20 | `Function-v6__fp13` | 98.9% | 268 | 271 | 3 |  |
| 21 | `Function-v6__fp18` | 98.9% | 268 | 271 | 3 |  |
| 22 | `XML-v8__fp9` | 98.5% | 458 | 465 | 7 |  |
| 23 | `XML-v6__fp9` | 98.4% | 478 | 486 | 8 |  |
| 24 | `XML-v7__fp9` | 98.4% | 478 | 486 | 8 |  |
| 25 | `array-v7__fp14` | 98.3% | 643 | 654 | 11 |  |
| 26 | `array-v7__fp9` | 98.3% | 643 | 654 | 11 |  |
| 27 | `array-v8__fp14` | 98.3% | 643 | 654 | 11 |  |
| 28 | `array-v8__fp9` | 98.3% | 643 | 654 | 11 |  |
| 29 | `array-v6__fp14` | 98.3% | 633 | 644 | 11 |  |
| 30 | `array-v6__fp9` | 98.3% | 633 | 644 | 11 |  |
| 31 | `XML-v5__fp9` | 98.2% | 441 | 449 | 8 |  |
| 32 | `Function-v7__fp14` | 96.7% | 263 | 272 | 9 |  |
| 33 | `Function-v7__fp9` | 96.7% | 263 | 272 | 9 |  |
| 34 | `Function-v8__fp14` | 96.7% | 263 | 272 | 9 |  |
| 35 | `Function-v8__fp9` | 96.7% | 263 | 272 | 9 |  |
| 36 | `Function-v6__fp14` | 96.7% | 262 | 271 | 9 |  |
| 37 | `Function-v6__fp9` | 96.7% | 262 | 271 | 9 |  |
| 38 | `Function-v5__fp14` | 94.9% | 150 | 158 | 8 |  |
| 39 | `Function-v5__fp9` | 94.9% | 150 | 158 | 8 |  |
| 40 | `getvariable-v5__fp9` | 94.8% | 55 | 58 | 3 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**59 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `array-v7__fp13` | 99.5% | 651/654 | 654 | 654 |  |
| 2 | `array-v7__fp17` | 99.5% | 651/654 | 654 | 654 |  |
| 3 | `array-v8__fp13` | 99.5% | 651/654 | 654 | 654 |  |
| 4 | `array-v8__fp17` | 99.5% | 651/654 | 654 | 654 |  |
| 5 | `MovieClip-v8__fp13` | 99.5% | 1082/1087 | 1087 | 1087 |  |
| 6 | `MovieClip-v8__fp16` | 99.5% | 1082/1087 | 1087 | 1087 |  |
| 7 | `MovieClip-v8__fp21` | 99.5% | 1082/1087 | 1087 | 1087 |  |
| 8 | `array-v6__fp13` | 99.5% | 641/644 | 644 | 644 |  |
| 9 | `array-v6__fp17` | 99.5% | 641/644 | 644 | 644 |  |
| 10 | `MovieClip-v7__fp13` | 99.5% | 964/969 | 969 | 969 |  |
| 11 | `MovieClip-v7__fp16` | 99.5% | 964/969 | 969 | 969 |  |
| 12 | `MovieClip-v7__fp21` | 99.5% | 964/969 | 969 | 969 |  |
| 13 | `MovieClip-v6__fp13` | 99.5% | 931/936 | 936 | 936 |  |
| 14 | `MovieClip-v6__fp16` | 99.5% | 931/936 | 936 | 936 |  |
| 15 | `MovieClip-v6__fp21` | 99.5% | 931/936 | 936 | 936 |  |
| 16 | `Function-v7__fp13` | 98.9% | 269/272 | 272 | 272 |  |
| 17 | `Function-v7__fp18` | 98.9% | 269/272 | 272 | 272 |  |
| 18 | `Function-v8__fp13` | 98.9% | 269/272 | 272 | 272 |  |
| 19 | `Function-v8__fp18` | 98.9% | 269/272 | 272 | 272 |  |
| 20 | `Function-v6__fp13` | 98.9% | 268/271 | 271 | 271 |  |
| 21 | `Function-v6__fp18` | 98.9% | 268/271 | 271 | 271 |  |
| 22 | `XML-v8__fp9` | 98.5% | 458/465 | 465 | 465 |  |
| 23 | `XML-v6__fp9` | 98.4% | 478/486 | 486 | 486 |  |
| 24 | `XML-v7__fp9` | 98.4% | 478/486 | 486 | 486 |  |
| 25 | `array-v7__fp14` | 98.3% | 643/654 | 654 | 654 |  |
| 26 | `array-v7__fp9` | 98.3% | 643/654 | 654 | 654 |  |
| 27 | `array-v8__fp14` | 98.3% | 643/654 | 654 | 654 |  |
| 28 | `array-v8__fp9` | 98.3% | 643/654 | 654 | 654 |  |
| 29 | `array-v6__fp14` | 98.3% | 633/644 | 644 | 644 |  |
| 30 | `array-v6__fp9` | 98.3% | 633/644 | 644 | 644 |  |
| 31 | `XML-v5__fp9` | 98.2% | 441/449 | 449 | 449 |  |
| 32 | `Function-v7__fp14` | 96.7% | 263/272 | 272 | 272 |  |
| 33 | `Function-v7__fp9` | 96.7% | 263/272 | 272 | 272 |  |
| 34 | `Function-v8__fp14` | 96.7% | 263/272 | 272 | 272 |  |
| 35 | `Function-v8__fp9` | 96.7% | 263/272 | 272 | 272 |  |
| 36 | `Function-v6__fp14` | 96.7% | 262/271 | 271 | 271 |  |
| 37 | `Function-v6__fp9` | 96.7% | 262/271 | 271 | 271 |  |
| 38 | `Function-v5__fp14` | 94.9% | 150/158 | 158 | 158 |  |
| 39 | `Function-v5__fp9` | 94.9% | 150/158 | 158 | 158 |  |
| 40 | `getvariable-v5__fp9` | 94.8% | 55/58 | 58 | 58 |  |
| 41 | `argstest-v8__fp13` | 46.3% | 1126/2433 | 2433 | 2433 |  |
| 42 | `argstest-v8__fp18` | 46.3% | 1126/2433 | 2433 | 2433 |  |
| 43 | `argstest-v7__fp13` | 36.7% | 755/2060 | 2060 | 2060 |  |
| 44 | `argstest-v7__fp18` | 36.7% | 755/2060 | 2060 | 2060 |  |
| 45 | `argstest-v6__fp13` | 34.6% | 757/2191 | 2191 | 2191 |  |
| 46 | `argstest-v6__fp18` | 34.6% | 757/2191 | 2191 | 2191 |  |
| 47 | `getvariable-v6__fp9` | 21.5% | 14/65 | 65 | 64 |  |
| 48 | `getvariable-v7__fp9` | 21.2% | 14/66 | 66 | 64 |  |
| 49 | `getvariable-v8__fp9` | 21.2% | 14/66 | 66 | 64 |  |
| 50 | `argstest-v6__fp10` | 5.4% | 118/2191 | 2191 | 2184 |  |
| 51 | `argstest-v6__fp11` | 4.0% | 89/2231 | 2191 | 2231 |  |
| 52 | `argstest-v6__fp14` | 4.0% | 89/2231 | 2191 | 2231 |  |
| 53 | `argstest-v7__fp11` | 3.9% | 83/2102 | 2060 | 2102 |  |
| 54 | `argstest-v7__fp14` | 3.9% | 83/2102 | 2060 | 2102 |  |
| 55 | `argstest-v6__fp9` | 3.5% | 77/2191 | 2191 | 2114 |  |
| 56 | `argstest-v7__fp10` | 3.2% | 65/2060 | 2060 | 2058 |  |
| 57 | `argstest-v8__fp11` | 3.1% | 77/2479 | 2433 | 2479 |  |
| 58 | `argstest-v8__fp14` | 3.1% | 77/2479 | 2433 | 2479 |  |
| 59 | `argstest-v7__fp9` | 2.8% | 58/2060 | 2060 | 1996 |  |
