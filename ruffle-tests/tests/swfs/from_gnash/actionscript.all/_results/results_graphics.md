# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 18:15 UTC

**Git SHA**: `5922d822eb`

**Run Duration**: 32m 24s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **212** (57.1%) |
| Ruffle-matched | 97 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **309** (83.3%) |
| Failing | 62 |
| Total expected lines | 124052 |
| Matching lines | 79578 (64.1%) |
| Mismatched lines | 44474 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 62 | 100.0% |

## Passing Tests

**212 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `Accessibility-v5` | 15 | 1.5s |  |
| 2 | `Accessibility-v6` | 19 | 1.4s |  |
| 3 | `Accessibility-v7` | 19 | 1.4s |  |
| 4 | `Accessibility-v8` | 19 | 1.4s |  |
| 5 | `AsBroadcaster-v5` | 11 | 1.4s |  |
| 6 | `AsBroadcaster-v6` | 121 | 1.4s |  |
| 7 | `AsBroadcaster-v7` | 121 | 1.4s |  |
| 8 | `AsBroadcaster-v8` | 121 | 1.4s |  |
| 9 | `BitmapData-v5` | 7 | 1.4s |  |
| 10 | `BitmapData-v6` | 7 | 2.4s |  |
| 11 | `BitmapData-v7` | 7 | 2.2s |  |
| 12 | `BitmapData-v8` | 417 | 43.6s |  |
| 13 | `Boolean-v5` | 38 | 3.0s |  |
| 14 | `Boolean-v6` | 38 | 2.5s |  |
| 15 | `Boolean-v7` | 38 | 3.1s |  |
| 16 | `Boolean-v8` | 38 | 2.1s |  |
| 17 | `Camera-v5` | 7 | 2.6s |  |
| 18 | `Color-v5` | 140 | 5.3s |  |
| 19 | `Color-v6` | 171 | 6.3s |  |
| 20 | `Color-v7` | 161 | 9.6s |  |
| 21 | `Color-v8` | 161 | 3.6s |  |
| 22 | `ColorTransform-v5` | 7 | 3.5s |  |
| 23 | `ColorTransform-v6` | 7 | 2.2s |  |
| 24 | `ColorTransform-v7` | 7 | 3.7s |  |
| 25 | `ColorTransform-v8` | 55 | 6.0s |  |
| 26 | `ContextMenu-v5` | 7 | 4.2s |  |
| 27 | `ContextMenu-v6` | 7 | 2.2s |  |
| 28 | `ContextMenu-v7` | 131 | 7.9s |  |
| 29 | `ContextMenu-v8` | 131 | 3.6s |  |
| 30 | `Error-v5` | 28 | 2.6s |  |
| 31 | `Error-v6` | 31 | 2.8s |  |
| 32 | `Error-v7` | 31 | 2.4s |  |
| 33 | `Error-v8` | 31 | 2.0s |  |
| 34 | `ExternalInterface-v5` | 7 | 2.5s |  |
| 35 | `ExternalInterface-v6` | 55 | 2.9s |  |
| 36 | `ExternalInterface-v7` | 55 | 2.6s |  |
| 37 | `ExternalInterface-v8` | 118 | 4.5s |  |
| 38 | `Function-v5` | 158 | 7.1s |  |
| 39 | `Function-v5__fp13` | 158 | 2.6s |  |
| 40 | `Function-v6` | 271 | 11.2s |  |
| 41 | `Function-v7` | 272 | 11.6s |  |
| 42 | `Function-v8` | 272 | 4.0s |  |
| 43 | `Global-v5` | 172 | 8.3s |  |
| 44 | `Global-v6` | 210 | 9.3s |  |
| 45 | `Global-v7` | 182 | 8.1s |  |
| 46 | `Global-v8` | 169 | 7.5s |  |
| 47 | `HitTest-v6` | 88 | 5.8s |  |
| 48 | `HitTest-v7` | 88 | 5.2s |  |
| 49 | `HitTest-v8` | 88 | 4.8s |  |
| 50 | `Instance-v5` | 52 | 3.4s |  |
| 51 | `Instance-v6` | 52 | 2.2s |  |
| 52 | `Instance-v7` | 52 | 3.1s |  |
| 53 | `Instance-v8` | 52 | 2.2s |  |
| 54 | `Key-v5` | 51 | 3.4s |  |
| 55 | `Key-v6` | 55 | 3.5s |  |
| 56 | `Key-v7` | 55 | 3.1s |  |
| 57 | `Key-v8` | 55 | 4.9s |  |
| 58 | `LoadVars-v5` | 8 | 3.8s |  |
| 59 | `LoadVars-v6` | 152 | 7.5s |  |
| 60 | `LoadVars-v7` | 152 | 7.2s |  |
| 61 | `LoadVars-v8` | 152 | 4.0s |  |
| 62 | `LocalConnection-v5` | 7 | 3.8s |  |
| 63 | `LocalConnection-v6` | 58 | 5.0s |  |
| 64 | `LocalConnection-v7` | 58 | 4.5s |  |
| 65 | `LocalConnection-v8` | 58 | 3.1s |  |
| 66 | `Matrix-v5` | 7 | 3.4s |  |
| 67 | `Matrix-v6` | 168 | 8.7s |  |
| 68 | `Matrix-v7` | 168 | 8.5s |  |
| 69 | `Matrix-v8` | 168 | 2.9s |  |
| 70 | `Microphone-v5` | 6 | 3.4s |  |
| 71 | `Mouse-v5` | 13 | 3.5s |  |
| 72 | `Mouse-v6` | 21 | 3.6s |  |
| 73 | `Mouse-v7` | 21 | 3.1s |  |
| 74 | `Mouse-v8` | 21 | 2.7s |  |
| 75 | `MovieClip-v5` | 363 | 14.9s |  |
| 76 | `MovieClip-v6` | 936 | 40.0s |  |
| 77 | `MovieClip-v7` | 969 | 41.9s |  |
| 78 | `MovieClip-v8` | 1087 | 59.8s |  |
| 79 | `MovieClipLoader-v5` | 6 | 3.4s |  |
| 80 | `MovieClipLoader-v6` | 6 | 1.7s |  |
| 81 | `NetConnection-v5` | 7 | 2.9s |  |
| 82 | `NetConnection-v6` | 126 | 5.4s |  |
| 83 | `NetConnection-v7` | 126 | 5.4s |  |
| 84 | `NetConnection-v8` | 126 | 2.5s |  |
| 85 | `NetStream-v5` | 6 | 2.9s |  |
| 86 | `NetStream-v6` | 80 | 4.2s |  |
| 87 | `NetStream-v7` | 80 | 3.9s |  |
| 88 | `NetStream-v8` | 80 | 3.7s |  |
| 89 | `Number-v5` | 244 | 8.1s |  |
| 90 | `Number-v6` | 239 | 7.9s |  |
| 91 | `Number-v7` | 237 | 7.9s |  |
| 92 | `Number-v8` | 237 | 2.2s |  |
| 93 | `Object-v5` | 145 | 5.3s |  |
| 94 | `Object-v5__fp18` | 145 | 1.8s |  |
| 95 | `Object-v6` | 333 | 11.2s |  |
| 96 | `Object-v6__fp18` | 333 | 1.9s |  |
| 97 | `Object-v7` | 333 | 15.2s |  |
| 98 | `Object-v7__fp18` | 333 | 2.9s |  |
| 99 | `Object-v8` | 333 | 4.0s |  |
| 100 | `Object-v8__fp18` | 333 | 2.9s |  |
| 101 | `Point-v5` | 7 | 3.1s |  |
| 102 | `Point-v6` | 7 | 1.9s |  |
| 103 | `Point-v7` | 7 | 3.3s |  |
| 104 | `Point-v8` | 193 | 8.0s |  |
| 105 | `Random-v5` | 30 | 3.0s |  |
| 106 | `Random-v6` | 30 | 1.4s |  |
| 107 | `Random-v7` | 30 | 2.6s |  |
| 108 | `Random-v8` | 30 | 2.1s |  |
| 109 | `Rectangle-v5` | 7 | 2.1s |  |
| 110 | `Rectangle-v6` | 7 | 1.4s |  |
| 111 | `Rectangle-v7` | 7 | 2.2s |  |
| 112 | `Rectangle-v8` | 166 | 6.2s |  |
| 113 | `Selection-v5` | 21 | 2.8s |  |
| 114 | `Selection-v6` | 125 | 4.9s |  |
| 115 | `Selection-v7` | 125 | 4.6s |  |
| 116 | `Selection-v8` | 125 | 5.0s |  |
| 117 | `Sound-v5` | 100 | 4.8s |  |
| 118 | `Sound-v6` | 121 | 4.8s |  |
| 119 | `Sound-v7` | 121 | 4.6s |  |
| 120 | `Sound-v8` | 121 | 2.4s |  |
| 121 | `Stage-v5` | 38 | 3.0s |  |
| 122 | `String-v5` | 358 | 18.2s |  |
| 123 | `String-v6` | 377 | 19.1s |  |
| 124 | `String-v7` | 377 | 18.9s |  |
| 125 | `String-v8` | 377 | 3.4s |  |
| 126 | `System-v5` | 67 | 5.1s |  |
| 127 | `System-v6` | 100 | 5.9s |  |
| 128 | `System-v7` | 101 | 5.9s |  |
| 129 | `System-v8` | 101 | 3.1s |  |
| 130 | `TextField-v5` | 12 | 3.7s |  |
| 131 | `TextFieldHTML-v5` | 6 | 2.5s |  |
| 132 | `TextFieldHTML-v6` | 37 | 3.1s |  |
| 133 | `TextFieldHTML-v7` | 37 | 2.8s |  |
| 134 | `TextFieldHTML-v8` | 37 | 2.1s |  |
| 135 | `TextFormat-v5` | 128 | 4.8s |  |
| 136 | `TextFormat-v6` | 128 | 1.4s |  |
| 137 | `TextSnapshot-v5` | 7 | 2.6s |  |
| 138 | `TextSnapshot-v6` | 173 | 7.1s |  |
| 139 | `TextSnapshot-v7` | 173 | 6.7s |  |
| 140 | `TextSnapshot-v8` | 173 | 2.2s |  |
| 141 | `Transform-v5` | 7 | 2.2s |  |
| 142 | `Transform-v6` | 7 | 2.1s |  |
| 143 | `Transform-v7` | 7 | 2.2s |  |
| 144 | `Transform-v8` | 101 | 4.8s |  |
| 145 | `Try-v5` | 20 | 3.4s |  |
| 146 | `Try-v6` | 20 | 1.4s |  |
| 147 | `Try-v7` | 20 | 3.0s |  |
| 148 | `Try-v8` | 20 | 3.5s |  |
| 149 | `Video-v5` | 7 | 2.9s |  |
| 150 | `Video-v6` | 85 | 4.5s |  |
| 151 | `Video-v7` | 85 | 4.1s |  |
| 152 | `Video-v8` | 85 | 2.5s |  |
| 153 | `XML-v5` | 449 | 15.0s |  |
| 154 | `XML-v6` | 486 | 15.9s |  |
| 155 | `XML-v7` | 486 | 15.4s |  |
| 156 | `XMLNode-v5` | 207 | 7.4s |  |
| 157 | `XMLNode-v6` | 207 | 7.4s |  |
| 158 | `XMLNode-v7` | 207 | 6.5s |  |
| 159 | `XMLNode-v8` | 207 | 2.4s |  |
| 160 | `XMLSocket-v5` | 35 | 3.2s |  |
| 161 | `XMLSocket-v6` | 35 | 3.1s |  |
| 162 | `XMLSocket-v7` | 35 | 2.8s |  |
| 163 | `XMLSocket-v8` | 35 | 2.2s |  |
| 164 | `argstest-v5` | 4 | 2.7s |  |
| 165 | `array-v5` | 560 | 23.4s |  |
| 166 | `array-v6` | 644 | 26.8s |  |
| 167 | `array-v7` | 654 | 28.7s |  |
| 168 | `array-v8` | 654 | 3.4s |  |
| 169 | `case-v5` | 39 | 2.8s |  |
| 170 | `case-v6` | 73 | 3.6s |  |
| 171 | `case-v7` | 67 | 3.3s |  |
| 172 | `case-v8` | 67 | 2.0s |  |
| 173 | `delete-v5` | 61 | 3.0s |  |
| 174 | `delete-v6` | 61 | 2.6s |  |
| 175 | `delete-v7` | 61 | 2.8s |  |
| 176 | `delete-v8` | 61 | 2.1s |  |
| 177 | `enumerate-v5` | 6 | 3.8s |  |
| 178 | `enumerate-v6` | 49 | 4.9s |  |
| 179 | `enumerate-v7` | 49 | 4.4s |  |
| 180 | `enumerate-v8` | 49 | 3.1s |  |
| 181 | `flash-v5` | 10 | 3.9s |  |
| 182 | `flash-v6` | 10 | 3.9s |  |
| 183 | `flash-v7` | 10 | 3.4s |  |
| 184 | `flash-v8` | 41 | 4.7s |  |
| 185 | `getvariable-v5` | 58 | 5.1s |  |
| 186 | `getvariable-v6` | 64 | 5.2s |  |
| 187 | `getvariable-v7` | 64 | 6.2s |  |
| 188 | `getvariable-v8` | 64 | 3.7s |  |
| 189 | `ops-v5` | 260 | 13.5s |  |
| 190 | `ops-v6` | 260 | 12.8s |  |
| 191 | `ops-v7` | 262 | 13.9s |  |
| 192 | `ops-v8` | 262 | 3.8s |  |
| 193 | `setProperty-v5` | 52 | 3.6s |  |
| 194 | `setProperty-v6` | 52 | 4.1s |  |
| 195 | `setProperty-v7` | 52 | 3.5s |  |
| 196 | `setProperty-v8` | 52 | 2.7s |  |
| 197 | `swap-v5` | 7 | 2.8s |  |
| 198 | `swap-v6` | 7 | 1.4s |  |
| 199 | `swap-v7` | 7 | 2.9s |  |
| 200 | `swap-v8` | 7 | 2.3s |  |
| 201 | `targetPath-v5` | 12 | 5.0s |  |
| 202 | `targetPath-v6` | 23 | 3.7s |  |
| 203 | `targetPath-v7` | 23 | 3.2s |  |
| 204 | `targetPath-v8` | 23 | 2.7s |  |
| 205 | `toString_valueOf-v5` | 137 | 6.9s |  |
| 206 | `toString_valueOf-v6` | 155 | 7.5s |  |
| 207 | `toString_valueOf-v7` | 155 | 6.8s |  |
| 208 | `toString_valueOf-v8` | 155 | 3.0s |  |
| 209 | `with-v5` | 49 | 5.1s |  |
| 210 | `with-v6` | 107 | 6.3s |  |
| 211 | `with-v7` | 107 | 5.9s |  |
| 212 | `with-v8` | 107 | 3.1s |  |

## Ruffle-Matched Tests

**97 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `ASnative-v5` | 34 | 35 | 1.5s |  |
| 2 | `ASnative-v6` | 39 | 40 | 1.5s |  |
| 3 | `ASnative-v7` | 39 | 40 | 1.5s |  |
| 4 | `ASnative-v8` | 39 | 40 | 1.5s |  |
| 5 | `Camera-v6` | 57 | 57 | 4.2s |  |
| 6 | `Camera-v7` | 57 | 57 | 3.8s |  |
| 7 | `Camera-v8` | 57 | 57 | 2.2s |  |
| 8 | `Date-v5` | 6 | 7 | 18.3s |  |
| 9 | `Date-v5__fp9` | 11 | 12 | 3.3s |  |
| 10 | `Date-v6` | 6 | 6 | 20.1s |  |
| 11 | `Date-v6__fp9` | 11 | 11 | 12.7s |  |
| 12 | `Date-v7` | 6 | 6 | 12.7s |  |
| 13 | `Date-v7__fp9` | 11 | 11 | 1.9s |  |
| 14 | `Date-v8` | 6 | 6 | 2.3s |  |
| 15 | `Date-v8__fp9` | 11 | 11 | 1.9s |  |
| 16 | `Global-v5__fp10` | 1 | 4 | 2.5s |  |
| 17 | `Global-v5__fp9` | 2 | 5 | 2.5s |  |
| 18 | `Inheritance-v5` | 1 | 17 | 4.9s |  |
| 19 | `Inheritance-v6` | 1 | 11 | 6.5s |  |
| 20 | `Inheritance-v7` | 1 | 5 | 6.8s |  |
| 21 | `Inheritance-v8` | 1 | 5 | 2.7s |  |
| 22 | `Math-v5` | 5 | 5 | 16.1s |  |
| 23 | `Math-v6` | 5 | 5 | 2.1s |  |
| 24 | `Math-v7` | 5 | 5 | 16.6s |  |
| 25 | `Math-v8` | 5 | 5 | 3.4s |  |
| 26 | `Microphone-v6` | 31 | 31 | 4.8s |  |
| 27 | `Microphone-v7` | 31 | 31 | 4.4s |  |
| 28 | `Microphone-v8` | 31 | 31 | 2.9s |  |
| 29 | `MovieClip-v6__fp10` | 3 | 61 | 2.4s |  |
| 30 | `MovieClip-v6__fp14` | 3 | 61 | 2.4s |  |
| 31 | `MovieClip-v6__fp19` | 636 | 641 | 2.5s |  |
| 32 | `MovieClip-v6__fp9` | 2 | 62 | 2.6s |  |
| 33 | `MovieClip-v7__fp10` | 3 | 65 | 2.7s |  |
| 34 | `MovieClip-v7__fp14` | 3 | 65 | 2.6s |  |
| 35 | `MovieClip-v7__fp19` | 663 | 668 | 49.0s |  |
| 36 | `MovieClip-v7__fp9` | 2 | 66 | 2.9s |  |
| 37 | `MovieClip-v8__fp10` | 3 | 66 | 3.2s |  |
| 38 | `MovieClip-v8__fp14` | 3 | 66 | 3.2s |  |
| 39 | `MovieClip-v8__fp19` | 781 | 786 | 3.2s |  |
| 40 | `MovieClip-v8__fp9` | 10 | 69 | 3.1s |  |
| 41 | `MovieClipLoader-v7` | 118 | 118 | 4.8s |  |
| 42 | `MovieClipLoader-v8` | 118 | 118 | 3.4s |  |
| 43 | `NetConnection-v6__fp9` | 5 | 50 | 2.1s |  |
| 44 | `NetConnection-v7__fp9` | 5 | 46 | 2.1s |  |
| 45 | `NetConnection-v8__fp9` | 5 | 46 | 2.1s |  |
| 46 | `Object-v5__fp19` | 5 | 7 | 1.9s |  |
| 47 | `Object-v5__fp9` | 5 | 7 | 1.8s |  |
| 48 | `Object-v6__fp19` | 5 | 24 | 1.9s |  |
| 49 | `Object-v6__fp9` | 5 | 24 | 15.0s |  |
| 50 | `Object-v7__fp19` | 5 | 15 | 2.9s |  |
| 51 | `Object-v7__fp9` | 5 | 15 | 2.9s |  |
| 52 | `Object-v8__fp19` | 5 | 15 | 2.9s |  |
| 53 | `Object-v8__fp9` | 5 | 15 | 2.9s |  |
| 54 | `Stage-v6` | 14 | 14 | 3.4s |  |
| 55 | `Stage-v6__fp10` | 13 | 13 | 1.8s |  |
| 56 | `Stage-v6__fp9` | 12 | 12 | 1.8s |  |
| 57 | `Stage-v7` | 14 | 14 | 3.1s |  |
| 58 | `Stage-v7__fp10` | 13 | 13 | 1.8s |  |
| 59 | `Stage-v7__fp9` | 12 | 12 | 1.9s |  |
| 60 | `Stage-v8` | 14 | 14 | 4.8s |  |
| 61 | `Stage-v8__fp10` | 13 | 13 | 2.6s |  |
| 62 | `Stage-v8__fp9` | 12 | 12 | 2.6s |  |
| 63 | `TextField-v6` | 13 | 55 | 27.3s |  |
| 64 | `TextField-v6__fp13` | 13 | 55 | 3.5s |  |
| 65 | `TextField-v6__fp14` | 15 | 57 | 3.5s |  |
| 66 | `TextField-v6__fp16` | 15 | 57 | 3.5s |  |
| 67 | `TextField-v6__fp9` | 15 | 57 | 3.5s |  |
| 68 | `TextField-v7` | 13 | 45 | 29.1s |  |
| 69 | `TextField-v7__fp13` | 13 | 45 | 3.5s |  |
| 70 | `TextField-v7__fp14` | 15 | 47 | 3.6s |  |
| 71 | `TextField-v7__fp16` | 15 | 47 | 3.6s |  |
| 72 | `TextField-v7__fp9` | 15 | 47 | 3.5s |  |
| 73 | `TextField-v8` | 12 | 44 | 29.5s |  |
| 74 | `TextField-v8__fp13` | 12 | 44 | 3.5s |  |
| 75 | `TextField-v8__fp14` | 14 | 46 | 21.4s |  |
| 76 | `TextField-v8__fp16` | 14 | 46 | 2.1s |  |
| 77 | `TextField-v8__fp9` | 14 | 46 | 2.1s |  |
| 78 | `TextFormat-v7` | 38 | 38 | 6.3s |  |
| 79 | `TextFormat-v8` | 36 | 36 | 6.2s |  |
| 80 | `TextFormat-v8__fp9` | 36 | 36 | 1.9s |  |
| 81 | `Transform-v8__fp9` | 1 | 7 | 1.9s |  |
| 82 | `XML-v8` | 21 | 103 | 5.1s |  |
| 83 | `XMLNode-v5__fp10` | 21 | 41 | 1.9s |  |
| 84 | `XMLNode-v5__fp9` | 22 | 41 | 1.9s |  |
| 85 | `XMLNode-v6__fp10` | 21 | 41 | 1.9s |  |
| 86 | `XMLNode-v6__fp9` | 22 | 41 | 1.9s |  |
| 87 | `XMLNode-v7__fp10` | 21 | 41 | 1.4s |  |
| 88 | `XMLNode-v7__fp9` | 22 | 41 | 1.4s |  |
| 89 | `XMLNode-v8__fp9` | 3 | 22 | 2.0s |  |
| 90 | `flash-v8__fp9` | 4 | 5 | 2.7s |  |
| 91 | `ops-v5__fp9` | 12 | 19 | 3.2s |  |
| 92 | `ops-v6__fp9` | 12 | 21 | 3.2s |  |
| 93 | `ops-v7__fp9` | 12 | 21 | 3.3s |  |
| 94 | `setProperty-v5__fp9` | 6 | 49 | 2.1s |  |
| 95 | `setProperty-v6__fp9` | 6 | 49 | 2.2s |  |
| 96 | `setProperty-v7__fp9` | 6 | 49 | 2.1s |  |
| 97 | `setProperty-v8__fp9` | 6 | 49 | 2.1s |  |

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
| 22 | `XML-v6__fp9` | 98.4% | 478 | 486 | 8 |  |
| 23 | `XML-v7__fp9` | 98.4% | 478 | 486 | 8 |  |
| 24 | `array-v7__fp14` | 98.3% | 643 | 654 | 11 |  |
| 25 | `array-v7__fp9` | 98.3% | 643 | 654 | 11 |  |
| 26 | `array-v8__fp14` | 98.3% | 643 | 654 | 11 |  |
| 27 | `array-v8__fp9` | 98.3% | 643 | 654 | 11 |  |
| 28 | `array-v6__fp14` | 98.3% | 633 | 644 | 11 |  |
| 29 | `array-v6__fp9` | 98.3% | 633 | 644 | 11 |  |
| 30 | `XML-v5__fp9` | 98.2% | 441 | 449 | 8 |  |
| 31 | `Function-v7__fp14` | 96.7% | 263 | 272 | 9 |  |
| 32 | `Function-v7__fp9` | 96.7% | 263 | 272 | 9 |  |
| 33 | `Function-v8__fp14` | 96.7% | 263 | 272 | 9 |  |
| 34 | `Function-v8__fp9` | 96.7% | 263 | 272 | 9 |  |
| 35 | `Function-v6__fp14` | 96.7% | 262 | 271 | 9 |  |
| 36 | `Function-v6__fp9` | 96.7% | 262 | 271 | 9 |  |
| 37 | `getvariable-v6__fp9` | 95.3% | 61 | 64 | 3 |  |
| 38 | `getvariable-v7__fp9` | 95.3% | 61 | 64 | 3 |  |
| 39 | `getvariable-v8__fp9` | 95.3% | 61 | 64 | 3 |  |
| 40 | `Function-v5__fp14` | 94.9% | 150 | 158 | 8 |  |
| 41 | `Function-v5__fp9` | 94.9% | 150 | 158 | 8 |  |
| 42 | `getvariable-v5__fp9` | 94.8% | 55 | 58 | 3 |  |
| 43 | `XML-v8__fp9` | 94.2% | 458 | 486 | 28 |  |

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
| 22 | `XML-v6__fp9` | 98.4% | 478/486 | 486 | 486 |  |
| 23 | `XML-v7__fp9` | 98.4% | 478/486 | 486 | 486 |  |
| 24 | `array-v7__fp14` | 98.3% | 643/654 | 654 | 654 |  |
| 25 | `array-v7__fp9` | 98.3% | 643/654 | 654 | 654 |  |
| 26 | `array-v8__fp14` | 98.3% | 643/654 | 654 | 654 |  |
| 27 | `array-v8__fp9` | 98.3% | 643/654 | 654 | 654 |  |
| 28 | `array-v6__fp14` | 98.3% | 633/644 | 644 | 644 |  |
| 29 | `array-v6__fp9` | 98.3% | 633/644 | 644 | 644 |  |
| 30 | `XML-v5__fp9` | 98.2% | 441/449 | 449 | 449 |  |
| 31 | `Function-v7__fp14` | 96.7% | 263/272 | 272 | 272 |  |
| 32 | `Function-v7__fp9` | 96.7% | 263/272 | 272 | 272 |  |
| 33 | `Function-v8__fp14` | 96.7% | 263/272 | 272 | 272 |  |
| 34 | `Function-v8__fp9` | 96.7% | 263/272 | 272 | 272 |  |
| 35 | `Function-v6__fp14` | 96.7% | 262/271 | 271 | 271 |  |
| 36 | `Function-v6__fp9` | 96.7% | 262/271 | 271 | 271 |  |
| 37 | `getvariable-v6__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 38 | `getvariable-v7__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 39 | `getvariable-v8__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 40 | `Function-v5__fp14` | 94.9% | 150/158 | 158 | 158 |  |
| 41 | `Function-v5__fp9` | 94.9% | 150/158 | 158 | 158 |  |
| 42 | `getvariable-v5__fp9` | 94.8% | 55/58 | 58 | 58 |  |
| 43 | `XML-v8__fp9` | 94.2% | 458/486 | 486 | 465 |  |
| 44 | `argstest-v8__fp11` | 3.4% | 127/3706 | 3706 | 2479 |  |
| 45 | `argstest-v8__fp14` | 3.4% | 127/3706 | 3706 | 2479 |  |
| 46 | `argstest-v6__fp10` | 2.6% | 85/3309 | 3309 | 2184 |  |
| 47 | `argstest-v6` | 2.5% | 82/3309 | 3309 | 2192 |  |
| 48 | `argstest-v6__fp11` | 2.3% | 77/3309 | 3309 | 2231 |  |
| 49 | `argstest-v6__fp14` | 2.3% | 77/3309 | 3309 | 2231 |  |
| 50 | `argstest-v8__fp13` | 2.2% | 80/3706 | 3706 | 2433 |  |
| 51 | `argstest-v8__fp18` | 2.2% | 80/3706 | 3706 | 2433 |  |
| 52 | `argstest-v8` | 1.7% | 63/3706 | 3706 | 2434 |  |
| 53 | `argstest-v7__fp9` | 1.6% | 53/3316 | 3316 | 1996 |  |
| 54 | `argstest-v6__fp13` | 1.5% | 48/3309 | 3309 | 2191 |  |
| 55 | `argstest-v6__fp18` | 1.5% | 48/3309 | 3309 | 2191 |  |
| 56 | `argstest-v7__fp10` | 1.4% | 46/3316 | 3316 | 2058 |  |
| 57 | `argstest-v7` | 1.4% | 45/3316 | 3316 | 2061 |  |
| 58 | `argstest-v7__fp13` | 1.4% | 45/3316 | 3316 | 2060 |  |
| 59 | `argstest-v7__fp18` | 1.4% | 45/3316 | 3316 | 2060 |  |
| 60 | `argstest-v6__fp9` | 1.1% | 36/3309 | 3309 | 2114 |  |
| 61 | `argstest-v7__fp11` | 1.0% | 34/3316 | 3316 | 2102 |  |
| 62 | `argstest-v7__fp14` | 1.0% | 34/3316 | 3316 | 2102 |  |
