# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 00:35 UTC

**Git SHA**: `0d4c9e000d`

**Run Duration**: 72m 26s

**Filtered**: 0 tests ignored out of 350 available

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 350 |
| Passing | **349** (99.7%) |
| Failing | 1 |
| Total expected lines | 3953 |
| Matching lines | 3952 (100.0%) |
| Mismatched lines | 1 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 1 | 100.0% |

## Passing Tests

**349 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `array_element_type1_args` | 7 | 25.0s |  |
| 2 | `array_method_type1_args` | 7 | 1.2s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 25.5s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 1.5s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 1.5s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 1.4s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 1.5s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 1.5s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 1.5s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 1.4s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 1.4s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 1.2s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 17.3s |  |
| 14 | `avm1_array_native_own_method` | 8 | 1.0s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 1.1s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 0.3s |  |
| 17 | `avm1_attach_clipevent_enterframe` | 11 | 17.8s |  |
| 18 | `avm1_attach_from_stopped_root_enterframe` | 13 | 1.3s |  |
| 19 | `avm1_attach_timeline_frame_order` | 82 | 17.9s |  |
| 20 | `avm1_attached_clip_button_click` | 13 | 17.4s |  |
| 21 | `avm1_attached_clip_color` | 2 | 17.4s |  |
| 22 | `avm1_attached_clip_goto_play` | 14 | 1.5s |  |
| 23 | `avm1_attached_clip_goto_play_nonroot` | 14 | 0.6s |  |
| 24 | `avm1_attached_clip_hidden_capture` | 6 | 17.5s |  |
| 25 | `avm1_attached_clip_holder_render` | 1 | 20.0s |  |
| 26 | `avm1_attached_clip_natural_timeline` | 34 | 20.2s |  |
| 27 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 1.1s |  |
| 28 | `avm1_attached_clip_samename_child` | 32 | 20.1s |  |
| 29 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 19.8s |  |
| 30 | `avm1_attached_clip_selfgoto_trace` | 14 | 20.3s |  |
| 31 | `avm1_attached_clip_tagorder` | 34 | 1.1s |  |
| 32 | `avm1_attached_clip_tagorder_nonroot` | 34 | 0.2s |  |
| 33 | `avm1_attached_clip_tagorder_po3` | 34 | 1.0s |  |
| 34 | `avm1_attached_clip_tagorder_ratio` | 34 | 1.0s |  |
| 35 | `avm1_attached_clip_timeline_child_parent` | 6 | 19.7s |  |
| 36 | `avm1_bare_depth_methods_v7_gate` | 6 | 0.9s |  |
| 37 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 20.6s |  |
| 38 | `avm1_bare_mc_method_scope` | 19 | 20.8s |  |
| 39 | `avm1_bitmap_nearest_tie_stage` | 1 | 20.4s |  |
| 40 | `avm1_bitmapdata_draw_child_color` | 5 | 20.6s |  |
| 41 | `avm1_bitmapdata_draw_edittext` | 3 | 1.2s |  |
| 42 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 20.6s |  |
| 43 | `avm1_browser_eager_init` | 10 | 20.6s |  |
| 44 | `avm1_browser_gated_color` | 3 | 1.2s |  |
| 45 | `avm1_browser_gated_depth` | 7 | 1.2s |  |
| 46 | `avm1_browser_gated_textfield` | 7 | 1.2s |  |
| 47 | `avm1_browser_parked_frame` | 7 | 20.7s |  |
| 48 | `avm1_button_pick_order` | 9 | 2.5s |  |
| 49 | `avm1_button_textfield_path_binding` | 4 | 15.9s |  |
| 50 | `avm1_child_timeline_advance` | 23 | 16.5s |  |
| 51 | `avm1_child_timeline_frame1_stop` | 7 | 1.1s |  |
| 52 | `avm1_child_timeline_holder_stop` | 26 | 1.1s |  |
| 53 | `avm1_child_timeline_loop` | 32 | 1.3s |  |
| 54 | `avm1_clipevent_root_goto_stopped` | 3 | 16.0s |  |
| 55 | `avm1_clone_depth_overflow` | 3 | 16.1s |  |
| 56 | `avm1_clone_depth_removed_reuse` | 4 | 0.9s |  |
| 57 | `avm1_closure_base_clip_root_frame` | 5 | 1.1s |  |
| 58 | `avm1_closure_method_scope` | 7 | 1.0s |  |
| 59 | `avm1_create_text_field_depth` | 9 | 1.0s |  |
| 60 | `avm1_cxform_override_overflow` | 2 | 15.6s |  |
| 61 | `avm1_definetext_matrix` | 0 | 1.5s |  |
| 62 | `avm1_device_edittext_xscale` | 7 | 25.8s |  |
| 63 | `avm1_display_filter_growth_edge_scale` | 0 | 25.9s |  |
| 64 | `avm1_display_prop_coercion` | 36 | 1.8s |  |
| 65 | `avm1_drawapi_stroke_snap` | 1 | 25.7s |  |
| 66 | `avm1_drawing_stroke_scale` | 0 | 27.9s |  |
| 67 | `avm1_dynclip_color_transform` | 2 | 1.8s |  |
| 68 | `avm1_edittext_border_subpixel` | 1 | 25.7s |  |
| 69 | `avm1_edittext_cut_copy_selection` | 9 | 26.0s |  |
| 70 | `avm1_edittext_html_delete_runs` | 4 | 25.9s |  |
| 71 | `avm1_edittext_html_typed_runs` | 3 | 1.7s |  |
| 72 | `avm1_edittext_maxchars_clips_insertion` | 4 | 1.5s |  |
| 73 | `avm1_edittext_path_variable_same_frame` | 11 | 20.0s |  |
| 74 | `avm1_edittext_path_variable_scope` | 10 | 20.2s |  |
| 75 | `avm1_edittext_placed_cxform` | 0 | 20.1s |  |
| 76 | `avm1_edittext_placed_cxform_script` | 3 | 1.0s |  |
| 77 | `avm1_edittext_restrict_onchanged` | 6 | 20.0s |  |
| 78 | `avm1_edittext_rotated_borders` | 0 | 20.0s |  |
| 79 | `avm1_edittext_rotated_color` | 0 | 20.1s |  |
| 80 | `avm1_edittext_rotated_glyphs` | 0 | 0.9s |  |
| 81 | `avm1_edittext_rotated_paragraph` | 0 | 20.1s |  |
| 82 | `avm1_edittext_scaled_glyphs` | 0 | 0.9s |  |
| 83 | `avm1_edittext_tab_render` | 1 | 20.1s |  |
| 84 | `avm1_edittext_tabstops_metric` | 9 | 20.4s |  |
| 85 | `avm1_edittext_wordwrap_render` | 5 | 25.1s |  |
| 86 | `avm1_empty_clip_drawing_depth_order` | 1 | 25.1s |  |
| 87 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 25.5s |  |
| 88 | `avm1_enterframe_root_goto_opcode` | 7 | 25.1s |  |
| 89 | `avm1_enterframe_root_nextframe` | 22 | 25.7s |  |
| 90 | `avm1_enterframe_sprite_nextframe` | 16 | 1.8s |  |
| 91 | `avm1_exec_order_attached_selfremove` | 18 | 25.6s |  |
| 92 | `avm1_exec_order_dynamic_eligible` | 35 | 1.9s |  |
| 93 | `avm1_exec_order_sibling_interleave` | 38 | 2.1s |  |
| 94 | `avm1_filter_list_overflow` | 2 | 25.4s |  |
| 95 | `avm1_func2_param_register_oob` | 4 | 1.4s |  |
| 96 | `avm1_gnash_flash_probes` | 63 | 2.0s |  |
| 97 | `avm1_gnash_flash_probes_v5` | 77 | 19.8s |  |
| 98 | `avm1_gnash_flash_probes_v6` | 63 | 0.3s |  |
| 99 | `avm1_goto_backward_enterframe_once` | 22 | 19.5s |  |
| 100 | `avm1_goto_current_frame_clip` | 23 | 19.9s |  |
| 101 | `avm1_goto_current_frame_root` | 22 | 19.5s |  |
| 102 | `avm1_goto_skipped_init_call` | 6 | 19.5s |  |
| 103 | `avm1_goto_skipped_init_script` | 5 | 1.0s |  |
| 104 | `avm1_goto_skipped_init_timer` | 6 | 1.0s |  |
| 105 | `avm1_goto_target_child_order_gotoscript` | 6 | 19.3s |  |
| 106 | `avm1_goto_target_child_order_interval` | 7 | 1.0s |  |
| 107 | `avm1_goto_target_child_order_normal` | 5 | 19.4s |  |
| 108 | `avm1_hairline_scaled_instances` | 1 | 1.1s |  |
| 109 | `avm1_hittest_drawing_edge_rule` | 140 | 25.4s |  |
| 110 | `avm1_hittest_shape_stale_matrix` | 28 | 25.3s |  |
| 111 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 25.1s |  |
| 112 | `avm1_holder_drawing_under_children` | 1 | 25.0s |  |
| 113 | `avm1_jpeg3_alpha_bitmap` | 0 | 24.9s |  |
| 114 | `avm1_key_isdown_protected` | 8 | 25.2s |  |
| 115 | `avm1_loaded_bare_goto` | 17 | 25.9s |  |
| 116 | `avm1_loaded_bare_goto_seq` | 4 | 2.2s |  |
| 117 | `avm1_loaded_goto_play_deferred` | 31 | 25.7s |  |
| 118 | `avm1_loaded_order_create_vs_load` | 33 | 2.2s |  |
| 119 | `avm1_loaded_shell_consumers_seq` | 12 | 25.6s |  |
| 120 | `avm1_loaded_shell_root_lookup` | 4 | 19.9s |  |
| 121 | `avm1_loaded_timeline_holder` | 7 | 1.1s |  |
| 122 | `avm1_loaded_unload_deferred` | 5 | 19.8s |  |
| 123 | `avm1_loadvars_ondata_overflow` | 23 | 19.6s |  |
| 124 | `avm1_long_text_layout` | 2 | 1.0s |  |
| 125 | `avm1_many_chars_registry` | 4 | 19.7s |  |
| 126 | `avm1_many_defs_registry` | 13 | 20.8s |  |
| 127 | `avm1_many_functions_registry` | 3 | 8.3s |  |
| 128 | `avm1_mc_button_unified_pick` | 21 | 19.6s |  |
| 129 | `avm1_mc_resolve` | 5 | 0.9s |  |
| 130 | `avm1_mc_super_native_probe` | 18 | 1.2s |  |
| 131 | `avm1_mcl_holder_totalframes` | 5 | 1.1s |  |
| 132 | `avm1_mcl_load_tick` | 15 | 1.1s |  |
| 133 | `avm1_morph_instances_ratio` | 2 | 20.0s |  |
| 134 | `avm1_native_identity_probe_swf5` | 43 | 20.3s |  |
| 135 | `avm1_native_identity_probe_swf6` | 43 | 0.3s |  |
| 136 | `avm1_native_identity_probe_swf7` | 43 | 0.3s |  |
| 137 | `avm1_native_identity_probe_swf8` | 43 | 0.3s |  |
| 138 | `avm1_native_instance_layout` | 12 | 0.9s |  |
| 139 | `avm1_nested_child_swapdepths_remove` | 8 | 20.0s |  |
| 140 | `avm1_nested_po3_filters` | 12 | 1.1s |  |
| 141 | `avm1_onunload_setvar_scope` | 5 | 20.0s |  |
| 142 | `avm1_parent_as3_child_payload` | 2 | 1.1s |  |
| 143 | `avm1_parent_child_bitmap` | 5 | 1.1s |  |
| 144 | `avm1_parent_child_bitmap_fill` | 3 | 19.6s |  |
| 145 | `avm1_parent_child_modify_place` | 5 | 1.1s |  |
| 146 | `avm1_parent_child_morph` | 8 | 1.1s |  |
| 147 | `avm1_parent_child_render` | 7 | 1.2s |  |
| 148 | `avm1_parent_child_sprite_meta` | 8 | 1.2s |  |
| 149 | `avm1_parent_child_text` | 8 | 1.2s |  |
| 150 | `avm1_pixelbounds_dynamic_child` | 1 | 19.3s |  |
| 151 | `avm1_place_occupied_depth_swf5` | 6 | 1.0s |  |
| 152 | `avm1_placed_drawing_color` | 1 | 19.6s |  |
| 153 | `avm1_po3_cm_alpha_bias_edge` | 0 | 19.4s |  |
| 154 | `avm1_po3_cm_folded_clear` | 1 | 1.0s |  |
| 155 | `avm1_po3_cm_live_under_cxform` | 0 | 0.9s |  |
| 156 | `avm1_po3_color_matrix_live` | 0 | 1.4s |  |
| 157 | `avm1_po3_color_matrix_live_clear` | 1 | 1.4s |  |
| 158 | `avm1_po3_color_matrix_live_nested` | 0 | 1.3s |  |
| 159 | `avm1_remove_same_name_other_parent` | 4 | 26.4s |  |
| 160 | `avm1_remove_unload_finalize_overflow` | 4 | 29.1s |  |
| 161 | `avm1_removed_clip_dprops_gc` | 14 | 1.6s |  |
| 162 | `avm1_replace_sprite_keeps_clip` | 36 | 27.1s |  |
| 163 | `avm1_resolve_dotted_getvariable` | 13 | 26.3s |  |
| 164 | `avm1_root_identity_and_playhead` | 3 | 26.2s |  |
| 165 | `avm1_root_onload_child_order` | 11 | 26.4s |  |
| 166 | `avm1_root_onload_proto` | 7 | 1.5s |  |
| 167 | `avm1_rotation_matrix_fixed` | 7 | 1.5s |  |
| 168 | `avm1_runtime_filters` | 3 | 20.4s |  |
| 169 | `avm1_runtime_filters_cm_bitmap` | 5 | 1.5s |  |
| 170 | `avm1_selfgoto_current_frame_opcode` | 8 | 20.5s |  |
| 171 | `avm1_set_new_text_format_color` | 4 | 20.1s |  |
| 172 | `avm1_set_new_text_format_instance` | 5 | 20.4s |  |
| 173 | `avm1_set_new_text_format_paragraph` | 12 | 1.4s |  |
| 174 | `avm1_set_new_text_format_render` | 5 | 20.2s |  |
| 175 | `avm1_set_new_text_format_size` | 5 | 1.2s |  |
| 176 | `avm1_sprite_goto_script_overflow` | 65 | 20.5s |  |
| 177 | `avm1_stroke_hinting_caps` | 1 | 1.4s |  |
| 178 | `avm1_stroke_join_cap_snap` | 0 | 22.4s |  |
| 179 | `avm1_stroke_noscale_signed` | 0 | 20.2s |  |
| 180 | `avm1_stroke_pixel_snap` | 1 | 26.6s |  |
| 181 | `avm1_stroke_pixel_snap_matrix` | 0 | 26.8s |  |
| 182 | `avm1_stroke_seam_caps` | 1 | 26.6s |  |
| 183 | `avm1_stroke_style_id_order` | 1 | 26.2s |  |
| 184 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 26.3s |  |
| 185 | `avm1_swf6_case_insensitive_builtins` | 42 | 25.7s |  |
| 186 | `avm1_swf7_case_sensitive_builtins` | 40 | 0.5s |  |
| 187 | `avm1_tabindex_child_null` | 3 | 1.5s |  |
| 188 | `avm1_tabindex_clip_button_v6` | 28 | 1.6s |  |
| 189 | `avm1_tabindex_clip_button_v8` | 28 | 1.4s |  |
| 190 | `avm1_tabindex_fn2_root_raw` | 4 | 1.5s |  |
| 191 | `avm1_tabindex_fresh_child_coerce` | 4 | 1.5s |  |
| 192 | `avm1_tabindex_mtasc_class_main` | 6 | 1.0s |  |
| 193 | `avm1_tabindex_read_first_coerce` | 5 | 0.8s |  |
| 194 | `avm1_tabindex_textfield_v6` | 13 | 0.9s |  |
| 195 | `avm1_tabindex_textfield_v8` | 13 | 0.3s |  |
| 196 | `avm1_textfield_attached_depth_order` | 1 | 20.0s |  |
| 197 | `avm1_textfield_ctor_shadow_swf6` | 2 | 0.9s |  |
| 198 | `avm1_textfield_ctor_shadow_swf7` | 2 | 0.3s |  |
| 199 | `avm1_textfield_x_bounds_offset` | 10 | 19.9s |  |
| 200 | `avm1_timeline_selfgoto_child_replace` | 27 | 19.9s |  |
| 201 | `avm1_timer_clock_model` | 12 | 20.3s |  |
| 202 | `avm1_timer_function_form_activation` | 3 | 19.9s |  |
| 203 | `avm1_timer_late_frame_check` | 29 | 19.9s |  |
| 204 | `avm1_timer_method_form` | 6 | 25.0s |  |
| 205 | `avm1_timer_native_method_play` | 3 | 1.5s |  |
| 206 | `avm1_timer_overflow` | 10 | 25.7s |  |
| 207 | `avm1_timer_root_goto_stopped_gs` | 3 | 1.6s |  |
| 208 | `avm1_timer_root_goto_stopped_nf` | 3 | 1.4s |  |
| 209 | `avm1_type2_mc_receiver_dispatch` | 7 | 25.0s |  |
| 210 | `avm1_watch_long_name` | 9 | 1.5s |  |
| 211 | `avm1_watch_overflow` | 2 | 2.2s |  |
| 212 | `avm1_wrap_giveup_mixed_runs` | 2 | 1.5s |  |
| 213 | `avm1_xml_first_action_proto` | 2 | 1.4s |  |
| 214 | `avm1_xmlnode_first_action_proto` | 2 | 1.3s |  |
| 215 | `avm1_xscale_double_readback` | 8 | 1.6s |  |
| 216 | `avm2_activation_vtable_bounded` | 5 | 34.2s |  |
| 217 | `avm2_agi_shell` | 6 | 6.2s |  |
| 218 | `avm2_applyfilter_bevel_sample` | 441 | 15.9s |  |
| 219 | `avm2_applyfilter_glow_kernels` | 23 | 6.2s |  |
| 220 | `avm2_applyfilter_gradient_opaque` | 26 | 6.9s |  |
| 221 | `avm2_array_growth_bounded` | 5 | 6.5s |  |
| 222 | `avm2_bitmapdata_draw_edittext_box` | 5 | 6.1s |  |
| 223 | `avm2_bitmapdata_draw_filtered` | 13 | 6.1s |  |
| 224 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 6.8s |  |
| 225 | `avm2_bitmapdata_draw_textfield` | 5 | 6.4s |  |
| 226 | `avm2_bitmapdata_palettemap_index` | 5 | 20.8s |  |
| 227 | `avm2_child_simplebutton` | 10 | 25.5s |  |
| 228 | `avm2_contextmenu_stub` | 4 | 36.0s |  |
| 229 | `avm2_definetext_matrix` | 0 | 26.8s |  |
| 230 | `avm2_drawapi_stroke_snap` | 1 | 27.4s |  |
| 231 | `avm2_e4x_parse_bounded` | 18 | 8.1s |  |
| 232 | `avm2_edittext_placed_cxform` | 0 | 27.1s |  |
| 233 | `avm2_edittext_selection_cxform` | 2 | 28.6s |  |
| 234 | `avm2_embed_bytearray` | 2 | 27.8s |  |
| 235 | `avm2_external_interface_unavailable` | 8 | 7.2s |  |
| 236 | `avm2_findprop_this_resolution` | 13 | 7.1s |  |
| 237 | `avm2_gc_dynprop_tombstone_purge` | 8 | 7.3s |  |
| 238 | `avm2_gc_string_concat_reclaim` | 10 | 7.2s |  |
| 239 | `avm2_gc_string_survives_collect` | 9 | 7.1s |  |
| 240 | `avm2_goto_catchup_scale` | 4 | 33.1s |  |
| 241 | `avm2_graphics_runtime` | 7 | 24.4s |  |
| 242 | `avm2_group_alpha_cab` | 0 | 24.3s |  |
| 243 | `avm2_group_alpha_filter_cm` | 0 | 5.9s |  |
| 244 | `avm2_group_alpha_layer_aadd` | 0 | 5.9s |  |
| 245 | `avm2_group_alpha_layer_inner` | 0 | 5.9s |  |
| 246 | `avm2_group_alpha_multiply` | 0 | 0.3s |  |
| 247 | `avm2_group_alpha_shadow_shape_a50` | 0 | 5.9s |  |
| 248 | `avm2_html_img_loadcount` | 39 | 24.6s |  |
| 249 | `avm2_json_roundtrip_bounded` | 13 | 6.7s |  |
| 250 | `avm2_layer_group_alpha` | 0 | 6.2s |  |
| 251 | `avm2_layer_group_alpha_transparency` | 0 | 43.4s |  |
| 252 | `avm2_layer_group_erase` | 0 | 32.2s |  |
| 253 | `avm2_layer_group_filtered_child` | 0 | 31.7s |  |
| 254 | `avm2_layer_group_overlap_alpha` | 0 | 7.9s |  |
| 255 | `avm2_loader_stub` | 5 | 8.0s |  |
| 256 | `avm2_localconnection_domain` | 4 | 8.3s |  |
| 257 | `avm2_mask_removal_script` | 6 | 32.3s |  |
| 258 | `avm2_morph` | 8 | 32.0s |  |
| 259 | `avm2_parent_child_render` | 11 | 10.6s |  |
| 260 | `avm2_parent_child_static_text` | 12 | 8.4s |  |
| 261 | `avm2_parent_child_symbol_stride` | 6 | 9.5s |  |
| 262 | `avm2_parent_child_symbolclass_domain` | 12 | 33.8s |  |
| 263 | `avm2_pixelbounds_offlist` | 13 | 25.1s |  |
| 264 | `avm2_reflect_trait_hooks` | 30 | 25.0s |  |
| 265 | `avm2_sharedobject_flushstatus` | 4 | 5.9s |  |
| 266 | `avm2_simplebutton_click` | 2 | 6.1s |  |
| 267 | `avm2_slot_default_template` | 34 | 6.2s |  |
| 268 | `avm2_sound_bytes_and_group_format` | 27 | 6.3s |  |
| 269 | `avm2_static_and_store_slots` | 14 | 6.1s |  |
| 270 | `avm2_static_text` | 6 | 24.6s |  |
| 271 | `avm2_strbuf_stale_prefix` | 21 | 6.1s |  |
| 272 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 25.0s |  |
| 273 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 38.2s |  |
| 274 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 28.3s |  |
| 275 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 0.8s |  |
| 276 | `avm2_stroke_curve_scale_s1s4` | 17 | 28.7s |  |
| 277 | `avm2_stroke_translucent_round` | 1 | 27.5s |  |
| 278 | `avm2_timeline_gradients` | 7 | 29.3s |  |
| 279 | `avm2_timeline_solid` | 6 | 8.3s |  |
| 280 | `avm2_timeline_stroke_gradient` | 9 | 8.2s |  |
| 281 | `avm2_timeline_text` | 4 | 28.6s |  |
| 282 | `avm2_tolerant_verify_quarantine` | 2 | 6.9s |  |
| 283 | `avm2_typed_value_ops` | 30 | 7.0s |  |
| 284 | `bitmap_pool_layer_cap` | 1 | 18.8s |  |
| 285 | `broadcast_cross_swf_version` | 4 | 18.6s |  |
| 286 | `broadcast_type1_args` | 14 | 18.9s |  |
| 287 | `coerce_cross_swf_version` | 7 | 1.0s |  |
| 288 | `coerce_recursion_guard` | 1 | 0.9s |  |
| 289 | `coerce_type1_args` | 9 | 0.9s |  |
| 290 | `convertfloat_type1_this` | 3 | 0.9s |  |
| 291 | `ctor_before_first_call_locals` | 5 | 0.9s |  |
| 292 | `ei_closure_scope_order` | 7 | 1.0s |  |
| 293 | `ei_cross_swf_version` | 2 | 0.9s |  |
| 294 | `ei_mc_this_receiver` | 5 | 18.2s |  |
| 295 | `ei_type1_args` | 7 | 24.2s |  |
| 296 | `enterframe_type1_args` | 8 | 24.6s |  |
| 297 | `fn_call_builtin_type1_args` | 10 | 1.4s |  |
| 298 | `fn_call_type1_args` | 7 | 1.4s |  |
| 299 | `fn_empty_method_type1_args` | 10 | 1.4s |  |
| 300 | `group_alpha_cab` | 0 | 24.0s |  |
| 301 | `group_alpha_filter_cm` | 0 | 1.4s |  |
| 302 | `group_alpha_layer_aadd` | 0 | 1.4s |  |
| 303 | `group_alpha_layer_inner` | 0 | 1.4s |  |
| 304 | `group_alpha_multiply` | 0 | 0.3s |  |
| 305 | `group_alpha_shadow_shape_a50` | 0 | 1.4s |  |
| 306 | `layer_group_alpha_transparency` | 0 | 21.0s |  |
| 307 | `layer_group_filtered_child` | 0 | 20.8s |  |
| 308 | `layer_group_in_add_alpha` | 0 | 1.2s |  |
| 309 | `layer_group_overlap_alpha` | 0 | 1.2s |  |
| 310 | `layer_group_overlap_erase` | 0 | 0.3s |  |
| 311 | `lc_method_type1_args` | 7 | 20.9s |  |
| 312 | `lc_onstatus_type1_args` | 3 | 1.2s |  |
| 313 | `lowq_fill_edges` | 0 | 20.5s |  |
| 314 | `lowq_glyph_probe_df2` | 0 | 21.0s |  |
| 315 | `lowq_glyph_probe_df3` | 0 | 1.3s |  |
| 316 | `lowq_gradient_orient_probe` | 0 | 20.9s |  |
| 317 | `lowq_sample_point_probe` | 0 | 26.1s |  |
| 318 | `lowq_stroke_probe` | 0 | 26.3s |  |
| 319 | `lowq_tsnap_tie_probe` | 0 | 26.4s |  |
| 320 | `lv_cross_swf_version` | 5 | 26.1s |  |
| 321 | `lv_ondata_type1_args` | 3 | 26.2s |  |
| 322 | `mask_nested_intersect` | 1 | 26.1s |  |
| 323 | `mask_sibling_union` | 1 | 1.3s |  |
| 324 | `mc_event_cross_swf_version` | 4 | 1.4s |  |
| 325 | `mc_event_type1_args` | 3 | 26.1s |  |
| 326 | `mc_method_v5_caller_gate` | 4 | 1.4s |  |
| 327 | `mc_resolve_type1_args` | 6 | 1.2s |  |
| 328 | `method_type1_args` | 10 | 21.3s |  |
| 329 | `nc_onstatus_closure` | 2 | 21.4s |  |
| 330 | `nc_onstatus_type1_args` | 3 | 1.0s |  |
| 331 | `onconstruct_cross_swf_version` | 4 | 21.5s |  |
| 332 | `onconstruct_type1_args` | 6 | 1.0s |  |
| 333 | `onload_type1_args` | 7 | 1.1s |  |
| 334 | `onunload_type1_args` | 6 | 1.0s |  |
| 335 | `onunload_type1_local_frame` | 2 | 1.0s |  |
| 336 | `resolve_type1_args` | 13 | 1.1s |  |
| 337 | `root_enterframe_cross_swf_version` | 3 | 21.7s |  |
| 338 | `sort_comparator_captured_scope` | 2 | 1.2s |  |
| 339 | `sort_comparator_type1_args` | 5 | 26.1s |  |
| 340 | `string_prim_method_type1_args` | 19 | 1.3s |  |
| 341 | `timer_cross_swf_version` | 3 | 26.5s |  |
| 342 | `timer_type1_args` | 14 | 26.2s |  |
| 343 | `watch_cross_swf_version` | 6 | 1.5s |  |
| 344 | `watch_mc_reentrant_setmember` | 3 | 1.3s |  |
| 345 | `watch_mc_type1_args` | 7 | 1.3s |  |
| 346 | `watch_setmember_type1_args` | 7 | 1.3s |  |
| 347 | `watch_timeline_named_params` | 4 | 1.3s |  |
| 348 | `watch_timeline_reentrant` | 3 | 1.3s |  |
| 349 | `xml_onload_type1_args` | 3 | 26.1s |  |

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
