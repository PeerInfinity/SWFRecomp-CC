# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 11:04 UTC

**Git SHA**: `d1d5ee7ae2`

**Run Duration**: 78m 22s

**Filtered**: 0 tests ignored out of 428 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 428 |
| Passing | **428** (100.0%) |
| Failing | 0 |
| Total expected lines | 7444 |
| Matching lines | 7444 (100.0%) |
| Mismatched lines | 0 |

## Passing Tests

**428 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `array_element_type1_args` | 7 | 1.0s |  |
| 2 | `array_method_type1_args` | 7 | 1.0s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 1.2s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 1.2s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 1.2s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 1.1s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 1.1s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 1.1s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 1.2s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 1.1s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 1.1s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 1.0s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 1.0s |  |
| 14 | `avm1_array_native_own_method` | 8 | 1.0s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 1.1s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 1.4s |  |
| 17 | `avm1_attach_clipevent_enterframe` | 11 | 24.9s |  |
| 18 | `avm1_attach_from_stopped_root_enterframe` | 13 | 1.6s |  |
| 19 | `avm1_attach_timeline_frame_order` | 82 | 24.9s |  |
| 20 | `avm1_attached_clip_button_click` | 13 | 24.7s |  |
| 21 | `avm1_attached_clip_color` | 2 | 24.4s |  |
| 22 | `avm1_attached_clip_goto_play` | 14 | 2.4s |  |
| 23 | `avm1_attached_clip_goto_play_nonroot` | 14 | 0.8s |  |
| 24 | `avm1_attached_clip_hidden_capture` | 6 | 25.2s |  |
| 25 | `avm1_attached_clip_holder_render` | 1 | 1.3s |  |
| 26 | `avm1_attached_clip_natural_timeline` | 34 | 23.5s |  |
| 27 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 1.5s |  |
| 28 | `avm1_attached_clip_samename_child` | 32 | 24.3s |  |
| 29 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 1.7s |  |
| 30 | `avm1_attached_clip_selfgoto_trace` | 14 | 24.4s |  |
| 31 | `avm1_attached_clip_tagorder` | 34 | 20.4s |  |
| 32 | `avm1_attached_clip_tagorder_nonroot` | 34 | 1.1s |  |
| 33 | `avm1_attached_clip_tagorder_po3` | 34 | 1.0s |  |
| 34 | `avm1_attached_clip_tagorder_ratio` | 34 | 1.0s |  |
| 35 | `avm1_attached_clip_timeline_child_parent` | 6 | 20.1s |  |
| 36 | `avm1_bare_depth_methods_v7_gate` | 6 | 20.1s |  |
| 37 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 0.3s |  |
| 38 | `avm1_bare_mc_method_scope` | 19 | 20.4s |  |
| 39 | `avm1_bitmap_nearest_tie_stage` | 1 | 20.1s |  |
| 40 | `avm1_bitmapdata_draw_child_color` | 5 | 20.3s |  |
| 41 | `avm1_bitmapdata_draw_edittext` | 3 | 1.0s |  |
| 42 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 20.2s |  |
| 43 | `avm1_browser_eager_init` | 10 | 20.3s |  |
| 44 | `avm1_browser_gated_color` | 3 | 0.9s |  |
| 45 | `avm1_browser_gated_depth` | 7 | 0.9s |  |
| 46 | `avm1_browser_gated_textfield` | 7 | 25.0s |  |
| 47 | `avm1_browser_parked_frame` | 7 | 25.4s |  |
| 48 | `avm1_button_pick_order` | 9 | 2.2s |  |
| 49 | `avm1_button_textfield_path_binding` | 4 | 24.8s |  |
| 50 | `avm1_child_timeline_advance` | 23 | 24.9s |  |
| 51 | `avm1_child_timeline_frame1_stop` | 7 | 1.4s |  |
| 52 | `avm1_child_timeline_holder_stop` | 26 | 1.4s |  |
| 53 | `avm1_child_timeline_loop` | 32 | 1.5s |  |
| 54 | `avm1_clipevent_root_goto_stopped` | 3 | 24.9s |  |
| 55 | `avm1_clone_depth_overflow` | 3 | 1.9s |  |
| 56 | `avm1_clone_depth_removed_reuse` | 4 | 1.2s |  |
| 57 | `avm1_closure_base_clip_root_frame` | 5 | 24.9s |  |
| 58 | `avm1_closure_method_scope` | 7 | 1.4s |  |
| 59 | `avm1_create_text_field_depth` | 9 | 1.3s |  |
| 60 | `avm1_cxform_override_overflow` | 2 | 24.9s |  |
| 61 | `avm1_definetext_matrix` | 0 | 1.0s |  |
| 62 | `avm1_device_edittext_xscale` | 7 | 20.6s |  |
| 63 | `avm1_display_filter_growth_edge_scale` | 0 | 20.6s |  |
| 64 | `avm1_display_prop_coercion` | 36 | 1.1s |  |
| 65 | `avm1_drawapi_stroke_snap` | 1 | 21.0s |  |
| 66 | `avm1_drawing_stroke_scale` | 0 | 22.1s |  |
| 67 | `avm1_dynclip_color_transform` | 2 | 1.1s |  |
| 68 | `avm1_edittext_border_subpixel` | 1 | 20.9s |  |
| 69 | `avm1_edittext_cut_copy_selection` | 9 | 20.7s |  |
| 70 | `avm1_edittext_html_delete_runs` | 4 | 20.7s |  |
| 71 | `avm1_edittext_html_typed_runs` | 3 | 1.1s |  |
| 72 | `avm1_edittext_maxchars_clips_insertion` | 4 | 0.9s |  |
| 73 | `avm1_edittext_path_variable_same_frame` | 11 | 20.2s |  |
| 74 | `avm1_edittext_path_variable_scope` | 10 | 1.0s |  |
| 75 | `avm1_edittext_placed_cxform` | 0 | 20.2s |  |
| 76 | `avm1_edittext_placed_cxform_script` | 3 | 23.2s |  |
| 77 | `avm1_edittext_restrict_onchanged` | 6 | 23.5s |  |
| 78 | `avm1_edittext_rotated_borders` | 0 | 22.2s |  |
| 79 | `avm1_edittext_rotated_color` | 0 | 21.8s |  |
| 80 | `avm1_edittext_rotated_glyphs` | 0 | 1.1s |  |
| 81 | `avm1_edittext_rotated_paragraph` | 0 | 21.3s |  |
| 82 | `avm1_edittext_scaled_glyphs` | 0 | 0.9s |  |
| 83 | `avm1_edittext_tab_render` | 1 | 21.6s |  |
| 84 | `avm1_edittext_tabstops_metric` | 9 | 21.9s |  |
| 85 | `avm1_edittext_wordwrap_render` | 5 | 22.9s |  |
| 86 | `avm1_embed_mixed_style_v15` | 17 | 21.4s |  |
| 87 | `avm1_embed_mixed_style_v8` | 17 | 1.2s |  |
| 88 | `avm1_embed_smalltext_textwidth_v6` | 87 | 27.5s |  |
| 89 | `avm1_empty_clip_drawing_depth_order` | 1 | 1.4s |  |
| 90 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 22.1s |  |
| 91 | `avm1_enterframe_root_goto_opcode` | 7 | 25.5s |  |
| 92 | `avm1_enterframe_root_nextframe` | 22 | 25.8s |  |
| 93 | `avm1_enterframe_sprite_nextframe` | 16 | 25.7s |  |
| 94 | `avm1_exec_order_attached_selfremove` | 18 | 26.4s |  |
| 95 | `avm1_exec_order_dynamic_eligible` | 35 | 1.7s |  |
| 96 | `avm1_exec_order_sibling_interleave` | 38 | 1.8s |  |
| 97 | `avm1_filter_list_overflow` | 2 | 1.4s |  |
| 98 | `avm1_flash_misc_capture` | 19 | 1.9s |  |
| 99 | `avm1_func2_param_register_oob` | 4 | 1.3s |  |
| 100 | `avm1_gnash_flash_probes` | 63 | 1.8s |  |
| 101 | `avm1_gnash_flash_probes_v5` | 77 | 0.4s |  |
| 102 | `avm1_gnash_flash_probes_v6` | 63 | 0.4s |  |
| 103 | `avm1_goto_backward_enterframe_once` | 22 | 25.9s |  |
| 104 | `avm1_goto_current_frame_clip` | 23 | 1.9s |  |
| 105 | `avm1_goto_current_frame_root` | 22 | 1.5s |  |
| 106 | `avm1_goto_skipped_init_call` | 6 | 20.9s |  |
| 107 | `avm1_goto_skipped_init_script` | 5 | 1.1s |  |
| 108 | `avm1_goto_skipped_init_timer` | 6 | 1.1s |  |
| 109 | `avm1_goto_target_child_order_gotoscript` | 6 | 20.5s |  |
| 110 | `avm1_goto_target_child_order_interval` | 7 | 1.1s |  |
| 111 | `avm1_goto_target_child_order_normal` | 5 | 20.3s |  |
| 112 | `avm1_hairline_scaled_instances` | 1 | 20.3s |  |
| 113 | `avm1_hittest_drawing_edge_rule` | 140 | 21.1s |  |
| 114 | `avm1_hittest_hairline` | 28 | 20.8s |  |
| 115 | `avm1_hittest_shape_stale_matrix` | 28 | 20.9s |  |
| 116 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 20.9s |  |
| 117 | `avm1_holder_drawing_under_children` | 1 | 20.8s |  |
| 118 | `avm1_init_first_proto_read_v6` | 8 | 20.6s |  |
| 119 | `avm1_init_first_proto_read_v7` | 8 | 0.3s |  |
| 120 | `avm1_init_first_proto_read_v8` | 8 | 0.3s |  |
| 121 | `avm1_jpeg3_alpha_bitmap` | 0 | 22.9s |  |
| 122 | `avm1_key_isdown_protected` | 8 | 23.0s |  |
| 123 | `avm1_lines_in_open_fill` | 1 | 22.8s |  |
| 124 | `avm1_loaded_bare_goto` | 17 | 23.4s |  |
| 125 | `avm1_loaded_bare_goto_seq` | 4 | 1.7s |  |
| 126 | `avm1_loaded_goto_play_deferred` | 31 | 23.2s |  |
| 127 | `avm1_loaded_order_create_vs_load` | 33 | 1.7s |  |
| 128 | `avm1_loaded_shell_consumers_seq` | 12 | 23.0s |  |
| 129 | `avm1_loaded_shell_root_lookup` | 4 | 22.8s |  |
| 130 | `avm1_loaded_timeline_holder` | 7 | 1.3s |  |
| 131 | `avm1_loaded_unload_deferred` | 5 | 1.4s |  |
| 132 | `avm1_loadvars_ondata_overflow` | 23 | 22.6s |  |
| 133 | `avm1_loadvars_root_goto` | 8 | 22.7s |  |
| 134 | `avm1_loadvars_root_goto_last_frame` | 8 | 22.5s |  |
| 135 | `avm1_long_text_layout` | 2 | 21.4s |  |
| 136 | `avm1_many_chars_registry` | 4 | 21.7s |  |
| 137 | `avm1_many_defs_registry` | 13 | 23.1s |  |
| 138 | `avm1_many_functions_registry` | 3 | 9.0s |  |
| 139 | `avm1_mc_button_unified_pick` | 21 | 22.4s |  |
| 140 | `avm1_mc_resolve` | 5 | 1.2s |  |
| 141 | `avm1_mc_super_native_probe` | 18 | 1.5s |  |
| 142 | `avm1_mcl_holder_totalframes` | 5 | 21.9s |  |
| 143 | `avm1_mcl_load_tick` | 15 | 1.9s |  |
| 144 | `avm1_minified_bitmap_timeline_high` | 0 | 1.5s |  |
| 145 | `avm1_morph_instances_ratio` | 2 | 21.4s |  |
| 146 | `avm1_native_identity_probe_swf5` | 43 | 1.4s |  |
| 147 | `avm1_native_identity_probe_swf6` | 43 | 0.4s |  |
| 148 | `avm1_native_identity_probe_swf7` | 43 | 0.4s |  |
| 149 | `avm1_native_identity_probe_swf8` | 43 | 1.6s |  |
| 150 | `avm1_native_instance_layout` | 12 | 1.4s |  |
| 151 | `avm1_native_residue_probe_swf5` | 24 | 1.6s |  |
| 152 | `avm1_native_residue_probe_swf6` | 24 | 0.5s |  |
| 153 | `avm1_native_residue_probe_swf8` | 24 | 0.5s |  |
| 154 | `avm1_nested_child_swapdepths_remove` | 8 | 26.1s |  |
| 155 | `avm1_nested_po3_filters` | 12 | 1.6s |  |
| 156 | `avm1_onunload_setvar_scope` | 5 | 26.1s |  |
| 157 | `avm1_parent_as3_child_payload` | 2 | 1.7s |  |
| 158 | `avm1_parent_child_bitmap` | 5 | 1.8s |  |
| 159 | `avm1_parent_child_bitmap_fill` | 3 | 1.8s |  |
| 160 | `avm1_parent_child_modify_place` | 5 | 1.7s |  |
| 161 | `avm1_parent_child_morph` | 8 | 1.8s |  |
| 162 | `avm1_parent_child_render` | 7 | 1.8s |  |
| 163 | `avm1_parent_child_sprite_meta` | 8 | 21.0s |  |
| 164 | `avm1_parent_child_text` | 8 | 1.2s |  |
| 165 | `avm1_pixelbounds_dynamic_child` | 1 | 20.5s |  |
| 166 | `avm1_place_occupied_depth_swf5` | 6 | 1.0s |  |
| 167 | `avm1_placed_drawing_color` | 1 | 20.9s |  |
| 168 | `avm1_placed_onconstruct_inherited` | 6 | 20.7s |  |
| 169 | `avm1_po3_cm_alpha_bias_edge` | 0 | 1.0s |  |
| 170 | `avm1_po3_cm_folded_clear` | 1 | 1.0s |  |
| 171 | `avm1_po3_cm_live_under_cxform` | 0 | 0.9s |  |
| 172 | `avm1_po3_color_matrix_live` | 0 | 0.9s |  |
| 173 | `avm1_po3_color_matrix_live_clear` | 1 | 0.9s |  |
| 174 | `avm1_po3_color_matrix_live_nested` | 0 | 0.9s |  |
| 175 | `avm1_remove_place_clip_actions` | 55 | 21.5s |  |
| 176 | `avm1_remove_place_rename_pending_unload` | 32 | 1.4s |  |
| 177 | `avm1_remove_same_name_other_parent` | 4 | 20.5s |  |
| 178 | `avm1_remove_unload_finalize_overflow` | 4 | 23.0s |  |
| 179 | `avm1_removed_clip_dprops_gc` | 14 | 20.9s |  |
| 180 | `avm1_replace_sprite_keeps_clip` | 36 | 21.4s |  |
| 181 | `avm1_resolve_dotted_getvariable` | 13 | 1.0s |  |
| 182 | `avm1_rewind_instance_numbers_button` | 1 | 20.9s |  |
| 183 | `avm1_rewind_instance_numbers_button_control` | 1 | 1.0s |  |
| 184 | `avm1_rewind_instance_numbers_sprite` | 1 | 0.2s |  |
| 185 | `avm1_rewind_instance_numbers_sprite_control` | 1 | 0.2s |  |
| 186 | `avm1_rewind_instance_numbers_text` | 1 | 0.2s |  |
| 187 | `avm1_rewind_instance_numbers_text_control` | 1 | 0.2s |  |
| 188 | `avm1_rewind_ratio_instance_number` | 15 | 1.2s |  |
| 189 | `avm1_root_identity_and_playhead` | 3 | 20.7s |  |
| 190 | `avm1_root_onload_child_order` | 11 | 20.9s |  |
| 191 | `avm1_root_onload_proto` | 7 | 21.4s |  |
| 192 | `avm1_rotation_matrix_fixed` | 7 | 1.3s |  |
| 193 | `avm1_runtime_filters` | 3 | 21.4s |  |
| 194 | `avm1_runtime_filters_cm_bitmap` | 5 | 1.3s |  |
| 195 | `avm1_selfgoto_current_frame_opcode` | 8 | 21.8s |  |
| 196 | `avm1_set_new_text_format_color` | 4 | 21.2s |  |
| 197 | `avm1_set_new_text_format_instance` | 5 | 21.0s |  |
| 198 | `avm1_set_new_text_format_paragraph` | 12 | 1.4s |  |
| 199 | `avm1_set_new_text_format_render` | 5 | 21.2s |  |
| 200 | `avm1_set_new_text_format_size` | 5 | 1.2s |  |
| 201 | `avm1_sprite_goto_script_overflow` | 65 | 21.5s |  |
| 202 | `avm1_stroke_hinting_caps` | 1 | 1.4s |  |
| 203 | `avm1_stroke_join_cap_snap` | 0 | 23.5s |  |
| 204 | `avm1_stroke_noscale_signed` | 0 | 21.3s |  |
| 205 | `avm1_stroke_pixel_snap` | 1 | 22.5s |  |
| 206 | `avm1_stroke_pixel_snap_matrix` | 0 | 22.6s |  |
| 207 | `avm1_stroke_seam_caps` | 1 | 21.7s |  |
| 208 | `avm1_stroke_style_id_order` | 1 | 22.5s |  |
| 209 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 22.3s |  |
| 210 | `avm1_swf5_string_bytes` | 72 | 22.1s |  |
| 211 | `avm1_swf6_case_insensitive_builtins` | 42 | 22.6s |  |
| 212 | `avm1_swf7_case_sensitive_builtins` | 40 | 0.4s |  |
| 213 | `avm1_tabindex_child_null` | 3 | 1.4s |  |
| 214 | `avm1_tabindex_clip_button_v6` | 28 | 1.3s |  |
| 215 | `avm1_tabindex_clip_button_v8` | 28 | 1.1s |  |
| 216 | `avm1_tabindex_fn2_root_raw` | 4 | 1.2s |  |
| 217 | `avm1_tabindex_fresh_child_coerce` | 4 | 1.2s |  |
| 218 | `avm1_tabindex_mtasc_class_main` | 6 | 1.4s |  |
| 219 | `avm1_tabindex_read_first_coerce` | 5 | 1.6s |  |
| 220 | `avm1_tabindex_textfield_v6` | 13 | 27.0s |  |
| 221 | `avm1_tabindex_textfield_v8` | 13 | 0.6s |  |
| 222 | `avm1_textfield_attached_depth_order` | 1 | 27.3s |  |
| 223 | `avm1_textfield_ctor_shadow_swf6` | 2 | 1.6s |  |
| 224 | `avm1_textfield_ctor_shadow_swf7` | 2 | 0.5s |  |
| 225 | `avm1_textfield_delete_native_v6` | 40 | 26.8s |  |
| 226 | `avm1_textfield_delete_native_v8` | 40 | 0.5s |  |
| 227 | `avm1_textfield_restrict_empty_v10` | 31 | 1.7s |  |
| 228 | `avm1_textfield_restrict_empty_v6` | 31 | 0.5s |  |
| 229 | `avm1_textfield_restrict_empty_v8` | 31 | 0.5s |  |
| 230 | `avm1_textfield_restrict_empty_v9` | 31 | 0.5s |  |
| 231 | `avm1_textfield_scripted_edits_render` | 21 | 26.8s |  |
| 232 | `avm1_textfield_x_bounds_offset` | 10 | 26.8s |  |
| 233 | `avm1_textsnapshot_runs` | 71 | 18.0s |  |
| 234 | `avm1_thick_stroke` | 9 | 1.3s |  |
| 235 | `avm1_timeline_selfgoto_child_replace` | 27 | 18.4s |  |
| 236 | `avm1_timer_clock_model` | 12 | 18.2s |  |
| 237 | `avm1_timer_function_form_activation` | 3 | 17.8s |  |
| 238 | `avm1_timer_late_frame_check` | 29 | 18.1s |  |
| 239 | `avm1_timer_method_form` | 6 | 17.7s |  |
| 240 | `avm1_timer_native_method_play` | 3 | 1.1s |  |
| 241 | `avm1_timer_overflow` | 10 | 1.6s |  |
| 242 | `avm1_timer_root_goto_stopped_gs` | 3 | 1.1s |  |
| 243 | `avm1_timer_root_goto_stopped_nf` | 3 | 1.0s |  |
| 244 | `avm1_type2_mc_receiver_dispatch` | 7 | 17.5s |  |
| 245 | `avm1_version_gating_observers_swf5` | 185 | 4.5s |  |
| 246 | `avm1_version_gating_observers_swf6` | 185 | 0.6s |  |
| 247 | `avm1_version_gating_observers_swf7` | 185 | 5.6s |  |
| 248 | `avm1_version_gating_presence_swf10` | 208 | 17.1s |  |
| 249 | `avm1_version_gating_presence_swf5` | 208 | 6.3s |  |
| 250 | `avm1_version_gating_presence_swf6` | 208 | 1.3s |  |
| 251 | `avm1_version_gating_presence_swf7` | 208 | 1.3s |  |
| 252 | `avm1_version_gating_presence_swf8` | 208 | 1.3s |  |
| 253 | `avm1_version_gating_writes_swf6` | 27 | 1.2s |  |
| 254 | `avm1_version_gating_writes_swf7` | 27 | 0.4s |  |
| 255 | `avm1_version_gating_writes_swf8` | 27 | 0.4s |  |
| 256 | `avm1_version_gating_writes_swf9` | 27 | 0.4s |  |
| 257 | `avm1_watch_long_name` | 9 | 21.3s |  |
| 258 | `avm1_watch_overflow` | 2 | 2.0s |  |
| 259 | `avm1_wrap_giveup_mixed_runs` | 2 | 1.2s |  |
| 260 | `avm1_xml_first_action_proto` | 2 | 1.2s |  |
| 261 | `avm1_xmlnode_first_action_proto` | 2 | 0.9s |  |
| 262 | `avm1_xscale_double_readback` | 8 | 20.6s |  |
| 263 | `avm2_activation_vtable_bounded` | 5 | 2.3s |  |
| 264 | `avm2_agi_shell` | 6 | 1.7s |  |
| 265 | `avm2_applyfilter_bevel_sample` | 441 | 16.5s |  |
| 266 | `avm2_applyfilter_glow_kernels` | 23 | 6.8s |  |
| 267 | `avm2_applyfilter_gradient_opaque` | 26 | 7.4s |  |
| 268 | `avm2_array_growth_bounded` | 5 | 7.1s |  |
| 269 | `avm2_bitmap_objects_high` | 1 | 6.8s |  |
| 270 | `avm2_bitmap_objects_low` | 1 | 0.4s |  |
| 271 | `avm2_bitmap_paint_snap` | 1 | 26.4s |  |
| 272 | `avm2_bitmap_points` | 64 | 7.2s |  |
| 273 | `avm2_bitmapdata_draw_edittext_box` | 5 | 6.4s |  |
| 274 | `avm2_bitmapdata_draw_filtered` | 13 | 6.6s |  |
| 275 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 7.2s |  |
| 276 | `avm2_bitmapdata_draw_textfield` | 5 | 6.8s |  |
| 277 | `avm2_bitmapdata_palettemap_index` | 5 | 21.4s |  |
| 278 | `avm2_child_simplebutton` | 10 | 26.1s |  |
| 279 | `avm2_contextmenu_stub` | 4 | 6.5s |  |
| 280 | `avm2_curve_split` | 0 | 25.6s |  |
| 281 | `avm2_definetext_matrix` | 0 | 6.5s |  |
| 282 | `avm2_display_followups` | 48 | 25.8s |  |
| 283 | `avm2_draw_triangles_bounds` | 9 | 7.2s |  |
| 284 | `avm2_drawapi_stroke_snap` | 1 | 26.1s |  |
| 285 | `avm2_e4x_parse_bounded` | 18 | 7.5s |  |
| 286 | `avm2_edittext_placed_cxform` | 0 | 25.9s |  |
| 287 | `avm2_edittext_selection_cxform` | 2 | 26.6s |  |
| 288 | `avm2_embed_bytearray` | 2 | 6.5s |  |
| 289 | `avm2_external_interface_unavailable` | 8 | 6.7s |  |
| 290 | `avm2_findprop_this_resolution` | 13 | 6.6s |  |
| 291 | `avm2_gc_dynprop_tombstone_purge` | 8 | 6.7s |  |
| 292 | `avm2_gc_string_concat_reclaim` | 10 | 6.7s |  |
| 293 | `avm2_gc_string_survives_collect` | 9 | 6.6s |  |
| 294 | `avm2_goto_catchup_scale` | 4 | 6.6s |  |
| 295 | `avm2_graphics_runtime` | 7 | 21.2s |  |
| 296 | `avm2_group_alpha_cab` | 0 | 25.9s |  |
| 297 | `avm2_group_alpha_filter_cm` | 0 | 6.5s |  |
| 298 | `avm2_group_alpha_layer_aadd` | 0 | 6.5s |  |
| 299 | `avm2_group_alpha_layer_inner` | 0 | 6.5s |  |
| 300 | `avm2_group_alpha_multiply` | 0 | 0.3s |  |
| 301 | `avm2_group_alpha_shadow_shape_a50` | 0 | 6.5s |  |
| 302 | `avm2_hole_ties` | 85 | 21.5s |  |
| 303 | `avm2_html_img_loadcount` | 39 | 38.6s |  |
| 304 | `avm2_json_roundtrip_bounded` | 13 | 24.0s |  |
| 305 | `avm2_layer_group_alpha` | 0 | 6.8s |  |
| 306 | `avm2_layer_group_alpha_transparency` | 0 | 23.5s |  |
| 307 | `avm2_layer_group_erase` | 0 | 0.7s |  |
| 308 | `avm2_layer_group_filtered_child` | 0 | 23.2s |  |
| 309 | `avm2_layer_group_overlap_alpha` | 0 | 6.2s |  |
| 310 | `avm2_loader_stub` | 5 | 6.1s |  |
| 311 | `avm2_localconnection_domain` | 4 | 6.2s |  |
| 312 | `avm2_mask_removal_script` | 6 | 23.6s |  |
| 313 | `avm2_minified_bitmap_high` | 1 | 6.5s |  |
| 314 | `avm2_minified_bitmap_low` | 1 | 0.5s |  |
| 315 | `avm2_minified_bitmap_timeline_high` | 0 | 1.2s |  |
| 316 | `avm2_minified_bitmap_timeline_low` | 0 | 0.3s |  |
| 317 | `avm2_misc_rules` | 46 | 47.5s |  |
| 318 | `avm2_morph` | 8 | 28.3s |  |
| 319 | `avm2_parent_child_render` | 11 | 9.7s |  |
| 320 | `avm2_parent_child_static_text` | 12 | 7.6s |  |
| 321 | `avm2_parent_child_symbol_stride` | 6 | 29.5s |  |
| 322 | `avm2_parent_child_symbolclass_domain` | 12 | 7.6s |  |
| 323 | `avm2_pen_rounding` | 211 | 28.4s |  |
| 324 | `avm2_pixel_dissolve_order` | 119 | 28.4s |  |
| 325 | `avm2_pixelbounds_offlist` | 13 | 28.4s |  |
| 326 | `avm2_reflect_trait_hooks` | 30 | 7.5s |  |
| 327 | `avm2_rotation3d` | 48 | 7.3s |  |
| 328 | `avm2_sharedobject_flushstatus` | 4 | 7.2s |  |
| 329 | `avm2_simplebutton_click` | 2 | 7.4s |  |
| 330 | `avm2_slot_default_template` | 34 | 7.5s |  |
| 331 | `avm2_sound_bytes_and_group_format` | 27 | 6.9s |  |
| 332 | `avm2_static_and_store_slots` | 14 | 6.8s |  |
| 333 | `avm2_static_text` | 6 | 26.3s |  |
| 334 | `avm2_strbuf_stale_prefix` | 21 | 6.5s |  |
| 335 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 26.1s |  |
| 336 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 6.5s |  |
| 337 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 26.1s |  |
| 338 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 0.5s |  |
| 339 | `avm2_stroke_curve_scale_s1s4` | 17 | 26.1s |  |
| 340 | `avm2_stroke_translucent_round` | 1 | 26.0s |  |
| 341 | `avm2_textfield_default_after_edit_v11` | 26 | 6.5s |  |
| 342 | `avm2_textfield_default_after_edit_v9` | 26 | 0.5s |  |
| 343 | `avm2_textfield_edit_selection_v14` | 38 | 6.6s |  |
| 344 | `avm2_textfield_edit_selection_v15` | 38 | 0.5s |  |
| 345 | `avm2_textfield_replace_caret_v10` | 13 | 7.9s |  |
| 346 | `avm2_textfield_replace_caret_v11` | 13 | 0.7s |  |
| 347 | `avm2_textfield_replace_selection_v10` | 14 | 7.9s |  |
| 348 | `avm2_textfield_replace_selection_v38` | 14 | 0.7s |  |
| 349 | `avm2_textfield_script_edits` | 21 | 8.4s |  |
| 350 | `avm2_textline_recreate_reset` | 2 | 8.3s |  |
| 351 | `avm2_thick_curve_paint` | 0 | 29.3s |  |
| 352 | `avm2_thick_stroke_hit` | 101 | 11.4s |  |
| 353 | `avm2_thick_stroke_paint` | 0 | 29.7s |  |
| 354 | `avm2_tight_quadratics` | 17 | 29.8s |  |
| 355 | `avm2_timeline_gradients` | 7 | 9.3s |  |
| 356 | `avm2_timeline_solid` | 6 | 9.0s |  |
| 357 | `avm2_timeline_stroke_gradient` | 9 | 8.9s |  |
| 358 | `avm2_timeline_text` | 4 | 8.3s |  |
| 359 | `avm2_tolerant_verify_quarantine` | 2 | 37.1s |  |
| 360 | `avm2_turned_paint` | 0 | 22.9s |  |
| 361 | `avm2_turned_query` | 86 | 23.2s |  |
| 362 | `avm2_typed_value_ops` | 30 | 6.3s |  |
| 363 | `bitmap_pool_layer_cap` | 1 | 17.6s |  |
| 364 | `broadcast_cross_swf_version` | 4 | 16.9s |  |
| 365 | `broadcast_type1_args` | 14 | 16.5s |  |
| 366 | `coerce_cross_swf_version` | 7 | 1.0s |  |
| 367 | `coerce_recursion_guard` | 1 | 0.9s |  |
| 368 | `coerce_type1_args` | 9 | 0.9s |  |
| 369 | `convertfloat_type1_this` | 3 | 0.9s |  |
| 370 | `ctor_before_first_call_locals` | 5 | 1.0s |  |
| 371 | `ei_closure_scope_order` | 7 | 1.0s |  |
| 372 | `ei_cross_swf_version` | 2 | 1.0s |  |
| 373 | `ei_mc_this_receiver` | 5 | 20.5s |  |
| 374 | `ei_type1_args` | 7 | 20.5s |  |
| 375 | `enterframe_type1_args` | 8 | 20.2s |  |
| 376 | `fn_call_builtin_type1_args` | 10 | 0.9s |  |
| 377 | `fn_call_type1_args` | 7 | 0.9s |  |
| 378 | `fn_empty_method_type1_args` | 10 | 0.9s |  |
| 379 | `group_alpha_cab` | 0 | 20.5s |  |
| 380 | `group_alpha_filter_cm` | 0 | 0.9s |  |
| 381 | `group_alpha_layer_aadd` | 0 | 0.9s |  |
| 382 | `group_alpha_layer_inner` | 0 | 0.8s |  |
| 383 | `group_alpha_multiply` | 0 | 0.2s |  |
| 384 | `group_alpha_shadow_shape_a50` | 0 | 0.9s |  |
| 385 | `layer_group_alpha_transparency` | 0 | 0.2s |  |
| 386 | `layer_group_filtered_child` | 0 | 20.3s |  |
| 387 | `layer_group_in_add_alpha` | 0 | 1.3s |  |
| 388 | `layer_group_overlap_alpha` | 0 | 1.2s |  |
| 389 | `layer_group_overlap_erase` | 0 | 0.3s |  |
| 390 | `lc_method_type1_args` | 7 | 1.7s |  |
| 391 | `lc_onstatus_type1_args` | 3 | 1.2s |  |
| 392 | `lowq_fill_edges` | 0 | 22.6s |  |
| 393 | `lowq_glyph_probe_df2` | 0 | 22.9s |  |
| 394 | `lowq_glyph_probe_df3` | 0 | 1.3s |  |
| 395 | `lowq_gradient_orient_probe` | 0 | 22.6s |  |
| 396 | `lowq_sample_point_probe` | 0 | 22.4s |  |
| 397 | `lowq_stroke_probe` | 0 | 22.8s |  |
| 398 | `lowq_tsnap_tie_probe` | 0 | 23.0s |  |
| 399 | `lv_cross_swf_version` | 5 | 1.7s |  |
| 400 | `lv_ondata_type1_args` | 3 | 1.4s |  |
| 401 | `mask_nested_intersect` | 1 | 26.4s |  |
| 402 | `mask_sibling_union` | 1 | 1.2s |  |
| 403 | `mc_event_cross_swf_version` | 4 | 26.5s |  |
| 404 | `mc_event_type1_args` | 3 | 26.1s |  |
| 405 | `mc_method_v5_caller_gate` | 4 | 1.3s |  |
| 406 | `mc_resolve_type1_args` | 6 | 1.1s |  |
| 407 | `method_type1_args` | 10 | 1.3s |  |
| 408 | `nc_onstatus_closure` | 2 | 26.2s |  |
| 409 | `nc_onstatus_type1_args` | 3 | 1.2s |  |
| 410 | `onconstruct_cross_swf_version` | 4 | 1.3s |  |
| 411 | `onconstruct_type1_args` | 6 | 1.2s |  |
| 412 | `onload_type1_args` | 7 | 1.3s |  |
| 413 | `onunload_type1_args` | 6 | 1.3s |  |
| 414 | `onunload_type1_local_frame` | 2 | 1.3s |  |
| 415 | `resolve_type1_args` | 13 | 21.9s |  |
| 416 | `root_enterframe_cross_swf_version` | 3 | 22.0s |  |
| 417 | `sort_comparator_captured_scope` | 2 | 1.4s |  |
| 418 | `sort_comparator_type1_args` | 5 | 1.4s |  |
| 419 | `string_prim_method_type1_args` | 19 | 1.2s |  |
| 420 | `timer_cross_swf_version` | 3 | 22.0s |  |
| 421 | `timer_type1_args` | 14 | 22.0s |  |
| 422 | `watch_cross_swf_version` | 6 | 1.6s |  |
| 423 | `watch_mc_reentrant_setmember` | 3 | 1.2s |  |
| 424 | `watch_mc_type1_args` | 7 | 1.2s |  |
| 425 | `watch_setmember_type1_args` | 7 | 1.3s |  |
| 426 | `watch_timeline_named_params` | 4 | 1.2s |  |
| 427 | `watch_timeline_reentrant` | 3 | 1.4s |  |
| 428 | `xml_onload_type1_args` | 3 | 21.9s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**0 tests** within reach

No tests above 50% match threshold.

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**0 tests** with output mismatch, sorted by match rate (best first)

No output mismatches.
