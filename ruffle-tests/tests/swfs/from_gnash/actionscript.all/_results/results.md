# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-25 18:02 UTC

**Git SHA**: `3974aed132`

**Run Duration**: 22m 30s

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
| 1 | `ASnative-v5` | 107 | 4.0s |  |
| 2 | `ASnative-v6` | 110 | 4.0s |  |
| 3 | `ASnative-v7` | 110 | 3.6s |  |
| 4 | `ASnative-v8` | 110 | 0.7s |  |
| 5 | `Accessibility-v5` | 15 | 1.3s |  |
| 6 | `Accessibility-v6` | 19 | 1.4s |  |
| 7 | `Accessibility-v7` | 19 | 1.0s |  |
| 8 | `Accessibility-v8` | 19 | 0.7s |  |
| 9 | `AsBroadcaster-v5` | 11 | 1.3s |  |
| 10 | `AsBroadcaster-v6` | 121 | 3.5s |  |
| 11 | `AsBroadcaster-v7` | 121 | 3.5s |  |
| 12 | `AsBroadcaster-v8` | 121 | 0.8s |  |
| 13 | `BitmapData-v5` | 7 | 1.2s |  |
| 14 | `BitmapData-v6` | 7 | 1.5s |  |
| 15 | `BitmapData-v7` | 7 | 1.0s |  |
| 16 | `BitmapData-v8` | 417 | 20.3s |  |
| 17 | `Boolean-v5` | 38 | 1.8s |  |
| 18 | `Boolean-v6` | 38 | 1.2s |  |
| 19 | `Boolean-v7` | 38 | 1.8s |  |
| 20 | `Boolean-v8` | 38 | 0.8s |  |
| 21 | `Camera-v5` | 7 | 1.3s |  |
| 22 | `Camera-v6` | 90 | 2.9s |  |
| 23 | `Camera-v7` | 90 | 2.6s |  |
| 24 | `Camera-v8` | 90 | 0.8s |  |
| 25 | `Color-v5` | 140 | 4.1s |  |
| 26 | `Color-v6` | 171 | 5.0s |  |
| 27 | `Color-v7` | 161 | 6.0s |  |
| 28 | `Color-v8` | 161 | 1.0s |  |
| 29 | `ColorTransform-v5` | 7 | 1.6s |  |
| 30 | `ColorTransform-v6` | 7 | 0.6s |  |
| 31 | `ColorTransform-v7` | 7 | 1.1s |  |
| 32 | `ColorTransform-v8` | 55 | 2.8s |  |
| 33 | `ContextMenu-v5` | 7 | 1.1s |  |
| 34 | `ContextMenu-v6` | 7 | 0.6s |  |
| 35 | `ContextMenu-v7` | 131 | 4.3s |  |
| 36 | `ContextMenu-v8` | 131 | 0.9s |  |
| 37 | `Date-v5` | 315 | 13.4s |  |
| 38 | `Date-v6` | 357 | 14.3s |  |
| 39 | `Date-v7` | 357 | 17.4s |  |
| 40 | `Date-v8` | 357 | 1.6s |  |
| 41 | `Error-v5` | 28 | 2.4s |  |
| 42 | `Error-v6` | 31 | 2.4s |  |
| 43 | `Error-v7` | 31 | 1.9s |  |
| 44 | `Error-v8` | 31 | 1.1s |  |
| 45 | `ExternalInterface-v5` | 7 | 1.9s |  |
| 46 | `ExternalInterface-v6` | 55 | 2.9s |  |
| 47 | `ExternalInterface-v7` | 55 | 2.3s |  |
| 48 | `ExternalInterface-v8` | 118 | 5.2s |  |
| 49 | `Function-v5` | 158 | 4.4s |  |
| 50 | `Function-v5__fp13` | 158 | 0.4s |  |
| 51 | `Function-v6` | 271 | 7.9s |  |
| 52 | `Function-v7` | 272 | 8.1s |  |
| 53 | `Function-v8` | 272 | 1.6s |  |
| 54 | `Global-v5` | 172 | 4.9s |  |
| 55 | `Global-v6` | 210 | 6.1s |  |
| 56 | `Global-v7` | 182 | 5.4s |  |
| 57 | `Global-v8` | 169 | 4.9s |  |
| 58 | `HitTest-v6` | 88 | 3.4s |  |
| 59 | `HitTest-v7` | 88 | 4.4s |  |
| 60 | `HitTest-v8` | 88 | 3.6s |  |
| 61 | `Instance-v5` | 52 | 2.3s |  |
| 62 | `Instance-v6` | 52 | 1.4s |  |
| 63 | `Instance-v7` | 52 | 1.9s |  |
| 64 | `Instance-v8` | 52 | 0.8s |  |
| 65 | `Key-v5` | 51 | 2.2s |  |
| 66 | `Key-v6` | 55 | 2.4s |  |
| 67 | `Key-v7` | 55 | 2.0s |  |
| 68 | `Key-v8` | 55 | 2.1s |  |
| 69 | `LoadVars-v5` | 8 | 1.4s |  |
| 70 | `LoadVars-v6` | 152 | 4.1s |  |
| 71 | `LoadVars-v7` | 152 | 3.5s |  |
| 72 | `LoadVars-v8` | 152 | 1.3s |  |
| 73 | `LocalConnection-v5` | 7 | 1.2s |  |
| 74 | `LocalConnection-v6` | 58 | 2.1s |  |
| 75 | `LocalConnection-v7` | 58 | 1.7s |  |
| 76 | `LocalConnection-v8` | 58 | 0.7s |  |
| 77 | `Math-v5` | 278 | 10.6s |  |
| 78 | `Math-v6` | 278 | 0.7s |  |
| 79 | `Math-v7` | 287 | 10.8s |  |
| 80 | `Math-v8` | 287 | 0.9s |  |
| 81 | `Matrix-v5` | 7 | 2.1s |  |
| 82 | `Matrix-v6` | 168 | 7.9s |  |
| 83 | `Matrix-v7` | 168 | 8.0s |  |
| 84 | `Matrix-v8` | 168 | 1.2s |  |
| 85 | `Microphone-v5` | 6 | 1.9s |  |
| 86 | `Microphone-v6` | 79 | 3.5s |  |
| 87 | `Microphone-v7` | 79 | 2.9s |  |
| 88 | `Microphone-v8` | 79 | 1.1s |  |
| 89 | `Mouse-v5` | 13 | 2.0s |  |
| 90 | `Mouse-v6` | 21 | 2.2s |  |
| 91 | `Mouse-v7` | 21 | 1.6s |  |
| 92 | `Mouse-v8` | 21 | 1.1s |  |
| 93 | `MovieClip-v5` | 363 | 14.6s |  |
| 94 | `MovieClip-v6` | 936 | 34.9s |  |
| 95 | `MovieClip-v7` | 969 | 36.7s |  |
| 96 | `MovieClip-v8` | 1087 | 65.3s |  |
| 97 | `MovieClipLoader-v5` | 6 | 1.8s |  |
| 98 | `MovieClipLoader-v6` | 6 | 0.7s |  |
| 99 | `MovieClipLoader-v7` | 165 | 4.3s |  |
| 100 | `MovieClipLoader-v8` | 165 | 2.3s |  |
| 101 | `NetConnection-v5` | 7 | 2.0s |  |
| 102 | `NetConnection-v6` | 126 | 5.0s |  |
| 103 | `NetConnection-v7` | 126 | 5.0s |  |
| 104 | `NetConnection-v8` | 126 | 1.2s |  |
| 105 | `NetStream-v5` | 6 | 1.9s |  |
| 106 | `NetStream-v6` | 80 | 3.6s |  |
| 107 | `NetStream-v7` | 80 | 3.0s |  |
| 108 | `NetStream-v8` | 80 | 3.8s |  |
| 109 | `Number-v5` | 244 | 9.6s |  |
| 110 | `Number-v6` | 239 | 9.4s |  |
| 111 | `Number-v7` | 237 | 9.4s |  |
| 112 | `Number-v8` | 237 | 1.4s |  |
| 113 | `Object-v5` | 145 | 6.0s |  |
| 114 | `Object-v5__fp18` | 145 | 0.7s |  |
| 115 | `Object-v6` | 333 | 13.3s |  |
| 116 | `Object-v6__fp18` | 333 | 0.7s |  |
| 117 | `Object-v7` | 333 | 11.1s |  |
| 118 | `Object-v7__fp18` | 333 | 0.4s |  |
| 119 | `Object-v8` | 333 | 1.3s |  |
| 120 | `Object-v8__fp18` | 333 | 0.4s |  |
| 121 | `Point-v5` | 7 | 1.3s |  |
| 122 | `Point-v6` | 7 | 0.5s |  |
| 123 | `Point-v7` | 7 | 0.9s |  |
| 124 | `Point-v8` | 193 | 6.4s |  |
| 125 | `Random-v5` | 30 | 1.9s |  |
| 126 | `Random-v6` | 30 | 0.6s |  |
| 127 | `Random-v7` | 30 | 1.5s |  |
| 128 | `Random-v8` | 30 | 0.8s |  |
| 129 | `Rectangle-v5` | 7 | 1.4s |  |
| 130 | `Rectangle-v6` | 7 | 0.6s |  |
| 131 | `Rectangle-v7` | 7 | 1.0s |  |
| 132 | `Rectangle-v8` | 166 | 5.3s |  |
| 133 | `Selection-v5` | 21 | 1.7s |  |
| 134 | `Selection-v6` | 125 | 4.0s |  |
| 135 | `Selection-v7` | 125 | 3.5s |  |
| 136 | `Selection-v8` | 125 | 4.7s |  |
| 137 | `Sound-v5` | 100 | 4.4s |  |
| 138 | `Sound-v6` | 121 | 4.5s |  |
| 139 | `Sound-v7` | 121 | 4.0s |  |
| 140 | `Sound-v8` | 121 | 1.2s |  |
| 141 | `Stage-v5` | 38 | 2.0s |  |
| 142 | `Stage-v6` | 62 | 23.9s |  |
| 143 | `Stage-v7` | 62 | 2.2s |  |
| 144 | `Stage-v8` | 62 | 28.2s |  |
| 145 | `String-v5` | 358 | 14.7s |  |
| 146 | `String-v6` | 377 | 15.1s |  |
| 147 | `String-v7` | 377 | 14.8s |  |
| 148 | `String-v8` | 377 | 1.2s |  |
| 149 | `System-v5` | 67 | 2.7s |  |
| 150 | `System-v6` | 100 | 3.3s |  |
| 151 | `System-v7` | 101 | 3.4s |  |
| 152 | `System-v8` | 101 | 0.9s |  |
| 153 | `TextField-v5` | 12 | 1.7s |  |
| 154 | `TextField-v6` | 545 | 24.6s |  |
| 155 | `TextField-v6__fp13` | 545 | 0.7s |  |
| 156 | `TextField-v7` | 570 | 26.3s |  |
| 157 | `TextField-v7__fp13` | 570 | 0.7s |  |
| 158 | `TextField-v8` | 571 | 25.8s |  |
| 159 | `TextField-v8__fp13` | 571 | 0.7s |  |
| 160 | `TextFieldHTML-v5` | 6 | 1.3s |  |
| 161 | `TextFieldHTML-v6` | 37 | 1.8s |  |
| 162 | `TextFieldHTML-v7` | 37 | 1.4s |  |
| 163 | `TextFieldHTML-v8` | 37 | 0.7s |  |
| 164 | `TextFormat-v5` | 128 | 3.4s |  |
| 165 | `TextFormat-v6` | 128 | 0.5s |  |
| 166 | `TextFormat-v7` | 174 | 4.7s |  |
| 167 | `TextFormat-v8` | 172 | 4.7s |  |
| 168 | `TextSnapshot-v5` | 7 | 1.0s |  |
| 169 | `TextSnapshot-v6` | 173 | 5.5s |  |
| 170 | `TextSnapshot-v7` | 173 | 5.1s |  |
| 171 | `TextSnapshot-v8` | 173 | 0.8s |  |
| 172 | `Transform-v5` | 7 | 1.3s |  |
| 173 | `Transform-v6` | 7 | 0.7s |  |
| 174 | `Transform-v7` | 7 | 0.9s |  |
| 175 | `Transform-v8` | 101 | 3.4s |  |
| 176 | `Try-v5` | 20 | 1.6s |  |
| 177 | `Try-v6` | 20 | 0.5s |  |
| 178 | `Try-v7` | 20 | 0.7s |  |
| 179 | `Try-v8` | 20 | 1.9s |  |
| 180 | `Video-v5` | 7 | 1.3s |  |
| 181 | `Video-v6` | 85 | 2.4s |  |
| 182 | `Video-v7` | 85 | 2.1s |  |
| 183 | `Video-v8` | 85 | 0.7s |  |
| 184 | `XML-v5` | 449 | 11.2s |  |
| 185 | `XML-v6` | 486 | 12.1s |  |
| 186 | `XML-v7` | 486 | 11.9s |  |
| 187 | `XML-v8` | 465 | 2.9s |  |
| 188 | `XMLNode-v5` | 207 | 6.5s |  |
| 189 | `XMLNode-v6` | 207 | 6.5s |  |
| 190 | `XMLNode-v7` | 207 | 5.9s |  |
| 191 | `XMLNode-v8` | 207 | 0.9s |  |
| 192 | `XMLSocket-v5` | 35 | 1.7s |  |
| 193 | `XMLSocket-v6` | 35 | 1.6s |  |
| 194 | `XMLSocket-v7` | 35 | 1.3s |  |
| 195 | `XMLSocket-v8` | 35 | 0.8s |  |
| 196 | `argstest-v5` | 4 | 1.3s |  |
| 197 | `argstest-v6` | 2192 | 1.1s |  |
| 198 | `argstest-v7` | 2061 | 3.0s |  |
| 199 | `array-v5` | 560 | 22.8s |  |
| 200 | `array-v6` | 644 | 26.6s |  |
| 201 | `array-v7` | 654 | 27.4s |  |
| 202 | `array-v8` | 654 | 2.0s |  |
| 203 | `case-v5` | 39 | 2.6s |  |
| 204 | `case-v6` | 73 | 3.6s |  |
| 205 | `case-v7` | 67 | 3.4s |  |
| 206 | `case-v8` | 67 | 1.1s |  |
| 207 | `delete-v5` | 61 | 3.0s |  |
| 208 | `delete-v6` | 61 | 2.2s |  |
| 209 | `delete-v7` | 61 | 2.5s |  |
| 210 | `delete-v8` | 61 | 1.2s |  |
| 211 | `enumerate-v5` | 6 | 1.7s |  |
| 212 | `enumerate-v6` | 49 | 2.7s |  |
| 213 | `enumerate-v7` | 49 | 2.2s |  |
| 214 | `enumerate-v8` | 49 | 1.0s |  |
| 215 | `flash-v5` | 10 | 1.7s |  |
| 216 | `flash-v6` | 10 | 1.8s |  |
| 217 | `flash-v7` | 10 | 1.2s |  |
| 218 | `flash-v8` | 41 | 2.6s |  |
| 219 | `getvariable-v5` | 58 | 2.8s |  |
| 220 | `getvariable-v6` | 65 | 3.0s |  |
| 221 | `getvariable-v7` | 66 | 3.4s |  |
| 222 | `getvariable-v8` | 66 | 1.2s |  |
| 223 | `ops-v5` | 260 | 10.1s |  |
| 224 | `ops-v6` | 260 | 8.9s |  |
| 225 | `ops-v7` | 262 | 9.8s |  |
| 226 | `ops-v8` | 262 | 1.2s |  |
| 227 | `setProperty-v5` | 52 | 2.6s |  |
| 228 | `setProperty-v6` | 52 | 2.4s |  |
| 229 | `setProperty-v7` | 52 | 2.2s |  |
| 230 | `setProperty-v8` | 52 | 1.1s |  |
| 231 | `swap-v5` | 7 | 1.5s |  |
| 232 | `swap-v6` | 7 | 0.6s |  |
| 233 | `swap-v7` | 7 | 1.2s |  |
| 234 | `swap-v8` | 7 | 0.9s |  |
| 235 | `targetPath-v5` | 12 | 1.6s |  |
| 236 | `targetPath-v6` | 23 | 1.7s |  |
| 237 | `targetPath-v7` | 23 | 1.2s |  |
| 238 | `targetPath-v8` | 23 | 0.8s |  |
| 239 | `toString_valueOf-v5` | 137 | 3.7s |  |
| 240 | `toString_valueOf-v6` | 155 | 4.0s |  |
| 241 | `toString_valueOf-v7` | 155 | 3.6s |  |
| 242 | `toString_valueOf-v8` | 155 | 0.8s |  |
| 243 | `with-v5` | 49 | 2.6s |  |
| 244 | `with-v6` | 107 | 3.5s |  |
| 245 | `with-v7` | 107 | 3.1s |  |
| 246 | `with-v8` | 107 | 1.0s |  |

## Ruffle-Matched Tests

**66 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `Date-v5__fp9` | 10 | 12 | 0.5s |  |
| 2 | `Date-v6__fp9` | 10 | 11 | 18.0s |  |
| 3 | `Date-v7__fp9` | 10 | 11 | 0.6s |  |
| 4 | `Date-v8__fp9` | 10 | 11 | 0.6s |  |
| 5 | `Global-v5__fp10` | 1 | 4 | 0.3s |  |
| 6 | `Global-v5__fp9` | 2 | 5 | 0.3s |  |
| 7 | `Inheritance-v5` | 1 | 17 | 4.0s |  |
| 8 | `Inheritance-v6` | 1 | 11 | 6.0s |  |
| 9 | `Inheritance-v7` | 1 | 5 | 6.1s |  |
| 10 | `Inheritance-v8` | 1 | 5 | 1.3s |  |
| 11 | `MovieClip-v6__fp10` | 3 | 61 | 0.6s |  |
| 12 | `MovieClip-v6__fp14` | 3 | 61 | 0.6s |  |
| 13 | `MovieClip-v6__fp19` | 636 | 641 | 0.6s |  |
| 14 | `MovieClip-v6__fp9` | 2 | 62 | 0.6s |  |
| 15 | `MovieClip-v7__fp10` | 3 | 65 | 0.6s |  |
| 16 | `MovieClip-v7__fp14` | 3 | 65 | 0.6s |  |
| 17 | `MovieClip-v7__fp19` | 663 | 668 | 51.9s |  |
| 18 | `MovieClip-v7__fp9` | 2 | 66 | 0.8s |  |
| 19 | `MovieClip-v8__fp10` | 3 | 66 | 0.9s |  |
| 20 | `MovieClip-v8__fp14` | 3 | 66 | 0.9s |  |
| 21 | `MovieClip-v8__fp19` | 781 | 786 | 0.9s |  |
| 22 | `MovieClip-v8__fp9` | 10 | 69 | 0.9s |  |
| 23 | `NetConnection-v6__fp9` | 5 | 50 | 0.5s |  |
| 24 | `NetConnection-v7__fp9` | 5 | 46 | 0.5s |  |
| 25 | `NetConnection-v8__fp9` | 5 | 46 | 0.5s |  |
| 26 | `Object-v5__fp19` | 5 | 7 | 0.7s |  |
| 27 | `Object-v5__fp9` | 5 | 7 | 0.7s |  |
| 28 | `Object-v6__fp19` | 5 | 24 | 0.7s |  |
| 29 | `Object-v6__fp9` | 5 | 24 | 10.9s |  |
| 30 | `Object-v7__fp19` | 5 | 15 | 0.4s |  |
| 31 | `Object-v7__fp9` | 5 | 15 | 0.4s |  |
| 32 | `Object-v8__fp19` | 5 | 15 | 0.4s |  |
| 33 | `Object-v8__fp9` | 5 | 15 | 0.4s |  |
| 34 | `Stage-v6__fp10` | 13 | 13 | 0.5s |  |
| 35 | `Stage-v6__fp9` | 4 | 12 | 0.5s |  |
| 36 | `Stage-v7__fp10` | 13 | 13 | 0.5s |  |
| 37 | `Stage-v7__fp9` | 4 | 12 | 0.5s |  |
| 38 | `Stage-v8__fp10` | 13 | 13 | 0.5s |  |
| 39 | `Stage-v8__fp9` | 4 | 12 | 0.5s |  |
| 40 | `TextField-v6__fp14` | 4 | 57 | 0.7s |  |
| 41 | `TextField-v6__fp16` | 2 | 57 | 0.7s |  |
| 42 | `TextField-v6__fp9` | 4 | 57 | 0.7s |  |
| 43 | `TextField-v7__fp14` | 4 | 47 | 0.7s |  |
| 44 | `TextField-v7__fp16` | 2 | 47 | 0.7s |  |
| 45 | `TextField-v7__fp9` | 4 | 47 | 0.7s |  |
| 46 | `TextField-v8__fp14` | 4 | 46 | 19.1s |  |
| 47 | `TextField-v8__fp16` | 2 | 46 | 0.5s |  |
| 48 | `TextField-v8__fp9` | 4 | 46 | 0.5s |  |
| 49 | `TextFormat-v8__fp9` | 12 | 36 | 0.4s |  |
| 50 | `Transform-v8__fp9` | 1 | 7 | 0.3s |  |
| 51 | `XMLNode-v5__fp10` | 21 | 41 | 0.4s |  |
| 52 | `XMLNode-v5__fp9` | 22 | 41 | 0.4s |  |
| 53 | `XMLNode-v6__fp10` | 21 | 41 | 0.4s |  |
| 54 | `XMLNode-v6__fp9` | 22 | 41 | 0.4s |  |
| 55 | `XMLNode-v7__fp10` | 21 | 41 | 0.4s |  |
| 56 | `XMLNode-v7__fp9` | 22 | 41 | 0.4s |  |
| 57 | `XMLNode-v8__fp9` | 3 | 22 | 0.4s |  |
| 58 | `argstest-v8` | 4 | 2358 | 1.9s |  |
| 59 | `flash-v8__fp9` | 4 | 5 | 0.4s |  |
| 60 | `ops-v5__fp9` | 12 | 19 | 0.6s |  |
| 61 | `ops-v6__fp9` | 12 | 21 | 0.6s |  |
| 62 | `ops-v7__fp9` | 12 | 21 | 0.6s |  |
| 63 | `setProperty-v5__fp9` | 6 | 49 | 0.4s |  |
| 64 | `setProperty-v6__fp9` | 6 | 49 | 0.4s |  |
| 65 | `setProperty-v7__fp9` | 6 | 49 | 0.4s |  |
| 66 | `setProperty-v8__fp9` | 6 | 49 | 0.4s |  |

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
