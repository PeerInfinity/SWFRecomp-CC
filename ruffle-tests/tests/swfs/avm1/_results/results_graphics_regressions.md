# Graphics vs Trace Mode Differences

Trace: 865/882 passing | Graphics: 855/882 passing

## Graphics Regressions (10 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `button_nested` | Output Mismatch | 16/19 lines match |
| 2 | `button_prototype_lazy` | Output Mismatch | 2/7 lines match |
| 3 | `lazy_prototype_primitive` | Output Mismatch | 6/43 lines match |
| 4 | `netstream_prototype_lazy` | Ruffle Matched | 6/9 lines match |
| 5 | `print_job_prototype_lazy` | Output Mismatch | 3/6 lines match |
| 6 | `text_field_movie_clip_loader_own_listeners` | Output Mismatch | 15/28 lines match |
| 7 | `text_field_prototype_lazy` | Output Mismatch | 4/9 lines match |
| 8 | `unload_movie_removed_clip_targets` | Output Mismatch | 12/14 lines match |
| 9 | `xml_loaded` | Output Mismatch | 50/78 lines match |
| 10 | `xml_prototype_lazy` | Output Mismatch | 5/8 lines match |

## Graphics Improvements (0 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

No improvements.
