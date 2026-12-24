# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 23:14 UTC

**Git SHA**: `b2dad80831`

**Run Duration**: 29m 4s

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
| 1 | `ASnative-v5` | 107 | 4.1s |  |
| 2 | `ASnative-v6` | 110 | 4.2s |  |
| 3 | `ASnative-v7` | 110 | 3.8s |  |
| 4 | `ASnative-v8` | 110 | 1.2s |  |
| 5 | `Accessibility-v5` | 15 | 1.8s |  |
| 6 | `Accessibility-v6` | 19 | 1.8s |  |
| 7 | `Accessibility-v7` | 19 | 1.5s |  |
| 8 | `Accessibility-v8` | 19 | 1.2s |  |
| 9 | `AsBroadcaster-v5` | 11 | 1.7s |  |
| 10 | `AsBroadcaster-v6` | 121 | 3.9s |  |
| 11 | `AsBroadcaster-v7` | 121 | 3.5s |  |
| 12 | `AsBroadcaster-v8` | 121 | 1.3s |  |
| 13 | `BitmapData-v5` | 7 | 1.6s |  |
| 14 | `BitmapData-v6` | 7 | 20.4s |  |
| 15 | `BitmapData-v7` | 7 | 1.4s |  |
| 16 | `BitmapData-v8` | 417 | 37.1s |  |
| 17 | `Boolean-v5` | 38 | 2.0s |  |
| 18 | `Boolean-v6` | 38 | 1.5s |  |
| 19 | `Boolean-v7` | 38 | 2.0s |  |
| 20 | `Boolean-v8` | 38 | 1.2s |  |
| 21 | `Camera-v5` | 7 | 1.6s |  |
| 22 | `Camera-v6` | 90 | 3.0s |  |
| 23 | `Camera-v7` | 90 | 2.6s |  |
| 24 | `Camera-v8` | 90 | 1.2s |  |
| 25 | `Color-v5` | 140 | 3.8s |  |
| 26 | `Color-v6` | 171 | 4.6s |  |
| 27 | `Color-v7` | 161 | 6.0s |  |
| 28 | `Color-v8` | 161 | 1.6s |  |
| 29 | `ColorTransform-v5` | 7 | 2.0s |  |
| 30 | `ColorTransform-v6` | 7 | 0.6s |  |
| 31 | `ColorTransform-v7` | 7 | 1.7s |  |
| 32 | `ColorTransform-v8` | 55 | 3.2s |  |
| 33 | `ContextMenu-v5` | 7 | 2.2s |  |
| 34 | `ContextMenu-v6` | 7 | 0.8s |  |
| 35 | `ContextMenu-v7` | 131 | 4.6s |  |
| 36 | `ContextMenu-v8` | 131 | 1.6s |  |
| 37 | `Date-v5` | 315 | 13.4s |  |
| 38 | `Date-v6` | 357 | 14.4s |  |
| 39 | `Date-v7` | 357 | 14.7s |  |
| 40 | `Date-v8` | 357 | 1.9s |  |
| 41 | `Error-v5` | 28 | 2.4s |  |
| 42 | `Error-v6` | 31 | 2.4s |  |
| 43 | `Error-v7` | 31 | 2.1s |  |
| 44 | `Error-v8` | 31 | 1.5s |  |
| 45 | `ExternalInterface-v5` | 7 | 2.1s |  |
| 46 | `ExternalInterface-v6` | 55 | 2.8s |  |
| 47 | `ExternalInterface-v7` | 55 | 2.5s |  |
| 48 | `ExternalInterface-v8` | 118 | 4.8s |  |
| 49 | `Function-v5` | 158 | 24.5s |  |
| 50 | `Function-v5__fp13` | 158 | 0.9s |  |
| 51 | `Function-v6` | 271 | 7.7s |  |
| 52 | `Function-v7` | 272 | 7.6s |  |
| 53 | `Function-v8` | 272 | 3.5s |  |
| 54 | `Global-v5` | 172 | 8.2s |  |
| 55 | `Global-v6` | 210 | 9.7s |  |
| 56 | `Global-v7` | 182 | 8.5s |  |
| 57 | `Global-v8` | 169 | 7.7s |  |
| 58 | `HitTest-v6` | 88 | 5.8s |  |
| 59 | `HitTest-v7` | 88 | 27.7s |  |
| 60 | `HitTest-v8` | 88 | 3.9s |  |
| 61 | `Instance-v5` | 52 | 2.8s |  |
| 62 | `Instance-v6` | 52 | 1.5s |  |
| 63 | `Instance-v7` | 52 | 2.4s |  |
| 64 | `Instance-v8` | 52 | 1.4s |  |
| 65 | `Key-v5` | 51 | 2.7s |  |
| 66 | `Key-v6` | 55 | 2.9s |  |
| 67 | `Key-v7` | 55 | 2.4s |  |
| 68 | `Key-v8` | 55 | 3.0s |  |
| 69 | `LoadVars-v5` | 8 | 2.1s |  |
| 70 | `LoadVars-v6` | 152 | 5.4s |  |
| 71 | `LoadVars-v7` | 152 | 5.1s |  |
| 72 | `LoadVars-v8` | 152 | 2.2s |  |
| 73 | `LocalConnection-v5` | 7 | 2.1s |  |
| 74 | `LocalConnection-v6` | 58 | 3.1s |  |
| 75 | `LocalConnection-v7` | 58 | 2.7s |  |
| 76 | `LocalConnection-v8` | 58 | 1.6s |  |
| 77 | `Math-v5` | 278 | 13.4s |  |
| 78 | `Math-v6` | 278 | 1.0s |  |
| 79 | `Math-v7` | 287 | 13.9s |  |
| 80 | `Math-v8` | 287 | 1.9s |  |
| 81 | `Matrix-v5` | 7 | 2.5s |  |
| 82 | `Matrix-v6` | 168 | 8.0s |  |
| 83 | `Matrix-v7` | 168 | 8.1s |  |
| 84 | `Matrix-v8` | 168 | 2.0s |  |
| 85 | `Microphone-v5` | 6 | 1.8s |  |
| 86 | `Microphone-v6` | 79 | 4.0s |  |
| 87 | `Microphone-v7` | 79 | 3.5s |  |
| 88 | `Microphone-v8` | 79 | 1.9s |  |
| 89 | `Mouse-v5` | 13 | 2.6s |  |
| 90 | `Mouse-v6` | 21 | 2.8s |  |
| 91 | `Mouse-v7` | 21 | 2.3s |  |
| 92 | `Mouse-v8` | 21 | 1.8s |  |
| 93 | `MovieClip-v5` | 363 | 14.1s |  |
| 94 | `MovieClip-v6` | 936 | 43.1s |  |
| 95 | `MovieClip-v7` | 969 | 2.7s |  |
| 96 | `MovieClip-v8` | 1087 | 44.1s |  |
| 97 | `MovieClipLoader-v5` | 6 | 1.7s |  |
| 98 | `MovieClipLoader-v6` | 6 | 0.5s |  |
| 99 | `MovieClipLoader-v7` | 165 | 3.7s |  |
| 100 | `MovieClipLoader-v8` | 165 | 2.4s |  |
| 101 | `NetConnection-v5` | 7 | 2.1s |  |
| 102 | `NetConnection-v6` | 126 | 4.8s |  |
| 103 | `NetConnection-v7` | 126 | 5.0s |  |
| 104 | `NetConnection-v8` | 126 | 1.6s |  |
| 105 | `NetStream-v5` | 6 | 2.0s |  |
| 106 | `NetStream-v6` | 80 | 3.6s |  |
| 107 | `NetStream-v7` | 80 | 3.3s |  |
| 108 | `NetStream-v8` | 80 | 23.1s |  |
| 109 | `Number-v5` | 244 | 7.8s |  |
| 110 | `Number-v6` | 239 | 7.3s |  |
| 111 | `Number-v7` | 237 | 7.4s |  |
| 112 | `Number-v8` | 237 | 1.4s |  |
| 113 | `Object-v5` | 145 | 4.6s |  |
| 114 | `Object-v5__fp18` | 145 | 0.9s |  |
| 115 | `Object-v6` | 333 | 10.6s |  |
| 116 | `Object-v6__fp18` | 333 | 0.9s |  |
| 117 | `Object-v7` | 333 | 13.8s |  |
| 118 | `Object-v7__fp18` | 333 | 1.5s |  |
| 119 | `Object-v8` | 333 | 2.6s |  |
| 120 | `Object-v8__fp18` | 333 | 1.5s |  |
| 121 | `Point-v5` | 7 | 2.5s |  |
| 122 | `Point-v6` | 7 | 0.8s |  |
| 123 | `Point-v7` | 7 | 2.0s |  |
| 124 | `Point-v8` | 193 | 6.6s |  |
| 125 | `Random-v5` | 30 | 2.1s |  |
| 126 | `Random-v6` | 30 | 0.5s |  |
| 127 | `Random-v7` | 30 | 1.8s |  |
| 128 | `Random-v8` | 30 | 1.2s |  |
| 129 | `Rectangle-v5` | 7 | 1.7s |  |
| 130 | `Rectangle-v6` | 7 | 0.5s |  |
| 131 | `Rectangle-v7` | 7 | 1.4s |  |
| 132 | `Rectangle-v8` | 166 | 5.5s |  |
| 133 | `Selection-v5` | 21 | 1.9s |  |
| 134 | `Selection-v6` | 125 | 4.2s |  |
| 135 | `Selection-v7` | 125 | 4.0s |  |
| 136 | `Selection-v8` | 125 | 23.2s |  |
| 137 | `Sound-v5` | 100 | 3.8s |  |
| 138 | `Sound-v6` | 121 | 3.9s |  |
| 139 | `Sound-v7` | 121 | 3.5s |  |
| 140 | `Sound-v8` | 121 | 1.5s |  |
| 141 | `Stage-v5` | 38 | 2.1s |  |
| 142 | `String-v5` | 358 | 13.2s |  |
| 143 | `String-v6` | 377 | 14.2s |  |
| 144 | `String-v7` | 377 | 14.4s |  |
| 145 | `String-v8` | 377 | 1.7s |  |
| 146 | `System-v5` | 67 | 3.0s |  |
| 147 | `System-v6` | 100 | 3.7s |  |
| 148 | `System-v7` | 101 | 3.9s |  |
| 149 | `System-v8` | 101 | 1.4s |  |
| 150 | `TextField-v5` | 12 | 1.9s |  |
| 151 | `TextField-v6` | 545 | 19.6s |  |
| 152 | `TextField-v6__fp13` | 545 | 1.1s |  |
| 153 | `TextField-v7` | 570 | 20.8s |  |
| 154 | `TextField-v7__fp13` | 570 | 1.1s |  |
| 155 | `TextField-v8` | 571 | 20.6s |  |
| 156 | `TextField-v8__fp13` | 571 | 1.1s |  |
| 157 | `TextFieldHTML-v5` | 6 | 2.3s |  |
| 158 | `TextFieldHTML-v6` | 37 | 3.1s |  |
| 159 | `TextFieldHTML-v7` | 37 | 2.6s |  |
| 160 | `TextFieldHTML-v8` | 37 | 1.7s |  |
| 161 | `TextFormat-v5` | 128 | 5.7s |  |
| 162 | `TextFormat-v6` | 128 | 0.8s |  |
| 163 | `TextSnapshot-v5` | 7 | 1.7s |  |
| 164 | `TextSnapshot-v6` | 173 | 6.4s |  |
| 165 | `TextSnapshot-v7` | 173 | 6.4s |  |
| 166 | `TextSnapshot-v8` | 173 | 1.3s |  |
| 167 | `Transform-v5` | 7 | 1.6s |  |
| 168 | `Transform-v6` | 7 | 1.2s |  |
| 169 | `Transform-v7` | 7 | 1.3s |  |
| 170 | `Transform-v8` | 101 | 3.9s |  |
| 171 | `Try-v5` | 20 | 2.1s |  |
| 172 | `Try-v6` | 20 | 0.5s |  |
| 173 | `Try-v7` | 20 | 1.8s |  |
| 174 | `Try-v8` | 20 | 30.0s |  |
| 175 | `Video-v5` | 7 | 2.7s |  |
| 176 | `Video-v6` | 85 | 4.5s |  |
| 177 | `Video-v7` | 85 | 4.0s |  |
| 178 | `Video-v8` | 85 | 2.0s |  |
| 179 | `XML-v5` | 449 | 16.4s |  |
| 180 | `XML-v6` | 486 | 17.9s |  |
| 181 | `XML-v7` | 486 | 17.6s |  |
| 182 | `XML-v8` | 465 | 5.5s |  |
| 183 | `XMLNode-v5` | 207 | 10.1s |  |
| 184 | `XMLNode-v6` | 207 | 10.1s |  |
| 185 | `XMLNode-v7` | 207 | 8.9s |  |
| 186 | `XMLNode-v8` | 207 | 2.2s |  |
| 187 | `XMLSocket-v5` | 35 | 2.6s |  |
| 188 | `XMLSocket-v6` | 35 | 2.6s |  |
| 189 | `XMLSocket-v7` | 35 | 2.2s |  |
| 190 | `XMLSocket-v8` | 35 | 1.6s |  |
| 191 | `argstest-v5` | 4 | 2.2s |  |
| 192 | `array-v5` | 560 | 31.2s |  |
| 193 | `array-v6` | 644 | 36.7s |  |
| 194 | `array-v7` | 654 | 38.7s |  |
| 195 | `array-v8` | 654 | 3.6s |  |
| 196 | `case-v5` | 39 | 3.2s |  |
| 197 | `case-v6` | 73 | 4.2s |  |
| 198 | `case-v7` | 67 | 4.0s |  |
| 199 | `case-v8` | 67 | 1.9s |  |
| 200 | `delete-v5` | 61 | 3.6s |  |
| 201 | `delete-v6` | 61 | 2.9s |  |
| 202 | `delete-v7` | 61 | 3.1s |  |
| 203 | `delete-v8` | 61 | 2.0s |  |
| 204 | `enumerate-v5` | 6 | 1.7s |  |
| 205 | `enumerate-v6` | 49 | 3.5s |  |
| 206 | `enumerate-v7` | 49 | 3.1s |  |
| 207 | `enumerate-v8` | 49 | 1.7s |  |
| 208 | `flash-v5` | 10 | 2.4s |  |
| 209 | `flash-v6` | 10 | 2.4s |  |
| 210 | `flash-v7` | 10 | 1.9s |  |
| 211 | `flash-v8` | 41 | 3.4s |  |
| 212 | `getvariable-v5` | 58 | 3.8s |  |
| 213 | `getvariable-v6` | 64 | 3.9s |  |
| 214 | `getvariable-v7` | 64 | 2.8s |  |
| 215 | `getvariable-v8` | 64 | 1.3s |  |
| 216 | `ops-v5` | 260 | 7.7s |  |
| 217 | `ops-v6` | 260 | 7.0s |  |
| 218 | `ops-v7` | 262 | 7.9s |  |
| 219 | `ops-v8` | 262 | 1.4s |  |
| 220 | `setProperty-v5` | 52 | 2.2s |  |
| 221 | `setProperty-v6` | 52 | 2.2s |  |
| 222 | `setProperty-v7` | 52 | 1.9s |  |
| 223 | `setProperty-v8` | 52 | 1.4s |  |
| 224 | `swap-v5` | 7 | 1.6s |  |
| 225 | `swap-v6` | 7 | 0.5s |  |
| 226 | `swap-v7` | 7 | 1.3s |  |
| 227 | `swap-v8` | 7 | 1.2s |  |
| 228 | `targetPath-v5` | 12 | 2.5s |  |
| 229 | `targetPath-v6` | 23 | 2.7s |  |
| 230 | `targetPath-v7` | 23 | 2.2s |  |
| 231 | `targetPath-v8` | 23 | 1.7s |  |
| 232 | `toString_valueOf-v5` | 137 | 5.8s |  |
| 233 | `toString_valueOf-v6` | 155 | 6.3s |  |
| 234 | `toString_valueOf-v7` | 155 | 5.8s |  |
| 235 | `toString_valueOf-v8` | 155 | 1.8s |  |
| 236 | `with-v5` | 49 | 4.2s |  |
| 237 | `with-v6` | 107 | 5.4s |  |
| 238 | `with-v7` | 107 | 4.9s |  |
| 239 | `with-v8` | 107 | 2.0s |  |

## Ruffle-Matched Tests

**70 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `Date-v5__fp9` | 10 | 12 | 1.2s |  |
| 2 | `Date-v6__fp9` | 10 | 11 | 15.0s |  |
| 3 | `Date-v7__fp9` | 10 | 11 | 1.3s |  |
| 4 | `Date-v8__fp9` | 10 | 11 | 1.3s |  |
| 5 | `Global-v5__fp10` | 1 | 4 | 1.5s |  |
| 6 | `Global-v5__fp9` | 2 | 5 | 1.5s |  |
| 7 | `Inheritance-v5` | 1 | 17 | 4.2s |  |
| 8 | `Inheritance-v6` | 1 | 11 | 5.6s |  |
| 9 | `Inheritance-v7` | 1 | 5 | 5.7s |  |
| 10 | `Inheritance-v8` | 1 | 5 | 1.9s |  |
| 11 | `MovieClip-v6__fp10` | 3 | 61 | 1.6s |  |
| 12 | `MovieClip-v6__fp14` | 3 | 61 | 1.6s |  |
| 13 | `MovieClip-v6__fp19` | 636 | 641 | 1.6s |  |
| 14 | `MovieClip-v6__fp9` | 2 | 62 | 1.6s |  |
| 15 | `MovieClip-v7__fp10` | 3 | 65 | 1.6s |  |
| 16 | `MovieClip-v7__fp14` | 3 | 65 | 1.7s |  |
| 17 | `MovieClip-v7__fp19` | 663 | 668 | 50.9s |  |
| 18 | `MovieClip-v7__fp9` | 2 | 66 | 1.2s |  |
| 19 | `MovieClip-v8__fp10` | 3 | 66 | 1.3s |  |
| 20 | `MovieClip-v8__fp14` | 3 | 66 | 1.3s |  |
| 21 | `MovieClip-v8__fp19` | 781 | 786 | 1.3s |  |
| 22 | `MovieClip-v8__fp9` | 10 | 69 | 1.3s |  |
| 23 | `NetConnection-v6__fp9` | 5 | 50 | 1.2s |  |
| 24 | `NetConnection-v7__fp9` | 5 | 46 | 1.2s |  |
| 25 | `NetConnection-v8__fp9` | 5 | 46 | 1.3s |  |
| 26 | `Object-v5__fp19` | 5 | 7 | 0.9s |  |
| 27 | `Object-v5__fp9` | 5 | 7 | 0.9s |  |
| 28 | `Object-v6__fp19` | 5 | 24 | 0.9s |  |
| 29 | `Object-v6__fp9` | 5 | 24 | 14.3s |  |
| 30 | `Object-v7__fp19` | 5 | 15 | 1.4s |  |
| 31 | `Object-v7__fp9` | 5 | 15 | 1.5s |  |
| 32 | `Object-v8__fp19` | 5 | 15 | 1.5s |  |
| 33 | `Object-v8__fp9` | 5 | 15 | 1.5s |  |
| 34 | `Stage-v6` | 14 | 14 | 2.4s |  |
| 35 | `Stage-v6__fp10` | 13 | 13 | 0.8s |  |
| 36 | `Stage-v6__fp9` | 12 | 12 | 0.8s |  |
| 37 | `Stage-v7` | 14 | 14 | 2.1s |  |
| 38 | `Stage-v7__fp10` | 13 | 13 | 0.8s |  |
| 39 | `Stage-v7__fp9` | 12 | 12 | 0.8s |  |
| 40 | `Stage-v8` | 14 | 14 | 2.8s |  |
| 41 | `Stage-v8__fp10` | 13 | 13 | 1.1s |  |
| 42 | `Stage-v8__fp9` | 12 | 12 | 1.0s |  |
| 43 | `TextField-v6__fp14` | 4 | 57 | 1.1s |  |
| 44 | `TextField-v6__fp16` | 2 | 57 | 1.1s |  |
| 45 | `TextField-v6__fp9` | 4 | 57 | 1.1s |  |
| 46 | `TextField-v7__fp14` | 4 | 47 | 1.1s |  |
| 47 | `TextField-v7__fp16` | 2 | 47 | 1.1s |  |
| 48 | `TextField-v7__fp9` | 4 | 47 | 1.1s |  |
| 49 | `TextField-v8__fp14` | 4 | 46 | 52.0s |  |
| 50 | `TextField-v8__fp16` | 2 | 46 | 1.6s |  |
| 51 | `TextField-v8__fp9` | 4 | 46 | 1.5s |  |
| 52 | `TextFormat-v7` | 38 | 38 | 7.3s |  |
| 53 | `TextFormat-v8` | 36 | 36 | 7.3s |  |
| 54 | `TextFormat-v8__fp9` | 36 | 36 | 1.3s |  |
| 55 | `Transform-v8__fp9` | 1 | 7 | 0.9s |  |
| 56 | `XMLNode-v5__fp10` | 21 | 41 | 1.6s |  |
| 57 | `XMLNode-v5__fp9` | 22 | 41 | 1.6s |  |
| 58 | `XMLNode-v6__fp10` | 21 | 41 | 1.6s |  |
| 59 | `XMLNode-v6__fp9` | 22 | 41 | 1.6s |  |
| 60 | `XMLNode-v7__fp10` | 21 | 41 | 0.9s |  |
| 61 | `XMLNode-v7__fp9` | 22 | 41 | 0.9s |  |
| 62 | `XMLNode-v8__fp9` | 3 | 22 | 1.6s |  |
| 63 | `flash-v8__fp9` | 4 | 5 | 1.2s |  |
| 64 | `ops-v5__fp9` | 12 | 19 | 0.9s |  |
| 65 | `ops-v6__fp9` | 12 | 21 | 0.9s |  |
| 66 | `ops-v7__fp9` | 12 | 21 | 0.9s |  |
| 67 | `setProperty-v5__fp9` | 6 | 49 | 0.9s |  |
| 68 | `setProperty-v6__fp9` | 6 | 49 | 0.9s |  |
| 69 | `setProperty-v7__fp9` | 6 | 49 | 0.9s |  |
| 70 | `setProperty-v8__fp9` | 6 | 49 | 0.9s |  |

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
