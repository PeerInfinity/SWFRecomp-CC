# Ruffle Test Results (Filtered)

**Date**: 2026-12-24 01:57 UTC

**Git SHA**: `a6c2271e39`

**Run Duration**: 69m 11s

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
| 1 | `array_element_type1_args` | 7 | 20.2s |  |
| 2 | `array_method_type1_args` | 7 | 1.6s |  |
| 3 | `avm1_applyfilter_bevel` | 18 | 20.9s |  |
| 4 | `avm1_applyfilter_blur` | 18 | 1.4s |  |
| 5 | `avm1_applyfilter_convolution` | 18 | 1.7s |  |
| 6 | `avm1_applyfilter_convolution_not_cm` | 10 | 1.4s |  |
| 7 | `avm1_applyfilter_dropshadow` | 18 | 1.4s |  |
| 8 | `avm1_applyfilter_glow` | 18 | 1.6s |  |
| 9 | `avm1_applyfilter_kernels` | 17 | 1.4s |  |
| 10 | `avm1_array_forin_proto_swf5` | 14 | 1.3s |  |
| 11 | `avm1_array_forin_proto_swf6` | 14 | 1.3s |  |
| 12 | `avm1_array_forin_proto_swf8` | 14 | 1.1s |  |
| 13 | `avm1_array_generic_receivers` | 16 | 25.5s |  |
| 14 | `avm1_array_native_own_method` | 8 | 1.2s |  |
| 15 | `avm1_asnative_mc_probe_swf5` | 8 | 1.3s |  |
| 16 | `avm1_asnative_mc_probe_swf6` | 8 | 0.5s |  |
| 17 | `avm1_attach_clipevent_enterframe` | 11 | 26.0s |  |
| 18 | `avm1_attach_from_stopped_root_enterframe` | 13 | 1.5s |  |
| 19 | `avm1_attach_timeline_frame_order` | 82 | 26.3s |  |
| 20 | `avm1_attached_clip_button_click` | 13 | 25.9s |  |
| 21 | `avm1_attached_clip_color` | 2 | 25.7s |  |
| 22 | `avm1_attached_clip_goto_play` | 14 | 1.8s |  |
| 23 | `avm1_attached_clip_goto_play_nonroot` | 14 | 0.9s |  |
| 24 | `avm1_attached_clip_hidden_capture` | 6 | 25.9s |  |
| 25 | `avm1_attached_clip_holder_render` | 1 | 20.2s |  |
| 26 | `avm1_attached_clip_natural_timeline` | 34 | 20.4s |  |
| 27 | `avm1_attached_clip_natural_timeline_nonroot` | 34 | 1.1s |  |
| 28 | `avm1_attached_clip_samename_child` | 32 | 20.6s |  |
| 29 | `avm1_attached_clip_selfgoto_child_parent` | 6 | 20.3s |  |
| 30 | `avm1_attached_clip_selfgoto_trace` | 14 | 20.1s |  |
| 31 | `avm1_attached_clip_tagorder` | 34 | 1.1s |  |
| 32 | `avm1_attached_clip_tagorder_nonroot` | 34 | 0.2s |  |
| 33 | `avm1_attached_clip_tagorder_po3` | 34 | 1.0s |  |
| 34 | `avm1_attached_clip_tagorder_ratio` | 34 | 1.1s |  |
| 35 | `avm1_attached_clip_timeline_child_parent` | 6 | 19.9s |  |
| 36 | `avm1_bare_depth_methods_v7_gate` | 6 | 1.0s |  |
| 37 | `avm1_bare_depth_methods_v7_gate_swf7` | 6 | 25.4s |  |
| 38 | `avm1_bare_mc_method_scope` | 19 | 25.6s |  |
| 39 | `avm1_bitmap_nearest_tie_stage` | 1 | 25.5s |  |
| 40 | `avm1_bitmapdata_draw_child_color` | 5 | 25.5s |  |
| 41 | `avm1_bitmapdata_draw_edittext` | 3 | 1.5s |  |
| 42 | `avm1_bitmapdata_draw_text_glyph_cx` | 4 | 25.4s |  |
| 43 | `avm1_browser_eager_init` | 10 | 26.1s |  |
| 44 | `avm1_browser_gated_color` | 3 | 1.5s |  |
| 45 | `avm1_browser_gated_depth` | 7 | 1.4s |  |
| 46 | `avm1_browser_gated_textfield` | 7 | 1.5s |  |
| 47 | `avm1_browser_parked_frame` | 7 | 25.7s |  |
| 48 | `avm1_button_pick_order` | 9 | 2.7s |  |
| 49 | `avm1_button_textfield_path_binding` | 4 | 20.5s |  |
| 50 | `avm1_child_timeline_advance` | 23 | 20.8s |  |
| 51 | `avm1_child_timeline_frame1_stop` | 7 | 1.4s |  |
| 52 | `avm1_child_timeline_holder_stop` | 26 | 1.4s |  |
| 53 | `avm1_child_timeline_loop` | 32 | 1.6s |  |
| 54 | `avm1_clipevent_root_goto_stopped` | 3 | 21.0s |  |
| 55 | `avm1_clone_depth_overflow` | 3 | 21.2s |  |
| 56 | `avm1_clone_depth_removed_reuse` | 4 | 1.2s |  |
| 57 | `avm1_closure_base_clip_root_frame` | 5 | 1.3s |  |
| 58 | `avm1_closure_method_scope` | 7 | 1.3s |  |
| 59 | `avm1_create_text_field_depth` | 9 | 1.2s |  |
| 60 | `avm1_cxform_override_overflow` | 2 | 20.9s |  |
| 61 | `avm1_definetext_matrix` | 0 | 0.9s |  |
| 62 | `avm1_device_edittext_xscale` | 7 | 19.8s |  |
| 63 | `avm1_display_filter_growth_edge_scale` | 0 | 19.7s |  |
| 64 | `avm1_display_prop_coercion` | 36 | 1.2s |  |
| 65 | `avm1_drawapi_stroke_snap` | 1 | 20.3s |  |
| 66 | `avm1_drawing_stroke_scale` | 0 | 21.6s |  |
| 67 | `avm1_dynclip_color_transform` | 2 | 1.2s |  |
| 68 | `avm1_edittext_border_subpixel` | 1 | 19.9s |  |
| 69 | `avm1_edittext_cut_copy_selection` | 9 | 20.0s |  |
| 70 | `avm1_edittext_html_delete_runs` | 4 | 20.1s |  |
| 71 | `avm1_edittext_html_typed_runs` | 3 | 1.1s |  |
| 72 | `avm1_edittext_maxchars_clips_insertion` | 4 | 1.0s |  |
| 73 | `avm1_edittext_path_variable_same_frame` | 11 | 19.6s |  |
| 74 | `avm1_edittext_path_variable_scope` | 10 | 19.6s |  |
| 75 | `avm1_edittext_placed_cxform` | 0 | 19.5s |  |
| 76 | `avm1_edittext_placed_cxform_script` | 3 | 1.0s |  |
| 77 | `avm1_edittext_restrict_onchanged` | 6 | 19.4s |  |
| 78 | `avm1_edittext_rotated_borders` | 0 | 19.5s |  |
| 79 | `avm1_edittext_rotated_color` | 0 | 19.6s |  |
| 80 | `avm1_edittext_rotated_glyphs` | 0 | 0.9s |  |
| 81 | `avm1_edittext_rotated_paragraph` | 0 | 19.5s |  |
| 82 | `avm1_edittext_scaled_glyphs` | 0 | 0.9s |  |
| 83 | `avm1_edittext_tab_render` | 1 | 19.6s |  |
| 84 | `avm1_edittext_tabstops_metric` | 9 | 19.6s |  |
| 85 | `avm1_edittext_wordwrap_render` | 5 | 20.4s |  |
| 86 | `avm1_empty_clip_drawing_depth_order` | 1 | 20.7s |  |
| 87 | `avm1_enterframe_removed_same_tick_noprobe` | 25 | 20.7s |  |
| 88 | `avm1_enterframe_root_goto_opcode` | 7 | 21.2s |  |
| 89 | `avm1_enterframe_root_nextframe` | 22 | 21.2s |  |
| 90 | `avm1_enterframe_sprite_nextframe` | 16 | 1.5s |  |
| 91 | `avm1_exec_order_attached_selfremove` | 18 | 21.1s |  |
| 92 | `avm1_exec_order_dynamic_eligible` | 35 | 1.8s |  |
| 93 | `avm1_exec_order_sibling_interleave` | 38 | 2.0s |  |
| 94 | `avm1_filter_list_overflow` | 2 | 20.9s |  |
| 95 | `avm1_func2_param_register_oob` | 4 | 1.2s |  |
| 96 | `avm1_gnash_flash_probes` | 63 | 1.7s |  |
| 97 | `avm1_gnash_flash_probes_v5` | 77 | 17.8s |  |
| 98 | `avm1_gnash_flash_probes_v6` | 63 | 0.3s |  |
| 99 | `avm1_goto_backward_enterframe_once` | 22 | 17.8s |  |
| 100 | `avm1_goto_current_frame_clip` | 23 | 18.0s |  |
| 101 | `avm1_goto_current_frame_root` | 22 | 17.2s |  |
| 102 | `avm1_goto_skipped_init_call` | 6 | 18.0s |  |
| 103 | `avm1_goto_skipped_init_script` | 5 | 1.2s |  |
| 104 | `avm1_goto_skipped_init_timer` | 6 | 1.2s |  |
| 105 | `avm1_goto_target_child_order_gotoscript` | 6 | 17.2s |  |
| 106 | `avm1_goto_target_child_order_interval` | 7 | 1.1s |  |
| 107 | `avm1_goto_target_child_order_normal` | 5 | 17.6s |  |
| 108 | `avm1_hairline_scaled_instances` | 1 | 1.2s |  |
| 109 | `avm1_hittest_drawing_edge_rule` | 140 | 22.5s |  |
| 110 | `avm1_hittest_shape_stale_matrix` | 28 | 22.5s |  |
| 111 | `avm1_hittest_shapeflag_stale_matrix` | 7 | 22.7s |  |
| 112 | `avm1_holder_drawing_under_children` | 1 | 22.6s |  |
| 113 | `avm1_jpeg3_alpha_bitmap` | 0 | 22.9s |  |
| 114 | `avm1_key_isdown_protected` | 8 | 22.1s |  |
| 115 | `avm1_loaded_bare_goto` | 17 | 22.3s |  |
| 116 | `avm1_loaded_bare_goto_seq` | 4 | 1.7s |  |
| 117 | `avm1_loaded_goto_play_deferred` | 31 | 22.2s |  |
| 118 | `avm1_loaded_order_create_vs_load` | 33 | 1.8s |  |
| 119 | `avm1_loaded_shell_consumers_seq` | 12 | 22.5s |  |
| 120 | `avm1_loaded_shell_root_lookup` | 4 | 18.9s |  |
| 121 | `avm1_loaded_timeline_holder` | 7 | 1.5s |  |
| 122 | `avm1_loaded_unload_deferred` | 5 | 18.6s |  |
| 123 | `avm1_loadvars_ondata_overflow` | 23 | 1.4s |  |
| 124 | `avm1_long_text_layout` | 2 | 1.2s |  |
| 125 | `avm1_many_chars_registry` | 4 | 19.2s |  |
| 126 | `avm1_many_defs_registry` | 13 | 21.4s |  |
| 127 | `avm1_many_functions_registry` | 3 | 8.2s |  |
| 128 | `avm1_mc_button_unified_pick` | 21 | 20.1s |  |
| 129 | `avm1_mc_resolve` | 5 | 1.1s |  |
| 130 | `avm1_mc_super_native_probe` | 18 | 1.4s |  |
| 131 | `avm1_mcl_holder_totalframes` | 5 | 1.4s |  |
| 132 | `avm1_mcl_load_tick` | 15 | 1.4s |  |
| 133 | `avm1_morph_instances_ratio` | 2 | 20.2s |  |
| 134 | `avm1_native_identity_probe_swf5` | 43 | 20.2s |  |
| 135 | `avm1_native_identity_probe_swf6` | 43 | 0.4s |  |
| 136 | `avm1_native_identity_probe_swf7` | 43 | 0.4s |  |
| 137 | `avm1_native_identity_probe_swf8` | 43 | 0.4s |  |
| 138 | `avm1_native_instance_layout` | 12 | 1.2s |  |
| 139 | `avm1_native_residue_probe_swf5` | 24 | 1.3s |  |
| 140 | `avm1_native_residue_probe_swf6` | 24 | 0.5s |  |
| 141 | `avm1_native_residue_probe_swf8` | 24 | 0.4s |  |
| 142 | `avm1_nested_child_swapdepths_remove` | 8 | 20.1s |  |
| 143 | `avm1_nested_po3_filters` | 12 | 1.4s |  |
| 144 | `avm1_onunload_setvar_scope` | 5 | 20.5s |  |
| 145 | `avm1_parent_as3_child_payload` | 2 | 21.1s |  |
| 146 | `avm1_parent_child_bitmap` | 5 | 1.5s |  |
| 147 | `avm1_parent_child_bitmap_fill` | 3 | 20.9s |  |
| 148 | `avm1_parent_child_modify_place` | 5 | 2.5s |  |
| 149 | `avm1_parent_child_morph` | 8 | 1.5s |  |
| 150 | `avm1_parent_child_render` | 7 | 1.7s |  |
| 151 | `avm1_parent_child_sprite_meta` | 8 | 1.6s |  |
| 152 | `avm1_parent_child_text` | 8 | 1.6s |  |
| 153 | `avm1_pixelbounds_dynamic_child` | 1 | 20.7s |  |
| 154 | `avm1_place_occupied_depth_swf5` | 6 | 1.3s |  |
| 155 | `avm1_placed_drawing_color` | 1 | 21.4s |  |
| 156 | `avm1_po3_cm_alpha_bias_edge` | 0 | 0.9s |  |
| 157 | `avm1_po3_cm_folded_clear` | 1 | 1.0s |  |
| 158 | `avm1_po3_cm_live_under_cxform` | 0 | 0.9s |  |
| 159 | `avm1_po3_color_matrix_live` | 0 | 0.9s |  |
| 160 | `avm1_po3_color_matrix_live_clear` | 1 | 0.9s |  |
| 161 | `avm1_po3_color_matrix_live_nested` | 0 | 0.9s |  |
| 162 | `avm1_remove_same_name_other_parent` | 4 | 19.4s |  |
| 163 | `avm1_remove_unload_finalize_overflow` | 4 | 21.4s |  |
| 164 | `avm1_removed_clip_dprops_gc` | 14 | 1.1s |  |
| 165 | `avm1_replace_sprite_keeps_clip` | 36 | 19.7s |  |
| 166 | `avm1_resolve_dotted_getvariable` | 13 | 19.2s |  |
| 167 | `avm1_root_identity_and_playhead` | 3 | 19.2s |  |
| 168 | `avm1_root_onload_child_order` | 11 | 20.0s |  |
| 169 | `avm1_root_onload_proto` | 7 | 1.1s |  |
| 170 | `avm1_rotation_matrix_fixed` | 7 | 1.1s |  |
| 171 | `avm1_runtime_filters` | 3 | 19.9s |  |
| 172 | `avm1_runtime_filters_cm_bitmap` | 5 | 1.1s |  |
| 173 | `avm1_selfgoto_current_frame_opcode` | 8 | 19.8s |  |
| 174 | `avm1_set_new_text_format_color` | 4 | 19.7s |  |
| 175 | `avm1_set_new_text_format_instance` | 5 | 19.8s |  |
| 176 | `avm1_set_new_text_format_paragraph` | 12 | 1.1s |  |
| 177 | `avm1_set_new_text_format_render` | 5 | 19.7s |  |
| 178 | `avm1_set_new_text_format_size` | 5 | 0.9s |  |
| 179 | `avm1_sprite_goto_script_overflow` | 65 | 19.8s |  |
| 180 | `avm1_stroke_hinting_caps` | 1 | 20.2s |  |
| 181 | `avm1_stroke_join_cap_snap` | 0 | 22.0s |  |
| 182 | `avm1_stroke_noscale_signed` | 0 | 20.2s |  |
| 183 | `avm1_stroke_pixel_snap` | 1 | 20.2s |  |
| 184 | `avm1_stroke_pixel_snap_matrix` | 0 | 20.3s |  |
| 185 | `avm1_stroke_seam_caps` | 1 | 20.4s |  |
| 186 | `avm1_stroke_style_id_order` | 1 | 20.1s |  |
| 187 | `avm1_swapdepths_remove_clipevent_unload` | 13 | 19.9s |  |
| 188 | `avm1_swf6_case_insensitive_builtins` | 42 | 20.1s |  |
| 189 | `avm1_swf7_case_sensitive_builtins` | 40 | 0.3s |  |
| 190 | `avm1_tabindex_child_null` | 3 | 1.0s |  |
| 191 | `avm1_tabindex_clip_button_v6` | 28 | 1.0s |  |
| 192 | `avm1_tabindex_clip_button_v8` | 28 | 1.0s |  |
| 193 | `avm1_tabindex_fn2_root_raw` | 4 | 0.9s |  |
| 194 | `avm1_tabindex_fresh_child_coerce` | 4 | 0.9s |  |
| 195 | `avm1_tabindex_mtasc_class_main` | 6 | 1.0s |  |
| 196 | `avm1_tabindex_read_first_coerce` | 5 | 0.9s |  |
| 197 | `avm1_tabindex_textfield_v6` | 13 | 1.0s |  |
| 198 | `avm1_tabindex_textfield_v8` | 13 | 0.3s |  |
| 199 | `avm1_textfield_attached_depth_order` | 1 | 19.9s |  |
| 200 | `avm1_textfield_ctor_shadow_swf6` | 2 | 1.0s |  |
| 201 | `avm1_textfield_ctor_shadow_swf7` | 2 | 0.3s |  |
| 202 | `avm1_textfield_x_bounds_offset` | 10 | 19.8s |  |
| 203 | `avm1_timeline_selfgoto_child_replace` | 27 | 20.0s |  |
| 204 | `avm1_timer_clock_model` | 12 | 19.9s |  |
| 205 | `avm1_timer_function_form_activation` | 3 | 19.5s |  |
| 206 | `avm1_timer_late_frame_check` | 29 | 20.0s |  |
| 207 | `avm1_timer_method_form` | 6 | 19.9s |  |
| 208 | `avm1_timer_native_method_play` | 3 | 1.0s |  |
| 209 | `avm1_timer_overflow` | 10 | 1.6s |  |
| 210 | `avm1_timer_root_goto_stopped_gs` | 3 | 1.0s |  |
| 211 | `avm1_timer_root_goto_stopped_nf` | 3 | 0.9s |  |
| 212 | `avm1_type2_mc_receiver_dispatch` | 7 | 20.2s |  |
| 213 | `avm1_watch_long_name` | 9 | 1.0s |  |
| 214 | `avm1_watch_overflow` | 2 | 1.6s |  |
| 215 | `avm1_wrap_giveup_mixed_runs` | 2 | 1.0s |  |
| 216 | `avm1_xml_first_action_proto` | 2 | 1.2s |  |
| 217 | `avm1_xmlnode_first_action_proto` | 2 | 1.2s |  |
| 218 | `avm1_xscale_double_readback` | 8 | 20.8s |  |
| 219 | `avm2_activation_vtable_bounded` | 5 | 45.4s |  |
| 220 | `avm2_agi_shell` | 6 | 7.2s |  |
| 221 | `avm2_applyfilter_bevel_sample` | 441 | 18.8s |  |
| 222 | `avm2_applyfilter_glow_kernels` | 23 | 7.2s |  |
| 223 | `avm2_applyfilter_gradient_opaque` | 26 | 8.0s |  |
| 224 | `avm2_array_growth_bounded` | 5 | 7.5s |  |
| 225 | `avm2_bitmapdata_draw_edittext_box` | 5 | 6.8s |  |
| 226 | `avm2_bitmapdata_draw_filtered` | 13 | 7.0s |  |
| 227 | `avm2_bitmapdata_draw_text_glyph_cx` | 16 | 7.7s |  |
| 228 | `avm2_bitmapdata_draw_textfield` | 5 | 36.9s |  |
| 229 | `avm2_bitmapdata_palettemap_index` | 5 | 21.4s |  |
| 230 | `avm2_child_simplebutton` | 10 | 21.8s |  |
| 231 | `avm2_contextmenu_stub` | 4 | 5.7s |  |
| 232 | `avm2_definetext_matrix` | 0 | 5.8s |  |
| 233 | `avm2_drawapi_stroke_snap` | 1 | 21.6s |  |
| 234 | `avm2_e4x_parse_bounded` | 18 | 6.4s |  |
| 235 | `avm2_edittext_placed_cxform` | 0 | 21.5s |  |
| 236 | `avm2_edittext_selection_cxform` | 2 | 22.1s |  |
| 237 | `avm2_embed_bytearray` | 2 | 21.2s |  |
| 238 | `avm2_external_interface_unavailable` | 8 | 5.7s |  |
| 239 | `avm2_findprop_this_resolution` | 13 | 5.8s |  |
| 240 | `avm2_gc_dynprop_tombstone_purge` | 8 | 6.4s |  |
| 241 | `avm2_gc_string_concat_reclaim` | 10 | 6.2s |  |
| 242 | `avm2_gc_string_survives_collect` | 9 | 6.1s |  |
| 243 | `avm2_goto_catchup_scale` | 4 | 6.1s |  |
| 244 | `avm2_graphics_runtime` | 7 | 24.7s |  |
| 245 | `avm2_group_alpha_cab` | 0 | 24.7s |  |
| 246 | `avm2_group_alpha_filter_cm` | 0 | 6.1s |  |
| 247 | `avm2_group_alpha_layer_aadd` | 0 | 6.1s |  |
| 248 | `avm2_group_alpha_layer_inner` | 0 | 6.0s |  |
| 249 | `avm2_group_alpha_multiply` | 0 | 0.3s |  |
| 250 | `avm2_group_alpha_shadow_shape_a50` | 0 | 6.1s |  |
| 251 | `avm2_html_img_loadcount` | 39 | 6.2s |  |
| 252 | `avm2_json_roundtrip_bounded` | 13 | 56.4s |  |
| 253 | `avm2_layer_group_alpha` | 0 | 9.1s |  |
| 254 | `avm2_layer_group_alpha_transparency` | 0 | 32.8s |  |
| 255 | `avm2_layer_group_erase` | 0 | 1.0s |  |
| 256 | `avm2_layer_group_filtered_child` | 0 | 32.7s |  |
| 257 | `avm2_layer_group_overlap_alpha` | 0 | 8.6s |  |
| 258 | `avm2_loader_stub` | 5 | 8.5s |  |
| 259 | `avm2_localconnection_domain` | 4 | 8.4s |  |
| 260 | `avm2_mask_removal_script` | 6 | 33.1s |  |
| 261 | `avm2_morph` | 8 | 32.8s |  |
| 262 | `avm2_parent_child_render` | 11 | 11.4s |  |
| 263 | `avm2_parent_child_static_text` | 12 | 9.0s |  |
| 264 | `avm2_parent_child_symbol_stride` | 6 | 56.7s |  |
| 265 | `avm2_parent_child_symbolclass_domain` | 12 | 8.4s |  |
| 266 | `avm2_pixelbounds_offlist` | 13 | 32.9s |  |
| 267 | `avm2_reflect_trait_hooks` | 30 | 32.6s |  |
| 268 | `avm2_sharedobject_flushstatus` | 4 | 8.0s |  |
| 269 | `avm2_simplebutton_click` | 2 | 8.2s |  |
| 270 | `avm2_slot_default_template` | 34 | 8.3s |  |
| 271 | `avm2_sound_bytes_and_group_format` | 27 | 8.4s |  |
| 272 | `avm2_static_and_store_slots` | 14 | 8.2s |  |
| 273 | `avm2_static_text` | 6 | 32.5s |  |
| 274 | `avm2_strbuf_stale_prefix` | 21 | 8.2s |  |
| 275 | `avm2_stroke_curve_scale_s16_w16_k0` | 2 | 32.4s |  |
| 276 | `avm2_stroke_curve_scale_s16_w16_k1` | 2 | 44.1s |  |
| 277 | `avm2_stroke_curve_scale_s16_w4_k0` | 2 | 25.8s |  |
| 278 | `avm2_stroke_curve_scale_s16_w4_k1` | 2 | 0.8s |  |
| 279 | `avm2_stroke_curve_scale_s1s4` | 17 | 25.9s |  |
| 280 | `avm2_stroke_translucent_round` | 1 | 25.9s |  |
| 281 | `avm2_timeline_gradients` | 7 | 27.0s |  |
| 282 | `avm2_timeline_solid` | 6 | 7.8s |  |
| 283 | `avm2_timeline_stroke_gradient` | 9 | 8.1s |  |
| 284 | `avm2_timeline_text` | 4 | 26.3s |  |
| 285 | `avm2_tolerant_verify_quarantine` | 2 | 6.8s |  |
| 286 | `avm2_typed_value_ops` | 30 | 7.0s |  |
| 287 | `bitmap_pool_layer_cap` | 1 | 26.8s |  |
| 288 | `broadcast_cross_swf_version` | 4 | 26.7s |  |
| 289 | `broadcast_type1_args` | 14 | 26.5s |  |
| 290 | `coerce_cross_swf_version` | 7 | 1.7s |  |
| 291 | `coerce_recursion_guard` | 1 | 1.6s |  |
| 292 | `coerce_type1_args` | 9 | 1.6s |  |
| 293 | `convertfloat_type1_this` | 3 | 1.6s |  |
| 294 | `ctor_before_first_call_locals` | 5 | 1.6s |  |
| 295 | `ei_closure_scope_order` | 7 | 1.7s |  |
| 296 | `ei_cross_swf_version` | 2 | 1.6s |  |
| 297 | `ei_mc_this_receiver` | 5 | 26.5s |  |
| 298 | `ei_type1_args` | 7 | 1.0s |  |
| 299 | `enterframe_type1_args` | 8 | 20.3s |  |
| 300 | `fn_call_builtin_type1_args` | 10 | 0.9s |  |
| 301 | `fn_call_type1_args` | 7 | 0.9s |  |
| 302 | `fn_empty_method_type1_args` | 10 | 0.9s |  |
| 303 | `group_alpha_cab` | 0 | 20.2s |  |
| 304 | `group_alpha_filter_cm` | 0 | 1.0s |  |
| 305 | `group_alpha_layer_aadd` | 0 | 0.9s |  |
| 306 | `group_alpha_layer_inner` | 0 | 0.9s |  |
| 307 | `group_alpha_multiply` | 0 | 0.2s |  |
| 308 | `group_alpha_shadow_shape_a50` | 0 | 1.0s |  |
| 309 | `layer_group_alpha_transparency` | 0 | 20.4s |  |
| 310 | `layer_group_filtered_child` | 0 | 20.5s |  |
| 311 | `layer_group_in_add_alpha` | 0 | 1.3s |  |
| 312 | `layer_group_overlap_alpha` | 0 | 1.2s |  |
| 313 | `layer_group_overlap_erase` | 0 | 0.3s |  |
| 314 | `lc_method_type1_args` | 7 | 20.4s |  |
| 315 | `lc_onstatus_type1_args` | 3 | 1.2s |  |
| 316 | `lowq_fill_edges` | 0 | 21.7s |  |
| 317 | `lowq_glyph_probe_df2` | 0 | 22.8s |  |
| 318 | `lowq_glyph_probe_df3` | 0 | 1.4s |  |
| 319 | `lowq_gradient_orient_probe` | 0 | 22.5s |  |
| 320 | `lowq_sample_point_probe` | 0 | 21.6s |  |
| 321 | `lowq_stroke_probe` | 0 | 21.8s |  |
| 322 | `lowq_tsnap_tie_probe` | 0 | 21.6s |  |
| 323 | `lv_cross_swf_version` | 5 | 21.5s |  |
| 324 | `lv_ondata_type1_args` | 3 | 21.3s |  |
| 325 | `mask_nested_intersect` | 1 | 21.2s |  |
| 326 | `mask_sibling_union` | 1 | 1.3s |  |
| 327 | `mc_event_cross_swf_version` | 4 | 1.4s |  |
| 328 | `mc_event_type1_args` | 3 | 21.3s |  |
| 329 | `mc_method_v5_caller_gate` | 4 | 1.4s |  |
| 330 | `mc_resolve_type1_args` | 6 | 1.2s |  |
| 331 | `method_type1_args` | 10 | 1.6s |  |
| 332 | `nc_onstatus_closure` | 2 | 1.6s |  |
| 333 | `nc_onstatus_type1_args` | 3 | 1.6s |  |
| 334 | `onconstruct_cross_swf_version` | 4 | 1.7s |  |
| 335 | `onconstruct_type1_args` | 6 | 1.6s |  |
| 336 | `onload_type1_args` | 7 | 1.7s |  |
| 337 | `onunload_type1_args` | 6 | 1.3s |  |
| 338 | `onunload_type1_local_frame` | 2 | 1.6s |  |
| 339 | `resolve_type1_args` | 13 | 1.6s |  |
| 340 | `root_enterframe_cross_swf_version` | 3 | 30.2s |  |
| 341 | `sort_comparator_captured_scope` | 2 | 1.8s |  |
| 342 | `sort_comparator_type1_args` | 5 | 25.2s |  |
| 343 | `string_prim_method_type1_args` | 19 | 1.4s |  |
| 344 | `timer_cross_swf_version` | 3 | 25.4s |  |
| 345 | `timer_type1_args` | 14 | 25.4s |  |
| 346 | `watch_cross_swf_version` | 6 | 1.6s |  |
| 347 | `watch_mc_reentrant_setmember` | 3 | 1.2s |  |
| 348 | `watch_mc_type1_args` | 7 | 1.4s |  |
| 349 | `watch_setmember_type1_args` | 7 | 1.4s |  |
| 350 | `watch_timeline_named_params` | 4 | 1.4s |  |
| 351 | `watch_timeline_reentrant` | 3 | 1.4s |  |
| 352 | `xml_onload_type1_args` | 3 | 25.3s |  |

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
