# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-20 09:47 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 25m 2s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 371 |
| Passing | **198** (53.4%) |
| Ruffle-matched | 111 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **309** (83.3%) |
| Failing | 62 |
| Total expected lines | 124052 |
| Matching lines | 79619 (64.2%) |
| Mismatched lines | 44433 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 62 | 100.0% |

## Passing Tests

**198 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `Accessibility-v5` | 15 | 2.0s |  |
| 2 | `Accessibility-v6` | 19 | 2.1s |  |
| 3 | `Accessibility-v7` | 19 | 1.8s |  |
| 4 | `Accessibility-v8` | 19 | 1.4s |  |
| 5 | `AsBroadcaster-v5` | 11 | 1.9s |  |
| 6 | `AsBroadcaster-v6` | 121 | 4.8s |  |
| 7 | `AsBroadcaster-v7` | 121 | 4.6s |  |
| 8 | `AsBroadcaster-v8` | 121 | 1.6s |  |
| 9 | `BitmapData-v5` | 7 | 1.9s |  |
| 10 | `BitmapData-v6` | 7 | 2.3s |  |
| 11 | `BitmapData-v7` | 7 | 2.0s |  |
| 12 | `Boolean-v5` | 38 | 2.9s |  |
| 13 | `Boolean-v6` | 38 | 2.5s |  |
| 14 | `Boolean-v7` | 38 | 3.1s |  |
| 15 | `Boolean-v8` | 38 | 1.8s |  |
| 16 | `Camera-v5` | 7 | 2.4s |  |
| 17 | `Color-v5` | 140 | 6.5s |  |
| 18 | `Color-v6` | 171 | 7.4s |  |
| 19 | `Color-v7` | 161 | 5.9s |  |
| 20 | `Color-v8` | 161 | 1.6s |  |
| 21 | `ColorTransform-v5` | 7 | 1.9s |  |
| 22 | `ColorTransform-v6` | 7 | 0.6s |  |
| 23 | `ColorTransform-v7` | 7 | 1.6s |  |
| 24 | `ColorTransform-v8` | 55 | 3.0s |  |
| 25 | `ContextMenu-v5` | 7 | 1.9s |  |
| 26 | `ContextMenu-v6` | 7 | 0.6s |  |
| 27 | `ContextMenu-v7` | 131 | 4.6s |  |
| 28 | `ContextMenu-v8` | 131 | 1.5s |  |
| 29 | `Error-v5` | 28 | 2.7s |  |
| 30 | `Error-v6` | 31 | 2.7s |  |
| 31 | `Error-v7` | 31 | 2.4s |  |
| 32 | `Error-v8` | 31 | 1.7s |  |
| 33 | `ExternalInterface-v5` | 7 | 2.2s |  |
| 34 | `ExternalInterface-v6` | 55 | 3.1s |  |
| 35 | `ExternalInterface-v7` | 55 | 2.8s |  |
| 36 | `ExternalInterface-v8` | 118 | 5.2s |  |
| 37 | `Function-v6` | 271 | 10.3s |  |
| 38 | `Function-v7` | 272 | 10.5s |  |
| 39 | `Function-v8` | 272 | 2.2s |  |
| 40 | `Global-v5` | 172 | 5.0s |  |
| 41 | `Global-v6` | 210 | 6.2s |  |
| 42 | `Global-v7` | 182 | 5.5s |  |
| 43 | `Global-v8` | 169 | 5.0s |  |
| 44 | `HitTest-v6` | 88 | 3.6s |  |
| 45 | `HitTest-v7` | 88 | 3.8s |  |
| 46 | `HitTest-v8` | 88 | 3.4s |  |
| 47 | `Instance-v5` | 52 | 2.2s |  |
| 48 | `Instance-v6` | 52 | 1.2s |  |
| 49 | `Instance-v7` | 52 | 2.0s |  |
| 50 | `Instance-v8` | 52 | 1.1s |  |
| 51 | `Key-v5` | 51 | 2.2s |  |
| 52 | `Key-v6` | 55 | 2.2s |  |
| 53 | `Key-v7` | 55 | 2.0s |  |
| 54 | `Key-v8` | 55 | 3.2s |  |
| 55 | `LoadVars-v5` | 8 | 2.6s |  |
| 56 | `LoadVars-v6` | 152 | 6.0s |  |
| 57 | `LoadVars-v7` | 152 | 5.7s |  |
| 58 | `LoadVars-v8` | 152 | 2.5s |  |
| 59 | `LocalConnection-v5` | 7 | 2.1s |  |
| 60 | `LocalConnection-v6` | 58 | 3.4s |  |
| 61 | `LocalConnection-v7` | 58 | 3.0s |  |
| 62 | `LocalConnection-v8` | 58 | 1.7s |  |
| 63 | `Matrix-v5` | 7 | 2.3s |  |
| 64 | `Matrix-v6` | 168 | 7.7s |  |
| 65 | `Matrix-v7` | 168 | 7.9s |  |
| 66 | `Matrix-v8` | 168 | 1.9s |  |
| 67 | `Microphone-v5` | 6 | 2.3s |  |
| 68 | `Mouse-v5` | 13 | 2.4s |  |
| 69 | `Mouse-v6` | 21 | 2.5s |  |
| 70 | `Mouse-v7` | 21 | 2.1s |  |
| 71 | `Mouse-v8` | 21 | 1.7s |  |
| 72 | `MovieClip-v5` | 363 | 13.9s |  |
| 73 | `MovieClip-v6` | 936 | 39.5s |  |
| 74 | `MovieClip-v7` | 969 | 41.8s |  |
| 75 | `MovieClip-v8` | 1087 | 71.5s |  |
| 76 | `MovieClipLoader-v5` | 6 | 2.4s |  |
| 77 | `MovieClipLoader-v6` | 6 | 0.7s |  |
| 78 | `NetConnection-v5` | 7 | 2.4s |  |
| 79 | `NetStream-v5` | 6 | 2.4s |  |
| 80 | `NetStream-v6` | 80 | 4.2s |  |
| 81 | `NetStream-v7` | 80 | 4.0s |  |
| 82 | `NetStream-v8` | 80 | 3.6s |  |
| 83 | `Number-v5` | 244 | 9.3s |  |
| 84 | `Number-v6` | 239 | 9.0s |  |
| 85 | `Number-v7` | 237 | 9.0s |  |
| 86 | `Number-v8` | 237 | 1.7s |  |
| 87 | `Object-v5` | 145 | 5.8s |  |
| 88 | `Object-v5__fp18` | 145 | 1.1s |  |
| 89 | `Object-v6` | 333 | 13.3s |  |
| 90 | `Object-v6__fp18` | 333 | 1.2s |  |
| 91 | `Object-v7` | 333 | 9.2s |  |
| 92 | `Object-v7__fp18` | 333 | 0.9s |  |
| 93 | `Object-v8` | 333 | 1.6s |  |
| 94 | `Object-v8__fp18` | 333 | 0.9s |  |
| 95 | `Point-v5` | 7 | 1.4s |  |
| 96 | `Point-v6` | 7 | 0.5s |  |
| 97 | `Point-v7` | 7 | 1.2s |  |
| 98 | `Point-v8` | 193 | 8.0s |  |
| 99 | `Random-v5` | 30 | 2.3s |  |
| 100 | `Random-v6` | 30 | 0.6s |  |
| 101 | `Random-v7` | 30 | 2.1s |  |
| 102 | `Random-v8` | 30 | 1.4s |  |
| 103 | `Rectangle-v5` | 7 | 1.9s |  |
| 104 | `Rectangle-v6` | 7 | 0.6s |  |
| 105 | `Rectangle-v7` | 7 | 1.6s |  |
| 106 | `Rectangle-v8` | 166 | 6.8s |  |
| 107 | `Selection-v5` | 21 | 2.2s |  |
| 108 | `Selection-v6` | 125 | 5.2s |  |
| 109 | `Selection-v7` | 125 | 4.8s |  |
| 110 | `Selection-v8` | 125 | 6.3s |  |
| 111 | `Sound-v5` | 100 | 6.1s |  |
| 112 | `Sound-v6` | 121 | 6.2s |  |
| 113 | `Sound-v7` | 121 | 5.8s |  |
| 114 | `Sound-v8` | 121 | 2.3s |  |
| 115 | `Stage-v5` | 38 | 3.1s |  |
| 116 | `String-v6` | 377 | 14.6s |  |
| 117 | `String-v7` | 377 | 14.4s |  |
| 118 | `String-v8` | 377 | 1.5s |  |
| 119 | `System-v5` | 67 | 2.6s |  |
| 120 | `System-v6` | 100 | 3.2s |  |
| 121 | `System-v7` | 101 | 3.3s |  |
| 122 | `System-v8` | 101 | 1.2s |  |
| 123 | `TextField-v5` | 12 | 1.7s |  |
| 124 | `TextFieldHTML-v5` | 6 | 1.9s |  |
| 125 | `TextFieldHTML-v6` | 37 | 2.7s |  |
| 126 | `TextFieldHTML-v7` | 37 | 2.6s |  |
| 127 | `TextFieldHTML-v8` | 37 | 1.5s |  |
| 128 | `TextFormat-v5` | 128 | 5.2s |  |
| 129 | `TextFormat-v6` | 128 | 0.7s |  |
| 130 | `TextSnapshot-v5` | 7 | 2.4s |  |
| 131 | `TextSnapshot-v6` | 173 | 9.0s |  |
| 132 | `TextSnapshot-v7` | 173 | 8.6s |  |
| 133 | `TextSnapshot-v8` | 173 | 2.0s |  |
| 134 | `Transform-v5` | 7 | 2.4s |  |
| 135 | `Transform-v6` | 7 | 1.8s |  |
| 136 | `Transform-v7` | 7 | 2.0s |  |
| 137 | `Try-v5` | 20 | 3.5s |  |
| 138 | `Try-v6` | 20 | 0.8s |  |
| 139 | `Try-v7` | 20 | 3.1s |  |
| 140 | `Try-v8` | 20 | 2.0s |  |
| 141 | `Video-v5` | 7 | 1.4s |  |
| 142 | `Video-v6` | 85 | 2.4s |  |
| 143 | `Video-v7` | 85 | 2.2s |  |
| 144 | `Video-v8` | 85 | 1.1s |  |
| 145 | `XML-v6` | 486 | 11.3s |  |
| 146 | `XML-v7` | 486 | 11.1s |  |
| 147 | `XMLNode-v5` | 207 | 6.4s |  |
| 148 | `XMLNode-v6` | 207 | 6.4s |  |
| 149 | `XMLNode-v7` | 207 | 5.7s |  |
| 150 | `XMLNode-v8` | 207 | 1.3s |  |
| 151 | `XMLSocket-v5` | 35 | 2.6s |  |
| 152 | `XMLSocket-v6` | 35 | 2.6s |  |
| 153 | `XMLSocket-v7` | 35 | 2.3s |  |
| 154 | `XMLSocket-v8` | 35 | 1.6s |  |
| 155 | `argstest-v5` | 4 | 2.1s |  |
| 156 | `case-v5` | 39 | 2.0s |  |
| 157 | `case-v6` | 73 | 2.6s |  |
| 158 | `case-v7` | 67 | 2.5s |  |
| 159 | `case-v8` | 67 | 1.1s |  |
| 160 | `delete-v5` | 61 | 2.3s |  |
| 161 | `delete-v6` | 61 | 1.9s |  |
| 162 | `delete-v7` | 61 | 2.0s |  |
| 163 | `delete-v8` | 61 | 1.2s |  |
| 164 | `enumerate-v5` | 6 | 2.2s |  |
| 165 | `enumerate-v6` | 49 | 3.7s |  |
| 166 | `enumerate-v7` | 49 | 2.9s |  |
| 167 | `enumerate-v8` | 49 | 1.6s |  |
| 168 | `flash-v5` | 10 | 2.1s |  |
| 169 | `flash-v6` | 10 | 2.0s |  |
| 170 | `flash-v7` | 10 | 2.2s |  |
| 171 | `flash-v8` | 41 | 3.0s |  |
| 172 | `getvariable-v5` | 58 | 3.4s |  |
| 173 | `getvariable-v6` | 64 | 1.2s |  |
| 174 | `getvariable-v7` | 64 | 0.4s |  |
| 175 | `getvariable-v8` | 64 | 0.4s |  |
| 176 | `ops-v5` | 260 | 0.4s |  |
| 177 | `ops-v6` | 260 | 0.4s |  |
| 178 | `ops-v7` | 262 | 0.4s |  |
| 179 | `ops-v8` | 262 | 0.4s |  |
| 180 | `setProperty-v5` | 52 | 2.3s |  |
| 181 | `setProperty-v6` | 52 | 2.3s |  |
| 182 | `setProperty-v7` | 52 | 2.1s |  |
| 183 | `setProperty-v8` | 52 | 1.3s |  |
| 184 | `swap-v5` | 7 | 1.5s |  |
| 185 | `swap-v6` | 7 | 0.5s |  |
| 186 | `swap-v7` | 7 | 1.2s |  |
| 187 | `swap-v8` | 7 | 1.1s |  |
| 188 | `targetPath-v5` | 12 | 1.6s |  |
| 189 | `targetPath-v6` | 23 | 1.8s |  |
| 190 | `targetPath-v7` | 23 | 1.5s |  |
| 191 | `targetPath-v8` | 23 | 1.1s |  |
| 192 | `toString_valueOf-v6` | 155 | 4.1s |  |
| 193 | `toString_valueOf-v7` | 155 | 3.9s |  |
| 194 | `toString_valueOf-v8` | 155 | 1.2s |  |
| 195 | `with-v5` | 49 | 2.6s |  |
| 196 | `with-v6` | 107 | 3.4s |  |
| 197 | `with-v7` | 107 | 3.2s |  |
| 198 | `with-v8` | 107 | 1.4s |  |

## Ruffle-Matched Tests

**111 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `ASnative-v5` | 34 | 35 | 5.1s |  |
| 2 | `ASnative-v6` | 39 | 40 | 5.2s |  |
| 3 | `ASnative-v7` | 39 | 40 | 5.1s |  |
| 4 | `ASnative-v8` | 39 | 40 | 1.5s |  |
| 5 | `BitmapData-v8` | 8 | 8 | 27.1s |  |
| 6 | `Camera-v6` | 57 | 57 | 4.9s |  |
| 7 | `Camera-v7` | 57 | 57 | 4.4s |  |
| 8 | `Camera-v8` | 57 | 57 | 1.9s |  |
| 9 | `Date-v5` | 6 | 7 | 12.6s |  |
| 10 | `Date-v5__fp9` | 11 | 12 | 1.1s |  |
| 11 | `Date-v6` | 6 | 6 | 14.2s |  |
| 12 | `Date-v6__fp9` | 11 | 11 | 15.7s |  |
| 13 | `Date-v7` | 6 | 6 | 16.1s |  |
| 14 | `Date-v7__fp9` | 11 | 11 | 1.4s |  |
| 15 | `Date-v8` | 6 | 6 | 2.2s |  |
| 16 | `Date-v8__fp9` | 11 | 11 | 1.4s |  |
| 17 | `Function-v5` | 4 | 25 | 6.4s |  |
| 18 | `Function-v5__fp13` | 4 | 25 | 1.4s |  |
| 19 | `Global-v5__fp10` | 1 | 4 | 0.8s |  |
| 20 | `Global-v5__fp9` | 2 | 5 | 0.8s |  |
| 21 | `Inheritance-v5` | 1 | 17 | 3.5s |  |
| 22 | `Inheritance-v6` | 9 | 11 | 5.1s |  |
| 23 | `Inheritance-v7` | 5 | 5 | 5.1s |  |
| 24 | `Inheritance-v8` | 5 | 5 | 1.6s |  |
| 25 | `Math-v5` | 5 | 5 | 15.4s |  |
| 26 | `Math-v6` | 5 | 5 | 0.9s |  |
| 27 | `Math-v7` | 5 | 5 | 15.6s |  |
| 28 | `Math-v8` | 5 | 5 | 1.9s |  |
| 29 | `Microphone-v6` | 31 | 31 | 4.0s |  |
| 30 | `Microphone-v7` | 31 | 31 | 3.4s |  |
| 31 | `Microphone-v8` | 31 | 31 | 1.7s |  |
| 32 | `MovieClip-v6__fp10` | 3 | 61 | 1.2s |  |
| 33 | `MovieClip-v6__fp14` | 3 | 61 | 1.2s |  |
| 34 | `MovieClip-v6__fp19` | 636 | 641 | 1.2s |  |
| 35 | `MovieClip-v6__fp9` | 2 | 62 | 1.2s |  |
| 36 | `MovieClip-v7__fp10` | 3 | 65 | 1.2s |  |
| 37 | `MovieClip-v7__fp14` | 3 | 65 | 1.2s |  |
| 38 | `MovieClip-v7__fp19` | 663 | 668 | 55.5s |  |
| 39 | `MovieClip-v7__fp9` | 2 | 66 | 1.9s |  |
| 40 | `MovieClip-v8__fp10` | 3 | 69 | 2.0s |  |
| 41 | `MovieClip-v8__fp14` | 3 | 69 | 2.1s |  |
| 42 | `MovieClip-v8__fp19` | 781 | 786 | 2.1s |  |
| 43 | `MovieClip-v8__fp9` | 10 | 72 | 2.1s |  |
| 44 | `MovieClipLoader-v7` | 118 | 118 | 4.7s |  |
| 45 | `MovieClipLoader-v8` | 118 | 118 | 3.0s |  |
| 46 | `NetConnection-v6` | 4 | 49 | 5.7s |  |
| 47 | `NetConnection-v6__fp9` | 7 | 50 | 1.4s |  |
| 48 | `NetConnection-v7` | 4 | 45 | 5.8s |  |
| 49 | `NetConnection-v7__fp9` | 7 | 46 | 1.4s |  |
| 50 | `NetConnection-v8` | 4 | 45 | 2.0s |  |
| 51 | `NetConnection-v8__fp9` | 7 | 46 | 1.4s |  |
| 52 | `Object-v5__fp19` | 5 | 7 | 1.1s |  |
| 53 | `Object-v5__fp9` | 5 | 7 | 1.1s |  |
| 54 | `Object-v6__fp19` | 5 | 24 | 1.2s |  |
| 55 | `Object-v6__fp9` | 5 | 24 | 9.0s |  |
| 56 | `Object-v7__fp19` | 5 | 15 | 0.9s |  |
| 57 | `Object-v7__fp9` | 5 | 15 | 0.9s |  |
| 58 | `Object-v8__fp19` | 5 | 15 | 0.9s |  |
| 59 | `Object-v8__fp9` | 5 | 15 | 0.9s |  |
| 60 | `Stage-v6` | 14 | 14 | 3.3s |  |
| 61 | `Stage-v6__fp10` | 13 | 13 | 1.3s |  |
| 62 | `Stage-v6__fp9` | 12 | 12 | 1.3s |  |
| 63 | `Stage-v7` | 14 | 14 | 1.9s |  |
| 64 | `Stage-v7__fp10` | 13 | 13 | 1.3s |  |
| 65 | `Stage-v7__fp9` | 12 | 12 | 1.4s |  |
| 66 | `Stage-v8` | 14 | 14 | 2.5s |  |
| 67 | `Stage-v8__fp10` | 13 | 13 | 0.8s |  |
| 68 | `Stage-v8__fp9` | 12 | 12 | 0.8s |  |
| 69 | `String-v5` | 8 | 21 | 13.9s |  |
| 70 | `TextField-v6` | 15 | 55 | 21.4s |  |
| 71 | `TextField-v6__fp13` | 15 | 55 | 1.3s |  |
| 72 | `TextField-v6__fp14` | 17 | 57 | 1.3s |  |
| 73 | `TextField-v6__fp16` | 17 | 57 | 1.3s |  |
| 74 | `TextField-v6__fp9` | 17 | 57 | 1.3s |  |
| 75 | `TextField-v7` | 15 | 45 | 23.1s |  |
| 76 | `TextField-v7__fp13` | 15 | 45 | 1.3s |  |
| 77 | `TextField-v7__fp14` | 17 | 47 | 1.4s |  |
| 78 | `TextField-v7__fp16` | 17 | 47 | 1.4s |  |
| 79 | `TextField-v7__fp9` | 17 | 47 | 1.4s |  |
| 80 | `TextField-v8` | 14 | 44 | 23.0s |  |
| 81 | `TextField-v8__fp13` | 14 | 44 | 1.3s |  |
| 82 | `TextField-v8__fp14` | 16 | 46 | 23.1s |  |
| 83 | `TextField-v8__fp16` | 16 | 46 | 1.4s |  |
| 84 | `TextField-v8__fp9` | 16 | 46 | 1.7s |  |
| 85 | `TextFormat-v7` | 38 | 38 | 7.1s |  |
| 86 | `TextFormat-v8` | 36 | 36 | 7.1s |  |
| 87 | `TextFormat-v8__fp9` | 36 | 36 | 1.1s |  |
| 88 | `Transform-v8` | 7 | 7 | 5.9s |  |
| 89 | `Transform-v8__fp9` | 7 | 7 | 1.4s |  |
| 90 | `XML-v5` | 9 | 66 | 10.1s |  |
| 91 | `XML-v8` | 21 | 103 | 3.1s |  |
| 92 | `XMLNode-v5__fp10` | 21 | 41 | 0.9s |  |
| 93 | `XMLNode-v5__fp9` | 22 | 41 | 0.9s |  |
| 94 | `XMLNode-v6__fp10` | 21 | 41 | 0.9s |  |
| 95 | `XMLNode-v6__fp9` | 22 | 41 | 0.9s |  |
| 96 | `XMLNode-v7__fp10` | 21 | 41 | 0.5s |  |
| 97 | `XMLNode-v7__fp9` | 22 | 41 | 0.5s |  |
| 98 | `XMLNode-v8__fp9` | 3 | 22 | 0.9s |  |
| 99 | `array-v5` | 5 | 17 | 27.6s |  |
| 100 | `array-v6` | 6 | 25 | 31.1s |  |
| 101 | `array-v7` | 5 | 23 | 31.9s |  |
| 102 | `array-v8` | 5 | 23 | 2.8s |  |
| 103 | `flash-v8__fp9` | 4 | 5 | 1.1s |  |
| 104 | `ops-v5__fp9` | 12 | 19 | 0.3s |  |
| 105 | `ops-v6__fp9` | 12 | 21 | 0.3s |  |
| 106 | `ops-v7__fp9` | 12 | 21 | 0.3s |  |
| 107 | `setProperty-v5__fp9` | 6 | 49 | 0.8s |  |
| 108 | `setProperty-v6__fp9` | 6 | 49 | 0.8s |  |
| 109 | `setProperty-v7__fp9` | 6 | 49 | 0.8s |  |
| 110 | `setProperty-v8__fp9` | 6 | 49 | 0.8s |  |
| 111 | `toString_valueOf-v5` | 12 | 34 | 3.9s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**43 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `MovieClip-v8__fp13` | 99.5% | 1082 | 1087 | 5 |  |
| 2 | `MovieClip-v8__fp16` | 99.5% | 1082 | 1087 | 5 |  |
| 3 | `MovieClip-v8__fp21` | 99.5% | 1082 | 1087 | 5 |  |
| 4 | `MovieClip-v7__fp13` | 99.5% | 964 | 969 | 5 |  |
| 5 | `MovieClip-v7__fp16` | 99.5% | 964 | 969 | 5 |  |
| 6 | `MovieClip-v7__fp21` | 99.5% | 964 | 969 | 5 |  |
| 7 | `MovieClip-v6__fp13` | 99.5% | 931 | 936 | 5 |  |
| 8 | `MovieClip-v6__fp16` | 99.5% | 931 | 936 | 5 |  |
| 9 | `MovieClip-v6__fp21` | 99.5% | 931 | 936 | 5 |  |
| 10 | `array-v7__fp13` | 99.1% | 648 | 654 | 6 |  |
| 11 | `array-v7__fp17` | 99.1% | 648 | 654 | 6 |  |
| 12 | `array-v8__fp13` | 99.1% | 648 | 654 | 6 |  |
| 13 | `array-v8__fp17` | 99.1% | 648 | 654 | 6 |  |
| 14 | `array-v6__fp13` | 98.9% | 637 | 644 | 7 |  |
| 15 | `array-v6__fp17` | 98.9% | 637 | 644 | 7 |  |
| 16 | `Function-v7__fp13` | 98.9% | 269 | 272 | 3 |  |
| 17 | `Function-v7__fp18` | 98.9% | 269 | 272 | 3 |  |
| 18 | `Function-v8__fp13` | 98.9% | 269 | 272 | 3 |  |
| 19 | `Function-v8__fp18` | 98.9% | 269 | 272 | 3 |  |
| 20 | `Function-v6__fp13` | 98.9% | 268 | 271 | 3 |  |
| 21 | `Function-v6__fp18` | 98.9% | 268 | 271 | 3 |  |
| 22 | `XML-v6__fp9` | 98.4% | 478 | 486 | 8 |  |
| 23 | `XML-v7__fp9` | 98.4% | 478 | 486 | 8 |  |
| 24 | `array-v7__fp14` | 97.9% | 640 | 654 | 14 |  |
| 25 | `array-v7__fp9` | 97.9% | 640 | 654 | 14 |  |
| 26 | `array-v8__fp14` | 97.9% | 640 | 654 | 14 |  |
| 27 | `array-v8__fp9` | 97.9% | 640 | 654 | 14 |  |
| 28 | `array-v6__fp14` | 97.7% | 629 | 644 | 15 |  |
| 29 | `array-v6__fp9` | 97.7% | 629 | 644 | 15 |  |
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
| 40 | `getvariable-v5__fp9` | 94.8% | 55 | 58 | 3 |  |
| 41 | `XML-v8__fp9` | 94.2% | 458 | 486 | 28 |  |
| 42 | `Function-v5__fp14` | 93.7% | 148 | 158 | 10 |  |
| 43 | `Function-v5__fp9` | 93.7% | 148 | 158 | 10 |  |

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
| 1 | `MovieClip-v8__fp13` | 99.5% | 1082/1087 | 1087 | 1087 |  |
| 2 | `MovieClip-v8__fp16` | 99.5% | 1082/1087 | 1087 | 1087 |  |
| 3 | `MovieClip-v8__fp21` | 99.5% | 1082/1087 | 1087 | 1087 |  |
| 4 | `MovieClip-v7__fp13` | 99.5% | 964/969 | 969 | 969 |  |
| 5 | `MovieClip-v7__fp16` | 99.5% | 964/969 | 969 | 969 |  |
| 6 | `MovieClip-v7__fp21` | 99.5% | 964/969 | 969 | 969 |  |
| 7 | `MovieClip-v6__fp13` | 99.5% | 931/936 | 936 | 936 |  |
| 8 | `MovieClip-v6__fp16` | 99.5% | 931/936 | 936 | 936 |  |
| 9 | `MovieClip-v6__fp21` | 99.5% | 931/936 | 936 | 936 |  |
| 10 | `array-v7__fp13` | 99.1% | 648/654 | 654 | 654 |  |
| 11 | `array-v7__fp17` | 99.1% | 648/654 | 654 | 654 |  |
| 12 | `array-v8__fp13` | 99.1% | 648/654 | 654 | 654 |  |
| 13 | `array-v8__fp17` | 99.1% | 648/654 | 654 | 654 |  |
| 14 | `array-v6__fp13` | 98.9% | 637/644 | 644 | 644 |  |
| 15 | `array-v6__fp17` | 98.9% | 637/644 | 644 | 644 |  |
| 16 | `Function-v7__fp13` | 98.9% | 269/272 | 272 | 272 |  |
| 17 | `Function-v7__fp18` | 98.9% | 269/272 | 272 | 272 |  |
| 18 | `Function-v8__fp13` | 98.9% | 269/272 | 272 | 272 |  |
| 19 | `Function-v8__fp18` | 98.9% | 269/272 | 272 | 272 |  |
| 20 | `Function-v6__fp13` | 98.9% | 268/271 | 271 | 271 |  |
| 21 | `Function-v6__fp18` | 98.9% | 268/271 | 271 | 271 |  |
| 22 | `XML-v6__fp9` | 98.4% | 478/486 | 486 | 486 |  |
| 23 | `XML-v7__fp9` | 98.4% | 478/486 | 486 | 486 |  |
| 24 | `array-v7__fp14` | 97.9% | 640/654 | 654 | 654 |  |
| 25 | `array-v7__fp9` | 97.9% | 640/654 | 654 | 654 |  |
| 26 | `array-v8__fp14` | 97.9% | 640/654 | 654 | 654 |  |
| 27 | `array-v8__fp9` | 97.9% | 640/654 | 654 | 654 |  |
| 28 | `array-v6__fp14` | 97.7% | 629/644 | 644 | 644 |  |
| 29 | `array-v6__fp9` | 97.7% | 629/644 | 644 | 644 |  |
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
| 40 | `getvariable-v5__fp9` | 94.8% | 55/58 | 58 | 58 |  |
| 41 | `XML-v8__fp9` | 94.2% | 458/486 | 486 | 465 |  |
| 42 | `Function-v5__fp14` | 93.7% | 148/158 | 158 | 158 |  |
| 43 | `Function-v5__fp9` | 93.7% | 148/158 | 158 | 158 |  |
| 44 | `argstest-v7__fp13` | 3.1% | 101/3307 | 3307 | 2060 |  |
| 45 | `argstest-v7__fp18` | 3.1% | 101/3307 | 3307 | 2060 |  |
| 46 | `argstest-v6__fp9` | 3.0% | 100/3307 | 3307 | 2114 |  |
| 47 | `argstest-v7__fp10` | 2.9% | 95/3307 | 3307 | 2058 |  |
| 48 | `argstest-v6__fp11` | 2.8% | 94/3307 | 3307 | 2231 |  |
| 49 | `argstest-v6__fp14` | 2.8% | 94/3307 | 3307 | 2231 |  |
| 50 | `argstest-v6__fp10` | 2.7% | 89/3307 | 3307 | 2184 |  |
| 51 | `argstest-v7__fp11` | 2.5% | 83/3307 | 3307 | 2102 |  |
| 52 | `argstest-v7__fp14` | 2.5% | 83/3307 | 3307 | 2102 |  |
| 53 | `argstest-v6__fp13` | 2.3% | 77/3307 | 3307 | 2191 |  |
| 54 | `argstest-v6__fp18` | 2.3% | 77/3307 | 3307 | 2191 |  |
| 55 | `argstest-v6` | 2.3% | 75/3307 | 3307 | 2192 |  |
| 56 | `argstest-v7` | 2.1% | 71/3307 | 3307 | 2061 |  |
| 57 | `argstest-v8` | 2.0% | 72/3659 | 3659 | 2434 |  |
| 58 | `argstest-v8__fp13` | 1.6% | 60/3659 | 3659 | 2433 |  |
| 59 | `argstest-v8__fp18` | 1.6% | 60/3659 | 3659 | 2433 |  |
| 60 | `argstest-v7__fp9` | 1.5% | 51/3307 | 3307 | 1996 |  |
| 61 | `argstest-v8__fp11` | 1.1% | 42/3659 | 3659 | 2479 |  |
| 62 | `argstest-v8__fp14` | 1.1% | 42/3659 | 3659 | 2479 |  |
