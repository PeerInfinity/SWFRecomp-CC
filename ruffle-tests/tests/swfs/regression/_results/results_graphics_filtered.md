# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 03:16 UTC

**Git SHA**: `662097b285`

**Run Duration**: 82m 14s

**Filtered**: 0 tests ignored out of 360 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 360 |
| Passing | **360** (100.0%) |
| Failing | 0 |
| Total expected lines | 4233 |
| Matching lines | 4233 (100.0%) |
| Mismatched lines | 0 |

## Passing Tests

**360 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `array_element_type1_args` | 7 | 2.0s |  |
| 2 | `array_method_type1_args` | 7 | 2.3s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 22.4s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 2.3s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 2.3s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 2.2s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 2.3s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 2.3s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 2.2s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 2.2s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 2.2s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 2.0s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 18.8s |  |
| 14 | `avm1_array_native_own_method` | 8 | 1.8s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 2.0s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 1.1s |  |
| 17 | `avm1_attach_clipevent_enterframe` | 11 | 18.8s |  |
| 18 | `avm1_attach_from_stopped_root_enterframe` | 13 | 2.0s |  |
| 19 | `avm1_attach_timeline_frame_order` | 82 | 19.3s |  |
| 20 | `avm1_attached_clip_button_click` | 13 | 19.5s |  |
| 21 | `avm1_attached_clip_color` | 2 | 22.5s |  |
| 22 | `avm1_attached_clip_goto_play` | 14 | 2.3s |  |
| 23 | `avm1_attached_clip_goto_play_nonroot` | 14 | 1.3s |  |
| 24 | `avm1_attached_clip_hidden_capture` | 6 | 20.4s |  |
| 25 | `avm1_attached_clip_holder_render` | 1 | 30.7s |  |
| 26 | `avm1_attached_clip_natural_timeline` | 34 | 27.2s |  |
| 27 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 2.7s |  |
| 28 | `avm1_attached_clip_samename_child` | 32 | 27.1s |  |
| 29 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 26.9s |  |
| 30 | `avm1_attached_clip_selfgoto_trace` | 14 | 29.9s |  |
| 31 | `avm1_attached_clip_tagorder` | 34 | 3.0s |  |
| 32 | `avm1_attached_clip_tagorder_nonroot` | 34 | 1.4s |  |
| 33 | `avm1_attached_clip_tagorder_po3` | 34 | 3.0s |  |
| 34 | `avm1_attached_clip_tagorder_ratio` | 34 | 3.0s |  |
| 35 | `avm1_attached_clip_timeline_child_parent` | 6 | 30.9s |  |
| 36 | `avm1_bare_depth_methods_v7_gate` | 6 | 2.7s |  |
| 37 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 20.5s |  |
| 38 | `avm1_bare_mc_method_scope` | 19 | 20.5s |  |
| 39 | `avm1_bitmap_nearest_tie_stage` | 1 | 23.1s |  |
| 40 | `avm1_bitmapdata_draw_child_color` | 5 | 20.5s |  |
| 41 | `avm1_bitmapdata_draw_edittext` | 3 | 1.6s |  |
| 42 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 21.0s |  |
| 43 | `avm1_browser_eager_init` | 10 | 21.1s |  |
| 44 | `avm1_browser_gated_color` | 3 | 1.7s |  |
| 45 | `avm1_browser_gated_depth` | 7 | 1.6s |  |
| 46 | `avm1_browser_gated_textfield` | 7 | 1.7s |  |
| 47 | `avm1_browser_parked_frame` | 7 | 20.9s |  |
| 48 | `avm1_button_pick_order` | 9 | 2.5s |  |
| 49 | `avm1_button_textfield_path_binding` | 4 | 23.5s |  |
| 50 | `avm1_child_timeline_advance` | 23 | 24.2s |  |
| 51 | `avm1_child_timeline_frame1_stop` | 7 | 2.5s |  |
| 52 | `avm1_child_timeline_holder_stop` | 26 | 2.5s |  |
| 53 | `avm1_child_timeline_loop` | 32 | 2.5s |  |
| 54 | `avm1_clipevent_root_goto_stopped` | 3 | 24.5s |  |
| 55 | `avm1_clone_depth_overflow` | 3 | 25.2s |  |
| 56 | `avm1_clone_depth_removed_reuse` | 4 | 2.3s |  |
| 57 | `avm1_closure_base_clip_root_frame` | 5 | 2.6s |  |
| 58 | `avm1_closure_method_scope` | 7 | 2.6s |  |
| 59 | `avm1_create_text_field_depth` | 9 | 2.7s |  |
| 60 | `avm1_cxform_override_overflow` | 2 | 28.4s |  |
| 61 | `avm1_definetext_matrix` | 0 | 1.8s |  |
| 62 | `avm1_device_edittext_xscale` | 7 | 21.7s |  |
| 63 | `avm1_display_filter_growth_edge_scale` | 0 | 21.9s |  |
| 64 | `avm1_display_prop_coercion` | 36 | 2.0s |  |
| 65 | `avm1_drawapi_stroke_snap` | 1 | 21.8s |  |
| 66 | `avm1_drawing_stroke_scale` | 0 | 23.2s |  |
| 67 | `avm1_dynclip_color_transform` | 2 | 2.1s |  |
| 68 | `avm1_edittext_border_subpixel` | 1 | 21.6s |  |
| 69 | `avm1_edittext_cut_copy_selection` | 9 | 21.7s |  |
| 70 | `avm1_edittext_html_delete_runs` | 4 | 21.8s |  |
| 71 | `avm1_edittext_html_typed_runs` | 3 | 1.9s |  |
| 72 | `avm1_edittext_maxchars_clips_insertion` | 4 | 1.8s |  |
| 73 | `avm1_edittext_path_variable_same_frame` | 11 | 18.4s |  |
| 74 | `avm1_edittext_path_variable_scope` | 10 | 18.5s |  |
| 75 | `avm1_edittext_placed_cxform` | 0 | 17.8s |  |
| 76 | `avm1_edittext_placed_cxform_script` | 3 | 1.7s |  |
| 77 | `avm1_edittext_restrict_onchanged` | 6 | 18.1s |  |
| 78 | `avm1_edittext_rotated_borders` | 0 | 18.0s |  |
| 79 | `avm1_edittext_rotated_color` | 0 | 18.4s |  |
| 80 | `avm1_edittext_rotated_glyphs` | 0 | 1.9s |  |
| 81 | `avm1_edittext_rotated_paragraph` | 0 | 17.8s |  |
| 82 | `avm1_edittext_scaled_glyphs` | 0 | 1.8s |  |
| 83 | `avm1_edittext_tab_render` | 1 | 18.0s |  |
| 84 | `avm1_edittext_tabstops_metric` | 9 | 18.2s |  |
| 85 | `avm1_edittext_wordwrap_render` | 5 | 28.3s |  |
| 86 | `avm1_embed_mixed_style_v15` | 17 | 28.2s |  |
| 87 | `avm1_embed_mixed_style_v8` | 17 | 1.5s |  |
| 88 | `avm1_embed_smalltext_textwidth_v6` | 87 | 36.2s |  |
| 89 | `avm1_empty_clip_drawing_depth_order` | 1 | 29.2s |  |
| 90 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 28.4s |  |
| 91 | `avm1_enterframe_root_goto_opcode` | 7 | 28.9s |  |
| 92 | `avm1_enterframe_root_nextframe` | 22 | 29.1s |  |
| 93 | `avm1_enterframe_sprite_nextframe` | 16 | 3.0s |  |
| 94 | `avm1_exec_order_attached_selfremove` | 18 | 29.1s |  |
| 95 | `avm1_exec_order_dynamic_eligible` | 35 | 3.2s |  |
| 96 | `avm1_exec_order_sibling_interleave` | 38 | 3.4s |  |
| 97 | `avm1_filter_list_overflow` | 2 | 27.5s |  |
| 98 | `avm1_flash_misc_capture` | 19 | 3.2s |  |
| 99 | `avm1_func2_param_register_oob` | 4 | 2.5s |  |
| 100 | `avm1_gnash_flash_probes` | 63 | 27.5s |  |
| 101 | `avm1_gnash_flash_probes_v5` | 77 | 1.4s |  |
| 102 | `avm1_gnash_flash_probes_v6` | 63 | 1.4s |  |
| 103 | `avm1_goto_backward_enterframe_once` | 22 | 27.1s |  |
| 104 | `avm1_goto_current_frame_clip` | 23 | 27.7s |  |
| 105 | `avm1_goto_current_frame_root` | 22 | 27.3s |  |
| 106 | `avm1_goto_skipped_init_call` | 6 | 27.2s |  |
| 107 | `avm1_goto_skipped_init_script` | 5 | 2.8s |  |
| 108 | `avm1_goto_skipped_init_timer` | 6 | 2.8s |  |
| 109 | `avm1_goto_target_child_order_gotoscript` | 6 | 21.0s |  |
| 110 | `avm1_goto_target_child_order_interval` | 7 | 1.8s |  |
| 111 | `avm1_goto_target_child_order_normal` | 5 | 20.9s |  |
| 112 | `avm1_hairline_scaled_instances` | 1 | 23.8s |  |
| 113 | `avm1_hittest_drawing_edge_rule` | 140 | 21.4s |  |
| 114 | `avm1_hittest_hairline` | 28 | 21.4s |  |
| 115 | `avm1_hittest_shape_stale_matrix` | 28 | 21.5s |  |
| 116 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 21.1s |  |
| 117 | `avm1_holder_drawing_under_children` | 1 | 21.0s |  |
| 118 | `avm1_jpeg3_alpha_bitmap` | 0 | 20.9s |  |
| 119 | `avm1_key_isdown_protected` | 8 | 20.9s |  |
| 120 | `avm1_lines_in_open_fill` | 1 | 21.3s |  |
| 121 | `avm1_loaded_bare_goto` | 17 | 29.9s |  |
| 122 | `avm1_loaded_bare_goto_seq` | 4 | 3.5s |  |
| 123 | `avm1_loaded_goto_play_deferred` | 31 | 30.4s |  |
| 124 | `avm1_loaded_order_create_vs_load` | 33 | 3.6s |  |
| 125 | `avm1_loaded_shell_consumers_seq` | 12 | 30.5s |  |
| 126 | `avm1_loaded_shell_root_lookup` | 4 | 29.9s |  |
| 127 | `avm1_loaded_timeline_holder` | 7 | 3.0s |  |
| 128 | `avm1_loaded_unload_deferred` | 5 | 3.1s |  |
| 129 | `avm1_loadvars_ondata_overflow` | 23 | 29.6s |  |
| 130 | `avm1_long_text_layout` | 2 | 2.8s |  |
| 131 | `avm1_many_chars_registry` | 4 | 29.6s |  |
| 132 | `avm1_many_defs_registry` | 13 | 29.3s |  |
| 133 | `avm1_many_functions_registry` | 3 | 12.4s |  |
| 134 | `avm1_mc_button_unified_pick` | 21 | 29.3s |  |
| 135 | `avm1_mc_resolve` | 5 | 2.6s |  |
| 136 | `avm1_mc_super_native_probe` | 18 | 3.0s |  |
| 137 | `avm1_mcl_holder_totalframes` | 5 | 28.0s |  |
| 138 | `avm1_mcl_load_tick` | 15 | 2.9s |  |
| 139 | `avm1_morph_instances_ratio` | 2 | 32.0s |  |
| 140 | `avm1_native_identity_probe_swf5` | 43 | 2.8s |  |
| 141 | `avm1_native_identity_probe_swf6` | 43 | 1.4s |  |
| 142 | `avm1_native_identity_probe_swf7` | 43 | 1.4s |  |
| 143 | `avm1_native_identity_probe_swf8` | 43 | 1.4s |  |
| 144 | `avm1_native_instance_layout` | 12 | 2.6s |  |
| 145 | `avm1_native_residue_probe_swf5` | 24 | 16.6s |  |
| 146 | `avm1_native_residue_probe_swf6` | 24 | 0.9s |  |
| 147 | `avm1_native_residue_probe_swf8` | 24 | 0.9s |  |
| 148 | `avm1_nested_child_swapdepths_remove` | 8 | 16.8s |  |
| 149 | `avm1_nested_po3_filters` | 12 | 4.7s |  |
| 150 | `avm1_onunload_setvar_scope` | 5 | 16.6s |  |
| 151 | `avm1_parent_as3_child_payload` | 2 | 16.7s |  |
| 152 | `avm1_parent_child_bitmap` | 5 | 1.8s |  |
| 153 | `avm1_parent_child_bitmap_fill` | 3 | 1.9s |  |
| 154 | `avm1_parent_child_modify_place` | 5 | 1.8s |  |
| 155 | `avm1_parent_child_morph` | 8 | 1.8s |  |
| 156 | `avm1_parent_child_render` | 7 | 1.9s |  |
| 157 | `avm1_parent_child_sprite_meta` | 8 | 22.7s |  |
| 158 | `avm1_parent_child_text` | 8 | 5.5s |  |
| 159 | `avm1_pixelbounds_dynamic_child` | 1 | 22.0s |  |
| 160 | `avm1_place_occupied_depth_swf5` | 6 | 2.2s |  |
| 161 | `avm1_placed_drawing_color` | 1 | 22.3s |  |
| 162 | `avm1_po3_cm_alpha_bias_edge` | 0 | 2.2s |  |
| 163 | `avm1_po3_cm_folded_clear` | 1 | 2.2s |  |
| 164 | `avm1_po3_cm_live_under_cxform` | 0 | 2.2s |  |
| 165 | `avm1_po3_color_matrix_live` | 0 | 2.2s |  |
| 166 | `avm1_po3_color_matrix_live_clear` | 1 | 2.2s |  |
| 167 | `avm1_po3_color_matrix_live_nested` | 0 | 2.2s |  |
| 168 | `avm1_remove_same_name_other_parent` | 4 | 22.4s |  |
| 169 | `avm1_remove_unload_finalize_overflow` | 4 | 23.1s |  |
| 170 | `avm1_removed_clip_dprops_gc` | 14 | 1.8s |  |
| 171 | `avm1_replace_sprite_keeps_clip` | 36 | 21.4s |  |
| 172 | `avm1_resolve_dotted_getvariable` | 13 | 20.7s |  |
| 173 | `avm1_root_identity_and_playhead` | 3 | 20.7s |  |
| 174 | `avm1_root_onload_child_order` | 11 | 20.8s |  |
| 175 | `avm1_root_onload_proto` | 7 | 1.8s |  |
| 176 | `avm1_rotation_matrix_fixed` | 7 | 1.7s |  |
| 177 | `avm1_runtime_filters` | 3 | 24.3s |  |
| 178 | `avm1_runtime_filters_cm_bitmap` | 5 | 2.4s |  |
| 179 | `avm1_selfgoto_current_frame_opcode` | 8 | 20.9s |  |
| 180 | `avm1_set_new_text_format_color` | 4 | 21.0s |  |
| 181 | `avm1_set_new_text_format_instance` | 5 | 28.6s |  |
| 182 | `avm1_set_new_text_format_paragraph` | 12 | 3.2s |  |
| 183 | `avm1_set_new_text_format_render` | 5 | 35.0s |  |
| 184 | `avm1_set_new_text_format_size` | 5 | 2.5s |  |
| 185 | `avm1_sprite_goto_script_overflow` | 65 | 30.3s |  |
| 186 | `avm1_stroke_hinting_caps` | 1 | 2.8s |  |
| 187 | `avm1_stroke_join_cap_snap` | 0 | 33.2s |  |
| 188 | `avm1_stroke_noscale_signed` | 0 | 30.7s |  |
| 189 | `avm1_stroke_pixel_snap` | 1 | 28.9s |  |
| 190 | `avm1_stroke_pixel_snap_matrix` | 0 | 29.3s |  |
| 191 | `avm1_stroke_seam_caps` | 1 | 28.5s |  |
| 192 | `avm1_stroke_style_id_order` | 1 | 29.0s |  |
| 193 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 20.0s |  |
| 194 | `avm1_swf6_case_insensitive_builtins` | 42 | 19.1s |  |
| 195 | `avm1_swf7_case_sensitive_builtins` | 40 | 1.0s |  |
| 196 | `avm1_tabindex_child_null` | 3 | 1.8s |  |
| 197 | `avm1_tabindex_clip_button_v6` | 28 | 1.8s |  |
| 198 | `avm1_tabindex_clip_button_v8` | 28 | 1.8s |  |
| 199 | `avm1_tabindex_fn2_root_raw` | 4 | 1.9s |  |
| 200 | `avm1_tabindex_fresh_child_coerce` | 4 | 1.8s |  |
| 201 | `avm1_tabindex_mtasc_class_main` | 6 | 2.0s |  |
| 202 | `avm1_tabindex_read_first_coerce` | 5 | 1.9s |  |
| 203 | `avm1_tabindex_textfield_v6` | 13 | 1.9s |  |
| 204 | `avm1_tabindex_textfield_v8` | 13 | 1.0s |  |
| 205 | `avm1_textfield_attached_depth_order` | 1 | 23.9s |  |
| 206 | `avm1_textfield_ctor_shadow_swf6` | 2 | 20.9s |  |
| 207 | `avm1_textfield_ctor_shadow_swf7` | 2 | 1.0s |  |
| 208 | `avm1_textfield_x_bounds_offset` | 10 | 21.0s |  |
| 209 | `avm1_timeline_selfgoto_child_replace` | 27 | 21.4s |  |
| 210 | `avm1_timer_clock_model` | 12 | 21.7s |  |
| 211 | `avm1_timer_function_form_activation` | 3 | 21.3s |  |
| 212 | `avm1_timer_late_frame_check` | 29 | 21.7s |  |
| 213 | `avm1_timer_method_form` | 6 | 21.5s |  |
| 214 | `avm1_timer_native_method_play` | 3 | 1.8s |  |
| 215 | `avm1_timer_overflow` | 10 | 2.3s |  |
| 216 | `avm1_timer_root_goto_stopped_gs` | 3 | 1.8s |  |
| 217 | `avm1_timer_root_goto_stopped_nf` | 3 | 21.0s |  |
| 218 | `avm1_type2_mc_receiver_dispatch` | 7 | 20.8s |  |
| 219 | `avm1_watch_long_name` | 9 | 1.6s |  |
| 220 | `avm1_watch_overflow` | 2 | 2.2s |  |
| 221 | `avm1_wrap_giveup_mixed_runs` | 2 | 1.7s |  |
| 222 | `avm1_xml_first_action_proto` | 2 | 1.6s |  |
| 223 | `avm1_xmlnode_first_action_proto` | 2 | 1.6s |  |
| 224 | `avm1_xscale_double_readback` | 8 | 20.9s |  |
| 225 | `avm2_activation_vtable_bounded` | 5 | 43.8s |  |
| 226 | `avm2_agi_shell` | 6 | 7.5s |  |
| 227 | `avm2_applyfilter_bevel_sample` | 441 | 16.1s |  |
| 228 | `avm2_applyfilter_glow_kernels` | 23 | 7.5s |  |
| 229 | `avm2_applyfilter_gradient_opaque` | 26 | 47.7s |  |
| 230 | `avm2_array_growth_bounded` | 5 | 9.4s |  |
| 231 | `avm2_bitmapdata_draw_edittext_box` | 5 | 8.4s |  |
| 232 | `avm2_bitmapdata_draw_filtered` | 13 | 8.6s |  |
| 233 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 9.4s |  |
| 234 | `avm2_bitmapdata_draw_textfield` | 5 | 9.0s |  |
| 235 | `avm2_bitmapdata_palettemap_index` | 5 | 29.6s |  |
| 236 | `avm2_child_simplebutton` | 10 | 30.0s |  |
| 237 | `avm2_contextmenu_stub` | 4 | 8.7s |  |
| 238 | `avm2_definetext_matrix` | 0 | 12.1s |  |
| 239 | `avm2_drawapi_stroke_snap` | 1 | 30.0s |  |
| 240 | `avm2_e4x_parse_bounded` | 18 | 9.8s |  |
| 241 | `avm2_edittext_placed_cxform` | 0 | 46.0s |  |
| 242 | `avm2_edittext_selection_cxform` | 2 | 26.8s |  |
| 243 | `avm2_embed_bytearray` | 2 | 26.2s |  |
| 244 | `avm2_external_interface_unavailable` | 8 | 26.3s |  |
| 245 | `avm2_findprop_this_resolution` | 13 | 7.4s |  |
| 246 | `avm2_gc_dynprop_tombstone_purge` | 8 | 7.5s |  |
| 247 | `avm2_gc_string_concat_reclaim` | 10 | 7.5s |  |
| 248 | `avm2_gc_string_survives_collect` | 9 | 7.4s |  |
| 249 | `avm2_goto_catchup_scale` | 4 | 7.5s |  |
| 250 | `avm2_graphics_runtime` | 7 | 26.3s |  |
| 251 | `avm2_group_alpha_cab` | 0 | 26.1s |  |
| 252 | `avm2_group_alpha_filter_cm` | 0 | 7.4s |  |
| 253 | `avm2_group_alpha_layer_aadd` | 0 | 53.9s |  |
| 254 | `avm2_group_alpha_layer_inner` | 0 | 9.2s |  |
| 255 | `avm2_group_alpha_multiply` | 0 | 9.2s |  |
| 256 | `avm2_group_alpha_shadow_shape_a50` | 0 | 9.4s |  |
| 257 | `avm2_html_img_loadcount` | 39 | 32.0s |  |
| 258 | `avm2_json_roundtrip_bounded` | 13 | 29.4s |  |
| 259 | `avm2_layer_group_alpha` | 0 | 33.9s |  |
| 260 | `avm2_layer_group_alpha_transparency` | 0 | 1.4s |  |
| 261 | `avm2_layer_group_erase` | 0 | 1.9s |  |
| 262 | `avm2_layer_group_filtered_child` | 0 | 29.0s |  |
| 263 | `avm2_layer_group_overlap_alpha` | 0 | 28.4s |  |
| 264 | `avm2_loader_stub` | 5 | 8.3s |  |
| 265 | `avm2_localconnection_domain` | 4 | 7.5s |  |
| 266 | `avm2_mask_removal_script` | 6 | 27.6s |  |
| 267 | `avm2_misc_rules` | 46 | 8.1s |  |
| 268 | `avm2_morph` | 8 | 26.8s |  |
| 269 | `avm2_parent_child_render` | 11 | 9.7s |  |
| 270 | `avm2_parent_child_static_text` | 12 | 7.8s |  |
| 271 | `avm2_parent_child_symbol_stride` | 6 | 28.0s |  |
| 272 | `avm2_parent_child_symbolclass_domain` | 12 | 7.8s |  |
| 273 | `avm2_pixelbounds_offlist` | 13 | 7.5s |  |
| 274 | `avm2_reflect_trait_hooks` | 30 | 7.8s |  |
| 275 | `avm2_sharedobject_flushstatus` | 4 | 7.6s |  |
| 276 | `avm2_simplebutton_click` | 2 | 7.6s |  |
| 277 | `avm2_slot_default_template` | 34 | 58.6s |  |
| 278 | `avm2_sound_bytes_and_group_format` | 27 | 10.9s |  |
| 279 | `avm2_static_and_store_slots` | 14 | 10.7s |  |
| 280 | `avm2_static_text` | 6 | 34.9s |  |
| 281 | `avm2_strbuf_stale_prefix` | 21 | 10.5s |  |
| 282 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 39.5s |  |
| 283 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 11.1s |  |
| 284 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 36.2s |  |
| 285 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 2.3s |  |
| 286 | `avm2_stroke_curve_scale_s1s4` | 17 | 36.5s |  |
| 287 | `avm2_stroke_translucent_round` | 1 | 36.0s |  |
| 288 | `avm2_textfield_script_edits` | 21 | 11.9s |  |
| 289 | `avm2_timeline_gradients` | 7 | 28.0s |  |
| 290 | `avm2_timeline_solid` | 6 | 8.3s |  |
| 291 | `avm2_timeline_stroke_gradient` | 9 | 8.4s |  |
| 292 | `avm2_timeline_text` | 4 | 7.9s |  |
| 293 | `avm2_tolerant_verify_quarantine` | 2 | 7.4s |  |
| 294 | `avm2_typed_value_ops` | 30 | 7.6s |  |
| 295 | `bitmap_pool_layer_cap` | 1 | 22.5s |  |
| 296 | `broadcast_cross_swf_version` | 4 | 1.8s |  |
| 297 | `broadcast_type1_args` | 14 | 1.7s |  |
| 298 | `coerce_cross_swf_version` | 7 | 1.9s |  |
| 299 | `coerce_recursion_guard` | 1 | 1.7s |  |
| 300 | `coerce_type1_args` | 9 | 1.7s |  |
| 301 | `convertfloat_type1_this` | 3 | 22.3s |  |
| 302 | `ctor_before_first_call_locals` | 5 | 2.1s |  |
| 303 | `ei_closure_scope_order` | 7 | 2.2s |  |
| 304 | `ei_cross_swf_version` | 2 | 2.1s |  |
| 305 | `ei_mc_this_receiver` | 5 | 22.1s |  |
| 306 | `ei_type1_args` | 7 | 2.2s |  |
| 307 | `enterframe_type1_args` | 8 | 22.7s |  |
| 308 | `fn_call_builtin_type1_args` | 10 | 2.4s |  |
| 309 | `fn_call_type1_args` | 7 | 2.1s |  |
| 310 | `fn_empty_method_type1_args` | 10 | 2.2s |  |
| 311 | `group_alpha_cab` | 0 | 26.4s |  |
| 312 | `group_alpha_filter_cm` | 0 | 2.5s |  |
| 313 | `group_alpha_layer_aadd` | 0 | 31.6s |  |
| 314 | `group_alpha_layer_inner` | 0 | 2.4s |  |
| 315 | `group_alpha_multiply` | 0 | 2.3s |  |
| 316 | `group_alpha_shadow_shape_a50` | 0 | 2.5s |  |
| 317 | `layer_group_alpha_transparency` | 0 | 1.2s |  |
| 318 | `layer_group_filtered_child` | 0 | 27.9s |  |
| 319 | `layer_group_in_add_alpha` | 0 | 33.9s |  |
| 320 | `layer_group_overlap_alpha` | 0 | 2.4s |  |
| 321 | `layer_group_overlap_erase` | 0 | 1.2s |  |
| 322 | `lc_method_type1_args` | 7 | 27.8s |  |
| 323 | `lc_onstatus_type1_args` | 3 | 2.2s |  |
| 324 | `lowq_fill_edges` | 0 | 27.8s |  |
| 325 | `lowq_glyph_probe_df2` | 0 | 25.4s |  |
| 326 | `lowq_glyph_probe_df3` | 0 | 2.4s |  |
| 327 | `lowq_gradient_orient_probe` | 0 | 22.0s |  |
| 328 | `lowq_sample_point_probe` | 0 | 21.4s |  |
| 329 | `lowq_stroke_probe` | 0 | 22.1s |  |
| 330 | `lowq_tsnap_tie_probe` | 0 | 21.6s |  |
| 331 | `lv_cross_swf_version` | 5 | 21.5s |  |
| 332 | `lv_ondata_type1_args` | 3 | 21.4s |  |
| 333 | `mask_nested_intersect` | 1 | 25.1s |  |
| 334 | `mask_sibling_union` | 1 | 2.1s |  |
| 335 | `mc_event_cross_swf_version` | 4 | 2.1s |  |
| 336 | `mc_event_type1_args` | 3 | 21.3s |  |
| 337 | `mc_method_v5_caller_gate` | 4 | 1.8s |  |
| 338 | `mc_resolve_type1_args` | 6 | 1.6s |  |
| 339 | `method_type1_args` | 10 | 1.6s |  |
| 340 | `nc_onstatus_closure` | 2 | 1.6s |  |
| 341 | `nc_onstatus_type1_args` | 3 | 1.6s |  |
| 342 | `onconstruct_cross_swf_version` | 4 | 1.6s |  |
| 343 | `onconstruct_type1_args` | 6 | 1.6s |  |
| 344 | `onload_type1_args` | 7 | 1.6s |  |
| 345 | `onunload_type1_args` | 6 | 1.6s |  |
| 346 | `onunload_type1_local_frame` | 2 | 1.6s |  |
| 347 | `resolve_type1_args` | 13 | 1.6s |  |
| 348 | `root_enterframe_cross_swf_version` | 3 | 16.7s |  |
| 349 | `sort_comparator_captured_scope` | 2 | 2.4s |  |
| 350 | `sort_comparator_type1_args` | 5 | 27.2s |  |
| 351 | `string_prim_method_type1_args` | 19 | 2.2s |  |
| 352 | `timer_cross_swf_version` | 3 | 27.8s |  |
| 353 | `timer_type1_args` | 14 | 27.3s |  |
| 354 | `watch_cross_swf_version` | 6 | 2.3s |  |
| 355 | `watch_mc_reentrant_setmember` | 3 | 2.1s |  |
| 356 | `watch_mc_type1_args` | 7 | 2.1s |  |
| 357 | `watch_setmember_type1_args` | 7 | 2.1s |  |
| 358 | `watch_timeline_named_params` | 4 | 2.1s |  |
| 359 | `watch_timeline_reentrant` | 3 | 2.1s |  |
| 360 | `xml_onload_type1_args` | 3 | 27.5s |  |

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
