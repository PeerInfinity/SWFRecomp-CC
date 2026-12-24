# Graphics vs Trace Mode Differences

Trace: 865/882 passing | Graphics: 868/882 passing

## Graphics Regressions (0 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

No regressions.

## Graphics Improvements (3 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `jump_to_header` | Ruffle Matched | 1/2 lines match |
| 2 | `jump_to_unknown_tag` | Output Mismatch | 1/2 lines match |
| 3 | `sandbox_type_remote` | Output Mismatch | 1/3 lines match |
