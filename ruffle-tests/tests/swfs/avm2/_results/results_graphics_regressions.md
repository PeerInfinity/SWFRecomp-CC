# Graphics vs Trace Mode Differences

Trace: 1369/1391 passing | Graphics: 1373/1391 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (4 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `audio_computespectrum` | Output Mismatch | 0/118 lines match |
| 2 | `bounds_mode` | Ruffle Matched | 263/269 lines match |
| 3 | `displayobject_rotation_z` | Ruffle Matched | 3/9 lines match |
| 4 | `graphics_draw_graphics_data` | Ruffle Matched | 327/333 lines match |
