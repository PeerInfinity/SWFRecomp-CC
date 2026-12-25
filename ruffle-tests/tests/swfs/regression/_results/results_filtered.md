# Ruffle Test Results (Filtered)

**Date**: 2026-12-25 04:56 UTC

**Git SHA**: `c7f7391740`

**Run Duration**: 49m 59s

**Filtered**: 0 tests ignored out of 535 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 535 |
| Passing | **533** (99.6%) |
| Failing | 2 |
| Total expected lines | 11654 |
| Matching lines | 11652 (100.0%) |
| Mismatched lines | 2 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 2 | 100.0% |

## Passing Tests

**533 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `array_element_type1_args` | 7 | 0.8s |  |
| 2 | `array_method_type1_args` | 7 | 0.8s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 1.2s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 1.1s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 1.2s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 1.1s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 1.1s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 1.1s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 1.1s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 1.1s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 1.1s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 0.9s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 1.0s |  |
| 14 | `avm1_array_native_own_method` | 8 | 1.0s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 1.0s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 0.3s |  |
| 17 | `avm1_attach_bitmap_high` | 1 | 1.8s |  |
| 18 | `avm1_attach_bitmap_low` | 1 | 27.2s |  |
| 19 | `avm1_attach_clipevent_enterframe` | 11 | 27.0s |  |
| 20 | `avm1_attach_from_stopped_root_enterframe` | 13 | 1.5s |  |
| 21 | `avm1_attach_timeline_frame_order` | 82 | 27.2s |  |
| 22 | `avm1_attached_clip_button_click` | 13 | 1.6s |  |
| 23 | `avm1_attached_clip_color` | 2 | 1.6s |  |
| 24 | `avm1_attached_clip_goto_play` | 14 | 1.9s |  |
| 25 | `avm1_attached_clip_goto_play_nonroot` | 14 | 0.7s |  |
| 26 | `avm1_attached_clip_hidden_capture` | 6 | 1.7s |  |
| 27 | `avm1_attached_clip_holder_render` | 1 | 1.3s |  |
| 28 | `avm1_attached_clip_natural_timeline` | 34 | 1.8s |  |
| 29 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 1.4s |  |
| 30 | `avm1_attached_clip_samename_child` | 32 | 27.4s |  |
| 31 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 1.6s |  |
| 32 | `avm1_attached_clip_selfgoto_trace` | 14 | 27.8s |  |
| 33 | `avm1_attached_clip_tagorder` | 34 | 1.5s |  |
| 34 | `avm1_attached_clip_tagorder_nonroot` | 34 | 0.3s |  |
| 35 | `avm1_attached_clip_tagorder_po3` | 34 | 1.4s |  |
| 36 | `avm1_attached_clip_tagorder_ratio` | 34 | 1.4s |  |
| 37 | `avm1_attached_clip_timeline_child_parent` | 6 | 27.8s |  |
| 38 | `avm1_attached_one_frame_enterframe` | 21 | 27.7s |  |
| 39 | `avm1_bare_depth_methods_v7_gate` | 6 | 1.5s |  |
| 40 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 0.5s |  |
| 41 | `avm1_bare_mc_method_scope` | 19 | 1.9s |  |
| 42 | `avm1_bitmap_keep` | 2 | 29.3s |  |
| 43 | `avm1_bitmap_nearest_tie_stage` | 1 | 1.6s |  |
| 44 | `avm1_bitmapdata_draw_child_color` | 5 | 1.8s |  |
| 45 | `avm1_bitmapdata_draw_edittext` | 3 | 1.6s |  |
| 46 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 1.7s |  |
| 47 | `avm1_blur_edges_q1` | 77 | 13.2s |  |
| 48 | `avm1_blur_edges_q2` | 77 | 12.1s |  |
| 49 | `avm1_blur_no_pass_and_edges` | 13 | 2.4s |  |
| 50 | `avm1_browser_eager_init` | 10 | 2.0s |  |
| 51 | `avm1_browser_gated_color` | 3 | 1.5s |  |
| 52 | `avm1_browser_gated_depth` | 7 | 1.5s |  |
| 53 | `avm1_browser_gated_textfield` | 7 | 1.5s |  |
| 54 | `avm1_browser_parked_frame` | 7 | 2.0s |  |
| 55 | `avm1_button_members_swf6` | 35 | 1.2s |  |
| 56 | `avm1_button_members_swf7` | 35 | 0.4s |  |
| 57 | `avm1_button_members_swf8` | 35 | 0.4s |  |
| 58 | `avm1_button_members_swf9` | 35 | 0.4s |  |
| 59 | `avm1_button_pick_order` | 9 | 2.2s |  |
| 60 | `avm1_button_rewind_hitonly` | 1 | 22.0s |  |
| 61 | `avm1_button_rewind_hitonly_control` | 1 | 1.1s |  |
| 62 | `avm1_button_rewind_named` | 1 | 1.1s |  |
| 63 | `avm1_button_rewind_named_control` | 1 | 1.0s |  |
| 64 | `avm1_button_rewind_over` | 1 | 0.3s |  |
| 65 | `avm1_button_rewind_over_control` | 1 | 0.3s |  |
| 66 | `avm1_button_rewind_two` | 1 | 1.1s |  |
| 67 | `avm1_button_rewind_two_control` | 1 | 1.0s |  |
| 68 | `avm1_button_textfield_path_binding` | 4 | 21.9s |  |
| 69 | `avm1_child_timeline_advance` | 23 | 1.3s |  |
| 70 | `avm1_child_timeline_frame1_stop` | 7 | 1.2s |  |
| 71 | `avm1_child_timeline_holder_stop` | 26 | 1.2s |  |
| 72 | `avm1_child_timeline_loop` | 32 | 1.5s |  |
| 73 | `avm1_clipevent_root_goto_stopped` | 3 | 21.1s |  |
| 74 | `avm1_clone_depth_overflow` | 3 | 1.5s |  |
| 75 | `avm1_clone_depth_removed_reuse` | 4 | 0.9s |  |
| 76 | `avm1_closure_base_clip_root_frame` | 5 | 1.0s |  |
| 77 | `avm1_closure_method_scope` | 7 | 1.0s |  |
| 78 | `avm1_create_text_field_depth` | 9 | 1.0s |  |
| 79 | `avm1_cxform_override_overflow` | 2 | 1.1s |  |
| 80 | `avm1_date_casts_us_pacific` | 357 | 12.6s |  |
| 81 | `avm1_date_clock_changes` | 19 | 21.9s |  |
| 82 | `avm1_definetext_matrix` | 0 | 0.9s |  |
| 83 | `avm1_device_edittext_xscale` | 7 | 1.0s |  |
| 84 | `avm1_display_filter_growth_edge_scale` | 0 | 0.9s |  |
| 85 | `avm1_display_prop_coercion` | 36 | 1.1s |  |
| 86 | `avm1_drag_pick_up_again` | 7 | 1.1s |  |
| 87 | `avm1_drawapi_stroke_snap` | 1 | 1.1s |  |
| 88 | `avm1_drawing_stroke_scale` | 0 | 2.4s |  |
| 89 | `avm1_dynclip_color_transform` | 2 | 1.1s |  |
| 90 | `avm1_edittext_border_subpixel` | 1 | 1.0s |  |
| 91 | `avm1_edittext_cut_copy_selection` | 9 | 1.6s |  |
| 92 | `avm1_edittext_html_delete_runs` | 4 | 1.6s |  |
| 93 | `avm1_edittext_html_typed_runs` | 3 | 1.5s |  |
| 94 | `avm1_edittext_maxchars_clips_insertion` | 4 | 1.4s |  |
| 95 | `avm1_edittext_path_variable_same_frame` | 11 | 1.5s |  |
| 96 | `avm1_edittext_path_variable_scope` | 10 | 1.5s |  |
| 97 | `avm1_edittext_placed_cxform` | 0 | 1.3s |  |
| 98 | `avm1_edittext_placed_cxform_script` | 3 | 1.3s |  |
| 99 | `avm1_edittext_restrict_onchanged` | 6 | 1.3s |  |
| 100 | `avm1_edittext_rotated_borders` | 0 | 1.3s |  |
| 101 | `avm1_edittext_rotated_color` | 0 | 1.3s |  |
| 102 | `avm1_edittext_rotated_glyphs` | 0 | 1.3s |  |
| 103 | `avm1_edittext_rotated_paragraph` | 0 | 1.3s |  |
| 104 | `avm1_edittext_scaled_glyphs` | 0 | 1.2s |  |
| 105 | `avm1_edittext_tab_render` | 1 | 1.4s |  |
| 106 | `avm1_edittext_tabstops_metric` | 9 | 1.4s |  |
| 107 | `avm1_edittext_wordwrap_render` | 5 | 1.4s |  |
| 108 | `avm1_embed_mixed_style_v15` | 17 | 1.5s |  |
| 109 | `avm1_embed_mixed_style_v8` | 17 | 1.2s |  |
| 110 | `avm1_embed_smalltext_textwidth_v6` | 87 | 25.4s |  |
| 111 | `avm1_empty_clip_drawing_depth_order` | 1 | 1.1s |  |
| 112 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 21.1s |  |
| 113 | `avm1_enterframe_root_goto_opcode` | 7 | 1.0s |  |
| 114 | `avm1_enterframe_root_nextframe` | 22 | 20.8s |  |
| 115 | `avm1_enterframe_sprite_nextframe` | 16 | 1.1s |  |
| 116 | `avm1_eval_path_primitive` | 36 | 1.0s |  |
| 117 | `avm1_exec_order_attached_selfremove` | 18 | 1.4s |  |
| 118 | `avm1_exec_order_dynamic_eligible` | 35 | 1.2s |  |
| 119 | `avm1_exec_order_sibling_interleave` | 38 | 1.4s |  |
| 120 | `avm1_filter_list_overflow` | 2 | 1.0s |  |
| 121 | `avm1_flash_misc_capture` | 19 | 1.6s |  |
| 122 | `avm1_func2_param_register_oob` | 4 | 1.0s |  |
| 123 | `avm1_gnash_flash_probes` | 63 | 1.4s |  |
| 124 | `avm1_gnash_flash_probes_v5` | 77 | 0.3s |  |
| 125 | `avm1_gnash_flash_probes_v6` | 63 | 0.3s |  |
| 126 | `avm1_goto_backward_enterframe_once` | 22 | 20.4s |  |
| 127 | `avm1_goto_current_frame_clip` | 23 | 24.1s |  |
| 128 | `avm1_goto_current_frame_root` | 22 | 24.3s |  |
| 129 | `avm1_goto_skipped_init_call` | 6 | 23.9s |  |
| 130 | `avm1_goto_skipped_init_script` | 5 | 1.6s |  |
| 131 | `avm1_goto_skipped_init_timer` | 6 | 1.6s |  |
| 132 | `avm1_goto_target_child_order_gotoscript` | 6 | 1.5s |  |
| 133 | `avm1_goto_target_child_order_interval` | 7 | 1.9s |  |
| 134 | `avm1_goto_target_child_order_normal` | 5 | 24.3s |  |
| 135 | `avm1_hairline_scaled_instances` | 1 | 1.4s |  |
| 136 | `avm1_hitarea_claim` | 17 | 1.7s |  |
| 137 | `avm1_hittest_drawing_edge_rule` | 140 | 2.0s |  |
| 138 | `avm1_hittest_hairline` | 28 | 1.7s |  |
| 139 | `avm1_hittest_shape_stale_matrix` | 28 | 1.9s |  |
| 140 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 1.6s |  |
| 141 | `avm1_hittest_strokes` | 292 | 22.0s |  |
| 142 | `avm1_holder_drawing_under_children` | 1 | 1.5s |  |
| 143 | `avm1_inherited_button_handlers` | 22 | 24.3s |  |
| 144 | `avm1_init_first_proto_read_v6` | 8 | 1.4s |  |
| 145 | `avm1_init_first_proto_read_v7` | 8 | 1.3s |  |
| 146 | `avm1_init_first_proto_read_v8` | 8 | 0.4s |  |
| 147 | `avm1_jpeg3_alpha_bitmap` | 0 | 1.4s |  |
| 148 | `avm1_key_isdown_protected` | 8 | 1.4s |  |
| 149 | `avm1_lines_in_open_fill` | 1 | 1.5s |  |
| 150 | `avm1_loaded_bare_goto` | 17 | 22.9s |  |
| 151 | `avm1_loaded_bare_goto_seq` | 4 | 1.9s |  |
| 152 | `avm1_loaded_goto_play_deferred` | 31 | 23.0s |  |
| 153 | `avm1_loaded_image_high` | 2 | 1.7s |  |
| 154 | `avm1_loaded_image_low` | 2 | 28.6s |  |
| 155 | `avm1_loaded_movie_buttons` | 27 | 23.0s |  |
| 156 | `avm1_loaded_order_create_vs_load` | 33 | 1.9s |  |
| 157 | `avm1_loaded_shell_consumers_seq` | 12 | 22.9s |  |
| 158 | `avm1_loaded_shell_root_lookup` | 4 | 1.5s |  |
| 159 | `avm1_loaded_timeline_holder` | 7 | 1.5s |  |
| 160 | `avm1_loaded_unload_deferred` | 5 | 1.6s |  |
| 161 | `avm1_loadvars_ondata_overflow` | 23 | 1.6s |  |
| 162 | `avm1_loadvars_root_goto` | 8 | 22.6s |  |
| 163 | `avm1_loadvars_root_goto_last_frame` | 8 | 19.1s |  |
| 164 | `avm1_long_text_layout` | 2 | 1.1s |  |
| 165 | `avm1_many_chars_registry` | 4 | 18.9s |  |
| 166 | `avm1_many_defs_registry` | 13 | 2.3s |  |
| 167 | `avm1_many_functions_registry` | 3 | 7.1s |  |
| 168 | `avm1_mc_button_unified_pick` | 21 | 1.4s |  |
| 169 | `avm1_mc_resolve` | 5 | 1.0s |  |
| 170 | `avm1_mc_super_native_probe` | 18 | 1.2s |  |
| 171 | `avm1_mcl_holder_totalframes` | 5 | 1.2s |  |
| 172 | `avm1_mcl_load_tick` | 15 | 1.2s |  |
| 173 | `avm1_method_scope_swf5` | 18 | 1.0s |  |
| 174 | `avm1_method_scope_swf6` | 21 | 1.0s |  |
| 175 | `avm1_method_scope_swf7` | 21 | 0.3s |  |
| 176 | `avm1_method_scope_swf8` | 21 | 0.3s |  |
| 177 | `avm1_minified_bitmap_timeline_high` | 0 | 1.2s |  |
| 178 | `avm1_morph_instances_ratio` | 2 | 1.1s |  |
| 179 | `avm1_native_identity_probe_swf5` | 43 | 1.1s |  |
| 180 | `avm1_native_identity_probe_swf6` | 43 | 0.3s |  |
| 181 | `avm1_native_identity_probe_swf7` | 43 | 1.1s |  |
| 182 | `avm1_native_identity_probe_swf8` | 43 | 0.3s |  |
| 183 | `avm1_native_identity_v6root_v8child` | 92 | 25.0s |  |
| 184 | `avm1_native_identity_v8` | 46 | 3.6s |  |
| 185 | `avm1_native_identity_v8root_v6child` | 92 | 1.5s |  |
| 186 | `avm1_native_instance_layout` | 12 | 0.9s |  |
| 187 | `avm1_native_instances_v15` | 22 | 1.8s |  |
| 188 | `avm1_native_instances_v6` | 22 | 0.4s |  |
| 189 | `avm1_native_instances_v8` | 22 | 0.4s |  |
| 190 | `avm1_native_residue_probe_swf5` | 24 | 1.1s |  |
| 191 | `avm1_native_residue_probe_swf6` | 24 | 0.3s |  |
| 192 | `avm1_native_residue_probe_swf8` | 24 | 0.3s |  |
| 193 | `avm1_native_script_v6child_v6root` | 31 | 1.4s |  |
| 194 | `avm1_native_script_v6child_v8root` | 31 | 0.3s |  |
| 195 | `avm1_native_script_v8child_v6root` | 31 | 0.6s |  |
| 196 | `avm1_native_script_v8child_v8root` | 31 | 0.2s |  |
| 197 | `avm1_nested_child_swapdepths_remove` | 8 | 1.1s |  |
| 198 | `avm1_nested_po3_filters` | 12 | 1.1s |  |
| 199 | `avm1_netstream_seek` | 27 | 1.7s |  |
| 200 | `avm1_onunload_setvar_scope` | 5 | 29.4s |  |
| 201 | `avm1_parent_as3_child_payload` | 2 | 1.8s |  |
| 202 | `avm1_parent_child_bitmap` | 5 | 1.9s |  |
| 203 | `avm1_parent_child_bitmap_fill` | 3 | 1.9s |  |
| 204 | `avm1_parent_child_modify_place` | 5 | 1.9s |  |
| 205 | `avm1_parent_child_morph` | 8 | 1.9s |  |
| 206 | `avm1_parent_child_render` | 7 | 1.9s |  |
| 207 | `avm1_parent_child_sprite_meta` | 8 | 2.0s |  |
| 208 | `avm1_parent_child_text` | 8 | 2.0s |  |
| 209 | `avm1_pen_rounding` | 109 | 1.9s |  |
| 210 | `avm1_pixelbounds_dynamic_child` | 1 | 1.6s |  |
| 211 | `avm1_place_occupied_depth_swf5` | 6 | 1.7s |  |
| 212 | `avm1_placed_drawing_color` | 1 | 1.9s |  |
| 213 | `avm1_placed_onconstruct_inherited` | 6 | 1.8s |  |
| 214 | `avm1_po3_cm_alpha_bias_edge` | 0 | 1.6s |  |
| 215 | `avm1_po3_cm_folded_clear` | 1 | 1.7s |  |
| 216 | `avm1_po3_cm_live_under_cxform` | 0 | 1.6s |  |
| 217 | `avm1_po3_color_matrix_live` | 0 | 1.3s |  |
| 218 | `avm1_po3_color_matrix_live_clear` | 1 | 1.3s |  |
| 219 | `avm1_po3_color_matrix_live_nested` | 0 | 1.2s |  |
| 220 | `avm1_product_launch` | 13 | 1.2s |  |
| 221 | `avm1_remove_place_clip_actions` | 55 | 27.1s |  |
| 222 | `avm1_remove_place_rename_pending_unload` | 32 | 1.9s |  |
| 223 | `avm1_remove_same_name_other_parent` | 4 | 1.5s |  |
| 224 | `avm1_remove_unload_finalize_overflow` | 4 | 4.0s |  |
| 225 | `avm1_removed_clip_dprops_gc` | 14 | 1.5s |  |
| 226 | `avm1_replace_sprite_keeps_clip` | 36 | 2.0s |  |
| 227 | `avm1_resolve_dotted_getvariable` | 13 | 1.3s |  |
| 228 | `avm1_rewind_instance_numbers_button` | 1 | 26.3s |  |
| 229 | `avm1_rewind_instance_numbers_button_control` | 1 | 1.3s |  |
| 230 | `avm1_rewind_instance_numbers_sprite` | 1 | 0.2s |  |
| 231 | `avm1_rewind_instance_numbers_sprite_control` | 1 | 0.2s |  |
| 232 | `avm1_rewind_instance_numbers_text` | 1 | 0.2s |  |
| 233 | `avm1_rewind_instance_numbers_text_control` | 1 | 0.2s |  |
| 234 | `avm1_rewind_ratio_instance_number` | 15 | 1.6s |  |
| 235 | `avm1_root_identity_and_playhead` | 3 | 23.4s |  |
| 236 | `avm1_root_onload_child_order` | 11 | 1.7s |  |
| 237 | `avm1_root_onload_proto` | 7 | 1.5s |  |
| 238 | `avm1_rotation_matrix_fixed` | 7 | 1.4s |  |
| 239 | `avm1_runtime_filters` | 3 | 1.8s |  |
| 240 | `avm1_runtime_filters_cm_bitmap` | 5 | 1.5s |  |
| 241 | `avm1_selfgoto_current_frame_opcode` | 8 | 23.8s |  |
| 242 | `avm1_set_new_text_format_color` | 4 | 1.4s |  |
| 243 | `avm1_set_new_text_format_instance` | 5 | 1.3s |  |
| 244 | `avm1_set_new_text_format_paragraph` | 12 | 1.7s |  |
| 245 | `avm1_set_new_text_format_render` | 5 | 1.4s |  |
| 246 | `avm1_set_new_text_format_size` | 5 | 1.3s |  |
| 247 | `avm1_sprite_goto_script_overflow` | 65 | 1.8s |  |
| 248 | `avm1_string_targets_swf6` | 107 | 2.7s |  |
| 249 | `avm1_string_targets_swf8` | 107 | 0.4s |  |
| 250 | `avm1_stroke_hinting_caps` | 1 | 1.5s |  |
| 251 | `avm1_stroke_join_cap_snap` | 0 | 4.0s |  |
| 252 | `avm1_stroke_noscale_signed` | 0 | 1.6s |  |
| 253 | `avm1_stroke_pixel_snap` | 1 | 1.2s |  |
| 254 | `avm1_stroke_pixel_snap_matrix` | 0 | 1.4s |  |
| 255 | `avm1_stroke_seam_caps` | 1 | 1.2s |  |
| 256 | `avm1_stroke_style_id_order` | 1 | 18.6s |  |
| 257 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 19.1s |  |
| 258 | `avm1_swf4_scale` | 56 | 1.3s |  |
| 259 | `avm1_swf5_string_bytes` | 72 | 19.1s |  |
| 260 | `avm1_swf6_case_insensitive_builtins` | 42 | 1.2s |  |
| 261 | `avm1_swf7_case_sensitive_builtins` | 40 | 0.4s |  |
| 262 | `avm1_tabindex_child_null` | 3 | 1.0s |  |
| 263 | `avm1_tabindex_clip_button_v6` | 28 | 1.1s |  |
| 264 | `avm1_tabindex_clip_button_v8` | 28 | 1.0s |  |
| 265 | `avm1_tabindex_fn2_root_raw` | 4 | 1.0s |  |
| 266 | `avm1_tabindex_fresh_child_coerce` | 4 | 1.4s |  |
| 267 | `avm1_tabindex_mtasc_class_main` | 6 | 1.1s |  |
| 268 | `avm1_tabindex_read_first_coerce` | 5 | 1.0s |  |
| 269 | `avm1_tabindex_textfield_v6` | 13 | 1.3s |  |
| 270 | `avm1_tabindex_textfield_v8` | 13 | 0.4s |  |
| 271 | `avm1_target_path_rules` | 126 | 2.0s |  |
| 272 | `avm1_textfield_attached_depth_order` | 1 | 1.8s |  |
| 273 | `avm1_textfield_ctor_shadow_swf6` | 2 | 1.7s |  |
| 274 | `avm1_textfield_ctor_shadow_swf7` | 2 | 0.5s |  |
| 275 | `avm1_textfield_delete_native_v6` | 40 | 1.7s |  |
| 276 | `avm1_textfield_delete_native_v8` | 40 | 0.5s |  |
| 277 | `avm1_textfield_layout_v6` | 44 | 29.7s |  |
| 278 | `avm1_textfield_layout_v7` | 44 | 0.6s |  |
| 279 | `avm1_textfield_layout_v8` | 44 | 1.8s |  |
| 280 | `avm1_textfield_restrict_empty_v10` | 31 | 1.7s |  |
| 281 | `avm1_textfield_restrict_empty_v6` | 31 | 0.5s |  |
| 282 | `avm1_textfield_restrict_empty_v8` | 31 | 0.5s |  |
| 283 | `avm1_textfield_restrict_empty_v9` | 31 | 0.5s |  |
| 284 | `avm1_textfield_scripted_edits_render` | 21 | 1.8s |  |
| 285 | `avm1_textfield_x_bounds_offset` | 10 | 1.6s |  |
| 286 | `avm1_textsnapshot_runs` | 71 | 2.0s |  |
| 287 | `avm1_thick_stroke` | 9 | 1.9s |  |
| 288 | `avm1_timeline_selfgoto_child_replace` | 27 | 28.9s |  |
| 289 | `avm1_timer_clock_model` | 12 | 27.8s |  |
| 290 | `avm1_timer_function_form_activation` | 3 | 27.0s |  |
| 291 | `avm1_timer_late_frame_check` | 29 | 27.6s |  |
| 292 | `avm1_timer_method_form` | 6 | 1.4s |  |
| 293 | `avm1_timer_native_method_play` | 3 | 1.4s |  |
| 294 | `avm1_timer_overflow` | 10 | 2.0s |  |
| 295 | `avm1_timer_root_goto_stopped_gs` | 3 | 1.4s |  |
| 296 | `avm1_timer_root_goto_stopped_nf` | 3 | 1.2s |  |
| 297 | `avm1_two_frame_loop_rate` | 12 | 27.0s |  |
| 298 | `avm1_two_loads_swf6` | 5 | 27.2s |  |
| 299 | `avm1_two_loads_swf7` | 5 | 0.4s |  |
| 300 | `avm1_two_loads_swf8` | 3 | 0.4s |  |
| 301 | `avm1_type2_mc_receiver_dispatch` | 7 | 1.5s |  |
| 302 | `avm1_version_gating_observers_swf5` | 185 | 6.0s |  |
| 303 | `avm1_version_gating_observers_swf6` | 185 | 0.6s |  |
| 304 | `avm1_version_gating_observers_swf7` | 185 | 0.6s |  |
| 305 | `avm1_version_gating_presence_swf10` | 208 | 17.8s |  |
| 306 | `avm1_version_gating_presence_swf5` | 208 | 5.9s |  |
| 307 | `avm1_version_gating_presence_swf6` | 208 | 18.6s |  |
| 308 | `avm1_version_gating_presence_swf7` | 208 | 1.2s |  |
| 309 | `avm1_version_gating_presence_swf8` | 208 | 1.2s |  |
| 310 | `avm1_version_gating_writes_swf6` | 27 | 1.4s |  |
| 311 | `avm1_version_gating_writes_swf7` | 27 | 0.4s |  |
| 312 | `avm1_version_gating_writes_swf8` | 27 | 0.4s |  |
| 313 | `avm1_version_gating_writes_swf9` | 27 | 0.4s |  |
| 314 | `avm1_watch_long_name` | 9 | 1.2s |  |
| 315 | `avm1_watch_overflow` | 2 | 2.0s |  |
| 316 | `avm1_wrap_giveup_mixed_runs` | 2 | 1.2s |  |
| 317 | `avm1_xml_first_action_proto` | 2 | 1.1s |  |
| 318 | `avm1_xmlnode_first_action_proto` | 2 | 1.1s |  |
| 319 | `avm1_xscale_double_readback` | 8 | 1.3s |  |
| 320 | `avm2_activation_vtable_bounded` | 5 | 60.2s |  |
| 321 | `avm2_agi_shell` | 6 | 2.4s |  |
| 322 | `avm2_applyfilter_bevel_sample` | 441 | 15.6s |  |
| 323 | `avm2_applyfilter_glow_kernels` | 23 | 2.8s |  |
| 324 | `avm2_applyfilter_gradient_opaque` | 26 | 3.8s |  |
| 325 | `avm2_array_growth_bounded` | 5 | 48.6s |  |
| 326 | `avm2_autosize_center_tie` | 1 | 2.7s |  |
| 327 | `avm2_avm1_child_goto` | 79 | 2.7s |  |
| 328 | `avm2_avm1_child_unload` | 230 | 2.9s |  |
| 329 | `avm2_bitmap_keep` | 2 | 3.0s |  |
| 330 | `avm2_bitmap_objects_high` | 1 | 2.6s |  |
| 331 | `avm2_bitmap_objects_low` | 1 | 32.2s |  |
| 332 | `avm2_bitmap_paint_snap` | 1 | 2.4s |  |
| 333 | `avm2_bitmap_points` | 64 | 3.1s |  |
| 334 | `avm2_bitmapdata_draw_edittext_box` | 5 | 2.4s |  |
| 335 | `avm2_bitmapdata_draw_filtered` | 13 | 2.5s |  |
| 336 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 3.2s |  |
| 337 | `avm2_bitmapdata_draw_textfield` | 5 | 2.8s |  |
| 338 | `avm2_bitmapdata_palettemap_index` | 5 | 2.5s |  |
| 339 | `avm2_blend_alpha` | 110 | 2.4s |  |
| 340 | `avm2_blend_transparent_ends` | 88 | 2.4s |  |
| 341 | `avm2_callproplex_this` | 3 | 2.2s |  |
| 342 | `avm2_child_simplebutton` | 10 | 2.7s |  |
| 343 | `avm2_concat_identity` | 11 | 49.0s |  |
| 344 | `avm2_contextmenu_stub` | 4 | 3.2s |  |
| 345 | `avm2_cubic_split` | 0 | 2.8s |  |
| 346 | `avm2_curve_split` | 0 | 2.5s |  |
| 347 | `avm2_date_clock_changes` | 19 | 4.4s |  |
| 348 | `avm2_definetext_matrix` | 0 | 2.5s |  |
| 349 | `avm2_displacement_modes` | 1 | 37.0s |  |
| 350 | `avm2_display_followups` | 48 | 2.7s |  |
| 351 | `avm2_draw_triangles_bounds` | 9 | 3.2s |  |
| 352 | `avm2_drawapi_stroke_snap` | 1 | 2.6s |  |
| 353 | `avm2_e4x_parse_bounded` | 18 | 3.4s |  |
| 354 | `avm2_edittext_placed_cxform` | 0 | 2.5s |  |
| 355 | `avm2_edittext_selection_cxform` | 2 | 3.2s |  |
| 356 | `avm2_embed_bytearray` | 2 | 2.5s |  |
| 357 | `avm2_external_interface_unavailable` | 8 | 2.5s |  |
| 358 | `avm2_findprop_this_resolution` | 13 | 2.5s |  |
| 359 | `avm2_gc_dynprop_tombstone_purge` | 8 | 2.7s |  |
| 360 | `avm2_gc_string_concat_reclaim` | 10 | 3.2s |  |
| 361 | `avm2_gc_string_survives_collect` | 9 | 47.1s |  |
| 362 | `avm2_goto_catchup_scale` | 4 | 2.6s |  |
| 363 | `avm2_group_alpha_cab` | 0 | 2.4s |  |
| 364 | `avm2_group_alpha_filter_cm` | 0 | 2.3s |  |
| 365 | `avm2_group_alpha_layer_aadd` | 0 | 2.3s |  |
| 366 | `avm2_group_alpha_layer_inner` | 0 | 2.3s |  |
| 367 | `avm2_group_alpha_multiply` | 0 | 0.5s |  |
| 368 | `avm2_group_alpha_shadow_shape_a50` | 0 | 2.4s |  |
| 369 | `avm2_hole_ties` | 85 | 3.0s |  |
| 370 | `avm2_html_img_loadcount` | 39 | 2.5s |  |
| 371 | `avm2_json_roundtrip_bounded` | 13 | 3.2s |  |
| 372 | `avm2_layer_group_alpha` | 0 | 36.5s |  |
| 373 | `avm2_layer_group_alpha_high` | 0 | 2.7s |  |
| 374 | `avm2_layer_group_alpha_transparency` | 0 | 0.5s |  |
| 375 | `avm2_layer_group_erase` | 0 | 0.8s |  |
| 376 | `avm2_layer_group_erase_high` | 0 | 0.8s |  |
| 377 | `avm2_layer_group_filtered_child` | 0 | 2.4s |  |
| 378 | `avm2_layer_group_overlap_alpha` | 0 | 51.4s |  |
| 379 | `avm2_load_order` | 205 | 31.5s |  |
| 380 | `avm2_loader_stub` | 5 | 2.3s |  |
| 381 | `avm2_localconnection_domain` | 4 | 2.2s |  |
| 382 | `avm2_localconnection_from_complete` | 67 | 2.8s |  |
| 383 | `avm2_localconnection_no_listener` | 64 | 2.4s |  |
| 384 | `avm2_mask_removal_script` | 6 | 2.5s |  |
| 385 | `avm2_minified_bitmap_high` | 1 | 2.6s |  |
| 386 | `avm2_minified_bitmap_low` | 1 | 2.3s |  |
| 387 | `avm2_minified_bitmap_timeline_high` | 0 | 1.4s |  |
| 388 | `avm2_minified_bitmap_timeline_low` | 0 | 22.3s |  |
| 389 | `avm2_misc_rules` | 46 | 2.9s |  |
| 390 | `avm2_morph` | 8 | 2.3s |  |
| 391 | `avm2_netstream_events` | 92 | 2.9s |  |
| 392 | `avm2_parent_child_render` | 11 | 4.5s |  |
| 393 | `avm2_parent_child_static_text` | 12 | 2.6s |  |
| 394 | `avm2_parent_child_symbol_stride` | 6 | 3.6s |  |
| 395 | `avm2_parent_child_symbolclass_domain` | 12 | 2.5s |  |
| 396 | `avm2_pen_rounding` | 211 | 48.9s |  |
| 397 | `avm2_pixel_dissolve_order` | 119 | 2.4s |  |
| 398 | `avm2_pixelbounds_offlist` | 13 | 2.3s |  |
| 399 | `avm2_reflect_trait_hooks` | 30 | 2.6s |  |
| 400 | `avm2_rotation3d` | 48 | 2.8s |  |
| 401 | `avm2_sharedobject_flushstatus` | 4 | 2.3s |  |
| 402 | `avm2_simplebutton_click` | 2 | 2.6s |  |
| 403 | `avm2_slot_default_template` | 34 | 2.6s |  |
| 404 | `avm2_sort_int_atoms` | 67 | 2.8s |  |
| 405 | `avm2_sort_int_atoms_32bit` | 67 | 2.8s |  |
| 406 | `avm2_sound_bytes_and_group_format` | 27 | 2.9s |  |
| 407 | `avm2_static_and_store_slots` | 14 | 2.5s |  |
| 408 | `avm2_static_text` | 6 | 2.4s |  |
| 409 | `avm2_strbuf_stale_prefix` | 21 | 2.4s |  |
| 410 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 2.7s |  |
| 411 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 2.6s |  |
| 412 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 2.7s |  |
| 413 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 0.7s |  |
| 414 | `avm2_stroke_curve_scale_s1s4` | 17 | 57.9s |  |
| 415 | `avm2_stroke_translucent_round` | 1 | 2.5s |  |
| 416 | `avm2_textfield_default_after_edit_v11` | 26 | 2.5s |  |
| 417 | `avm2_textfield_default_after_edit_v9` | 26 | 0.7s |  |
| 418 | `avm2_textfield_edit_selection_v14` | 38 | 2.5s |  |
| 419 | `avm2_textfield_edit_selection_v15` | 38 | 0.7s |  |
| 420 | `avm2_textfield_replace_caret_v10` | 13 | 2.6s |  |
| 421 | `avm2_textfield_replace_caret_v11` | 13 | 0.7s |  |
| 422 | `avm2_textfield_replace_selection_v10` | 14 | 2.5s |  |
| 423 | `avm2_textfield_replace_selection_v38` | 14 | 0.7s |  |
| 424 | `avm2_textfield_script_edits` | 21 | 3.3s |  |
| 425 | `avm2_textline_recreate_reset` | 2 | 2.4s |  |
| 426 | `avm2_thick_curve_paint` | 0 | 2.6s |  |
| 427 | `avm2_thick_stroke_hit` | 101 | 6.4s |  |
| 428 | `avm2_thick_stroke_paint` | 0 | 2.6s |  |
| 429 | `avm2_tight_quadratics` | 17 | 2.6s |  |
| 430 | `avm2_timeline_solid` | 6 | 3.6s |  |
| 431 | `avm2_timeline_stroke_gradient` | 9 | 4.4s |  |
| 432 | `avm2_timeline_text` | 4 | 3.5s |  |
| 433 | `avm2_timer_stack_trace` | 13 | 3.0s |  |
| 434 | `avm2_tolerant_verify_quarantine` | 2 | 2.8s |  |
| 435 | `avm2_turned_bitmap_high` | 41 | 3.6s |  |
| 436 | `avm2_turned_bitmap_low` | 41 | 45.6s |  |
| 437 | `avm2_turned_container` | 18 | 3.0s |  |
| 438 | `avm2_turned_layers_high` | 10 | 7.5s |  |
| 439 | `avm2_turned_layers_low` | 3 | 7.3s |  |
| 440 | `avm2_turned_more_high` | 44 | 3.5s |  |
| 441 | `avm2_turned_more_low` | 40 | 3.2s |  |
| 442 | `avm2_turned_paint` | 0 | 3.0s |  |
| 443 | `avm2_turned_query` | 86 | 3.0s |  |
| 444 | `avm2_turned_text` | 10 | 3.6s |  |
| 445 | `avm2_turned_vary_high` | 19 | 3.3s |  |
| 446 | `avm2_turned_vary_low` | 13 | 3.2s |  |
| 447 | `avm2_typed_nulls` | 38 | 3.3s |  |
| 448 | `avm2_typed_value_ops` | 30 | 3.0s |  |
| 449 | `avm2_weak_dictionary_keys` | 120 | 45.6s |  |
| 450 | `avm2_weak_key_cycles` | 45 | 2.1s |  |
| 451 | `avm2_weak_key_kinds` | 311 | 2.2s |  |
| 452 | `bitmap_pool_layer_cap` | 1 | 1.6s |  |
| 453 | `broadcast_cross_swf_version` | 4 | 1.3s |  |
| 454 | `broadcast_type1_args` | 14 | 1.1s |  |
| 455 | `coerce_cross_swf_version` | 7 | 1.1s |  |
| 456 | `coerce_recursion_guard` | 1 | 1.0s |  |
| 457 | `coerce_type1_args` | 9 | 1.1s |  |
| 458 | `convertfloat_type1_this` | 3 | 1.1s |  |
| 459 | `ctor_before_first_call_locals` | 5 | 1.1s |  |
| 460 | `ei_closure_scope_order` | 7 | 1.2s |  |
| 461 | `ei_cross_swf_version` | 2 | 1.1s |  |
| 462 | `ei_mc_this_receiver` | 5 | 1.1s |  |
| 463 | `ei_type1_args` | 7 | 1.0s |  |
| 464 | `enterframe_type1_args` | 8 | 21.5s |  |
| 465 | `fn_call_builtin_type1_args` | 10 | 1.0s |  |
| 466 | `fn_call_type1_args` | 7 | 1.2s |  |
| 467 | `fn_empty_method_type1_args` | 10 | 1.2s |  |
| 468 | `group_alpha_cab` | 0 | 1.3s |  |
| 469 | `group_alpha_filter_cm` | 0 | 1.2s |  |
| 470 | `group_alpha_layer_aadd` | 0 | 1.2s |  |
| 471 | `group_alpha_layer_inner` | 0 | 1.2s |  |
| 472 | `group_alpha_multiply` | 0 | 0.3s |  |
| 473 | `group_alpha_shadow_shape_a50` | 0 | 1.2s |  |
| 474 | `layer_group_alpha_transparency` | 0 | 0.3s |  |
| 475 | `layer_group_filtered_child` | 0 | 1.7s |  |
| 476 | `layer_group_in_add_alpha` | 0 | 27.8s |  |
| 477 | `layer_group_overlap_alpha` | 0 | 1.3s |  |
| 478 | `layer_group_overlap_erase` | 0 | 0.5s |  |
| 479 | `lc_method_type1_args` | 7 | 1.2s |  |
| 480 | `lc_onstatus_type1_args` | 3 | 1.3s |  |
| 481 | `lowq_avm2_text` | 1 | 49.6s |  |
| 482 | `lowq_cap_probe` | 1 | 2.5s |  |
| 483 | `lowq_cubics_probe` | 1 | 47.4s |  |
| 484 | `lowq_curve_probe` | 1 | 2.4s |  |
| 485 | `lowq_fill_edges` | 0 | 1.2s |  |
| 486 | `lowq_flat_probe` | 1 | 2.4s |  |
| 487 | `lowq_glyph_probe_df2` | 0 | 1.6s |  |
| 488 | `lowq_glyph_probe_df3` | 0 | 1.3s |  |
| 489 | `lowq_gradient_orient_probe` | 0 | 1.4s |  |
| 490 | `lowq_join_probe` | 1 | 2.4s |  |
| 491 | `lowq_joins2_probe` | 1 | 2.4s |  |
| 492 | `lowq_limits_probe` | 1 | 2.5s |  |
| 493 | `lowq_pen_ties` | 0 | 1.5s |  |
| 494 | `lowq_sample_point_probe` | 0 | 1.3s |  |
| 495 | `lowq_scrollrect_crop` | 1 | 22.8s |  |
| 496 | `lowq_square_miter_probe` | 1 | 2.5s |  |
| 497 | `lowq_static_text` | 0 | 1.5s |  |
| 498 | `lowq_stroke_probe` | 0 | 1.6s |  |
| 499 | `lowq_thick_curves_probe` | 1 | 2.4s |  |
| 500 | `lowq_thin_bends_probe` | 1 | 47.7s |  |
| 501 | `lowq_thin_curve_probe` | 1 | 1.9s |  |
| 502 | `lowq_tsnap_tie_probe` | 0 | 20.8s |  |
| 503 | `lowq_turnback_probe` | 1 | 1.8s |  |
| 504 | `lv_cross_swf_version` | 5 | 20.7s |  |
| 505 | `lv_ondata_type1_args` | 3 | 20.4s |  |
| 506 | `mask_nested_intersect` | 1 | 1.0s |  |
| 507 | `mask_sibling_union` | 1 | 1.0s |  |
| 508 | `mc_event_cross_swf_version` | 4 | 1.0s |  |
| 509 | `mc_event_type1_args` | 3 | 0.9s |  |
| 510 | `mc_method_v5_caller_gate` | 4 | 1.0s |  |
| 511 | `mc_resolve_type1_args` | 6 | 1.0s |  |
| 512 | `method_type1_args` | 10 | 1.0s |  |
| 513 | `nc_onstatus_closure` | 2 | 1.1s |  |
| 514 | `nc_onstatus_type1_args` | 3 | 1.0s |  |
| 515 | `onconstruct_cross_swf_version` | 4 | 1.0s |  |
| 516 | `onconstruct_type1_args` | 6 | 1.0s |  |
| 517 | `onload_type1_args` | 7 | 22.9s |  |
| 518 | `onunload_type1_args` | 6 | 1.3s |  |
| 519 | `onunload_type1_local_frame` | 2 | 1.2s |  |
| 520 | `resolve_type1_args` | 13 | 1.4s |  |
| 521 | `root_enterframe_cross_swf_version` | 3 | 23.4s |  |
| 522 | `sort_comparator_captured_scope` | 2 | 1.3s |  |
| 523 | `sort_comparator_type1_args` | 5 | 1.2s |  |
| 524 | `string_prim_method_type1_args` | 19 | 1.5s |  |
| 525 | `timer_cross_swf_version` | 3 | 23.6s |  |
| 526 | `timer_type1_args` | 14 | 23.4s |  |
| 527 | `watch_cross_swf_version` | 6 | 1.6s |  |
| 528 | `watch_mc_reentrant_setmember` | 3 | 0.3s |  |
| 529 | `watch_mc_type1_args` | 7 | 1.3s |  |
| 530 | `watch_setmember_type1_args` | 7 | 1.2s |  |
| 531 | `watch_timeline_named_params` | 4 | 1.2s |  |
| 532 | `watch_timeline_reentrant` | 3 | 1.2s |  |
| 533 | `xml_onload_type1_args` | 3 | 1.3s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**2 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `avm2_graphics_runtime` | 85.7% | 6 | 7 | 1 |  |
| 2 | `avm2_timeline_gradients` | 85.7% | 6 | 7 | 1 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**2 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `avm2_graphics_runtime` | 85.7% | 6/7 | 7 | 7 |  |
| 2 | `avm2_timeline_gradients` | 85.7% | 6/7 | 7 | 7 |  |
