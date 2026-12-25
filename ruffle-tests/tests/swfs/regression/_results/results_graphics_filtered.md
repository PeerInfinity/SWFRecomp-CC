# Ruffle Test Results (Filtered)

**Date**: 2026-12-25 13:22 UTC

**Git SHA**: `cfe44c85ab`

**Run Duration**: 44m 3s

**Filtered**: 0 tests ignored out of 569 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 569 |
| Passing | **568** (99.8%) |
| Failing | 1 |
| Total expected lines | 18273 |
| Matching lines | 18257 (99.9%) |
| Mismatched lines | 16 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**568 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `array_element_type1_args` | 7 | 1.8s |  |
| 2 | `array_method_type1_args` | 7 | 1.6s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 5.7s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 1.8s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 1.8s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 1.8s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 1.8s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 1.9s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 1.8s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 1.8s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 1.7s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 1.5s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 1.7s |  |
| 14 | `avm1_array_native_own_method` | 8 | 1.6s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 1.7s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 1.4s |  |
| 17 | `avm1_attach_bitmap_high` | 1 | 2.5s |  |
| 18 | `avm1_attach_bitmap_low` | 1 | 25.4s |  |
| 19 | `avm1_attach_clipevent_enterframe` | 11 | 1.9s |  |
| 20 | `avm1_attach_from_stopped_root_enterframe` | 13 | 2.7s |  |
| 21 | `avm1_attach_timeline_frame_order` | 82 | 2.9s |  |
| 22 | `avm1_attached_clip_button_click` | 13 | 2.6s |  |
| 23 | `avm1_attached_clip_color` | 2 | 6.7s |  |
| 24 | `avm1_attached_clip_goto_play` | 14 | 2.8s |  |
| 25 | `avm1_attached_clip_goto_play_nonroot` | 14 | 2.3s |  |
| 26 | `avm1_attached_clip_hidden_capture` | 6 | 2.8s |  |
| 27 | `avm1_attached_clip_holder_render` | 1 | 2.3s |  |
| 28 | `avm1_attached_clip_natural_timeline` | 34 | 2.9s |  |
| 29 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 2.3s |  |
| 30 | `avm1_attached_clip_samename_child` | 32 | 2.8s |  |
| 31 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 2.6s |  |
| 32 | `avm1_attached_clip_selfgoto_trace` | 14 | 3.0s |  |
| 33 | `avm1_attached_clip_tagorder` | 34 | 2.3s |  |
| 34 | `avm1_attached_clip_tagorder_nonroot` | 34 | 2.1s |  |
| 35 | `avm1_attached_clip_tagorder_po3` | 34 | 2.3s |  |
| 36 | `avm1_attached_clip_tagorder_ratio` | 34 | 2.2s |  |
| 37 | `avm1_attached_clip_timeline_child_parent` | 6 | 2.5s |  |
| 38 | `avm1_attached_one_frame_enterframe` | 21 | 2.6s |  |
| 39 | `avm1_bare_depth_methods_v7_gate` | 6 | 1.9s |  |
| 40 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 1.7s |  |
| 41 | `avm1_bare_mc_method_scope` | 19 | 2.1s |  |
| 42 | `avm1_bitmap_keep` | 2 | 7.2s |  |
| 43 | `avm1_bitmap_nearest_tie_stage` | 1 | 2.0s |  |
| 44 | `avm1_bitmapdata_draw_child_color` | 5 | 2.0s |  |
| 45 | `avm1_bitmapdata_draw_edittext` | 3 | 1.9s |  |
| 46 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 2.0s |  |
| 47 | `avm1_blur_edges_q1` | 77 | 10.3s |  |
| 48 | `avm1_blur_edges_q2` | 77 | 10.2s |  |
| 49 | `avm1_blur_no_pass_and_edges` | 13 | 2.4s |  |
| 50 | `avm1_browser_eager_init` | 10 | 2.2s |  |
| 51 | `avm1_browser_gated_color` | 3 | 1.8s |  |
| 52 | `avm1_browser_gated_depth` | 7 | 1.8s |  |
| 53 | `avm1_browser_gated_textfield` | 7 | 1.8s |  |
| 54 | `avm1_browser_parked_frame` | 7 | 2.2s |  |
| 55 | `avm1_button_members_swf6` | 35 | 2.0s |  |
| 56 | `avm1_button_members_swf7` | 35 | 1.6s |  |
| 57 | `avm1_button_members_swf8` | 35 | 1.8s |  |
| 58 | `avm1_button_members_swf9` | 35 | 2.8s |  |
| 59 | `avm1_button_pick_order` | 9 | 3.7s |  |
| 60 | `avm1_button_rewind_hitonly` | 1 | 2.5s |  |
| 61 | `avm1_button_rewind_hitonly_control` | 1 | 2.5s |  |
| 62 | `avm1_button_rewind_named` | 1 | 2.3s |  |
| 63 | `avm1_button_rewind_named_control` | 1 | 2.2s |  |
| 64 | `avm1_button_rewind_over` | 1 | 2.1s |  |
| 65 | `avm1_button_rewind_over_control` | 1 | 2.0s |  |
| 66 | `avm1_button_rewind_two` | 1 | 2.4s |  |
| 67 | `avm1_button_rewind_two_control` | 1 | 2.2s |  |
| 68 | `avm1_button_textfield_path_binding` | 4 | 4.2s |  |
| 69 | `avm1_child_shapes_high` | 1 | 7.1s |  |
| 70 | `avm1_child_shapes_low` | 1 | 5.2s |  |
| 71 | `avm1_child_timeline_advance` | 23 | 2.8s |  |
| 72 | `avm1_child_timeline_frame1_stop` | 7 | 2.5s |  |
| 73 | `avm1_child_timeline_holder_stop` | 26 | 2.5s |  |
| 74 | `avm1_child_timeline_loop` | 32 | 2.7s |  |
| 75 | `avm1_clip_state_reads` | 35 | 4.2s |  |
| 76 | `avm1_clipevent_root_goto_stopped` | 3 | 2.7s |  |
| 77 | `avm1_clone_depth_overflow` | 3 | 3.4s |  |
| 78 | `avm1_clone_depth_removed_reuse` | 4 | 2.5s |  |
| 79 | `avm1_closure_base_clip_root_frame` | 5 | 2.7s |  |
| 80 | `avm1_closure_method_scope` | 7 | 2.7s |  |
| 81 | `avm1_create_text_field_depth` | 9 | 2.7s |  |
| 82 | `avm1_cxform_override_overflow` | 2 | 7.1s |  |
| 83 | `avm1_date_casts_us_pacific` | 357 | 19.3s |  |
| 84 | `avm1_date_clock_changes` | 19 | 3.9s |  |
| 85 | `avm1_definetext_matrix` | 0 | 2.7s |  |
| 86 | `avm1_device_edittext_xscale` | 7 | 2.8s |  |
| 87 | `avm1_display_filter_growth_edge_scale` | 0 | 3.1s |  |
| 88 | `avm1_display_prop_coercion` | 36 | 2.8s |  |
| 89 | `avm1_drag_pick_up_again` | 7 | 3.0s |  |
| 90 | `avm1_drawapi_stroke_snap` | 1 | 3.0s |  |
| 91 | `avm1_drawing_stroke_scale` | 0 | 4.9s |  |
| 92 | `avm1_dynclip_color_transform` | 2 | 3.2s |  |
| 93 | `avm1_edittext_border_subpixel` | 1 | 2.7s |  |
| 94 | `avm1_edittext_cut_copy_selection` | 9 | 3.0s |  |
| 95 | `avm1_edittext_html_delete_runs` | 4 | 2.9s |  |
| 96 | `avm1_edittext_html_typed_runs` | 3 | 2.1s |  |
| 97 | `avm1_edittext_maxchars_clips_insertion` | 4 | 1.8s |  |
| 98 | `avm1_edittext_path_variable_same_frame` | 11 | 2.1s |  |
| 99 | `avm1_edittext_path_variable_scope` | 10 | 2.0s |  |
| 100 | `avm1_edittext_placed_cxform` | 0 | 1.9s |  |
| 101 | `avm1_edittext_placed_cxform_script` | 3 | 1.8s |  |
| 102 | `avm1_edittext_restrict_onchanged` | 6 | 1.8s |  |
| 103 | `avm1_edittext_rotated_borders` | 0 | 1.9s |  |
| 104 | `avm1_edittext_rotated_color` | 0 | 1.8s |  |
| 105 | `avm1_edittext_rotated_glyphs` | 0 | 1.9s |  |
| 106 | `avm1_edittext_rotated_paragraph` | 0 | 2.0s |  |
| 107 | `avm1_edittext_scaled_glyphs` | 0 | 1.8s |  |
| 108 | `avm1_edittext_tab_render` | 1 | 2.1s |  |
| 109 | `avm1_edittext_tabstops_metric` | 9 | 2.1s |  |
| 110 | `avm1_edittext_wordwrap_render` | 5 | 2.2s |  |
| 111 | `avm1_embed_mixed_style_v15` | 17 | 2.3s |  |
| 112 | `avm1_embed_mixed_style_v8` | 17 | 2.0s |  |
| 113 | `avm1_embed_smalltext_textwidth_v6` | 87 | 7.7s |  |
| 114 | `avm1_empty_clip_drawing_depth_order` | 1 | 2.2s |  |
| 115 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 3.0s |  |
| 116 | `avm1_enterframe_root_goto_opcode` | 7 | 2.6s |  |
| 117 | `avm1_enterframe_root_nextframe` | 22 | 2.9s |  |
| 118 | `avm1_enterframe_sprite_nextframe` | 16 | 2.9s |  |
| 119 | `avm1_eval_path_primitive` | 36 | 2.6s |  |
| 120 | `avm1_exec_order_attached_selfremove` | 18 | 3.2s |  |
| 121 | `avm1_exec_order_dynamic_eligible` | 35 | 3.0s |  |
| 122 | `avm1_exec_order_sibling_interleave` | 38 | 3.1s |  |
| 123 | `avm1_filter_list_overflow` | 2 | 3.2s |  |
| 124 | `avm1_flash_misc_capture` | 19 | 3.2s |  |
| 125 | `avm1_func2_param_register_oob` | 4 | 2.4s |  |
| 126 | `avm1_gnash_flash_probes` | 63 | 3.2s |  |
| 127 | `avm1_gnash_flash_probes_v5` | 77 | 2.2s |  |
| 128 | `avm1_gnash_flash_probes_v6` | 63 | 2.2s |  |
| 129 | `avm1_goto_backward_enterframe_once` | 22 | 2.6s |  |
| 130 | `avm1_goto_current_frame_clip` | 23 | 3.3s |  |
| 131 | `avm1_goto_current_frame_root` | 22 | 2.8s |  |
| 132 | `avm1_goto_skipped_init_call` | 6 | 2.9s |  |
| 133 | `avm1_goto_skipped_init_script` | 5 | 2.7s |  |
| 134 | `avm1_goto_skipped_init_timer` | 6 | 2.9s |  |
| 135 | `avm1_goto_target_child_order_gotoscript` | 6 | 2.8s |  |
| 136 | `avm1_goto_target_child_order_interval` | 7 | 2.7s |  |
| 137 | `avm1_goto_target_child_order_normal` | 5 | 2.7s |  |
| 138 | `avm1_hairline_scaled_instances` | 1 | 2.8s |  |
| 139 | `avm1_hitarea_claim` | 17 | 3.0s |  |
| 140 | `avm1_hittest_drawing_edge_rule` | 140 | 3.1s |  |
| 141 | `avm1_hittest_hairline` | 28 | 3.0s |  |
| 142 | `avm1_hittest_shape_stale_matrix` | 28 | 3.1s |  |
| 143 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 2.8s |  |
| 144 | `avm1_hittest_strokes` | 292 | 24.1s |  |
| 145 | `avm1_holder_drawing_under_children` | 1 | 2.8s |  |
| 146 | `avm1_inherited_button_handlers` | 22 | 3.0s |  |
| 147 | `avm1_init_first_proto_read_v6` | 8 | 2.6s |  |
| 148 | `avm1_init_first_proto_read_v7` | 8 | 2.2s |  |
| 149 | `avm1_init_first_proto_read_v8` | 8 | 2.2s |  |
| 150 | `avm1_jpeg3_alpha_bitmap` | 0 | 2.6s |  |
| 151 | `avm1_key_isdown_protected` | 8 | 2.6s |  |
| 152 | `avm1_lines_in_open_fill` | 1 | 2.8s |  |
| 153 | `avm1_list_growth_queued_constructor` | 23 | 2.4s |  |
| 154 | `avm1_loaded_bare_goto` | 17 | 2.5s |  |
| 155 | `avm1_loaded_bare_goto_seq` | 4 | 2.4s |  |
| 156 | `avm1_loaded_goto_play_deferred` | 31 | 2.4s |  |
| 157 | `avm1_loaded_image_high` | 2 | 3.7s |  |
| 158 | `avm1_loaded_image_low` | 2 | 30.8s |  |
| 159 | `avm1_loaded_movie_buttons` | 27 | 2.0s |  |
| 160 | `avm1_loaded_movie_input` | 47 | 1.9s |  |
| 161 | `avm1_loaded_movie_keys` | 16 | 1.9s |  |
| 162 | `avm1_loaded_movie_outer_goto` | 49 | 2.9s |  |
| 163 | `avm1_loaded_order_create_vs_load` | 33 | 2.4s |  |
| 164 | `avm1_loaded_shell_consumers_seq` | 12 | 2.2s |  |
| 165 | `avm1_loaded_shell_root_lookup` | 4 | 2.1s |  |
| 166 | `avm1_loaded_timeline_holder` | 7 | 2.1s |  |
| 167 | `avm1_loaded_unload_deferred` | 5 | 2.1s |  |
| 168 | `avm1_loadvars_ondata_overflow` | 23 | 2.1s |  |
| 169 | `avm1_loadvars_root_goto` | 8 | 1.9s |  |
| 170 | `avm1_loadvars_root_goto_last_frame` | 8 | 1.8s |  |
| 171 | `avm1_long_text_layout` | 2 | 2.0s |  |
| 172 | `avm1_many_chars_registry` | 4 | 2.4s |  |
| 173 | `avm1_many_defs_registry` | 13 | 3.5s |  |
| 174 | `avm1_many_functions_registry` | 3 | 9.3s |  |
| 175 | `avm1_mask_edges_high` | 1 | 5.5s |  |
| 176 | `avm1_mc_button_unified_pick` | 21 | 2.2s |  |
| 177 | `avm1_mc_resolve` | 5 | 1.9s |  |
| 178 | `avm1_mc_super_native_probe` | 18 | 2.1s |  |
| 179 | `avm1_mcl_holder_totalframes` | 5 | 2.1s |  |
| 180 | `avm1_mcl_load_tick` | 15 | 2.0s |  |
| 181 | `avm1_method_scope_swf5` | 18 | 1.9s |  |
| 182 | `avm1_method_scope_swf6` | 21 | 1.9s |  |
| 183 | `avm1_method_scope_swf7` | 21 | 1.6s |  |
| 184 | `avm1_method_scope_swf8` | 21 | 1.6s |  |
| 185 | `avm1_minified_bitmap_timeline_high` | 0 | 2.3s |  |
| 186 | `avm1_morph_instances_ratio` | 2 | 2.0s |  |
| 187 | `avm1_native_identity_probe_swf5` | 43 | 2.0s |  |
| 188 | `avm1_native_identity_probe_swf6` | 43 | 1.6s |  |
| 189 | `avm1_native_identity_probe_swf7` | 43 | 1.6s |  |
| 190 | `avm1_native_identity_probe_swf8` | 43 | 1.6s |  |
| 191 | `avm1_native_identity_v6root_v8child` | 92 | 5.6s |  |
| 192 | `avm1_native_identity_v8` | 46 | 4.4s |  |
| 193 | `avm1_native_identity_v8root_v6child` | 92 | 2.8s |  |
| 194 | `avm1_native_instance_layout` | 12 | 1.9s |  |
| 195 | `avm1_native_instances_v15` | 22 | 2.7s |  |
| 196 | `avm1_native_instances_v6` | 22 | 1.7s |  |
| 197 | `avm1_native_instances_v8` | 22 | 1.7s |  |
| 198 | `avm1_native_residue_probe_swf5` | 24 | 1.9s |  |
| 199 | `avm1_native_residue_probe_swf6` | 24 | 1.6s |  |
| 200 | `avm1_native_residue_probe_swf8` | 24 | 1.6s |  |
| 201 | `avm1_native_script_v6child_v6root` | 31 | 2.3s |  |
| 202 | `avm1_native_script_v6child_v8root` | 31 | 1.6s |  |
| 203 | `avm1_native_script_v8child_v6root` | 31 | 2.0s |  |
| 204 | `avm1_native_script_v8child_v8root` | 31 | 1.6s |  |
| 205 | `avm1_nested_child_swapdepths_remove` | 8 | 1.9s |  |
| 206 | `avm1_nested_po3_filters` | 12 | 2.6s |  |
| 207 | `avm1_netstream_seek` | 27 | 2.0s |  |
| 208 | `avm1_onunload_setvar_scope` | 5 | 2.0s |  |
| 209 | `avm1_parent_as3_child_payload` | 2 | 2.0s |  |
| 210 | `avm1_parent_child_bitmap` | 5 | 3.0s |  |
| 211 | `avm1_parent_child_bitmap_fill` | 3 | 7.2s |  |
| 212 | `avm1_parent_child_modify_place` | 5 | 2.8s |  |
| 213 | `avm1_parent_child_morph` | 8 | 2.9s |  |
| 214 | `avm1_parent_child_render` | 7 | 3.0s |  |
| 215 | `avm1_parent_child_sprite_meta` | 8 | 3.0s |  |
| 216 | `avm1_parent_child_text` | 8 | 3.0s |  |
| 217 | `avm1_pen_rounding` | 109 | 3.0s |  |
| 218 | `avm1_pixelbounds_dynamic_child` | 1 | 2.7s |  |
| 219 | `avm1_place_occupied_depth_swf5` | 6 | 2.7s |  |
| 220 | `avm1_placed_drawing_color` | 1 | 3.5s |  |
| 221 | `avm1_placed_onconstruct_inherited` | 6 | 2.8s |  |
| 222 | `avm1_po3_cm_alpha_bias_edge` | 0 | 2.8s |  |
| 223 | `avm1_po3_cm_folded_clear` | 1 | 2.9s |  |
| 224 | `avm1_po3_cm_live_under_cxform` | 0 | 2.8s |  |
| 225 | `avm1_po3_color_matrix_live` | 0 | 2.8s |  |
| 226 | `avm1_po3_color_matrix_live_clear` | 1 | 2.7s |  |
| 227 | `avm1_po3_color_matrix_live_nested` | 0 | 2.7s |  |
| 228 | `avm1_product_launch` | 13 | 2.6s |  |
| 229 | `avm1_remove_place_clip_actions` | 55 | 2.8s |  |
| 230 | `avm1_remove_place_rename_pending_unload` | 32 | 2.3s |  |
| 231 | `avm1_remove_same_name_other_parent` | 4 | 1.9s |  |
| 232 | `avm1_remove_unload_finalize_overflow` | 4 | 3.7s |  |
| 233 | `avm1_removed_clip_dprops_gc` | 14 | 1.9s |  |
| 234 | `avm1_replace_sprite_keeps_clip` | 36 | 2.4s |  |
| 235 | `avm1_resolve_dotted_getvariable` | 13 | 1.8s |  |
| 236 | `avm1_rewind_instance_numbers_button` | 1 | 1.9s |  |
| 237 | `avm1_rewind_instance_numbers_button_control` | 1 | 1.8s |  |
| 238 | `avm1_rewind_instance_numbers_sprite` | 1 | 1.6s |  |
| 239 | `avm1_rewind_instance_numbers_sprite_control` | 1 | 1.5s |  |
| 240 | `avm1_rewind_instance_numbers_text` | 1 | 1.5s |  |
| 241 | `avm1_rewind_instance_numbers_text_control` | 1 | 1.5s |  |
| 242 | `avm1_rewind_ratio_instance_number` | 15 | 2.0s |  |
| 243 | `avm1_root_goto_enterframe` | 83 | 2.0s |  |
| 244 | `avm1_root_identity_and_playhead` | 3 | 1.9s |  |
| 245 | `avm1_root_nav_handler` | 130 | 2.1s |  |
| 246 | `avm1_root_nav_past_end` | 83 | 1.9s |  |
| 247 | `avm1_root_onload_child_order` | 11 | 2.2s |  |
| 248 | `avm1_root_onload_proto` | 7 | 2.0s |  |
| 249 | `avm1_rotation_matrix_fixed` | 7 | 1.9s |  |
| 250 | `avm1_runtime_filters` | 3 | 5.5s |  |
| 251 | `avm1_runtime_filters_cm_bitmap` | 5 | 3.3s |  |
| 252 | `avm1_selfgoto_current_frame_opcode` | 8 | 2.0s |  |
| 253 | `avm1_set_new_text_format_color` | 4 | 1.8s |  |
| 254 | `avm1_set_new_text_format_instance` | 5 | 1.8s |  |
| 255 | `avm1_set_new_text_format_paragraph` | 12 | 1.9s |  |
| 256 | `avm1_set_new_text_format_render` | 5 | 1.9s |  |
| 257 | `avm1_set_new_text_format_size` | 5 | 1.8s |  |
| 258 | `avm1_sprite_goto_script_overflow` | 65 | 2.2s |  |
| 259 | `avm1_sprite_nav_past_end` | 3 | 1.9s |  |
| 260 | `avm1_sprite_nav_past_end_prev` | 1 | 1.8s |  |
| 261 | `avm1_string_targets_swf6` | 107 | 2.7s |  |
| 262 | `avm1_string_targets_swf8` | 107 | 1.6s |  |
| 263 | `avm1_stroke_hinting_caps` | 1 | 2.1s |  |
| 264 | `avm1_stroke_join_cap_snap` | 0 | 4.2s |  |
| 265 | `avm1_stroke_noscale_signed` | 0 | 2.5s |  |
| 266 | `avm1_stroke_pixel_snap` | 1 | 1.9s |  |
| 267 | `avm1_stroke_pixel_snap_matrix` | 0 | 6.1s |  |
| 268 | `avm1_stroke_seam_caps` | 1 | 2.6s |  |
| 269 | `avm1_stroke_style_id_order` | 1 | 2.3s |  |
| 270 | `avm1_stroke_turned_curves` | 0 | 2.5s |  |
| 271 | `avm1_stroke_turned_hinting` | 0 | 2.3s |  |
| 272 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 2.5s |  |
| 273 | `avm1_swf4_scale` | 56 | 2.4s |  |
| 274 | `avm1_swf5_string_bytes` | 72 | 4.0s |  |
| 275 | `avm1_swf6_case_insensitive_builtins` | 42 | 2.5s |  |
| 276 | `avm1_swf7_case_sensitive_builtins` | 40 | 1.9s |  |
| 277 | `avm1_tabindex_child_null` | 3 | 2.2s |  |
| 278 | `avm1_tabindex_clip_button_v6` | 28 | 2.3s |  |
| 279 | `avm1_tabindex_clip_button_v8` | 28 | 2.1s |  |
| 280 | `avm1_tabindex_fn2_root_raw` | 4 | 2.2s |  |
| 281 | `avm1_tabindex_fresh_child_coerce` | 4 | 2.2s |  |
| 282 | `avm1_tabindex_mtasc_class_main` | 6 | 2.3s |  |
| 283 | `avm1_tabindex_read_first_coerce` | 5 | 2.1s |  |
| 284 | `avm1_tabindex_textfield_v6` | 13 | 2.4s |  |
| 285 | `avm1_tabindex_textfield_v8` | 13 | 1.9s |  |
| 286 | `avm1_target_path_rules` | 126 | 3.0s |  |
| 287 | `avm1_textfield_attached_depth_order` | 1 | 9.5s |  |
| 288 | `avm1_textfield_ctor_shadow_swf6` | 2 | 2.7s |  |
| 289 | `avm1_textfield_ctor_shadow_swf7` | 2 | 2.2s |  |
| 290 | `avm1_textfield_delete_native_v6` | 40 | 2.7s |  |
| 291 | `avm1_textfield_delete_native_v8` | 40 | 2.2s |  |
| 292 | `avm1_textfield_layout_v6` | 44 | 7.7s |  |
| 293 | `avm1_textfield_layout_v7` | 44 | 2.4s |  |
| 294 | `avm1_textfield_layout_v8` | 44 | 2.9s |  |
| 295 | `avm1_textfield_restrict_empty_v10` | 31 | 2.7s |  |
| 296 | `avm1_textfield_restrict_empty_v6` | 31 | 2.2s |  |
| 297 | `avm1_textfield_restrict_empty_v8` | 31 | 2.1s |  |
| 298 | `avm1_textfield_restrict_empty_v9` | 31 | 2.2s |  |
| 299 | `avm1_textfield_scripted_edits_render` | 21 | 2.9s |  |
| 300 | `avm1_textfield_x_bounds_offset` | 10 | 2.6s |  |
| 301 | `avm1_textsnapshot_runs` | 71 | 3.1s |  |
| 302 | `avm1_thick_stroke` | 9 | 3.3s |  |
| 303 | `avm1_timeline_selfgoto_child_replace` | 27 | 3.3s |  |
| 304 | `avm1_timer_clock_model` | 12 | 3.1s |  |
| 305 | `avm1_timer_function_form_activation` | 3 | 2.0s |  |
| 306 | `avm1_timer_late_frame_check` | 29 | 2.3s |  |
| 307 | `avm1_timer_method_form` | 6 | 2.0s |  |
| 308 | `avm1_timer_native_method_play` | 3 | 1.9s |  |
| 309 | `avm1_timer_overflow` | 10 | 2.5s |  |
| 310 | `avm1_timer_root_goto_stopped_gs` | 3 | 1.9s |  |
| 311 | `avm1_timer_root_goto_stopped_nf` | 3 | 1.8s |  |
| 312 | `avm1_turned_gradient_ties` | 1009 | 2.5s |  |
| 313 | `avm1_turned_widths_high` | 0 | 3.3s |  |
| 314 | `avm1_two_frame_loop_rate` | 12 | 2.0s |  |
| 315 | `avm1_two_loads_swf6` | 5 | 2.0s |  |
| 316 | `avm1_two_loads_swf7` | 5 | 1.6s |  |
| 317 | `avm1_two_loads_swf8` | 3 | 1.7s |  |
| 318 | `avm1_type2_mc_receiver_dispatch` | 7 | 1.9s |  |
| 319 | `avm1_version_gating_observers_swf5` | 185 | 5.3s |  |
| 320 | `avm1_version_gating_observers_swf6` | 185 | 1.8s |  |
| 321 | `avm1_version_gating_observers_swf7` | 185 | 1.8s |  |
| 322 | `avm1_version_gating_presence_swf10` | 208 | 14.2s |  |
| 323 | `avm1_version_gating_presence_swf5` | 208 | 2.4s |  |
| 324 | `avm1_version_gating_presence_swf6` | 208 | 14.8s |  |
| 325 | `avm1_version_gating_presence_swf7` | 208 | 2.5s |  |
| 326 | `avm1_version_gating_presence_swf8` | 208 | 2.5s |  |
| 327 | `avm1_version_gating_writes_swf6` | 27 | 2.1s |  |
| 328 | `avm1_version_gating_writes_swf7` | 27 | 1.6s |  |
| 329 | `avm1_version_gating_writes_swf8` | 27 | 1.6s |  |
| 330 | `avm1_version_gating_writes_swf9` | 27 | 1.6s |  |
| 331 | `avm1_watch_long_name` | 9 | 1.9s |  |
| 332 | `avm1_watch_overflow` | 2 | 2.5s |  |
| 333 | `avm1_wrap_giveup_mixed_runs` | 2 | 2.1s |  |
| 334 | `avm1_xml_first_action_proto` | 2 | 2.0s |  |
| 335 | `avm1_xmlnode_first_action_proto` | 2 | 1.8s |  |
| 336 | `avm1_xscale_double_readback` | 8 | 2.0s |  |
| 337 | `avm2_activation_vtable_bounded` | 5 | 47.2s |  |
| 338 | `avm2_agi_shell` | 6 | 2.2s |  |
| 339 | `avm2_applyfilter_bevel_sample` | 441 | 12.3s |  |
| 340 | `avm2_applyfilter_glow_kernels` | 23 | 2.3s |  |
| 341 | `avm2_applyfilter_gradient_opaque` | 26 | 3.0s |  |
| 342 | `avm2_arc_joins_high` | 1 | 8.0s |  |
| 343 | `avm2_arc_joins_low` | 1 | 55.6s |  |
| 344 | `avm2_array_growth_bounded` | 5 | 35.1s |  |
| 345 | `avm2_autosize_center_tie` | 1 | 2.9s |  |
| 346 | `avm2_avm1_child_goto` | 79 | 2.9s |  |
| 347 | `avm2_avm1_child_unload` | 230 | 3.2s |  |
| 348 | `avm2_bitmap_keep` | 2 | 8.2s |  |
| 349 | `avm2_bitmap_objects_high` | 1 | 3.3s |  |
| 350 | `avm2_bitmap_objects_low` | 1 | 2.2s |  |
| 351 | `avm2_bitmap_paint_snap` | 1 | 2.8s |  |
| 352 | `avm2_bitmap_points` | 64 | 3.4s |  |
| 353 | `avm2_bitmapdata_draw_edittext_box` | 5 | 2.5s |  |
| 354 | `avm2_bitmapdata_draw_filtered` | 13 | 2.7s |  |
| 355 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 3.4s |  |
| 356 | `avm2_bitmapdata_draw_textfield` | 5 | 2.9s |  |
| 357 | `avm2_bitmapdata_palettemap_index` | 5 | 2.6s |  |
| 358 | `avm2_blend_alpha` | 110 | 2.6s |  |
| 359 | `avm2_blend_transparent_ends` | 88 | 2.6s |  |
| 360 | `avm2_callproplex_this` | 3 | 2.5s |  |
| 361 | `avm2_child_shapes_high` | 1 | 3.9s |  |
| 362 | `avm2_child_shapes_low` | 2 | 57.9s |  |
| 363 | `avm2_child_simplebutton` | 10 | 32.8s |  |
| 364 | `avm2_concat_identity` | 11 | 2.5s |  |
| 365 | `avm2_contextmenu_stub` | 4 | 2.1s |  |
| 366 | `avm2_cubic_split` | 0 | 6.0s |  |
| 367 | `avm2_curve_split` | 0 | 2.6s |  |
| 368 | `avm2_date_clock_changes` | 19 | 3.6s |  |
| 369 | `avm2_definetext_matrix` | 0 | 2.2s |  |
| 370 | `avm2_displacement_modes` | 1 | 3.9s |  |
| 371 | `avm2_display_followups` | 48 | 4.0s |  |
| 372 | `avm2_draw_translucent_gradient` | 25 | 2.1s |  |
| 373 | `avm2_draw_triangles_bounds` | 9 | 2.9s |  |
| 374 | `avm2_drawapi_stroke_snap` | 1 | 2.4s |  |
| 375 | `avm2_e4x_parse_bounded` | 18 | 3.2s |  |
| 376 | `avm2_edittext_placed_cxform` | 0 | 3.6s |  |
| 377 | `avm2_edittext_selection_cxform` | 2 | 3.0s |  |
| 378 | `avm2_embed_bytearray` | 2 | 2.2s |  |
| 379 | `avm2_external_interface_unavailable` | 8 | 2.2s |  |
| 380 | `avm2_findprop_this_resolution` | 13 | 2.2s |  |
| 381 | `avm2_gc_dynprop_tombstone_purge` | 8 | 46.5s |  |
| 382 | `avm2_gc_string_concat_reclaim` | 10 | 2.1s |  |
| 383 | `avm2_gc_string_survives_collect` | 9 | 2.0s |  |
| 384 | `avm2_goto_catchup_scale` | 4 | 2.2s |  |
| 385 | `avm2_gradient_spread_ties` | 2017 | 3.5s |  |
| 386 | `avm2_gradient_ties` | 324 | 2.3s |  |
| 387 | `avm2_gradient_wide_ties` | 361 | 2.3s |  |
| 388 | `avm2_graphics_runtime` | 7 | 5.2s |  |
| 389 | `avm2_group_alpha_cab` | 0 | 2.1s |  |
| 390 | `avm2_group_alpha_filter_cm` | 0 | 2.2s |  |
| 391 | `avm2_group_alpha_layer_aadd` | 0 | 2.1s |  |
| 392 | `avm2_group_alpha_layer_inner` | 0 | 2.1s |  |
| 393 | `avm2_group_alpha_multiply` | 0 | 1.9s |  |
| 394 | `avm2_group_alpha_shadow_shape_a50` | 0 | 2.2s |  |
| 395 | `avm2_hole_ties` | 85 | 2.5s |  |
| 396 | `avm2_html_img_loadcount` | 39 | 4.6s |  |
| 397 | `avm2_json_roundtrip_bounded` | 13 | 2.8s |  |
| 398 | `avm2_layer_group_alpha` | 0 | 39.5s |  |
| 399 | `avm2_layer_group_alpha_high` | 0 | 71.0s |  |
| 400 | `avm2_layer_group_alpha_transparency` | 0 | 3.3s |  |
| 401 | `avm2_layer_group_erase` | 0 | 53.8s |  |
| 402 | `avm2_layer_group_erase_high` | 0 | 3.6s |  |
| 403 | `avm2_layer_group_filtered_child` | 0 | 3.5s |  |
| 404 | `avm2_layer_group_overlap_alpha` | 0 | 3.8s |  |
| 405 | `avm2_load_order` | 205 | 6.6s |  |
| 406 | `avm2_loader_stub` | 5 | 3.2s |  |
| 407 | `avm2_localconnection_domain` | 4 | 3.0s |  |
| 408 | `avm2_localconnection_from_complete` | 67 | 3.8s |  |
| 409 | `avm2_localconnection_no_listener` | 64 | 3.3s |  |
| 410 | `avm2_mask_edges_high` | 1 | 10.2s |  |
| 411 | `avm2_mask_removal_script` | 6 | 3.5s |  |
| 412 | `avm2_minified_bitmap_high` | 1 | 3.8s |  |
| 413 | `avm2_minified_bitmap_low` | 1 | 4.8s |  |
| 414 | `avm2_minified_bitmap_timeline_high` | 0 | 3.2s |  |
| 415 | `avm2_minified_bitmap_timeline_low` | 0 | 30.4s |  |
| 416 | `avm2_misc_rules` | 46 | 3.9s |  |
| 417 | `avm2_morph` | 8 | 3.4s |  |
| 418 | `avm2_netstream_events` | 92 | 39.3s |  |
| 419 | `avm2_parent_child_render` | 11 | 6.5s |  |
| 420 | `avm2_parent_child_static_text` | 12 | 2.2s |  |
| 421 | `avm2_parent_child_symbol_stride` | 6 | 3.0s |  |
| 422 | `avm2_parent_child_symbolclass_domain` | 12 | 2.1s |  |
| 423 | `avm2_pen_rounding` | 211 | 2.2s |  |
| 424 | `avm2_pixel_dissolve_order` | 119 | 1.9s |  |
| 425 | `avm2_pixelbounds_offlist` | 13 | 1.9s |  |
| 426 | `avm2_reflect_trait_hooks` | 30 | 2.1s |  |
| 427 | `avm2_rotation3d` | 48 | 2.0s |  |
| 428 | `avm2_sharedobject_flushstatus` | 4 | 1.8s |  |
| 429 | `avm2_simplebutton_click` | 2 | 2.0s |  |
| 430 | `avm2_slot_default_template` | 34 | 2.0s |  |
| 431 | `avm2_sort_int_atoms` | 67 | 2.0s |  |
| 432 | `avm2_sort_int_atoms_32bit` | 67 | 1.9s |  |
| 433 | `avm2_sound_bytes_and_group_format` | 27 | 2.1s |  |
| 434 | `avm2_static_and_store_slots` | 14 | 1.9s |  |
| 435 | `avm2_static_text` | 6 | 1.9s |  |
| 436 | `avm2_strbuf_stale_prefix` | 21 | 2.0s |  |
| 437 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 61.3s |  |
| 438 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 3.3s |  |
| 439 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 3.3s |  |
| 440 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 3.0s |  |
| 441 | `avm2_stroke_curve_scale_s1s4` | 17 | 3.4s |  |
| 442 | `avm2_stroke_translucent_round` | 1 | 3.0s |  |
| 443 | `avm2_text_high` | 1 | 9.3s |  |
| 444 | `avm2_textfield_default_after_edit_v11` | 26 | 2.9s |  |
| 445 | `avm2_textfield_default_after_edit_v9` | 26 | 2.6s |  |
| 446 | `avm2_textfield_edit_selection_v14` | 38 | 3.0s |  |
| 447 | `avm2_textfield_edit_selection_v15` | 38 | 2.5s |  |
| 448 | `avm2_textfield_replace_caret_v10` | 13 | 3.0s |  |
| 449 | `avm2_textfield_replace_caret_v11` | 13 | 2.5s |  |
| 450 | `avm2_textfield_replace_selection_v10` | 14 | 2.7s |  |
| 451 | `avm2_textfield_replace_selection_v38` | 14 | 2.5s |  |
| 452 | `avm2_textfield_script_edits` | 21 | 3.6s |  |
| 453 | `avm2_textline_recreate_reset` | 2 | 2.7s |  |
| 454 | `avm2_thick_curve_paint` | 0 | 4.4s |  |
| 455 | `avm2_thick_stroke_hit` | 101 | 6.1s |  |
| 456 | `avm2_thick_stroke_paint` | 0 | 6.6s |  |
| 457 | `avm2_tight_quadratics` | 17 | 3.1s |  |
| 458 | `avm2_timeline_gradients` | 7 | 3.8s |  |
| 459 | `avm2_timeline_solid` | 6 | 3.7s |  |
| 460 | `avm2_timeline_stroke_gradient` | 9 | 3.6s |  |
| 461 | `avm2_timeline_text` | 4 | 3.1s |  |
| 462 | `avm2_timer_stack_trace` | 13 | 2.7s |  |
| 463 | `avm2_tolerant_verify_quarantine` | 2 | 2.5s |  |
| 464 | `avm2_turned_bitmap_high` | 41 | 4.9s |  |
| 465 | `avm2_turned_bitmap_low` | 41 | 40.9s |  |
| 466 | `avm2_turned_container` | 18 | 2.7s |  |
| 467 | `avm2_turned_gradient_ties` | 2017 | 3.2s |  |
| 468 | `avm2_turned_layers_high` | 10 | 8.6s |  |
| 469 | `avm2_turned_layers_low` | 3 | 7.8s |  |
| 470 | `avm2_turned_more_high` | 44 | 4.6s |  |
| 471 | `avm2_turned_more_low` | 40 | 3.5s |  |
| 472 | `avm2_turned_paint` | 0 | 2.8s |  |
| 473 | `avm2_turned_query` | 86 | 2.6s |  |
| 474 | `avm2_turned_text` | 10 | 3.4s |  |
| 475 | `avm2_turned_vary_high` | 19 | 69.7s |  |
| 476 | `avm2_turned_vary_low` | 13 | 53.4s |  |
| 477 | `avm2_typed_nulls` | 38 | 3.1s |  |
| 478 | `avm2_typed_value_ops` | 30 | 3.1s |  |
| 479 | `avm2_weak_dictionary_keys` | 120 | 3.2s |  |
| 480 | `avm2_weak_key_cycles` | 45 | 2.8s |  |
| 481 | `avm2_weak_key_kinds` | 311 | 3.0s |  |
| 482 | `bitmap_pool_layer_cap` | 1 | 7.1s |  |
| 483 | `broadcast_cross_swf_version` | 4 | 2.5s |  |
| 484 | `broadcast_type1_args` | 14 | 2.3s |  |
| 485 | `cached_button_low` | 0 | 28.9s |  |
| 486 | `cached_disc_low` | 0 | 2.1s |  |
| 487 | `coerce_cross_swf_version` | 7 | 2.4s |  |
| 488 | `coerce_recursion_guard` | 1 | 2.3s |  |
| 489 | `coerce_type1_args` | 9 | 2.3s |  |
| 490 | `convertfloat_type1_this` | 3 | 2.2s |  |
| 491 | `ctor_before_first_call_locals` | 5 | 2.2s |  |
| 492 | `ei_closure_scope_order` | 7 | 2.6s |  |
| 493 | `ei_cross_swf_version` | 2 | 2.3s |  |
| 494 | `ei_mc_this_receiver` | 5 | 2.6s |  |
| 495 | `ei_type1_args` | 7 | 2.5s |  |
| 496 | `enterframe_type1_args` | 8 | 2.5s |  |
| 497 | `fn_call_builtin_type1_args` | 10 | 2.4s |  |
| 498 | `fn_call_type1_args` | 7 | 2.3s |  |
| 499 | `fn_empty_method_type1_args` | 10 | 2.4s |  |
| 500 | `group_alpha_cab` | 0 | 6.7s |  |
| 501 | `group_alpha_filter_cm` | 0 | 2.6s |  |
| 502 | `group_alpha_layer_aadd` | 0 | 2.6s |  |
| 503 | `group_alpha_layer_inner` | 0 | 2.5s |  |
| 504 | `group_alpha_multiply` | 0 | 2.3s |  |
| 505 | `group_alpha_shadow_shape_a50` | 0 | 2.7s |  |
| 506 | `layer_group_alpha_transparency` | 0 | 2.2s |  |
| 507 | `layer_group_filtered_child` | 0 | 2.8s |  |
| 508 | `layer_group_in_add_alpha` | 0 | 39.7s |  |
| 509 | `layer_group_overlap_alpha` | 0 | 2.3s |  |
| 510 | `layer_group_overlap_erase` | 0 | 3.8s |  |
| 511 | `lc_method_type1_args` | 7 | 2.4s |  |
| 512 | `lc_onstatus_type1_args` | 3 | 2.3s |  |
| 513 | `lowq_avm2_text` | 1 | 56.4s |  |
| 514 | `lowq_avm2_twip_round` | 0 | 3.2s |  |
| 515 | `lowq_cap_probe` | 1 | 3.0s |  |
| 516 | `lowq_cubics_probe` | 1 | 2.8s |  |
| 517 | `lowq_curve_probe` | 1 | 2.7s |  |
| 518 | `lowq_fill_edges` | 0 | 2.0s |  |
| 519 | `lowq_flat_probe` | 1 | 2.7s |  |
| 520 | `lowq_glyph_probe_df2` | 0 | 2.4s |  |
| 521 | `lowq_glyph_probe_df3` | 0 | 2.1s |  |
| 522 | `lowq_gradient_orient_probe` | 0 | 2.1s |  |
| 523 | `lowq_join_probe` | 1 | 2.6s |  |
| 524 | `lowq_joins2_probe` | 1 | 3.1s |  |
| 525 | `lowq_limits_probe` | 1 | 3.5s |  |
| 526 | `lowq_pen_ties` | 0 | 2.6s |  |
| 527 | `lowq_sample_point_probe` | 0 | 3.6s |  |
| 528 | `lowq_scrollrect_crop` | 1 | 3.1s |  |
| 529 | `lowq_square_miter_probe` | 1 | 3.4s |  |
| 530 | `lowq_static_text` | 0 | 2.7s |  |
| 531 | `lowq_stroke_probe` | 0 | 2.5s |  |
| 532 | `lowq_thick_curves_probe` | 1 | 74.1s |  |
| 533 | `lowq_thin_bends_probe` | 1 | 3.2s |  |
| 534 | `lowq_thin_curve_probe` | 1 | 3.4s |  |
| 535 | `lowq_tsnap_tie_probe` | 0 | 30.8s |  |
| 536 | `lowq_turnback_probe` | 1 | 3.2s |  |
| 537 | `lowq_twip_round` | 0 | 2.5s |  |
| 538 | `lowq_wide_joins_probe` | 1 | 7.1s |  |
| 539 | `lv_cross_swf_version` | 5 | 2.9s |  |
| 540 | `lv_ondata_type1_args` | 3 | 2.7s |  |
| 541 | `mask_nested_intersect` | 1 | 6.9s |  |
| 542 | `mask_sibling_union` | 1 | 2.7s |  |
| 543 | `mc_event_cross_swf_version` | 4 | 2.7s |  |
| 544 | `mc_event_type1_args` | 3 | 2.6s |  |
| 545 | `mc_method_v5_caller_gate` | 4 | 2.8s |  |
| 546 | `mc_resolve_type1_args` | 6 | 2.5s |  |
| 547 | `method_type1_args` | 10 | 2.5s |  |
| 548 | `nc_onstatus_closure` | 2 | 2.7s |  |
| 549 | `nc_onstatus_type1_args` | 3 | 2.6s |  |
| 550 | `onconstruct_cross_swf_version` | 4 | 2.6s |  |
| 551 | `onconstruct_type1_args` | 6 | 2.2s |  |
| 552 | `onload_type1_args` | 7 | 2.2s |  |
| 553 | `onunload_type1_args` | 6 | 2.1s |  |
| 554 | `onunload_type1_local_frame` | 2 | 2.1s |  |
| 555 | `resolve_type1_args` | 13 | 2.1s |  |
| 556 | `root_enterframe_cross_swf_version` | 3 | 2.3s |  |
| 557 | `sort_comparator_captured_scope` | 2 | 2.2s |  |
| 558 | `sort_comparator_type1_args` | 5 | 2.1s |  |
| 559 | `string_prim_method_type1_args` | 19 | 2.1s |  |
| 560 | `timer_cross_swf_version` | 3 | 2.2s |  |
| 561 | `timer_type1_args` | 14 | 2.2s |  |
| 562 | `watch_cross_swf_version` | 6 | 2.3s |  |
| 563 | `watch_mc_reentrant_setmember` | 3 | 1.9s |  |
| 564 | `watch_mc_type1_args` | 7 | 2.1s |  |
| 565 | `watch_setmember_type1_args` | 7 | 2.1s |  |
| 566 | `watch_timeline_named_params` | 4 | 2.1s |  |
| 567 | `watch_timeline_reentrant` | 3 | 2.1s |  |
| 568 | `xml_onload_type1_args` | 3 | 2.2s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**1 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `avm2_gradient_radial_spread` | 95.8% | 369 | 385 | 16 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**1 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `avm2_gradient_radial_spread` | 95.8% | 369/385 | 385 | 385 |  |
