# Ruffle Test Results (Filtered)

**Date**: 2026-12-25 16:34 UTC

**Git SHA**: `fb87127078`

**Run Duration**: 30m 37s

**Filtered**: 0 tests ignored out of 607 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 607 |
| Passing | **601** (99.0%) |
| Failing | 6 |
| Total expected lines | 19401 |
| Matching lines | 19318 (99.6%) |
| Mismatched lines | 83 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 6 | 100.0% |

## Passing Tests

**601 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `array_element_type1_args` | 7 | 0.6s |  |
| 2 | `array_method_type1_args` | 7 | 0.5s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 0.8s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 0.7s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 0.7s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 0.7s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 0.7s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 0.7s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 0.7s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 0.7s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 0.6s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 0.4s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 0.6s |  |
| 14 | `avm1_array_native_own_method` | 8 | 0.5s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 0.6s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 0.2s |  |
| 17 | `avm1_attach_bitmap_high` | 1 | 1.2s |  |
| 18 | `avm1_attach_bitmap_low` | 1 | 23.4s |  |
| 19 | `avm1_attach_clipevent_enterframe` | 11 | 0.8s |  |
| 20 | `avm1_attach_from_stopped_root_enterframe` | 13 | 0.8s |  |
| 21 | `avm1_attach_timeline_frame_order` | 82 | 1.1s |  |
| 22 | `avm1_attached_clip_button_click` | 13 | 1.0s |  |
| 23 | `avm1_attached_clip_color` | 2 | 1.0s |  |
| 24 | `avm1_attached_clip_goto_play` | 14 | 1.3s |  |
| 25 | `avm1_attached_clip_goto_play_nonroot` | 14 | 0.7s |  |
| 26 | `avm1_attached_clip_hidden_capture` | 6 | 1.2s |  |
| 27 | `avm1_attached_clip_holder_render` | 1 | 0.7s |  |
| 28 | `avm1_attached_clip_natural_timeline` | 34 | 1.3s |  |
| 29 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 0.7s |  |
| 30 | `avm1_attached_clip_samename_child` | 32 | 1.2s |  |
| 31 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 1.0s |  |
| 32 | `avm1_attached_clip_selfgoto_trace` | 14 | 1.4s |  |
| 33 | `avm1_attached_clip_tagorder` | 34 | 0.8s |  |
| 34 | `avm1_attached_clip_tagorder_nonroot` | 34 | 0.4s |  |
| 35 | `avm1_attached_clip_tagorder_po3` | 34 | 0.6s |  |
| 36 | `avm1_attached_clip_tagorder_ratio` | 34 | 0.6s |  |
| 37 | `avm1_attached_clip_timeline_child_parent` | 6 | 0.9s |  |
| 38 | `avm1_attached_one_frame_enterframe` | 21 | 0.9s |  |
| 39 | `avm1_bare_depth_methods_v7_gate` | 6 | 0.7s |  |
| 40 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 0.4s |  |
| 41 | `avm1_bare_mc_method_scope` | 19 | 1.1s |  |
| 42 | `avm1_bitmap_keep` | 2 | 2.1s |  |
| 43 | `avm1_bitmap_nearest_tie_stage` | 1 | 1.0s |  |
| 44 | `avm1_bitmapdata_draw_child_color` | 5 | 1.1s |  |
| 45 | `avm1_bitmapdata_draw_edittext` | 3 | 0.8s |  |
| 46 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 1.1s |  |
| 47 | `avm1_blur_edges_q1` | 77 | 13.0s |  |
| 48 | `avm1_blur_edges_q2` | 77 | 12.6s |  |
| 49 | `avm1_blur_no_pass_and_edges` | 13 | 1.8s |  |
| 50 | `avm1_browser_eager_init` | 10 | 1.4s |  |
| 51 | `avm1_browser_gated_color` | 3 | 0.8s |  |
| 52 | `avm1_browser_gated_depth` | 7 | 0.8s |  |
| 53 | `avm1_browser_gated_textfield` | 7 | 0.8s |  |
| 54 | `avm1_browser_parked_frame` | 7 | 1.4s |  |
| 55 | `avm1_button_members_swf6` | 35 | 1.0s |  |
| 56 | `avm1_button_members_swf7` | 35 | 0.4s |  |
| 57 | `avm1_button_members_swf8` | 35 | 0.5s |  |
| 58 | `avm1_button_members_swf9` | 35 | 0.4s |  |
| 59 | `avm1_button_pick_order` | 9 | 2.2s |  |
| 60 | `avm1_button_rewind_hitonly` | 1 | 1.0s |  |
| 61 | `avm1_button_rewind_hitonly_control` | 1 | 0.9s |  |
| 62 | `avm1_button_rewind_named` | 1 | 0.8s |  |
| 63 | `avm1_button_rewind_named_control` | 1 | 0.7s |  |
| 64 | `avm1_button_rewind_over` | 1 | 0.9s |  |
| 65 | `avm1_button_rewind_over_control` | 1 | 0.8s |  |
| 66 | `avm1_button_rewind_two` | 1 | 0.7s |  |
| 67 | `avm1_button_rewind_two_control` | 1 | 0.6s |  |
| 68 | `avm1_button_textfield_path_binding` | 4 | 0.8s |  |
| 69 | `avm1_child_bitmap_fill_high` | 1 | 0.9s |  |
| 70 | `avm1_child_bitmap_fill_low` | 1 | 0.9s |  |
| 71 | `avm1_child_shapes_high` | 1 | 1.4s |  |
| 72 | `avm1_child_shapes_low` | 1 | 1.3s |  |
| 73 | `avm1_child_timeline_advance` | 23 | 1.2s |  |
| 74 | `avm1_child_timeline_frame1_stop` | 7 | 0.9s |  |
| 75 | `avm1_child_timeline_holder_stop` | 26 | 0.9s |  |
| 76 | `avm1_child_timeline_loop` | 32 | 1.0s |  |
| 77 | `avm1_clip_state_reads` | 35 | 3.0s |  |
| 78 | `avm1_clipevent_root_goto_stopped` | 3 | 1.6s |  |
| 79 | `avm1_clone_depth_overflow` | 3 | 1.4s |  |
| 80 | `avm1_clone_depth_removed_reuse` | 4 | 0.8s |  |
| 81 | `avm1_closure_base_clip_root_frame` | 5 | 0.8s |  |
| 82 | `avm1_closure_method_scope` | 7 | 0.9s |  |
| 83 | `avm1_create_text_field_depth` | 9 | 0.7s |  |
| 84 | `avm1_cxform_override_overflow` | 2 | 0.9s |  |
| 85 | `avm1_date_casts_us_pacific` | 357 | 16.9s |  |
| 86 | `avm1_date_clock_changes` | 19 | 2.0s |  |
| 87 | `avm1_definetext_matrix` | 0 | 0.9s |  |
| 88 | `avm1_device_edittext_xscale` | 7 | 1.0s |  |
| 89 | `avm1_display_filter_growth_edge_scale` | 0 | 0.8s |  |
| 90 | `avm1_display_prop_coercion` | 36 | 1.1s |  |
| 91 | `avm1_drag_pick_up_again` | 7 | 1.2s |  |
| 92 | `avm1_drawapi_stroke_snap` | 1 | 1.1s |  |
| 93 | `avm1_drawing_stroke_scale` | 0 | 2.9s |  |
| 94 | `avm1_dynclip_color_transform` | 2 | 1.1s |  |
| 95 | `avm1_edittext_border_subpixel` | 1 | 0.9s |  |
| 96 | `avm1_edittext_cut_copy_selection` | 9 | 1.2s |  |
| 97 | `avm1_edittext_html_delete_runs` | 4 | 1.1s |  |
| 98 | `avm1_edittext_html_typed_runs` | 3 | 1.1s |  |
| 99 | `avm1_edittext_maxchars_clips_insertion` | 4 | 0.8s |  |
| 100 | `avm1_edittext_path_variable_same_frame` | 11 | 1.0s |  |
| 101 | `avm1_edittext_path_variable_scope` | 10 | 1.0s |  |
| 102 | `avm1_edittext_placed_cxform` | 0 | 0.8s |  |
| 103 | `avm1_edittext_placed_cxform_script` | 3 | 0.8s |  |
| 104 | `avm1_edittext_restrict_onchanged` | 6 | 0.8s |  |
| 105 | `avm1_edittext_rotated_borders` | 0 | 0.6s |  |
| 106 | `avm1_edittext_rotated_color` | 0 | 0.6s |  |
| 107 | `avm1_edittext_rotated_glyphs` | 0 | 0.6s |  |
| 108 | `avm1_edittext_rotated_paragraph` | 0 | 0.6s |  |
| 109 | `avm1_edittext_scaled_glyphs` | 0 | 0.5s |  |
| 110 | `avm1_edittext_tab_render` | 1 | 0.6s |  |
| 111 | `avm1_edittext_tabstops_metric` | 9 | 0.7s |  |
| 112 | `avm1_edittext_wordwrap_render` | 5 | 0.6s |  |
| 113 | `avm1_embed_mixed_style_v15` | 17 | 0.7s |  |
| 114 | `avm1_embed_mixed_style_v8` | 17 | 0.5s |  |
| 115 | `avm1_embed_smalltext_textwidth_v6` | 87 | 5.1s |  |
| 116 | `avm1_empty_clip_drawing_depth_order` | 1 | 0.7s |  |
| 117 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 0.8s |  |
| 118 | `avm1_enterframe_root_goto_opcode` | 7 | 0.6s |  |
| 119 | `avm1_enterframe_root_nextframe` | 22 | 0.8s |  |
| 120 | `avm1_enterframe_sprite_nextframe` | 16 | 0.7s |  |
| 121 | `avm1_eval_path_primitive` | 36 | 0.6s |  |
| 122 | `avm1_exec_order_attached_selfremove` | 18 | 1.0s |  |
| 123 | `avm1_exec_order_dynamic_eligible` | 35 | 0.8s |  |
| 124 | `avm1_exec_order_sibling_interleave` | 38 | 0.9s |  |
| 125 | `avm1_filter_list_overflow` | 2 | 0.7s |  |
| 126 | `avm1_flash_misc_capture` | 19 | 1.6s |  |
| 127 | `avm1_func2_param_register_oob` | 4 | 0.8s |  |
| 128 | `avm1_gnash_flash_probes` | 63 | 1.3s |  |
| 129 | `avm1_gnash_flash_probes_v5` | 77 | 0.4s |  |
| 130 | `avm1_gnash_flash_probes_v6` | 63 | 0.4s |  |
| 131 | `avm1_goto_backward_enterframe_once` | 22 | 1.0s |  |
| 132 | `avm1_goto_current_frame_clip` | 23 | 1.6s |  |
| 133 | `avm1_goto_current_frame_root` | 22 | 1.1s |  |
| 134 | `avm1_goto_skipped_init_call` | 6 | 1.2s |  |
| 135 | `avm1_goto_skipped_init_script` | 5 | 1.0s |  |
| 136 | `avm1_goto_skipped_init_timer` | 6 | 1.1s |  |
| 137 | `avm1_goto_target_child_order_gotoscript` | 6 | 1.0s |  |
| 138 | `avm1_goto_target_child_order_interval` | 7 | 1.0s |  |
| 139 | `avm1_goto_target_child_order_normal` | 5 | 1.0s |  |
| 140 | `avm1_gradient_after_bitmap_high` | 1 | 1.0s |  |
| 141 | `avm1_gradient_after_bitmap_low` | 1 | 34.7s |  |
| 142 | `avm1_hairline_scaled_instances` | 1 | 1.0s |  |
| 143 | `avm1_hitarea_claim` | 17 | 1.3s |  |
| 144 | `avm1_hittest_drawing_edge_rule` | 140 | 1.4s |  |
| 145 | `avm1_hittest_hairline` | 28 | 1.3s |  |
| 146 | `avm1_hittest_shape_stale_matrix` | 28 | 1.3s |  |
| 147 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 1.0s |  |
| 148 | `avm1_hittest_strokes` | 292 | 21.8s |  |
| 149 | `avm1_holder_drawing_under_children` | 1 | 0.9s |  |
| 150 | `avm1_inherited_button_handlers` | 22 | 1.1s |  |
| 151 | `avm1_init_first_proto_read_v6` | 8 | 0.8s |  |
| 152 | `avm1_init_first_proto_read_v7` | 8 | 0.4s |  |
| 153 | `avm1_init_first_proto_read_v8` | 8 | 0.4s |  |
| 154 | `avm1_jpeg3_alpha_bitmap` | 0 | 0.8s |  |
| 155 | `avm1_key_isdown_protected` | 8 | 0.9s |  |
| 156 | `avm1_lines_in_open_fill` | 1 | 0.9s |  |
| 157 | `avm1_list_growth_queued_constructor` | 23 | 1.4s |  |
| 158 | `avm1_loaded_bare_goto` | 17 | 1.5s |  |
| 159 | `avm1_loaded_bare_goto_seq` | 4 | 1.4s |  |
| 160 | `avm1_loaded_goto_play_deferred` | 31 | 1.4s |  |
| 161 | `avm1_loaded_image_high` | 2 | 1.3s |  |
| 162 | `avm1_loaded_image_low` | 2 | 31.1s |  |
| 163 | `avm1_loaded_movie_buttons` | 27 | 1.0s |  |
| 164 | `avm1_loaded_movie_input` | 47 | 0.7s |  |
| 165 | `avm1_loaded_movie_keys` | 16 | 0.7s |  |
| 166 | `avm1_loaded_movie_outer_goto` | 49 | 2.3s |  |
| 167 | `avm1_loaded_order_create_vs_load` | 33 | 1.8s |  |
| 168 | `avm1_loaded_shell_consumers_seq` | 12 | 1.2s |  |
| 169 | `avm1_loaded_shell_root_lookup` | 4 | 1.0s |  |
| 170 | `avm1_loaded_timeline_holder` | 7 | 1.0s |  |
| 171 | `avm1_loaded_unload_deferred` | 5 | 1.1s |  |
| 172 | `avm1_loadvars_ondata_overflow` | 23 | 1.1s |  |
| 173 | `avm1_loadvars_root_goto` | 8 | 0.9s |  |
| 174 | `avm1_loadvars_root_goto_last_frame` | 8 | 0.7s |  |
| 175 | `avm1_long_text_layout` | 2 | 0.9s |  |
| 176 | `avm1_many_chars_registry` | 4 | 1.3s |  |
| 177 | `avm1_many_defs_registry` | 13 | 2.8s |  |
| 178 | `avm1_many_functions_registry` | 3 | 10.3s |  |
| 179 | `avm1_mask_edges_high` | 1 | 1.2s |  |
| 180 | `avm1_mc_button_unified_pick` | 21 | 1.2s |  |
| 181 | `avm1_mc_resolve` | 5 | 0.7s |  |
| 182 | `avm1_mc_super_native_probe` | 18 | 1.1s |  |
| 183 | `avm1_mcl_holder_totalframes` | 5 | 1.0s |  |
| 184 | `avm1_mcl_load_tick` | 15 | 1.0s |  |
| 185 | `avm1_method_scope_swf5` | 18 | 0.8s |  |
| 186 | `avm1_method_scope_swf6` | 21 | 0.8s |  |
| 187 | `avm1_method_scope_swf7` | 21 | 0.7s |  |
| 188 | `avm1_method_scope_swf8` | 21 | 0.3s |  |
| 189 | `avm1_minified_bitmap_timeline_high` | 0 | 0.8s |  |
| 190 | `avm1_morph_gradient_spread_high` | 1 | 0.7s |  |
| 191 | `avm1_morph_gradient_spread_low` | 1 | 0.7s |  |
| 192 | `avm1_morph_instances_ratio` | 2 | 0.7s |  |
| 193 | `avm1_morph_masks_high` | 1 | 0.6s |  |
| 194 | `avm1_morph_masks_low` | 1 | 0.6s |  |
| 195 | `avm1_morph_paints_high` | 1 | 0.5s |  |
| 196 | `avm1_morph_paints_low` | 1 | 0.5s |  |
| 197 | `avm1_morph_shapes_high` | 1 | 0.6s |  |
| 198 | `avm1_morph_shapes_low` | 1 | 0.6s |  |
| 199 | `avm1_morph_ties_high` | 1 | 0.6s |  |
| 200 | `avm1_morph_ties_low` | 1 | 0.6s |  |
| 201 | `avm1_native_identity_probe_swf5` | 43 | 0.7s |  |
| 202 | `avm1_native_identity_probe_swf6` | 43 | 0.3s |  |
| 203 | `avm1_native_identity_probe_swf7` | 43 | 0.2s |  |
| 204 | `avm1_native_identity_probe_swf8` | 43 | 0.2s |  |
| 205 | `avm1_native_identity_v6root_v8child` | 92 | 4.6s |  |
| 206 | `avm1_native_identity_v8` | 46 | 3.5s |  |
| 207 | `avm1_native_identity_v8root_v6child` | 92 | 4.3s |  |
| 208 | `avm1_native_instance_layout` | 12 | 0.6s |  |
| 209 | `avm1_native_instances_v15` | 22 | 1.5s |  |
| 210 | `avm1_native_instances_v6` | 22 | 0.3s |  |
| 211 | `avm1_native_instances_v8` | 22 | 0.3s |  |
| 212 | `avm1_native_residue_probe_swf5` | 24 | 0.7s |  |
| 213 | `avm1_native_residue_probe_swf6` | 24 | 0.3s |  |
| 214 | `avm1_native_residue_probe_swf8` | 24 | 0.2s |  |
| 215 | `avm1_native_script_v6child_v6root` | 31 | 1.0s |  |
| 216 | `avm1_native_script_v6child_v8root` | 31 | 0.3s |  |
| 217 | `avm1_native_script_v8child_v6root` | 31 | 0.7s |  |
| 218 | `avm1_native_script_v8child_v8root` | 31 | 0.2s |  |
| 219 | `avm1_nested_child_swapdepths_remove` | 8 | 0.7s |  |
| 220 | `avm1_nested_po3_filters` | 12 | 0.7s |  |
| 221 | `avm1_netstream_seek` | 27 | 0.7s |  |
| 222 | `avm1_onunload_setvar_scope` | 5 | 0.7s |  |
| 223 | `avm1_parent_as3_child_payload` | 2 | 0.7s |  |
| 224 | `avm1_parent_child_bitmap` | 5 | 0.8s |  |
| 225 | `avm1_parent_child_bitmap_fill` | 3 | 0.8s |  |
| 226 | `avm1_parent_child_modify_place` | 5 | 0.8s |  |
| 227 | `avm1_parent_child_morph` | 8 | 1.1s |  |
| 228 | `avm1_parent_child_render` | 7 | 1.1s |  |
| 229 | `avm1_parent_child_sprite_meta` | 8 | 1.1s |  |
| 230 | `avm1_parent_child_text` | 8 | 0.9s |  |
| 231 | `avm1_pen_rounding` | 109 | 0.9s |  |
| 232 | `avm1_pixelbounds_dynamic_child` | 1 | 0.7s |  |
| 233 | `avm1_place_occupied_depth_swf5` | 6 | 0.8s |  |
| 234 | `avm1_placed_drawing_color` | 1 | 0.9s |  |
| 235 | `avm1_placed_onconstruct_inherited` | 6 | 0.8s |  |
| 236 | `avm1_po3_cm_alpha_bias_edge` | 0 | 0.7s |  |
| 237 | `avm1_po3_cm_folded_clear` | 1 | 0.7s |  |
| 238 | `avm1_po3_cm_live_under_cxform` | 0 | 0.7s |  |
| 239 | `avm1_po3_color_matrix_live` | 0 | 0.7s |  |
| 240 | `avm1_po3_color_matrix_live_clear` | 1 | 0.6s |  |
| 241 | `avm1_po3_color_matrix_live_nested` | 0 | 0.7s |  |
| 242 | `avm1_product_launch` | 13 | 0.6s |  |
| 243 | `avm1_remove_place_clip_actions` | 55 | 1.7s |  |
| 244 | `avm1_remove_place_rename_pending_unload` | 32 | 1.2s |  |
| 245 | `avm1_remove_same_name_other_parent` | 4 | 0.9s |  |
| 246 | `avm1_remove_unload_finalize_overflow` | 4 | 3.2s |  |
| 247 | `avm1_removed_clip_dprops_gc` | 14 | 1.0s |  |
| 248 | `avm1_replace_sprite_keeps_clip` | 36 | 1.6s |  |
| 249 | `avm1_resolve_dotted_getvariable` | 13 | 0.8s |  |
| 250 | `avm1_rewind_instance_numbers_button` | 1 | 0.9s |  |
| 251 | `avm1_rewind_instance_numbers_button_control` | 1 | 0.8s |  |
| 252 | `avm1_rewind_instance_numbers_sprite` | 1 | 0.4s |  |
| 253 | `avm1_rewind_instance_numbers_sprite_control` | 1 | 0.4s |  |
| 254 | `avm1_rewind_instance_numbers_text` | 1 | 0.4s |  |
| 255 | `avm1_rewind_instance_numbers_text_control` | 1 | 0.4s |  |
| 256 | `avm1_rewind_ratio_instance_number` | 15 | 1.1s |  |
| 257 | `avm1_root_goto_enterframe` | 83 | 1.1s |  |
| 258 | `avm1_root_identity_and_playhead` | 3 | 0.9s |  |
| 259 | `avm1_root_nav_handler` | 130 | 1.1s |  |
| 260 | `avm1_root_nav_past_end` | 83 | 0.9s |  |
| 261 | `avm1_root_onload_child_order` | 11 | 1.1s |  |
| 262 | `avm1_root_onload_proto` | 7 | 0.9s |  |
| 263 | `avm1_rotation_matrix_fixed` | 7 | 0.9s |  |
| 264 | `avm1_runtime_filters` | 3 | 1.1s |  |
| 265 | `avm1_runtime_filters_cm_bitmap` | 5 | 0.9s |  |
| 266 | `avm1_selfgoto_current_frame_opcode` | 8 | 1.1s |  |
| 267 | `avm1_set_new_text_format_color` | 4 | 0.7s |  |
| 268 | `avm1_set_new_text_format_instance` | 5 | 0.6s |  |
| 269 | `avm1_set_new_text_format_paragraph` | 12 | 0.7s |  |
| 270 | `avm1_set_new_text_format_render` | 5 | 0.7s |  |
| 271 | `avm1_set_new_text_format_size` | 5 | 0.5s |  |
| 272 | `avm1_sprite_goto_script_overflow` | 65 | 0.9s |  |
| 273 | `avm1_sprite_nav_past_end` | 3 | 0.7s |  |
| 274 | `avm1_sprite_nav_past_end_prev` | 1 | 0.6s |  |
| 275 | `avm1_string_targets_swf6` | 107 | 1.5s |  |
| 276 | `avm1_string_targets_swf8` | 107 | 0.3s |  |
| 277 | `avm1_stroke_hinting_caps` | 1 | 0.7s |  |
| 278 | `avm1_stroke_join_cap_snap` | 0 | 2.5s |  |
| 279 | `avm1_stroke_noscale_signed` | 0 | 0.8s |  |
| 280 | `avm1_stroke_pixel_snap` | 1 | 0.6s |  |
| 281 | `avm1_stroke_pixel_snap_matrix` | 0 | 0.9s |  |
| 282 | `avm1_stroke_seam_caps` | 1 | 0.7s |  |
| 283 | `avm1_stroke_style_id_order` | 1 | 0.6s |  |
| 284 | `avm1_stroke_turned_curves` | 0 | 0.7s |  |
| 285 | `avm1_stroke_turned_hinting` | 0 | 0.6s |  |
| 286 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 0.8s |  |
| 287 | `avm1_swf4_scale` | 56 | 1.0s |  |
| 288 | `avm1_swf5_string_bytes` | 72 | 0.9s |  |
| 289 | `avm1_swf6_case_insensitive_builtins` | 42 | 0.9s |  |
| 290 | `avm1_swf7_case_sensitive_builtins` | 40 | 0.3s |  |
| 291 | `avm1_tabindex_child_null` | 3 | 0.7s |  |
| 292 | `avm1_tabindex_clip_button_v6` | 28 | 0.8s |  |
| 293 | `avm1_tabindex_clip_button_v8` | 28 | 0.6s |  |
| 294 | `avm1_tabindex_fn2_root_raw` | 4 | 0.8s |  |
| 295 | `avm1_tabindex_fresh_child_coerce` | 4 | 0.6s |  |
| 296 | `avm1_tabindex_mtasc_class_main` | 6 | 0.8s |  |
| 297 | `avm1_tabindex_read_first_coerce` | 5 | 0.6s |  |
| 298 | `avm1_tabindex_textfield_v6` | 13 | 0.8s |  |
| 299 | `avm1_tabindex_textfield_v8` | 13 | 0.3s |  |
| 300 | `avm1_target_path_long` | 7 | 0.8s |  |
| 301 | `avm1_target_path_rules` | 126 | 0.9s |  |
| 302 | `avm1_textfield_attached_depth_order` | 1 | 1.0s |  |
| 303 | `avm1_textfield_ctor_shadow_swf6` | 2 | 0.7s |  |
| 304 | `avm1_textfield_ctor_shadow_swf7` | 2 | 0.3s |  |
| 305 | `avm1_textfield_delete_native_v6` | 40 | 0.8s |  |
| 306 | `avm1_textfield_delete_native_v8` | 40 | 0.3s |  |
| 307 | `avm1_textfield_layout_v6` | 44 | 1.5s |  |
| 308 | `avm1_textfield_layout_v7` | 44 | 0.4s |  |
| 309 | `avm1_textfield_layout_v8` | 44 | 0.8s |  |
| 310 | `avm1_textfield_restrict_empty_v10` | 31 | 0.7s |  |
| 311 | `avm1_textfield_restrict_empty_v6` | 31 | 0.3s |  |
| 312 | `avm1_textfield_restrict_empty_v8` | 31 | 0.3s |  |
| 313 | `avm1_textfield_restrict_empty_v9` | 31 | 0.3s |  |
| 314 | `avm1_textfield_scripted_edits_render` | 21 | 0.8s |  |
| 315 | `avm1_textfield_x_bounds_offset` | 10 | 0.7s |  |
| 316 | `avm1_textsnapshot_runs` | 71 | 0.9s |  |
| 317 | `avm1_thick_stroke` | 9 | 0.8s |  |
| 318 | `avm1_timeline_selfgoto_child_replace` | 27 | 1.1s |  |
| 319 | `avm1_timer_clock_model` | 12 | 1.0s |  |
| 320 | `avm1_timer_function_form_activation` | 3 | 0.6s |  |
| 321 | `avm1_timer_late_frame_check` | 29 | 1.0s |  |
| 322 | `avm1_timer_method_form` | 6 | 0.7s |  |
| 323 | `avm1_timer_native_method_play` | 3 | 0.6s |  |
| 324 | `avm1_timer_overflow` | 10 | 1.1s |  |
| 325 | `avm1_timer_root_goto_stopped_gs` | 3 | 0.6s |  |
| 326 | `avm1_timer_root_goto_stopped_nf` | 3 | 0.5s |  |
| 327 | `avm1_turned_gradient_ties` | 1009 | 1.2s |  |
| 328 | `avm1_turned_widths_high` | 0 | 1.1s |  |
| 329 | `avm1_two_frame_loop_rate` | 12 | 0.6s |  |
| 330 | `avm1_two_loads_swf6` | 5 | 0.7s |  |
| 331 | `avm1_two_loads_swf7` | 5 | 0.3s |  |
| 332 | `avm1_two_loads_swf8` | 3 | 0.3s |  |
| 333 | `avm1_type2_mc_receiver_dispatch` | 7 | 0.6s |  |
| 334 | `avm1_version_gating_observers_swf5` | 185 | 3.9s |  |
| 335 | `avm1_version_gating_observers_swf6` | 185 | 0.4s |  |
| 336 | `avm1_version_gating_observers_swf7` | 185 | 0.4s |  |
| 337 | `avm1_version_gating_presence_swf10` | 208 | 12.7s |  |
| 338 | `avm1_version_gating_presence_swf5` | 208 | 1.1s |  |
| 339 | `avm1_version_gating_presence_swf6` | 208 | 0.9s |  |
| 340 | `avm1_version_gating_presence_swf7` | 208 | 0.9s |  |
| 341 | `avm1_version_gating_presence_swf8` | 208 | 0.9s |  |
| 342 | `avm1_version_gating_writes_swf6` | 27 | 0.7s |  |
| 343 | `avm1_version_gating_writes_swf7` | 27 | 0.2s |  |
| 344 | `avm1_version_gating_writes_swf8` | 27 | 0.2s |  |
| 345 | `avm1_version_gating_writes_swf9` | 27 | 1.1s |  |
| 346 | `avm1_watch_long_name` | 9 | 0.8s |  |
| 347 | `avm1_watch_overflow` | 2 | 1.4s |  |
| 348 | `avm1_wrap_giveup_mixed_runs` | 2 | 0.8s |  |
| 349 | `avm1_xml_first_action_proto` | 2 | 0.7s |  |
| 350 | `avm1_xmlnode_first_action_proto` | 2 | 0.6s |  |
| 351 | `avm1_xscale_double_readback` | 8 | 0.9s |  |
| 352 | `avm2_activation_vtable_bounded` | 5 | 60.8s |  |
| 353 | `avm2_agi_shell` | 6 | 1.2s |  |
| 354 | `avm2_applyfilter_bevel_sample` | 441 | 17.7s |  |
| 355 | `avm2_applyfilter_glow_kernels` | 23 | 1.4s |  |
| 356 | `avm2_applyfilter_gradient_opaque` | 26 | 2.5s |  |
| 357 | `avm2_arc_joins_high` | 1 | 2.6s |  |
| 358 | `avm2_arc_joins_low` | 1 | 38.1s |  |
| 359 | `avm2_array_growth_bounded` | 5 | 1.8s |  |
| 360 | `avm2_autosize_center_tie` | 1 | 1.4s |  |
| 361 | `avm2_avm1_child_goto` | 79 | 1.4s |  |
| 362 | `avm2_avm1_child_unload` | 230 | 1.8s |  |
| 363 | `avm2_bitmap_keep` | 2 | 2.2s |  |
| 364 | `avm2_bitmap_objects_high` | 1 | 1.5s |  |
| 365 | `avm2_bitmap_objects_low` | 1 | 48.5s |  |
| 366 | `avm2_bitmap_paint_snap` | 1 | 30.6s |  |
| 367 | `avm2_bitmap_points` | 64 | 2.4s |  |
| 368 | `avm2_bitmapdata_draw_edittext_box` | 5 | 1.0s |  |
| 369 | `avm2_bitmapdata_draw_filtered` | 13 | 1.2s |  |
| 370 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 2.1s |  |
| 371 | `avm2_bitmapdata_draw_textfield` | 5 | 1.5s |  |
| 372 | `avm2_bitmapdata_palettemap_index` | 5 | 1.0s |  |
| 373 | `avm2_blend_alpha` | 110 | 1.4s |  |
| 374 | `avm2_blend_transparent_ends` | 88 | 1.4s |  |
| 375 | `avm2_callproplex_this` | 3 | 0.8s |  |
| 376 | `avm2_child_bitmap_fill_high` | 1 | 1.5s |  |
| 377 | `avm2_child_bitmap_fill_low` | 2 | 1.2s |  |
| 378 | `avm2_child_shapes_high` | 1 | 1.7s |  |
| 379 | `avm2_child_shapes_low` | 2 | 1.6s |  |
| 380 | `avm2_child_simplebutton` | 10 | 1.4s |  |
| 381 | `avm2_concat_identity` | 11 | 1.0s |  |
| 382 | `avm2_contextmenu_stub` | 4 | 0.9s |  |
| 383 | `avm2_cubic_split` | 0 | 1.1s |  |
| 384 | `avm2_curve_split` | 0 | 1.1s |  |
| 385 | `avm2_date_clock_changes` | 19 | 62.7s |  |
| 386 | `avm2_definetext_matrix` | 0 | 2.4s |  |
| 387 | `avm2_displacement_modes` | 1 | 46.2s |  |
| 388 | `avm2_display_followups` | 48 | 1.7s |  |
| 389 | `avm2_draw_blurred_brush` | 1 | 1.7s |  |
| 390 | `avm2_draw_translucent_gradient` | 25 | 1.5s |  |
| 391 | `avm2_draw_triangles_bounds` | 9 | 2.7s |  |
| 392 | `avm2_drawapi_stroke_snap` | 1 | 1.5s |  |
| 393 | `avm2_e4x_parse_bounded` | 18 | 2.8s |  |
| 394 | `avm2_edittext_placed_cxform` | 0 | 1.2s |  |
| 395 | `avm2_edittext_selection_cxform` | 2 | 2.1s |  |
| 396 | `avm2_embed_bytearray` | 2 | 1.3s |  |
| 397 | `avm2_external_interface_unavailable` | 8 | 1.2s |  |
| 398 | `avm2_findprop_this_resolution` | 13 | 1.3s |  |
| 399 | `avm2_gc_dynprop_tombstone_purge` | 8 | 1.5s |  |
| 400 | `avm2_gc_string_concat_reclaim` | 10 | 1.4s |  |
| 401 | `avm2_gc_string_survives_collect` | 9 | 1.3s |  |
| 402 | `avm2_goto_catchup_scale` | 4 | 1.6s |  |
| 403 | `avm2_gradient_after_bitmap_high` | 1 | 1.4s |  |
| 404 | `avm2_gradient_after_bitmap_low` | 1 | 1.2s |  |
| 405 | `avm2_gradient_radial_spread` | 385 | 3.2s |  |
| 406 | `avm2_gradient_spread_ties` | 2017 | 1.4s |  |
| 407 | `avm2_gradient_ties` | 324 | 1.3s |  |
| 408 | `avm2_gradient_wide_ties` | 361 | 1.3s |  |
| 409 | `avm2_graphics_runtime` | 7 | 1.0s |  |
| 410 | `avm2_group_alpha_cab` | 0 | 1.1s |  |
| 411 | `avm2_group_alpha_filter_cm` | 0 | 0.9s |  |
| 412 | `avm2_group_alpha_layer_aadd` | 0 | 0.9s |  |
| 413 | `avm2_group_alpha_layer_inner` | 0 | 0.9s |  |
| 414 | `avm2_group_alpha_multiply` | 0 | 0.6s |  |
| 415 | `avm2_group_alpha_shadow_shape_a50` | 0 | 1.1s |  |
| 416 | `avm2_hole_ties` | 85 | 1.6s |  |
| 417 | `avm2_html_img_loadcount` | 39 | 1.1s |  |
| 418 | `avm2_json_roundtrip_bounded` | 13 | 2.0s |  |
| 419 | `avm2_layer_group_alpha` | 0 | 39.8s |  |
| 420 | `avm2_layer_group_alpha_high` | 0 | 1.2s |  |
| 421 | `avm2_layer_group_alpha_transparency` | 0 | 0.6s |  |
| 422 | `avm2_layer_group_erase` | 0 | 0.9s |  |
| 423 | `avm2_layer_group_erase_high` | 0 | 0.9s |  |
| 424 | `avm2_layer_group_filtered_child` | 0 | 46.2s |  |
| 425 | `avm2_layer_group_overlap_alpha` | 0 | 34.2s |  |
| 426 | `avm2_load_order` | 205 | 1.6s |  |
| 427 | `avm2_loader_stub` | 5 | 0.9s |  |
| 428 | `avm2_localconnection_domain` | 4 | 0.7s |  |
| 429 | `avm2_localconnection_from_complete` | 67 | 1.3s |  |
| 430 | `avm2_localconnection_no_listener` | 64 | 1.0s |  |
| 431 | `avm2_mask_edges_high` | 1 | 1.3s |  |
| 432 | `avm2_mask_removal_script` | 6 | 1.1s |  |
| 433 | `avm2_minified_bitmap_high` | 1 | 1.2s |  |
| 434 | `avm2_minified_bitmap_low` | 1 | 0.8s |  |
| 435 | `avm2_minified_bitmap_timeline_high` | 0 | 0.7s |  |
| 436 | `avm2_minified_bitmap_timeline_low` | 0 | 21.9s |  |
| 437 | `avm2_misc_rules` | 46 | 1.8s |  |
| 438 | `avm2_morph` | 8 | 0.9s |  |
| 439 | `avm2_morph_gradient_spread_high` | 1 | 0.9s |  |
| 440 | `avm2_morph_gradient_spread_low` | 1 | 0.8s |  |
| 441 | `avm2_morph_paints_high` | 1 | 0.8s |  |
| 442 | `avm2_morph_paints_low` | 1 | 0.7s |  |
| 443 | `avm2_netstream_events` | 92 | 1.4s |  |
| 444 | `avm2_parent_child_render` | 11 | 63.4s |  |
| 445 | `avm2_parent_child_static_text` | 12 | 1.8s |  |
| 446 | `avm2_parent_child_symbol_stride` | 6 | 3.0s |  |
| 447 | `avm2_parent_child_symbolclass_domain` | 12 | 1.5s |  |
| 448 | `avm2_pen_rounding` | 211 | 1.8s |  |
| 449 | `avm2_pixel_dissolve_order` | 119 | 1.3s |  |
| 450 | `avm2_pixelbounds_offlist` | 13 | 1.2s |  |
| 451 | `avm2_reflect_trait_hooks` | 30 | 1.6s |  |
| 452 | `avm2_rotation3d` | 48 | 1.3s |  |
| 453 | `avm2_sharedobject_flushstatus` | 4 | 1.1s |  |
| 454 | `avm2_simplebutton_click` | 2 | 1.3s |  |
| 455 | `avm2_slot_default_template` | 34 | 1.4s |  |
| 456 | `avm2_sort_int_atoms` | 67 | 1.6s |  |
| 457 | `avm2_sort_int_atoms_32bit` | 67 | 1.2s |  |
| 458 | `avm2_sound_bytes_and_group_format` | 27 | 1.7s |  |
| 459 | `avm2_static_and_store_slots` | 14 | 1.4s |  |
| 460 | `avm2_static_text` | 6 | 1.2s |  |
| 461 | `avm2_strbuf_stale_prefix` | 21 | 1.3s |  |
| 462 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 1.6s |  |
| 463 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 1.4s |  |
| 464 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 61.1s |  |
| 465 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 1.2s |  |
| 466 | `avm2_stroke_curve_scale_s1s4` | 17 | 1.6s |  |
| 467 | `avm2_stroke_translucent_round` | 1 | 1.3s |  |
| 468 | `avm2_system_memory_getters` | 7 | 1.3s |  |
| 469 | `avm2_text_high` | 1 | 3.1s |  |
| 470 | `avm2_textfield_default_after_edit_v11` | 26 | 1.3s |  |
| 471 | `avm2_textfield_default_after_edit_v9` | 26 | 0.8s |  |
| 472 | `avm2_textfield_edit_selection_v14` | 38 | 1.4s |  |
| 473 | `avm2_textfield_edit_selection_v15` | 38 | 0.8s |  |
| 474 | `avm2_textfield_replace_caret_v10` | 13 | 1.5s |  |
| 475 | `avm2_textfield_replace_caret_v11` | 13 | 0.8s |  |
| 476 | `avm2_textfield_replace_selection_v10` | 14 | 1.2s |  |
| 477 | `avm2_textfield_replace_selection_v38` | 14 | 0.7s |  |
| 478 | `avm2_textfield_script_edits` | 21 | 2.6s |  |
| 479 | `avm2_textline_recreate_reset` | 2 | 1.1s |  |
| 480 | `avm2_thick_curve_paint` | 0 | 1.4s |  |
| 481 | `avm2_thick_stroke_hit` | 101 | 4.8s |  |
| 482 | `avm2_thick_stroke_paint` | 0 | 1.3s |  |
| 483 | `avm2_tight_quadratics` | 17 | 1.5s |  |
| 484 | `avm2_timeline_gradients` | 7 | 2.1s |  |
| 485 | `avm2_timeline_solid` | 6 | 1.9s |  |
| 486 | `avm2_timeline_stroke_gradient` | 9 | 2.0s |  |
| 487 | `avm2_timeline_text` | 4 | 1.4s |  |
| 488 | `avm2_timer_stack_trace` | 13 | 1.0s |  |
| 489 | `avm2_tolerant_verify_quarantine` | 2 | 0.9s |  |
| 490 | `avm2_turned_bitmap_high` | 41 | 1.4s |  |
| 491 | `avm2_turned_bitmap_low` | 41 | 1.1s |  |
| 492 | `avm2_turned_container` | 18 | 1.0s |  |
| 493 | `avm2_turned_gradient_ties` | 2017 | 1.2s |  |
| 494 | `avm2_turned_layers_high` | 10 | 5.7s |  |
| 495 | `avm2_turned_layers_low` | 3 | 5.3s |  |
| 496 | `avm2_turned_more_high` | 44 | 1.2s |  |
| 497 | `avm2_turned_more_low` | 40 | 1.2s |  |
| 498 | `avm2_turned_paint` | 0 | 0.9s |  |
| 499 | `avm2_turned_query` | 86 | 1.0s |  |
| 500 | `avm2_turned_text` | 10 | 1.3s |  |
| 501 | `avm2_turned_vary_high` | 19 | 1.3s |  |
| 502 | `avm2_turned_vary_low` | 13 | 70.8s |  |
| 503 | `avm2_typed_nulls` | 38 | 41.0s |  |
| 504 | `avm2_typed_value_ops` | 30 | 1.8s |  |
| 505 | `avm2_weak_dictionary_keys` | 120 | 1.8s |  |
| 506 | `avm2_weak_key_cycles` | 45 | 1.4s |  |
| 507 | `avm2_weak_key_kinds` | 311 | 1.7s |  |
| 508 | `avm2_xml_default_ns_names` | 167 | 8.0s |  |
| 509 | `avm2_xml_property_queries` | 441 | 33.5s |  |
| 510 | `bitmap_pool_layer_cap` | 1 | 1.6s |  |
| 511 | `blend_levels` | 0 | 30.5s |  |
| 512 | `blend_levels_high` | 0 | 1.0s |  |
| 513 | `broadcast_cross_swf_version` | 4 | 1.1s |  |
| 514 | `broadcast_type1_args` | 14 | 0.8s |  |
| 515 | `cached_button_low` | 0 | 0.9s |  |
| 516 | `cached_disc_low` | 0 | 0.9s |  |
| 517 | `coerce_cross_swf_version` | 7 | 1.0s |  |
| 518 | `coerce_recursion_guard` | 1 | 0.8s |  |
| 519 | `coerce_type1_args` | 9 | 0.8s |  |
| 520 | `convertfloat_type1_this` | 3 | 0.8s |  |
| 521 | `ctor_before_first_call_locals` | 5 | 0.8s |  |
| 522 | `ei_closure_scope_order` | 7 | 0.9s |  |
| 523 | `ei_cross_swf_version` | 2 | 0.7s |  |
| 524 | `ei_mc_this_receiver` | 5 | 0.8s |  |
| 525 | `ei_type1_args` | 7 | 0.7s |  |
| 526 | `enterframe_type1_args` | 8 | 0.9s |  |
| 527 | `fn_call_builtin_type1_args` | 10 | 0.7s |  |
| 528 | `fn_call_type1_args` | 7 | 0.7s |  |
| 529 | `fn_empty_method_type1_args` | 10 | 0.7s |  |
| 530 | `group_alpha_cab` | 0 | 0.8s |  |
| 531 | `group_alpha_filter_cm` | 0 | 0.7s |  |
| 532 | `group_alpha_layer_aadd` | 0 | 0.7s |  |
| 533 | `group_alpha_layer_inner` | 0 | 0.7s |  |
| 534 | `group_alpha_multiply` | 0 | 0.3s |  |
| 535 | `group_alpha_shadow_shape_a50` | 0 | 0.7s |  |
| 536 | `layer_group_alpha_transparency` | 0 | 0.4s |  |
| 537 | `layer_group_filtered_child` | 0 | 0.7s |  |
| 538 | `layer_group_in_add_alpha` | 0 | 33.9s |  |
| 539 | `layer_group_overlap_alpha` | 0 | 0.8s |  |
| 540 | `layer_group_overlap_erase` | 0 | 0.4s |  |
| 541 | `lc_method_type1_args` | 7 | 0.8s |  |
| 542 | `lc_onstatus_type1_args` | 3 | 0.6s |  |
| 543 | `lowq_avm2_text` | 1 | 47.3s |  |
| 544 | `lowq_avm2_twip_round` | 0 | 1.0s |  |
| 545 | `lowq_cap_probe` | 1 | 1.1s |  |
| 546 | `lowq_cubics_probe` | 1 | 1.1s |  |
| 547 | `lowq_curve_probe` | 1 | 1.0s |  |
| 548 | `lowq_fill_edges` | 0 | 0.6s |  |
| 549 | `lowq_flat_probe` | 1 | 1.0s |  |
| 550 | `lowq_glyph_probe_df2` | 0 | 0.9s |  |
| 551 | `lowq_glyph_probe_df3` | 0 | 0.6s |  |
| 552 | `lowq_gradient_orient_probe` | 0 | 0.7s |  |
| 553 | `lowq_join_probe` | 1 | 0.9s |  |
| 554 | `lowq_joins2_probe` | 1 | 1.0s |  |
| 555 | `lowq_limits_probe` | 1 | 1.2s |  |
| 556 | `lowq_pen_ties` | 0 | 0.8s |  |
| 557 | `lowq_sample_point_probe` | 0 | 0.6s |  |
| 558 | `lowq_scaled_strokes` | 0 | 0.6s |  |
| 559 | `lowq_scaled_strokes_1_5x` | 0 | 0.5s |  |
| 560 | `lowq_scrollrect_crop` | 1 | 1.2s |  |
| 561 | `lowq_square_miter_probe` | 1 | 1.1s |  |
| 562 | `lowq_static_text` | 0 | 26.9s |  |
| 563 | `lowq_stroke_probe` | 0 | 0.9s |  |
| 564 | `lowq_thick_curves_probe` | 1 | 46.4s |  |
| 565 | `lowq_thin_bends_probe` | 1 | 0.9s |  |
| 566 | `lowq_thin_curve_probe` | 1 | 1.0s |  |
| 567 | `lowq_tsnap_tie_probe` | 0 | 0.7s |  |
| 568 | `lowq_turnback_probe` | 1 | 0.9s |  |
| 569 | `lowq_twip_round` | 0 | 0.7s |  |
| 570 | `lowq_wide_joins_probe` | 1 | 2.3s |  |
| 571 | `lv_cross_swf_version` | 5 | 0.7s |  |
| 572 | `lv_ondata_type1_args` | 3 | 0.6s |  |
| 573 | `mask_nested_intersect` | 1 | 0.6s |  |
| 574 | `mask_sibling_union` | 1 | 0.6s |  |
| 575 | `mc_event_cross_swf_version` | 4 | 0.6s |  |
| 576 | `mc_event_type1_args` | 3 | 0.5s |  |
| 577 | `mc_method_v5_caller_gate` | 4 | 0.6s |  |
| 578 | `mc_resolve_type1_args` | 6 | 0.5s |  |
| 579 | `method_type1_args` | 10 | 0.5s |  |
| 580 | `nc_onstatus_closure` | 2 | 0.6s |  |
| 581 | `nc_onstatus_type1_args` | 3 | 0.5s |  |
| 582 | `onconstruct_cross_swf_version` | 4 | 1.1s |  |
| 583 | `onconstruct_type1_args` | 6 | 0.8s |  |
| 584 | `onload_type1_args` | 7 | 0.9s |  |
| 585 | `onunload_type1_args` | 6 | 0.8s |  |
| 586 | `onunload_type1_local_frame` | 2 | 0.7s |  |
| 587 | `resolve_type1_args` | 13 | 0.8s |  |
| 588 | `root_enterframe_cross_swf_version` | 3 | 0.9s |  |
| 589 | `sort_comparator_captured_scope` | 2 | 0.9s |  |
| 590 | `sort_comparator_type1_args` | 5 | 0.8s |  |
| 591 | `string_prim_method_type1_args` | 19 | 0.8s |  |
| 592 | `text_curved_mask_high` | 0 | 1.1s |  |
| 593 | `timer_cross_swf_version` | 3 | 0.9s |  |
| 594 | `timer_type1_args` | 14 | 0.9s |  |
| 595 | `watch_cross_swf_version` | 6 | 0.9s |  |
| 596 | `watch_mc_reentrant_setmember` | 3 | 0.5s |  |
| 597 | `watch_mc_type1_args` | 7 | 0.8s |  |
| 598 | `watch_setmember_type1_args` | 7 | 0.8s |  |
| 599 | `watch_timeline_named_params` | 4 | 0.8s |  |
| 600 | `watch_timeline_reentrant` | 3 | 0.8s |  |
| 601 | `xml_onload_type1_args` | 3 | 0.9s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**6 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `avm2_gradient_focal_steps` | 99.4% | 160 | 161 | 1 |  |
| 2 | `avm1_translucent_bitmap_high` | 75.5% | 37 | 49 | 12 |  |
| 3 | `avm1_translucent_bitmap_low` | 75.5% | 37 | 49 | 12 |  |
| 4 | `avm2_translucent_bitmap_high` | 75.5% | 37 | 49 | 12 |  |
| 5 | `avm2_translucent_bitmap_low` | 75.5% | 37 | 49 | 12 |  |
| 6 | `avm1_draw_blend_modes` | 72.8% | 91 | 125 | 34 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**6 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `avm2_gradient_focal_steps` | 99.4% | 160/161 | 161 | 161 |  |
| 2 | `avm1_translucent_bitmap_high` | 75.5% | 37/49 | 49 | 49 |  |
| 3 | `avm1_translucent_bitmap_low` | 75.5% | 37/49 | 49 | 49 |  |
| 4 | `avm2_translucent_bitmap_high` | 75.5% | 37/49 | 49 | 49 |  |
| 5 | `avm2_translucent_bitmap_low` | 75.5% | 37/49 | 49 | 49 |  |
| 6 | `avm1_draw_blend_modes` | 72.8% | 91/125 | 125 | 125 |  |
