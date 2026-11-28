# Ruffle Test Results (Unfiltered)

**Date**: 2026-11-28 22:42 UTC

**Git SHA**: `0ffde6a2e2`

**Run Duration**: 31m 20s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 243 |
| Passing | **193** (79.4%) |
| Ruffle-matched | 47 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **240** (98.8%) |
| Failing | 3 |
| Total expected lines | 38791 |
| Matching lines | 31367 (80.9%) |
| Mismatched lines | 7424 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 3 | 100.0% |

## Passing Tests

**193 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `Accessibility-v5` | 15 | 2.4s |  |
| 2 | `Accessibility-v6` | 19 | 2.4s |  |
| 3 | `Accessibility-v7` | 19 | 2.2s |  |
| 4 | `Accessibility-v8` | 19 | 1.9s |  |
| 5 | `AsBroadcaster-v5` | 11 | 2.3s |  |
| 6 | `AsBroadcaster-v6` | 121 | 25.2s |  |
| 7 | `AsBroadcaster-v7` | 121 | 5.4s |  |
| 8 | `AsBroadcaster-v8` | 121 | 2.7s |  |
| 9 | `BitmapData-v5` | 7 | 2.8s |  |
| 10 | `BitmapData-v6` | 7 | 1.4s |  |
| 11 | `BitmapData-v7` | 7 | 2.5s |  |
| 12 | `Boolean-v5` | 38 | 3.2s |  |
| 13 | `Boolean-v6` | 38 | 2.8s |  |
| 14 | `Boolean-v7` | 38 | 25.9s |  |
| 15 | `Boolean-v8` | 38 | 2.4s |  |
| 16 | `Camera-v5` | 7 | 2.8s |  |
| 17 | `Color-v5` | 140 | 5.9s |  |
| 18 | `Color-v6` | 171 | 6.9s |  |
| 19 | `Color-v7` | 161 | 6.6s |  |
| 20 | `Color-v8` | 161 | 30.5s |  |
| 21 | `ColorTransform-v5` | 7 | 3.3s |  |
| 22 | `ColorTransform-v6` | 7 | 1.6s |  |
| 23 | `ColorTransform-v7` | 7 | 2.9s |  |
| 24 | `ColorTransform-v8` | 55 | 4.6s |  |
| 25 | `ContextMenu-v5` | 7 | 3.3s |  |
| 26 | `ContextMenu-v6` | 7 | 1.6s |  |
| 27 | `ContextMenu-v7` | 131 | 6.1s |  |
| 28 | `ContextMenu-v8` | 131 | 22.6s |  |
| 29 | `Error-v5` | 28 | 2.6s |  |
| 30 | `Error-v6` | 31 | 2.7s |  |
| 31 | `Error-v7` | 31 | 2.4s |  |
| 32 | `Error-v8` | 31 | 20.7s |  |
| 33 | `ExternalInterface-v5` | 7 | 2.2s |  |
| 34 | `ExternalInterface-v6` | 55 | 2.9s |  |
| 35 | `ExternalInterface-v7` | 55 | 2.6s |  |
| 36 | `ExternalInterface-v8` | 118 | 4.4s |  |
| 37 | `Function-v6` | 271 | 8.1s |  |
| 38 | `Function-v7` | 272 | 8.3s |  |
| 39 | `Function-v8` | 272 | 27.3s |  |
| 40 | `Global-v5` | 172 | 6.3s |  |
| 41 | `Global-v6` | 210 | 7.7s |  |
| 42 | `Global-v7` | 182 | 6.7s |  |
| 43 | `Global-v8` | 169 | 6.3s |  |
| 44 | `HitTest-v6` | 88 | 4.6s |  |
| 45 | `HitTest-v7` | 88 | 4.3s |  |
| 46 | `Instance-v5` | 52 | 3.0s |  |
| 47 | `Instance-v6` | 52 | 2.0s |  |
| 48 | `Instance-v7` | 52 | 2.8s |  |
| 49 | `Instance-v8` | 52 | 1.9s |  |
| 50 | `Key-v5` | 51 | 27.6s |  |
| 51 | `Key-v6` | 55 | 4.3s |  |
| 52 | `Key-v7` | 55 | 4.0s |  |
| 53 | `Key-v8` | 55 | 2.8s |  |
| 54 | `LoadVars-v5` | 8 | 3.4s |  |
| 55 | `LoadVars-v6` | 152 | 7.1s |  |
| 56 | `LoadVars-v7` | 152 | 6.8s |  |
| 57 | `LoadVars-v8` | 152 | 3.7s |  |
| 58 | `LocalConnection-v5` | 7 | 20.0s |  |
| 59 | `LocalConnection-v6` | 58 | 3.0s |  |
| 60 | `LocalConnection-v7` | 58 | 2.8s |  |
| 61 | `LocalConnection-v8` | 58 | 1.8s |  |
| 62 | `Matrix-v5` | 7 | 20.9s |  |
| 63 | `Matrix-v6` | 168 | 6.7s |  |
| 64 | `Matrix-v7` | 168 | 6.9s |  |
| 65 | `Matrix-v8` | 168 | 2.0s |  |
| 66 | `Microphone-v5` | 6 | 2.3s |  |
| 67 | `Mouse-v5` | 13 | 20.7s |  |
| 68 | `Mouse-v6` | 21 | 2.4s |  |
| 69 | `Mouse-v7` | 21 | 2.2s |  |
| 70 | `Mouse-v8` | 21 | 1.9s |  |
| 71 | `MovieClip-v5` | 363 | 11.6s |  |
| 72 | `MovieClip-v6` | 936 | 39.9s |  |
| 73 | `MovieClip-v7` | 969 | 42.4s |  |
| 74 | `MovieClip-v8` | 1087 | 53.7s |  |
| 75 | `MovieClipLoader-v5` | 6 | 20.1s |  |
| 76 | `MovieClipLoader-v6` | 6 | 1.1s |  |
| 77 | `NetConnection-v5` | 7 | 2.2s |  |
| 78 | `NetStream-v5` | 6 | 20.4s |  |
| 79 | `NetStream-v6` | 80 | 3.4s |  |
| 80 | `NetStream-v7` | 80 | 3.1s |  |
| 81 | `NetStream-v8` | 80 | 1.9s |  |
| 82 | `Number-v5` | 244 | 7.8s |  |
| 83 | `Number-v6` | 239 | 7.5s |  |
| 84 | `Number-v7` | 237 | 7.5s |  |
| 85 | `Number-v8` | 237 | 2.0s |  |
| 86 | `Object-v5` | 145 | 23.7s |  |
| 87 | `Object-v6` | 333 | 11.3s |  |
| 88 | `Object-v7` | 333 | 11.4s |  |
| 89 | `Object-v8` | 333 | 2.5s |  |
| 90 | `Point-v5` | 7 | 2.3s |  |
| 91 | `Point-v6` | 7 | 1.2s |  |
| 92 | `Point-v7` | 7 | 2.0s |  |
| 93 | `Point-v8` | 193 | 7.3s |  |
| 94 | `Random-v5` | 30 | 21.0s |  |
| 95 | `Random-v6` | 30 | 1.1s |  |
| 96 | `Random-v7` | 30 | 2.4s |  |
| 97 | `Random-v8` | 30 | 1.8s |  |
| 98 | `Rectangle-v5` | 7 | 2.2s |  |
| 99 | `Rectangle-v6` | 7 | 1.1s |  |
| 100 | `Rectangle-v7` | 7 | 2.0s |  |
| 101 | `Rectangle-v8` | 166 | 5.9s |  |
| 102 | `Selection-v5` | 21 | 20.3s |  |
| 103 | `Selection-v6` | 125 | 4.4s |  |
| 104 | `Selection-v7` | 125 | 4.2s |  |
| 105 | `Selection-v8` | 125 | 1.9s |  |
| 106 | `Sound-v5` | 100 | 4.3s |  |
| 107 | `Sound-v6` | 121 | 4.7s |  |
| 108 | `Sound-v7` | 121 | 4.1s |  |
| 109 | `Sound-v8` | 121 | 2.1s |  |
| 110 | `Stage-v5` | 38 | 21.3s |  |
| 111 | `String-v6` | 377 | 15.3s |  |
| 112 | `String-v7` | 377 | 15.0s |  |
| 113 | `String-v8` | 377 | 2.3s |  |
| 114 | `System-v5` | 67 | 28.1s |  |
| 115 | `System-v6` | 100 | 5.6s |  |
| 116 | `System-v7` | 101 | 5.6s |  |
| 117 | `System-v8` | 101 | 2.8s |  |
| 118 | `TextField-v5` | 12 | 3.4s |  |
| 119 | `TextFieldHTML-v5` | 6 | 24.5s |  |
| 120 | `TextFieldHTML-v6` | 37 | 3.8s |  |
| 121 | `TextFieldHTML-v7` | 37 | 3.5s |  |
| 122 | `TextFieldHTML-v8` | 37 | 2.6s |  |
| 123 | `TextFormat-v5` | 128 | 6.5s |  |
| 124 | `TextFormat-v6` | 128 | 1.6s |  |
| 125 | `TextSnapshot-v5` | 7 | 27.8s |  |
| 126 | `TextSnapshot-v6` | 173 | 9.9s |  |
| 127 | `TextSnapshot-v7` | 173 | 9.4s |  |
| 128 | `TextSnapshot-v8` | 173 | 3.0s |  |
| 129 | `Transform-v5` | 7 | 3.4s |  |
| 130 | `Transform-v6` | 7 | 2.9s |  |
| 131 | `Transform-v7` | 7 | 3.1s |  |
| 132 | `Try-v5` | 20 | 21.5s |  |
| 133 | `Try-v6` | 20 | 1.1s |  |
| 134 | `Try-v7` | 20 | 2.8s |  |
| 135 | `Try-v8` | 20 | 1.9s |  |
| 136 | `Video-v5` | 7 | 2.3s |  |
| 137 | `Video-v6` | 85 | 3.4s |  |
| 138 | `Video-v7` | 85 | 3.2s |  |
| 139 | `Video-v8` | 85 | 1.9s |  |
| 140 | `XML-v6` | 486 | 14.2s |  |
| 141 | `XML-v7` | 486 | 14.0s |  |
| 142 | `XMLNode-v5` | 207 | 7.8s |  |
| 143 | `XMLNode-v6` | 207 | 7.7s |  |
| 144 | `XMLNode-v7` | 207 | 6.8s |  |
| 145 | `XMLNode-v8` | 207 | 2.0s |  |
| 146 | `XMLSocket-v5` | 35 | 20.1s |  |
| 147 | `XMLSocket-v6` | 35 | 2.9s |  |
| 148 | `XMLSocket-v7` | 35 | 2.7s |  |
| 149 | `XMLSocket-v8` | 35 | 2.1s |  |
| 150 | `argstest-v5` | 4 | 2.6s |  |
| 151 | `case-v5` | 39 | 2.8s |  |
| 152 | `case-v6` | 73 | 3.4s |  |
| 153 | `case-v7` | 67 | 3.4s |  |
| 154 | `case-v8` | 67 | 1.9s |  |
| 155 | `delete-v5` | 61 | 22.4s |  |
| 156 | `delete-v6` | 61 | 3.0s |  |
| 157 | `delete-v7` | 61 | 3.1s |  |
| 158 | `delete-v8` | 61 | 2.1s |  |
| 159 | `enumerate-v5` | 6 | 2.4s |  |
| 160 | `enumerate-v6` | 49 | 3.3s |  |
| 161 | `enumerate-v7` | 49 | 3.0s |  |
| 162 | `enumerate-v8` | 49 | 2.0s |  |
| 163 | `flash-v5` | 10 | 27.0s |  |
| 164 | `flash-v6` | 10 | 2.3s |  |
| 165 | `flash-v7` | 10 | 2.2s |  |
| 166 | `flash-v8` | 41 | 2.2s |  |
| 167 | `getvariable-v5` | 58 | 2.4s |  |
| 168 | `getvariable-v6` | 64 | 2.2s |  |
| 169 | `getvariable-v7` | 64 | 2.2s |  |
| 170 | `getvariable-v8` | 64 | 2.5s |  |
| 171 | `ops-v5` | 260 | 26.9s |  |
| 172 | `ops-v6` | 260 | 1.9s |  |
| 173 | `ops-v7` | 262 | 8.9s |  |
| 174 | `ops-v8` | 262 | 1.9s |  |
| 175 | `setProperty-v5` | 52 | 3.1s |  |
| 176 | `setProperty-v6` | 52 | 3.0s |  |
| 177 | `setProperty-v7` | 52 | 2.7s |  |
| 178 | `setProperty-v8` | 52 | 1.6s |  |
| 179 | `swap-v5` | 7 | 21.8s |  |
| 180 | `swap-v6` | 7 | 1.4s |  |
| 181 | `swap-v7` | 7 | 2.5s |  |
| 182 | `swap-v8` | 7 | 2.3s |  |
| 183 | `targetPath-v5` | 12 | 2.8s |  |
| 184 | `targetPath-v6` | 23 | 3.0s |  |
| 185 | `targetPath-v7` | 23 | 2.7s |  |
| 186 | `targetPath-v8` | 23 | 2.3s |  |
| 187 | `toString_valueOf-v6` | 155 | 1.2s |  |
| 188 | `toString_valueOf-v7` | 155 | 1.2s |  |
| 189 | `toString_valueOf-v8` | 155 | 1.2s |  |
| 190 | `with-v5` | 49 | 1.1s |  |
| 191 | `with-v6` | 107 | 1.1s |  |
| 192 | `with-v7` | 107 | 1.1s |  |
| 193 | `with-v8` | 107 | 1.1s |  |

## Ruffle-Matched Tests

**47 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `ASnative-v5` | 34 | 35 | 23.5s |  |
| 2 | `ASnative-v6` | 39 | 40 | 5.0s |  |
| 3 | `ASnative-v7` | 39 | 40 | 4.8s |  |
| 4 | `ASnative-v8` | 39 | 40 | 2.0s |  |
| 5 | `BitmapData-v8` | 8 | 8 | 43.1s |  |
| 6 | `Camera-v6` | 57 | 57 | 4.8s |  |
| 7 | `Camera-v7` | 57 | 57 | 4.4s |  |
| 8 | `Camera-v8` | 57 | 57 | 2.5s |  |
| 9 | `Date-v5` | 6 | 7 | 11.5s |  |
| 10 | `Date-v6` | 6 | 6 | 13.1s |  |
| 11 | `Date-v7` | 6 | 6 | 13.5s |  |
| 12 | `Date-v8` | 6 | 6 | 2.2s |  |
| 13 | `Function-v5` | 4 | 25 | 5.0s |  |
| 14 | `HitTest-v8` | 3 | 9 | 4.3s |  |
| 15 | `Inheritance-v5` | 1 | 17 | 23.3s |  |
| 16 | `Inheritance-v6` | 9 | 13 | 6.1s |  |
| 17 | `Inheritance-v7` | 5 | 7 | 6.3s |  |
| 18 | `Inheritance-v8` | 5 | 7 | 2.3s |  |
| 19 | `Math-v5` | 5 | 5 | 10.9s |  |
| 20 | `Math-v6` | 5 | 5 | 1.2s |  |
| 21 | `Math-v7` | 5 | 5 | 11.3s |  |
| 22 | `Math-v8` | 5 | 5 | 2.0s |  |
| 23 | `Microphone-v6` | 31 | 31 | 3.6s |  |
| 24 | `Microphone-v7` | 31 | 31 | 3.3s |  |
| 25 | `Microphone-v8` | 31 | 31 | 2.0s |  |
| 26 | `MovieClipLoader-v7` | 118 | 118 | 3.7s |  |
| 27 | `MovieClipLoader-v8` | 118 | 118 | 2.7s |  |
| 28 | `NetConnection-v6` | 4 | 49 | 4.2s |  |
| 29 | `NetConnection-v7` | 4 | 45 | 4.3s |  |
| 30 | `NetConnection-v8` | 4 | 45 | 1.9s |  |
| 31 | `Stage-v6` | 14 | 14 | 3.2s |  |
| 32 | `Stage-v7` | 14 | 14 | 2.9s |  |
| 33 | `Stage-v8` | 14 | 14 | 2.0s |  |
| 34 | `String-v5` | 8 | 21 | 14.3s |  |
| 35 | `TextField-v6` | 15 | 57 | 25.3s |  |
| 36 | `TextField-v7` | 15 | 73 | 27.7s |  |
| 37 | `TextField-v8` | 14 | 72 | 26.9s |  |
| 38 | `TextFormat-v7` | 38 | 38 | 8.4s |  |
| 39 | `TextFormat-v8` | 36 | 36 | 8.3s |  |
| 40 | `Transform-v8` | 7 | 7 | 6.8s |  |
| 41 | `XML-v5` | 9 | 79 | 31.9s |  |
| 42 | `XML-v8` | 21 | 116 | 4.5s |  |
| 43 | `array-v5` | 5 | 17 | 41.5s |  |
| 44 | `array-v6` | 6 | 25 | 27.3s |  |
| 45 | `array-v7` | 5 | 23 | 28.0s |  |
| 46 | `array-v8` | 5 | 23 | 3.1s |  |
| 47 | `toString_valueOf-v5` | 12 | 34 | 20.9s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**0 tests** within reach

No tests above 50% match threshold.

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**3 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `argstest-v6` | 2.3% | 75/3307 | 3307 | 2192 |  |
| 2 | `argstest-v7` | 2.1% | 71/3307 | 3307 | 2061 |  |
| 3 | `argstest-v8` | 2.0% | 72/3659 | 3659 | 2434 |  |
