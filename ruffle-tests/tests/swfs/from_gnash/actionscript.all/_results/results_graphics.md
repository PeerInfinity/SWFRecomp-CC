# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 22:59 UTC

**Git SHA**: `b2dad80831`

**Run Duration**: 44m 38s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **239** (64.4%) |
| Ruffle-matched | 70 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **309** (83.3%) |
| Failing | 62 |
| Total expected lines | 124052 |
| Matching lines | 83030 (66.9%) |
| Mismatched lines | 41022 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 62 | 100.0% |

## Passing Tests

**239 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `ASnative-v5` | 107 | 20.9s |  |
| 2 | `ASnative-v6` | 110 | 5.2s |  |
| 3 | `ASnative-v7` | 110 | 4.8s |  |
| 4 | `ASnative-v8` | 110 | 2.3s |  |
| 5 | `Accessibility-v5` | 15 | 2.7s |  |
| 6 | `Accessibility-v6` | 19 | 2.7s |  |
| 7 | `Accessibility-v7` | 19 | 2.5s |  |
| 8 | `Accessibility-v8` | 19 | 2.2s |  |
| 9 | `AsBroadcaster-v5` | 11 | 2.8s |  |
| 10 | `AsBroadcaster-v6` | 121 | 4.8s |  |
| 11 | `AsBroadcaster-v7` | 121 | 4.6s |  |
| 12 | `AsBroadcaster-v8` | 121 | 2.3s |  |
| 13 | `BitmapData-v5` | 7 | 2.6s |  |
| 14 | `BitmapData-v6` | 7 | 24.3s |  |
| 15 | `BitmapData-v7` | 7 | 3.1s |  |
| 16 | `BitmapData-v8` | 417 | 48.0s |  |
| 17 | `Boolean-v5` | 38 | 4.0s |  |
| 18 | `Boolean-v6` | 38 | 3.5s |  |
| 19 | `Boolean-v7` | 38 | 4.0s |  |
| 20 | `Boolean-v8` | 38 | 3.0s |  |
| 21 | `Camera-v5` | 7 | 3.5s |  |
| 22 | `Camera-v6` | 90 | 5.6s |  |
| 23 | `Camera-v7` | 90 | 5.1s |  |
| 24 | `Camera-v8` | 90 | 3.1s |  |
| 25 | `Color-v5` | 140 | 6.8s |  |
| 26 | `Color-v6` | 171 | 8.1s |  |
| 27 | `Color-v7` | 161 | 26.2s |  |
| 28 | `Color-v8` | 161 | 2.5s |  |
| 29 | `ColorTransform-v5` | 7 | 2.9s |  |
| 30 | `ColorTransform-v6` | 7 | 1.6s |  |
| 31 | `ColorTransform-v7` | 7 | 2.5s |  |
| 32 | `ColorTransform-v8` | 55 | 3.8s |  |
| 33 | `ContextMenu-v5` | 7 | 2.8s |  |
| 34 | `ContextMenu-v6` | 7 | 1.6s |  |
| 35 | `ContextMenu-v7` | 131 | 5.0s |  |
| 36 | `ContextMenu-v8` | 131 | 2.4s |  |
| 37 | `Date-v5` | 315 | 12.7s |  |
| 38 | `Date-v6` | 357 | 13.5s |  |
| 39 | `Date-v7` | 357 | 17.1s |  |
| 40 | `Date-v8` | 357 | 3.7s |  |
| 41 | `Error-v5` | 28 | 4.3s |  |
| 42 | `Error-v6` | 31 | 4.3s |  |
| 43 | `Error-v7` | 31 | 3.9s |  |
| 44 | `Error-v8` | 31 | 3.2s |  |
| 45 | `ExternalInterface-v5` | 7 | 3.8s |  |
| 46 | `ExternalInterface-v6` | 55 | 4.8s |  |
| 47 | `ExternalInterface-v7` | 55 | 4.3s |  |
| 48 | `ExternalInterface-v8` | 118 | 6.9s |  |
| 49 | `Function-v5` | 158 | 25.2s |  |
| 50 | `Function-v5__fp13` | 158 | 2.1s |  |
| 51 | `Function-v6` | 271 | 9.1s |  |
| 52 | `Function-v7` | 272 | 8.9s |  |
| 53 | `Function-v8` | 272 | 3.5s |  |
| 54 | `Global-v5` | 172 | 7.2s |  |
| 55 | `Global-v6` | 210 | 8.5s |  |
| 56 | `Global-v7` | 182 | 7.5s |  |
| 57 | `Global-v8` | 169 | 7.0s |  |
| 58 | `HitTest-v6` | 88 | 5.4s |  |
| 59 | `HitTest-v7` | 88 | 22.2s |  |
| 60 | `HitTest-v8` | 88 | 4.7s |  |
| 61 | `Instance-v5` | 52 | 3.3s |  |
| 62 | `Instance-v6` | 52 | 2.2s |  |
| 63 | `Instance-v7` | 52 | 3.1s |  |
| 64 | `Instance-v8` | 52 | 2.4s |  |
| 65 | `Key-v5` | 51 | 3.4s |  |
| 66 | `Key-v6` | 55 | 3.6s |  |
| 67 | `Key-v7` | 55 | 3.1s |  |
| 68 | `Key-v8` | 55 | 31.8s |  |
| 69 | `LoadVars-v5` | 8 | 4.4s |  |
| 70 | `LoadVars-v6` | 152 | 8.2s |  |
| 71 | `LoadVars-v7` | 152 | 7.8s |  |
| 72 | `LoadVars-v8` | 152 | 4.5s |  |
| 73 | `LocalConnection-v5` | 7 | 4.3s |  |
| 74 | `LocalConnection-v6` | 58 | 5.5s |  |
| 75 | `LocalConnection-v7` | 58 | 5.0s |  |
| 76 | `LocalConnection-v8` | 58 | 3.6s |  |
| 77 | `Math-v5` | 278 | 17.2s |  |
| 78 | `Math-v6` | 278 | 2.6s |  |
| 79 | `Math-v7` | 287 | 17.7s |  |
| 80 | `Math-v8` | 287 | 3.9s |  |
| 81 | `Matrix-v5` | 7 | 25.9s |  |
| 82 | `Matrix-v6` | 168 | 9.1s |  |
| 83 | `Matrix-v7` | 168 | 9.1s |  |
| 84 | `Matrix-v8` | 168 | 3.1s |  |
| 85 | `Microphone-v5` | 6 | 3.5s |  |
| 86 | `Microphone-v6` | 79 | 5.4s |  |
| 87 | `Microphone-v7` | 79 | 5.0s |  |
| 88 | `Microphone-v8` | 79 | 3.1s |  |
| 89 | `Mouse-v5` | 13 | 3.7s |  |
| 90 | `Mouse-v6` | 21 | 4.0s |  |
| 91 | `Mouse-v7` | 21 | 3.6s |  |
| 92 | `Mouse-v8` | 21 | 3.1s |  |
| 93 | `MovieClip-v5` | 363 | 15.5s |  |
| 94 | `MovieClip-v6` | 936 | 80.8s |  |
| 95 | `MovieClip-v7` | 969 | 57.7s |  |
| 96 | `MovieClip-v8` | 1087 | 46.4s |  |
| 97 | `MovieClipLoader-v5` | 6 | 2.8s |  |
| 98 | `MovieClipLoader-v6` | 6 | 1.5s |  |
| 99 | `MovieClipLoader-v7` | 165 | 25.9s |  |
| 100 | `MovieClipLoader-v8` | 165 | 3.3s |  |
| 101 | `NetConnection-v5` | 7 | 2.9s |  |
| 102 | `NetConnection-v6` | 126 | 4.9s |  |
| 103 | `NetConnection-v7` | 126 | 5.0s |  |
| 104 | `NetConnection-v8` | 126 | 2.5s |  |
| 105 | `NetStream-v5` | 6 | 2.8s |  |
| 106 | `NetStream-v6` | 80 | 4.0s |  |
| 107 | `NetStream-v7` | 80 | 3.6s |  |
| 108 | `NetStream-v8` | 80 | 21.1s |  |
| 109 | `Number-v5` | 244 | 9.0s |  |
| 110 | `Number-v6` | 239 | 8.3s |  |
| 111 | `Number-v7` | 237 | 8.4s |  |
| 112 | `Number-v8` | 237 | 2.5s |  |
| 113 | `Object-v5` | 145 | 5.8s |  |
| 114 | `Object-v5__fp18` | 145 | 2.2s |  |
| 115 | `Object-v6` | 333 | 11.4s |  |
| 116 | `Object-v6__fp18` | 333 | 2.2s |  |
| 117 | `Object-v7` | 333 | 13.7s |  |
| 118 | `Object-v7__fp18` | 333 | 2.7s |  |
| 119 | `Object-v8` | 333 | 3.6s |  |
| 120 | `Object-v8__fp18` | 333 | 2.7s |  |
| 121 | `Point-v5` | 7 | 3.5s |  |
| 122 | `Point-v6` | 7 | 1.9s |  |
| 123 | `Point-v7` | 7 | 3.1s |  |
| 124 | `Point-v8` | 193 | 26.2s |  |
| 125 | `Random-v5` | 30 | 3.3s |  |
| 126 | `Random-v6` | 30 | 1.6s |  |
| 127 | `Random-v7` | 30 | 3.1s |  |
| 128 | `Random-v8` | 30 | 2.6s |  |
| 129 | `Rectangle-v5` | 7 | 3.1s |  |
| 130 | `Rectangle-v6` | 7 | 1.7s |  |
| 131 | `Rectangle-v7` | 7 | 2.8s |  |
| 132 | `Rectangle-v8` | 166 | 7.5s |  |
| 133 | `Selection-v5` | 21 | 3.1s |  |
| 134 | `Selection-v6` | 125 | 6.2s |  |
| 135 | `Selection-v7` | 125 | 6.0s |  |
| 136 | `Selection-v8` | 125 | 28.2s |  |
| 137 | `Sound-v5` | 100 | 6.6s |  |
| 138 | `Sound-v6` | 121 | 7.2s |  |
| 139 | `Sound-v7` | 121 | 6.4s |  |
| 140 | `Sound-v8` | 121 | 3.4s |  |
| 141 | `Stage-v5` | 38 | 4.1s |  |
| 142 | `String-v5` | 358 | 15.9s |  |
| 143 | `String-v6` | 377 | 16.8s |  |
| 144 | `String-v7` | 377 | 16.4s |  |
| 145 | `String-v8` | 377 | 3.1s |  |
| 146 | `System-v5` | 67 | 4.3s |  |
| 147 | `System-v6` | 100 | 4.8s |  |
| 148 | `System-v7` | 101 | 5.0s |  |
| 149 | `System-v8` | 101 | 2.8s |  |
| 150 | `TextField-v5` | 12 | 3.4s |  |
| 151 | `TextField-v6` | 545 | 41.6s |  |
| 152 | `TextField-v6__fp13` | 545 | 2.4s |  |
| 153 | `TextField-v7` | 570 | 22.4s |  |
| 154 | `TextField-v7__fp13` | 570 | 2.5s |  |
| 155 | `TextField-v8` | 571 | 22.5s |  |
| 156 | `TextField-v8__fp13` | 571 | 2.4s |  |
| 157 | `TextFieldHTML-v5` | 6 | 3.5s |  |
| 158 | `TextFieldHTML-v6` | 37 | 4.2s |  |
| 159 | `TextFieldHTML-v7` | 37 | 3.8s |  |
| 160 | `TextFieldHTML-v8` | 37 | 3.5s |  |
| 161 | `TextFormat-v5` | 128 | 6.9s |  |
| 162 | `TextFormat-v6` | 128 | 2.0s |  |
| 163 | `TextSnapshot-v5` | 7 | 23.3s |  |
| 164 | `TextSnapshot-v6` | 173 | 7.5s |  |
| 165 | `TextSnapshot-v7` | 173 | 7.0s |  |
| 166 | `TextSnapshot-v8` | 173 | 2.5s |  |
| 167 | `Transform-v5` | 7 | 2.9s |  |
| 168 | `Transform-v6` | 7 | 2.4s |  |
| 169 | `Transform-v7` | 7 | 2.5s |  |
| 170 | `Transform-v8` | 101 | 5.2s |  |
| 171 | `Try-v5` | 20 | 3.7s |  |
| 172 | `Try-v6` | 20 | 1.7s |  |
| 173 | `Try-v7` | 20 | 3.4s |  |
| 174 | `Try-v8` | 20 | 19.9s |  |
| 175 | `Video-v5` | 7 | 2.8s |  |
| 176 | `Video-v6` | 85 | 3.9s |  |
| 177 | `Video-v7` | 85 | 3.6s |  |
| 178 | `Video-v8` | 85 | 2.3s |  |
| 179 | `XML-v5` | 449 | 12.1s |  |
| 180 | `XML-v6` | 486 | 13.3s |  |
| 181 | `XML-v7` | 486 | 13.5s |  |
| 182 | `XML-v8` | 465 | 4.6s |  |
| 183 | `XMLNode-v5` | 207 | 11.1s |  |
| 184 | `XMLNode-v6` | 207 | 11.4s |  |
| 185 | `XMLNode-v7` | 207 | 10.1s |  |
| 186 | `XMLNode-v8` | 207 | 3.8s |  |
| 187 | `XMLSocket-v5` | 35 | 25.4s |  |
| 188 | `XMLSocket-v6` | 35 | 4.1s |  |
| 189 | `XMLSocket-v7` | 35 | 3.9s |  |
| 190 | `XMLSocket-v8` | 35 | 3.3s |  |
| 191 | `argstest-v5` | 4 | 3.7s |  |
| 192 | `array-v5` | 560 | 44.4s |  |
| 193 | `array-v6` | 644 | 29.3s |  |
| 194 | `array-v7` | 654 | 30.5s |  |
| 195 | `array-v8` | 654 | 3.7s |  |
| 196 | `case-v5` | 39 | 4.2s |  |
| 197 | `case-v6` | 73 | 5.0s |  |
| 198 | `case-v7` | 67 | 5.2s |  |
| 199 | `case-v8` | 67 | 3.3s |  |
| 200 | `delete-v5` | 61 | 4.5s |  |
| 201 | `delete-v6` | 61 | 3.9s |  |
| 202 | `delete-v7` | 61 | 4.1s |  |
| 203 | `delete-v8` | 61 | 3.1s |  |
| 204 | `enumerate-v5` | 6 | 26.0s |  |
| 205 | `enumerate-v6` | 49 | 4.9s |  |
| 206 | `enumerate-v7` | 49 | 4.5s |  |
| 207 | `enumerate-v8` | 49 | 3.2s |  |
| 208 | `flash-v5` | 10 | 3.9s |  |
| 209 | `flash-v6` | 10 | 3.9s |  |
| 210 | `flash-v7` | 10 | 3.4s |  |
| 211 | `flash-v8` | 41 | 4.7s |  |
| 212 | `getvariable-v5` | 58 | 5.0s |  |
| 213 | `getvariable-v6` | 64 | 5.3s |  |
| 214 | `getvariable-v7` | 64 | 4.6s |  |
| 215 | `getvariable-v8` | 64 | 2.9s |  |
| 216 | `ops-v5` | 260 | 10.7s |  |
| 217 | `ops-v6` | 260 | 9.8s |  |
| 218 | `ops-v7` | 262 | 10.6s |  |
| 219 | `ops-v8` | 262 | 2.9s |  |
| 220 | `setProperty-v5` | 52 | 28.2s |  |
| 221 | `setProperty-v6` | 52 | 5.7s |  |
| 222 | `setProperty-v7` | 52 | 4.5s |  |
| 223 | `setProperty-v8` | 52 | 3.4s |  |
| 224 | `swap-v5` | 7 | 3.7s |  |
| 225 | `swap-v6` | 7 | 2.1s |  |
| 226 | `swap-v7` | 7 | 3.3s |  |
| 227 | `swap-v8` | 7 | 3.1s |  |
| 228 | `targetPath-v5` | 12 | 34.3s |  |
| 229 | `targetPath-v6` | 23 | 4.2s |  |
| 230 | `targetPath-v7` | 23 | 3.8s |  |
| 231 | `targetPath-v8` | 23 | 3.3s |  |
| 232 | `toString_valueOf-v5` | 137 | 7.3s |  |
| 233 | `toString_valueOf-v6` | 155 | 7.9s |  |
| 234 | `toString_valueOf-v7` | 155 | 7.4s |  |
| 235 | `toString_valueOf-v8` | 155 | 3.4s |  |
| 236 | `with-v5` | 49 | 5.8s |  |
| 237 | `with-v6` | 107 | 7.0s |  |
| 238 | `with-v7` | 107 | 6.5s |  |
| 239 | `with-v8` | 107 | 3.6s |  |

## Ruffle-Matched Tests

**70 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `Date-v5__fp9` | 10 | 12 | 2.2s |  |
| 2 | `Date-v6__fp9` | 10 | 11 | 43.2s |  |
| 3 | `Date-v7__fp9` | 10 | 11 | 3.0s |  |
| 4 | `Date-v8__fp9` | 10 | 11 | 3.0s |  |
| 5 | `Global-v5__fp10` | 1 | 4 | 2.3s |  |
| 6 | `Global-v5__fp9` | 2 | 5 | 2.3s |  |
| 7 | `Inheritance-v5` | 1 | 17 | 4.9s |  |
| 8 | `Inheritance-v6` | 1 | 11 | 6.4s |  |
| 9 | `Inheritance-v7` | 1 | 5 | 6.5s |  |
| 10 | `Inheritance-v8` | 1 | 5 | 2.7s |  |
| 11 | `MovieClip-v6__fp10` | 3 | 61 | 4.0s |  |
| 12 | `MovieClip-v6__fp14` | 3 | 61 | 4.0s |  |
| 13 | `MovieClip-v6__fp19` | 636 | 641 | 4.0s |  |
| 14 | `MovieClip-v6__fp9` | 2 | 62 | 4.0s |  |
| 15 | `MovieClip-v7__fp10` | 3 | 65 | 4.0s |  |
| 16 | `MovieClip-v7__fp14` | 3 | 65 | 4.0s |  |
| 17 | `MovieClip-v7__fp19` | 663 | 668 | 53.6s |  |
| 18 | `MovieClip-v7__fp9` | 2 | 66 | 2.4s |  |
| 19 | `MovieClip-v8__fp10` | 3 | 66 | 2.6s |  |
| 20 | `MovieClip-v8__fp14` | 3 | 66 | 2.6s |  |
| 21 | `MovieClip-v8__fp19` | 781 | 786 | 2.6s |  |
| 22 | `MovieClip-v8__fp9` | 10 | 69 | 2.4s |  |
| 23 | `NetConnection-v6__fp9` | 5 | 50 | 2.1s |  |
| 24 | `NetConnection-v7__fp9` | 5 | 46 | 2.2s |  |
| 25 | `NetConnection-v8__fp9` | 5 | 46 | 2.1s |  |
| 26 | `Object-v5__fp19` | 5 | 7 | 2.1s |  |
| 27 | `Object-v5__fp9` | 5 | 7 | 2.1s |  |
| 28 | `Object-v6__fp19` | 5 | 24 | 2.2s |  |
| 29 | `Object-v6__fp9` | 5 | 24 | 33.9s |  |
| 30 | `Object-v7__fp19` | 5 | 15 | 2.7s |  |
| 31 | `Object-v7__fp9` | 5 | 15 | 2.7s |  |
| 32 | `Object-v8__fp19` | 5 | 15 | 2.7s |  |
| 33 | `Object-v8__fp9` | 5 | 15 | 2.7s |  |
| 34 | `Stage-v6` | 14 | 14 | 5.0s |  |
| 35 | `Stage-v6__fp10` | 13 | 13 | 2.7s |  |
| 36 | `Stage-v6__fp9` | 12 | 12 | 2.7s |  |
| 37 | `Stage-v7` | 14 | 14 | 4.2s |  |
| 38 | `Stage-v7__fp10` | 13 | 13 | 2.7s |  |
| 39 | `Stage-v7__fp9` | 12 | 12 | 2.7s |  |
| 40 | `Stage-v8` | 14 | 14 | 26.3s |  |
| 41 | `Stage-v8__fp10` | 13 | 13 | 2.4s |  |
| 42 | `Stage-v8__fp9` | 12 | 12 | 2.4s |  |
| 43 | `TextField-v6__fp14` | 4 | 57 | 2.5s |  |
| 44 | `TextField-v6__fp16` | 2 | 57 | 2.4s |  |
| 45 | `TextField-v6__fp9` | 4 | 57 | 2.4s |  |
| 46 | `TextField-v7__fp14` | 4 | 47 | 2.5s |  |
| 47 | `TextField-v7__fp16` | 2 | 47 | 2.4s |  |
| 48 | `TextField-v7__fp9` | 4 | 47 | 2.5s |  |
| 49 | `TextField-v8__fp14` | 4 | 46 | 44.7s |  |
| 50 | `TextField-v8__fp16` | 2 | 46 | 2.9s |  |
| 51 | `TextField-v8__fp9` | 4 | 46 | 2.9s |  |
| 52 | `TextFormat-v7` | 38 | 38 | 8.9s |  |
| 53 | `TextFormat-v8` | 36 | 36 | 8.8s |  |
| 54 | `TextFormat-v8__fp9` | 36 | 36 | 3.0s |  |
| 55 | `Transform-v8__fp9` | 1 | 7 | 2.2s |  |
| 56 | `XMLNode-v5__fp10` | 21 | 41 | 3.3s |  |
| 57 | `XMLNode-v5__fp9` | 22 | 41 | 3.3s |  |
| 58 | `XMLNode-v6__fp10` | 21 | 41 | 3.3s |  |
| 59 | `XMLNode-v6__fp9` | 22 | 41 | 3.4s |  |
| 60 | `XMLNode-v7__fp10` | 21 | 41 | 2.4s |  |
| 61 | `XMLNode-v7__fp9` | 22 | 41 | 2.4s |  |
| 62 | `XMLNode-v8__fp9` | 3 | 22 | 3.2s |  |
| 63 | `flash-v8__fp9` | 4 | 5 | 2.8s |  |
| 64 | `ops-v5__fp9` | 12 | 19 | 2.5s |  |
| 65 | `ops-v6__fp9` | 12 | 21 | 2.5s |  |
| 66 | `ops-v7__fp9` | 12 | 21 | 2.6s |  |
| 67 | `setProperty-v5__fp9` | 6 | 49 | 2.8s |  |
| 68 | `setProperty-v6__fp9` | 6 | 49 | 2.9s |  |
| 69 | `setProperty-v7__fp9` | 6 | 49 | 2.8s |  |
| 70 | `setProperty-v8__fp9` | 6 | 49 | 2.8s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**43 tests** within reach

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
| 38 | `getvariable-v6__fp9` | 95.3% | 61 | 64 | 3 |  |
| 39 | `getvariable-v7__fp9` | 95.3% | 61 | 64 | 3 |  |
| 40 | `getvariable-v8__fp9` | 95.3% | 61 | 64 | 3 |  |
| 41 | `Function-v5__fp14` | 94.9% | 150 | 158 | 8 |  |
| 42 | `Function-v5__fp9` | 94.9% | 150 | 158 | 8 |  |
| 43 | `getvariable-v5__fp9` | 94.8% | 55 | 58 | 3 |  |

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
| 38 | `getvariable-v6__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 39 | `getvariable-v7__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 40 | `getvariable-v8__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 41 | `Function-v5__fp14` | 94.9% | 150/158 | 158 | 158 |  |
| 42 | `Function-v5__fp9` | 94.9% | 150/158 | 158 | 158 |  |
| 43 | `getvariable-v5__fp9` | 94.8% | 55/58 | 58 | 58 |  |
| 44 | `argstest-v7` | 25.1% | 517/2061 | 2059 | 2061 |  |
| 45 | `argstest-v6` | 23.1% | 507/2192 | 2190 | 2192 |  |
| 46 | `argstest-v8` | 11.2% | 273/2434 | 2416 | 2434 |  |
| 47 | `argstest-v7__fp13` | 10.5% | 216/2060 | 2059 | 2060 |  |
| 48 | `argstest-v7__fp18` | 10.5% | 216/2060 | 2059 | 2060 |  |
| 49 | `argstest-v7__fp10` | 8.2% | 168/2059 | 2059 | 2058 |  |
| 50 | `argstest-v8__fp13` | 8.1% | 198/2433 | 2416 | 2433 |  |
| 51 | `argstest-v8__fp18` | 8.1% | 198/2433 | 2416 | 2433 |  |
| 52 | `argstest-v7__fp11` | 7.9% | 166/2102 | 2059 | 2102 |  |
| 53 | `argstest-v7__fp14` | 7.9% | 166/2102 | 2059 | 2102 |  |
| 54 | `argstest-v6__fp13` | 7.7% | 169/2191 | 2190 | 2191 |  |
| 55 | `argstest-v6__fp18` | 7.7% | 169/2191 | 2190 | 2191 |  |
| 56 | `argstest-v6__fp11` | 6.7% | 150/2231 | 2190 | 2231 |  |
| 57 | `argstest-v6__fp14` | 6.7% | 150/2231 | 2190 | 2231 |  |
| 58 | `argstest-v6__fp9` | 5.1% | 111/2190 | 2190 | 2114 |  |
| 59 | `argstest-v6__fp10` | 5.0% | 109/2190 | 2190 | 2184 |  |
| 60 | `argstest-v8__fp11` | 4.8% | 119/2479 | 2416 | 2479 |  |
| 61 | `argstest-v8__fp14` | 4.8% | 119/2479 | 2416 | 2479 |  |
| 62 | `argstest-v7__fp9` | 4.2% | 86/2059 | 2059 | 1996 |  |
