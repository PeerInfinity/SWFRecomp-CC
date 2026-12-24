# Ruffle Test Results Diff

**Previous:** `0d4c9e000d0e` (2026-12-24T01:56:51.278894+00:00)
**Current:** `a6c2271e396e` (2026-12-24T02:57:08.325589+00:00)

## Summary

| Metric | Previous | Current | Delta |
|--------|----------|---------|-------|
| Passing | 1338 | 1359 | +21 |
| Total | 1391 | 1391 | 0 |
| Pass rate | 96.2% | 97.7% | +1.5% |
| Mismatched lines | 4636 | 10225 | +5589 |
|   Decreased | | | -2863 |
|   Increased | | | +8452 |

## Newly Passing (26)

| Test | Previous Status | Lines (prev) | Lines (now) |
|------|----------------|--------------|-------------|
| `date_invalid` | output_mismatch | 376/465 | 465/465 |
| `date_parse_formats` | output_mismatch | 113/152 | 152/152 |
| `edittext_set_text_same_after_edits` | ruffle_matched | 90/138 | 138/138 |
| `enum_string_values` | output_mismatch | 199/757 | 757/757 |
| `get_qualified_class_name` | output_mismatch | 22/24 | 24/24 |
| `get_qualified_super_class_name` | output_mismatch | 18/22 | 22/22 |
| `gradient_values_readback` | ruffle_matched | 200/212 | 212/212 |
| `graphics_data_properties` | output_mismatch | 39/1346 | 1346/1346 |
| `graphics_path_swf_12` | output_mismatch | 0/6 | 6/6 |
| `loader_applicationDomain` | output_mismatch | 0/4 | 4/4 |
| `loader_image_root` | output_mismatch | 33/45 | 45/45 |
| `regexp_input_anchors` | output_mismatch | 86/209 | 209/209 |
| `regexp_split_empty_match` | output_mismatch | 162/264 | 264/264 |
| `simplebutton_childevents_multichild` | ruffle_matched | 51/152 | 152/152 |
| `simplebutton_properties` | output_mismatch | 38/59 | 59/59 |
| `slot_holes_fail` | ruffle_matched | 0/1 | 1/1 |
| `slot_id_exceeds_trait_count` | ruffle_matched | 0/3 | 2/2 |
| `sprite_properties` | output_mismatch | 1/72 | 72/72 |
| `stage_align_scale_mode` | output_mismatch | 28/144 | 144/144 |
| `swf_9_goto_in_added_handler` | ruffle_matched | 12/19 | 19/19 |
| `swf_9_goto_in_added_handler_order` | ruffle_matched | 8/21 | 21/21 |
| `swf_9_goto_in_added_to_stage_handler` | ruffle_matched | 12/19 | 19/19 |
| `swf_9_goto_in_frame_constructed_handler` | ruffle_matched | 15/19 | 19/19 |
| `swz` | output_mismatch | 0/2 | 2/2 |
| `verify_method_info_duplicate` | output_mismatch | 1/2 | 2/2 |
| `xml_list_put` | output_mismatch | 2458/2668 | 2668/2668 |

## Newly Failing (5)

| Test | New Status | Lines (prev) | Lines (now) |
|------|-----------|--------------|-------------|
| `all_classes/display/swf10` | output_mismatch | 2569/2569 | 933/2569 |
| `all_classes/display/swf11` | output_mismatch | 2593/2593 | 936/2593 |
| `all_classes/display/swf12` | output_mismatch | 2593/2593 | 936/2593 |
| `all_classes/display/swf13` | output_mismatch | 2671/2671 | 948/2671 |
| `all_classes/display/swf30` | output_mismatch | 2936/2936 | 1157/2936 |
