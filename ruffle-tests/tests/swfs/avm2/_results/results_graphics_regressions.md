# Graphics vs Trace Mode Differences

Trace: 1358/1391 passing | Graphics: 1338/1391 passing

## Graphics Regressions (26 tests)

Tests that **pass** in trace mode but **fail** in graphics mode.

| # | Test | Graphics Status | Detail |
|---|------|-----------------|--------|
| 1 | `date_invalid` | Output Mismatch | 376/471 lines match |
| 2 | `date_parse_formats` | Output Mismatch | 113/152 lines match |
| 3 | `edittext_set_text_same_after_edits` | Ruffle Matched | 90/138 lines match |
| 4 | `enum_string_values` | Output Mismatch | 199/757 lines match |
| 5 | `get_qualified_class_name` | Output Mismatch | 22/24 lines match |
| 6 | `get_qualified_super_class_name` | Output Mismatch | 18/22 lines match |
| 7 | `gradient_values_readback` | Ruffle Matched | 200/212 lines match |
| 8 | `graphics_data_properties` | Output Mismatch | 39/1346 lines match |
| 9 | `graphics_path_swf_12` | Output Mismatch | 0/6 lines match |
| 10 | `loader_applicationDomain` | Output Mismatch | 0/4 lines match |
| 11 | `loader_image_root` | Output Mismatch | 33/45 lines match |
| 12 | `regexp_input_anchors` | Output Mismatch | 86/209 lines match |
| 13 | `regexp_split_empty_match` | Output Mismatch | 162/264 lines match |
| 14 | `simplebutton_childevents_multichild` | Ruffle Matched | 51/152 lines match |
| 15 | `simplebutton_properties` | Output Mismatch | 38/59 lines match |
| 16 | `slot_holes_fail` | Ruffle Matched | 0/1 lines match |
| 17 | `slot_id_exceeds_trait_count` | Ruffle Matched | 0/3 lines match |
| 18 | `sprite_properties` | Output Mismatch | 1/72 lines match |
| 19 | `stage_align_scale_mode` | Output Mismatch | 28/144 lines match |
| 20 | `swf_9_goto_in_added_handler` | Ruffle Matched | 12/19 lines match |
| 21 | `swf_9_goto_in_added_handler_order` | Ruffle Matched | 8/21 lines match |
| 22 | `swf_9_goto_in_added_to_stage_handler` | Ruffle Matched | 12/19 lines match |
| 23 | `swf_9_goto_in_frame_constructed_handler` | Ruffle Matched | 15/19 lines match |
| 24 | `swz` | Output Mismatch | 0/2 lines match |
| 25 | `verify_method_info_duplicate` | Output Mismatch | 1/2 lines match |
| 26 | `xml_list_put` | Output Mismatch | 2458/2668 lines match |

## Graphics Improvements (6 tests)

Tests that **fail** in trace mode but **pass** in graphics mode.

| # | Test | Trace Status | Detail |
|---|------|---------------|--------|
| 1 | `all_classes/display/swf10` | Output Mismatch | 933/2571 lines match |
| 2 | `all_classes/display/swf11` | Output Mismatch | 936/2595 lines match |
| 3 | `all_classes/display/swf12` | Output Mismatch | 936/2595 lines match |
| 4 | `all_classes/display/swf13` | Output Mismatch | 948/2673 lines match |
| 5 | `all_classes/display/swf30` | Output Mismatch | 1157/2938 lines match |
| 6 | `audio_computespectrum` | Output Mismatch | 0/118 lines match |
