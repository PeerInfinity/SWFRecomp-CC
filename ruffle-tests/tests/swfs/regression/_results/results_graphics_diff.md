# Ruffle Test Results Diff

**Previous:** `3974aed1321f` (2026-12-25T17:59:16.997582+00:00)
**Current:** `8db0a63b1414` (2026-12-25T19:23:16.918979+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 611 | 634 | +23 |
| Total | 616 | 635 | +19 |
| Pass rate | 99.2% | 99.8% | +0.6% |
| Mismatched lines | 49 | 1 | -48 |
|   Decreased | | | -48 |

## Newly Passing (4)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `avm1_translucent_bitmap_high` | output_mismatch | 37/49 | 49/49 |
| `avm1_translucent_bitmap_low` | output_mismatch | 37/49 | 49/49 |
| `avm2_translucent_bitmap_high` | output_mismatch | 37/49 | 49/49 |
| `avm2_translucent_bitmap_low` | output_mismatch | 37/49 | 49/49 |

## Added Tests (19)

| Test | Status | Lines |
|------|--------|-------|
| `avm1_attached_readback` | pass | 33/33 |
| `avm1_bitmap_above_alpha` | pass | 13/13 |
| `avm1_draw_scrollrect` | pass | 3/3 |
| `avm1_draw_scrollrect_edges` | pass | 0/0 |
| `avm1_enterframe_handler_goto` | pass | 11/11 |
| `avm1_invisible_paint_high` | pass | 1/1 |
| `avm1_invisible_paint_low` | pass | 1/1 |
| `avm1_loaded_holder_enterframe_order` | pass | 10/10 |
| `avm1_loaded_movie_spawn_deep` | pass | 273/273 |
| `avm1_scrollrect_text_high` | pass | 0/0 |
| `avm1_scrollrect_text_low` | pass | 0/0 |
| `avm2_bitmap_above_alpha` | pass | 13/13 |
| `avm2_draw_scrollrect` | pass | 0/0 |
| `avm2_invisible_paint_high` | pass | 1/1 |
| `avm2_invisible_paint_low` | pass | 1/1 |
| `avm2_textline_cff_color` | pass | 0/0 |
| `avm2_textline_normal` | pass | 13/13 |
| `avm2_textline_normal_high` | pass | 13/13 |
| `avm2_textline_shaping` | pass | 11/11 |

## Line Count Changed (1)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `avm2_child_bitmap_fill_low` | pass | 2/2 | 1/1 | 0 |
