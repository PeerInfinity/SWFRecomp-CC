# Ruffle Test Results (Filtered)

**Date**: 2026-12-25 17:59 UTC

**Git SHA**: `3974aed132`

**Run Duration**: 47m 40s

**Filtered**: 0 tests ignored out of 616 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 616 |
| Passing | **611** (99.2%) |
| Failing | 5 |
| Total expected lines | 19450 |
| Matching lines | 19401 (99.7%) |
| Mismatched lines | 49 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 5 | 100.0% |

## Passing Tests

**611 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `array_element_type1_args` | 7 | 2.8s |  |
| 2 | `array_method_type1_args` | 7 | 2.5s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 9.8s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 2.9s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 2.9s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 2.8s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 2.9s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 2.9s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 2.8s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 2.8s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 2.7s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 2.4s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 2.7s |  |
| 14 | `avm1_array_native_own_method` | 8 | 2.6s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 2.6s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 2.2s |  |
| 17 | `avm1_attach_bitmap_high` | 1 | 4.1s |  |
| 18 | `avm1_attach_bitmap_low` | 1 | 41.4s |  |
| 19 | `avm1_attach_clipevent_enterframe` | 11 | 3.1s |  |
| 20 | `avm1_attach_from_stopped_root_enterframe` | 13 | 2.9s |  |
| 21 | `avm1_attach_timeline_frame_order` | 82 | 5.7s |  |
| 22 | `avm1_attached_clip_button_click` | 13 | 3.0s |  |
| 23 | `avm1_attached_clip_color` | 2 | 7.5s |  |
| 24 | `avm1_attached_clip_goto_play` | 14 | 3.3s |  |
| 25 | `avm1_attached_clip_goto_play_nonroot` | 14 | 2.6s |  |
| 26 | `avm1_attached_clip_hidden_capture` | 6 | 3.2s |  |
| 27 | `avm1_attached_clip_holder_render` | 1 | 2.6s |  |
| 28 | `avm1_attached_clip_natural_timeline` | 34 | 3.3s |  |
| 29 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 2.6s |  |
| 30 | `avm1_attached_clip_samename_child` | 32 | 3.2s |  |
| 31 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 3.0s |  |
| 32 | `avm1_attached_clip_selfgoto_trace` | 14 | 3.4s |  |
| 33 | `avm1_attached_clip_tagorder` | 34 | 2.7s |  |
| 34 | `avm1_attached_clip_tagorder_nonroot` | 34 | 2.4s |  |
| 35 | `avm1_attached_clip_tagorder_po3` | 34 | 2.5s |  |
| 36 | `avm1_attached_clip_tagorder_ratio` | 34 | 2.5s |  |
| 37 | `avm1_attached_clip_timeline_child_parent` | 6 | 2.8s |  |
| 38 | `avm1_attached_one_frame_enterframe` | 21 | 2.9s |  |
| 39 | `avm1_bare_depth_methods_v7_gate` | 6 | 2.7s |  |
| 40 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 2.4s |  |
| 41 | `avm1_bare_mc_method_scope` | 19 | 3.0s |  |
| 42 | `avm1_bitmap_keep` | 2 | 6.3s |  |
| 43 | `avm1_bitmap_nearest_tie_stage` | 1 | 5.5s |  |
| 44 | `avm1_bitmapdata_draw_child_color` | 5 | 2.2s |  |
| 45 | `avm1_bitmapdata_draw_edittext` | 3 | 2.0s |  |
| 46 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 2.1s |  |
| 47 | `avm1_blur_edges_q1` | 77 | 11.1s |  |
| 48 | `avm1_blur_edges_q2` | 77 | 10.5s |  |
| 49 | `avm1_blur_no_pass_and_edges` | 13 | 2.5s |  |
| 50 | `avm1_browser_eager_init` | 10 | 2.2s |  |
| 51 | `avm1_browser_gated_color` | 3 | 1.9s |  |
| 52 | `avm1_browser_gated_depth` | 7 | 1.9s |  |
| 53 | `avm1_browser_gated_textfield` | 7 | 1.9s |  |
| 54 | `avm1_browser_parked_frame` | 7 | 2.3s |  |
| 55 | `avm1_button_members_swf6` | 35 | 2.1s |  |
| 56 | `avm1_button_members_swf7` | 35 | 1.7s |  |
| 57 | `avm1_button_members_swf8` | 35 | 1.9s |  |
| 58 | `avm1_button_members_swf9` | 35 | 1.8s |  |
| 59 | `avm1_button_pick_order` | 9 | 2.8s |  |
| 60 | `avm1_button_rewind_hitonly` | 1 | 2.0s |  |
| 61 | `avm1_button_rewind_hitonly_control` | 1 | 1.9s |  |
| 62 | `avm1_button_rewind_named` | 1 | 1.9s |  |
| 63 | `avm1_button_rewind_named_control` | 1 | 1.9s |  |
| 64 | `avm1_button_rewind_over` | 1 | 2.5s |  |
| 65 | `avm1_button_rewind_over_control` | 1 | 2.3s |  |
| 66 | `avm1_button_rewind_two` | 1 | 2.2s |  |
| 67 | `avm1_button_rewind_two_control` | 1 | 2.1s |  |
| 68 | `avm1_button_textfield_path_binding` | 4 | 3.9s |  |
| 69 | `avm1_child_bitmap_fill_high` | 1 | 2.5s |  |
| 70 | `avm1_child_bitmap_fill_low` | 1 | 7.2s |  |
| 71 | `avm1_child_shapes_high` | 1 | 6.4s |  |
| 72 | `avm1_child_shapes_low` | 1 | 2.5s |  |
| 73 | `avm1_child_timeline_advance` | 23 | 2.5s |  |
| 74 | `avm1_child_timeline_frame1_stop` | 7 | 2.4s |  |
| 75 | `avm1_child_timeline_holder_stop` | 26 | 2.4s |  |
| 76 | `avm1_child_timeline_loop` | 32 | 2.5s |  |
| 77 | `avm1_clip_state_reads` | 35 | 3.7s |  |
| 78 | `avm1_clipevent_root_goto_stopped` | 3 | 2.4s |  |
| 79 | `avm1_clone_depth_overflow` | 3 | 2.9s |  |
| 80 | `avm1_clone_depth_removed_reuse` | 4 | 2.1s |  |
| 81 | `avm1_closure_base_clip_root_frame` | 5 | 2.4s |  |
| 82 | `avm1_closure_method_scope` | 7 | 2.3s |  |
| 83 | `avm1_create_text_field_depth` | 9 | 2.2s |  |
| 84 | `avm1_cxform_override_overflow` | 2 | 2.5s |  |
| 85 | `avm1_date_casts_us_pacific` | 357 | 20.3s |  |
| 86 | `avm1_date_clock_changes` | 19 | 4.1s |  |
| 87 | `avm1_definetext_matrix` | 0 | 7.6s |  |
| 88 | `avm1_device_edittext_xscale` | 7 | 3.0s |  |
| 89 | `avm1_display_filter_growth_edge_scale` | 0 | 3.5s |  |
| 90 | `avm1_display_prop_coercion` | 36 | 3.1s |  |
| 91 | `avm1_drag_pick_up_again` | 7 | 3.2s |  |
| 92 | `avm1_draw_blend_modes` | 125 | 40.9s |  |
| 93 | `avm1_draw_text` | 1 | 18.6s |  |
| 94 | `avm1_drawapi_stroke_snap` | 1 | 3.2s |  |
| 95 | `avm1_drawing_stroke_scale` | 0 | 5.5s |  |
| 96 | `avm1_dynclip_color_transform` | 2 | 3.5s |  |
| 97 | `avm1_edittext_border_subpixel` | 1 | 3.0s |  |
| 98 | `avm1_edittext_cut_copy_selection` | 9 | 3.2s |  |
| 99 | `avm1_edittext_html_delete_runs` | 4 | 3.1s |  |
| 100 | `avm1_edittext_html_typed_runs` | 3 | 3.0s |  |
| 101 | `avm1_edittext_maxchars_clips_insertion` | 4 | 2.7s |  |
| 102 | `avm1_edittext_path_variable_same_frame` | 11 | 2.9s |  |
| 103 | `avm1_edittext_path_variable_scope` | 10 | 3.0s |  |
| 104 | `avm1_edittext_placed_cxform` | 0 | 2.9s |  |
| 105 | `avm1_edittext_placed_cxform_script` | 3 | 2.7s |  |
| 106 | `avm1_edittext_restrict_onchanged` | 6 | 3.0s |  |
| 107 | `avm1_edittext_rotated_borders` | 0 | 2.9s |  |
| 108 | `avm1_edittext_rotated_color` | 0 | 2.9s |  |
| 109 | `avm1_edittext_rotated_glyphs` | 0 | 2.9s |  |
| 110 | `avm1_edittext_rotated_paragraph` | 0 | 2.9s |  |
| 111 | `avm1_edittext_scaled_glyphs` | 0 | 2.7s |  |
| 112 | `avm1_edittext_tab_render` | 1 | 3.0s |  |
| 113 | `avm1_edittext_tabstops_metric` | 9 | 3.0s |  |
| 114 | `avm1_edittext_wordwrap_render` | 5 | 3.0s |  |
| 115 | `avm1_embed_mixed_style_v15` | 17 | 3.1s |  |
| 116 | `avm1_embed_mixed_style_v8` | 17 | 2.9s |  |
| 117 | `avm1_embed_smalltext_textwidth_v6` | 87 | 10.7s |  |
| 118 | `avm1_empty_clip_drawing_depth_order` | 1 | 3.1s |  |
| 119 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 3.2s |  |
| 120 | `avm1_enterframe_root_goto_opcode` | 7 | 2.9s |  |
| 121 | `avm1_enterframe_root_nextframe` | 22 | 3.3s |  |
| 122 | `avm1_enterframe_sprite_nextframe` | 16 | 3.0s |  |
| 123 | `avm1_eval_path_primitive` | 36 | 2.9s |  |
| 124 | `avm1_exec_order_attached_selfremove` | 18 | 3.5s |  |
| 125 | `avm1_exec_order_dynamic_eligible` | 35 | 3.2s |  |
| 126 | `avm1_exec_order_sibling_interleave` | 38 | 3.4s |  |
| 127 | `avm1_filter_list_overflow` | 2 | 2.2s |  |
| 128 | `avm1_flash_misc_capture` | 19 | 2.2s |  |
| 129 | `avm1_func2_param_register_oob` | 4 | 1.7s |  |
| 130 | `avm1_gnash_flash_probes` | 63 | 2.0s |  |
| 131 | `avm1_gnash_flash_probes_v5` | 77 | 1.5s |  |
| 132 | `avm1_gnash_flash_probes_v6` | 63 | 1.6s |  |
| 133 | `avm1_goto_backward_enterframe_once` | 22 | 1.8s |  |
| 134 | `avm1_goto_current_frame_clip` | 23 | 2.2s |  |
| 135 | `avm1_goto_current_frame_root` | 22 | 1.9s |  |
| 136 | `avm1_goto_skipped_init_call` | 6 | 1.9s |  |
| 137 | `avm1_goto_skipped_init_script` | 5 | 1.9s |  |
| 138 | `avm1_goto_skipped_init_timer` | 6 | 2.0s |  |
| 139 | `avm1_goto_target_child_order_gotoscript` | 6 | 1.9s |  |
| 140 | `avm1_goto_target_child_order_interval` | 7 | 2.0s |  |
| 141 | `avm1_goto_target_child_order_normal` | 5 | 2.0s |  |
| 142 | `avm1_gradient_after_bitmap_high` | 1 | 1.9s |  |
| 143 | `avm1_gradient_after_bitmap_low` | 1 | 26.4s |  |
| 144 | `avm1_hairline_scaled_instances` | 1 | 1.9s |  |
| 145 | `avm1_hitarea_claim` | 17 | 2.1s |  |
| 146 | `avm1_hittest_drawing_edge_rule` | 140 | 2.1s |  |
| 147 | `avm1_hittest_hairline` | 28 | 2.1s |  |
| 148 | `avm1_hittest_shape_stale_matrix` | 28 | 2.3s |  |
| 149 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 2.1s |  |
| 150 | `avm1_hittest_strokes` | 292 | 18.9s |  |
| 151 | `avm1_holder_drawing_under_children` | 1 | 2.1s |  |
| 152 | `avm1_inherited_button_handlers` | 22 | 2.1s |  |
| 153 | `avm1_init_first_proto_read_v6` | 8 | 1.9s |  |
| 154 | `avm1_init_first_proto_read_v7` | 8 | 1.7s |  |
| 155 | `avm1_init_first_proto_read_v8` | 8 | 1.6s |  |
| 156 | `avm1_jpeg3_alpha_bitmap` | 0 | 1.9s |  |
| 157 | `avm1_key_isdown_protected` | 8 | 1.9s |  |
| 158 | `avm1_lines_in_open_fill` | 1 | 2.0s |  |
| 159 | `avm1_list_growth_queued_constructor` | 23 | 2.3s |  |
| 160 | `avm1_loaded_bare_goto` | 17 | 2.4s |  |
| 161 | `avm1_loaded_bare_goto_seq` | 4 | 2.3s |  |
| 162 | `avm1_loaded_goto_play_deferred` | 31 | 2.3s |  |
| 163 | `avm1_loaded_image_high` | 2 | 4.0s |  |
| 164 | `avm1_loaded_image_low` | 2 | 30.7s |  |
| 165 | `avm1_loaded_movie_buttons` | 27 | 2.0s |  |
| 166 | `avm1_loaded_movie_input` | 47 | 1.9s |  |
| 167 | `avm1_loaded_movie_keys` | 16 | 1.8s |  |
| 168 | `avm1_loaded_movie_outer_goto` | 49 | 2.9s |  |
| 169 | `avm1_loaded_movie_spawn` | 33 | 2.4s |  |
| 170 | `avm1_loaded_order_create_vs_load` | 33 | 2.6s |  |
| 171 | `avm1_loaded_shell_consumers_seq` | 12 | 2.3s |  |
| 172 | `avm1_loaded_shell_root_lookup` | 4 | 2.2s |  |
| 173 | `avm1_loaded_timeline_holder` | 7 | 2.1s |  |
| 174 | `avm1_loaded_unload_deferred` | 5 | 2.2s |  |
| 175 | `avm1_loadvars_ondata_overflow` | 23 | 2.2s |  |
| 176 | `avm1_loadvars_root_goto` | 8 | 2.0s |  |
| 177 | `avm1_loadvars_root_goto_last_frame` | 8 | 1.8s |  |
| 178 | `avm1_long_text_layout` | 2 | 2.1s |  |
| 179 | `avm1_many_chars_registry` | 4 | 2.3s |  |
| 180 | `avm1_many_defs_registry` | 13 | 3.5s |  |
| 181 | `avm1_many_functions_registry` | 3 | 8.0s |  |
| 182 | `avm1_mask_edges_high` | 1 | 2.3s |  |
| 183 | `avm1_mc_button_unified_pick` | 21 | 2.3s |  |
| 184 | `avm1_mc_resolve` | 5 | 1.9s |  |
| 185 | `avm1_mc_super_native_probe` | 18 | 2.2s |  |
| 186 | `avm1_mcl_holder_totalframes` | 5 | 2.1s |  |
| 187 | `avm1_mcl_load_tick` | 15 | 2.2s |  |
| 188 | `avm1_method_scope_swf5` | 18 | 1.9s |  |
| 189 | `avm1_method_scope_swf6` | 21 | 2.0s |  |
| 190 | `avm1_method_scope_swf7` | 21 | 2.3s |  |
| 191 | `avm1_method_scope_swf8` | 21 | 1.9s |  |
| 192 | `avm1_minified_bitmap_timeline_high` | 0 | 6.1s |  |
| 193 | `avm1_morph_gradient_spread_high` | 1 | 2.4s |  |
| 194 | `avm1_morph_gradient_spread_low` | 1 | 5.2s |  |
| 195 | `avm1_morph_instances_ratio` | 2 | 2.4s |  |
| 196 | `avm1_morph_masks_high` | 1 | 2.4s |  |
| 197 | `avm1_morph_masks_low` | 1 | 3.0s |  |
| 198 | `avm1_morph_paints_high` | 1 | 2.5s |  |
| 199 | `avm1_morph_paints_low` | 1 | 3.5s |  |
| 200 | `avm1_morph_shapes_high` | 1 | 2.4s |  |
| 201 | `avm1_morph_shapes_low` | 1 | 1.9s |  |
| 202 | `avm1_morph_ties_high` | 1 | 2.4s |  |
| 203 | `avm1_morph_ties_low` | 1 | 1.9s |  |
| 204 | `avm1_native_identity_probe_swf5` | 43 | 2.3s |  |
| 205 | `avm1_native_identity_probe_swf6` | 43 | 1.9s |  |
| 206 | `avm1_native_identity_probe_swf7` | 43 | 1.9s |  |
| 207 | `avm1_native_identity_probe_swf8` | 43 | 1.9s |  |
| 208 | `avm1_native_identity_v6root_v8child` | 92 | 6.8s |  |
| 209 | `avm1_native_identity_v8` | 46 | 5.6s |  |
| 210 | `avm1_native_identity_v8root_v6child` | 92 | 3.3s |  |
| 211 | `avm1_native_instance_layout` | 12 | 2.0s |  |
| 212 | `avm1_native_instances_v15` | 22 | 2.8s |  |
| 213 | `avm1_native_instances_v6` | 22 | 1.7s |  |
| 214 | `avm1_native_instances_v8` | 22 | 1.7s |  |
| 215 | `avm1_native_residue_probe_swf5` | 24 | 2.0s |  |
| 216 | `avm1_native_residue_probe_swf6` | 24 | 1.7s |  |
| 217 | `avm1_native_residue_probe_swf8` | 24 | 1.6s |  |
| 218 | `avm1_native_script_v6child_v6root` | 31 | 2.4s |  |
| 219 | `avm1_native_script_v6child_v8root` | 31 | 1.7s |  |
| 220 | `avm1_native_script_v8child_v6root` | 31 | 2.1s |  |
| 221 | `avm1_native_script_v8child_v8root` | 31 | 1.7s |  |
| 222 | `avm1_nested_child_swapdepths_remove` | 8 | 2.0s |  |
| 223 | `avm1_nested_po3_filters` | 12 | 2.7s |  |
| 224 | `avm1_netstream_seek` | 27 | 2.0s |  |
| 225 | `avm1_onunload_setvar_scope` | 5 | 2.0s |  |
| 226 | `avm1_parent_as3_child_payload` | 2 | 2.1s |  |
| 227 | `avm1_parent_child_bitmap` | 5 | 2.1s |  |
| 228 | `avm1_parent_child_bitmap_fill` | 3 | 2.2s |  |
| 229 | `avm1_parent_child_modify_place` | 5 | 2.1s |  |
| 230 | `avm1_parent_child_morph` | 8 | 2.1s |  |
| 231 | `avm1_parent_child_render` | 7 | 2.1s |  |
| 232 | `avm1_parent_child_sprite_meta` | 8 | 2.3s |  |
| 233 | `avm1_parent_child_text` | 8 | 5.6s |  |
| 234 | `avm1_pen_rounding` | 109 | 2.1s |  |
| 235 | `avm1_pixelbounds_dynamic_child` | 1 | 1.9s |  |
| 236 | `avm1_place_occupied_depth_swf5` | 6 | 2.0s |  |
| 237 | `avm1_placed_drawing_color` | 1 | 2.5s |  |
| 238 | `avm1_placed_onconstruct_inherited` | 6 | 2.0s |  |
| 239 | `avm1_po3_cm_alpha_bias_edge` | 0 | 2.1s |  |
| 240 | `avm1_po3_cm_folded_clear` | 1 | 2.1s |  |
| 241 | `avm1_po3_cm_live_under_cxform` | 0 | 2.0s |  |
| 242 | `avm1_po3_color_matrix_live` | 0 | 2.1s |  |
| 243 | `avm1_po3_color_matrix_live_clear` | 1 | 2.0s |  |
| 244 | `avm1_po3_color_matrix_live_nested` | 0 | 2.0s |  |
| 245 | `avm1_product_launch` | 13 | 1.9s |  |
| 246 | `avm1_remove_place_clip_actions` | 55 | 2.8s |  |
| 247 | `avm1_remove_place_rename_pending_unload` | 32 | 2.4s |  |
| 248 | `avm1_remove_same_name_other_parent` | 4 | 2.1s |  |
| 249 | `avm1_remove_unload_finalize_overflow` | 4 | 4.2s |  |
| 250 | `avm1_removed_clip_dprops_gc` | 14 | 2.1s |  |
| 251 | `avm1_replace_sprite_keeps_clip` | 36 | 2.6s |  |
| 252 | `avm1_resolve_dotted_getvariable` | 13 | 2.0s |  |
| 253 | `avm1_rewind_instance_numbers_button` | 1 | 2.0s |  |
| 254 | `avm1_rewind_instance_numbers_button_control` | 1 | 1.9s |  |
| 255 | `avm1_rewind_instance_numbers_sprite` | 1 | 1.7s |  |
| 256 | `avm1_rewind_instance_numbers_sprite_control` | 1 | 1.7s |  |
| 257 | `avm1_rewind_instance_numbers_text` | 1 | 1.7s |  |
| 258 | `avm1_rewind_instance_numbers_text_control` | 1 | 1.7s |  |
| 259 | `avm1_rewind_ratio_instance_number` | 15 | 2.2s |  |
| 260 | `avm1_root_goto_enterframe` | 83 | 2.1s |  |
| 261 | `avm1_root_identity_and_playhead` | 3 | 2.0s |  |
| 262 | `avm1_root_nav_handler` | 130 | 2.2s |  |
| 263 | `avm1_root_nav_past_end` | 83 | 2.0s |  |
| 264 | `avm1_root_onload_child_order` | 11 | 2.1s |  |
| 265 | `avm1_root_onload_proto` | 7 | 2.0s |  |
| 266 | `avm1_rotation_matrix_fixed` | 7 | 2.0s |  |
| 267 | `avm1_runtime_filters` | 3 | 6.1s |  |
| 268 | `avm1_runtime_filters_cm_bitmap` | 5 | 2.3s |  |
| 269 | `avm1_scrollrect_made_clips` | 9 | 32.9s |  |
| 270 | `avm1_scrollrect_root_high` | 1 | 4.3s |  |
| 271 | `avm1_scrollrect_root_low` | 1 | 2.2s |  |
| 272 | `avm1_selfgoto_current_frame_opcode` | 8 | 2.1s |  |
| 273 | `avm1_set_new_text_format_color` | 4 | 2.0s |  |
| 274 | `avm1_set_new_text_format_instance` | 5 | 3.0s |  |
| 275 | `avm1_set_new_text_format_paragraph` | 12 | 3.1s |  |
| 276 | `avm1_set_new_text_format_render` | 5 | 7.6s |  |
| 277 | `avm1_set_new_text_format_size` | 5 | 2.8s |  |
| 278 | `avm1_sprite_goto_script_overflow` | 65 | 3.5s |  |
| 279 | `avm1_sprite_nav_past_end` | 3 | 3.0s |  |
| 280 | `avm1_sprite_nav_past_end_prev` | 1 | 2.9s |  |
| 281 | `avm1_string_targets_swf6` | 107 | 4.3s |  |
| 282 | `avm1_string_targets_swf8` | 107 | 2.5s |  |
| 283 | `avm1_stroke_hinting_caps` | 1 | 3.3s |  |
| 284 | `avm1_stroke_join_cap_snap` | 0 | 6.4s |  |
| 285 | `avm1_stroke_noscale_signed` | 0 | 4.1s |  |
| 286 | `avm1_stroke_pixel_snap` | 1 | 3.1s |  |
| 287 | `avm1_stroke_pixel_snap_matrix` | 0 | 3.6s |  |
| 288 | `avm1_stroke_seam_caps` | 1 | 3.3s |  |
| 289 | `avm1_stroke_style_id_order` | 1 | 3.0s |  |
| 290 | `avm1_stroke_turned_curves` | 0 | 3.2s |  |
| 291 | `avm1_stroke_turned_hinting` | 0 | 2.9s |  |
| 292 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 3.3s |  |
| 293 | `avm1_swf4_scale` | 56 | 3.1s |  |
| 294 | `avm1_swf5_string_bytes` | 72 | 3.2s |  |
| 295 | `avm1_swf6_case_insensitive_builtins` | 42 | 4.1s |  |
| 296 | `avm1_swf7_case_sensitive_builtins` | 40 | 1.8s |  |
| 297 | `avm1_tabindex_child_null` | 3 | 2.1s |  |
| 298 | `avm1_tabindex_clip_button_v6` | 28 | 2.2s |  |
| 299 | `avm1_tabindex_clip_button_v8` | 28 | 1.9s |  |
| 300 | `avm1_tabindex_fn2_root_raw` | 4 | 2.0s |  |
| 301 | `avm1_tabindex_fresh_child_coerce` | 4 | 2.0s |  |
| 302 | `avm1_tabindex_mtasc_class_main` | 6 | 2.2s |  |
| 303 | `avm1_tabindex_read_first_coerce` | 5 | 1.9s |  |
| 304 | `avm1_tabindex_textfield_v6` | 13 | 2.1s |  |
| 305 | `avm1_tabindex_textfield_v8` | 13 | 1.8s |  |
| 306 | `avm1_target_path_long` | 7 | 2.2s |  |
| 307 | `avm1_target_path_rules` | 126 | 2.4s |  |
| 308 | `avm1_textfield_attached_depth_order` | 1 | 6.1s |  |
| 309 | `avm1_textfield_ctor_shadow_swf6` | 2 | 2.1s |  |
| 310 | `avm1_textfield_ctor_shadow_swf7` | 2 | 1.8s |  |
| 311 | `avm1_textfield_delete_native_v6` | 40 | 2.2s |  |
| 312 | `avm1_textfield_delete_native_v8` | 40 | 1.8s |  |
| 313 | `avm1_textfield_layout_v6` | 44 | 4.6s |  |
| 314 | `avm1_textfield_layout_v7` | 44 | 1.9s |  |
| 315 | `avm1_textfield_layout_v8` | 44 | 2.3s |  |
| 316 | `avm1_textfield_restrict_empty_v10` | 31 | 3.4s |  |
| 317 | `avm1_textfield_restrict_empty_v6` | 31 | 1.7s |  |
| 318 | `avm1_textfield_restrict_empty_v8` | 31 | 1.6s |  |
| 319 | `avm1_textfield_restrict_empty_v9` | 31 | 1.6s |  |
| 320 | `avm1_textfield_scripted_edits_render` | 21 | 6.3s |  |
| 321 | `avm1_textfield_x_bounds_offset` | 10 | 1.9s |  |
| 322 | `avm1_textsnapshot_runs` | 71 | 3.3s |  |
| 323 | `avm1_thick_stroke` | 9 | 2.4s |  |
| 324 | `avm1_timeline_selfgoto_child_replace` | 27 | 2.4s |  |
| 325 | `avm1_timer_clock_model` | 12 | 2.2s |  |
| 326 | `avm1_timer_function_form_activation` | 3 | 1.9s |  |
| 327 | `avm1_timer_late_frame_check` | 29 | 2.4s |  |
| 328 | `avm1_timer_method_form` | 6 | 1.9s |  |
| 329 | `avm1_timer_native_method_play` | 3 | 1.8s |  |
| 330 | `avm1_timer_overflow` | 10 | 2.5s |  |
| 331 | `avm1_timer_root_goto_stopped_gs` | 3 | 1.8s |  |
| 332 | `avm1_timer_root_goto_stopped_nf` | 3 | 1.7s |  |
| 333 | `avm1_turned_gradient_ties` | 1009 | 5.2s |  |
| 334 | `avm1_turned_widths_high` | 0 | 2.9s |  |
| 335 | `avm1_two_frame_loop_rate` | 12 | 2.0s |  |
| 336 | `avm1_two_loads_swf6` | 5 | 1.9s |  |
| 337 | `avm1_two_loads_swf7` | 5 | 1.6s |  |
| 338 | `avm1_two_loads_swf8` | 3 | 1.6s |  |
| 339 | `avm1_type2_mc_receiver_dispatch` | 7 | 1.9s |  |
| 340 | `avm1_version_gating_observers_swf5` | 185 | 5.1s |  |
| 341 | `avm1_version_gating_observers_swf6` | 185 | 1.8s |  |
| 342 | `avm1_version_gating_observers_swf7` | 185 | 1.8s |  |
| 343 | `avm1_version_gating_presence_swf10` | 208 | 13.2s |  |
| 344 | `avm1_version_gating_presence_swf5` | 208 | 2.4s |  |
| 345 | `avm1_version_gating_presence_swf6` | 208 | 2.3s |  |
| 346 | `avm1_version_gating_presence_swf7` | 208 | 2.3s |  |
| 347 | `avm1_version_gating_presence_swf8` | 208 | 2.3s |  |
| 348 | `avm1_version_gating_writes_swf6` | 27 | 1.9s |  |
| 349 | `avm1_version_gating_writes_swf7` | 27 | 1.6s |  |
| 350 | `avm1_version_gating_writes_swf8` | 27 | 1.6s |  |
| 351 | `avm1_version_gating_writes_swf9` | 27 | 1.6s |  |
| 352 | `avm1_watch_long_name` | 9 | 1.8s |  |
| 353 | `avm1_watch_overflow` | 2 | 2.4s |  |
| 354 | `avm1_wrap_giveup_mixed_runs` | 2 | 1.9s |  |
| 355 | `avm1_xml_first_action_proto` | 2 | 2.3s |  |
| 356 | `avm1_xmlnode_first_action_proto` | 2 | 2.0s |  |
| 357 | `avm1_xscale_double_readback` | 8 | 2.4s |  |
| 358 | `avm2_activation_vtable_bounded` | 5 | 42.6s |  |
| 359 | `avm2_agi_shell` | 6 | 2.6s |  |
| 360 | `avm2_applyfilter_bevel_sample` | 441 | 18.0s |  |
| 361 | `avm2_applyfilter_glow_kernels` | 23 | 2.8s |  |
| 362 | `avm2_applyfilter_gradient_opaque` | 26 | 3.8s |  |
| 363 | `avm2_arc_joins_high` | 1 | 9.8s |  |
| 364 | `avm2_arc_joins_low` | 1 | 34.5s |  |
| 365 | `avm2_array_growth_bounded` | 5 | 3.1s |  |
| 366 | `avm2_autosize_center_tie` | 1 | 2.8s |  |
| 367 | `avm2_avm1_child_goto` | 79 | 2.8s |  |
| 368 | `avm2_avm1_child_unload` | 230 | 3.2s |  |
| 369 | `avm2_bitmap_keep` | 2 | 5.2s |  |
| 370 | `avm2_bitmap_objects_high` | 1 | 3.1s |  |
| 371 | `avm2_bitmap_objects_low` | 1 | 2.3s |  |
| 372 | `avm2_bitmap_paint_snap` | 1 | 2.8s |  |
| 373 | `avm2_bitmap_points` | 64 | 3.7s |  |
| 374 | `avm2_bitmapdata_draw_edittext_box` | 5 | 2.5s |  |
| 375 | `avm2_bitmapdata_draw_filtered` | 13 | 48.3s |  |
| 376 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 4.5s |  |
| 377 | `avm2_bitmapdata_draw_textfield` | 5 | 3.7s |  |
| 378 | `avm2_bitmapdata_palettemap_index` | 5 | 3.1s |  |
| 379 | `avm2_blend_alpha` | 110 | 3.6s |  |
| 380 | `avm2_blend_transparent_ends` | 88 | 3.6s |  |
| 381 | `avm2_callproplex_this` | 3 | 2.8s |  |
| 382 | `avm2_child_bitmap_fill_high` | 1 | 3.9s |  |
| 383 | `avm2_child_bitmap_fill_low` | 2 | 41.4s |  |
| 384 | `avm2_child_shapes_high` | 1 | 8.5s |  |
| 385 | `avm2_child_shapes_low` | 2 | 3.8s |  |
| 386 | `avm2_child_simplebutton` | 10 | 3.7s |  |
| 387 | `avm2_concat_identity` | 11 | 3.1s |  |
| 388 | `avm2_contextmenu_stub` | 4 | 3.0s |  |
| 389 | `avm2_cubic_split` | 0 | 4.0s |  |
| 390 | `avm2_curve_split` | 0 | 3.8s |  |
| 391 | `avm2_date_clock_changes` | 19 | 5.0s |  |
| 392 | `avm2_definetext_matrix` | 0 | 3.2s |  |
| 393 | `avm2_displacement_modes` | 1 | 3.8s |  |
| 394 | `avm2_display_followups` | 48 | 3.7s |  |
| 395 | `avm2_draw_blurred_brush` | 1 | 54.6s |  |
| 396 | `avm2_draw_text` | 1 | 20.0s |  |
| 397 | `avm2_draw_translucent_gradient` | 25 | 49.6s |  |
| 398 | `avm2_draw_triangles_bounds` | 9 | 4.5s |  |
| 399 | `avm2_drawapi_stroke_snap` | 1 | 3.4s |  |
| 400 | `avm2_e4x_parse_bounded` | 18 | 4.6s |  |
| 401 | `avm2_edittext_placed_cxform` | 0 | 6.9s |  |
| 402 | `avm2_edittext_selection_cxform` | 2 | 3.9s |  |
| 403 | `avm2_embed_bytearray` | 2 | 3.1s |  |
| 404 | `avm2_external_interface_unavailable` | 8 | 3.0s |  |
| 405 | `avm2_findprop_this_resolution` | 13 | 3.0s |  |
| 406 | `avm2_gc_dynprop_tombstone_purge` | 8 | 3.3s |  |
| 407 | `avm2_gc_string_concat_reclaim` | 10 | 3.2s |  |
| 408 | `avm2_gc_string_survives_collect` | 9 | 3.1s |  |
| 409 | `avm2_goto_catchup_scale` | 4 | 3.3s |  |
| 410 | `avm2_gradient_after_bitmap_high` | 1 | 3.1s |  |
| 411 | `avm2_gradient_after_bitmap_low` | 1 | 10.0s |  |
| 412 | `avm2_gradient_radial_spread` | 385 | 6.0s |  |
| 413 | `avm2_gradient_spread_ties` | 2017 | 3.6s |  |
| 414 | `avm2_gradient_ties` | 324 | 31.8s |  |
| 415 | `avm2_gradient_wide_ties` | 361 | 2.6s |  |
| 416 | `avm2_graphics_runtime` | 7 | 5.1s |  |
| 417 | `avm2_group_alpha_cab` | 0 | 2.2s |  |
| 418 | `avm2_group_alpha_filter_cm` | 0 | 2.2s |  |
| 419 | `avm2_group_alpha_layer_aadd` | 0 | 2.1s |  |
| 420 | `avm2_group_alpha_layer_inner` | 0 | 2.2s |  |
| 421 | `avm2_group_alpha_multiply` | 0 | 1.9s |  |
| 422 | `avm2_group_alpha_shadow_shape_a50` | 0 | 2.3s |  |
| 423 | `avm2_hole_ties` | 85 | 2.5s |  |
| 424 | `avm2_html_img_loadcount` | 39 | 4.0s |  |
| 425 | `avm2_json_roundtrip_bounded` | 13 | 2.8s |  |
| 426 | `avm2_layer_group_alpha` | 0 | 32.3s |  |
| 427 | `avm2_layer_group_alpha_high` | 0 | 3.6s |  |
| 428 | `avm2_layer_group_alpha_transparency` | 0 | 1.9s |  |
| 429 | `avm2_layer_group_erase` | 0 | 2.1s |  |
| 430 | `avm2_layer_group_erase_high` | 0 | 2.3s |  |
| 431 | `avm2_layer_group_filtered_child` | 0 | 2.2s |  |
| 432 | `avm2_layer_group_overlap_alpha` | 0 | 2.0s |  |
| 433 | `avm2_load_order` | 205 | 3.9s |  |
| 434 | `avm2_loader_stub` | 5 | 40.3s |  |
| 435 | `avm2_localconnection_domain` | 4 | 2.6s |  |
| 436 | `avm2_localconnection_from_complete` | 67 | 3.2s |  |
| 437 | `avm2_localconnection_no_listener` | 64 | 2.9s |  |
| 438 | `avm2_mask_edges_high` | 1 | 12.0s |  |
| 439 | `avm2_mask_removal_script` | 6 | 3.1s |  |
| 440 | `avm2_minified_bitmap_high` | 1 | 5.0s |  |
| 441 | `avm2_minified_bitmap_low` | 1 | 40.9s |  |
| 442 | `avm2_minified_bitmap_timeline_high` | 0 | 2.8s |  |
| 443 | `avm2_minified_bitmap_timeline_low` | 0 | 26.8s |  |
| 444 | `avm2_misc_rules` | 46 | 3.8s |  |
| 445 | `avm2_morph` | 8 | 3.2s |  |
| 446 | `avm2_morph_gradient_spread_high` | 1 | 2.9s |  |
| 447 | `avm2_morph_gradient_spread_low` | 1 | 6.4s |  |
| 448 | `avm2_morph_paints_high` | 1 | 3.1s |  |
| 449 | `avm2_morph_paints_low` | 1 | 2.6s |  |
| 450 | `avm2_netstream_events` | 92 | 3.5s |  |
| 451 | `avm2_parent_child_render` | 11 | 5.3s |  |
| 452 | `avm2_parent_child_static_text` | 12 | 3.3s |  |
| 453 | `avm2_parent_child_symbol_stride` | 6 | 4.2s |  |
| 454 | `avm2_parent_child_symbolclass_domain` | 12 | 30.9s |  |
| 455 | `avm2_pen_rounding` | 211 | 5.5s |  |
| 456 | `avm2_pixel_dissolve_order` | 119 | 2.2s |  |
| 457 | `avm2_pixelbounds_offlist` | 13 | 2.2s |  |
| 458 | `avm2_reflect_trait_hooks` | 30 | 2.3s |  |
| 459 | `avm2_rotation3d` | 48 | 2.2s |  |
| 460 | `avm2_sharedobject_flushstatus` | 4 | 2.0s |  |
| 461 | `avm2_simplebutton_click` | 2 | 2.1s |  |
| 462 | `avm2_slot_default_template` | 34 | 2.2s |  |
| 463 | `avm2_sort_int_atoms` | 67 | 2.3s |  |
| 464 | `avm2_sort_int_atoms_32bit` | 67 | 2.1s |  |
| 465 | `avm2_sound_bytes_and_group_format` | 27 | 2.3s |  |
| 466 | `avm2_static_and_store_slots` | 14 | 2.2s |  |
| 467 | `avm2_static_text` | 6 | 2.1s |  |
| 468 | `avm2_strbuf_stale_prefix` | 21 | 2.2s |  |
| 469 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 2.6s |  |
| 470 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 2.4s |  |
| 471 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 2.4s |  |
| 472 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 2.3s |  |
| 473 | `avm2_stroke_curve_scale_s1s4` | 17 | 2.5s |  |
| 474 | `avm2_stroke_translucent_round` | 1 | 52.4s |  |
| 475 | `avm2_system_memory_getters` | 7 | 2.9s |  |
| 476 | `avm2_text_high` | 1 | 9.2s |  |
| 477 | `avm2_textfield_default_after_edit_v11` | 26 | 2.9s |  |
| 478 | `avm2_textfield_default_after_edit_v9` | 26 | 2.6s |  |
| 479 | `avm2_textfield_edit_selection_v14` | 38 | 3.0s |  |
| 480 | `avm2_textfield_edit_selection_v15` | 38 | 2.5s |  |
| 481 | `avm2_textfield_replace_caret_v10` | 13 | 3.0s |  |
| 482 | `avm2_textfield_replace_caret_v11` | 13 | 2.5s |  |
| 483 | `avm2_textfield_replace_selection_v10` | 14 | 2.9s |  |
| 484 | `avm2_textfield_replace_selection_v38` | 14 | 2.5s |  |
| 485 | `avm2_textfield_script_edits` | 21 | 4.2s |  |
| 486 | `avm2_textline_recreate_reset` | 2 | 2.7s |  |
| 487 | `avm2_thick_curve_paint` | 0 | 4.6s |  |
| 488 | `avm2_thick_stroke_hit` | 101 | 6.5s |  |
| 489 | `avm2_thick_stroke_paint` | 0 | 3.4s |  |
| 490 | `avm2_tight_quadratics` | 17 | 3.6s |  |
| 491 | `avm2_timeline_gradients` | 7 | 4.4s |  |
| 492 | `avm2_timeline_solid` | 6 | 4.2s |  |
| 493 | `avm2_timeline_stroke_gradient` | 9 | 4.3s |  |
| 494 | `avm2_timeline_text` | 4 | 2.9s |  |
| 495 | `avm2_timer_stack_trace` | 13 | 2.2s |  |
| 496 | `avm2_tolerant_verify_quarantine` | 2 | 2.0s |  |
| 497 | `avm2_turned_bitmap_high` | 41 | 5.8s |  |
| 498 | `avm2_turned_bitmap_low` | 41 | 5.0s |  |
| 499 | `avm2_turned_container` | 18 | 2.3s |  |
| 500 | `avm2_turned_gradient_ties` | 2017 | 2.5s |  |
| 501 | `avm2_turned_layers_high` | 10 | 8.4s |  |
| 502 | `avm2_turned_layers_low` | 3 | 7.7s |  |
| 503 | `avm2_turned_masks_high` | 1 | 3.1s |  |
| 504 | `avm2_turned_masks_low` | 1 | 3.3s |  |
| 505 | `avm2_turned_more_high` | 44 | 3.8s |  |
| 506 | `avm2_turned_more_low` | 40 | 3.1s |  |
| 507 | `avm2_turned_paint` | 0 | 2.4s |  |
| 508 | `avm2_turned_query` | 86 | 2.3s |  |
| 509 | `avm2_turned_text` | 10 | 2.8s |  |
| 510 | `avm2_turned_vary_high` | 19 | 3.7s |  |
| 511 | `avm2_turned_vary_low` | 13 | 3.0s |  |
| 512 | `avm2_typed_nulls` | 38 | 36.0s |  |
| 513 | `avm2_typed_value_ops` | 30 | 2.5s |  |
| 514 | `avm2_weak_dictionary_keys` | 120 | 2.7s |  |
| 515 | `avm2_weak_key_cycles` | 45 | 2.5s |  |
| 516 | `avm2_weak_key_kinds` | 311 | 2.5s |  |
| 517 | `avm2_xml_default_ns_names` | 167 | 5.8s |  |
| 518 | `avm2_xml_property_queries` | 441 | 22.2s |  |
| 519 | `bitmap_pool_layer_cap` | 1 | 9.1s |  |
| 520 | `blend_levels` | 0 | 32.1s |  |
| 521 | `blend_levels_high` | 0 | 2.3s |  |
| 522 | `broadcast_cross_swf_version` | 4 | 2.2s |  |
| 523 | `broadcast_type1_args` | 14 | 2.1s |  |
| 524 | `cached_button_low` | 0 | 1.7s |  |
| 525 | `cached_disc_low` | 0 | 1.7s |  |
| 526 | `coerce_cross_swf_version` | 7 | 1.9s |  |
| 527 | `coerce_recursion_guard` | 1 | 1.8s |  |
| 528 | `coerce_type1_args` | 9 | 1.8s |  |
| 529 | `convertfloat_type1_this` | 3 | 1.8s |  |
| 530 | `ctor_before_first_call_locals` | 5 | 1.8s |  |
| 531 | `ei_closure_scope_order` | 7 | 1.9s |  |
| 532 | `ei_cross_swf_version` | 2 | 1.9s |  |
| 533 | `ei_mc_this_receiver` | 5 | 1.9s |  |
| 534 | `ei_type1_args` | 7 | 1.8s |  |
| 535 | `enterframe_type1_args` | 8 | 1.9s |  |
| 536 | `fn_call_builtin_type1_args` | 10 | 1.8s |  |
| 537 | `fn_call_type1_args` | 7 | 1.8s |  |
| 538 | `fn_empty_method_type1_args` | 10 | 1.8s |  |
| 539 | `group_alpha_cab` | 0 | 5.0s |  |
| 540 | `group_alpha_filter_cm` | 0 | 2.0s |  |
| 541 | `group_alpha_layer_aadd` | 0 | 1.9s |  |
| 542 | `group_alpha_layer_inner` | 0 | 1.9s |  |
| 543 | `group_alpha_multiply` | 0 | 1.8s |  |
| 544 | `group_alpha_shadow_shape_a50` | 0 | 2.3s |  |
| 545 | `layer_group_alpha_transparency` | 0 | 1.8s |  |
| 546 | `layer_group_filtered_child` | 0 | 2.1s |  |
| 547 | `layer_group_in_add_alpha` | 0 | 29.3s |  |
| 548 | `layer_group_overlap_alpha` | 0 | 1.9s |  |
| 549 | `layer_group_overlap_erase` | 0 | 2.9s |  |
| 550 | `lc_method_type1_args` | 7 | 1.8s |  |
| 551 | `lc_onstatus_type1_args` | 3 | 1.8s |  |
| 552 | `lowq_avm2_text` | 1 | 56.3s |  |
| 553 | `lowq_avm2_twip_round` | 0 | 4.0s |  |
| 554 | `lowq_cap_probe` | 1 | 3.7s |  |
| 555 | `lowq_cubics_probe` | 1 | 3.5s |  |
| 556 | `lowq_curve_probe` | 1 | 3.5s |  |
| 557 | `lowq_fill_edges` | 0 | 2.5s |  |
| 558 | `lowq_flat_probe` | 1 | 3.4s |  |
| 559 | `lowq_glyph_probe_df2` | 0 | 3.0s |  |
| 560 | `lowq_glyph_probe_df3` | 0 | 2.7s |  |
| 561 | `lowq_gradient_orient_probe` | 0 | 2.7s |  |
| 562 | `lowq_join_probe` | 1 | 3.4s |  |
| 563 | `lowq_joins2_probe` | 1 | 3.9s |  |
| 564 | `lowq_limits_probe` | 1 | 4.4s |  |
| 565 | `lowq_pen_ties` | 0 | 3.2s |  |
| 566 | `lowq_sample_point_probe` | 0 | 4.4s |  |
| 567 | `lowq_scaled_strokes` | 0 | 3.3s |  |
| 568 | `lowq_scaled_strokes_1_5x` | 0 | 2.8s |  |
| 569 | `lowq_scrollrect_crop` | 1 | 3.7s |  |
| 570 | `lowq_square_miter_probe` | 1 | 4.2s |  |
| 571 | `lowq_static_text` | 0 | 3.4s |  |
| 572 | `lowq_stroke_probe` | 0 | 31.0s |  |
| 573 | `lowq_thick_curves_probe` | 1 | 37.5s |  |
| 574 | `lowq_thin_bends_probe` | 1 | 2.5s |  |
| 575 | `lowq_thin_curve_probe` | 1 | 2.5s |  |
| 576 | `lowq_tsnap_tie_probe` | 0 | 1.9s |  |
| 577 | `lowq_turnback_probe` | 1 | 2.4s |  |
| 578 | `lowq_turned_bitmap` | 1 | 3.1s |  |
| 579 | `lowq_twip_round` | 0 | 1.9s |  |
| 580 | `lowq_wide_joins_probe` | 1 | 5.5s |  |
| 581 | `lv_cross_swf_version` | 5 | 2.1s |  |
| 582 | `lv_ondata_type1_args` | 3 | 2.0s |  |
| 583 | `mask_nested_intersect` | 1 | 5.4s |  |
| 584 | `mask_sibling_union` | 1 | 2.0s |  |
| 585 | `mc_event_cross_swf_version` | 4 | 2.0s |  |
| 586 | `mc_event_type1_args` | 3 | 2.0s |  |
| 587 | `mc_method_v5_caller_gate` | 4 | 2.0s |  |
| 588 | `mc_resolve_type1_args` | 6 | 1.9s |  |
| 589 | `method_type1_args` | 10 | 1.9s |  |
| 590 | `nc_onstatus_closure` | 2 | 1.9s |  |
| 591 | `nc_onstatus_type1_args` | 3 | 1.9s |  |
| 592 | `onconstruct_cross_swf_version` | 4 | 3.0s |  |
| 593 | `onconstruct_type1_args` | 6 | 2.6s |  |
| 594 | `onload_type1_args` | 7 | 2.7s |  |
| 595 | `onunload_type1_args` | 6 | 2.5s |  |
| 596 | `onunload_type1_local_frame` | 2 | 2.6s |  |
| 597 | `resolve_type1_args` | 13 | 2.7s |  |
| 598 | `root_enterframe_cross_swf_version` | 3 | 2.8s |  |
| 599 | `sort_comparator_captured_scope` | 2 | 2.7s |  |
| 600 | `sort_comparator_type1_args` | 5 | 2.6s |  |
| 601 | `string_prim_method_type1_args` | 19 | 2.6s |  |
| 602 | `text_curved_mask_high` | 0 | 14.2s |  |
| 603 | `timer_cross_swf_version` | 3 | 2.7s |  |
| 604 | `timer_type1_args` | 14 | 2.7s |  |
| 605 | `watch_cross_swf_version` | 6 | 2.8s |  |
| 606 | `watch_mc_reentrant_setmember` | 3 | 2.4s |  |
| 607 | `watch_mc_type1_args` | 7 | 2.6s |  |
| 608 | `watch_setmember_type1_args` | 7 | 2.6s |  |
| 609 | `watch_timeline_named_params` | 4 | 2.5s |  |
| 610 | `watch_timeline_reentrant` | 3 | 2.5s |  |
| 611 | `xml_onload_type1_args` | 3 | 2.6s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**5 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `avm2_gradient_focal_steps` | 99.4% | 160 | 161 | 1 |  |
| 2 | `avm1_translucent_bitmap_high` | 75.5% | 37 | 49 | 12 |  |
| 3 | `avm1_translucent_bitmap_low` | 75.5% | 37 | 49 | 12 |  |
| 4 | `avm2_translucent_bitmap_high` | 75.5% | 37 | 49 | 12 |  |
| 5 | `avm2_translucent_bitmap_low` | 75.5% | 37 | 49 | 12 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**5 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `avm2_gradient_focal_steps` | 99.4% | 160/161 | 161 | 161 |  |
| 2 | `avm1_translucent_bitmap_high` | 75.5% | 37/49 | 49 | 49 |  |
| 3 | `avm1_translucent_bitmap_low` | 75.5% | 37/49 | 49 | 49 |  |
| 4 | `avm2_translucent_bitmap_high` | 75.5% | 37/49 | 49 | 49 |  |
| 5 | `avm2_translucent_bitmap_low` | 75.5% | 37/49 | 49 | 49 |  |
