# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 02:57 UTC

**Git SHA**: `a6c2271e39`

**Run Duration**: 76m 46s

**Filtered**: 0 tests ignored out of 353 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 353 |
| Passing | **352** (99.7%) |
| Failing | 1 |
| Total expected lines | 4025 |
| Matching lines | 4024 (100.0%) |
| Mismatched lines | 1 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**352 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `array_element_type1_args` | 7 | 20.1s |  |
| 2 | `array_method_type1_args` | 7 | 1.5s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 23.4s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 1.8s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 1.8s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 1.7s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 1.8s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 1.8s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 1.8s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 1.7s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 1.7s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 1.5s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 22.9s |  |
| 14 | `avm1_array_native_own_method` | 8 | 2.5s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 2.2s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 1.2s |  |
| 17 | `avm1_attach_clipevent_enterframe` | 11 | 23.3s |  |
| 18 | `avm1_attach_from_stopped_root_enterframe` | 13 | 2.5s |  |
| 19 | `avm1_attach_timeline_frame_order` | 82 | 24.4s |  |
| 20 | `avm1_attached_clip_button_click` | 13 | 24.0s |  |
| 21 | `avm1_attached_clip_color` | 2 | 26.3s |  |
| 22 | `avm1_attached_clip_goto_play` | 14 | 2.7s |  |
| 23 | `avm1_attached_clip_goto_play_nonroot` | 14 | 1.6s |  |
| 24 | `avm1_attached_clip_hidden_capture` | 6 | 23.0s |  |
| 25 | `avm1_attached_clip_holder_render` | 1 | 24.3s |  |
| 26 | `avm1_attached_clip_natural_timeline` | 34 | 21.6s |  |
| 27 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 1.9s |  |
| 28 | `avm1_attached_clip_samename_child` | 32 | 21.4s |  |
| 29 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 21.8s |  |
| 30 | `avm1_attached_clip_selfgoto_trace` | 14 | 22.0s |  |
| 31 | `avm1_attached_clip_tagorder` | 34 | 1.9s |  |
| 32 | `avm1_attached_clip_tagorder_nonroot` | 34 | 1.0s |  |
| 33 | `avm1_attached_clip_tagorder_po3` | 34 | 1.9s |  |
| 34 | `avm1_attached_clip_tagorder_ratio` | 34 | 1.9s |  |
| 35 | `avm1_attached_clip_timeline_child_parent` | 6 | 21.5s |  |
| 36 | `avm1_bare_depth_methods_v7_gate` | 6 | 1.8s |  |
| 37 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 20.6s |  |
| 38 | `avm1_bare_mc_method_scope` | 19 | 20.5s |  |
| 39 | `avm1_bitmap_nearest_tie_stage` | 1 | 23.2s |  |
| 40 | `avm1_bitmapdata_draw_child_color` | 5 | 20.6s |  |
| 41 | `avm1_bitmapdata_draw_edittext` | 3 | 1.7s |  |
| 42 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 21.1s |  |
| 43 | `avm1_browser_eager_init` | 10 | 21.1s |  |
| 44 | `avm1_browser_gated_color` | 3 | 1.7s |  |
| 45 | `avm1_browser_gated_depth` | 7 | 1.7s |  |
| 46 | `avm1_browser_gated_textfield` | 7 | 1.7s |  |
| 47 | `avm1_browser_parked_frame` | 7 | 21.1s |  |
| 48 | `avm1_button_pick_order` | 9 | 2.5s |  |
| 49 | `avm1_button_textfield_path_binding` | 4 | 20.6s |  |
| 50 | `avm1_child_timeline_advance` | 23 | 20.7s |  |
| 51 | `avm1_child_timeline_frame1_stop` | 7 | 1.8s |  |
| 52 | `avm1_child_timeline_holder_stop` | 26 | 1.8s |  |
| 53 | `avm1_child_timeline_loop` | 32 | 1.9s |  |
| 54 | `avm1_clipevent_root_goto_stopped` | 3 | 20.6s |  |
| 55 | `avm1_clone_depth_overflow` | 3 | 21.3s |  |
| 56 | `avm1_clone_depth_removed_reuse` | 4 | 1.7s |  |
| 57 | `avm1_closure_base_clip_root_frame` | 5 | 1.8s |  |
| 58 | `avm1_closure_method_scope` | 7 | 1.8s |  |
| 59 | `avm1_create_text_field_depth` | 9 | 1.7s |  |
| 60 | `avm1_cxform_override_overflow` | 2 | 23.9s |  |
| 61 | `avm1_definetext_matrix` | 0 | 1.8s |  |
| 62 | `avm1_device_edittext_xscale` | 7 | 17.4s |  |
| 63 | `avm1_display_filter_growth_edge_scale` | 0 | 17.8s |  |
| 64 | `avm1_display_prop_coercion` | 36 | 1.9s |  |
| 65 | `avm1_drawapi_stroke_snap` | 1 | 17.7s |  |
| 66 | `avm1_drawing_stroke_scale` | 0 | 18.8s |  |
| 67 | `avm1_dynclip_color_transform` | 2 | 2.1s |  |
| 68 | `avm1_edittext_border_subpixel` | 1 | 17.7s |  |
| 69 | `avm1_edittext_cut_copy_selection` | 9 | 17.5s |  |
| 70 | `avm1_edittext_html_delete_runs` | 4 | 17.1s |  |
| 71 | `avm1_edittext_html_typed_runs` | 3 | 1.8s |  |
| 72 | `avm1_edittext_maxchars_clips_insertion` | 4 | 1.8s |  |
| 73 | `avm1_edittext_path_variable_same_frame` | 11 | 26.1s |  |
| 74 | `avm1_edittext_path_variable_scope` | 10 | 26.2s |  |
| 75 | `avm1_edittext_placed_cxform` | 0 | 26.1s |  |
| 76 | `avm1_edittext_placed_cxform_script` | 3 | 2.4s |  |
| 77 | `avm1_edittext_restrict_onchanged` | 6 | 26.0s |  |
| 78 | `avm1_edittext_rotated_borders` | 0 | 25.9s |  |
| 79 | `avm1_edittext_rotated_color` | 0 | 26.0s |  |
| 80 | `avm1_edittext_rotated_glyphs` | 0 | 2.5s |  |
| 81 | `avm1_edittext_rotated_paragraph` | 0 | 26.0s |  |
| 82 | `avm1_edittext_scaled_glyphs` | 0 | 2.4s |  |
| 83 | `avm1_edittext_tab_render` | 1 | 26.1s |  |
| 84 | `avm1_edittext_tabstops_metric` | 9 | 26.1s |  |
| 85 | `avm1_edittext_wordwrap_render` | 5 | 20.8s |  |
| 86 | `avm1_empty_clip_drawing_depth_order` | 1 | 20.8s |  |
| 87 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 20.9s |  |
| 88 | `avm1_enterframe_root_goto_opcode` | 7 | 20.5s |  |
| 89 | `avm1_enterframe_root_nextframe` | 22 | 20.4s |  |
| 90 | `avm1_enterframe_sprite_nextframe` | 16 | 1.8s |  |
| 91 | `avm1_exec_order_attached_selfremove` | 18 | 20.3s |  |
| 92 | `avm1_exec_order_dynamic_eligible` | 35 | 1.9s |  |
| 93 | `avm1_exec_order_sibling_interleave` | 38 | 2.0s |  |
| 94 | `avm1_filter_list_overflow` | 2 | 20.6s |  |
| 95 | `avm1_func2_param_register_oob` | 4 | 1.6s |  |
| 96 | `avm1_gnash_flash_probes` | 63 | 2.1s |  |
| 97 | `avm1_gnash_flash_probes_v5` | 77 | 17.3s |  |
| 98 | `avm1_gnash_flash_probes_v6` | 63 | 0.9s |  |
| 99 | `avm1_goto_backward_enterframe_once` | 22 | 17.1s |  |
| 100 | `avm1_goto_current_frame_clip` | 23 | 17.2s |  |
| 101 | `avm1_goto_current_frame_root` | 22 | 17.1s |  |
| 102 | `avm1_goto_skipped_init_call` | 6 | 17.1s |  |
| 103 | `avm1_goto_skipped_init_script` | 5 | 1.9s |  |
| 104 | `avm1_goto_skipped_init_timer` | 6 | 1.9s |  |
| 105 | `avm1_goto_target_child_order_gotoscript` | 6 | 17.6s |  |
| 106 | `avm1_goto_target_child_order_interval` | 7 | 1.8s |  |
| 107 | `avm1_goto_target_child_order_normal` | 5 | 18.2s |  |
| 108 | `avm1_hairline_scaled_instances` | 1 | 2.0s |  |
| 109 | `avm1_hittest_drawing_edge_rule` | 140 | 22.3s |  |
| 110 | `avm1_hittest_shape_stale_matrix` | 28 | 22.9s |  |
| 111 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 23.8s |  |
| 112 | `avm1_holder_drawing_under_children` | 1 | 25.9s |  |
| 113 | `avm1_jpeg3_alpha_bitmap` | 0 | 23.6s |  |
| 114 | `avm1_key_isdown_protected` | 8 | 23.2s |  |
| 115 | `avm1_loaded_bare_goto` | 17 | 24.1s |  |
| 116 | `avm1_loaded_bare_goto_seq` | 4 | 3.0s |  |
| 117 | `avm1_loaded_goto_play_deferred` | 31 | 23.4s |  |
| 118 | `avm1_loaded_order_create_vs_load` | 33 | 3.0s |  |
| 119 | `avm1_loaded_shell_consumers_seq` | 12 | 23.3s |  |
| 120 | `avm1_loaded_shell_root_lookup` | 4 | 21.3s |  |
| 121 | `avm1_loaded_timeline_holder` | 7 | 2.3s |  |
| 122 | `avm1_loaded_unload_deferred` | 5 | 21.3s |  |
| 123 | `avm1_loadvars_ondata_overflow` | 23 | 21.3s |  |
| 124 | `avm1_long_text_layout` | 2 | 2.2s |  |
| 125 | `avm1_many_chars_registry` | 4 | 21.4s |  |
| 126 | `avm1_many_defs_registry` | 13 | 22.6s |  |
| 127 | `avm1_many_functions_registry` | 3 | 9.7s |  |
| 128 | `avm1_mc_button_unified_pick` | 21 | 21.6s |  |
| 129 | `avm1_mc_resolve` | 5 | 2.1s |  |
| 130 | `avm1_mc_super_native_probe` | 18 | 2.4s |  |
| 131 | `avm1_mcl_holder_totalframes` | 5 | 2.5s |  |
| 132 | `avm1_mcl_load_tick` | 15 | 1.9s |  |
| 133 | `avm1_morph_instances_ratio` | 2 | 24.1s |  |
| 134 | `avm1_native_identity_probe_swf5` | 43 | 20.9s |  |
| 135 | `avm1_native_identity_probe_swf6` | 43 | 0.9s |  |
| 136 | `avm1_native_identity_probe_swf7` | 43 | 0.9s |  |
| 137 | `avm1_native_identity_probe_swf8` | 43 | 1.0s |  |
| 138 | `avm1_native_instance_layout` | 12 | 1.7s |  |
| 139 | `avm1_native_residue_probe_swf5` | 24 | 1.8s |  |
| 140 | `avm1_native_residue_probe_swf6` | 24 | 0.9s |  |
| 141 | `avm1_native_residue_probe_swf8` | 24 | 0.9s |  |
| 142 | `avm1_nested_child_swapdepths_remove` | 8 | 20.9s |  |
| 143 | `avm1_nested_po3_filters` | 12 | 2.4s |  |
| 144 | `avm1_onunload_setvar_scope` | 5 | 20.4s |  |
| 145 | `avm1_parent_as3_child_payload` | 2 | 20.5s |  |
| 146 | `avm1_parent_child_bitmap` | 5 | 1.8s |  |
| 147 | `avm1_parent_child_bitmap_fill` | 3 | 23.3s |  |
| 148 | `avm1_parent_child_modify_place` | 5 | 1.8s |  |
| 149 | `avm1_parent_child_morph` | 8 | 1.9s |  |
| 150 | `avm1_parent_child_render` | 7 | 1.9s |  |
| 151 | `avm1_parent_child_sprite_meta` | 8 | 1.9s |  |
| 152 | `avm1_parent_child_text` | 8 | 1.9s |  |
| 153 | `avm1_pixelbounds_dynamic_child` | 1 | 20.6s |  |
| 154 | `avm1_place_occupied_depth_swf5` | 6 | 1.8s |  |
| 155 | `avm1_placed_drawing_color` | 1 | 20.9s |  |
| 156 | `avm1_po3_cm_alpha_bias_edge` | 0 | 4.5s |  |
| 157 | `avm1_po3_cm_folded_clear` | 1 | 1.7s |  |
| 158 | `avm1_po3_cm_live_under_cxform` | 0 | 1.7s |  |
| 159 | `avm1_po3_color_matrix_live` | 0 | 1.7s |  |
| 160 | `avm1_po3_color_matrix_live_clear` | 1 | 1.7s |  |
| 161 | `avm1_po3_color_matrix_live_nested` | 0 | 1.7s |  |
| 162 | `avm1_remove_same_name_other_parent` | 4 | 20.5s |  |
| 163 | `avm1_remove_unload_finalize_overflow` | 4 | 22.7s |  |
| 164 | `avm1_removed_clip_dprops_gc` | 14 | 1.8s |  |
| 165 | `avm1_replace_sprite_keeps_clip` | 36 | 20.9s |  |
| 166 | `avm1_resolve_dotted_getvariable` | 13 | 20.2s |  |
| 167 | `avm1_root_identity_and_playhead` | 3 | 20.4s |  |
| 168 | `avm1_root_onload_child_order` | 11 | 20.7s |  |
| 169 | `avm1_root_onload_proto` | 7 | 1.8s |  |
| 170 | `avm1_rotation_matrix_fixed` | 7 | 1.7s |  |
| 171 | `avm1_runtime_filters` | 3 | 23.7s |  |
| 172 | `avm1_runtime_filters_cm_bitmap` | 5 | 2.4s |  |
| 173 | `avm1_selfgoto_current_frame_opcode` | 8 | 20.7s |  |
| 174 | `avm1_set_new_text_format_color` | 4 | 20.8s |  |
| 175 | `avm1_set_new_text_format_instance` | 5 | 20.3s |  |
| 176 | `avm1_set_new_text_format_paragraph` | 12 | 1.8s |  |
| 177 | `avm1_set_new_text_format_render` | 5 | 20.8s |  |
| 178 | `avm1_set_new_text_format_size` | 5 | 1.6s |  |
| 179 | `avm1_sprite_goto_script_overflow` | 65 | 20.7s |  |
| 180 | `avm1_stroke_hinting_caps` | 1 | 21.8s |  |
| 181 | `avm1_stroke_join_cap_snap` | 0 | 20.4s |  |
| 182 | `avm1_stroke_noscale_signed` | 0 | 18.9s |  |
| 183 | `avm1_stroke_pixel_snap` | 1 | 19.6s |  |
| 184 | `avm1_stroke_pixel_snap_matrix` | 0 | 18.6s |  |
| 185 | `avm1_stroke_seam_caps` | 1 | 18.2s |  |
| 186 | `avm1_stroke_style_id_order` | 1 | 18.0s |  |
| 187 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 18.5s |  |
| 188 | `avm1_swf6_case_insensitive_builtins` | 42 | 18.4s |  |
| 189 | `avm1_swf7_case_sensitive_builtins` | 40 | 1.0s |  |
| 190 | `avm1_tabindex_child_null` | 3 | 1.9s |  |
| 191 | `avm1_tabindex_clip_button_v6` | 28 | 1.9s |  |
| 192 | `avm1_tabindex_clip_button_v8` | 28 | 1.6s |  |
| 193 | `avm1_tabindex_fn2_root_raw` | 4 | 1.6s |  |
| 194 | `avm1_tabindex_fresh_child_coerce` | 4 | 1.6s |  |
| 195 | `avm1_tabindex_mtasc_class_main` | 6 | 1.7s |  |
| 196 | `avm1_tabindex_read_first_coerce` | 5 | 1.6s |  |
| 197 | `avm1_tabindex_textfield_v6` | 13 | 1.7s |  |
| 198 | `avm1_tabindex_textfield_v8` | 13 | 1.0s |  |
| 199 | `avm1_textfield_attached_depth_order` | 1 | 1.9s |  |
| 200 | `avm1_textfield_ctor_shadow_swf6` | 2 | 1.7s |  |
| 201 | `avm1_textfield_ctor_shadow_swf7` | 2 | 0.9s |  |
| 202 | `avm1_textfield_x_bounds_offset` | 10 | 20.7s |  |
| 203 | `avm1_timeline_selfgoto_child_replace` | 27 | 21.0s |  |
| 204 | `avm1_timer_clock_model` | 12 | 26.8s |  |
| 205 | `avm1_timer_function_form_activation` | 3 | 26.6s |  |
| 206 | `avm1_timer_late_frame_check` | 29 | 26.9s |  |
| 207 | `avm1_timer_method_form` | 6 | 26.5s |  |
| 208 | `avm1_timer_native_method_play` | 3 | 2.6s |  |
| 209 | `avm1_timer_overflow` | 10 | 3.4s |  |
| 210 | `avm1_timer_root_goto_stopped_gs` | 3 | 2.6s |  |
| 211 | `avm1_timer_root_goto_stopped_nf` | 3 | 2.4s |  |
| 212 | `avm1_type2_mc_receiver_dispatch` | 7 | 26.3s |  |
| 213 | `avm1_watch_long_name` | 9 | 2.5s |  |
| 214 | `avm1_watch_overflow` | 2 | 3.2s |  |
| 215 | `avm1_wrap_giveup_mixed_runs` | 2 | 2.5s |  |
| 216 | `avm1_xml_first_action_proto` | 2 | 2.7s |  |
| 217 | `avm1_xmlnode_first_action_proto` | 2 | 2.5s |  |
| 218 | `avm1_xscale_double_readback` | 8 | 28.1s |  |
| 219 | `avm2_activation_vtable_bounded` | 5 | 59.6s |  |
| 220 | `avm2_agi_shell` | 6 | 10.6s |  |
| 221 | `avm2_applyfilter_bevel_sample` | 441 | 25.6s |  |
| 222 | `avm2_applyfilter_glow_kernels` | 23 | 10.6s |  |
| 223 | `avm2_applyfilter_gradient_opaque` | 26 | 11.6s |  |
| 224 | `avm2_array_growth_bounded` | 5 | 11.2s |  |
| 225 | `avm2_bitmapdata_draw_edittext_box` | 5 | 10.3s |  |
| 226 | `avm2_bitmapdata_draw_filtered` | 13 | 10.5s |  |
| 227 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 11.4s |  |
| 228 | `avm2_bitmapdata_draw_textfield` | 5 | 36.0s |  |
| 229 | `avm2_bitmapdata_palettemap_index` | 5 | 21.6s |  |
| 230 | `avm2_child_simplebutton` | 10 | 21.6s |  |
| 231 | `avm2_contextmenu_stub` | 4 | 6.5s |  |
| 232 | `avm2_definetext_matrix` | 0 | 8.7s |  |
| 233 | `avm2_drawapi_stroke_snap` | 1 | 21.3s |  |
| 234 | `avm2_e4x_parse_bounded` | 18 | 7.4s |  |
| 235 | `avm2_edittext_placed_cxform` | 0 | 21.9s |  |
| 236 | `avm2_edittext_selection_cxform` | 2 | 21.7s |  |
| 237 | `avm2_embed_bytearray` | 2 | 21.4s |  |
| 238 | `avm2_external_interface_unavailable` | 8 | 6.5s |  |
| 239 | `avm2_findprop_this_resolution` | 13 | 6.7s |  |
| 240 | `avm2_gc_dynprop_tombstone_purge` | 8 | 42.9s |  |
| 241 | `avm2_gc_string_concat_reclaim` | 10 | 7.5s |  |
| 242 | `avm2_gc_string_survives_collect` | 9 | 7.5s |  |
| 243 | `avm2_goto_catchup_scale` | 4 | 7.6s |  |
| 244 | `avm2_graphics_runtime` | 7 | 28.9s |  |
| 245 | `avm2_group_alpha_cab` | 0 | 26.6s |  |
| 246 | `avm2_group_alpha_filter_cm` | 0 | 7.7s |  |
| 247 | `avm2_group_alpha_layer_aadd` | 0 | 7.6s |  |
| 248 | `avm2_group_alpha_layer_inner` | 0 | 7.6s |  |
| 249 | `avm2_group_alpha_multiply` | 0 | 1.1s |  |
| 250 | `avm2_group_alpha_shadow_shape_a50` | 0 | 7.6s |  |
| 251 | `avm2_html_img_loadcount` | 39 | 28.4s |  |
| 252 | `avm2_json_roundtrip_bounded` | 13 | 57.0s |  |
| 253 | `avm2_layer_group_alpha` | 0 | 39.0s |  |
| 254 | `avm2_layer_group_alpha_transparency` | 0 | 37.4s |  |
| 255 | `avm2_layer_group_erase` | 0 | 2.1s |  |
| 256 | `avm2_layer_group_filtered_child` | 0 | 33.9s |  |
| 257 | `avm2_layer_group_overlap_alpha` | 0 | 33.7s |  |
| 258 | `avm2_loader_stub` | 5 | 10.1s |  |
| 259 | `avm2_localconnection_domain` | 4 | 10.1s |  |
| 260 | `avm2_mask_removal_script` | 6 | 34.9s |  |
| 261 | `avm2_morph` | 8 | 33.8s |  |
| 262 | `avm2_parent_child_render` | 11 | 13.1s |  |
| 263 | `avm2_parent_child_static_text` | 12 | 10.6s |  |
| 264 | `avm2_parent_child_symbol_stride` | 6 | 31.3s |  |
| 265 | `avm2_parent_child_symbolclass_domain` | 12 | 3.8s |  |
| 266 | `avm2_pixelbounds_offlist` | 13 | 30.1s |  |
| 267 | `avm2_reflect_trait_hooks` | 30 | 9.2s |  |
| 268 | `avm2_sharedobject_flushstatus` | 4 | 9.4s |  |
| 269 | `avm2_simplebutton_click` | 2 | 9.2s |  |
| 270 | `avm2_slot_default_template` | 34 | 9.2s |  |
| 271 | `avm2_sound_bytes_and_group_format` | 27 | 9.5s |  |
| 272 | `avm2_static_and_store_slots` | 14 | 9.2s |  |
| 273 | `avm2_static_text` | 6 | 31.7s |  |
| 274 | `avm2_strbuf_stale_prefix` | 21 | 9.3s |  |
| 275 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 26.7s |  |
| 276 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 62.2s |  |
| 277 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 36.0s |  |
| 278 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 2.1s |  |
| 279 | `avm2_stroke_curve_scale_s1s4` | 17 | 35.9s |  |
| 280 | `avm2_stroke_translucent_round` | 1 | 35.5s |  |
| 281 | `avm2_timeline_gradients` | 7 | 36.7s |  |
| 282 | `avm2_timeline_solid` | 6 | 11.3s |  |
| 283 | `avm2_timeline_stroke_gradient` | 9 | 11.6s |  |
| 284 | `avm2_timeline_text` | 4 | 36.0s |  |
| 285 | `avm2_tolerant_verify_quarantine` | 2 | 10.1s |  |
| 286 | `avm2_typed_value_ops` | 30 | 10.4s |  |
| 287 | `bitmap_pool_layer_cap` | 1 | 28.7s |  |
| 288 | `broadcast_cross_swf_version` | 4 | 26.3s |  |
| 289 | `broadcast_type1_args` | 14 | 25.9s |  |
| 290 | `coerce_cross_swf_version` | 7 | 2.3s |  |
| 291 | `coerce_recursion_guard` | 1 | 2.2s |  |
| 292 | `coerce_type1_args` | 9 | 2.2s |  |
| 293 | `convertfloat_type1_this` | 3 | 2.1s |  |
| 294 | `ctor_before_first_call_locals` | 5 | 2.2s |  |
| 295 | `ei_closure_scope_order` | 7 | 2.2s |  |
| 296 | `ei_cross_swf_version` | 2 | 2.2s |  |
| 297 | `ei_mc_this_receiver` | 5 | 2.3s |  |
| 298 | `ei_type1_args` | 7 | 20.3s |  |
| 299 | `enterframe_type1_args` | 8 | 20.5s |  |
| 300 | `fn_call_builtin_type1_args` | 10 | 1.6s |  |
| 301 | `fn_call_type1_args` | 7 | 1.6s |  |
| 302 | `fn_empty_method_type1_args` | 10 | 1.6s |  |
| 303 | `group_alpha_cab` | 0 | 23.2s |  |
| 304 | `group_alpha_filter_cm` | 0 | 1.7s |  |
| 305 | `group_alpha_layer_aadd` | 0 | 1.7s |  |
| 306 | `group_alpha_layer_inner` | 0 | 1.7s |  |
| 307 | `group_alpha_multiply` | 0 | 0.9s |  |
| 308 | `group_alpha_shadow_shape_a50` | 0 | 1.8s |  |
| 309 | `layer_group_alpha_transparency` | 0 | 1.7s |  |
| 310 | `layer_group_filtered_child` | 0 | 20.0s |  |
| 311 | `layer_group_in_add_alpha` | 0 | 20.2s |  |
| 312 | `layer_group_overlap_alpha` | 0 | 1.7s |  |
| 313 | `layer_group_overlap_erase` | 0 | 0.9s |  |
| 314 | `lc_method_type1_args` | 7 | 20.0s |  |
| 315 | `lc_onstatus_type1_args` | 3 | 1.6s |  |
| 316 | `lowq_fill_edges` | 0 | 19.9s |  |
| 317 | `lowq_glyph_probe_df2` | 0 | 21.1s |  |
| 318 | `lowq_glyph_probe_df3` | 0 | 1.9s |  |
| 319 | `lowq_gradient_orient_probe` | 0 | 20.4s |  |
| 320 | `lowq_sample_point_probe` | 0 | 26.1s |  |
| 321 | `lowq_stroke_probe` | 0 | 23.5s |  |
| 322 | `lowq_tsnap_tie_probe` | 0 | 22.9s |  |
| 323 | `lv_cross_swf_version` | 5 | 23.1s |  |
| 324 | `lv_ondata_type1_args` | 3 | 22.7s |  |
| 325 | `mask_nested_intersect` | 1 | 26.7s |  |
| 326 | `mask_sibling_union` | 1 | 1.9s |  |
| 327 | `mc_event_cross_swf_version` | 4 | 1.9s |  |
| 328 | `mc_event_type1_args` | 3 | 22.9s |  |
| 329 | `mc_method_v5_caller_gate` | 4 | 1.9s |  |
| 330 | `mc_resolve_type1_args` | 6 | 1.7s |  |
| 331 | `method_type1_args` | 10 | 23.1s |  |
| 332 | `nc_onstatus_closure` | 2 | 22.9s |  |
| 333 | `nc_onstatus_type1_args` | 3 | 2.2s |  |
| 334 | `onconstruct_cross_swf_version` | 4 | 23.0s |  |
| 335 | `onconstruct_type1_args` | 6 | 2.1s |  |
| 336 | `onload_type1_args` | 7 | 2.2s |  |
| 337 | `onunload_type1_args` | 6 | 2.0s |  |
| 338 | `onunload_type1_local_frame` | 2 | 2.1s |  |
| 339 | `resolve_type1_args` | 13 | 2.2s |  |
| 340 | `root_enterframe_cross_swf_version` | 3 | 23.1s |  |
| 341 | `sort_comparator_captured_scope` | 2 | 2.4s |  |
| 342 | `sort_comparator_type1_args` | 5 | 19.8s |  |
| 343 | `string_prim_method_type1_args` | 19 | 1.3s |  |
| 344 | `timer_cross_swf_version` | 3 | 19.9s |  |
| 345 | `timer_type1_args` | 14 | 20.1s |  |
| 346 | `watch_cross_swf_version` | 6 | 1.4s |  |
| 347 | `watch_mc_reentrant_setmember` | 3 | 1.3s |  |
| 348 | `watch_mc_type1_args` | 7 | 1.3s |  |
| 349 | `watch_setmember_type1_args` | 7 | 1.3s |  |
| 350 | `watch_timeline_named_params` | 4 | 1.3s |  |
| 351 | `watch_timeline_reentrant` | 3 | 1.3s |  |
| 352 | `xml_onload_type1_args` | 3 | 20.4s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**1 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `avm1_hittest_hairline` | 96.4% | 27 | 28 | 1 |  |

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
| 1 | `avm1_hittest_hairline` | 96.4% | 27/28 | 28 | 28 |  |
