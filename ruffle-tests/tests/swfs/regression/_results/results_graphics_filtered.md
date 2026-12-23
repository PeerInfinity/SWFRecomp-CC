# Ruffle Test Results (Filtered)

**Date**: 2026-12-23 21:13 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 79m 17s

**Filtered**: 0 tests ignored out of 349 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 349 |
| Passing | **348** (99.7%) |
| Failing | 1 |
| Total expected lines | 3917 |
| Matching lines | 3916 (100.0%) |
| Mismatched lines | 1 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**348 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `array_element_type1_args` | 7 | 27.6s |  |
| 2 | `array_method_type1_args` | 7 | 2.5s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 32.2s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 2.8s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 2.8s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 2.7s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 2.8s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 2.8s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 2.8s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 2.7s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 2.7s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 2.5s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 19.7s |  |
| 14 | `avm1_array_native_own_method` | 8 | 1.6s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 1.6s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 0.9s |  |
| 17 | `avm1_attach_clipevent_enterframe` | 11 | 19.9s |  |
| 18 | `avm1_attach_from_stopped_root_enterframe` | 13 | 1.8s |  |
| 19 | `avm1_attach_timeline_frame_order` | 82 | 20.3s |  |
| 20 | `avm1_attached_clip_button_click` | 13 | 20.1s |  |
| 21 | `avm1_attached_clip_color` | 2 | 22.7s |  |
| 22 | `avm1_attached_clip_goto_play` | 14 | 1.9s |  |
| 23 | `avm1_attached_clip_goto_play_nonroot` | 14 | 1.1s |  |
| 24 | `avm1_attached_clip_hidden_capture` | 6 | 20.1s |  |
| 25 | `avm1_attached_clip_holder_render` | 1 | 22.2s |  |
| 26 | `avm1_attached_clip_natural_timeline` | 34 | 19.8s |  |
| 27 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 1.7s |  |
| 28 | `avm1_attached_clip_samename_child` | 32 | 19.7s |  |
| 29 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 19.6s |  |
| 30 | `avm1_attached_clip_selfgoto_trace` | 14 | 19.9s |  |
| 31 | `avm1_attached_clip_tagorder` | 34 | 1.7s |  |
| 32 | `avm1_attached_clip_tagorder_nonroot` | 34 | 0.8s |  |
| 33 | `avm1_attached_clip_tagorder_po3` | 34 | 1.7s |  |
| 34 | `avm1_attached_clip_tagorder_ratio` | 34 | 1.7s |  |
| 35 | `avm1_attached_clip_timeline_child_parent` | 6 | 19.9s |  |
| 36 | `avm1_bare_depth_methods_v7_gate` | 6 | 1.6s |  |
| 37 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 21.4s |  |
| 38 | `avm1_bare_mc_method_scope` | 19 | 21.5s |  |
| 39 | `avm1_bitmap_nearest_tie_stage` | 1 | 24.4s |  |
| 40 | `avm1_bitmapdata_draw_child_color` | 5 | 21.9s |  |
| 41 | `avm1_bitmapdata_draw_edittext` | 3 | 2.1s |  |
| 42 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 21.7s |  |
| 43 | `avm1_browser_eager_init` | 10 | 21.7s |  |
| 44 | `avm1_browser_gated_color` | 3 | 2.3s |  |
| 45 | `avm1_browser_gated_depth` | 7 | 2.1s |  |
| 46 | `avm1_browser_gated_textfield` | 7 | 2.1s |  |
| 47 | `avm1_browser_parked_frame` | 7 | 21.5s |  |
| 48 | `avm1_button_pick_order` | 9 | 3.5s |  |
| 49 | `avm1_button_textfield_path_binding` | 4 | 28.8s |  |
| 50 | `avm1_child_timeline_advance` | 23 | 29.2s |  |
| 51 | `avm1_child_timeline_frame1_stop` | 7 | 3.0s |  |
| 52 | `avm1_child_timeline_holder_stop` | 26 | 3.0s |  |
| 53 | `avm1_child_timeline_loop` | 32 | 3.2s |  |
| 54 | `avm1_clipevent_root_goto_stopped` | 3 | 29.0s |  |
| 55 | `avm1_clone_depth_overflow` | 3 | 30.0s |  |
| 56 | `avm1_clone_depth_removed_reuse` | 4 | 2.8s |  |
| 57 | `avm1_closure_base_clip_root_frame` | 5 | 3.0s |  |
| 58 | `avm1_closure_method_scope` | 7 | 3.0s |  |
| 59 | `avm1_create_text_field_depth` | 9 | 2.9s |  |
| 60 | `avm1_cxform_override_overflow` | 2 | 33.1s |  |
| 61 | `avm1_definetext_matrix` | 0 | 1.7s |  |
| 62 | `avm1_device_edittext_xscale` | 7 | 20.5s |  |
| 63 | `avm1_display_filter_growth_edge_scale` | 0 | 20.8s |  |
| 64 | `avm1_display_prop_coercion` | 36 | 1.9s |  |
| 65 | `avm1_drawapi_stroke_snap` | 1 | 20.6s |  |
| 66 | `avm1_drawing_stroke_scale` | 0 | 22.1s |  |
| 67 | `avm1_dynclip_color_transform` | 2 | 2.0s |  |
| 68 | `avm1_edittext_border_subpixel` | 1 | 20.5s |  |
| 69 | `avm1_edittext_cut_copy_selection` | 9 | 20.8s |  |
| 70 | `avm1_edittext_html_delete_runs` | 4 | 20.5s |  |
| 71 | `avm1_edittext_html_typed_runs` | 3 | 1.8s |  |
| 72 | `avm1_edittext_maxchars_clips_insertion` | 4 | 1.7s |  |
| 73 | `avm1_edittext_path_variable_same_frame` | 11 | 25.7s |  |
| 74 | `avm1_edittext_path_variable_scope` | 10 | 25.9s |  |
| 75 | `avm1_edittext_placed_cxform` | 0 | 25.9s |  |
| 76 | `avm1_edittext_placed_cxform_script` | 3 | 2.2s |  |
| 77 | `avm1_edittext_restrict_onchanged` | 6 | 25.5s |  |
| 78 | `avm1_edittext_rotated_borders` | 0 | 25.7s |  |
| 79 | `avm1_edittext_rotated_color` | 0 | 26.1s |  |
| 80 | `avm1_edittext_rotated_glyphs` | 0 | 2.2s |  |
| 81 | `avm1_edittext_rotated_paragraph` | 0 | 25.7s |  |
| 82 | `avm1_edittext_scaled_glyphs` | 0 | 2.1s |  |
| 83 | `avm1_edittext_tab_render` | 1 | 25.7s |  |
| 84 | `avm1_edittext_tabstops_metric` | 9 | 25.7s |  |
| 85 | `avm1_edittext_wordwrap_render` | 5 | 30.9s |  |
| 86 | `avm1_empty_clip_drawing_depth_order` | 1 | 27.6s |  |
| 87 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 27.1s |  |
| 88 | `avm1_enterframe_root_goto_opcode` | 7 | 26.4s |  |
| 89 | `avm1_enterframe_root_nextframe` | 22 | 26.8s |  |
| 90 | `avm1_enterframe_sprite_nextframe` | 16 | 2.9s |  |
| 91 | `avm1_exec_order_attached_selfremove` | 18 | 27.1s |  |
| 92 | `avm1_exec_order_dynamic_eligible` | 35 | 3.1s |  |
| 93 | `avm1_exec_order_sibling_interleave` | 38 | 3.3s |  |
| 94 | `avm1_filter_list_overflow` | 2 | 27.2s |  |
| 95 | `avm1_func2_param_register_oob` | 4 | 2.6s |  |
| 96 | `avm1_gnash_flash_probes` | 63 | 3.2s |  |
| 97 | `avm1_gnash_flash_probes_v5` | 77 | 20.4s |  |
| 98 | `avm1_gnash_flash_probes_v6` | 63 | 0.9s |  |
| 99 | `avm1_goto_backward_enterframe_once` | 22 | 20.3s |  |
| 100 | `avm1_goto_current_frame_clip` | 23 | 20.7s |  |
| 101 | `avm1_goto_current_frame_root` | 22 | 20.3s |  |
| 102 | `avm1_goto_skipped_init_call` | 6 | 20.7s |  |
| 103 | `avm1_goto_skipped_init_script` | 5 | 1.9s |  |
| 104 | `avm1_goto_skipped_init_timer` | 6 | 1.9s |  |
| 105 | `avm1_goto_target_child_order_gotoscript` | 6 | 20.7s |  |
| 106 | `avm1_goto_target_child_order_interval` | 7 | 1.8s |  |
| 107 | `avm1_goto_target_child_order_normal` | 5 | 20.6s |  |
| 108 | `avm1_hairline_scaled_instances` | 1 | 1.8s |  |
| 109 | `avm1_hittest_drawing_edge_rule` | 140 | 18.2s |  |
| 110 | `avm1_hittest_shape_stale_matrix` | 28 | 19.5s |  |
| 111 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 17.8s |  |
| 112 | `avm1_holder_drawing_under_children` | 1 | 20.4s |  |
| 113 | `avm1_jpeg3_alpha_bitmap` | 0 | 18.4s |  |
| 114 | `avm1_key_isdown_protected` | 8 | 18.6s |  |
| 115 | `avm1_loaded_bare_goto` | 17 | 19.3s |  |
| 116 | `avm1_loaded_bare_goto_seq` | 4 | 2.5s |  |
| 117 | `avm1_loaded_goto_play_deferred` | 31 | 18.9s |  |
| 118 | `avm1_loaded_order_create_vs_load` | 33 | 2.5s |  |
| 119 | `avm1_loaded_shell_consumers_seq` | 12 | 18.6s |  |
| 120 | `avm1_loaded_shell_root_lookup` | 4 | 26.9s |  |
| 121 | `avm1_loaded_timeline_holder` | 7 | 2.9s |  |
| 122 | `avm1_loaded_unload_deferred` | 5 | 26.9s |  |
| 123 | `avm1_loadvars_ondata_overflow` | 23 | 26.9s |  |
| 124 | `avm1_long_text_layout` | 2 | 2.8s |  |
| 125 | `avm1_many_chars_registry` | 4 | 26.9s |  |
| 126 | `avm1_many_defs_registry` | 13 | 28.8s |  |
| 127 | `avm1_many_functions_registry` | 3 | 12.4s |  |
| 128 | `avm1_mc_button_unified_pick` | 21 | 26.9s |  |
| 129 | `avm1_mc_resolve` | 5 | 2.6s |  |
| 130 | `avm1_mc_super_native_probe` | 18 | 3.0s |  |
| 131 | `avm1_mcl_holder_totalframes` | 5 | 3.0s |  |
| 132 | `avm1_mcl_load_tick` | 15 | 2.8s |  |
| 133 | `avm1_morph_instances_ratio` | 2 | 30.3s |  |
| 134 | `avm1_native_identity_probe_swf5` | 43 | 26.3s |  |
| 135 | `avm1_native_identity_probe_swf6` | 43 | 1.3s |  |
| 136 | `avm1_native_identity_probe_swf7` | 43 | 1.4s |  |
| 137 | `avm1_native_identity_probe_swf8` | 43 | 1.4s |  |
| 138 | `avm1_native_instance_layout` | 12 | 2.5s |  |
| 139 | `avm1_nested_child_swapdepths_remove` | 8 | 26.4s |  |
| 140 | `avm1_nested_po3_filters` | 12 | 3.5s |  |
| 141 | `avm1_onunload_setvar_scope` | 5 | 26.6s |  |
| 142 | `avm1_parent_as3_child_payload` | 2 | 2.7s |  |
| 143 | `avm1_parent_child_bitmap` | 5 | 2.8s |  |
| 144 | `avm1_parent_child_bitmap_fill` | 3 | 25.5s |  |
| 145 | `avm1_parent_child_modify_place` | 5 | 2.1s |  |
| 146 | `avm1_parent_child_morph` | 8 | 2.5s |  |
| 147 | `avm1_parent_child_render` | 7 | 2.1s |  |
| 148 | `avm1_parent_child_sprite_meta` | 8 | 2.2s |  |
| 149 | `avm1_parent_child_text` | 8 | 2.1s |  |
| 150 | `avm1_pixelbounds_dynamic_child` | 1 | 22.4s |  |
| 151 | `avm1_place_occupied_depth_swf5` | 6 | 2.0s |  |
| 152 | `avm1_placed_drawing_color` | 1 | 23.0s |  |
| 153 | `avm1_po3_cm_alpha_bias_edge` | 0 | 22.3s |  |
| 154 | `avm1_po3_cm_folded_clear` | 1 | 2.0s |  |
| 155 | `avm1_po3_cm_live_under_cxform` | 0 | 2.0s |  |
| 156 | `avm1_po3_color_matrix_live` | 0 | 6.0s |  |
| 157 | `avm1_po3_color_matrix_live_clear` | 1 | 2.4s |  |
| 158 | `avm1_po3_color_matrix_live_nested` | 0 | 2.3s |  |
| 159 | `avm1_remove_same_name_other_parent` | 4 | 26.2s |  |
| 160 | `avm1_remove_unload_finalize_overflow` | 4 | 28.8s |  |
| 161 | `avm1_removed_clip_dprops_gc` | 14 | 2.4s |  |
| 162 | `avm1_resolve_dotted_getvariable` | 13 | 2.3s |  |
| 163 | `avm1_root_identity_and_playhead` | 3 | 26.1s |  |
| 164 | `avm1_root_onload_child_order` | 11 | 26.7s |  |
| 165 | `avm1_root_onload_proto` | 7 | 2.5s |  |
| 166 | `avm1_rotation_matrix_fixed` | 7 | 2.4s |  |
| 167 | `avm1_runtime_filters` | 3 | 27.2s |  |
| 168 | `avm1_runtime_filters_cm_bitmap` | 5 | 5.1s |  |
| 169 | `avm1_selfgoto_current_frame_opcode` | 8 | 19.8s |  |
| 170 | `avm1_set_new_text_format_color` | 4 | 20.0s |  |
| 171 | `avm1_set_new_text_format_instance` | 5 | 19.6s |  |
| 172 | `avm1_set_new_text_format_paragraph` | 12 | 1.8s |  |
| 173 | `avm1_set_new_text_format_render` | 5 | 20.1s |  |
| 174 | `avm1_set_new_text_format_size` | 5 | 1.6s |  |
| 175 | `avm1_sprite_goto_script_overflow` | 65 | 20.1s |  |
| 176 | `avm1_stroke_hinting_caps` | 1 | 1.9s |  |
| 177 | `avm1_stroke_join_cap_snap` | 0 | 21.9s |  |
| 178 | `avm1_stroke_noscale_signed` | 0 | 20.5s |  |
| 179 | `avm1_stroke_pixel_snap` | 1 | 20.0s |  |
| 180 | `avm1_stroke_pixel_snap_matrix` | 0 | 30.5s |  |
| 181 | `avm1_stroke_seam_caps` | 1 | 26.1s |  |
| 182 | `avm1_stroke_style_id_order` | 1 | 25.7s |  |
| 183 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 26.0s |  |
| 184 | `avm1_swf6_case_insensitive_builtins` | 42 | 26.1s |  |
| 185 | `avm1_swf7_case_sensitive_builtins` | 40 | 1.4s |  |
| 186 | `avm1_tabindex_child_null` | 3 | 2.5s |  |
| 187 | `avm1_tabindex_clip_button_v6` | 28 | 2.5s |  |
| 188 | `avm1_tabindex_clip_button_v8` | 28 | 2.4s |  |
| 189 | `avm1_tabindex_fn2_root_raw` | 4 | 2.5s |  |
| 190 | `avm1_tabindex_fresh_child_coerce` | 4 | 2.4s |  |
| 191 | `avm1_tabindex_mtasc_class_main` | 6 | 25.7s |  |
| 192 | `avm1_tabindex_read_first_coerce` | 5 | 2.0s |  |
| 193 | `avm1_tabindex_textfield_v6` | 13 | 2.1s |  |
| 194 | `avm1_tabindex_textfield_v8` | 13 | 1.1s |  |
| 195 | `avm1_textfield_attached_depth_order` | 1 | 20.3s |  |
| 196 | `avm1_textfield_ctor_shadow_swf6` | 2 | 2.0s |  |
| 197 | `avm1_textfield_ctor_shadow_swf7` | 2 | 1.1s |  |
| 198 | `avm1_textfield_x_bounds_offset` | 10 | 20.0s |  |
| 199 | `avm1_timeline_selfgoto_child_replace` | 27 | 20.7s |  |
| 200 | `avm1_timer_clock_model` | 12 | 20.1s |  |
| 201 | `avm1_timer_function_form_activation` | 3 | 19.9s |  |
| 202 | `avm1_timer_late_frame_check` | 29 | 20.8s |  |
| 203 | `avm1_timer_method_form` | 6 | 19.8s |  |
| 204 | `avm1_timer_native_method_play` | 3 | 20.4s |  |
| 205 | `avm1_timer_overflow` | 10 | 20.8s |  |
| 206 | `avm1_timer_root_goto_stopped_gs` | 3 | 1.7s |  |
| 207 | `avm1_timer_root_goto_stopped_nf` | 3 | 1.6s |  |
| 208 | `avm1_type2_mc_receiver_dispatch` | 7 | 20.4s |  |
| 209 | `avm1_watch_long_name` | 9 | 1.7s |  |
| 210 | `avm1_watch_overflow` | 2 | 2.3s |  |
| 211 | `avm1_wrap_giveup_mixed_runs` | 2 | 1.7s |  |
| 212 | `avm1_xml_first_action_proto` | 2 | 1.7s |  |
| 213 | `avm1_xmlnode_first_action_proto` | 2 | 1.6s |  |
| 214 | `avm1_xscale_double_readback` | 8 | 20.6s |  |
| 215 | `avm2_activation_vtable_bounded` | 5 | 32.1s |  |
| 216 | `avm2_agi_shell` | 6 | 40.5s |  |
| 217 | `avm2_applyfilter_bevel_sample` | 441 | 24.3s |  |
| 218 | `avm2_applyfilter_glow_kernels` | 23 | 10.1s |  |
| 219 | `avm2_applyfilter_gradient_opaque` | 26 | 11.2s |  |
| 220 | `avm2_array_growth_bounded` | 5 | 11.3s |  |
| 221 | `avm2_bitmapdata_draw_edittext_box` | 5 | 9.9s |  |
| 222 | `avm2_bitmapdata_draw_filtered` | 13 | 10.0s |  |
| 223 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 10.7s |  |
| 224 | `avm2_bitmapdata_draw_textfield` | 5 | 10.5s |  |
| 225 | `avm2_bitmapdata_palettemap_index` | 5 | 27.1s |  |
| 226 | `avm2_child_simplebutton` | 10 | 33.9s |  |
| 227 | `avm2_contextmenu_stub` | 4 | 9.9s |  |
| 228 | `avm2_definetext_matrix` | 0 | 29.1s |  |
| 229 | `avm2_drawapi_stroke_snap` | 1 | 22.5s |  |
| 230 | `avm2_e4x_parse_bounded` | 18 | 23.3s |  |
| 231 | `avm2_edittext_placed_cxform` | 0 | 22.8s |  |
| 232 | `avm2_edittext_selection_cxform` | 2 | 24.2s |  |
| 233 | `avm2_embed_bytearray` | 2 | 23.8s |  |
| 234 | `avm2_external_interface_unavailable` | 8 | 7.3s |  |
| 235 | `avm2_findprop_this_resolution` | 13 | 7.4s |  |
| 236 | `avm2_gc_dynprop_tombstone_purge` | 8 | 7.3s |  |
| 237 | `avm2_gc_string_concat_reclaim` | 10 | 7.1s |  |
| 238 | `avm2_gc_string_survives_collect` | 9 | 7.3s |  |
| 239 | `avm2_goto_catchup_scale` | 4 | 30.8s |  |
| 240 | `avm2_graphics_runtime` | 7 | 29.6s |  |
| 241 | `avm2_group_alpha_cab` | 0 | 26.5s |  |
| 242 | `avm2_group_alpha_filter_cm` | 0 | 7.8s |  |
| 243 | `avm2_group_alpha_layer_aadd` | 0 | 7.8s |  |
| 244 | `avm2_group_alpha_layer_inner` | 0 | 7.8s |  |
| 245 | `avm2_group_alpha_multiply` | 0 | 1.3s |  |
| 246 | `avm2_group_alpha_shadow_shape_a50` | 0 | 8.0s |  |
| 247 | `avm2_html_img_loadcount` | 39 | 28.2s |  |
| 248 | `avm2_json_roundtrip_bounded` | 13 | 9.0s |  |
| 249 | `avm2_layer_group_alpha` | 0 | 31.1s |  |
| 250 | `avm2_layer_group_alpha_transparency` | 0 | 38.5s |  |
| 251 | `avm2_layer_group_erase` | 0 | 34.3s |  |
| 252 | `avm2_layer_group_filtered_child` | 0 | 29.2s |  |
| 253 | `avm2_layer_group_overlap_alpha` | 0 | 29.1s |  |
| 254 | `avm2_loader_stub` | 5 | 28.9s |  |
| 255 | `avm2_localconnection_domain` | 4 | 8.2s |  |
| 256 | `avm2_mask_removal_script` | 6 | 29.2s |  |
| 257 | `avm2_morph` | 8 | 29.0s |  |
| 258 | `avm2_parent_child_render` | 11 | 10.7s |  |
| 259 | `avm2_parent_child_static_text` | 12 | 8.7s |  |
| 260 | `avm2_parent_child_symbol_stride` | 6 | 9.7s |  |
| 261 | `avm2_parent_child_symbolclass_domain` | 12 | 33.6s |  |
| 262 | `avm2_pixelbounds_offlist` | 13 | 27.6s |  |
| 263 | `avm2_reflect_trait_hooks` | 30 | 27.4s |  |
| 264 | `avm2_sharedobject_flushstatus` | 4 | 8.1s |  |
| 265 | `avm2_simplebutton_click` | 2 | 8.3s |  |
| 266 | `avm2_slot_default_template` | 34 | 8.4s |  |
| 267 | `avm2_sound_bytes_and_group_format` | 27 | 8.6s |  |
| 268 | `avm2_static_and_store_slots` | 14 | 8.4s |  |
| 269 | `avm2_static_text` | 6 | 28.1s |  |
| 270 | `avm2_strbuf_stale_prefix` | 21 | 8.7s |  |
| 271 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 31.9s |  |
| 272 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 36.4s |  |
| 273 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 27.3s |  |
| 274 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 1.9s |  |
| 275 | `avm2_stroke_curve_scale_s1s4` | 17 | 27.6s |  |
| 276 | `avm2_stroke_translucent_round` | 1 | 26.9s |  |
| 277 | `avm2_timeline_gradients` | 7 | 27.9s |  |
| 278 | `avm2_timeline_solid` | 6 | 9.1s |  |
| 279 | `avm2_timeline_stroke_gradient` | 9 | 9.4s |  |
| 280 | `avm2_timeline_text` | 4 | 27.2s |  |
| 281 | `avm2_tolerant_verify_quarantine` | 2 | 8.2s |  |
| 282 | `avm2_typed_value_ops` | 30 | 8.2s |  |
| 283 | `bitmap_pool_layer_cap` | 1 | 24.5s |  |
| 284 | `broadcast_cross_swf_version` | 4 | 20.4s |  |
| 285 | `broadcast_type1_args` | 14 | 20.3s |  |
| 286 | `coerce_cross_swf_version` | 7 | 1.7s |  |
| 287 | `coerce_recursion_guard` | 1 | 1.6s |  |
| 288 | `coerce_type1_args` | 9 | 1.6s |  |
| 289 | `convertfloat_type1_this` | 3 | 1.6s |  |
| 290 | `ctor_before_first_call_locals` | 5 | 1.7s |  |
| 291 | `ei_closure_scope_order` | 7 | 1.7s |  |
| 292 | `ei_cross_swf_version` | 2 | 1.6s |  |
| 293 | `ei_mc_this_receiver` | 5 | 20.2s |  |
| 294 | `ei_type1_args` | 7 | 20.5s |  |
| 295 | `enterframe_type1_args` | 8 | 20.4s |  |
| 296 | `fn_call_builtin_type1_args` | 10 | 1.6s |  |
| 297 | `fn_call_type1_args` | 7 | 1.6s |  |
| 298 | `fn_empty_method_type1_args` | 10 | 1.7s |  |
| 299 | `group_alpha_cab` | 0 | 23.6s |  |
| 300 | `group_alpha_filter_cm` | 0 | 1.9s |  |
| 301 | `group_alpha_layer_aadd` | 0 | 1.8s |  |
| 302 | `group_alpha_layer_inner` | 0 | 1.8s |  |
| 303 | `group_alpha_multiply` | 0 | 1.0s |  |
| 304 | `group_alpha_shadow_shape_a50` | 0 | 1.9s |  |
| 305 | `layer_group_alpha_transparency` | 0 | 22.5s |  |
| 306 | `layer_group_filtered_child` | 0 | 20.0s |  |
| 307 | `layer_group_in_add_alpha` | 0 | 24.0s |  |
| 308 | `layer_group_overlap_alpha` | 0 | 1.7s |  |
| 309 | `layer_group_overlap_erase` | 0 | 0.9s |  |
| 310 | `lc_method_type1_args` | 7 | 19.7s |  |
| 311 | `lc_onstatus_type1_args` | 3 | 1.6s |  |
| 312 | `lowq_fill_edges` | 0 | 19.8s |  |
| 313 | `lowq_glyph_probe_df2` | 0 | 20.8s |  |
| 314 | `lowq_glyph_probe_df3` | 0 | 1.9s |  |
| 315 | `lowq_gradient_orient_probe` | 0 | 20.0s |  |
| 316 | `lowq_sample_point_probe` | 0 | 19.8s |  |
| 317 | `lowq_stroke_probe` | 0 | 17.2s |  |
| 318 | `lowq_tsnap_tie_probe` | 0 | 17.2s |  |
| 319 | `lv_cross_swf_version` | 5 | 17.2s |  |
| 320 | `lv_ondata_type1_args` | 3 | 17.0s |  |
| 321 | `mask_nested_intersect` | 1 | 19.8s |  |
| 322 | `mask_sibling_union` | 1 | 1.8s |  |
| 323 | `mc_event_cross_swf_version` | 4 | 1.8s |  |
| 324 | `mc_event_type1_args` | 3 | 17.3s |  |
| 325 | `mc_method_v5_caller_gate` | 4 | 1.8s |  |
| 326 | `mc_resolve_type1_args` | 6 | 1.6s |  |
| 327 | `method_type1_args` | 10 | 20.1s |  |
| 328 | `nc_onstatus_closure` | 2 | 18.6s |  |
| 329 | `nc_onstatus_type1_args` | 3 | 1.9s |  |
| 330 | `onconstruct_cross_swf_version` | 4 | 17.9s |  |
| 331 | `onconstruct_type1_args` | 6 | 1.7s |  |
| 332 | `onload_type1_args` | 7 | 1.8s |  |
| 333 | `onunload_type1_args` | 6 | 1.8s |  |
| 334 | `onunload_type1_local_frame` | 2 | 1.9s |  |
| 335 | `resolve_type1_args` | 13 | 1.7s |  |
| 336 | `root_enterframe_cross_swf_version` | 3 | 17.6s |  |
| 337 | `sort_comparator_captured_scope` | 2 | 1.8s |  |
| 338 | `sort_comparator_type1_args` | 5 | 24.3s |  |
| 339 | `string_prim_method_type1_args` | 19 | 2.5s |  |
| 340 | `timer_cross_swf_version` | 3 | 24.2s |  |
| 341 | `timer_type1_args` | 14 | 24.4s |  |
| 342 | `watch_cross_swf_version` | 6 | 2.5s |  |
| 343 | `watch_mc_reentrant_setmember` | 3 | 2.2s |  |
| 344 | `watch_mc_type1_args` | 7 | 2.3s |  |
| 345 | `watch_setmember_type1_args` | 7 | 2.2s |  |
| 346 | `watch_timeline_named_params` | 4 | 2.5s |  |
| 347 | `watch_timeline_reentrant` | 3 | 2.2s |  |
| 348 | `xml_onload_type1_args` | 3 | 25.1s |  |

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
