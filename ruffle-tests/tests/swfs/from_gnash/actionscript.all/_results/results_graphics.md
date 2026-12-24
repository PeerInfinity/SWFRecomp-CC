# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 03:16 UTC

**Git SHA**: `662097b285`

**Run Duration**: 40m 42s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **212** (57.1%) |
| Ruffle-matched | 97 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **309** (83.3%) |
| Failing | 62 |
| Total expected lines | 124052 |
| Matching lines | 79720 (64.3%) |
| Mismatched lines | 44332 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 62 | 100.0% |

## Passing Tests

**212 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `Accessibility-v5` | 15 | 3.1s |  |
| 2 | `Accessibility-v6` | 19 | 3.1s |  |
| 3 | `Accessibility-v7` | 19 | 2.8s |  |
| 4 | `Accessibility-v8` | 19 | 2.4s |  |
| 5 | `AsBroadcaster-v5` | 11 | 3.2s |  |
| 6 | `AsBroadcaster-v6` | 121 | 5.9s |  |
| 7 | `AsBroadcaster-v7` | 121 | 5.5s |  |
| 8 | `AsBroadcaster-v8` | 121 | 2.6s |  |
| 9 | `BitmapData-v5` | 7 | 3.0s |  |
| 10 | `BitmapData-v6` | 7 | 20.8s |  |
| 11 | `BitmapData-v7` | 7 | 2.3s |  |
| 12 | `BitmapData-v8` | 417 | 40.0s |  |
| 13 | `Boolean-v5` | 38 | 2.9s |  |
| 14 | `Boolean-v6` | 38 | 2.5s |  |
| 15 | `Boolean-v7` | 38 | 3.0s |  |
| 16 | `Boolean-v8` | 38 | 2.1s |  |
| 17 | `Camera-v5` | 7 | 2.5s |  |
| 18 | `Color-v5` | 140 | 5.5s |  |
| 19 | `Color-v6` | 171 | 6.7s |  |
| 20 | `Color-v7` | 161 | 32.4s |  |
| 21 | `Color-v8` | 161 | 3.1s |  |
| 22 | `ColorTransform-v5` | 7 | 3.6s |  |
| 23 | `ColorTransform-v6` | 7 | 1.7s |  |
| 24 | `ColorTransform-v7` | 7 | 3.1s |  |
| 25 | `ColorTransform-v8` | 55 | 4.9s |  |
| 26 | `ContextMenu-v5` | 7 | 3.6s |  |
| 27 | `ContextMenu-v6` | 7 | 1.7s |  |
| 28 | `ContextMenu-v7` | 131 | 6.6s |  |
| 29 | `ContextMenu-v8` | 131 | 3.0s |  |
| 30 | `Error-v5` | 28 | 2.8s |  |
| 31 | `Error-v6` | 31 | 2.8s |  |
| 32 | `Error-v7` | 31 | 2.4s |  |
| 33 | `Error-v8` | 31 | 1.9s |  |
| 34 | `ExternalInterface-v5` | 7 | 2.4s |  |
| 35 | `ExternalInterface-v6` | 55 | 3.1s |  |
| 36 | `ExternalInterface-v7` | 55 | 2.7s |  |
| 37 | `ExternalInterface-v8` | 118 | 4.5s |  |
| 38 | `Function-v5` | 158 | 30.5s |  |
| 39 | `Function-v5__fp13` | 158 | 2.6s |  |
| 40 | `Function-v6` | 271 | 11.3s |  |
| 41 | `Function-v7` | 272 | 11.0s |  |
| 42 | `Function-v8` | 272 | 3.2s |  |
| 43 | `Global-v5` | 172 | 6.5s |  |
| 44 | `Global-v6` | 210 | 7.9s |  |
| 45 | `Global-v7` | 182 | 6.8s |  |
| 46 | `Global-v8` | 169 | 6.4s |  |
| 47 | `HitTest-v6` | 88 | 4.9s |  |
| 48 | `HitTest-v7` | 88 | 21.3s |  |
| 49 | `HitTest-v8` | 88 | 4.1s |  |
| 50 | `Instance-v5` | 52 | 2.9s |  |
| 51 | `Instance-v6` | 52 | 1.8s |  |
| 52 | `Instance-v7` | 52 | 2.7s |  |
| 53 | `Instance-v8` | 52 | 1.9s |  |
| 54 | `Key-v5` | 51 | 3.1s |  |
| 55 | `Key-v6` | 55 | 3.0s |  |
| 56 | `Key-v7` | 55 | 2.7s |  |
| 57 | `Key-v8` | 55 | 31.3s |  |
| 58 | `LoadVars-v5` | 8 | 3.8s |  |
| 59 | `LoadVars-v6` | 152 | 7.7s |  |
| 60 | `LoadVars-v7` | 152 | 7.3s |  |
| 61 | `LoadVars-v8` | 152 | 4.0s |  |
| 62 | `LocalConnection-v5` | 7 | 3.7s |  |
| 63 | `LocalConnection-v6` | 58 | 5.0s |  |
| 64 | `LocalConnection-v7` | 58 | 4.5s |  |
| 65 | `LocalConnection-v8` | 58 | 3.0s |  |
| 66 | `Matrix-v5` | 7 | 3.7s |  |
| 67 | `Matrix-v6` | 168 | 9.5s |  |
| 68 | `Matrix-v7` | 168 | 9.7s |  |
| 69 | `Matrix-v8` | 168 | 3.2s |  |
| 70 | `Microphone-v5` | 6 | 3.7s |  |
| 71 | `Mouse-v5` | 13 | 3.8s |  |
| 72 | `Mouse-v6` | 21 | 3.9s |  |
| 73 | `Mouse-v7` | 21 | 3.5s |  |
| 74 | `Mouse-v8` | 21 | 3.0s |  |
| 75 | `MovieClip-v5` | 363 | 15.7s |  |
| 76 | `MovieClip-v6` | 936 | 58.3s |  |
| 77 | `MovieClip-v7` | 969 | 42.2s |  |
| 78 | `MovieClip-v8` | 1087 | 74.4s |  |
| 79 | `MovieClipLoader-v5` | 6 | 3.8s |  |
| 80 | `MovieClipLoader-v6` | 6 | 1.8s |  |
| 81 | `NetConnection-v5` | 7 | 3.7s |  |
| 82 | `NetConnection-v6` | 126 | 7.1s |  |
| 83 | `NetConnection-v7` | 126 | 7.0s |  |
| 84 | `NetConnection-v8` | 126 | 3.2s |  |
| 85 | `NetStream-v5` | 6 | 3.7s |  |
| 86 | `NetStream-v6` | 80 | 5.5s |  |
| 87 | `NetStream-v7` | 80 | 4.9s |  |
| 88 | `NetStream-v8` | 80 | 18.4s |  |
| 89 | `Number-v5` | 244 | 7.5s |  |
| 90 | `Number-v6` | 239 | 7.4s |  |
| 91 | `Number-v7` | 237 | 7.4s |  |
| 92 | `Number-v8` | 237 | 2.0s |  |
| 93 | `Object-v5` | 145 | 4.9s |  |
| 94 | `Object-v5__fp18` | 145 | 1.7s |  |
| 95 | `Object-v6` | 333 | 10.3s |  |
| 96 | `Object-v6__fp18` | 333 | 1.7s |  |
| 97 | `Object-v7` | 333 | 13.6s |  |
| 98 | `Object-v7__fp18` | 333 | 2.3s |  |
| 99 | `Object-v8` | 333 | 3.1s |  |
| 100 | `Object-v8__fp18` | 333 | 2.2s |  |
| 101 | `Point-v5` | 7 | 3.0s |  |
| 102 | `Point-v6` | 7 | 1.5s |  |
| 103 | `Point-v7` | 7 | 2.6s |  |
| 104 | `Point-v8` | 193 | 25.7s |  |
| 105 | `Random-v5` | 30 | 2.8s |  |
| 106 | `Random-v6` | 30 | 1.2s |  |
| 107 | `Random-v7` | 30 | 2.4s |  |
| 108 | `Random-v8` | 30 | 1.9s |  |
| 109 | `Rectangle-v5` | 7 | 2.4s |  |
| 110 | `Rectangle-v6` | 7 | 1.2s |  |
| 111 | `Rectangle-v7` | 7 | 2.0s |  |
| 112 | `Rectangle-v8` | 166 | 5.7s |  |
| 113 | `Selection-v5` | 21 | 2.6s |  |
| 114 | `Selection-v6` | 125 | 4.7s |  |
| 115 | `Selection-v7` | 125 | 4.2s |  |
| 116 | `Selection-v8` | 125 | 35.6s |  |
| 117 | `Sound-v5` | 100 | 7.8s |  |
| 118 | `Sound-v6` | 121 | 8.6s |  |
| 119 | `Sound-v7` | 121 | 7.5s |  |
| 120 | `Sound-v8` | 121 | 3.2s |  |
| 121 | `Stage-v5` | 38 | 4.1s |  |
| 122 | `String-v5` | 358 | 15.4s |  |
| 123 | `String-v6` | 377 | 16.1s |  |
| 124 | `String-v7` | 377 | 15.8s |  |
| 125 | `String-v8` | 377 | 2.6s |  |
| 126 | `System-v5` | 67 | 3.9s |  |
| 127 | `System-v6` | 100 | 4.4s |  |
| 128 | `System-v7` | 101 | 4.9s |  |
| 129 | `System-v8` | 101 | 2.3s |  |
| 130 | `TextField-v5` | 12 | 2.9s |  |
| 131 | `TextFieldHTML-v5` | 6 | 2.4s |  |
| 132 | `TextFieldHTML-v6` | 37 | 2.9s |  |
| 133 | `TextFieldHTML-v7` | 37 | 2.6s |  |
| 134 | `TextFieldHTML-v8` | 37 | 1.9s |  |
| 135 | `TextFormat-v5` | 128 | 4.6s |  |
| 136 | `TextFormat-v6` | 128 | 1.2s |  |
| 137 | `TextSnapshot-v5` | 7 | 23.4s |  |
| 138 | `TextSnapshot-v6` | 173 | 8.6s |  |
| 139 | `TextSnapshot-v7` | 173 | 8.1s |  |
| 140 | `TextSnapshot-v8` | 173 | 2.6s |  |
| 141 | `Transform-v5` | 7 | 3.0s |  |
| 142 | `Transform-v6` | 7 | 2.5s |  |
| 143 | `Transform-v7` | 7 | 2.7s |  |
| 144 | `Transform-v8` | 101 | 6.2s |  |
| 145 | `Try-v5` | 20 | 3.9s |  |
| 146 | `Try-v6` | 20 | 1.5s |  |
| 147 | `Try-v7` | 20 | 3.4s |  |
| 148 | `Try-v8` | 20 | 21.9s |  |
| 149 | `Video-v5` | 7 | 2.4s |  |
| 150 | `Video-v6` | 85 | 3.5s |  |
| 151 | `Video-v7` | 85 | 3.2s |  |
| 152 | `Video-v8` | 85 | 1.9s |  |
| 153 | `XML-v5` | 449 | 11.6s |  |
| 154 | `XML-v6` | 486 | 12.8s |  |
| 155 | `XML-v7` | 486 | 12.6s |  |
| 156 | `XMLNode-v5` | 207 | 9.3s |  |
| 157 | `XMLNode-v6` | 207 | 9.3s |  |
| 158 | `XMLNode-v7` | 207 | 8.1s |  |
| 159 | `XMLNode-v8` | 207 | 2.6s |  |
| 160 | `XMLSocket-v5` | 35 | 3.1s |  |
| 161 | `XMLSocket-v6` | 35 | 3.1s |  |
| 162 | `XMLSocket-v7` | 35 | 2.7s |  |
| 163 | `XMLSocket-v8` | 35 | 2.1s |  |
| 164 | `argstest-v5` | 4 | 2.7s |  |
| 165 | `array-v5` | 560 | 25.6s |  |
| 166 | `array-v6` | 644 | 29.7s |  |
| 167 | `array-v7` | 654 | 30.8s |  |
| 168 | `array-v8` | 654 | 3.3s |  |
| 169 | `case-v5` | 39 | 3.5s |  |
| 170 | `case-v6` | 73 | 4.5s |  |
| 171 | `case-v7` | 67 | 4.3s |  |
| 172 | `case-v8` | 67 | 2.6s |  |
| 173 | `delete-v5` | 61 | 3.9s |  |
| 174 | `delete-v6` | 61 | 3.3s |  |
| 175 | `delete-v7` | 61 | 3.5s |  |
| 176 | `delete-v8` | 61 | 2.5s |  |
| 177 | `enumerate-v5` | 6 | 28.8s |  |
| 178 | `enumerate-v6` | 49 | 4.6s |  |
| 179 | `enumerate-v7` | 49 | 4.1s |  |
| 180 | `enumerate-v8` | 49 | 2.8s |  |
| 181 | `flash-v5` | 10 | 3.4s |  |
| 182 | `flash-v6` | 10 | 3.4s |  |
| 183 | `flash-v7` | 10 | 2.9s |  |
| 184 | `flash-v8` | 41 | 4.4s |  |
| 185 | `getvariable-v5` | 58 | 4.8s |  |
| 186 | `getvariable-v6` | 64 | 5.2s |  |
| 187 | `getvariable-v7` | 64 | 4.2s |  |
| 188 | `getvariable-v8` | 64 | 2.5s |  |
| 189 | `ops-v5` | 260 | 9.8s |  |
| 190 | `ops-v6` | 260 | 9.3s |  |
| 191 | `ops-v7` | 262 | 9.9s |  |
| 192 | `ops-v8` | 262 | 2.6s |  |
| 193 | `setProperty-v5` | 52 | 2.9s |  |
| 194 | `setProperty-v6` | 52 | 2.9s |  |
| 195 | `setProperty-v7` | 52 | 2.6s |  |
| 196 | `setProperty-v8` | 52 | 2.1s |  |
| 197 | `swap-v5` | 7 | 2.2s |  |
| 198 | `swap-v6` | 7 | 1.1s |  |
| 199 | `swap-v7` | 7 | 2.0s |  |
| 200 | `swap-v8` | 7 | 1.8s |  |
| 201 | `targetPath-v5` | 12 | 29.8s |  |
| 202 | `targetPath-v6` | 23 | 3.7s |  |
| 203 | `targetPath-v7` | 23 | 3.2s |  |
| 204 | `targetPath-v8` | 23 | 2.7s |  |
| 205 | `toString_valueOf-v5` | 137 | 6.6s |  |
| 206 | `toString_valueOf-v6` | 155 | 7.4s |  |
| 207 | `toString_valueOf-v7` | 155 | 6.9s |  |
| 208 | `toString_valueOf-v8` | 155 | 2.8s |  |
| 209 | `with-v5` | 49 | 5.0s |  |
| 210 | `with-v6` | 107 | 6.2s |  |
| 211 | `with-v7` | 107 | 5.7s |  |
| 212 | `with-v8` | 107 | 3.4s |  |

## Ruffle-Matched Tests

**97 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `ASnative-v5` | 34 | 35 | 6.3s |  |
| 2 | `ASnative-v6` | 39 | 40 | 6.4s |  |
| 3 | `ASnative-v7` | 39 | 40 | 6.0s |  |
| 4 | `ASnative-v8` | 39 | 40 | 2.6s |  |
| 5 | `Camera-v6` | 57 | 57 | 4.2s |  |
| 6 | `Camera-v7` | 57 | 57 | 3.9s |  |
| 7 | `Camera-v8` | 57 | 57 | 2.2s |  |
| 8 | `Date-v5` | 6 | 7 | 15.8s |  |
| 9 | `Date-v5__fp9` | 11 | 12 | 2.7s |  |
| 10 | `Date-v6` | 6 | 6 | 17.4s |  |
| 11 | `Date-v6__fp9` | 11 | 11 | 31.2s |  |
| 12 | `Date-v7` | 6 | 6 | 12.8s |  |
| 13 | `Date-v7__fp9` | 11 | 11 | 1.8s |  |
| 14 | `Date-v8` | 6 | 6 | 2.3s |  |
| 15 | `Date-v8__fp9` | 11 | 11 | 1.8s |  |
| 16 | `Global-v5__fp10` | 1 | 4 | 1.8s |  |
| 17 | `Global-v5__fp9` | 2 | 5 | 1.8s |  |
| 18 | `Inheritance-v5` | 1 | 17 | 4.3s |  |
| 19 | `Inheritance-v6` | 1 | 11 | 5.8s |  |
| 20 | `Inheritance-v7` | 1 | 5 | 5.9s |  |
| 21 | `Inheritance-v8` | 1 | 5 | 2.4s |  |
| 22 | `Math-v5` | 5 | 5 | 16.8s |  |
| 23 | `Math-v6` | 5 | 5 | 2.0s |  |
| 24 | `Math-v7` | 5 | 5 | 17.3s |  |
| 25 | `Math-v8` | 5 | 5 | 3.3s |  |
| 26 | `Microphone-v6` | 31 | 31 | 5.5s |  |
| 27 | `Microphone-v7` | 31 | 31 | 4.9s |  |
| 28 | `Microphone-v8` | 31 | 31 | 3.1s |  |
| 29 | `MovieClip-v6__fp10` | 3 | 61 | 2.0s |  |
| 30 | `MovieClip-v6__fp14` | 3 | 61 | 2.0s |  |
| 31 | `MovieClip-v6__fp19` | 636 | 641 | 2.0s |  |
| 32 | `MovieClip-v6__fp9` | 2 | 62 | 2.0s |  |
| 33 | `MovieClip-v7__fp10` | 3 | 65 | 2.1s |  |
| 34 | `MovieClip-v7__fp14` | 3 | 65 | 2.1s |  |
| 35 | `MovieClip-v7__fp19` | 663 | 668 | 82.8s |  |
| 36 | `MovieClip-v7__fp9` | 2 | 66 | 3.2s |  |
| 37 | `MovieClip-v8__fp10` | 3 | 66 | 3.4s |  |
| 38 | `MovieClip-v8__fp14` | 3 | 66 | 3.4s |  |
| 39 | `MovieClip-v8__fp19` | 781 | 786 | 3.4s |  |
| 40 | `MovieClip-v8__fp9` | 10 | 69 | 3.4s |  |
| 41 | `MovieClipLoader-v7` | 118 | 118 | 31.4s |  |
| 42 | `MovieClipLoader-v8` | 118 | 118 | 4.2s |  |
| 43 | `NetConnection-v6__fp9` | 5 | 50 | 2.6s |  |
| 44 | `NetConnection-v7__fp9` | 5 | 46 | 2.6s |  |
| 45 | `NetConnection-v8__fp9` | 5 | 46 | 2.7s |  |
| 46 | `Object-v5__fp19` | 5 | 7 | 1.7s |  |
| 47 | `Object-v5__fp9` | 5 | 7 | 1.7s |  |
| 48 | `Object-v6__fp19` | 5 | 24 | 1.7s |  |
| 49 | `Object-v6__fp9` | 5 | 24 | 33.4s |  |
| 50 | `Object-v7__fp19` | 5 | 15 | 2.2s |  |
| 51 | `Object-v7__fp9` | 5 | 15 | 2.2s |  |
| 52 | `Object-v8__fp19` | 5 | 15 | 2.3s |  |
| 53 | `Object-v8__fp9` | 5 | 15 | 2.3s |  |
| 54 | `Stage-v6` | 14 | 14 | 4.9s |  |
| 55 | `Stage-v6__fp10` | 13 | 13 | 2.3s |  |
| 56 | `Stage-v6__fp9` | 12 | 12 | 2.6s |  |
| 57 | `Stage-v7` | 14 | 14 | 4.3s |  |
| 58 | `Stage-v7__fp10` | 13 | 13 | 2.3s |  |
| 59 | `Stage-v7__fp9` | 12 | 12 | 2.3s |  |
| 60 | `Stage-v8` | 14 | 14 | 23.0s |  |
| 61 | `Stage-v8__fp10` | 13 | 13 | 2.0s |  |
| 62 | `Stage-v8__fp9` | 12 | 12 | 2.0s |  |
| 63 | `TextField-v6` | 15 | 55 | 40.4s |  |
| 64 | `TextField-v6__fp13` | 15 | 55 | 2.0s |  |
| 65 | `TextField-v6__fp14` | 17 | 57 | 2.0s |  |
| 66 | `TextField-v6__fp16` | 17 | 57 | 2.0s |  |
| 67 | `TextField-v6__fp9` | 17 | 57 | 2.0s |  |
| 68 | `TextField-v7` | 15 | 45 | 21.9s |  |
| 69 | `TextField-v7__fp13` | 15 | 45 | 2.0s |  |
| 70 | `TextField-v7__fp14` | 17 | 47 | 2.0s |  |
| 71 | `TextField-v7__fp16` | 17 | 47 | 2.0s |  |
| 72 | `TextField-v7__fp9` | 17 | 47 | 2.0s |  |
| 73 | `TextField-v8` | 14 | 44 | 22.1s |  |
| 74 | `TextField-v8__fp13` | 14 | 44 | 2.0s |  |
| 75 | `TextField-v8__fp14` | 16 | 46 | 39.6s |  |
| 76 | `TextField-v8__fp16` | 16 | 46 | 1.9s |  |
| 77 | `TextField-v8__fp9` | 16 | 46 | 1.9s |  |
| 78 | `TextFormat-v7` | 38 | 38 | 5.9s |  |
| 79 | `TextFormat-v8` | 36 | 36 | 5.8s |  |
| 80 | `TextFormat-v8__fp9` | 36 | 36 | 1.7s |  |
| 81 | `Transform-v8__fp9` | 1 | 7 | 2.3s |  |
| 82 | `XML-v8` | 21 | 103 | 4.2s |  |
| 83 | `XMLNode-v5__fp10` | 21 | 41 | 2.2s |  |
| 84 | `XMLNode-v5__fp9` | 22 | 41 | 2.2s |  |
| 85 | `XMLNode-v6__fp10` | 21 | 41 | 2.2s |  |
| 86 | `XMLNode-v6__fp9` | 22 | 41 | 2.2s |  |
| 87 | `XMLNode-v7__fp10` | 21 | 41 | 1.5s |  |
| 88 | `XMLNode-v7__fp9` | 22 | 41 | 1.5s |  |
| 89 | `XMLNode-v8__fp9` | 3 | 22 | 2.1s |  |
| 90 | `flash-v8__fp9` | 4 | 5 | 2.4s |  |
| 91 | `ops-v5__fp9` | 12 | 19 | 2.2s |  |
| 92 | `ops-v6__fp9` | 12 | 21 | 2.2s |  |
| 93 | `ops-v7__fp9` | 12 | 21 | 2.2s |  |
| 94 | `setProperty-v5__fp9` | 6 | 49 | 1.6s |  |
| 95 | `setProperty-v6__fp9` | 6 | 49 | 1.6s |  |
| 96 | `setProperty-v7__fp9` | 6 | 49 | 1.6s |  |
| 97 | `setProperty-v8__fp9` | 6 | 49 | 1.6s |  |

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
| 44 | `argstest-v6__fp11` | 3.4% | 115/3358 | 3358 | 2231 |  |
| 45 | `argstest-v6__fp14` | 3.4% | 115/3358 | 3358 | 2231 |  |
| 46 | `argstest-v7__fp11` | 3.4% | 113/3358 | 3358 | 2102 |  |
| 47 | `argstest-v7__fp14` | 3.4% | 113/3358 | 3358 | 2102 |  |
| 48 | `argstest-v7__fp9` | 3.0% | 100/3358 | 3358 | 1996 |  |
| 49 | `argstest-v6__fp10` | 2.6% | 86/3358 | 3358 | 2184 |  |
| 50 | `argstest-v7__fp10` | 2.5% | 84/3358 | 3358 | 2058 |  |
| 51 | `argstest-v8__fp11` | 2.2% | 83/3712 | 3712 | 2479 |  |
| 52 | `argstest-v8__fp14` | 2.2% | 83/3712 | 3712 | 2479 |  |
| 53 | `argstest-v7` | 2.0% | 67/3358 | 3358 | 2061 |  |
| 54 | `argstest-v6__fp13` | 1.9% | 64/3358 | 3358 | 2191 |  |
| 55 | `argstest-v6__fp18` | 1.9% | 64/3358 | 3358 | 2191 |  |
| 56 | `argstest-v7__fp13` | 1.6% | 53/3358 | 3358 | 2060 |  |
| 57 | `argstest-v7__fp18` | 1.6% | 53/3358 | 3358 | 2060 |  |
| 58 | `argstest-v6` | 1.5% | 51/3358 | 3358 | 2192 |  |
| 59 | `argstest-v6__fp9` | 1.3% | 45/3358 | 3358 | 2114 |  |
| 60 | `argstest-v8__fp13` | 1.1% | 39/3712 | 3712 | 2433 |  |
| 61 | `argstest-v8__fp18` | 1.1% | 39/3712 | 3712 | 2433 |  |
| 62 | `argstest-v8` | 1.0% | 37/3712 | 3712 | 2434 |  |
