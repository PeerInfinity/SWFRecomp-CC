# Ruffle Test Results Diff

**Previous:** `2ef4a2be87bf` (2026-12-25T03:00:43.245049+00:00)
**Current:** `c7f7391740a8` (2026-12-25T04:56:28.044433+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 503 | 533 | +30 |
| Total | 503 | 535 | +32 |
| Pass rate | 100.0% | 99.6% | -0.4% |
| Mismatched lines | 0 | 2 | +2 |
|   Increased | | | +2 |

## Newly Failing (2)

| Test | New Status | Lines (prev) | Lines (now) |
|------|-----------|--------------|-------------|
| `avm2_graphics_runtime` | output_mismatch | 7/7 | 6/7 |
| `avm2_timeline_gradients` | output_mismatch | 7/7 | 6/7 |

## Added Tests (32)

| Test | Status | Lines |
|------|--------|-------|
| `avm1_blur_edges_q1` | pass | 77/77 |
| `avm1_blur_edges_q2` | pass | 77/77 |
| `avm1_blur_no_pass_and_edges` | pass | 13/13 |
| `avm1_hitarea_claim` | pass | 17/17 |
| `avm1_inherited_button_handlers` | pass | 22/22 |
| `avm1_loaded_movie_buttons` | pass | 27/27 |
| `avm1_method_scope_swf5` | pass | 18/18 |
| `avm1_method_scope_swf6` | pass | 21/21 |
| `avm1_method_scope_swf7` | pass | 21/21 |
| `avm1_method_scope_swf8` | pass | 21/21 |
| `avm1_native_instances_v15` | pass | 22/22 |
| `avm1_native_instances_v6` | pass | 22/22 |
| `avm1_native_instances_v8` | pass | 22/22 |
| `avm1_product_launch` | pass | 13/13 |
| `avm1_string_targets_swf6` | pass | 107/107 |
| `avm1_string_targets_swf8` | pass | 107/107 |
| `avm2_avm1_child_goto` | pass | 79/79 |
| `avm2_avm1_child_unload` | pass | 230/230 |
| `avm2_callproplex_this` | pass | 3/3 |
| `avm2_displacement_modes` | pass | 1/1 |
| `avm2_layer_group_alpha_high` | pass | 0/0 |
| `avm2_layer_group_erase_high` | pass | 0/0 |
| `avm2_netstream_events` | pass | 92/92 |
| `avm2_turned_more_high` | pass | 44/44 |
| `avm2_turned_more_low` | pass | 40/40 |
| `avm2_turned_vary_high` | pass | 19/19 |
| `avm2_turned_vary_low` | pass | 13/13 |
| `avm2_weak_key_cycles` | pass | 45/45 |
| `avm2_weak_key_kinds` | pass | 311/311 |
| `lowq_limits_probe` | pass | 1/1 |
| `lowq_pen_ties` | pass | 0/0 |
| `lowq_scrollrect_crop` | pass | 1/1 |

## Line Count Changed (1)

| Test | Status | Lines (prev) | Lines (now) | Diff |
|------|--------|--------------|-------------|------|
| `avm2_turned_layers_low` | pass | 10/10 | 3/3 | 0 |
