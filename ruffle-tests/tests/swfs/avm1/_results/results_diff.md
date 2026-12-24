# Ruffle Test Results Diff

**Previous:** `0d4c9e000d0e` (2026-12-24T00:35:24.571600+00:00)
**Current:** `a6c2271e396e` (2026-12-24T01:57:13.621959+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 855 | 865 | +10 |
| Total | 882 | 882 | 0 |
| Pass rate | 96.9% | 98.1% | +1.2% |
| Mismatched lines | 10310 | 10580 | +270 |
|   Decreased | | | -118 |
|   Increased | | | +388 |

## Newly Passing (10)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `button_nested` | output_mismatch | 16/19 | 19/19 |
| `button_prototype_lazy` | output_mismatch | 2/7 | 7/7 |
| `lazy_prototype_primitive` | output_mismatch | 6/43 | 43/43 |
| `netstream_prototype_lazy` | ruffle_matched | 6/9 | 9/9 |
| `print_job_prototype_lazy` | output_mismatch | 3/6 | 6/6 |
| `text_field_movie_clip_loader_own_listeners` | output_mismatch | 15/28 | 28/28 |
| `text_field_prototype_lazy` | output_mismatch | 4/9 | 9/9 |
| `unload_movie_removed_clip_targets` | output_mismatch | 12/14 | 14/14 |
| `xml_loaded` | output_mismatch | 50/78 | 78/78 |
| `xml_prototype_lazy` | output_mismatch | 5/8 | 8/8 |

## Line Count Changed (2)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `global_proto_decls` | output_mismatch | 1543/4562 | 1559/4562 | -16 |
| `global_instance_decls` | ruffle_matched | 427/758 | 39/758 | +388 |
