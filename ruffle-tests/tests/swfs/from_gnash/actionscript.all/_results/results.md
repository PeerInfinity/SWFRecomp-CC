# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 00:48 UTC

**Git SHA**: `ac363c83e4`

**Run Duration**: 37m 14s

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
| 1 | `ASnative-v5` | 107 | 31.6s |  |
| 2 | `ASnative-v6` | 110 | 6.2s |  |
| 3 | `ASnative-v7` | 110 | 5.7s |  |
| 4 | `ASnative-v8` | 110 | 1.9s |  |
| 5 | `Accessibility-v5` | 15 | 2.7s |  |
| 6 | `Accessibility-v6` | 19 | 2.7s |  |
| 7 | `Accessibility-v7` | 19 | 2.2s |  |
| 8 | `Accessibility-v8` | 19 | 1.8s |  |
| 9 | `AsBroadcaster-v5` | 11 | 2.6s |  |
| 10 | `AsBroadcaster-v6` | 121 | 5.7s |  |
| 11 | `AsBroadcaster-v7` | 121 | 5.2s |  |
| 12 | `AsBroadcaster-v8` | 121 | 2.0s |  |
| 13 | `BitmapData-v5` | 7 | 2.5s |  |
| 14 | `BitmapData-v6` | 7 | 25.0s |  |
| 15 | `BitmapData-v7` | 7 | 1.9s |  |
| 16 | `BitmapData-v8` | 417 | 48.2s |  |
| 17 | `Boolean-v5` | 38 | 2.7s |  |
| 18 | `Boolean-v6` | 38 | 2.1s |  |
| 19 | `Boolean-v7` | 38 | 2.8s |  |
| 20 | `Boolean-v8` | 38 | 1.6s |  |
| 21 | `Camera-v5` | 7 | 2.1s |  |
| 22 | `Camera-v6` | 90 | 4.1s |  |
| 23 | `Camera-v7` | 90 | 3.9s |  |
| 24 | `Camera-v8` | 90 | 1.6s |  |
| 25 | `Color-v5` | 140 | 5.9s |  |
| 26 | `Color-v6` | 171 | 6.8s |  |
| 27 | `Color-v7` | 161 | 27.0s |  |
| 28 | `Color-v8` | 161 | 1.6s |  |
| 29 | `ColorTransform-v5` | 7 | 2.1s |  |
| 30 | `ColorTransform-v6` | 7 | 0.8s |  |
| 31 | `ColorTransform-v7` | 7 | 1.8s |  |
| 32 | `ColorTransform-v8` | 55 | 3.3s |  |
| 33 | `ContextMenu-v5` | 7 | 2.1s |  |
| 34 | `ContextMenu-v6` | 7 | 0.7s |  |
| 35 | `ContextMenu-v7` | 131 | 4.8s |  |
| 36 | `ContextMenu-v8` | 131 | 1.6s |  |
| 37 | `Date-v5` | 315 | 13.7s |  |
| 38 | `Date-v6` | 357 | 14.7s |  |
| 39 | `Date-v7` | 357 | 16.0s |  |
| 40 | `Date-v8` | 357 | 2.1s |  |
| 41 | `Error-v5` | 28 | 2.7s |  |
| 42 | `Error-v6` | 31 | 2.7s |  |
| 43 | `Error-v7` | 31 | 2.3s |  |
| 44 | `Error-v8` | 31 | 1.6s |  |
| 45 | `ExternalInterface-v5` | 7 | 2.3s |  |
| 46 | `ExternalInterface-v6` | 55 | 3.1s |  |
| 47 | `ExternalInterface-v7` | 55 | 2.7s |  |
| 48 | `ExternalInterface-v8` | 118 | 5.1s |  |
| 49 | `Function-v5` | 158 | 24.8s |  |
| 50 | `Function-v5__fp13` | 158 | 0.9s |  |
| 51 | `Function-v6` | 271 | 7.7s |  |
| 52 | `Function-v7` | 272 | 7.6s |  |
| 53 | `Function-v8` | 272 | 2.4s |  |
| 54 | `Global-v5` | 172 | 6.1s |  |
| 55 | `Global-v6` | 210 | 7.5s |  |
| 56 | `Global-v7` | 182 | 6.6s |  |
| 57 | `Global-v8` | 169 | 6.0s |  |
| 58 | `HitTest-v6` | 88 | 4.4s |  |
| 59 | `HitTest-v7` | 88 | 19.8s |  |
| 60 | `HitTest-v8` | 88 | 3.2s |  |
| 61 | `Instance-v5` | 52 | 2.1s |  |
| 62 | `Instance-v6` | 52 | 1.1s |  |
| 63 | `Instance-v7` | 52 | 1.9s |  |
| 64 | `Instance-v8` | 52 | 1.2s |  |
| 65 | `Key-v5` | 51 | 2.2s |  |
| 66 | `Key-v6` | 55 | 2.3s |  |
| 67 | `Key-v7` | 55 | 1.9s |  |
| 68 | `Key-v8` | 55 | 29.9s |  |
| 69 | `LoadVars-v5` | 8 | 2.7s |  |
| 70 | `LoadVars-v6` | 152 | 7.0s |  |
| 71 | `LoadVars-v7` | 152 | 6.3s |  |
| 72 | `LoadVars-v8` | 152 | 2.8s |  |
| 73 | `LocalConnection-v5` | 7 | 2.6s |  |
| 74 | `LocalConnection-v6` | 58 | 3.8s |  |
| 75 | `LocalConnection-v7` | 58 | 3.3s |  |
| 76 | `LocalConnection-v8` | 58 | 1.9s |  |
| 77 | `Math-v5` | 278 | 15.0s |  |
| 78 | `Math-v6` | 278 | 1.0s |  |
| 79 | `Math-v7` | 287 | 15.4s |  |
| 80 | `Math-v8` | 287 | 2.1s |  |
| 81 | `Matrix-v5` | 7 | 22.8s |  |
| 82 | `Matrix-v6` | 168 | 7.3s |  |
| 83 | `Matrix-v7` | 168 | 7.0s |  |
| 84 | `Matrix-v8` | 168 | 1.6s |  |
| 85 | `Microphone-v5` | 6 | 1.4s |  |
| 86 | `Microphone-v6` | 79 | 3.4s |  |
| 87 | `Microphone-v7` | 79 | 2.9s |  |
| 88 | `Microphone-v8` | 79 | 1.6s |  |
| 89 | `Mouse-v5` | 13 | 2.1s |  |
| 90 | `Mouse-v6` | 21 | 2.2s |  |
| 91 | `Mouse-v7` | 21 | 1.9s |  |
| 92 | `Mouse-v8` | 21 | 1.5s |  |
| 93 | `MovieClip-v5` | 363 | 12.4s |  |
| 94 | `MovieClip-v6` | 936 | 74.9s |  |
| 95 | `MovieClip-v7` | 969 | 2.7s |  |
| 96 | `MovieClip-v8` | 1087 | 2.1s |  |
| 97 | `MovieClipLoader-v5` | 6 | 0.6s |  |
| 98 | `MovieClipLoader-v6` | 6 | 0.5s |  |
| 99 | `MovieClipLoader-v7` | 165 | 24.0s |  |
| 100 | `MovieClipLoader-v8` | 165 | 2.2s |  |
| 101 | `NetConnection-v5` | 7 | 1.8s |  |
| 102 | `NetConnection-v6` | 126 | 4.2s |  |
| 103 | `NetConnection-v7` | 126 | 4.2s |  |
| 104 | `NetConnection-v8` | 126 | 1.4s |  |
| 105 | `NetStream-v5` | 6 | 1.7s |  |
| 106 | `NetStream-v6` | 80 | 3.0s |  |
| 107 | `NetStream-v7` | 80 | 2.7s |  |
| 108 | `NetStream-v8` | 80 | 35.0s |  |
| 109 | `Number-v5` | 244 | 11.5s |  |
| 110 | `Number-v6` | 239 | 11.2s |  |
| 111 | `Number-v7` | 237 | 11.3s |  |
| 112 | `Number-v8` | 237 | 2.3s |  |
| 113 | `Object-v5` | 145 | 7.6s |  |
| 114 | `Object-v5__fp18` | 145 | 1.6s |  |
| 115 | `Object-v6` | 333 | 15.7s |  |
| 116 | `Object-v6__fp18` | 333 | 1.7s |  |
| 117 | `Object-v7` | 333 | 15.2s |  |
| 118 | `Object-v7__fp18` | 333 | 1.6s |  |
| 119 | `Object-v8` | 333 | 2.9s |  |
| 120 | `Object-v8__fp18` | 333 | 1.6s |  |
| 121 | `Point-v5` | 7 | 2.8s |  |
| 122 | `Point-v6` | 7 | 0.8s |  |
| 123 | `Point-v7` | 7 | 2.2s |  |
| 124 | `Point-v8` | 193 | 34.3s |  |
| 125 | `Random-v5` | 30 | 3.0s |  |
| 126 | `Random-v6` | 30 | 0.8s |  |
| 127 | `Random-v7` | 30 | 2.5s |  |
| 128 | `Random-v8` | 30 | 1.9s |  |
| 129 | `Rectangle-v5` | 7 | 2.5s |  |
| 130 | `Rectangle-v6` | 7 | 0.8s |  |
| 131 | `Rectangle-v7` | 7 | 2.0s |  |
| 132 | `Rectangle-v8` | 166 | 7.5s |  |
| 133 | `Selection-v5` | 21 | 2.8s |  |
| 134 | `Selection-v6` | 125 | 6.0s |  |
| 135 | `Selection-v7` | 125 | 5.4s |  |
| 136 | `Selection-v8` | 125 | 32.3s |  |
| 137 | `Sound-v5` | 100 | 5.6s |  |
| 138 | `Sound-v6` | 121 | 5.7s |  |
| 139 | `Sound-v7` | 121 | 5.3s |  |
| 140 | `Sound-v8` | 121 | 2.1s |  |
| 141 | `Stage-v5` | 38 | 3.0s |  |
| 142 | `Stage-v6` | 62 | 30.0s |  |
| 143 | `Stage-v7` | 62 | 3.1s |  |
| 144 | `Stage-v8` | 62 | 22.5s |  |
| 145 | `String-v5` | 358 | 32.3s |  |
| 146 | `String-v6` | 377 | 13.3s |  |
| 147 | `String-v7` | 377 | 13.1s |  |
| 148 | `String-v8` | 377 | 1.5s |  |
| 149 | `System-v5` | 67 | 2.6s |  |
| 150 | `System-v6` | 100 | 3.1s |  |
| 151 | `System-v7` | 101 | 3.2s |  |
| 152 | `System-v8` | 101 | 1.2s |  |
| 153 | `TextField-v5` | 12 | 1.7s |  |
| 154 | `TextField-v6` | 545 | 35.7s |  |
| 155 | `TextField-v6__fp13` | 545 | 1.1s |  |
| 156 | `TextField-v7` | 570 | 19.4s |  |
| 157 | `TextField-v7__fp13` | 570 | 1.1s |  |
| 158 | `TextField-v8` | 571 | 19.6s |  |
| 159 | `TextField-v8__fp13` | 571 | 1.1s |  |
| 160 | `TextFieldHTML-v5` | 6 | 2.5s |  |
| 161 | `TextFieldHTML-v6` | 37 | 3.4s |  |
| 162 | `TextFieldHTML-v7` | 37 | 2.8s |  |
| 163 | `TextFieldHTML-v8` | 37 | 2.0s |  |
| 164 | `TextFormat-v5` | 128 | 6.0s |  |
| 165 | `TextFormat-v6` | 128 | 0.9s |  |
| 166 | `TextSnapshot-v5` | 7 | 20.2s |  |
| 167 | `TextSnapshot-v6` | 173 | 7.0s |  |
| 168 | `TextSnapshot-v7` | 173 | 6.5s |  |
| 169 | `TextSnapshot-v8` | 173 | 1.4s |  |
| 170 | `Transform-v5` | 7 | 1.8s |  |
| 171 | `Transform-v6` | 7 | 1.3s |  |
| 172 | `Transform-v7` | 7 | 1.4s |  |
| 173 | `Transform-v8` | 101 | 4.1s |  |
| 174 | `Try-v5` | 20 | 2.2s |  |
| 175 | `Try-v6` | 20 | 0.6s |  |
| 176 | `Try-v7` | 20 | 2.0s |  |
| 177 | `Try-v8` | 20 | 24.4s |  |
| 178 | `Video-v5` | 7 | 2.2s |  |
| 179 | `Video-v6` | 85 | 3.6s |  |
| 180 | `Video-v7` | 85 | 3.3s |  |
| 181 | `Video-v8` | 85 | 1.6s |  |
| 182 | `XML-v5` | 449 | 14.4s |  |
| 183 | `XML-v6` | 486 | 15.6s |  |
| 184 | `XML-v7` | 486 | 15.3s |  |
| 185 | `XML-v8` | 465 | 4.8s |  |
| 186 | `XMLNode-v5` | 207 | 7.5s |  |
| 187 | `XMLNode-v6` | 207 | 7.5s |  |
| 188 | `XMLNode-v7` | 207 | 6.7s |  |
| 189 | `XMLNode-v8` | 207 | 1.4s |  |
| 190 | `XMLSocket-v5` | 35 | 30.2s |  |
| 191 | `XMLSocket-v6` | 35 | 3.1s |  |
| 192 | `XMLSocket-v7` | 35 | 2.8s |  |
| 193 | `XMLSocket-v8` | 35 | 1.8s |  |
| 194 | `argstest-v5` | 4 | 2.5s |  |
| 195 | `array-v5` | 560 | 56.0s |  |
| 196 | `array-v6` | 644 | 35.7s |  |
| 197 | `array-v7` | 654 | 37.8s |  |
| 198 | `array-v8` | 654 | 3.8s |  |
| 199 | `case-v5` | 39 | 3.0s |  |
| 200 | `case-v6` | 73 | 3.8s |  |
| 201 | `case-v7` | 67 | 3.8s |  |
| 202 | `case-v8` | 67 | 1.7s |  |
| 203 | `delete-v5` | 61 | 3.3s |  |
| 204 | `delete-v6` | 61 | 2.7s |  |
| 205 | `delete-v7` | 61 | 2.9s |  |
| 206 | `delete-v8` | 61 | 1.8s |  |
| 207 | `enumerate-v5` | 6 | 29.1s |  |
| 208 | `enumerate-v6` | 49 | 4.2s |  |
| 209 | `enumerate-v7` | 49 | 3.5s |  |
| 210 | `enumerate-v8` | 49 | 2.0s |  |
| 211 | `flash-v5` | 10 | 2.7s |  |
| 212 | `flash-v6` | 10 | 2.7s |  |
| 213 | `flash-v7` | 10 | 2.2s |  |
| 214 | `flash-v8` | 41 | 3.6s |  |
| 215 | `getvariable-v5` | 58 | 4.1s |  |
| 216 | `getvariable-v6` | 65 | 4.3s |  |
| 217 | `getvariable-v7` | 66 | 2.5s |  |
| 218 | `getvariable-v8` | 66 | 1.2s |  |
| 219 | `ops-v5` | 260 | 6.9s |  |
| 220 | `ops-v6` | 260 | 6.5s |  |
| 221 | `ops-v7` | 262 | 7.0s |  |
| 222 | `ops-v8` | 262 | 1.3s |  |
| 223 | `setProperty-v5` | 52 | 23.0s |  |
| 224 | `setProperty-v6` | 52 | 2.6s |  |
| 225 | `setProperty-v7` | 52 | 2.3s |  |
| 226 | `setProperty-v8` | 52 | 1.5s |  |
| 227 | `swap-v5` | 7 | 1.7s |  |
| 228 | `swap-v6` | 7 | 0.5s |  |
| 229 | `swap-v7` | 7 | 1.3s |  |
| 230 | `swap-v8` | 7 | 1.2s |  |
| 231 | `targetPath-v5` | 12 | 29.5s |  |
| 232 | `targetPath-v6` | 23 | 2.8s |  |
| 233 | `targetPath-v7` | 23 | 2.3s |  |
| 234 | `targetPath-v8` | 23 | 1.8s |  |
| 235 | `toString_valueOf-v5` | 137 | 6.0s |  |
| 236 | `toString_valueOf-v6` | 155 | 6.5s |  |
| 237 | `toString_valueOf-v7` | 155 | 6.0s |  |
| 238 | `toString_valueOf-v8` | 155 | 1.9s |  |
| 239 | `with-v5` | 49 | 4.2s |  |
| 240 | `with-v6` | 107 | 5.6s |  |
| 241 | `with-v7` | 107 | 5.2s |  |
| 242 | `with-v8` | 107 | 2.2s |  |

## Ruffle-Matched Tests

**67 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `Date-v5__fp9` | 10 | 12 | 1.2s |  |
| 2 | `Date-v6__fp9` | 10 | 11 | 41.9s |  |
| 3 | `Date-v7__fp9` | 10 | 11 | 1.4s |  |
| 4 | `Date-v8__fp9` | 10 | 11 | 1.3s |  |
| 5 | `Global-v5__fp10` | 1 | 4 | 1.0s |  |
| 6 | `Global-v5__fp9` | 2 | 5 | 1.1s |  |
| 7 | `Inheritance-v5` | 1 | 17 | 3.5s |  |
| 8 | `Inheritance-v6` | 1 | 11 | 4.9s |  |
| 9 | `Inheritance-v7` | 1 | 5 | 5.3s |  |
| 10 | `Inheritance-v8` | 1 | 5 | 1.6s |  |
| 11 | `MovieClip-v6__fp10` | 3 | 61 | 1.8s |  |
| 12 | `MovieClip-v6__fp14` | 3 | 61 | 1.7s |  |
| 13 | `MovieClip-v6__fp19` | 636 | 641 | 1.7s |  |
| 14 | `MovieClip-v6__fp9` | 2 | 62 | 1.7s |  |
| 15 | `MovieClip-v7__fp10` | 3 | 65 | 2.2s |  |
| 16 | `MovieClip-v7__fp14` | 3 | 65 | 1.8s |  |
| 17 | `MovieClip-v7__fp19` | 663 | 668 | 29.6s |  |
| 18 | `MovieClip-v7__fp9` | 2 | 66 | 0.9s |  |
| 19 | `MovieClip-v8__fp10` | 3 | 66 | 0.9s |  |
| 20 | `MovieClip-v8__fp14` | 3 | 66 | 0.9s |  |
| 21 | `MovieClip-v8__fp19` | 781 | 786 | 0.9s |  |
| 22 | `MovieClip-v8__fp9` | 10 | 69 | 0.9s |  |
| 23 | `NetConnection-v6__fp9` | 5 | 50 | 0.9s |  |
| 24 | `NetConnection-v7__fp9` | 5 | 46 | 0.9s |  |
| 25 | `NetConnection-v8__fp9` | 5 | 46 | 0.9s |  |
| 26 | `Object-v5__fp19` | 5 | 7 | 1.6s |  |
| 27 | `Object-v5__fp9` | 5 | 7 | 1.6s |  |
| 28 | `Object-v6__fp19` | 5 | 24 | 1.7s |  |
| 29 | `Object-v6__fp9` | 5 | 24 | 44.6s |  |
| 30 | `Object-v7__fp19` | 5 | 15 | 1.6s |  |
| 31 | `Object-v7__fp9` | 5 | 15 | 1.7s |  |
| 32 | `Object-v8__fp19` | 5 | 15 | 1.7s |  |
| 33 | `Object-v8__fp9` | 5 | 15 | 1.7s |  |
| 34 | `Stage-v6__fp10` | 13 | 13 | 1.3s |  |
| 35 | `Stage-v6__fp9` | 4 | 12 | 1.3s |  |
| 36 | `Stage-v7__fp10` | 13 | 13 | 1.3s |  |
| 37 | `Stage-v7__fp9` | 4 | 12 | 1.3s |  |
| 38 | `Stage-v8__fp10` | 13 | 13 | 0.8s |  |
| 39 | `Stage-v8__fp9` | 4 | 12 | 0.8s |  |
| 40 | `TextField-v6__fp14` | 4 | 57 | 1.2s |  |
| 41 | `TextField-v6__fp16` | 2 | 57 | 1.2s |  |
| 42 | `TextField-v6__fp9` | 4 | 57 | 1.1s |  |
| 43 | `TextField-v7__fp14` | 4 | 47 | 1.2s |  |
| 44 | `TextField-v7__fp16` | 2 | 47 | 1.2s |  |
| 45 | `TextField-v7__fp9` | 4 | 47 | 1.2s |  |
| 46 | `TextField-v8__fp14` | 4 | 46 | 52.8s |  |
| 47 | `TextField-v8__fp16` | 2 | 46 | 1.7s |  |
| 48 | `TextField-v8__fp9` | 4 | 46 | 1.7s |  |
| 49 | `TextFormat-v7` | 38 | 38 | 7.9s |  |
| 50 | `TextFormat-v8` | 36 | 36 | 7.9s |  |
| 51 | `TextFormat-v8__fp9` | 36 | 36 | 1.5s |  |
| 52 | `Transform-v8__fp9` | 1 | 7 | 1.0s |  |
| 53 | `XMLNode-v5__fp10` | 21 | 41 | 1.0s |  |
| 54 | `XMLNode-v5__fp9` | 22 | 41 | 1.0s |  |
| 55 | `XMLNode-v6__fp10` | 21 | 41 | 1.0s |  |
| 56 | `XMLNode-v6__fp9` | 22 | 41 | 1.0s |  |
| 57 | `XMLNode-v7__fp10` | 21 | 41 | 0.6s |  |
| 58 | `XMLNode-v7__fp9` | 22 | 41 | 0.6s |  |
| 59 | `XMLNode-v8__fp9` | 3 | 22 | 0.9s |  |
| 60 | `flash-v8__fp9` | 4 | 5 | 1.4s |  |
| 61 | `ops-v5__fp9` | 12 | 19 | 0.9s |  |
| 62 | `ops-v6__fp9` | 12 | 21 | 0.9s |  |
| 63 | `ops-v7__fp9` | 12 | 21 | 0.9s |  |
| 64 | `setProperty-v5__fp9` | 6 | 49 | 0.9s |  |
| 65 | `setProperty-v6__fp9` | 6 | 49 | 0.9s |  |
| 66 | `setProperty-v7__fp9` | 6 | 49 | 0.9s |  |
| 67 | `setProperty-v8__fp9` | 6 | 49 | 0.9s |  |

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
