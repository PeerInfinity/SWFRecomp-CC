# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 05:25 UTC

**Git SHA**: `28748fbfa7`

**Run Duration**: 44m 39s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **212** (57.1%) |
| Ruffle-matched | 97 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **309** (83.3%) |
| Failing | 62 |
| Total expected lines | 124052 |
| Matching lines | 79548 (64.1%) |
| Mismatched lines | 44504 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 62 | 100.0% |

## Passing Tests

**212 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `Accessibility-v5` | 15 | 2.7s |  |
| 2 | `Accessibility-v6` | 19 | 2.8s |  |
| 3 | `Accessibility-v7` | 19 | 2.5s |  |
| 4 | `Accessibility-v8` | 19 | 2.1s |  |
| 5 | `AsBroadcaster-v5` | 11 | 2.8s |  |
| 6 | `AsBroadcaster-v6` | 121 | 5.4s |  |
| 7 | `AsBroadcaster-v7` | 121 | 4.9s |  |
| 8 | `AsBroadcaster-v8` | 121 | 2.5s |  |
| 9 | `BitmapData-v5` | 7 | 2.6s |  |
| 10 | `BitmapData-v6` | 7 | 24.4s |  |
| 11 | `BitmapData-v7` | 7 | 2.7s |  |
| 12 | `BitmapData-v8` | 417 | 50.6s |  |
| 13 | `Boolean-v5` | 38 | 3.8s |  |
| 14 | `Boolean-v6` | 38 | 3.1s |  |
| 15 | `Boolean-v7` | 38 | 3.7s |  |
| 16 | `Boolean-v8` | 38 | 2.6s |  |
| 17 | `Camera-v5` | 7 | 3.2s |  |
| 18 | `Color-v5` | 140 | 6.8s |  |
| 19 | `Color-v6` | 171 | 7.8s |  |
| 20 | `Color-v7` | 161 | 30.6s |  |
| 21 | `Color-v8` | 161 | 2.8s |  |
| 22 | `ColorTransform-v5` | 7 | 3.2s |  |
| 23 | `ColorTransform-v6` | 7 | 1.6s |  |
| 24 | `ColorTransform-v7` | 7 | 2.8s |  |
| 25 | `ColorTransform-v8` | 55 | 4.7s |  |
| 26 | `ContextMenu-v5` | 7 | 3.2s |  |
| 27 | `ContextMenu-v6` | 7 | 1.5s |  |
| 28 | `ContextMenu-v7` | 131 | 6.2s |  |
| 29 | `ContextMenu-v8` | 131 | 2.7s |  |
| 30 | `Error-v5` | 28 | 4.2s |  |
| 31 | `Error-v6` | 31 | 4.2s |  |
| 32 | `Error-v7` | 31 | 3.8s |  |
| 33 | `Error-v8` | 31 | 3.0s |  |
| 34 | `ExternalInterface-v5` | 7 | 3.8s |  |
| 35 | `ExternalInterface-v6` | 55 | 4.7s |  |
| 36 | `ExternalInterface-v7` | 55 | 4.1s |  |
| 37 | `ExternalInterface-v8` | 118 | 7.0s |  |
| 38 | `Function-v5` | 158 | 25.1s |  |
| 39 | `Function-v5__fp13` | 158 | 1.9s |  |
| 40 | `Function-v6` | 271 | 8.5s |  |
| 41 | `Function-v7` | 272 | 8.0s |  |
| 42 | `Function-v8` | 272 | 4.5s |  |
| 43 | `Global-v5` | 172 | 8.6s |  |
| 44 | `Global-v6` | 210 | 9.9s |  |
| 45 | `Global-v7` | 182 | 8.9s |  |
| 46 | `Global-v8` | 169 | 8.4s |  |
| 47 | `HitTest-v6` | 88 | 6.6s |  |
| 48 | `HitTest-v7` | 88 | 26.9s |  |
| 49 | `HitTest-v8` | 88 | 5.4s |  |
| 50 | `Instance-v5` | 52 | 4.1s |  |
| 51 | `Instance-v6` | 52 | 2.5s |  |
| 52 | `Instance-v7` | 52 | 3.8s |  |
| 53 | `Instance-v8` | 52 | 2.5s |  |
| 54 | `Key-v5` | 51 | 3.9s |  |
| 55 | `Key-v6` | 55 | 4.0s |  |
| 56 | `Key-v7` | 55 | 3.7s |  |
| 57 | `Key-v8` | 55 | 28.6s |  |
| 58 | `LoadVars-v5` | 8 | 3.2s |  |
| 59 | `LoadVars-v6` | 152 | 6.7s |  |
| 60 | `LoadVars-v7` | 152 | 6.3s |  |
| 61 | `LoadVars-v8` | 152 | 3.4s |  |
| 62 | `LocalConnection-v5` | 7 | 3.2s |  |
| 63 | `LocalConnection-v6` | 58 | 4.5s |  |
| 64 | `LocalConnection-v7` | 58 | 3.9s |  |
| 65 | `LocalConnection-v8` | 58 | 2.7s |  |
| 66 | `Matrix-v5` | 7 | 28.6s |  |
| 67 | `Matrix-v6` | 168 | 8.6s |  |
| 68 | `Matrix-v7` | 168 | 8.6s |  |
| 69 | `Matrix-v8` | 168 | 2.7s |  |
| 70 | `Microphone-v5` | 6 | 3.2s |  |
| 71 | `Mouse-v5` | 13 | 3.3s |  |
| 72 | `Mouse-v6` | 21 | 3.5s |  |
| 73 | `Mouse-v7` | 21 | 3.1s |  |
| 74 | `Mouse-v8` | 21 | 2.6s |  |
| 75 | `MovieClip-v5` | 363 | 15.2s |  |
| 76 | `MovieClip-v6` | 936 | 77.5s |  |
| 77 | `MovieClip-v7` | 969 | 56.3s |  |
| 78 | `MovieClip-v8` | 1087 | 58.3s |  |
| 79 | `MovieClipLoader-v5` | 6 | 3.3s |  |
| 80 | `MovieClipLoader-v6` | 6 | 1.4s |  |
| 81 | `NetConnection-v5` | 7 | 2.4s |  |
| 82 | `NetConnection-v6` | 126 | 4.5s |  |
| 83 | `NetConnection-v7` | 126 | 4.6s |  |
| 84 | `NetConnection-v8` | 126 | 2.0s |  |
| 85 | `NetStream-v5` | 6 | 2.4s |  |
| 86 | `NetStream-v6` | 80 | 3.6s |  |
| 87 | `NetStream-v7` | 80 | 3.3s |  |
| 88 | `NetStream-v8` | 80 | 30.2s |  |
| 89 | `Number-v5` | 244 | 11.2s |  |
| 90 | `Number-v6` | 239 | 11.0s |  |
| 91 | `Number-v7` | 237 | 10.9s |  |
| 92 | `Number-v8` | 237 | 3.1s |  |
| 93 | `Object-v5` | 145 | 7.6s |  |
| 94 | `Object-v5__fp18` | 145 | 2.6s |  |
| 95 | `Object-v6` | 333 | 14.9s |  |
| 96 | `Object-v6__fp18` | 333 | 2.7s |  |
| 97 | `Object-v7` | 333 | 16.1s |  |
| 98 | `Object-v7__fp18` | 333 | 2.9s |  |
| 99 | `Object-v8` | 333 | 3.9s |  |
| 100 | `Object-v8__fp18` | 333 | 2.9s |  |
| 101 | `Point-v5` | 7 | 3.8s |  |
| 102 | `Point-v6` | 7 | 1.8s |  |
| 103 | `Point-v7` | 7 | 3.3s |  |
| 104 | `Point-v8` | 193 | 29.0s |  |
| 105 | `Random-v5` | 30 | 3.3s |  |
| 106 | `Random-v6` | 30 | 1.5s |  |
| 107 | `Random-v7` | 30 | 3.0s |  |
| 108 | `Random-v8` | 30 | 2.4s |  |
| 109 | `Rectangle-v5` | 7 | 3.0s |  |
| 110 | `Rectangle-v6` | 7 | 1.5s |  |
| 111 | `Rectangle-v7` | 7 | 2.7s |  |
| 112 | `Rectangle-v8` | 166 | 7.7s |  |
| 113 | `Selection-v5` | 21 | 3.3s |  |
| 114 | `Selection-v6` | 125 | 6.5s |  |
| 115 | `Selection-v7` | 125 | 6.3s |  |
| 116 | `Selection-v8` | 125 | 32.3s |  |
| 117 | `Sound-v5` | 100 | 6.8s |  |
| 118 | `Sound-v6` | 121 | 7.5s |  |
| 119 | `Sound-v7` | 121 | 6.7s |  |
| 120 | `Sound-v8` | 121 | 3.4s |  |
| 121 | `Stage-v5` | 38 | 4.2s |  |
| 122 | `String-v5` | 358 | 12.5s |  |
| 123 | `String-v6` | 377 | 13.0s |  |
| 124 | `String-v7` | 377 | 12.7s |  |
| 125 | `String-v8` | 377 | 2.1s |  |
| 126 | `System-v5` | 67 | 3.0s |  |
| 127 | `System-v6` | 100 | 3.6s |  |
| 128 | `System-v7` | 101 | 3.7s |  |
| 129 | `System-v8` | 101 | 1.9s |  |
| 130 | `TextField-v5` | 12 | 2.3s |  |
| 131 | `TextFieldHTML-v5` | 6 | 3.8s |  |
| 132 | `TextFieldHTML-v6` | 37 | 5.1s |  |
| 133 | `TextFieldHTML-v7` | 37 | 3.8s |  |
| 134 | `TextFieldHTML-v8` | 37 | 3.1s |  |
| 135 | `TextFormat-v5` | 128 | 7.2s |  |
| 136 | `TextFormat-v6` | 128 | 1.8s |  |
| 137 | `TextSnapshot-v5` | 7 | 20.3s |  |
| 138 | `TextSnapshot-v6` | 173 | 8.0s |  |
| 139 | `TextSnapshot-v7` | 173 | 7.4s |  |
| 140 | `TextSnapshot-v8` | 173 | 2.3s |  |
| 141 | `Transform-v5` | 7 | 2.6s |  |
| 142 | `Transform-v6` | 7 | 2.2s |  |
| 143 | `Transform-v7` | 7 | 2.4s |  |
| 144 | `Transform-v8` | 101 | 5.1s |  |
| 145 | `Try-v5` | 20 | 3.2s |  |
| 146 | `Try-v6` | 20 | 1.3s |  |
| 147 | `Try-v7` | 20 | 2.9s |  |
| 148 | `Try-v8` | 20 | 22.6s |  |
| 149 | `Video-v5` | 7 | 2.5s |  |
| 150 | `Video-v6` | 85 | 3.5s |  |
| 151 | `Video-v7` | 85 | 3.2s |  |
| 152 | `Video-v8` | 85 | 2.0s |  |
| 153 | `XML-v5` | 449 | 12.4s |  |
| 154 | `XML-v6` | 486 | 14.1s |  |
| 155 | `XML-v7` | 486 | 13.7s |  |
| 156 | `XMLNode-v5` | 207 | 10.9s |  |
| 157 | `XMLNode-v6` | 207 | 11.0s |  |
| 158 | `XMLNode-v7` | 207 | 9.5s |  |
| 159 | `XMLNode-v8` | 207 | 3.3s |  |
| 160 | `XMLSocket-v5` | 35 | 22.1s |  |
| 161 | `XMLSocket-v6` | 35 | 3.0s |  |
| 162 | `XMLSocket-v7` | 35 | 2.8s |  |
| 163 | `XMLSocket-v8` | 35 | 2.1s |  |
| 164 | `argstest-v5` | 4 | 2.6s |  |
| 165 | `array-v5` | 560 | 56.3s |  |
| 166 | `array-v6` | 644 | 36.6s |  |
| 167 | `array-v7` | 654 | 38.6s |  |
| 168 | `array-v8` | 654 | 4.5s |  |
| 169 | `case-v5` | 39 | 3.6s |  |
| 170 | `case-v6` | 73 | 4.5s |  |
| 171 | `case-v7` | 67 | 4.4s |  |
| 172 | `case-v8` | 67 | 2.5s |  |
| 173 | `delete-v5` | 61 | 4.0s |  |
| 174 | `delete-v6` | 61 | 3.4s |  |
| 175 | `delete-v7` | 61 | 3.5s |  |
| 176 | `delete-v8` | 61 | 2.5s |  |
| 177 | `enumerate-v5` | 6 | 23.9s |  |
| 178 | `enumerate-v6` | 49 | 4.0s |  |
| 179 | `enumerate-v7` | 49 | 3.7s |  |
| 180 | `enumerate-v8` | 49 | 2.6s |  |
| 181 | `flash-v5` | 10 | 3.1s |  |
| 182 | `flash-v6` | 10 | 3.1s |  |
| 183 | `flash-v7` | 10 | 2.9s |  |
| 184 | `flash-v8` | 41 | 4.1s |  |
| 185 | `getvariable-v5` | 58 | 4.3s |  |
| 186 | `getvariable-v6` | 64 | 2.2s |  |
| 187 | `getvariable-v7` | 64 | 1.5s |  |
| 188 | `getvariable-v8` | 64 | 1.5s |  |
| 189 | `ops-v5` | 260 | 1.6s |  |
| 190 | `ops-v6` | 260 | 1.6s |  |
| 191 | `ops-v7` | 262 | 1.6s |  |
| 192 | `ops-v8` | 262 | 1.6s |  |
| 193 | `setProperty-v5` | 52 | 28.7s |  |
| 194 | `setProperty-v6` | 52 | 4.6s |  |
| 195 | `setProperty-v7` | 52 | 4.2s |  |
| 196 | `setProperty-v8` | 52 | 3.2s |  |
| 197 | `swap-v5` | 7 | 3.5s |  |
| 198 | `swap-v6` | 7 | 1.7s |  |
| 199 | `swap-v7` | 7 | 3.0s |  |
| 200 | `swap-v8` | 7 | 2.9s |  |
| 201 | `targetPath-v5` | 12 | 20.0s |  |
| 202 | `targetPath-v6` | 23 | 2.8s |  |
| 203 | `targetPath-v7` | 23 | 2.5s |  |
| 204 | `targetPath-v8` | 23 | 2.1s |  |
| 205 | `toString_valueOf-v5` | 137 | 5.2s |  |
| 206 | `toString_valueOf-v6` | 155 | 5.5s |  |
| 207 | `toString_valueOf-v7` | 155 | 5.6s |  |
| 208 | `toString_valueOf-v8` | 155 | 2.3s |  |
| 209 | `with-v5` | 49 | 4.1s |  |
| 210 | `with-v6` | 107 | 5.2s |  |
| 211 | `with-v7` | 107 | 4.8s |  |
| 212 | `with-v8` | 107 | 2.5s |  |

## Ruffle-Matched Tests

**97 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `ASnative-v5` | 34 | 35 | 24.1s |  |
| 2 | `ASnative-v6` | 39 | 40 | 5.9s |  |
| 3 | `ASnative-v7` | 39 | 40 | 5.2s |  |
| 4 | `ASnative-v8` | 39 | 40 | 2.3s |  |
| 5 | `Camera-v6` | 57 | 57 | 5.4s |  |
| 6 | `Camera-v7` | 57 | 57 | 4.8s |  |
| 7 | `Camera-v8` | 57 | 57 | 2.7s |  |
| 8 | `Date-v5` | 6 | 7 | 15.0s |  |
| 9 | `Date-v5__fp9` | 11 | 12 | 2.6s |  |
| 10 | `Date-v6` | 6 | 6 | 16.6s |  |
| 11 | `Date-v6__fp9` | 11 | 11 | 42.8s |  |
| 12 | `Date-v7` | 6 | 6 | 18.2s |  |
| 13 | `Date-v7__fp9` | 11 | 11 | 2.8s |  |
| 14 | `Date-v8` | 6 | 6 | 3.5s |  |
| 15 | `Date-v8__fp9` | 11 | 11 | 2.8s |  |
| 16 | `Global-v5__fp10` | 1 | 4 | 2.6s |  |
| 17 | `Global-v5__fp9` | 2 | 5 | 2.6s |  |
| 18 | `Inheritance-v5` | 1 | 17 | 5.8s |  |
| 19 | `Inheritance-v6` | 1 | 11 | 8.3s |  |
| 20 | `Inheritance-v7` | 1 | 5 | 8.0s |  |
| 21 | `Inheritance-v8` | 1 | 5 | 3.1s |  |
| 22 | `Math-v5` | 5 | 5 | 15.6s |  |
| 23 | `Math-v6` | 5 | 5 | 1.8s |  |
| 24 | `Math-v7` | 5 | 5 | 15.9s |  |
| 25 | `Math-v8` | 5 | 5 | 2.9s |  |
| 26 | `Microphone-v6` | 31 | 31 | 4.7s |  |
| 27 | `Microphone-v7` | 31 | 31 | 4.3s |  |
| 28 | `Microphone-v8` | 31 | 31 | 2.8s |  |
| 29 | `MovieClip-v6__fp10` | 3 | 61 | 3.2s |  |
| 30 | `MovieClip-v6__fp14` | 3 | 61 | 3.1s |  |
| 31 | `MovieClip-v6__fp19` | 636 | 641 | 3.1s |  |
| 32 | `MovieClip-v6__fp9` | 2 | 62 | 3.2s |  |
| 33 | `MovieClip-v7__fp10` | 3 | 65 | 3.1s |  |
| 34 | `MovieClip-v7__fp14` | 3 | 65 | 3.1s |  |
| 35 | `MovieClip-v7__fp19` | 663 | 668 | 68.4s |  |
| 36 | `MovieClip-v7__fp9` | 2 | 66 | 2.8s |  |
| 37 | `MovieClip-v8__fp10` | 3 | 66 | 3.0s |  |
| 38 | `MovieClip-v8__fp14` | 3 | 66 | 2.8s |  |
| 39 | `MovieClip-v8__fp19` | 781 | 786 | 2.8s |  |
| 40 | `MovieClip-v8__fp9` | 10 | 69 | 3.1s |  |
| 41 | `MovieClipLoader-v7` | 118 | 118 | 23.5s |  |
| 42 | `MovieClipLoader-v8` | 118 | 118 | 2.8s |  |
| 43 | `NetConnection-v6__fp9` | 5 | 50 | 1.7s |  |
| 44 | `NetConnection-v7__fp9` | 5 | 46 | 1.7s |  |
| 45 | `NetConnection-v8__fp9` | 5 | 46 | 1.7s |  |
| 46 | `Object-v5__fp19` | 5 | 7 | 2.6s |  |
| 47 | `Object-v5__fp9` | 5 | 7 | 2.6s |  |
| 48 | `Object-v6__fp19` | 5 | 24 | 2.7s |  |
| 49 | `Object-v6__fp9` | 5 | 24 | 41.3s |  |
| 50 | `Object-v7__fp19` | 5 | 15 | 2.9s |  |
| 51 | `Object-v7__fp9` | 5 | 15 | 2.9s |  |
| 52 | `Object-v8__fp19` | 5 | 15 | 2.9s |  |
| 53 | `Object-v8__fp9` | 5 | 15 | 2.9s |  |
| 54 | `Stage-v6` | 14 | 14 | 4.8s |  |
| 55 | `Stage-v6__fp10` | 13 | 13 | 2.5s |  |
| 56 | `Stage-v6__fp9` | 12 | 12 | 2.5s |  |
| 57 | `Stage-v7` | 14 | 14 | 4.3s |  |
| 58 | `Stage-v7__fp10` | 13 | 13 | 2.5s |  |
| 59 | `Stage-v7__fp9` | 12 | 12 | 2.5s |  |
| 60 | `Stage-v8` | 14 | 14 | 17.8s |  |
| 61 | `Stage-v8__fp10` | 13 | 13 | 1.6s |  |
| 62 | `Stage-v8__fp9` | 12 | 12 | 1.6s |  |
| 63 | `TextField-v6` | 15 | 55 | 48.4s |  |
| 64 | `TextField-v6__fp13` | 15 | 55 | 2.5s |  |
| 65 | `TextField-v6__fp14` | 17 | 57 | 2.5s |  |
| 66 | `TextField-v6__fp16` | 17 | 57 | 2.5s |  |
| 67 | `TextField-v6__fp9` | 17 | 57 | 2.5s |  |
| 68 | `TextField-v7` | 15 | 45 | 26.0s |  |
| 69 | `TextField-v7__fp13` | 15 | 45 | 2.5s |  |
| 70 | `TextField-v7__fp14` | 17 | 47 | 2.5s |  |
| 71 | `TextField-v7__fp16` | 17 | 47 | 2.5s |  |
| 72 | `TextField-v7__fp9` | 17 | 47 | 2.5s |  |
| 73 | `TextField-v8` | 14 | 44 | 25.9s |  |
| 74 | `TextField-v8__fp13` | 14 | 44 | 2.5s |  |
| 75 | `TextField-v8__fp14` | 16 | 46 | 55.0s |  |
| 76 | `TextField-v8__fp16` | 16 | 46 | 3.3s |  |
| 77 | `TextField-v8__fp9` | 16 | 46 | 3.4s |  |
| 78 | `TextFormat-v7` | 38 | 38 | 8.6s |  |
| 79 | `TextFormat-v8` | 36 | 36 | 8.8s |  |
| 80 | `TextFormat-v8__fp9` | 36 | 36 | 2.9s |  |
| 81 | `Transform-v8__fp9` | 1 | 7 | 2.0s |  |
| 82 | `XML-v8` | 21 | 103 | 4.4s |  |
| 83 | `XMLNode-v5__fp10` | 21 | 41 | 2.7s |  |
| 84 | `XMLNode-v5__fp9` | 22 | 41 | 2.7s |  |
| 85 | `XMLNode-v6__fp10` | 21 | 41 | 2.7s |  |
| 86 | `XMLNode-v6__fp9` | 22 | 41 | 2.7s |  |
| 87 | `XMLNode-v7__fp10` | 21 | 41 | 1.9s |  |
| 88 | `XMLNode-v7__fp9` | 22 | 41 | 1.9s |  |
| 89 | `XMLNode-v8__fp9` | 3 | 22 | 2.7s |  |
| 90 | `flash-v8__fp9` | 4 | 5 | 2.2s |  |
| 91 | `ops-v5__fp9` | 12 | 19 | 1.5s |  |
| 92 | `ops-v6__fp9` | 12 | 21 | 1.5s |  |
| 93 | `ops-v7__fp9` | 12 | 21 | 1.5s |  |
| 94 | `setProperty-v5__fp9` | 6 | 49 | 2.5s |  |
| 95 | `setProperty-v6__fp9` | 6 | 49 | 2.5s |  |
| 96 | `setProperty-v7__fp9` | 6 | 49 | 2.5s |  |
| 97 | `setProperty-v8__fp9` | 6 | 49 | 2.5s |  |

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
