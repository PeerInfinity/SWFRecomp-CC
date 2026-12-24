# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-24 00:32 UTC

**Git SHA**: `12953aa24a`

**Run Duration**: 41m 51s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **208** (56.1%) |
| Ruffle-matched | 101 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **309** (83.3%) |
| Failing | 62 |
| Total expected lines | 124052 |
| Matching lines | 79825 (64.3%) |
| Mismatched lines | 44227 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 62 | 100.0% |

## Passing Tests

**208 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `Accessibility-v5` | 15 | 3.3s |  |
| 2 | `Accessibility-v6` | 19 | 3.4s |  |
| 3 | `Accessibility-v7` | 19 | 3.1s |  |
| 4 | `Accessibility-v8` | 19 | 2.6s |  |
| 5 | `AsBroadcaster-v5` | 11 | 3.2s |  |
| 6 | `AsBroadcaster-v6` | 121 | 6.7s |  |
| 7 | `AsBroadcaster-v7` | 121 | 6.3s |  |
| 8 | `AsBroadcaster-v8` | 121 | 2.8s |  |
| 9 | `BitmapData-v5` | 7 | 3.2s |  |
| 10 | `BitmapData-v6` | 7 | 20.9s |  |
| 11 | `BitmapData-v7` | 7 | 2.0s |  |
| 12 | `Boolean-v5` | 38 | 2.8s |  |
| 13 | `Boolean-v6` | 38 | 2.3s |  |
| 14 | `Boolean-v7` | 38 | 2.7s |  |
| 15 | `Boolean-v8` | 38 | 1.9s |  |
| 16 | `Camera-v5` | 7 | 2.3s |  |
| 17 | `Color-v5` | 140 | 4.9s |  |
| 18 | `Color-v6` | 171 | 5.8s |  |
| 19 | `Color-v7` | 161 | 32.0s |  |
| 20 | `Color-v8` | 161 | 3.0s |  |
| 21 | `ColorTransform-v5` | 7 | 3.4s |  |
| 22 | `ColorTransform-v6` | 7 | 1.7s |  |
| 23 | `ColorTransform-v7` | 7 | 3.0s |  |
| 24 | `ColorTransform-v8` | 55 | 4.7s |  |
| 25 | `ContextMenu-v5` | 7 | 3.4s |  |
| 26 | `ContextMenu-v6` | 7 | 1.6s |  |
| 27 | `ContextMenu-v7` | 131 | 6.5s |  |
| 28 | `ContextMenu-v8` | 131 | 3.0s |  |
| 29 | `Error-v5` | 28 | 4.1s |  |
| 30 | `Error-v6` | 31 | 4.0s |  |
| 31 | `Error-v7` | 31 | 3.7s |  |
| 32 | `Error-v8` | 31 | 2.9s |  |
| 33 | `ExternalInterface-v5` | 7 | 3.5s |  |
| 34 | `ExternalInterface-v6` | 55 | 4.6s |  |
| 35 | `ExternalInterface-v7` | 55 | 4.2s |  |
| 36 | `ExternalInterface-v8` | 118 | 7.0s |  |
| 37 | `Function-v5` | 158 | 34.7s |  |
| 38 | `Function-v5__fp13` | 158 | 2.7s |  |
| 39 | `Function-v6` | 271 | 12.9s |  |
| 40 | `Function-v7` | 272 | 11.7s |  |
| 41 | `Function-v8` | 272 | 4.1s |  |
| 42 | `Global-v5` | 172 | 8.2s |  |
| 43 | `Global-v6` | 210 | 9.8s |  |
| 44 | `Global-v7` | 182 | 8.5s |  |
| 45 | `Global-v8` | 169 | 7.9s |  |
| 46 | `HitTest-v6` | 88 | 6.1s |  |
| 47 | `HitTest-v7` | 88 | 21.1s |  |
| 48 | `HitTest-v8` | 88 | 4.8s |  |
| 49 | `Instance-v5` | 52 | 3.2s |  |
| 50 | `Instance-v6` | 52 | 2.0s |  |
| 51 | `Instance-v7` | 52 | 2.9s |  |
| 52 | `Instance-v8` | 52 | 2.2s |  |
| 53 | `Key-v5` | 51 | 3.1s |  |
| 54 | `Key-v6` | 55 | 3.3s |  |
| 55 | `Key-v7` | 55 | 3.1s |  |
| 56 | `Key-v8` | 55 | 26.8s |  |
| 57 | `LoadVars-v5` | 8 | 3.0s |  |
| 58 | `LoadVars-v6` | 152 | 6.3s |  |
| 59 | `LoadVars-v7` | 152 | 6.0s |  |
| 60 | `LoadVars-v8` | 152 | 3.3s |  |
| 61 | `LocalConnection-v5` | 7 | 2.9s |  |
| 62 | `LocalConnection-v6` | 58 | 3.9s |  |
| 63 | `LocalConnection-v7` | 58 | 3.7s |  |
| 64 | `LocalConnection-v8` | 58 | 2.5s |  |
| 65 | `Matrix-v5` | 7 | 21.7s |  |
| 66 | `Matrix-v6` | 168 | 7.9s |  |
| 67 | `Matrix-v7` | 168 | 7.9s |  |
| 68 | `Matrix-v8` | 168 | 2.5s |  |
| 69 | `Microphone-v5` | 6 | 2.7s |  |
| 70 | `Mouse-v5` | 13 | 2.9s |  |
| 71 | `Mouse-v6` | 21 | 3.0s |  |
| 72 | `Mouse-v7` | 21 | 2.7s |  |
| 73 | `Mouse-v8` | 21 | 2.4s |  |
| 74 | `MovieClip-v5` | 363 | 13.5s |  |
| 75 | `MovieClip-v6` | 936 | 50.2s |  |
| 76 | `MovieClip-v7` | 969 | 37.1s |  |
| 77 | `MovieClip-v8` | 1087 | 60.0s |  |
| 78 | `MovieClipLoader-v5` | 6 | 3.1s |  |
| 79 | `MovieClipLoader-v6` | 6 | 1.5s |  |
| 80 | `NetConnection-v5` | 7 | 2.3s |  |
| 81 | `NetConnection-v6` | 126 | 4.7s |  |
| 82 | `NetConnection-v7` | 126 | 4.7s |  |
| 83 | `NetConnection-v8` | 126 | 2.0s |  |
| 84 | `NetStream-v5` | 6 | 2.3s |  |
| 85 | `NetStream-v6` | 80 | 3.5s |  |
| 86 | `NetStream-v7` | 80 | 3.3s |  |
| 87 | `NetStream-v8` | 80 | 24.0s |  |
| 88 | `Number-v5` | 244 | 8.2s |  |
| 89 | `Number-v6` | 239 | 8.1s |  |
| 90 | `Number-v7` | 237 | 8.2s |  |
| 91 | `Number-v8` | 237 | 2.3s |  |
| 92 | `Object-v5` | 145 | 5.3s |  |
| 93 | `Object-v5__fp18` | 145 | 1.9s |  |
| 94 | `Object-v6` | 333 | 11.6s |  |
| 95 | `Object-v6__fp18` | 333 | 1.9s |  |
| 96 | `Object-v7` | 333 | 15.2s |  |
| 97 | `Object-v7__fp18` | 333 | 2.6s |  |
| 98 | `Object-v8` | 333 | 3.7s |  |
| 99 | `Object-v8__fp18` | 333 | 2.6s |  |
| 100 | `Point-v5` | 7 | 3.4s |  |
| 101 | `Point-v6` | 7 | 1.6s |  |
| 102 | `Point-v7` | 7 | 3.0s |  |
| 103 | `Point-v8` | 193 | 23.4s |  |
| 104 | `Random-v5` | 30 | 2.7s |  |
| 105 | `Random-v6` | 30 | 1.2s |  |
| 106 | `Random-v7` | 30 | 2.5s |  |
| 107 | `Random-v8` | 30 | 2.0s |  |
| 108 | `Rectangle-v5` | 7 | 2.4s |  |
| 109 | `Rectangle-v6` | 7 | 1.2s |  |
| 110 | `Rectangle-v7` | 7 | 2.1s |  |
| 111 | `Rectangle-v8` | 166 | 6.6s |  |
| 112 | `Selection-v5` | 21 | 2.4s |  |
| 113 | `Selection-v6` | 125 | 4.9s |  |
| 114 | `Selection-v7` | 125 | 4.6s |  |
| 115 | `Selection-v8` | 125 | 27.1s |  |
| 116 | `Sound-v5` | 100 | 5.6s |  |
| 117 | `Sound-v6` | 121 | 6.5s |  |
| 118 | `Sound-v7` | 121 | 5.4s |  |
| 119 | `Sound-v8` | 121 | 2.7s |  |
| 120 | `Stage-v5` | 38 | 3.4s |  |
| 121 | `String-v6` | 377 | 17.8s |  |
| 122 | `String-v7` | 377 | 17.2s |  |
| 123 | `String-v8` | 377 | 2.7s |  |
| 124 | `System-v5` | 67 | 4.0s |  |
| 125 | `System-v6` | 100 | 4.7s |  |
| 126 | `System-v7` | 101 | 4.7s |  |
| 127 | `System-v8` | 101 | 2.4s |  |
| 128 | `TextField-v5` | 12 | 2.9s |  |
| 129 | `TextFieldHTML-v5` | 6 | 2.9s |  |
| 130 | `TextFieldHTML-v6` | 37 | 3.6s |  |
| 131 | `TextFieldHTML-v7` | 37 | 3.2s |  |
| 132 | `TextFieldHTML-v8` | 37 | 2.4s |  |
| 133 | `TextFormat-v5` | 128 | 6.0s |  |
| 134 | `TextFormat-v6` | 128 | 1.5s |  |
| 135 | `TextSnapshot-v5` | 7 | 26.5s |  |
| 136 | `TextSnapshot-v6` | 173 | 9.2s |  |
| 137 | `TextSnapshot-v7` | 173 | 8.9s |  |
| 138 | `TextSnapshot-v8` | 173 | 2.9s |  |
| 139 | `Transform-v5` | 7 | 3.3s |  |
| 140 | `Transform-v6` | 7 | 2.8s |  |
| 141 | `Transform-v7` | 7 | 2.9s |  |
| 142 | `Try-v5` | 20 | 4.3s |  |
| 143 | `Try-v6` | 20 | 1.6s |  |
| 144 | `Try-v7` | 20 | 4.0s |  |
| 145 | `Try-v8` | 20 | 21.2s |  |
| 146 | `Video-v5` | 7 | 2.2s |  |
| 147 | `Video-v6` | 85 | 3.4s |  |
| 148 | `Video-v7` | 85 | 3.1s |  |
| 149 | `Video-v8` | 85 | 1.9s |  |
| 150 | `XML-v6` | 486 | 13.1s |  |
| 151 | `XML-v7` | 486 | 12.4s |  |
| 152 | `XMLNode-v5` | 207 | 10.2s |  |
| 153 | `XMLNode-v6` | 207 | 10.2s |  |
| 154 | `XMLNode-v7` | 207 | 8.9s |  |
| 155 | `XMLNode-v8` | 207 | 3.1s |  |
| 156 | `XMLSocket-v5` | 35 | 16.7s |  |
| 157 | `XMLSocket-v6` | 35 | 2.9s |  |
| 158 | `XMLSocket-v7` | 35 | 2.3s |  |
| 159 | `XMLSocket-v8` | 35 | 1.9s |  |
| 160 | `argstest-v5` | 4 | 2.2s |  |
| 161 | `array-v5` | 560 | 43.0s |  |
| 162 | `array-v6` | 644 | 28.7s |  |
| 163 | `array-v7` | 654 | 30.1s |  |
| 164 | `array-v8` | 654 | 3.3s |  |
| 165 | `case-v5` | 39 | 2.8s |  |
| 166 | `case-v6` | 73 | 3.4s |  |
| 167 | `case-v7` | 67 | 3.2s |  |
| 168 | `case-v8` | 67 | 2.0s |  |
| 169 | `delete-v5` | 61 | 2.9s |  |
| 170 | `delete-v6` | 61 | 2.5s |  |
| 171 | `delete-v7` | 61 | 2.7s |  |
| 172 | `delete-v8` | 61 | 2.0s |  |
| 173 | `enumerate-v5` | 6 | 21.6s |  |
| 174 | `enumerate-v6` | 49 | 3.2s |  |
| 175 | `enumerate-v7` | 49 | 2.9s |  |
| 176 | `enumerate-v8` | 49 | 1.9s |  |
| 177 | `flash-v5` | 10 | 2.4s |  |
| 178 | `flash-v6` | 10 | 2.3s |  |
| 179 | `flash-v7` | 10 | 2.0s |  |
| 180 | `flash-v8` | 41 | 2.9s |  |
| 181 | `getvariable-v5` | 58 | 3.2s |  |
| 182 | `getvariable-v6` | 64 | 3.2s |  |
| 183 | `getvariable-v7` | 64 | 4.1s |  |
| 184 | `getvariable-v8` | 64 | 2.5s |  |
| 185 | `ops-v5` | 260 | 10.2s |  |
| 186 | `ops-v6` | 260 | 9.8s |  |
| 187 | `ops-v7` | 262 | 10.2s |  |
| 188 | `ops-v8` | 262 | 2.5s |  |
| 189 | `setProperty-v5` | 52 | 28.1s |  |
| 190 | `setProperty-v6` | 52 | 4.5s |  |
| 191 | `setProperty-v7` | 52 | 4.1s |  |
| 192 | `setProperty-v8` | 52 | 3.1s |  |
| 193 | `swap-v5` | 7 | 3.3s |  |
| 194 | `swap-v6` | 7 | 1.6s |  |
| 195 | `swap-v7` | 7 | 3.0s |  |
| 196 | `swap-v8` | 7 | 2.8s |  |
| 197 | `targetPath-v5` | 12 | 30.9s |  |
| 198 | `targetPath-v6` | 23 | 3.9s |  |
| 199 | `targetPath-v7` | 23 | 3.6s |  |
| 200 | `targetPath-v8` | 23 | 3.1s |  |
| 201 | `toString_valueOf-v5` | 137 | 7.6s |  |
| 202 | `toString_valueOf-v6` | 155 | 8.0s |  |
| 203 | `toString_valueOf-v7` | 155 | 7.6s |  |
| 204 | `toString_valueOf-v8` | 155 | 3.2s |  |
| 205 | `with-v5` | 49 | 5.7s |  |
| 206 | `with-v6` | 107 | 7.1s |  |
| 207 | `with-v7` | 107 | 6.7s |  |
| 208 | `with-v8` | 107 | 3.5s |  |

## Ruffle-Matched Tests

**101 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `ASnative-v5` | 34 | 35 | 32.1s |  |
| 2 | `ASnative-v6` | 39 | 40 | 7.3s |  |
| 3 | `ASnative-v7` | 39 | 40 | 6.9s |  |
| 4 | `ASnative-v8` | 39 | 40 | 2.9s |  |
| 5 | `BitmapData-v8` | 8 | 8 | 42.4s |  |
| 6 | `Camera-v6` | 57 | 57 | 3.9s |  |
| 7 | `Camera-v7` | 57 | 57 | 3.6s |  |
| 8 | `Camera-v8` | 57 | 57 | 1.9s |  |
| 9 | `Date-v5` | 6 | 7 | 15.8s |  |
| 10 | `Date-v5__fp9` | 11 | 12 | 2.6s |  |
| 11 | `Date-v6` | 6 | 6 | 17.9s |  |
| 12 | `Date-v6__fp9` | 11 | 11 | 48.1s |  |
| 13 | `Date-v7` | 6 | 6 | 19.4s |  |
| 14 | `Date-v7__fp9` | 11 | 11 | 2.8s |  |
| 15 | `Date-v8` | 6 | 6 | 3.6s |  |
| 16 | `Date-v8__fp9` | 11 | 11 | 2.8s |  |
| 17 | `Global-v5__fp10` | 1 | 4 | 2.2s |  |
| 18 | `Global-v5__fp9` | 2 | 5 | 2.2s |  |
| 19 | `Inheritance-v5` | 1 | 17 | 5.0s |  |
| 20 | `Inheritance-v6` | 1 | 11 | 6.6s |  |
| 21 | `Inheritance-v7` | 1 | 5 | 6.7s |  |
| 22 | `Inheritance-v8` | 1 | 5 | 2.5s |  |
| 23 | `Math-v5` | 5 | 5 | 15.0s |  |
| 24 | `Math-v6` | 5 | 5 | 1.6s |  |
| 25 | `Math-v7` | 5 | 5 | 15.3s |  |
| 26 | `Math-v8` | 5 | 5 | 3.0s |  |
| 27 | `Microphone-v6` | 31 | 31 | 4.2s |  |
| 28 | `Microphone-v7` | 31 | 31 | 4.0s |  |
| 29 | `Microphone-v8` | 31 | 31 | 2.4s |  |
| 30 | `MovieClip-v6__fp10` | 3 | 61 | 2.0s |  |
| 31 | `MovieClip-v6__fp14` | 3 | 61 | 2.0s |  |
| 32 | `MovieClip-v6__fp19` | 636 | 641 | 2.0s |  |
| 33 | `MovieClip-v6__fp9` | 2 | 62 | 2.0s |  |
| 34 | `MovieClip-v7__fp10` | 3 | 65 | 2.0s |  |
| 35 | `MovieClip-v7__fp14` | 3 | 65 | 2.0s |  |
| 36 | `MovieClip-v7__fp19` | 663 | 668 | 71.1s |  |
| 37 | `MovieClip-v7__fp9` | 2 | 66 | 2.7s |  |
| 38 | `MovieClip-v8__fp10` | 3 | 66 | 2.9s |  |
| 39 | `MovieClip-v8__fp14` | 3 | 66 | 2.8s |  |
| 40 | `MovieClip-v8__fp19` | 781 | 786 | 2.8s |  |
| 41 | `MovieClip-v8__fp9` | 10 | 69 | 2.8s |  |
| 42 | `MovieClipLoader-v7` | 118 | 118 | 4.0s |  |
| 43 | `MovieClipLoader-v8` | 118 | 118 | 2.8s |  |
| 44 | `NetConnection-v6__fp9` | 5 | 50 | 1.6s |  |
| 45 | `NetConnection-v7__fp9` | 5 | 46 | 1.7s |  |
| 46 | `NetConnection-v8__fp9` | 5 | 46 | 1.6s |  |
| 47 | `Object-v5__fp19` | 5 | 7 | 1.8s |  |
| 48 | `Object-v5__fp9` | 5 | 7 | 1.8s |  |
| 49 | `Object-v6__fp19` | 5 | 24 | 2.0s |  |
| 50 | `Object-v6__fp9` | 5 | 24 | 38.8s |  |
| 51 | `Object-v7__fp19` | 5 | 15 | 2.6s |  |
| 52 | `Object-v7__fp9` | 5 | 15 | 2.6s |  |
| 53 | `Object-v8__fp19` | 5 | 15 | 2.6s |  |
| 54 | `Object-v8__fp9` | 5 | 15 | 2.6s |  |
| 55 | `Stage-v6` | 14 | 14 | 3.7s |  |
| 56 | `Stage-v6__fp10` | 13 | 13 | 1.9s |  |
| 57 | `Stage-v6__fp9` | 12 | 12 | 1.9s |  |
| 58 | `Stage-v7` | 14 | 14 | 3.5s |  |
| 59 | `Stage-v7__fp10` | 13 | 13 | 2.0s |  |
| 60 | `Stage-v7__fp9` | 12 | 12 | 2.0s |  |
| 61 | `Stage-v8` | 14 | 14 | 26.1s |  |
| 62 | `Stage-v8__fp10` | 13 | 13 | 2.0s |  |
| 63 | `Stage-v8__fp9` | 12 | 12 | 2.0s |  |
| 64 | `String-v5` | 8 | 21 | 16.7s |  |
| 65 | `TextField-v6` | 15 | 55 | 36.3s |  |
| 66 | `TextField-v6__fp13` | 15 | 55 | 2.0s |  |
| 67 | `TextField-v6__fp14` | 17 | 57 | 2.1s |  |
| 68 | `TextField-v6__fp16` | 17 | 57 | 2.1s |  |
| 69 | `TextField-v6__fp9` | 17 | 57 | 2.0s |  |
| 70 | `TextField-v7` | 15 | 45 | 21.1s |  |
| 71 | `TextField-v7__fp13` | 15 | 45 | 2.1s |  |
| 72 | `TextField-v7__fp14` | 17 | 47 | 2.1s |  |
| 73 | `TextField-v7__fp16` | 17 | 47 | 2.1s |  |
| 74 | `TextField-v7__fp9` | 17 | 47 | 2.1s |  |
| 75 | `TextField-v8` | 14 | 44 | 19.9s |  |
| 76 | `TextField-v8__fp13` | 14 | 44 | 2.0s |  |
| 77 | `TextField-v8__fp14` | 16 | 46 | 46.7s |  |
| 78 | `TextField-v8__fp16` | 16 | 46 | 2.4s |  |
| 79 | `TextField-v8__fp9` | 16 | 46 | 2.4s |  |
| 80 | `TextFormat-v7` | 38 | 38 | 7.6s |  |
| 81 | `TextFormat-v8` | 36 | 36 | 7.5s |  |
| 82 | `TextFormat-v8__fp9` | 36 | 36 | 2.1s |  |
| 83 | `Transform-v8` | 7 | 7 | 6.4s |  |
| 84 | `Transform-v8__fp9` | 7 | 7 | 2.5s |  |
| 85 | `XML-v5` | 9 | 66 | 11.6s |  |
| 86 | `XML-v8` | 21 | 103 | 4.1s |  |
| 87 | `XMLNode-v5__fp10` | 21 | 41 | 2.5s |  |
| 88 | `XMLNode-v5__fp9` | 22 | 41 | 2.5s |  |
| 89 | `XMLNode-v6__fp10` | 21 | 41 | 2.5s |  |
| 90 | `XMLNode-v6__fp9` | 22 | 41 | 2.5s |  |
| 91 | `XMLNode-v7__fp10` | 21 | 41 | 1.7s |  |
| 92 | `XMLNode-v7__fp9` | 22 | 41 | 1.7s |  |
| 93 | `XMLNode-v8__fp9` | 3 | 22 | 2.5s |  |
| 94 | `flash-v8__fp9` | 4 | 5 | 1.6s |  |
| 95 | `ops-v5__fp9` | 12 | 19 | 2.1s |  |
| 96 | `ops-v6__fp9` | 12 | 21 | 2.1s |  |
| 97 | `ops-v7__fp9` | 12 | 21 | 2.0s |  |
| 98 | `setProperty-v5__fp9` | 6 | 49 | 2.4s |  |
| 99 | `setProperty-v6__fp9` | 6 | 49 | 2.4s |  |
| 100 | `setProperty-v7__fp9` | 6 | 49 | 2.4s |  |
| 101 | `setProperty-v8__fp9` | 6 | 49 | 2.4s |  |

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
| 30 | `Function-v7__fp14` | 96.7% | 263 | 272 | 9 |  |
| 31 | `Function-v7__fp9` | 96.7% | 263 | 272 | 9 |  |
| 32 | `Function-v8__fp14` | 96.7% | 263 | 272 | 9 |  |
| 33 | `Function-v8__fp9` | 96.7% | 263 | 272 | 9 |  |
| 34 | `Function-v6__fp14` | 96.7% | 262 | 271 | 9 |  |
| 35 | `Function-v6__fp9` | 96.7% | 262 | 271 | 9 |  |
| 36 | `XML-v5__fp9` | 96.7% | 434 | 449 | 15 |  |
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
| 30 | `Function-v7__fp14` | 96.7% | 263/272 | 272 | 272 |  |
| 31 | `Function-v7__fp9` | 96.7% | 263/272 | 272 | 272 |  |
| 32 | `Function-v8__fp14` | 96.7% | 263/272 | 272 | 272 |  |
| 33 | `Function-v8__fp9` | 96.7% | 263/272 | 272 | 272 |  |
| 34 | `Function-v6__fp14` | 96.7% | 262/271 | 271 | 271 |  |
| 35 | `Function-v6__fp9` | 96.7% | 262/271 | 271 | 271 |  |
| 36 | `XML-v5__fp9` | 96.7% | 434/449 | 449 | 449 |  |
| 37 | `getvariable-v6__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 38 | `getvariable-v7__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 39 | `getvariable-v8__fp9` | 95.3% | 61/64 | 64 | 64 |  |
| 40 | `Function-v5__fp14` | 94.9% | 150/158 | 158 | 158 |  |
| 41 | `Function-v5__fp9` | 94.9% | 150/158 | 158 | 158 |  |
| 42 | `getvariable-v5__fp9` | 94.8% | 55/58 | 58 | 58 |  |
| 43 | `XML-v8__fp9` | 94.2% | 458/486 | 486 | 465 |  |
| 44 | `argstest-v7__fp13` | 3.1% | 101/3307 | 3307 | 2060 |  |
| 45 | `argstest-v7__fp18` | 3.1% | 101/3307 | 3307 | 2060 |  |
| 46 | `argstest-v6__fp9` | 3.0% | 100/3307 | 3307 | 2114 |  |
| 47 | `argstest-v7__fp10` | 2.9% | 95/3307 | 3307 | 2058 |  |
| 48 | `argstest-v6__fp11` | 2.8% | 94/3307 | 3307 | 2231 |  |
| 49 | `argstest-v6__fp14` | 2.8% | 94/3307 | 3307 | 2231 |  |
| 50 | `argstest-v6__fp10` | 2.7% | 89/3307 | 3307 | 2184 |  |
| 51 | `argstest-v8__fp11` | 2.6% | 95/3661 | 3661 | 2479 |  |
| 52 | `argstest-v8__fp14` | 2.6% | 95/3661 | 3661 | 2479 |  |
| 53 | `argstest-v7__fp11` | 2.5% | 83/3307 | 3307 | 2102 |  |
| 54 | `argstest-v7__fp14` | 2.5% | 83/3307 | 3307 | 2102 |  |
| 55 | `argstest-v6__fp13` | 2.3% | 77/3307 | 3307 | 2191 |  |
| 56 | `argstest-v6__fp18` | 2.3% | 77/3307 | 3307 | 2191 |  |
| 57 | `argstest-v6` | 2.3% | 75/3307 | 3307 | 2192 |  |
| 58 | `argstest-v8` | 2.3% | 83/3661 | 3661 | 2434 |  |
| 59 | `argstest-v7` | 2.1% | 71/3307 | 3307 | 2061 |  |
| 60 | `argstest-v7__fp9` | 1.5% | 51/3307 | 3307 | 1996 |  |
| 61 | `argstest-v8__fp13` | 1.2% | 45/3661 | 3661 | 2433 |  |
| 62 | `argstest-v8__fp18` | 1.2% | 45/3661 | 3661 | 2433 |  |
