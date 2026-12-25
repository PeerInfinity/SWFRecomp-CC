# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 00:32 UTC

**Git SHA**: `ac363c83e4`

**Run Duration**: 46m 27s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **242** (65.2%) |
| Ruffle-matched | 67 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **309** (83.3%) |
| Failing | 62 |
| Total expected lines | 124051 |
| Matching lines | 83550 (67.4%) |
| Mismatched lines | 40501 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 62 | 100.0% |

## Passing Tests

**242 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `ASnative-v5` | 107 | 26.0s |  |
| 2 | `ASnative-v6` | 110 | 5.6s |  |
| 3 | `ASnative-v7` | 110 | 5.3s |  |
| 4 | `ASnative-v8` | 110 | 2.5s |  |
| 5 | `Accessibility-v5` | 15 | 3.0s |  |
| 6 | `Accessibility-v6` | 19 | 3.1s |  |
| 7 | `Accessibility-v7` | 19 | 2.7s |  |
| 8 | `Accessibility-v8` | 19 | 2.4s |  |
| 9 | `AsBroadcaster-v5` | 11 | 2.9s |  |
| 10 | `AsBroadcaster-v6` | 121 | 5.3s |  |
| 11 | `AsBroadcaster-v7` | 121 | 5.0s |  |
| 12 | `AsBroadcaster-v8` | 121 | 2.5s |  |
| 13 | `BitmapData-v5` | 7 | 2.9s |  |
| 14 | `BitmapData-v6` | 7 | 30.9s |  |
| 15 | `BitmapData-v7` | 7 | 3.8s |  |
| 16 | `BitmapData-v8` | 417 | 58.3s |  |
| 17 | `Boolean-v5` | 38 | 4.8s |  |
| 18 | `Boolean-v6` | 38 | 4.2s |  |
| 19 | `Boolean-v7` | 38 | 4.9s |  |
| 20 | `Boolean-v8` | 38 | 3.6s |  |
| 21 | `Camera-v5` | 7 | 4.3s |  |
| 22 | `Camera-v6` | 90 | 6.6s |  |
| 23 | `Camera-v7` | 90 | 6.2s |  |
| 24 | `Camera-v8` | 90 | 3.7s |  |
| 25 | `Color-v5` | 140 | 8.4s |  |
| 26 | `Color-v6` | 171 | 9.5s |  |
| 27 | `Color-v7` | 161 | 25.4s |  |
| 28 | `Color-v8` | 161 | 2.6s |  |
| 29 | `ColorTransform-v5` | 7 | 3.0s |  |
| 30 | `ColorTransform-v6` | 7 | 1.7s |  |
| 31 | `ColorTransform-v7` | 7 | 2.6s |  |
| 32 | `ColorTransform-v8` | 55 | 3.8s |  |
| 33 | `ContextMenu-v5` | 7 | 3.0s |  |
| 34 | `ContextMenu-v6` | 7 | 1.6s |  |
| 35 | `ContextMenu-v7` | 131 | 5.0s |  |
| 36 | `ContextMenu-v8` | 131 | 2.6s |  |
| 37 | `Date-v5` | 315 | 12.4s |  |
| 38 | `Date-v6` | 357 | 12.9s |  |
| 39 | `Date-v7` | 357 | 18.2s |  |
| 40 | `Date-v8` | 357 | 4.0s |  |
| 41 | `Error-v5` | 28 | 4.6s |  |
| 42 | `Error-v6` | 31 | 4.7s |  |
| 43 | `Error-v7` | 31 | 4.2s |  |
| 44 | `Error-v8` | 31 | 3.5s |  |
| 45 | `ExternalInterface-v5` | 7 | 4.2s |  |
| 46 | `ExternalInterface-v6` | 55 | 5.1s |  |
| 47 | `ExternalInterface-v7` | 55 | 4.6s |  |
| 48 | `ExternalInterface-v8` | 118 | 7.2s |  |
| 49 | `Function-v5` | 158 | 37.6s |  |
| 50 | `Function-v5__fp13` | 158 | 3.2s |  |
| 51 | `Function-v6` | 271 | 12.8s |  |
| 52 | `Function-v7` | 272 | 13.7s |  |
| 53 | `Function-v8` | 272 | 3.5s |  |
| 54 | `Global-v5` | 172 | 6.9s |  |
| 55 | `Global-v6` | 210 | 8.5s |  |
| 56 | `Global-v7` | 182 | 7.5s |  |
| 57 | `Global-v8` | 169 | 6.8s |  |
| 58 | `HitTest-v6` | 88 | 5.3s |  |
| 59 | `HitTest-v7` | 88 | 34.0s |  |
| 60 | `HitTest-v8` | 88 | 6.8s |  |
| 61 | `Instance-v5` | 52 | 5.2s |  |
| 62 | `Instance-v6` | 52 | 3.3s |  |
| 63 | `Instance-v7` | 52 | 4.7s |  |
| 64 | `Instance-v8` | 52 | 3.5s |  |
| 65 | `Key-v5` | 51 | 5.4s |  |
| 66 | `Key-v6` | 55 | 5.3s |  |
| 67 | `Key-v7` | 55 | 4.9s |  |
| 68 | `Key-v8` | 55 | 19.1s |  |
| 69 | `LoadVars-v5` | 8 | 2.7s |  |
| 70 | `LoadVars-v6` | 152 | 5.1s |  |
| 71 | `LoadVars-v7` | 152 | 4.8s |  |
| 72 | `LoadVars-v8` | 152 | 2.8s |  |
| 73 | `LocalConnection-v5` | 7 | 2.6s |  |
| 74 | `LocalConnection-v6` | 58 | 3.3s |  |
| 75 | `LocalConnection-v7` | 58 | 3.0s |  |
| 76 | `LocalConnection-v8` | 58 | 2.2s |  |
| 77 | `Math-v5` | 278 | 11.6s |  |
| 78 | `Math-v6` | 278 | 1.6s |  |
| 79 | `Math-v7` | 287 | 12.3s |  |
| 80 | `Math-v8` | 287 | 2.5s |  |
| 81 | `Matrix-v5` | 7 | 24.3s |  |
| 82 | `Matrix-v6` | 168 | 8.2s |  |
| 83 | `Matrix-v7` | 168 | 8.5s |  |
| 84 | `Matrix-v8` | 168 | 3.0s |  |
| 85 | `Microphone-v5` | 6 | 4.1s |  |
| 86 | `Microphone-v6` | 79 | 5.2s |  |
| 87 | `Microphone-v7` | 79 | 4.3s |  |
| 88 | `Microphone-v8` | 79 | 2.9s |  |
| 89 | `Mouse-v5` | 13 | 3.5s |  |
| 90 | `Mouse-v6` | 21 | 3.6s |  |
| 91 | `Mouse-v7` | 21 | 3.1s |  |
| 92 | `Mouse-v8` | 21 | 2.8s |  |
| 93 | `MovieClip-v5` | 363 | 13.7s |  |
| 94 | `MovieClip-v6` | 936 | 60.9s |  |
| 95 | `MovieClip-v7` | 969 | 43.5s |  |
| 96 | `MovieClip-v8` | 1087 | 61.5s |  |
| 97 | `MovieClipLoader-v5` | 6 | 4.0s |  |
| 98 | `MovieClipLoader-v6` | 6 | 2.1s |  |
| 99 | `MovieClipLoader-v7` | 165 | 33.4s |  |
| 100 | `MovieClipLoader-v8` | 165 | 4.6s |  |
| 101 | `NetConnection-v5` | 7 | 4.1s |  |
| 102 | `NetConnection-v6` | 126 | 7.5s |  |
| 103 | `NetConnection-v7` | 126 | 7.7s |  |
| 104 | `NetConnection-v8` | 126 | 3.5s |  |
| 105 | `NetStream-v5` | 6 | 3.9s |  |
| 106 | `NetStream-v6` | 80 | 5.2s |  |
| 107 | `NetStream-v7` | 80 | 3.3s |  |
| 108 | `NetStream-v8` | 80 | 28.4s |  |
| 109 | `Number-v5` | 244 | 2.5s |  |
| 110 | `Number-v6` | 239 | 2.4s |  |
| 111 | `Number-v7` | 237 | 2.4s |  |
| 112 | `Number-v8` | 237 | 2.4s |  |
| 113 | `Object-v5` | 145 | 2.4s |  |
| 114 | `Object-v5__fp18` | 145 | 2.2s |  |
| 115 | `Object-v6` | 333 | 2.5s |  |
| 116 | `Object-v6__fp18` | 333 | 2.2s |  |
| 117 | `Object-v7` | 333 | 13.9s |  |
| 118 | `Object-v7__fp18` | 333 | 2.7s |  |
| 119 | `Object-v8` | 333 | 3.6s |  |
| 120 | `Object-v8__fp18` | 333 | 2.7s |  |
| 121 | `Point-v5` | 7 | 3.5s |  |
| 122 | `Point-v6` | 7 | 1.9s |  |
| 123 | `Point-v7` | 7 | 3.1s |  |
| 124 | `Point-v8` | 193 | 27.9s |  |
| 125 | `Random-v5` | 30 | 3.2s |  |
| 126 | `Random-v6` | 30 | 1.6s |  |
| 127 | `Random-v7` | 30 | 2.9s |  |
| 128 | `Random-v8` | 30 | 2.4s |  |
| 129 | `Rectangle-v5` | 7 | 2.9s |  |
| 130 | `Rectangle-v6` | 7 | 1.6s |  |
| 131 | `Rectangle-v7` | 7 | 2.5s |  |
| 132 | `Rectangle-v8` | 166 | 6.4s |  |
| 133 | `Selection-v5` | 21 | 3.1s |  |
| 134 | `Selection-v6` | 125 | 5.3s |  |
| 135 | `Selection-v7` | 125 | 5.0s |  |
| 136 | `Selection-v8` | 125 | 25.8s |  |
| 137 | `Sound-v5` | 100 | 5.1s |  |
| 138 | `Sound-v6` | 121 | 5.5s |  |
| 139 | `Sound-v7` | 121 | 4.8s |  |
| 140 | `Sound-v8` | 121 | 2.7s |  |
| 141 | `Stage-v5` | 38 | 3.3s |  |
| 142 | `Stage-v6` | 62 | 24.0s |  |
| 143 | `Stage-v7` | 62 | 3.4s |  |
| 144 | `Stage-v8` | 62 | 30.5s |  |
| 145 | `String-v5` | 358 | 43.5s |  |
| 146 | `String-v6` | 377 | 19.1s |  |
| 147 | `String-v7` | 377 | 18.8s |  |
| 148 | `String-v8` | 377 | 3.5s |  |
| 149 | `System-v5` | 67 | 4.8s |  |
| 150 | `System-v6` | 100 | 5.7s |  |
| 151 | `System-v7` | 101 | 5.8s |  |
| 152 | `System-v8` | 101 | 3.2s |  |
| 153 | `TextField-v5` | 12 | 3.7s |  |
| 154 | `TextField-v6` | 545 | 51.5s |  |
| 155 | `TextField-v6__fp13` | 545 | 3.5s |  |
| 156 | `TextField-v7` | 570 | 27.6s |  |
| 157 | `TextField-v7__fp13` | 570 | 3.5s |  |
| 158 | `TextField-v8` | 571 | 27.7s |  |
| 159 | `TextField-v8__fp13` | 571 | 3.5s |  |
| 160 | `TextFieldHTML-v5` | 6 | 2.8s |  |
| 161 | `TextFieldHTML-v6` | 37 | 3.3s |  |
| 162 | `TextFieldHTML-v7` | 37 | 3.0s |  |
| 163 | `TextFieldHTML-v8` | 37 | 2.4s |  |
| 164 | `TextFormat-v5` | 128 | 5.1s |  |
| 165 | `TextFormat-v6` | 128 | 1.7s |  |
| 166 | `TextSnapshot-v5` | 7 | 23.4s |  |
| 167 | `TextSnapshot-v6` | 173 | 7.4s |  |
| 168 | `TextSnapshot-v7` | 173 | 7.0s |  |
| 169 | `TextSnapshot-v8` | 173 | 2.5s |  |
| 170 | `Transform-v5` | 7 | 2.9s |  |
| 171 | `Transform-v6` | 7 | 2.4s |  |
| 172 | `Transform-v7` | 7 | 2.6s |  |
| 173 | `Transform-v8` | 101 | 5.3s |  |
| 174 | `Try-v5` | 20 | 3.8s |  |
| 175 | `Try-v6` | 20 | 1.7s |  |
| 176 | `Try-v7` | 20 | 3.4s |  |
| 177 | `Try-v8` | 20 | 24.1s |  |
| 178 | `Video-v5` | 7 | 2.9s |  |
| 179 | `Video-v6` | 85 | 4.0s |  |
| 180 | `Video-v7` | 85 | 3.6s |  |
| 181 | `Video-v8` | 85 | 2.4s |  |
| 182 | `XML-v5` | 449 | 12.7s |  |
| 183 | `XML-v6` | 486 | 14.2s |  |
| 184 | `XML-v7` | 486 | 13.4s |  |
| 185 | `XML-v8` | 465 | 4.8s |  |
| 186 | `XMLNode-v5` | 207 | 10.0s |  |
| 187 | `XMLNode-v6` | 207 | 10.2s |  |
| 188 | `XMLNode-v7` | 207 | 8.9s |  |
| 189 | `XMLNode-v8` | 207 | 3.3s |  |
| 190 | `XMLSocket-v5` | 35 | 30.2s |  |
| 191 | `XMLSocket-v6` | 35 | 4.4s |  |
| 192 | `XMLSocket-v7` | 35 | 4.0s |  |
| 193 | `XMLSocket-v8` | 35 | 3.2s |  |
| 194 | `argstest-v5` | 4 | 4.0s |  |
| 195 | `array-v5` | 560 | 58.9s |  |
| 196 | `array-v6` | 644 | 38.6s |  |
| 197 | `array-v7` | 654 | 39.9s |  |
| 198 | `array-v8` | 654 | 5.6s |  |
| 199 | `case-v5` | 39 | 3.1s |  |
| 200 | `case-v6` | 73 | 3.6s |  |
| 201 | `case-v7` | 67 | 3.6s |  |
| 202 | `case-v8` | 67 | 2.3s |  |
| 203 | `delete-v5` | 61 | 3.3s |  |
| 204 | `delete-v6` | 61 | 2.8s |  |
| 205 | `delete-v7` | 61 | 3.0s |  |
| 206 | `delete-v8` | 61 | 2.3s |  |
| 207 | `enumerate-v5` | 6 | 26.0s |  |
| 208 | `enumerate-v6` | 49 | 4.6s |  |
| 209 | `enumerate-v7` | 49 | 4.5s |  |
| 210 | `enumerate-v8` | 49 | 3.0s |  |
| 211 | `flash-v5` | 10 | 3.8s |  |
| 212 | `flash-v6` | 10 | 3.6s |  |
| 213 | `flash-v7` | 10 | 3.5s |  |
| 214 | `flash-v8` | 41 | 4.5s |  |
| 215 | `getvariable-v5` | 58 | 5.0s |  |
| 216 | `getvariable-v6` | 65 | 5.2s |  |
| 217 | `getvariable-v7` | 66 | 4.2s |  |
| 218 | `getvariable-v8` | 66 | 2.5s |  |
| 219 | `ops-v5` | 260 | 9.2s |  |
| 220 | `ops-v6` | 260 | 9.0s |  |
| 221 | `ops-v7` | 262 | 9.6s |  |
| 222 | `ops-v8` | 262 | 2.6s |  |
| 223 | `setProperty-v5` | 52 | 26.4s |  |
| 224 | `setProperty-v6` | 52 | 4.6s |  |
| 225 | `setProperty-v7` | 52 | 4.4s |  |
| 226 | `setProperty-v8` | 52 | 3.3s |  |
| 227 | `swap-v5` | 7 | 3.6s |  |
| 228 | `swap-v6` | 7 | 2.0s |  |
| 229 | `swap-v7` | 7 | 3.1s |  |
| 230 | `swap-v8` | 7 | 2.9s |  |
| 231 | `targetPath-v5` | 12 | 22.3s |  |
| 232 | `targetPath-v6` | 23 | 3.0s |  |
| 233 | `targetPath-v7` | 23 | 2.7s |  |
| 234 | `targetPath-v8` | 23 | 2.4s |  |
| 235 | `toString_valueOf-v5` | 137 | 5.3s |  |
| 236 | `toString_valueOf-v6` | 155 | 5.5s |  |
| 237 | `toString_valueOf-v7` | 155 | 5.4s |  |
| 238 | `toString_valueOf-v8` | 155 | 2.5s |  |
| 239 | `with-v5` | 49 | 4.3s |  |
| 240 | `with-v6` | 107 | 5.3s |  |
| 241 | `with-v7` | 107 | 4.7s |  |
| 242 | `with-v8` | 107 | 2.7s |  |

## Ruffle-Matched Tests

**67 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `Date-v5__fp9` | 10 | 12 | 2.2s |  |
| 2 | `Date-v6__fp9` | 10 | 11 | 44.2s |  |
| 3 | `Date-v7__fp9` | 10 | 11 | 3.3s |  |
| 4 | `Date-v8__fp9` | 10 | 11 | 3.4s |  |
| 5 | `Global-v5__fp10` | 1 | 4 | 2.2s |  |
| 6 | `Global-v5__fp9` | 2 | 5 | 2.2s |  |
| 7 | `Inheritance-v5` | 1 | 17 | 7.1s |  |
| 8 | `Inheritance-v6` | 1 | 11 | 9.2s |  |
| 9 | `Inheritance-v7` | 1 | 5 | 9.4s |  |
| 10 | `Inheritance-v8` | 1 | 5 | 4.1s |  |
| 11 | `MovieClip-v6__fp10` | 3 | 61 | 2.5s |  |
| 12 | `MovieClip-v6__fp14` | 3 | 61 | 2.5s |  |
| 13 | `MovieClip-v6__fp19` | 636 | 641 | 2.5s |  |
| 14 | `MovieClip-v6__fp9` | 2 | 62 | 2.5s |  |
| 15 | `MovieClip-v7__fp10` | 3 | 65 | 2.6s |  |
| 16 | `MovieClip-v7__fp14` | 3 | 65 | 2.6s |  |
| 17 | `MovieClip-v7__fp19` | 663 | 668 | 75.7s |  |
| 18 | `MovieClip-v7__fp9` | 2 | 66 | 3.5s |  |
| 19 | `MovieClip-v8__fp10` | 3 | 66 | 3.6s |  |
| 20 | `MovieClip-v8__fp14` | 3 | 66 | 3.6s |  |
| 21 | `MovieClip-v8__fp19` | 781 | 786 | 3.6s |  |
| 22 | `MovieClip-v8__fp9` | 10 | 69 | 3.6s |  |
| 23 | `NetConnection-v6__fp9` | 5 | 50 | 3.2s |  |
| 24 | `NetConnection-v7__fp9` | 5 | 46 | 3.1s |  |
| 25 | `NetConnection-v8__fp9` | 5 | 46 | 3.0s |  |
| 26 | `Object-v5__fp19` | 5 | 7 | 2.2s |  |
| 27 | `Object-v5__fp9` | 5 | 7 | 2.2s |  |
| 28 | `Object-v6__fp19` | 5 | 24 | 2.2s |  |
| 29 | `Object-v6__fp9` | 5 | 24 | 24.1s |  |
| 30 | `Object-v7__fp19` | 5 | 15 | 2.7s |  |
| 31 | `Object-v7__fp9` | 5 | 15 | 2.7s |  |
| 32 | `Object-v8__fp19` | 5 | 15 | 2.7s |  |
| 33 | `Object-v8__fp9` | 5 | 15 | 2.7s |  |
| 34 | `Stage-v6__fp10` | 13 | 13 | 2.1s |  |
| 35 | `Stage-v6__fp9` | 4 | 12 | 2.1s |  |
| 36 | `Stage-v7__fp10` | 13 | 13 | 2.1s |  |
| 37 | `Stage-v7__fp9` | 4 | 12 | 2.1s |  |
| 38 | `Stage-v8__fp10` | 13 | 13 | 2.7s |  |
| 39 | `Stage-v8__fp9` | 4 | 12 | 2.7s |  |
| 40 | `TextField-v6__fp14` | 4 | 57 | 3.5s |  |
| 41 | `TextField-v6__fp16` | 2 | 57 | 3.5s |  |
| 42 | `TextField-v6__fp9` | 4 | 57 | 3.5s |  |
| 43 | `TextField-v7__fp14` | 4 | 47 | 3.5s |  |
| 44 | `TextField-v7__fp16` | 2 | 47 | 3.5s |  |
| 45 | `TextField-v7__fp9` | 4 | 47 | 3.5s |  |
| 46 | `TextField-v8__fp14` | 4 | 46 | 41.1s |  |
| 47 | `TextField-v8__fp16` | 2 | 46 | 2.3s |  |
| 48 | `TextField-v8__fp9` | 4 | 46 | 2.3s |  |
| 49 | `TextFormat-v7` | 38 | 38 | 6.4s |  |
| 50 | `TextFormat-v8` | 36 | 36 | 6.3s |  |
| 51 | `TextFormat-v8__fp9` | 36 | 36 | 2.2s |  |
| 52 | `Transform-v8__fp9` | 1 | 7 | 2.2s |  |
| 53 | `XMLNode-v5__fp10` | 21 | 41 | 2.8s |  |
| 54 | `XMLNode-v5__fp9` | 22 | 41 | 2.8s |  |
| 55 | `XMLNode-v6__fp10` | 21 | 41 | 2.8s |  |
| 56 | `XMLNode-v6__fp9` | 22 | 41 | 2.8s |  |
| 57 | `XMLNode-v7__fp10` | 21 | 41 | 2.1s |  |
| 58 | `XMLNode-v7__fp9` | 22 | 41 | 2.1s |  |
| 59 | `XMLNode-v8__fp9` | 3 | 22 | 2.8s |  |
| 60 | `flash-v8__fp9` | 4 | 5 | 2.9s |  |
| 61 | `ops-v5__fp9` | 12 | 19 | 2.3s |  |
| 62 | `ops-v6__fp9` | 12 | 21 | 2.3s |  |
| 63 | `ops-v7__fp9` | 12 | 21 | 2.3s |  |
| 64 | `setProperty-v5__fp9` | 6 | 49 | 2.7s |  |
| 65 | `setProperty-v6__fp9` | 6 | 49 | 2.7s |  |
| 66 | `setProperty-v7__fp9` | 6 | 49 | 2.7s |  |
| 67 | `setProperty-v8__fp9` | 6 | 49 | 2.8s |  |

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
| 38 | `Function-v5__fp14` | 94.9% | 150/158 | 158 | 158 |  |
| 39 | `Function-v5__fp9` | 94.9% | 150/158 | 158 | 158 |  |
| 40 | `getvariable-v5__fp9` | 94.8% | 55/58 | 58 | 58 |  |
| 41 | `argstest-v7` | 39.4% | 813/2061 | 2061 | 2061 |  |
| 42 | `argstest-v6` | 37.5% | 821/2192 | 2192 | 2192 |  |
| 43 | `getvariable-v6__fp9` | 21.5% | 14/65 | 65 | 64 |  |
| 44 | `getvariable-v7__fp9` | 21.2% | 14/66 | 66 | 64 |  |
| 45 | `getvariable-v8__fp9` | 21.2% | 14/66 | 66 | 64 |  |
| 46 | `argstest-v6__fp13` | 18.8% | 412/2192 | 2192 | 2191 |  |
| 47 | `argstest-v6__fp18` | 18.8% | 412/2192 | 2192 | 2191 |  |
| 48 | `argstest-v7__fp13` | 11.1% | 228/2061 | 2061 | 2060 |  |
| 49 | `argstest-v7__fp18` | 11.1% | 228/2061 | 2061 | 2060 |  |
| 50 | `argstest-v8` | 9.2% | 225/2434 | 2418 | 2434 |  |
| 51 | `argstest-v6__fp10` | 6.4% | 141/2192 | 2192 | 2184 |  |
| 52 | `argstest-v7__fp10` | 6.2% | 127/2061 | 2061 | 2058 |  |
| 53 | `argstest-v6__fp11` | 5.2% | 115/2231 | 2192 | 2231 |  |
| 54 | `argstest-v6__fp14` | 5.2% | 115/2231 | 2192 | 2231 |  |
| 55 | `argstest-v8__fp13` | 4.9% | 119/2433 | 2418 | 2433 |  |
| 56 | `argstest-v8__fp18` | 4.9% | 119/2433 | 2418 | 2433 |  |
| 57 | `argstest-v8__fp11` | 4.9% | 121/2479 | 2418 | 2479 |  |
| 58 | `argstest-v8__fp14` | 4.9% | 121/2479 | 2418 | 2479 |  |
| 59 | `argstest-v6__fp9` | 4.3% | 95/2192 | 2192 | 2114 |  |
| 60 | `argstest-v7__fp9` | 3.3% | 67/2061 | 2061 | 1996 |  |
| 61 | `argstest-v7__fp11` | 2.9% | 62/2102 | 2061 | 2102 |  |
| 62 | `argstest-v7__fp14` | 2.9% | 62/2102 | 2061 | 2102 |  |
