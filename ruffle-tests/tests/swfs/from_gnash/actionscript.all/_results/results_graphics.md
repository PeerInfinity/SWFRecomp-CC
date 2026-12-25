# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 17:59 UTC

**Git SHA**: `3974aed132`

**Run Duration**: 32m 37s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **246** (66.3%) |
| Ruffle-matched | 66 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **312** (84.1%) |
| Failing | 59 |
| Total expected lines | 124051 |
| Matching lines | 88952 (71.7%) |
| Mismatched lines | 35099 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 59 | 100.0% |

## Passing Tests

**246 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `ASnative-v5` | 107 | 7.9s |  |
| 2 | `ASnative-v6` | 110 | 7.7s |  |
| 3 | `ASnative-v7` | 110 | 7.2s |  |
| 4 | `ASnative-v8` | 110 | 3.0s |  |
| 5 | `Accessibility-v5` | 15 | 4.0s |  |
| 6 | `Accessibility-v6` | 19 | 4.0s |  |
| 7 | `Accessibility-v7` | 19 | 3.4s |  |
| 8 | `Accessibility-v8` | 19 | 3.0s |  |
| 9 | `AsBroadcaster-v5` | 11 | 3.8s |  |
| 10 | `AsBroadcaster-v6` | 121 | 7.1s |  |
| 11 | `AsBroadcaster-v7` | 121 | 6.6s |  |
| 12 | `AsBroadcaster-v8` | 121 | 3.0s |  |
| 13 | `BitmapData-v5` | 7 | 3.8s |  |
| 14 | `BitmapData-v6` | 7 | 4.0s |  |
| 15 | `BitmapData-v7` | 7 | 3.3s |  |
| 16 | `BitmapData-v8` | 417 | 31.6s |  |
| 17 | `Boolean-v5` | 38 | 4.4s |  |
| 18 | `Boolean-v6` | 38 | 3.5s |  |
| 19 | `Boolean-v7` | 38 | 4.4s |  |
| 20 | `Boolean-v8` | 38 | 2.9s |  |
| 21 | `Camera-v5` | 7 | 3.8s |  |
| 22 | `Camera-v6` | 90 | 6.1s |  |
| 23 | `Camera-v7` | 90 | 5.5s |  |
| 24 | `Camera-v8` | 90 | 3.0s |  |
| 25 | `Color-v5` | 140 | 7.4s |  |
| 26 | `Color-v6` | 171 | 8.7s |  |
| 27 | `Color-v7` | 161 | 6.3s |  |
| 28 | `Color-v8` | 161 | 2.2s |  |
| 29 | `ColorTransform-v5` | 7 | 2.8s |  |
| 30 | `ColorTransform-v6` | 7 | 2.0s |  |
| 31 | `ColorTransform-v7` | 7 | 2.3s |  |
| 32 | `ColorTransform-v8` | 55 | 3.7s |  |
| 33 | `ContextMenu-v5` | 7 | 2.7s |  |
| 34 | `ContextMenu-v6` | 7 | 1.9s |  |
| 35 | `ContextMenu-v7` | 131 | 4.9s |  |
| 36 | `ContextMenu-v8` | 131 | 2.2s |  |
| 37 | `Date-v5` | 315 | 12.9s |  |
| 38 | `Date-v6` | 357 | 13.7s |  |
| 39 | `Date-v7` | 357 | 15.8s |  |
| 40 | `Date-v8` | 357 | 2.8s |  |
| 41 | `Error-v5` | 28 | 3.5s |  |
| 42 | `Error-v6` | 31 | 3.5s |  |
| 43 | `Error-v7` | 31 | 3.0s |  |
| 44 | `Error-v8` | 31 | 2.4s |  |
| 45 | `ExternalInterface-v5` | 7 | 3.1s |  |
| 46 | `ExternalInterface-v6` | 55 | 3.8s |  |
| 47 | `ExternalInterface-v7` | 55 | 3.4s |  |
| 48 | `ExternalInterface-v8` | 118 | 5.7s |  |
| 49 | `Function-v5` | 158 | 8.7s |  |
| 50 | `Function-v5__fp13` | 158 | 2.6s |  |
| 51 | `Function-v6` | 271 | 12.8s |  |
| 52 | `Function-v7` | 272 | 12.9s |  |
| 53 | `Function-v8` | 272 | 4.8s |  |
| 54 | `Global-v5` | 172 | 9.7s |  |
| 55 | `Global-v6` | 210 | 11.1s |  |
| 56 | `Global-v7` | 182 | 9.7s |  |
| 57 | `Global-v8` | 169 | 9.1s |  |
| 58 | `HitTest-v6` | 88 | 7.2s |  |
| 59 | `HitTest-v7` | 88 | 5.1s |  |
| 60 | `HitTest-v8` | 88 | 4.5s |  |
| 61 | `Instance-v5` | 52 | 3.2s |  |
| 62 | `Instance-v6` | 52 | 2.5s |  |
| 63 | `Instance-v7` | 52 | 2.8s |  |
| 64 | `Instance-v8` | 52 | 1.9s |  |
| 65 | `Key-v5` | 51 | 3.1s |  |
| 66 | `Key-v6` | 55 | 3.2s |  |
| 67 | `Key-v7` | 55 | 2.9s |  |
| 68 | `Key-v8` | 55 | 3.5s |  |
| 69 | `LoadVars-v5` | 8 | 2.7s |  |
| 70 | `LoadVars-v6` | 152 | 5.3s |  |
| 71 | `LoadVars-v7` | 152 | 4.8s |  |
| 72 | `LoadVars-v8` | 152 | 2.7s |  |
| 73 | `LocalConnection-v5` | 7 | 2.6s |  |
| 74 | `LocalConnection-v6` | 58 | 3.5s |  |
| 75 | `LocalConnection-v7` | 58 | 3.1s |  |
| 76 | `LocalConnection-v8` | 58 | 2.1s |  |
| 77 | `Math-v5` | 278 | 11.9s |  |
| 78 | `Math-v6` | 278 | 2.1s |  |
| 79 | `Math-v7` | 287 | 12.5s |  |
| 80 | `Math-v8` | 287 | 2.2s |  |
| 81 | `Matrix-v5` | 7 | 3.1s |  |
| 82 | `Matrix-v6` | 168 | 8.2s |  |
| 83 | `Matrix-v7` | 168 | 8.2s |  |
| 84 | `Matrix-v8` | 168 | 2.3s |  |
| 85 | `Microphone-v5` | 6 | 2.5s |  |
| 86 | `Microphone-v6` | 79 | 3.7s |  |
| 87 | `Microphone-v7` | 79 | 3.0s |  |
| 88 | `Microphone-v8` | 79 | 1.9s |  |
| 89 | `Mouse-v5` | 13 | 2.6s |  |
| 90 | `Mouse-v6` | 21 | 2.6s |  |
| 91 | `Mouse-v7` | 21 | 2.2s |  |
| 92 | `Mouse-v8` | 21 | 1.8s |  |
| 93 | `MovieClip-v5` | 363 | 10.8s |  |
| 94 | `MovieClip-v6` | 936 | 44.5s |  |
| 95 | `MovieClip-v7` | 969 | 46.9s |  |
| 96 | `MovieClip-v8` | 1087 | 54.6s |  |
| 97 | `MovieClipLoader-v5` | 6 | 2.8s |  |
| 98 | `MovieClipLoader-v6` | 6 | 2.0s |  |
| 99 | `MovieClipLoader-v7` | 165 | 6.1s |  |
| 100 | `MovieClipLoader-v8` | 165 | 3.1s |  |
| 101 | `NetConnection-v5` | 7 | 2.8s |  |
| 102 | `NetConnection-v6` | 126 | 5.1s |  |
| 103 | `NetConnection-v7` | 126 | 5.2s |  |
| 104 | `NetConnection-v8` | 126 | 2.3s |  |
| 105 | `NetStream-v5` | 6 | 2.7s |  |
| 106 | `NetStream-v6` | 80 | 4.0s |  |
| 107 | `NetStream-v7` | 80 | 3.6s |  |
| 108 | `NetStream-v8` | 80 | 4.0s |  |
| 109 | `Number-v5` | 244 | 7.7s |  |
| 110 | `Number-v6` | 239 | 7.5s |  |
| 111 | `Number-v7` | 237 | 7.5s |  |
| 112 | `Number-v8` | 237 | 2.2s |  |
| 113 | `Object-v5` | 145 | 5.2s |  |
| 114 | `Object-v5__fp18` | 145 | 1.7s |  |
| 115 | `Object-v6` | 333 | 10.7s |  |
| 116 | `Object-v6__fp18` | 333 | 1.8s |  |
| 117 | `Object-v7` | 333 | 16.7s |  |
| 118 | `Object-v7__fp18` | 333 | 2.7s |  |
| 119 | `Object-v8` | 333 | 4.0s |  |
| 120 | `Object-v8__fp18` | 333 | 2.7s |  |
| 121 | `Point-v5` | 7 | 4.1s |  |
| 122 | `Point-v6` | 7 | 2.9s |  |
| 123 | `Point-v7` | 7 | 3.4s |  |
| 124 | `Point-v8` | 193 | 8.1s |  |
| 125 | `Random-v5` | 30 | 3.5s |  |
| 126 | `Random-v6` | 30 | 2.2s |  |
| 127 | `Random-v7` | 30 | 3.0s |  |
| 128 | `Random-v8` | 30 | 2.3s |  |
| 129 | `Rectangle-v5` | 7 | 3.0s |  |
| 130 | `Rectangle-v6` | 7 | 2.1s |  |
| 131 | `Rectangle-v7` | 7 | 2.6s |  |
| 132 | `Rectangle-v8` | 166 | 6.8s |  |
| 133 | `Selection-v5` | 21 | 3.2s |  |
| 134 | `Selection-v6` | 125 | 5.5s |  |
| 135 | `Selection-v7` | 125 | 5.1s |  |
| 136 | `Selection-v8` | 125 | 5.7s |  |
| 137 | `Sound-v5` | 100 | 5.1s |  |
| 138 | `Sound-v6` | 121 | 5.7s |  |
| 139 | `Sound-v7` | 121 | 4.9s |  |
| 140 | `Sound-v8` | 121 | 2.3s |  |
| 141 | `Stage-v5` | 38 | 3.1s |  |
| 142 | `Stage-v6` | 62 | 22.4s |  |
| 143 | `Stage-v7` | 62 | 3.3s |  |
| 144 | `Stage-v8` | 62 | 24.2s |  |
| 145 | `String-v5` | 358 | 13.5s |  |
| 146 | `String-v6` | 377 | 14.1s |  |
| 147 | `String-v7` | 377 | 13.7s |  |
| 148 | `String-v8` | 377 | 2.3s |  |
| 149 | `System-v5` | 67 | 3.6s |  |
| 150 | `System-v6` | 100 | 4.5s |  |
| 151 | `System-v7` | 101 | 4.5s |  |
| 152 | `System-v8` | 101 | 2.2s |  |
| 153 | `TextField-v5` | 12 | 2.9s |  |
| 154 | `TextField-v6` | 545 | 23.0s |  |
| 155 | `TextField-v6__fp13` | 545 | 2.2s |  |
| 156 | `TextField-v7` | 570 | 24.2s |  |
| 157 | `TextField-v7__fp13` | 570 | 2.2s |  |
| 158 | `TextField-v8` | 571 | 24.1s |  |
| 159 | `TextField-v8__fp13` | 571 | 2.2s |  |
| 160 | `TextFieldHTML-v5` | 6 | 3.9s |  |
| 161 | `TextFieldHTML-v6` | 37 | 4.5s |  |
| 162 | `TextFieldHTML-v7` | 37 | 3.9s |  |
| 163 | `TextFieldHTML-v8` | 37 | 2.9s |  |
| 164 | `TextFormat-v5` | 128 | 7.0s |  |
| 165 | `TextFormat-v6` | 128 | 2.7s |  |
| 166 | `TextFormat-v7` | 174 | 8.7s |  |
| 167 | `TextFormat-v8` | 172 | 8.7s |  |
| 168 | `TextSnapshot-v5` | 7 | 4.0s |  |
| 169 | `TextSnapshot-v6` | 173 | 9.8s |  |
| 170 | `TextSnapshot-v7` | 173 | 9.3s |  |
| 171 | `TextSnapshot-v8` | 173 | 3.0s |  |
| 172 | `Transform-v5` | 7 | 3.7s |  |
| 173 | `Transform-v6` | 7 | 2.9s |  |
| 174 | `Transform-v7` | 7 | 3.2s |  |
| 175 | `Transform-v8` | 101 | 6.9s |  |
| 176 | `Try-v5` | 20 | 4.8s |  |
| 177 | `Try-v6` | 20 | 2.7s |  |
| 178 | `Try-v7` | 20 | 4.2s |  |
| 179 | `Try-v8` | 20 | 3.4s |  |
| 180 | `Video-v5` | 7 | 2.8s |  |
| 181 | `Video-v6` | 85 | 4.0s |  |
| 182 | `Video-v7` | 85 | 3.7s |  |
| 183 | `Video-v8` | 85 | 2.1s |  |
| 184 | `XML-v5` | 449 | 13.1s |  |
| 185 | `XML-v6` | 486 | 14.3s |  |
| 186 | `XML-v7` | 486 | 14.0s |  |
| 187 | `XML-v8` | 465 | 4.5s |  |
| 188 | `XMLNode-v5` | 207 | 10.6s |  |
| 189 | `XMLNode-v6` | 207 | 10.5s |  |
| 190 | `XMLNode-v7` | 207 | 9.9s |  |
| 191 | `XMLNode-v8` | 207 | 2.9s |  |
| 192 | `XMLSocket-v5` | 35 | 3.0s |  |
| 193 | `XMLSocket-v6` | 35 | 2.9s |  |
| 194 | `XMLSocket-v7` | 35 | 2.6s |  |
| 195 | `XMLSocket-v8` | 35 | 2.1s |  |
| 196 | `argstest-v5` | 4 | 2.6s |  |
| 197 | `argstest-v6` | 2192 | 2.3s |  |
| 198 | `argstest-v7` | 2061 | 4.7s |  |
| 199 | `array-v5` | 560 | 23.3s |  |
| 200 | `array-v6` | 644 | 26.7s |  |
| 201 | `array-v7` | 654 | 27.8s |  |
| 202 | `array-v8` | 654 | 3.2s |  |
| 203 | `case-v5` | 39 | 3.2s |  |
| 204 | `case-v6` | 73 | 4.1s |  |
| 205 | `case-v7` | 67 | 3.7s |  |
| 206 | `case-v8` | 67 | 2.1s |  |
| 207 | `delete-v5` | 61 | 3.4s |  |
| 208 | `delete-v6` | 61 | 2.8s |  |
| 209 | `delete-v7` | 61 | 3.0s |  |
| 210 | `delete-v8` | 61 | 2.1s |  |
| 211 | `enumerate-v5` | 6 | 2.7s |  |
| 212 | `enumerate-v6` | 49 | 3.5s |  |
| 213 | `enumerate-v7` | 49 | 3.3s |  |
| 214 | `enumerate-v8` | 49 | 2.1s |  |
| 215 | `flash-v5` | 10 | 2.7s |  |
| 216 | `flash-v6` | 10 | 2.6s |  |
| 217 | `flash-v7` | 10 | 2.2s |  |
| 218 | `flash-v8` | 41 | 3.2s |  |
| 219 | `getvariable-v5` | 58 | 3.5s |  |
| 220 | `getvariable-v6` | 65 | 3.9s |  |
| 221 | `getvariable-v7` | 66 | 5.3s |  |
| 222 | `getvariable-v8` | 66 | 3.0s |  |
| 223 | `ops-v5` | 260 | 12.1s |  |
| 224 | `ops-v6` | 260 | 11.1s |  |
| 225 | `ops-v7` | 262 | 12.0s |  |
| 226 | `ops-v8` | 262 | 2.9s |  |
| 227 | `setProperty-v5` | 52 | 3.8s |  |
| 228 | `setProperty-v6` | 52 | 3.7s |  |
| 229 | `setProperty-v7` | 52 | 3.3s |  |
| 230 | `setProperty-v8` | 52 | 2.4s |  |
| 231 | `swap-v5` | 7 | 2.7s |  |
| 232 | `swap-v6` | 7 | 1.9s |  |
| 233 | `swap-v7` | 7 | 2.3s |  |
| 234 | `swap-v8` | 7 | 2.1s |  |
| 235 | `targetPath-v5` | 12 | 4.1s |  |
| 236 | `targetPath-v6` | 23 | 4.1s |  |
| 237 | `targetPath-v7` | 23 | 3.6s |  |
| 238 | `targetPath-v8` | 23 | 3.0s |  |
| 239 | `toString_valueOf-v5` | 137 | 7.2s |  |
| 240 | `toString_valueOf-v6` | 155 | 7.7s |  |
| 241 | `toString_valueOf-v7` | 155 | 6.9s |  |
| 242 | `toString_valueOf-v8` | 155 | 3.0s |  |
| 243 | `with-v5` | 49 | 5.4s |  |
| 244 | `with-v6` | 107 | 6.5s |  |
| 245 | `with-v7` | 107 | 6.0s |  |
| 246 | `with-v8` | 107 | 3.2s |  |

## Ruffle-Matched Tests

**66 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `Date-v5__fp9` | 10 | 12 | 1.9s |  |
| 2 | `Date-v6__fp9` | 10 | 11 | 16.2s |  |
| 3 | `Date-v7__fp9` | 10 | 11 | 2.1s |  |
| 4 | `Date-v8__fp9` | 10 | 11 | 2.1s |  |
| 5 | `Global-v5__fp10` | 1 | 4 | 2.5s |  |
| 6 | `Global-v5__fp9` | 2 | 5 | 2.6s |  |
| 7 | `Inheritance-v5` | 1 | 17 | 4.8s |  |
| 8 | `Inheritance-v6` | 1 | 11 | 6.4s |  |
| 9 | `Inheritance-v7` | 1 | 5 | 6.5s |  |
| 10 | `Inheritance-v8` | 1 | 5 | 2.4s |  |
| 11 | `MovieClip-v6__fp10` | 3 | 61 | 2.3s |  |
| 12 | `MovieClip-v6__fp14` | 3 | 61 | 2.3s |  |
| 13 | `MovieClip-v6__fp19` | 636 | 641 | 2.3s |  |
| 14 | `MovieClip-v6__fp9` | 2 | 62 | 2.3s |  |
| 15 | `MovieClip-v7__fp10` | 3 | 65 | 2.4s |  |
| 16 | `MovieClip-v7__fp14` | 3 | 65 | 2.3s |  |
| 17 | `MovieClip-v7__fp19` | 663 | 668 | 43.1s |  |
| 18 | `MovieClip-v7__fp9` | 2 | 66 | 2.0s |  |
| 19 | `MovieClip-v8__fp10` | 3 | 66 | 2.1s |  |
| 20 | `MovieClip-v8__fp14` | 3 | 66 | 2.1s |  |
| 21 | `MovieClip-v8__fp19` | 781 | 786 | 2.1s |  |
| 22 | `MovieClip-v8__fp9` | 10 | 69 | 2.1s |  |
| 23 | `NetConnection-v6__fp9` | 5 | 50 | 1.9s |  |
| 24 | `NetConnection-v7__fp9` | 5 | 46 | 1.8s |  |
| 25 | `NetConnection-v8__fp9` | 5 | 46 | 1.8s |  |
| 26 | `Object-v5__fp19` | 5 | 7 | 1.7s |  |
| 27 | `Object-v5__fp9` | 5 | 7 | 1.7s |  |
| 28 | `Object-v6__fp19` | 5 | 24 | 1.8s |  |
| 29 | `Object-v6__fp9` | 5 | 24 | 16.6s |  |
| 30 | `Object-v7__fp19` | 5 | 15 | 2.7s |  |
| 31 | `Object-v7__fp9` | 5 | 15 | 2.7s |  |
| 32 | `Object-v8__fp19` | 5 | 15 | 2.7s |  |
| 33 | `Object-v8__fp9` | 5 | 15 | 2.7s |  |
| 34 | `Stage-v6__fp10` | 13 | 13 | 1.8s |  |
| 35 | `Stage-v6__fp9` | 4 | 12 | 1.8s |  |
| 36 | `Stage-v7__fp10` | 13 | 13 | 1.8s |  |
| 37 | `Stage-v7__fp9` | 4 | 12 | 1.8s |  |
| 38 | `Stage-v8__fp10` | 13 | 13 | 1.8s |  |
| 39 | `Stage-v8__fp9` | 4 | 12 | 1.8s |  |
| 40 | `TextField-v6__fp14` | 4 | 57 | 2.2s |  |
| 41 | `TextField-v6__fp16` | 2 | 57 | 2.2s |  |
| 42 | `TextField-v6__fp9` | 4 | 57 | 2.2s |  |
| 43 | `TextField-v7__fp14` | 4 | 47 | 2.2s |  |
| 44 | `TextField-v7__fp16` | 2 | 47 | 2.2s |  |
| 45 | `TextField-v7__fp9` | 4 | 47 | 2.2s |  |
| 46 | `TextField-v8__fp14` | 4 | 46 | 27.6s |  |
| 47 | `TextField-v8__fp16` | 2 | 46 | 2.6s |  |
| 48 | `TextField-v8__fp9` | 4 | 46 | 2.6s |  |
| 49 | `TextFormat-v8__fp9` | 12 | 36 | 2.5s |  |
| 50 | `Transform-v8__fp9` | 1 | 7 | 2.5s |  |
| 51 | `XMLNode-v5__fp10` | 21 | 41 | 2.3s |  |
| 52 | `XMLNode-v5__fp9` | 22 | 41 | 2.3s |  |
| 53 | `XMLNode-v6__fp10` | 21 | 41 | 2.3s |  |
| 54 | `XMLNode-v6__fp9` | 22 | 41 | 2.3s |  |
| 55 | `XMLNode-v7__fp10` | 21 | 41 | 2.3s |  |
| 56 | `XMLNode-v7__fp9` | 22 | 41 | 2.2s |  |
| 57 | `XMLNode-v8__fp9` | 3 | 22 | 2.3s |  |
| 58 | `argstest-v8` | 4 | 2358 | 3.5s |  |
| 59 | `flash-v8__fp9` | 4 | 5 | 1.7s |  |
| 60 | `ops-v5__fp9` | 12 | 19 | 2.4s |  |
| 61 | `ops-v6__fp9` | 12 | 21 | 2.4s |  |
| 62 | `ops-v7__fp9` | 12 | 21 | 2.4s |  |
| 63 | `setProperty-v5__fp9` | 6 | 49 | 1.8s |  |
| 64 | `setProperty-v6__fp9` | 6 | 49 | 1.8s |  |
| 65 | `setProperty-v7__fp9` | 6 | 49 | 1.8s |  |
| 66 | `setProperty-v8__fp9` | 6 | 49 | 1.8s |  |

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
| 41 | `argstest-v8__fp13` | 24.8% | 603/2434 | 2434 | 2433 |  |
| 42 | `argstest-v8__fp18` | 24.8% | 603/2434 | 2434 | 2433 |  |
| 43 | `getvariable-v6__fp9` | 21.5% | 14/65 | 65 | 64 |  |
| 44 | `getvariable-v7__fp9` | 21.2% | 14/66 | 66 | 64 |  |
| 45 | `getvariable-v8__fp9` | 21.2% | 14/66 | 66 | 64 |  |
| 46 | `argstest-v7__fp13` | 11.3% | 232/2061 | 2061 | 2060 |  |
| 47 | `argstest-v7__fp18` | 11.3% | 232/2061 | 2061 | 2060 |  |
| 48 | `argstest-v6__fp13` | 11.1% | 243/2192 | 2192 | 2191 |  |
| 49 | `argstest-v6__fp18` | 11.1% | 243/2192 | 2192 | 2191 |  |
| 50 | `argstest-v6__fp11` | 5.7% | 127/2231 | 2192 | 2231 |  |
| 51 | `argstest-v6__fp14` | 5.7% | 127/2231 | 2192 | 2231 |  |
| 52 | `argstest-v6__fp10` | 5.4% | 119/2192 | 2192 | 2184 |  |
| 53 | `argstest-v6__fp9` | 3.9% | 85/2192 | 2192 | 2114 |  |
| 54 | `argstest-v7__fp11` | 3.6% | 75/2102 | 2061 | 2102 |  |
| 55 | `argstest-v7__fp14` | 3.6% | 75/2102 | 2061 | 2102 |  |
| 56 | `argstest-v7__fp10` | 3.2% | 65/2061 | 2061 | 2058 |  |
| 57 | `argstest-v7__fp9` | 3.1% | 63/2061 | 2061 | 1996 |  |
| 58 | `argstest-v8__fp11` | 2.7% | 66/2479 | 2434 | 2479 |  |
| 59 | `argstest-v8__fp14` | 2.7% | 66/2479 | 2434 | 2479 |  |
