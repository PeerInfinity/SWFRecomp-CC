# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-23 21:13 UTC

**Git SHA**: `48f6ca5978`

**Run Duration**: 285m 6s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 1390 |
| Passing | **1321** (95.0%) |
| Ruffle-matched | 33 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **1354** (97.4%) |
| Failing | 36 |
| Total expected lines | 174727 |
| Matching lines | 168352 (96.4%) |
| Mismatched lines | 6375 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 36 | 100.0% |

## Passing Tests

**1321 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `abstract_classes` | 132 | 42.8s |  |
| 2 | `accessibility` | 1 | 10.4s |  |
| 3 | `accessibilityimplementation` | 18 | 34.3s |  |
| 4 | `activation_class` | 6 | 10.0s |  |
| 5 | `add` | 1058 | 21.9s |  |
| 6 | `agal_compiler` | 13 | 13.2s |  |
| 7 | `air_datagram_socket` | 1 | 12.5s |  |
| 8 | `air_hidden_lookup` | 2 | 10.0s |  |
| 9 | `air_ifilepromise` | 1 | 10.2s |  |
| 10 | `all_classes/accessibility/swf10` | 88 | 10.1s |  |
| 11 | `all_classes/accessibility/swf30` | 88 | 1.6s |  |
| 12 | `all_classes/accessibility/swf9` | 73 | 1.6s |  |
| 13 | `all_classes/display/swf10` | 2569 | 10.1s |  |
| 14 | `all_classes/display/swf11` | 2593 | 1.7s |  |
| 15 | `all_classes/display/swf12` | 2593 | 1.7s |  |
| 16 | `all_classes/display/swf13` | 2671 | 1.7s |  |
| 17 | `all_classes/display/swf30` | 2936 | 1.6s |  |
| 18 | `all_classes/display/swf9` | 1959 | 1.6s |  |
| 19 | `all_classes/display3D/swf12` | 61 | 10.0s |  |
| 20 | `all_classes/display3D/swf13` | 326 | 1.6s |  |
| 21 | `all_classes/display3D/swf30` | 412 | 1.6s |  |
| 22 | `all_classes/errors/swf10` | 140 | 10.1s |  |
| 23 | `all_classes/errors/swf30` | 140 | 1.6s |  |
| 24 | `all_classes/errors/swf9` | 121 | 1.6s |  |
| 25 | `all_classes/events/swf10` | 1638 | 10.1s |  |
| 26 | `all_classes/events/swf11` | 1750 | 1.6s |  |
| 27 | `all_classes/events/swf12` | 1814 | 1.6s |  |
| 28 | `all_classes/events/swf30` | 2353 | 1.6s |  |
| 29 | `all_classes/events/swf9` | 1030 | 1.6s |  |
| 30 | `all_classes/security/swf11` | 3 | 10.1s |  |
| 31 | `all_classes/security/swf12` | 19 | 1.6s |  |
| 32 | `all_classes/security/swf13` | 53 | 1.6s |  |
| 33 | `all_classes/security/swf30` | 53 | 1.6s |  |
| 34 | `all_classes/xml/swf30` | 116 | 10.0s |  |
| 35 | `all_classes/xml/swf9` | 116 | 1.6s |  |
| 36 | `amf_array_serialization` | 17 | 10.4s |  |
| 37 | `amf_custom_obj` | 26 | 10.3s |  |
| 38 | `amf_dictionary` | 9 | 10.0s |  |
| 39 | `amf_function` | 46 | 10.0s |  |
| 40 | `amf_invalid_date` | 2 | 9.9s |  |
| 41 | `amf_missing_prop` | 6 | 10.0s |  |
| 42 | `amf_nondynamic_function_prop` | 6 | 9.9s |  |
| 43 | `amf_sealed_class_dynamic_properties` | 16 | 10.0s |  |
| 44 | `amf_setter_error` | 8 | 31.2s |  |
| 45 | `amf_vector` | 40 | 7.4s |  |
| 46 | `amf_xml` | 6 | 7.2s |  |
| 47 | `amf_xmllist` | 12 | 7.2s |  |
| 48 | `appdomain_lookup_edge_cases` | 32 | 7.6s |  |
| 49 | `application_domain` | 4 | 7.2s |  |
| 50 | `applicationdomain_getqualifieddefinitionnames` | 9 | 25.4s |  |
| 51 | `applicationdomain_hasdefinition_null` | 2 | 7.1s |  |
| 52 | `array_access` | 18 | 7.3s |  |
| 53 | `array_access_interpreter` | 4 | 7.2s |  |
| 54 | `array_access_no_pubns` | 2 | 7.2s |  |
| 55 | `array_access_oob_interpreter` | 1 | 7.2s |  |
| 56 | `array_call_element` | 2 | 25.9s |  |
| 57 | `array_concat` | 41 | 7.5s |  |
| 58 | `array_constr` | 10 | 7.3s |  |
| 59 | `array_constructor` | 234 | 7.7s |  |
| 60 | `array_delete` | 44 | 7.5s |  |
| 61 | `array_enumeration` | 10 | 7.4s |  |
| 62 | `array_enumeration_elements` | 11 | 7.3s |  |
| 63 | `array_every` | 8 | 7.3s |  |
| 64 | `array_filter` | 6 | 7.3s |  |
| 65 | `array_foreach` | 18 | 7.3s |  |
| 66 | `array_hasownproperty` | 11 | 7.3s |  |
| 67 | `array_holes` | 9 | 7.3s |  |
| 68 | `array_index_max` | 84 | 7.3s |  |
| 69 | `array_indexof` | 25 | 7.4s |  |
| 70 | `array_join` | 26 | 7.4s |  |
| 71 | `array_join_reentrant` | 68 | 7.7s |  |
| 72 | `array_lastindexof` | 29 | 7.4s |  |
| 73 | `array_length` | 14 | 7.5s |  |
| 74 | `array_literal` | 3 | 7.4s |  |
| 75 | `array_map` | 8 | 7.3s |  |
| 76 | `array_pop` | 52 | 7.4s |  |
| 77 | `array_push` | 24 | 7.3s |  |
| 78 | `array_reborrow_bug` | 6 | 7.3s |  |
| 79 | `array_reverse` | 28 | 7.5s |  |
| 80 | `array_shift` | 51 | 2.6s |  |
| 81 | `array_slice` | 39 | 7.5s |  |
| 82 | `array_some` | 8 | 7.4s |  |
| 83 | `array_sort` | 297 | 7.9s |  |
| 84 | `array_sort_arguments` | 442 | 7.6s |  |
| 85 | `array_sort_fun_swf12` | 2 | 7.4s |  |
| 86 | `array_sort_fun_swf13` | 2 | 1.2s |  |
| 87 | `array_sort_random` | 210 | 7.3s |  |
| 88 | `array_sort_swf10_32bit` | 1 | 7.2s |  |
| 89 | `array_sorton` | 545 | 8.1s |  |
| 90 | `array_sparse_ops` | 41 | 30.8s |  |
| 91 | `array_splice` | 133 | 25.3s |  |
| 92 | `array_splice2` | 428 | 7.3s |  |
| 93 | `array_splice_types` | 48 | 7.1s |  |
| 94 | `array_storage` | 8 | 7.0s |  |
| 95 | `array_tolocalestring` | 9 | 7.0s |  |
| 96 | `array_tostring` | 12 | 7.1s |  |
| 97 | `array_unshift` | 24 | 7.0s |  |
| 98 | `array_valueof` | 9 | 6.9s |  |
| 99 | `array_vector_null_callback` | 10 | 7.0s |  |
| 100 | `astype` | 28 | 7.1s |  |
| 101 | `astypelate` | 24 | 7.1s |  |
| 102 | `astypelate_propagates` | 1 | 7.0s |  |
| 103 | `asymmetric_key_events` | 11 | 7.2s |  |
| 104 | `audio_computespectrum` | 118 | 44.2s |  |
| 105 | `automation_classes` | 122 | 7.5s |  |
| 106 | `av_classes` | 340 | 7.3s |  |
| 107 | `avm1movie_addcallback_call` | 14 | 7.2s |  |
| 108 | `avm2_catchup_dobj` | 158 | 7.7s |  |
| 109 | `away3d_advanced_shallow_water_demo` | 0 | 84.6s |  |
| 110 | `bevel_filter` | 187 | 7.4s |  |
| 111 | `bitand` | 1058 | 14.6s |  |
| 112 | `bitmap_constr` | 17 | 7.4s |  |
| 113 | `bitmap_data` | 1000 | 13.7s |  |
| 114 | `bitmap_filter_abstract` | 6 | 7.1s |  |
| 115 | `bitmap_pixelsnapping` | 2 | 25.7s |  |
| 116 | `bitmap_properties` | 23 | 7.2s |  |
| 117 | `bitmap_subclass` | 7 | 8.6s |  |
| 118 | `bitmap_subclass_properties` | 9 | 25.8s |  |
| 119 | `bitmap_timeline` | 9 | 7.6s |  |
| 120 | `bitmapdata_accuracy` | 1 | 51.8s |  |
| 121 | `bitmapdata_applyfilter_blur` | 0 | 28.0s |  |
| 122 | `bitmapdata_applyfilter_colormatrix` | 0 | 7.8s |  |
| 123 | `bitmapdata_applyfilter_destpoint` | 0 | 25.7s |  |
| 124 | `bitmapdata_applyfilter_destpoint_edges` | 0 | 26.1s |  |
| 125 | `bitmapdata_applyfilter_identity` | 4 | 25.2s |  |
| 126 | `bitmapdata_clone` | 13 | 25.4s |  |
| 127 | `bitmapdata_colortransform` | 0 | 7.5s |  |
| 128 | `bitmapdata_colortransform_oob` | 2 | 7.1s |  |
| 129 | `bitmapdata_constr` | 22 | 7.2s |  |
| 130 | `bitmapdata_constructor_from_timeline` | 1 | 7.5s |  |
| 131 | `bitmapdata_copychannel` | 0 | 27.2s |  |
| 132 | `bitmapdata_copypixels` | 23 | 26.4s |  |
| 133 | `bitmapdata_copypixels_alpha_combine` | 13 | 7.2s |  |
| 134 | `bitmapdata_copypixels_alpha_merge` | 9 | 7.0s |  |
| 135 | `bitmapdata_copypixels_blend` | 1029 | 33.8s |  |
| 136 | `bitmapdata_copypixels_blend_over` | 1 | 8.5s |  |
| 137 | `bitmapdata_copypixels_self` | 612 | 8.9s |  |
| 138 | `bitmapdata_copypixelstobytearray` | 39 | 8.4s |  |
| 139 | `bitmapdata_dispose` | 7 | 8.3s |  |
| 140 | `bitmapdata_draw` | 0 | 29.2s |  |
| 141 | `bitmapdata_draw_alpha_erase` | 8 | 27.6s |  |
| 142 | `bitmapdata_draw_cab_quality` | 0 | 28.8s |  |
| 143 | `bitmapdata_draw_colortransform` | 0 | 28.3s |  |
| 144 | `bitmapdata_draw_cpu_overwrite_gpu` | 0 | 28.5s |  |
| 145 | `bitmapdata_draw_filters` | 0 | 28.7s |  |
| 146 | `bitmapdata_draw_masks` | 0 | 8.7s |  |
| 147 | `bitmapdata_draw_rotation` | 0 | 8.8s |  |
| 148 | `bitmapdata_draw_self_via_graphic` | 0 | 8.6s |  |
| 149 | `bitmapdata_draw_stage` | 0 | 27.8s |  |
| 150 | `bitmapdata_drawwithquality` | 0 | 37.5s |  |
| 151 | `bitmapdata_embedded` | 9 | 8.8s |  |
| 152 | `bitmapdata_encode` | 147 | 10.4s |  |
| 153 | `bitmapdata_encode_jpeg_visual` | 0 | 29.1s |  |
| 154 | `bitmapdata_encode_png_roundtrip` | 33 | 8.8s |  |
| 155 | `bitmapdata_encode_png_visual` | 0 | 8.6s |  |
| 156 | `bitmapdata_fillrect` | 0 | 8.7s |  |
| 157 | `bitmapdata_filter_sourcerect` | 0 | 28.8s |  |
| 158 | `bitmapdata_floodfill` | 35 | 8.5s |  |
| 159 | `bitmapdata_getpixels` | 39 | 28.5s |  |
| 160 | `bitmapdata_getvector` | 27 | 23.2s |  |
| 161 | `bitmapdata_histogram` | 59 | 3.3s |  |
| 162 | `bitmapdata_hittest` | 112 | 9.0s |  |
| 163 | `bitmapdata_hittest_threshold` | 18 | 8.5s |  |
| 164 | `bitmapdata_opaque` | 0 | 8.7s |  |
| 165 | `bitmapdata_palettemap_opaque` | 9 | 8.6s |  |
| 166 | `bitmapdata_pixeldissolve` | 1037 | 9.1s |  |
| 167 | `bitmapdata_pixeldissolve_image` | 0 | 8.9s |  |
| 168 | `bitmapdata_rectangle_rounding` | 16 | 9.7s |  |
| 169 | `bitmapdata_setpixels` | 286 | 9.0s |  |
| 170 | `bitmapdata_setvector` | 26 | 8.9s |  |
| 171 | `bitmapdata_sync` | 0 | 29.0s |  |
| 172 | `bitmapdata_threshold` | 176 | 9.1s |  |
| 173 | `bitmapdata_zero_size` | 8 | 8.5s |  |
| 174 | `bitnot` | 46 | 8.6s |  |
| 175 | `bitor` | 1058 | 17.6s |  |
| 176 | `bitxor` | 1058 | 17.9s |  |
| 177 | `blend_mode_null` | 1 | 45.1s |  |
| 178 | `blend_multiply_alpha` | 0 | 44.1s |  |
| 179 | `blend_scroll` | 0 | 11.3s |  |
| 180 | `blend_shader_luma_lighten` | 3 | 12.2s |  |
| 181 | `blur_filter` | 43 | 11.8s |  |
| 182 | `boolean_constr` | 32 | 10.9s |  |
| 183 | `boolean_negation` | 30 | 10.9s |  |
| 184 | `boolean_tostring` | 8 | 11.0s |  |
| 185 | `broadcast_event` | 7 | 11.0s |  |
| 186 | `button_bounds` | 1 | 10.9s |  |
| 187 | `button_hittest` | 2 | 36.4s |  |
| 188 | `button_nested_frame` | 48 | 37.1s |  |
| 189 | `button_nested_frame_simple` | 27 | 11.4s |  |
| 190 | `bytearray` | 48 | 11.3s |  |
| 191 | `bytearray_amf3_shared_references` | 4 | 11.2s |  |
| 192 | `bytearray_bad_symbol_class` | 3 | 11.0s |  |
| 193 | `bytearray_bad_symbol_class_other_movie` | 6 | 11.4s |  |
| 194 | `bytearray_compress` | 31 | 10.8s |  |
| 195 | `bytearray_errors` | 24 | 10.9s |  |
| 196 | `bytearray_insertion_reborrow` | 5 | 10.6s |  |
| 197 | `bytearray_method_serialization` | 1 | 10.4s |  |
| 198 | `bytearray_oom` | 3 | 10.6s |  |
| 199 | `bytearray_readobject_amf0` | 50 | 10.6s |  |
| 200 | `bytearray_readobject_amf3` | 53 | 10.8s |  |
| 201 | `bytearray_readutf8bytes_with_bom` | 16 | 11.0s |  |
| 202 | `bytearray_serialization` | 3 | 10.8s |  |
| 203 | `bytearray_string_null` | 19 | 11.0s |  |
| 204 | `bytearray_tostring` | 15 | 10.6s |  |
| 205 | `bytearray_utf16` | 8 | 10.4s |  |
| 206 | `bytearray_writeobject` | 24 | 10.3s |  |
| 207 | `callee_in_initializer` | 6 | 10.4s |  |
| 208 | `callproplex_class` | 1 | 10.4s |  |
| 209 | `capabilities_resolution` | 8 | 36.3s |  |
| 210 | `casi32` | 166 | 10.7s |  |
| 211 | `catch_class` | 6 | 10.6s |  |
| 212 | `catch_scope_slot` | 7 | 10.6s |  |
| 213 | `checkfilter` | 4 | 4.2s |  |
| 214 | `class_call` | 32 | 10.9s |  |
| 215 | `class_cast_call` | 14 | 10.5s |  |
| 216 | `class_enumeration` | 4 | 10.5s |  |
| 217 | `class_has_own_property` | 2 | 10.4s |  |
| 218 | `class_init_interpreter_mode` | 1 | 10.3s |  |
| 219 | `class_is` | 32 | 10.5s |  |
| 220 | `class_methods` | 5 | 26.1s |  |
| 221 | `class_object_properties` | 10 | 7.4s |  |
| 222 | `class_singleton` | 18 | 7.4s |  |
| 223 | `class_supercalls_errors` | 35 | 7.5s |  |
| 224 | `class_supercalls_mismatched` | 26 | 7.4s |  |
| 225 | `class_superclass_wrong_order` | 1 | 25.8s |  |
| 226 | `class_to_locale_string` | 2 | 7.3s |  |
| 227 | `class_to_string` | 2 | 7.2s |  |
| 228 | `class_value_of` | 2 | 7.2s |  |
| 229 | `click_block` | 5 | 26.6s |  |
| 230 | `click_invisible` | 3 | 7.4s |  |
| 231 | `closures` | 12 | 7.3s |  |
| 232 | `coerce_return_type` | 40 | 7.4s |  |
| 233 | `coerce_return_type_fail` | 2 | 7.2s |  |
| 234 | `coerce_return_void` | 3 | 7.3s |  |
| 235 | `coerce_string` | 86 | 7.9s |  |
| 236 | `coerce_string_precision` | 28 | 7.3s |  |
| 237 | `coerce_to_primitive_side_effects` | 29 | 7.3s |  |
| 238 | `collator_compare_basic` | 93 | 7.4s |  |
| 239 | `collator_flags` | 111 | 7.3s |  |
| 240 | `collator_locale_ids_windows` | 120 | 7.4s |  |
| 241 | `color_matrix_filter` | 19 | 7.5s |  |
| 242 | `construct_errors_swf10` | 8 | 7.3s |  |
| 243 | `construct_frame_list` | 22 | 26.0s |  |
| 244 | `construct_interface` | 3 | 7.2s |  |
| 245 | `constructor_call` | 3 | 7.2s |  |
| 246 | `constructors_vs_timeline` | 5 | 25.9s |  |
| 247 | `constructprop_dynamic_primitive` | 7 | 7.3s |  |
| 248 | `constructprop_method` | 2 | 7.2s |  |
| 249 | `constructsuper_null` | 2 | 2.4s |  |
| 250 | `content_element_basic` | 50 | 7.5s |  |
| 251 | `context3d_clear_mask` | 4 | 7.2s |  |
| 252 | `context3d_creation` | 9 | 28.3s |  |
| 253 | `context3d_draw_to_bitmap_data` | 15 | 28.7s |  |
| 254 | `control_flow_bool` | 4 | 7.2s |  |
| 255 | `control_flow_stricteq` | 8 | 7.3s |  |
| 256 | `convert_boolean` | 30 | 7.3s |  |
| 257 | `convert_integer` | 90 | 7.3s |  |
| 258 | `convert_number` | 56 | 7.3s |  |
| 259 | `convert_uinteger` | 90 | 7.3s |  |
| 260 | `convolution_filter` | 89 | 7.3s |  |
| 261 | `core_exceptions` | 47 | 8.1s |  |
| 262 | `cpool_index_invalid_bytecode_1` | 6 | 7.3s |  |
| 263 | `cpool_index_invalid_bytecode_2` | 3 | 7.2s |  |
| 264 | `cpool_index_invalid_bytecode_3` | 1 | 7.2s |  |
| 265 | `cross_api_version_call_newer` | 12 | 41.8s |  |
| 266 | `cross_api_version_call_older` | 12 | 10.2s |  |
| 267 | `cryptscore` | 11 | 9.8s |  |
| 268 | `currency_parse_result` | 7 | 33.1s |  |
| 269 | `date` | 30 | 10.1s |  |
| 270 | `date_parse` | 36 | 9.5s |  |
| 271 | `date_set_time_out_of_range` | 62 | 9.5s |  |
| 272 | `declocal` | 46 | 9.5s |  |
| 273 | `declocal_i` | 46 | 9.6s |  |
| 274 | `decode_uri` | 71 | 9.9s |  |
| 275 | `decrement` | 46 | 9.5s |  |
| 276 | `decrement_i` | 46 | 3.4s |  |
| 277 | `default_values` | 7 | 9.5s |  |
| 278 | `delayed_symbolclass` | 28 | 33.9s |  |
| 279 | `dependent_strings` | 83 | 9.8s |  |
| 280 | `describe_type_basic` | 152 | 9.7s |  |
| 281 | `describe_type_json` | 301 | 9.8s |  |
| 282 | `describe_type_metadata` | 125 | 9.6s |  |
| 283 | `describe_type_native` | 23 | 9.6s |  |
| 284 | `dictionary_access` | 62 | 9.8s |  |
| 285 | `dictionary_access_no_pubns` | 2 | 9.4s |  |
| 286 | `dictionary_delete` | 101 | 10.0s |  |
| 287 | `dictionary_foreach` | 42 | 9.8s |  |
| 288 | `dictionary_hasownproperty` | 63 | 9.9s |  |
| 289 | `dictionary_in` | 62 | 9.9s |  |
| 290 | `dictionary_iter_modify` | 8 | 9.6s |  |
| 291 | `dictionary_namespaces` | 36 | 9.7s |  |
| 292 | `dictionary_qname_keys` | 45 | 9.8s |  |
| 293 | `displacement_map_filter` | 61 | 9.7s |  |
| 294 | `displacement_map_filter_disposed_map` | 8 | 9.9s |  |
| 295 | `displayobject_alpha` | 277 | 9.8s |  |
| 296 | `displayobject_blendmode` | 0 | 39.2s |  |
| 297 | `displayobject_colortransform_nested` | 0 | 34.0s |  |
| 298 | `displayobject_early_init` | 54 | 11.8s |  |
| 299 | `displayobject_filters` | 17 | 9.7s |  |
| 300 | `displayobject_from_enterframe` | 1 | 33.3s |  |
| 301 | `displayobject_getbounds_shape` | 0 | 33.2s |  |
| 302 | `displayobject_getrect` | 16 | 9.8s |  |
| 303 | `displayobject_height` | 6052 | 33.5s |  |
| 304 | `displayobject_hittestobject` | 32 | 9.6s |  |
| 305 | `displayobject_hittestpoint` | 49 | 9.6s |  |
| 306 | `displayobject_hittestpoint_boundary` | 65 | 34.3s |  |
| 307 | `displayobject_hittestpoint_root` | 13 | 42.5s |  |
| 308 | `displayobject_invalid_floats` | 60 | 35.2s |  |
| 309 | `displayobject_invalid_props` | 3 | 10.4s |  |
| 310 | `displayobject_mask` | 3 | 42.0s |  |
| 311 | `displayobject_mask_self_referential` | 0 | 10.6s |  |
| 312 | `displayobject_metaData` | 3 | 10.6s |  |
| 313 | `displayobject_name` | 22 | 35.5s |  |
| 314 | `displayobject_name_from_timeline` | 24 | 10.8s |  |
| 315 | `displayobject_opaque_background` | 6 | 35.9s |  |
| 316 | `displayobject_parent` | 12 | 10.7s |  |
| 317 | `displayobject_root` | 24 | 10.8s |  |
| 318 | `displayobject_rotation` | 1284 | 11.1s |  |
| 319 | `displayobject_scrollrect` | 33 | 11.6s |  |
| 320 | `displayobject_set_matrix_nested` | 0 | 35.9s |  |
| 321 | `displayobject_set_name_loaded` | 3 | 11.1s |  |
| 322 | `displayobject_subclass` | 2 | 10.6s |  |
| 323 | `displayobject_transform` | 89 | 10.8s |  |
| 324 | `displayobject_visible` | 23 | 10.9s |  |
| 325 | `displayobject_width` | 4852 | 36.0s |  |
| 326 | `displayobject_x` | 614 | 10.6s |  |
| 327 | `displayobject_y` | 617 | 10.6s |  |
| 328 | `displayobject_z` | 38 | 36.7s |  |
| 329 | `displayobjectcontainer_addchild` | 32 | 10.6s |  |
| 330 | `displayobjectcontainer_addchild_lazy_sprite` | 1 | 10.5s |  |
| 331 | `displayobjectcontainer_addchild_timelinepull0` | 58 | 10.8s |  |
| 332 | `displayobjectcontainer_addchild_timelinepull1` | 60 | 10.6s |  |
| 333 | `displayobjectcontainer_addchild_timelinepull2` | 62 | 10.8s |  |
| 334 | `displayobjectcontainer_addchildat` | 42 | 10.6s |  |
| 335 | `displayobjectcontainer_addchildat_timelinelock0` | 34 | 10.7s |  |
| 336 | `displayobjectcontainer_addchildat_timelinelock1` | 34 | 10.6s |  |
| 337 | `displayobjectcontainer_addchildat_timelinelock2` | 34 | 10.7s |  |
| 338 | `displayobjectcontainer_contains` | 66 | 35.9s |  |
| 339 | `displayobjectcontainer_getchildat` | 4 | 10.7s |  |
| 340 | `displayobjectcontainer_getchildbyname` | 9 | 10.7s |  |
| 341 | `displayobjectcontainer_getchildbyname_wrongcase` | 5 | 10.6s |  |
| 342 | `displayobjectcontainer_getchildindex` | 28 | 10.7s |  |
| 343 | `displayobjectcontainer_getobjectsunderpoint` | 15 | 35.0s |  |
| 344 | `displayobjectcontainer_remove_reentrant` | 257 | 11.1s |  |
| 345 | `displayobjectcontainer_remove_reparent` | 189 | 10.8s |  |
| 346 | `displayobjectcontainer_removechild` | 10 | 10.4s |  |
| 347 | `displayobjectcontainer_removechild_errors` | 4 | 10.5s |  |
| 348 | `displayobjectcontainer_removechild_timelinemanip_remove1` | 38 | 10.6s |  |
| 349 | `displayobjectcontainer_removechildat` | 18 | 10.5s |  |
| 350 | `displayobjectcontainer_removechildren` | 51 | 31.7s |  |
| 351 | `displayobjectcontainer_removechildren_events` | 56 | 26.4s |  |
| 352 | `displayobjectcontainer_setchildindex` | 42 | 7.4s |  |
| 353 | `displayobjectcontainer_stopallmovieclips` | 2 | 26.6s |  |
| 354 | `displayobjectcontainer_swapchildren` | 42 | 7.4s |  |
| 355 | `displayobjectcontainer_swapchildrenat` | 42 | 7.4s |  |
| 356 | `displayobjectcontainer_timelineinstance` | 48 | 26.4s |  |
| 357 | `divide` | 1058 | 15.2s |  |
| 358 | `doabc_and_symbolclass_script_init_goto` | 7 | 26.5s |  |
| 359 | `doabc_and_symbolclass_script_init_normal` | 6 | 7.3s |  |
| 360 | `doabc_is_eager` | 1 | 26.1s |  |
| 361 | `documentclass` | 9 | 7.5s |  |
| 362 | `domain_memory` | 133 | 27.1s |  |
| 363 | `drag_drop` | 10 | 7.5s |  |
| 364 | `drop_shadow_filter` | 172 | 7.7s |  |
| 365 | `duplicate_defs` | 1 | 7.2s |  |
| 366 | `eager_init` | 1 | 7.3s |  |
| 367 | `east_asian_justifier_clone` | 8 | 7.3s |  |
| 368 | `edit_text_linkage` | 7 | 7.4s |  |
| 369 | `edittext_align` | 60 | 7.8s |  |
| 370 | `edittext_always_show_selection` | 0 | 30.8s |  |
| 371 | `edittext_antialiastype` | 296 | 7.6s |  |
| 372 | `edittext_at_point_methods_basic` | 16 | 8.2s |  |
| 373 | `edittext_autosize` | 39 | 7.8s |  |
| 374 | `edittext_autosize_align` | 0 | 26.2s |  |
| 375 | `edittext_autosize_height_dynamic` | 60 | 26.2s |  |
| 376 | `edittext_autosize_height_input` | 60 | 7.5s |  |
| 377 | `edittext_autosize_lazy_bounds_events` | 65 | 7.6s |  |
| 378 | `edittext_autosize_lazy_bounds_interactions` | 19 | 7.3s |  |
| 379 | `edittext_autosize_lazy_bounds_props` | 490 | 8.9s |  |
| 380 | `edittext_autosize_lazy_bounds_visual` | 0 | 26.1s |  |
| 381 | `edittext_autosize_lazy_bounds_vs_relayout` | 106 | 7.4s |  |
| 382 | `edittext_bottom_scroll_v_basic` | 210 | 7.4s |  |
| 383 | `edittext_bounds_scale` | 24 | 26.2s |  |
| 384 | `edittext_bullet` | 30 | 7.7s |  |
| 385 | `edittext_default_format` | 221 | 7.8s |  |
| 386 | `edittext_default_format_empty` | 136 | 7.7s |  |
| 387 | `edittext_empty_text_format` | 7 | 7.3s |  |
| 388 | `edittext_event_link_case_insensitive` | 1 | 7.4s |  |
| 389 | `edittext_focus_selection` | 5 | 7.4s |  |
| 390 | `edittext_font_size` | 45 | 7.7s |  |
| 391 | `edittext_format_empty_font` | 8 | 7.4s |  |
| 392 | `edittext_get_char_index_at_point` | 4 | 28.4s |  |
| 393 | `edittext_get_line_index_at_point` | 2 | 26.1s |  |
| 394 | `edittext_get_line_index_of_char` | 76 | 8.1s |  |
| 395 | `edittext_getcharboundaries` | 172 | 28.7s |  |
| 396 | `edittext_getcharboundaries_culling` | 305 | 23.7s |  |
| 397 | `edittext_getcharboundaries_missing_embedded_font` | 7 | 6.9s |  |
| 398 | `edittext_getcharboundaries_missing_glyphs` | 63 | 7.1s |  |
| 399 | `edittext_getcharboundaries_scroll` | 85 | 7.2s |  |
| 400 | `edittext_getlinemetrics` | 146 | 23.3s |  |
| 401 | `edittext_html` | 3101 | 7.5s |  |
| 402 | `edittext_html_condensewhite` | 487 | 7.1s |  |
| 403 | `edittext_html_entity` | 4 | 7.5s |  |
| 404 | `edittext_html_font_size_swf12` | 267 | 7.5s |  |
| 405 | `edittext_html_font_size_swf13` | 273 | 7.4s |  |
| 406 | `edittext_html_roundtrip` | 17 | 7.4s |  |
| 407 | `edittext_ime_focus_lost` | 9 | 24.8s |  |
| 408 | `edittext_input_control` | 12 | 7.7s |  |
| 409 | `edittext_leading` | 9 | 8.1s |  |
| 410 | `edittext_letter_spacing` | 15 | 7.6s |  |
| 411 | `edittext_line_methods` | 294 | 8.7s |  |
| 412 | `edittext_line_metrics` | 11 | 26.1s |  |
| 413 | `edittext_margins` | 25 | 7.7s |  |
| 414 | `edittext_max_scroll_h_basic` | 475 | 7.7s |  |
| 415 | `edittext_max_scroll_v_basic` | 1000 | 7.4s |  |
| 416 | `edittext_mouse_selection` | 363 | 26.9s |  |
| 417 | `edittext_mousedown` | 3 | 7.9s |  |
| 418 | `edittext_mouseenabled` | 26 | 7.9s |  |
| 419 | `edittext_newline_character` | 22 | 7.8s |  |
| 420 | `edittext_newline_stripping` | 64 | 14.3s |  |
| 421 | `edittext_newlines` | 30 | 8.2s |  |
| 422 | `edittext_paragraph_methods` | 257 | 8.0s |  |
| 423 | `edittext_paste_events` | 8 | 8.2s |  |
| 424 | `edittext_paste_maxchars` | 4 | 7.9s |  |
| 425 | `edittext_paste_restrict` | 16 | 8.0s |  |
| 426 | `edittext_restrict` | 191 | 7.7s |  |
| 427 | `edittext_restrict_events` | 22 | 7.6s |  |
| 428 | `edittext_scroll_event` | 37 | 7.7s |  |
| 429 | `edittext_scrollh` | 10 | 7.5s |  |
| 430 | `edittext_selected_text` | 9 | 7.9s |  |
| 431 | `edittext_set_html_same` | 17 | 7.5s |  |
| 432 | `edittext_set_text_same` | 115 | 8.3s |  |
| 433 | `edittext_set_text_vs_html` | 9 | 7.8s |  |
| 434 | `edittext_stylesheet` | 536 | 8.1s |  |
| 435 | `edittext_stylesheet_custom_tag` | 76 | 7.8s |  |
| 436 | `edittext_stylesheet_display` | 272 | 7.8s |  |
| 437 | `edittext_tag_indent` | 49 | 24.8s |  |
| 438 | `edittext_underline` | 40 | 7.5s |  |
| 439 | `edittext_width_height` | 103 | 7.5s |  |
| 440 | `edittext_wordwrap_word` | 150 | 43.0s |  |
| 441 | `edittext_wrap_breaks` | 2375 | 11.3s |  |
| 442 | `element_format_clone` | 44 | 11.1s |  |
| 443 | `element_format_constructor_order` | 64 | 36.2s |  |
| 444 | `element_format_properties` | 301 | 12.1s |  |
| 445 | `empty_bounds` | 1 | 10.5s |  |
| 446 | `encode_uri_surrogate_pair_invalid` | 8 | 10.5s |  |
| 447 | `encode_uri_surrogate_pair_swf10` | 15 | 10.5s |  |
| 448 | `encode_uri_surrogate_pair_swf11` | 15 | 10.4s |  |
| 449 | `enter_frame_non_display_dispatcher` | 23 | 11.1s |  |
| 450 | `equals` | 512 | 15.2s |  |
| 451 | `error_geterrormessage` | 779 | 11.2s |  |
| 452 | `error_prototype` | 15 | 11.5s |  |
| 453 | `error_stack_trace` | 45 | 11.7s |  |
| 454 | `error_stack_trace_class_names` | 135 | 12.1s |  |
| 455 | `error_stack_trace_debug_swf17` | 0 | 38.3s |  |
| 456 | `error_stack_trace_debug_swf18` | 0 | 10.8s |  |
| 457 | `error_stack_trace_edge_cases` | 6 | 10.9s |  |
| 458 | `error_stack_trace_limit` | 674 | 11.2s |  |
| 459 | `error_stack_trace_release_swf17` | 0 | 11.0s |  |
| 460 | `error_stack_trace_release_swf18` | 0 | 10.5s |  |
| 461 | `error_throwerror` | 103 | 10.8s |  |
| 462 | `error_tostring` | 29 | 10.8s |  |
| 463 | `error_tostring_more` | 86 | 10.7s |  |
| 464 | `es3_inheritance` | 31 | 11.1s |  |
| 465 | `es4_inheritance` | 30 | 10.8s |  |
| 466 | `es4_interfaces` | 30 | 10.8s |  |
| 467 | `es4_method_binding` | 8 | 10.6s |  |
| 468 | `es4_oop_prototypes` | 14 | 10.9s |  |
| 469 | `es4_protected_inheritance` | 6 | 10.7s |  |
| 470 | `escape` | 71 | 10.6s |  |
| 471 | `escape_multi_byte` | 45 | 11.0s |  |
| 472 | `event_bubbles` | 2 | 10.4s |  |
| 473 | `event_cancelable` | 2 | 10.4s |  |
| 474 | `event_clone` | 20 | 10.6s |  |
| 475 | `event_clone_error_redispatch` | 3 | 10.9s |  |
| 476 | `event_clone_on_redispatch` | 10 | 10.8s |  |
| 477 | `event_formattostring` | 31 | 10.8s |  |
| 478 | `event_handler_exception` | 11 | 10.8s |  |
| 479 | `event_isdefaultprevented` | 12 | 10.6s |  |
| 480 | `event_target_getter` | 5 | 4.2s |  |
| 481 | `event_target_set` | 9 | 10.6s |  |
| 482 | `event_type` | 1 | 10.5s |  |
| 483 | `event_valueof_tostring` | 18 | 10.6s |  |
| 484 | `eventdispatcher_dispatchevent` | 12 | 41.0s |  |
| 485 | `eventdispatcher_dispatchevent_cancel` | 20 | 34.1s |  |
| 486 | `eventdispatcher_dispatchevent_handlerorder` | 22 | 10.2s |  |
| 487 | `eventdispatcher_dispatchevent_indirect` | 9 | 10.2s |  |
| 488 | `eventdispatcher_dispatchevent_this` | 5 | 10.1s |  |
| 489 | `eventdispatcher_haseventlistener` | 25 | 10.1s |  |
| 490 | `eventdispatcher_interface_invoke` | 1 | 10.0s |  |
| 491 | `eventdispatcher_tostring` | 10 | 10.2s |  |
| 492 | `eventdispatcher_willtrigger` | 25 | 9.9s |  |
| 493 | `external_interface` | 105 | 10.3s |  |
| 494 | `falsiness` | 30 | 10.1s |  |
| 495 | `fast_index_access` | 12 | 10.4s |  |
| 496 | `filefilter_properties` | 4 | 10.2s |  |
| 497 | `filereference_browse_cancel` | 3 | 10.1s |  |
| 498 | `filereference_browse_select` | 9 | 10.2s |  |
| 499 | `filereference_load` | 31 | 10.3s |  |
| 500 | `filereference_save` | 16 | 10.2s |  |
| 501 | `filereference_save_and_browse` | 42 | 10.2s |  |
| 502 | `filereference_save_and_load` | 22 | 10.2s |  |
| 503 | `filereference_uninitialized` | 8 | 10.0s |  |
| 504 | `filereferencelist_browse_cancel` | 6 | 10.1s |  |
| 505 | `filereferencelist_browse_select` | 7 | 10.1s |  |
| 506 | `filter_rewind` | 8 | 34.2s |  |
| 507 | `filters_array_holes` | 25 | 39.5s |  |
| 508 | `finddef` | 3 | 10.0s |  |
| 509 | `findprop_global_prototype` | 6 | 10.1s |  |
| 510 | `flash_media_video_constructor` | 156 | 11.2s |  |
| 511 | `flash_media_video_rotation_probe` | 27 | 10.2s |  |
| 512 | `flash_media_video_setter` | 40 | 10.7s |  |
| 513 | `flash_trace` | 17 | 10.6s |  |
| 514 | `flash_ui_mouse_cursor` | 35 | 11.0s |  |
| 515 | `flash_xml` | 29 | 10.6s |  |
| 516 | `flash_xml_cloneNode` | 22 | 10.2s |  |
| 517 | `flash_xml_namespace` | 109 | 10.0s |  |
| 518 | `flash_xml_removeNode` | 60 | 10.1s |  |
| 519 | `focus_events_code` | 161 | 34.5s |  |
| 520 | `focus_events_key_basic` | 132 | 34.4s |  |
| 521 | `focus_events_key_navigation` | 53 | 34.2s |  |
| 522 | `focus_events_key_same_object` | 26 | 10.4s |  |
| 523 | `focus_events_mixed_avm_edittext` | 49 | 11.5s |  |
| 524 | `focus_events_mixed_key_mouse` | 100 | 34.6s |  |
| 525 | `focus_events_mouse_basic` | 260 | 34.1s |  |
| 526 | `focus_events_mouse_focusable` | 112 | 34.3s |  |
| 527 | `focus_events_mouse_same_object` | 40 | 10.2s |  |
| 528 | `focus_remove` | 20 | 33.9s |  |
| 529 | `focus_root_movie` | 4 | 38.3s |  |
| 530 | `focus_stage` | 1 | 41.0s |  |
| 531 | `focusrect` | 18 | 9.0s |  |
| 532 | `focusrect_focuslost` | 9 | 8.8s |  |
| 533 | `focusrect_property` | 110 | 29.2s |  |
| 534 | `font_description_clone` | 14 | 8.2s |  |
| 535 | `font_embedded` | 24 | 29.3s |  |
| 536 | `font_enumeratefonts` | 41 | 8.9s |  |
| 537 | `font_enumeratefonts_filter` | 4 | 9.0s |  |
| 538 | `font_enumeratefonts_order` | 9 | 9.7s |  |
| 539 | `font_hasglyphs` | 40 | 8.7s |  |
| 540 | `font_registerfont` | 129 | 9.2s |  |
| 541 | `framelabel_constr` | 5 | 8.3s |  |
| 542 | `freestanding_superclass` | 4 | 8.2s |  |
| 543 | `function_call` | 12 | 8.2s |  |
| 544 | `function_call_arguments` | 46 | 8.4s |  |
| 545 | `function_call_arguments_enumerate` | 5 | 8.3s |  |
| 546 | `function_call_coercion` | 108 | 9.1s |  |
| 547 | `function_call_default` | 6 | 8.7s |  |
| 548 | `function_call_rest` | 22 | 8.3s |  |
| 549 | `function_call_types` | 3 | 8.7s |  |
| 550 | `function_call_via_apply` | 11 | 8.2s |  |
| 551 | `function_call_via_call` | 3 | 8.2s |  |
| 552 | `function_display_anonymous` | 7 | 2.9s |  |
| 553 | `function_length` | 6 | 8.3s |  |
| 554 | `function_object` | 2 | 8.7s |  |
| 555 | `function_proto` | 5 | 8.3s |  |
| 556 | `function_proto_created` | 61 | 8.3s |  |
| 557 | `function_to_locale_string` | 4 | 8.2s |  |
| 558 | `function_to_string` | 4 | 8.6s |  |
| 559 | `function_type` | 6 | 8.3s |  |
| 560 | `function_unbound_this` | 51 | 8.9s |  |
| 561 | `function_value_of` | 4 | 8.4s |  |
| 562 | `game_input` | 4 | 8.7s |  |
| 563 | `generate_random_bytes` | 3 | 8.2s |  |
| 564 | `geom_transform` | 74 | 30.0s |  |
| 565 | `get_definition_by_name` | 11 | 8.3s |  |
| 566 | `get_slot_edge_cases` | 1 | 8.3s |  |
| 567 | `get_timer` | 2 | 3.0s |  |
| 568 | `getglobalslot` | 1 | 8.2s |  |
| 569 | `getouterscope` | 8 | 8.2s |  |
| 570 | `getouterscope_two_classobjects` | 13 | 8.2s |  |
| 571 | `getter_different_namespace_setter` | 2 | 8.1s |  |
| 572 | `glow_filter` | 127 | 9.0s |  |
| 573 | `goto_button_nested_framescript` | 28 | 29.1s |  |
| 574 | `goto_framescript_queued/swf10` | 59 | 41.3s |  |
| 575 | `goto_framescript_queued/swf13` | 59 | 1.6s |  |
| 576 | `goto_framescript_queued/swf9` | 52 | 1.6s |  |
| 577 | `goto_framescript_queued_next_prev` | 20 | 34.2s |  |
| 578 | `goto_framescript_queued_same_frame` | 4 | 34.4s |  |
| 579 | `goto_in_constructframe` | 12 | 34.6s |  |
| 580 | `goto_in_scene_last_frame` | 2 | 34.1s |  |
| 581 | `goto_isplaying` | 28 | 9.8s |  |
| 582 | `goto_methods` | 56 | 34.0s |  |
| 583 | `goto_methods_swfver10` | 8 | 9.7s |  |
| 584 | `goto_nested_construct_sibling` | 18 | 10.3s |  |
| 585 | `goto_nested_framescript` | 9 | 9.8s |  |
| 586 | `goto_on_orphan` | 15 | 34.1s |  |
| 587 | `goto_queued_invalid/swf10` | 34 | 34.2s |  |
| 588 | `goto_queued_invalid/swf11` | 43 | 1.6s |  |
| 589 | `goto_queued_invalid/swf9` | 32 | 1.5s |  |
| 590 | `goto_scene_isplaying` | 24 | 9.8s |  |
| 591 | `gradient_bevel_filter` | 206 | 10.0s |  |
| 592 | `gradient_glow_filter` | 206 | 9.6s |  |
| 593 | `graphic_linkage` | 9 | 9.8s |  |
| 594 | `graphics_bad_direct_commands` | 5 | 40.3s |  |
| 595 | `graphics_bitmap_fill` | 0 | 36.0s |  |
| 596 | `graphics_bitmaps` | 0 | 10.2s |  |
| 597 | `graphics_direct_commands` | 0 | 10.2s |  |
| 598 | `graphics_draw_path` | 101 | 35.1s |  |
| 599 | `graphics_draw_triangles` | 98 | 34.8s |  |
| 600 | `graphics_gradients` | 0 | 10.3s |  |
| 601 | `graphics_gradients_nulls` | 0 | 33.8s |  |
| 602 | `graphics_path` | 56 | 3.5s |  |
| 603 | `graphics_round_rects` | 0 | 13.0s |  |
| 604 | `graphics_simple_shapes` | 0 | 10.1s |  |
| 605 | `greaterequals` | 512 | 13.4s |  |
| 606 | `greaterthan` | 512 | 13.5s |  |
| 607 | `groupelement_text` | 156 | 10.0s |  |
| 608 | `has_own_property` | 102 | 10.4s |  |
| 609 | `hasownproperty_namespaces` | 2 | 9.7s |  |
| 610 | `hello_world` | 1 | 9.8s |  |
| 611 | `hit_test_scroll_rect` | 99 | 10.4s |  |
| 612 | `hittest_morph` | 30 | 10.1s |  |
| 613 | `html_text_img_parsing` | 600 | 10.1s |  |
| 614 | `id3_info` | 8 | 34.4s |  |
| 615 | `if_eq` | 10 | 9.9s |  |
| 616 | `if_gt` | 1 | 31.1s |  |
| 617 | `if_gte` | 10 | 7.2s |  |
| 618 | `if_lt` | 1 | 1.1s |  |
| 619 | `if_lte` | 10 | 7.1s |  |
| 620 | `if_ne` | 7 | 2.5s |  |
| 621 | `if_stricteq` | 6 | 7.2s |  |
| 622 | `if_strictne` | 11 | 7.2s |  |
| 623 | `ime_linux_dead_keys` | 10 | 25.7s |  |
| 624 | `in` | 102 | 7.6s |  |
| 625 | `inclocal` | 46 | 7.2s |  |
| 626 | `inclocal_i` | 46 | 7.2s |  |
| 627 | `increment` | 46 | 7.2s |  |
| 628 | `increment_i` | 46 | 7.2s |  |
| 629 | `indexing_delete` | 75 | 7.1s |  |
| 630 | `indexof_xml` | 10 | 7.2s |  |
| 631 | `init_callee_cached` | 24 | 7.1s |  |
| 632 | `instanceof` | 58 | 7.5s |  |
| 633 | `instantiate_root_character` | 4 | 7.3s |  |
| 634 | `instantiation_on_enter_frame` | 7 | 25.5s |  |
| 635 | `instantiation_on_enterframe_gotoandstop` | 8 | 7.1s |  |
| 636 | `int_constr` | 92 | 7.0s |  |
| 637 | `int_edge_cases` | 19 | 7.2s |  |
| 638 | `int_instanceof` | 3 | 7.0s |  |
| 639 | `int_toexponential` | 1215 | 7.3s |  |
| 640 | `int_tofixed` | 1215 | 7.0s |  |
| 641 | `int_toprecision` | 1125 | 7.3s |  |
| 642 | `int_tostring` | 3375 | 7.0s |  |
| 643 | `interactiveobject_enabled` | 25 | 7.1s |  |
| 644 | `interface_namespaces` | 78 | 7.3s |  |
| 645 | `invalid_utf8` | 12 | 7.3s |  |
| 646 | `is_finite` | 46 | 7.2s |  |
| 647 | `is_nan` | 46 | 7.0s |  |
| 648 | `is_prototype_of` | 12 | 7.2s |  |
| 649 | `issue_10221` | 2 | 7.1s |  |
| 650 | `issue_13780` | 12 | 7.1s |  |
| 651 | `issue_14901` | 1 | 7.1s |  |
| 652 | `issue_17675_edittext_paste_maxchars` | 1 | 7.2s |  |
| 653 | `issue_5292` | 5 | 7.2s |  |
| 654 | `issue_8630` | 2 | 7.1s |  |
| 655 | `issue_8630_placeremoveplace` | 15 | 7.2s |  |
| 656 | `issue_8630_placeremoveplace_scriptremove` | 16 | 7.1s |  |
| 657 | `issue_8630_scriptremove` | 11 | 7.1s |  |
| 658 | `istype` | 24 | 2.4s |  |
| 659 | `istypelate` | 58 | 7.4s |  |
| 660 | `istypelate_coerce` | 198 | 8.0s |  |
| 661 | `jpeg_loader_context` | 6 | 7.1s |  |
| 662 | `json_errors` | 9 | 40.9s |  |
| 663 | `json_parse` | 21 | 33.5s |  |
| 664 | `json_parse_errors` | 84 | 9.9s |  |
| 665 | `json_parse_numbers` | 131 | 10.0s |  |
| 666 | `json_stringify` | 12 | 10.2s |  |
| 667 | `json_stringify_function` | 12 | 10.0s |  |
| 668 | `json_stringify_order` | 1 | 9.9s |  |
| 669 | `json_version_gated` | 1 | 9.9s |  |
| 670 | `key_input_80percent` | 1812 | 33.4s |  |
| 671 | `key_input_location` | 126 | 10.1s |  |
| 672 | `key_input_numpad` | 384 | 9.9s |  |
| 673 | `large_preload_from_bytes` | 51 | 14.0s |  |
| 674 | `large_preload_from_url` | 27 | 12.4s |  |
| 675 | `large_preload_image_from_bytes` | 25 | 13.1s |  |
| 676 | `lazyinit` | 17 | 9.9s |  |
| 677 | `lessequals` | 512 | 14.4s |  |
| 678 | `lessthan` | 512 | 14.4s |  |
| 679 | `loader_bitmap_transparency` | 14 | 10.1s |  |
| 680 | `loader_bytes_unknown_content` | 14 | 10.2s |  |
| 681 | `loader_child_getdefinition` | 5 | 10.3s |  |
| 682 | `loader_duplicate_class` | 48 | 12.4s |  |
| 683 | `loader_duplicate_coerce` | 3 | 10.2s |  |
| 684 | `loader_duplicate_coerce_new_domain` | 4 | 10.1s |  |
| 685 | `loader_error_in_root_ctor` | 4 | 10.3s |  |
| 686 | `loader_events` | 92 | 40.3s |  |
| 687 | `loader_image` | 8 | 10.9s |  |
| 688 | `loader_jpegxr` | 2 | 33.6s |  |
| 689 | `loader_jpegxr_alpha` | 1 | 33.3s |  |
| 690 | `loader_loadbytes_events` | 30 | 10.9s |  |
| 691 | `loader_loadbytes_invalid_png` | 4 | 10.2s |  |
| 692 | `loader_loadbytes_url` | 12 | 10.2s |  |
| 693 | `loader_loaderurl` | 6 | 10.6s |  |
| 694 | `loader_method` | 85 | 10.1s |  |
| 695 | `loader_noninteractive_try_click_root` | 5 | 33.7s |  |
| 696 | `loader_reuse` | 38 | 10.3s |  |
| 697 | `loader_try_click_root` | 16 | 10.3s |  |
| 698 | `loader_unknown_content` | 24 | 10.2s |  |
| 699 | `loader_unloadandstop_subclass` | 1 | 10.0s |  |
| 700 | `loader_visibility_interactive` | 1 | 10.1s |  |
| 701 | `loaderinfo_child_progress` | 9 | 10.6s |  |
| 702 | `loaderinfo_events` | 7 | 9.9s |  |
| 703 | `loaderinfo_loadurl` | 12 | 9.9s |  |
| 704 | `loaderinfo_more` | 6 | 30.5s |  |
| 705 | `loaderinfo_properties` | 18 | 25.7s |  |
| 706 | `loaderinfo_properties_not_loaded` | 23 | 7.7s |  |
| 707 | `loaderinfo_quine` | 1005 | 7.6s |  |
| 708 | `loaderinfo_root` | 10 | 7.5s |  |
| 709 | `loaderinfo_root_allows` | 2 | 7.2s |  |
| 710 | `loaderinfo_root_progress` | 7 | 7.5s |  |
| 711 | `loaderinfo_root_progress_goto` | 10 | 7.2s |  |
| 712 | `local_connection_allow_networking` | 30 | 7.1s |  |
| 713 | `local_connection_allow_networking__internal` | 30 | 2.5s |  |
| 714 | `local_connection_allow_networking__none` | 30 | 18.9s |  |
| 715 | `localconnection` | 890 | 7.6s |  |
| 716 | `localconnection_send` | 4 | 7.0s |  |
| 717 | `lshift` | 1058 | 7.2s |  |
| 718 | `mask_reapply` | 1 | 23.7s |  |
| 719 | `math` | 497 | 7.3s |  |
| 720 | `matrix` | 338 | 7.1s |  |
| 721 | `matrix3d` | 57 | 23.9s |  |
| 722 | `matrix3d_append` | 16 | 7.0s |  |
| 723 | `matrix3d_append_prepend_scale` | 86 | 6.9s |  |
| 724 | `matrix3d_append_prepend_translation` | 42 | 6.8s |  |
| 725 | `matrix3d_append_rotation` | 23 | 6.6s |  |
| 726 | `matrix3d_compose` | 34 | 6.8s |  |
| 727 | `matrix3d_constructor_clone` | 15 | 6.7s |  |
| 728 | `matrix3d_copy_column` | 83 | 6.8s |  |
| 729 | `matrix3d_copy_from` | 19 | 6.8s |  |
| 730 | `matrix3d_copy_raw_data_from` | 55 | 2.7s |  |
| 731 | `matrix3d_copy_raw_data_to` | 38 | 6.8s |  |
| 732 | `matrix3d_copy_row` | 83 | 6.8s |  |
| 733 | `matrix3d_copy_to_matrix3d` | 19 | 6.8s |  |
| 734 | `matrix3d_determinant` | 182 | 6.9s |  |
| 735 | `matrix3d_interpolate` | 21 | 7.0s |  |
| 736 | `matrix3d_invert` | 18 | 7.1s |  |
| 737 | `matrix3d_position` | 19 | 6.8s |  |
| 738 | `matrix3d_precision` | 28 | 6.8s |  |
| 739 | `matrix3d_prepend` | 16 | 7.0s |  |
| 740 | `matrix3d_raw_data` | 33 | 7.1s |  |
| 741 | `matrix3d_recompose_edge_cases` | 198 | 6.9s |  |
| 742 | `matrix3d_transform_vector` | 52 | 7.0s |  |
| 743 | `matrix3d_transpose` | 5 | 7.0s |  |
| 744 | `method_association` | 5 | 7.1s |  |
| 745 | `method_without_body` | 3 | 24.5s |  |
| 746 | `missing_external_interface` | 10 | 7.1s |  |
| 747 | `modulo` | 1058 | 7.1s |  |
| 748 | `morph_shape` | 2 | 24.4s |  |
| 749 | `mouse_children` | 192 | 24.3s |  |
| 750 | `mouse_click_events` | 90 | 26.3s |  |
| 751 | `mouse_double_click_events` | 188 | 7.4s |  |
| 752 | `mouse_empty_parent` | 4 | 7.3s |  |
| 753 | `mouse_over_while_dragging` | 3 | 25.9s |  |
| 754 | `mouse_pick_avm1_root` | 2 | 26.7s |  |
| 755 | `mouse_pick_button_mode` | 2 | 7.4s |  |
| 756 | `mouse_pick_dobj_mask` | 4 | 26.9s |  |
| 757 | `mouse_pick_loader_avm1` | 42 | 7.8s |  |
| 758 | `mouse_pick_masking` | 7 | 26.0s |  |
| 759 | `mouse_pick_non_interactive_bitmap_mask` | 4 | 26.3s |  |
| 760 | `mouse_pick_non_interactive_dobj_mask` | 3 | 7.5s |  |
| 761 | `mouse_pick_scroll_rect` | 27 | 26.2s |  |
| 762 | `mouse_pick_scroll_rect_button` | 5 | 7.5s |  |
| 763 | `mouse_pick_scroll_rect_loader` | 5 | 7.8s |  |
| 764 | `mouse_pick_text` | 8 | 7.6s |  |
| 765 | `mouse_sibling` | 8 | 7.4s |  |
| 766 | `mouse_wheel_events` | 36 | 26.9s |  |
| 767 | `mouseevent_constr` | 66 | 7.5s |  |
| 768 | `mouseevent_stagexy` | 35 | 7.4s |  |
| 769 | `mouseevent_valueof_tostring` | 28 | 7.3s |  |
| 770 | `movieclip_addframescript` | 3 | 25.8s |  |
| 771 | `movieclip_addframescript_error` | 9 | 7.3s |  |
| 772 | `movieclip_child_property` | 16 | 7.4s |  |
| 773 | `movieclip_constr` | 21 | 7.4s |  |
| 774 | `movieclip_currentlabels` | 17 | 26.1s |  |
| 775 | `movieclip_currentlabels_dupes1` | 46 | 26.3s |  |
| 776 | `movieclip_currentlabels_dupes2` | 30 | 7.5s |  |
| 777 | `movieclip_currentlabels_dupes3` | 67 | 7.4s |  |
| 778 | `movieclip_currentscene` | 12 | 26.1s |  |
| 779 | `movieclip_dispatchevent` | 430 | 7.5s |  |
| 780 | `movieclip_dispatchevent_cancel` | 102 | 7.6s |  |
| 781 | `movieclip_dispatchevent_handlerorder` | 251 | 7.5s |  |
| 782 | `movieclip_dispatchevent_selfadd` | 80 | 7.5s |  |
| 783 | `movieclip_dispatchevent_target` | 899 | 7.6s |  |
| 784 | `movieclip_displayevents` | 96 | 26.4s |  |
| 785 | `movieclip_displayevents_clickgoto` | 676 | 27.0s |  |
| 786 | `movieclip_displayevents_clickgoto2` | 2001 | 8.1s |  |
| 787 | `movieclip_displayevents_clickplay` | 575 | 7.7s |  |
| 788 | `movieclip_displayevents_clicksymbol` | 562 | 7.7s |  |
| 789 | `movieclip_displayevents_constructframegoto` | 140 | 7.7s |  |
| 790 | `movieclip_displayevents_constructframeplay` | 50 | 7.7s |  |
| 791 | `movieclip_displayevents_constructframesymbol` | 144 | 7.6s |  |
| 792 | `movieclip_displayevents_dblhandler` | 21 | 7.4s |  |
| 793 | `movieclip_displayevents_enterframegoto` | 149 | 7.8s |  |
| 794 | `movieclip_displayevents_enterframeplay` | 48 | 7.6s |  |
| 795 | `movieclip_displayevents_enterframesymbol` | 149 | 26.5s |  |
| 796 | `movieclip_displayevents_exitframegoto` | 106 | 33.9s |  |
| 797 | `movieclip_displayevents_exitframeplay` | 44 | 10.3s |  |
| 798 | `movieclip_displayevents_exitframesymbol` | 135 | 33.8s |  |
| 799 | `movieclip_displayevents_looping` | 63 | 34.0s |  |
| 800 | `movieclip_displayevents_stopped` | 113 | 33.9s |  |
| 801 | `movieclip_displayevents_swap` | 96 | 10.3s |  |
| 802 | `movieclip_displayevents_timeline` | 128 | 34.2s |  |
| 803 | `movieclip_drawrect` | 54 | 10.2s |  |
| 804 | `movieclip_frameconstruct_skipped` | 9 | 10.4s |  |
| 805 | `movieclip_goto_during_frame_script` | 15 | 10.3s |  |
| 806 | `movieclip_goto_overwrite` | 14 | 33.4s |  |
| 807 | `movieclip_goto_scene_last_frame_int` | 1 | 33.4s |  |
| 808 | `movieclip_goto_scene_last_frame_label` | 1 | 9.8s |  |
| 809 | `movieclip_gotoandplay` | 15 | 33.4s |  |
| 810 | `movieclip_gotoandstop` | 13 | 9.9s |  |
| 811 | `movieclip_gotoandstop_children` | 4 | 10.1s |  |
| 812 | `movieclip_gotoandstop_framescripts1` | 4 | 10.0s |  |
| 813 | `movieclip_gotoandstop_framescripts2` | 4 | 3.8s |  |
| 814 | `movieclip_gotoandstop_framescripts_self` | 7 | 33.1s |  |
| 815 | `movieclip_gotoandstop_queueing` | 12 | 10.1s |  |
| 816 | `movieclip_hittest` | 67 | 10.2s |  |
| 817 | `movieclip_next_frame` | 2 | 9.9s |  |
| 818 | `movieclip_next_scene` | 6 | 10.0s |  |
| 819 | `movieclip_play` | 3 | 9.8s |  |
| 820 | `movieclip_prev_frame` | 3 | 9.7s |  |
| 821 | `movieclip_prev_scene` | 7 | 10.0s |  |
| 822 | `movieclip_properties` | 79 | 33.8s |  |
| 823 | `movieclip_queued_noop_goto_swf10` | 9 | 10.0s |  |
| 824 | `movieclip_queued_noop_goto_swf9` | 7 | 1.6s |  |
| 825 | `movieclip_scenes` | 11 | 9.9s |  |
| 826 | `movieclip_soundtransform` | 831 | 36.3s |  |
| 827 | `movieclip_stop` | 1 | 9.9s |  |
| 828 | `movieclip_super_is_symbol` | 20 | 10.2s |  |
| 829 | `movieclip_symbol_constr` | 8 | 10.1s |  |
| 830 | `movieclip_text_mousedown` | 1 | 10.0s |  |
| 831 | `movieclip_willtrigger` | 5 | 10.1s |  |
| 832 | `multiply` | 1058 | 21.6s |  |
| 833 | `namespace_constr` | 253 | 10.3s |  |
| 834 | `namespace_constr_args` | 1 | 9.9s |  |
| 835 | `namespace_enumeration_order` | 7 | 33.2s |  |
| 836 | `nan_scale` | 9 | 10.0s |  |
| 837 | `native_menu_basic` | 19 | 12.7s |  |
| 838 | `navigateToURL_target_normalize` | 107 | 36.3s |  |
| 839 | `negate` | 30 | 9.9s |  |
| 840 | `negative_volume_panned` | 0 | 32.0s |  |
| 841 | `nested_iteration` | 11 | 10.0s |  |
| 842 | `net_getClassByAlias` | 3 | 7.0s |  |
| 843 | `net_navigateToURL` | 57 | 25.9s |  |
| 844 | `net_stream_play_options` | 6 | 7.1s |  |
| 845 | `netconnection_call_with_responder` | 6 | 24.6s |  |
| 846 | `netconnection_close` | 55 | 7.9s |  |
| 847 | `netconnection_properties` | 78 | 7.9s |  |
| 848 | `netconnection_send_remote` | 50 | 8.2s |  |
| 849 | `netconnection_serialize_arrays` | 6 | 7.6s |  |
| 850 | `netfilterevent` | 10 | 7.4s |  |
| 851 | `netstream_client` | 10 | 7.6s |  |
| 852 | `netstream_connect` | 7 | 7.5s |  |
| 853 | `netstream_flv_date` | 4 | 7.7s |  |
| 854 | `netstream_play_flv` | 16 | 25.4s |  |
| 855 | `netstream_play_stop_replay` | 11 | 25.0s |  |
| 856 | `netstream_seek_flv` | 49 | 24.5s |  |
| 857 | `newactivation_in_script_init` | 3 | 7.4s |  |
| 858 | `newclass_mismatched` | 4 | 7.4s |  |
| 859 | `newclass_twice` | 3 | 7.4s |  |
| 860 | `nonconflicting_declarations` | 0 | 7.4s |  |
| 861 | `null_void_types` | 8 | 7.3s |  |
| 862 | `number_autoconv` | 21 | 7.3s |  |
| 863 | `number_autoconv_amf` | 132 | 7.5s |  |
| 864 | `number_autoconv_array_sort_32bit` | 1 | 7.5s |  |
| 865 | `number_constr` | 58 | 7.7s |  |
| 866 | `number_convert_edge_cases` | 180 | 24.8s |  |
| 867 | `number_to_string` | 353 | 7.8s |  |
| 868 | `number_toexponential` | 378 | 7.5s |  |
| 869 | `number_toexponential2` | 35 | 7.5s |  |
| 870 | `number_tofixed` | 378 | 7.4s |  |
| 871 | `number_toprecision` | 350 | 7.7s |  |
| 872 | `number_tostring` | 1050 | 7.6s |  |
| 873 | `obfuscated_class_names` | 3 | 7.5s |  |
| 874 | `object_enumeration` | 10 | 7.4s |  |
| 875 | `object_prototype` | 4 | 7.5s |  |
| 876 | `object_to_locale_string` | 2 | 7.3s |  |
| 877 | `object_to_string` | 2 | 2.8s |  |
| 878 | `object_value_of` | 2 | 2.8s |  |
| 879 | `op_coerce` | 54 | 7.3s |  |
| 880 | `op_coerce_x` | 54 | 7.3s |  |
| 881 | `op_escxattr` | 2 | 7.3s |  |
| 882 | `op_escxelem` | 2 | 7.3s |  |
| 883 | `op_lookupswitch` | 4 | 7.4s |  |
| 884 | `optimize_coerce` | 1 | 7.3s |  |
| 885 | `orphan_movie_complex` | 80 | 8.1s |  |
| 886 | `orphan_movie_reorder` | 111 | 25.5s |  |
| 887 | `orphan_removeobject` | 636 | 26.3s |  |
| 888 | `package_namespace` | 7 | 7.8s |  |
| 889 | `param_default_value_has_zero_cpool_index` | 1 | 7.7s |  |
| 890 | `parent_early_access_child` | 16 | 25.5s |  |
| 891 | `parse_float` | 81 | 7.6s |  |
| 892 | `parse_float_swf10` | 81 | 7.5s |  |
| 893 | `parse_int` | 135 | 7.9s |  |
| 894 | `perspective_projection` | 1443 | 26.0s |  |
| 895 | `perspective_projection_basic` | 40 | 7.7s |  |
| 896 | `perspective_projection_center` | 34 | 7.9s |  |
| 897 | `pixelbender_ceil` | 77 | 7.4s |  |
| 898 | `pixelbender_conditional` | 138 | 7.7s |  |
| 899 | `pixelbender_conversions` | 270 | 8.1s |  |
| 900 | `pixelbender_dithering` | 8 | 30.9s |  |
| 901 | `pixelbender_div` | 36 | 7.9s |  |
| 902 | `pixelbender_effect_BlurredFocus` | 0 | 33.3s |  |
| 903 | `pixelbender_effect_glassDisplace` | 0 | 13.1s |  |
| 904 | `pixelbender_effect_glassDisplace_shaderfilter` | 4 | 29.9s |  |
| 905 | `pixelbender_effect_smudge` | 0 | 10.8s |  |
| 906 | `pixelbender_effect_tintype` | 0 | 10.3s |  |
| 907 | `pixelbender_effect_twirl` | 0 | 11.6s |  |
| 908 | `pixelbender_eof` | 7 | 8.1s |  |
| 909 | `pixelbender_images` | 0 | 9.6s |  |
| 910 | `pixelbender_input` | 103 | 27.8s |  |
| 911 | `pixelbender_logicalnot` | 20 | 7.6s |  |
| 912 | `pixelbender_malformed_data` | 190 | 25.1s |  |
| 913 | `pixelbender_multiple_out_params` | 1 | 7.4s |  |
| 914 | `pixelbender_no_out_param` | 6 | 7.1s |  |
| 915 | `pixelbender_ordered_dither` | 16 | 24.7s |  |
| 916 | `pixelbender_outputs` | 13 | 7.6s |  |
| 917 | `pixelbender_padding_bytes` | 22 | 7.6s |  |
| 918 | `pixelbender_param_qualifier` | 512 | 7.7s |  |
| 919 | `pixelbender_parameters` | 1563 | 8.0s |  |
| 920 | `pixelbender_parameters_bool` | 240 | 7.8s |  |
| 921 | `pixelbender_parameters_int_vs_bool` | 54 | 7.7s |  |
| 922 | `pixelbender_parse_errors` | 6 | 7.5s |  |
| 923 | `pixelbender_rsqrt` | 24 | 7.6s |  |
| 924 | `pixelbender_select_kinds` | 8 | 7.4s |  |
| 925 | `pixelbender_shaderdata` | 49 | 7.4s |  |
| 926 | `pixelbender_shaderdata_setter` | 99 | 7.7s |  |
| 927 | `pixelbender_shaderjob_output_channels` | 16 | 24.3s |  |
| 928 | `pixelbender_sign` | 60 | 7.5s |  |
| 929 | `pixelbender_vector_output` | 11 | 7.4s |  |
| 930 | `place_and_lookup/swf10` | 33 | 7.2s |  |
| 931 | `place_and_lookup/swf9` | 33 | 1.3s |  |
| 932 | `place_multiple` | 17 | 7.4s |  |
| 933 | `place_object_replace` | 9 | 29.1s |  |
| 934 | `place_object_replace_2` | 24 | 29.1s |  |
| 935 | `place_object_same_depth_frame` | 1 | 8.4s |  |
| 936 | `point` | 132 | 8.9s |  |
| 937 | `primitive_edge_cases` | 1 | 28.8s |  |
| 938 | `primitive_keys` | 54 | 8.2s |  |
| 939 | `primitive_toString` | 277 | 8.5s |  |
| 940 | `primitive_valueOf` | 285 | 8.2s |  |
| 941 | `print_job_options` | 3 | 8.3s |  |
| 942 | `property_is_enumerable` | 114 | 9.2s |  |
| 943 | `property_is_enumerable_reset` | 23 | 8.3s |  |
| 944 | `property_priority` | 22 | 8.6s |  |
| 945 | `property_priority_chained` | 4 | 8.2s |  |
| 946 | `property_priority_definition_names_order` | 2 | 8.5s |  |
| 947 | `property_priority_three_level` | 6 | 8.4s |  |
| 948 | `propertyisenumerable_namespaces` | 6 | 8.2s |  |
| 949 | `prototype_set_null` | 7 | 8.2s |  |
| 950 | `proxy_callproperty` | 24 | 8.3s |  |
| 951 | `proxy_deleteproperty` | 64 | 8.4s |  |
| 952 | `proxy_enumeration` | 34 | 8.3s |  |
| 953 | `proxy_getproperty` | 77 | 8.3s |  |
| 954 | `proxy_hasownproperty` | 8 | 8.2s |  |
| 955 | `proxy_hasproperty` | 32 | 8.4s |  |
| 956 | `proxy_not_overridden` | 54 | 8.3s |  |
| 957 | `proxy_serialize` | 9 | 8.3s |  |
| 958 | `proxy_setproperty` | 42 | 8.2s |  |
| 959 | `qname_as_lazy_name_attribute_multiname` | 1 | 8.1s |  |
| 960 | `qname_constr` | 32 | 8.3s |  |
| 961 | `qname_constr_namespace` | 24 | 8.2s |  |
| 962 | `qname_enumeration` | 9 | 8.2s |  |
| 963 | `qname_indexing` | 23 | 8.3s |  |
| 964 | `qname_tostring` | 25 | 8.3s |  |
| 965 | `qname_valueof` | 29 | 8.3s |  |
| 966 | `rectangle` | 1094 | 8.9s |  |
| 967 | `regexp_constr` | 148 | 8.5s |  |
| 968 | `regexp_exec` | 19 | 8.3s |  |
| 969 | `regexp_extended` | 47 | 8.2s |  |
| 970 | `regexp_multiargs` | 1 | 8.1s |  |
| 971 | `regexp_test` | 27 | 8.2s |  |
| 972 | `regexp_toString` | 10 | 8.3s |  |
| 973 | `register_script_refresh` | 35 | 29.3s |  |
| 974 | `remove_child_clear_field` | 88 | 8.5s |  |
| 975 | `remove_dobj` | 3 | 8.2s |  |
| 976 | `resolve_order` | 4 | 8.4s |  |
| 977 | `responder_null_callbacks` | 1 | 28.7s |  |
| 978 | `rng` | 1 | 9.6s |  |
| 979 | `rootless` | 42 | 9.0s |  |
| 980 | `rshift` | 1058 | 17.7s |  |
| 981 | `rtqname_not_namespace` | 12 | 8.7s |  |
| 982 | `sandbox_type_inherited` | 2 | 9.2s |  |
| 983 | `sandbox_type_local_file` | 1 | 8.3s |  |
| 984 | `sandbox_type_local_network` | 1 | 8.7s |  |
| 985 | `scene_constr` | 8 | 8.7s |  |
| 986 | `scope_optimizations` | 4 | 8.5s |  |
| 987 | `scopes_dont_cache/order-1` | 1 | 28.3s |  |
| 988 | `scopes_dont_cache/order-2` | 1 | 1.2s |  |
| 989 | `security_domain_current` | 2 | 8.5s |  |
| 990 | `selection` | 239 | 10.1s |  |
| 991 | `selection_onsetfocus_mixed_avm` | 5 | 29.4s |  |
| 992 | `set_local_0` | 31 | 8.6s |  |
| 993 | `set_property_is_enumerable` | 85 | 9.5s |  |
| 994 | `shaderparameter_value` | 4 | 9.1s |  |
| 995 | `shape_drawrect` | 54 | 8.8s |  |
| 996 | `shared_object_get_local_error` | 21 | 8.8s |  |
| 997 | `shared_object_no_root` | 3 | 8.4s |  |
| 998 | `simplebutton_added_to_stage` | 45 | 29.0s |  |
| 999 | `simplebutton_childevents` | 86 | 29.4s |  |
| 1000 | `simplebutton_childevents_nested` | 54 | 9.6s |  |
| 1001 | `simplebutton_childevents_sprite` | 13 | 8.8s |  |
| 1002 | `simplebutton_childprops` | 144 | 8.8s |  |
| 1003 | `simplebutton_childshuffle` | 23 | 8.5s |  |
| 1004 | `simplebutton_constr` | 36 | 9.2s |  |
| 1005 | `simplebutton_constr_childevents` | 48 | 8.9s |  |
| 1006 | `simplebutton_constr_params` | 42 | 8.7s |  |
| 1007 | `simplebutton_mouseenabled` | 26 | 8.9s |  |
| 1008 | `simplebutton_multi_children` | 19 | 9.1s |  |
| 1009 | `simplebutton_soundtransform` | 887 | 31.2s |  |
| 1010 | `simplebutton_structure` | 27 | 9.0s |  |
| 1011 | `simplebutton_symbolclass` | 68 | 9.1s |  |
| 1012 | `slot_disp_id_shared_numbering` | 1 | 28.4s |  |
| 1013 | `slots_force_autoassigned` | 1 | 8.5s |  |
| 1014 | `socket_after_disconnect` | 1 | 8.7s |  |
| 1015 | `socket_close` | 2 | 27.0s |  |
| 1016 | `socket_connect` | 4 | 8.1s |  |
| 1017 | `socket_errors` | 56 | 8.5s |  |
| 1018 | `socket_read_big` | 48 | 8.2s |  |
| 1019 | `socket_read_little` | 48 | 3.0s |  |
| 1020 | `socket_read_write_object` | 8 | 8.1s |  |
| 1021 | `socket_write_big` | 15 | 8.2s |  |
| 1022 | `socket_write_little` | 14 | 8.1s |  |
| 1023 | `sound_constructor_with_args` | 6 | 8.3s |  |
| 1024 | `sound_embeddedprops` | 26 | 8.3s |  |
| 1025 | `sound_load_multiple` | 19 | 9.6s |  |
| 1026 | `sound_play` | 19 | 8.4s |  |
| 1027 | `sound_rootless` | 7 | 8.2s |  |
| 1028 | `sound_valueof` | 33 | 8.2s |  |
| 1029 | `soundchannel_position_after_end` | 6 | 25.8s |  |
| 1030 | `soundchannel_soundtransform` | 835 | 28.9s |  |
| 1031 | `soundchannel_soundtransform_exists` | 5 | 26.8s |  |
| 1032 | `soundchannel_stop` | 8 | 27.2s |  |
| 1033 | `soundmixer_buffertime` | 5 | 8.1s |  |
| 1034 | `soundmixer_soundtransform` | 900 | 10.1s |  |
| 1035 | `soundmixer_stopall` | 6 | 27.0s |  |
| 1036 | `soundtransform` | 442 | 12.7s |  |
| 1037 | `space_justifier_clone` | 12 | 8.1s |  |
| 1038 | `sprite_with_frames` | 0 | 32.8s |  |
| 1039 | `stage3d_agal_cross_product` | 0 | 29.9s |  |
| 1040 | `stage3d_agal_upload_errors` | 66 | 32.0s |  |
| 1041 | `stage3d_bitmap` | 0 | 32.3s |  |
| 1042 | `stage3d_blend` | 81 | 30.7s |  |
| 1043 | `stage3d_context3d_string_args` | 158 | 9.4s |  |
| 1044 | `stage3d_errors` | 7 | 8.2s |  |
| 1045 | `stage3d_errors_atf` | 3 | 9.7s |  |
| 1046 | `stage3d_errors_swf_29` | 6 | 8.3s |  |
| 1047 | `stage3d_float1_index` | 0 | 29.2s |  |
| 1048 | `stage3d_fractal` | 0 | 31.3s |  |
| 1049 | `stage3d_ignore_sampler_override` | 0 | 29.8s |  |
| 1050 | `stage3d_missing_vertex_stream` | 37 | 8.6s |  |
| 1051 | `stage3d_multistage_triangle` | 3 | 10.9s |  |
| 1052 | `stage3d_program_constants_bytearray_be` | 0 | 31.3s |  |
| 1053 | `stage3d_program_constants_bytearray_le` | 0 | 11.1s |  |
| 1054 | `stage3d_program_constants_invalid_input` | 21 | 8.9s |  |
| 1055 | `stage3d_raytrace` | 0 | 35.2s |  |
| 1056 | `stage3d_rotating_cube` | 0 | 11.2s |  |
| 1057 | `stage3d_sampler` | 0 | 10.2s |  |
| 1058 | `stage3d_sampler_partial_upload` | 0 | 9.7s |  |
| 1059 | `stage3d_stencil` | 0 | 33.2s |  |
| 1060 | `stage3d_texture` | 0 | 34.0s |  |
| 1061 | `stage3d_texture_bytearray` | 0 | 11.1s |  |
| 1062 | `stage3d_texture_bytearray_compressed_alpha` | 0 | 10.2s |  |
| 1063 | `stage3d_texture_bytearray_compressed_raw_alpha` | 0 | 11.1s |  |
| 1064 | `stage3d_triangle` | 0 | 9.7s |  |
| 1065 | `stage3d_triangle_bytes4` | 0 | 9.7s |  |
| 1066 | `stage3d_triangle_float1` | 0 | 9.8s |  |
| 1067 | `stage3d_triangle_index_upload` | 0 | 9.7s |  |
| 1068 | `stage3d_x_y` | 22 | 7.3s |  |
| 1069 | `stage_access` | 10 | 7.3s |  |
| 1070 | `stage_display_state` | 6 | 7.2s |  |
| 1071 | `stage_displayobject_properties` | 24 | 7.2s |  |
| 1072 | `stage_domain_getQualifiedDefinitionNames` | 5 | 7.2s |  |
| 1073 | `stage_framerate_nan` | 7 | 25.5s |  |
| 1074 | `stage_framerate_negative` | 6 | 7.1s |  |
| 1075 | `stage_framerate_zero` | 6 | 7.2s |  |
| 1076 | `stage_invalidate` | 38 | 7.4s |  |
| 1077 | `stage_loaderinfo_properties` | 24 | 26.0s |  |
| 1078 | `stage_mousechildren` | 2 | 7.2s |  |
| 1079 | `stage_mouseenabled` | 15 | 7.2s |  |
| 1080 | `stage_overriden_setters` | 31 | 7.3s |  |
| 1081 | `stage_properties` | 30 | 7.2s |  |
| 1082 | `stage_properties2` | 213 | 7.4s |  |
| 1083 | `stage_scale_factor` | 12 | 29.8s |  |
| 1084 | `stage_stage3Ds_vector` | 1 | 7.1s |  |
| 1085 | `static_length` | 24 | 7.3s |  |
| 1086 | `static_text` | 3 | 7.3s |  |
| 1087 | `static_var_with_this_in_ctor` | 2 | 7.2s |  |
| 1088 | `statictext_text` | 8 | 7.3s |  |
| 1089 | `stored_properties` | 11 | 7.2s |  |
| 1090 | `strict_equality` | 34 | 7.2s |  |
| 1091 | `string_call` | 13 | 7.2s |  |
| 1092 | `string_case` | 23 | 7.2s |  |
| 1093 | `string_char_at` | 27 | 7.2s |  |
| 1094 | `string_char_code_at` | 28 | 7.1s |  |
| 1095 | `string_concat_fromcharcode` | 37 | 7.2s |  |
| 1096 | `string_constr` | 25 | 7.2s |  |
| 1097 | `string_indexof_lastindexof` | 87 | 7.3s |  |
| 1098 | `string_length` | 16 | 7.2s |  |
| 1099 | `string_locale_compare` | 39 | 7.5s |  |
| 1100 | `string_match` | 51 | 7.5s |  |
| 1101 | `string_relational_compare` | 4 | 7.2s |  |
| 1102 | `string_replace` | 51 | 32.6s |  |
| 1103 | `string_search` | 41 | 27.1s |  |
| 1104 | `string_slice_substr_substring` | 170 | 8.2s |  |
| 1105 | `string_split` | 29 | 7.5s |  |
| 1106 | `string_substr_negative` | 21 | 7.4s |  |
| 1107 | `string_substr_weird` | 182 | 7.3s |  |
| 1108 | `stylesheet` | 221 | 8.0s |  |
| 1109 | `stylesheet_parse_color` | 69 | 7.3s |  |
| 1110 | `stylesheet_transform` | 307 | 7.5s |  |
| 1111 | `sub_super_same_field` | 12 | 2.5s |  |
| 1112 | `subclass_superclass_linked_symbol` | 4 | 7.8s |  |
| 1113 | `subtract` | 1058 | 15.1s |  |
| 1114 | `super_get_call` | 12 | 7.3s |  |
| 1115 | `supercall_two_classobjects` | 2 | 7.3s |  |
| 1116 | `supercalls_coerce` | 8 | 7.4s |  |
| 1117 | `supercalls_weird` | 2 | 7.3s |  |
| 1118 | `superinterface_call` | 20 | 7.6s |  |
| 1119 | `superinterface_instanceof` | 18 | 7.6s |  |
| 1120 | `swf8` | 1 | 7.6s |  |
| 1121 | `swf_10_queued_goto_scripts_construct` | 52 | 27.6s |  |
| 1122 | `swf_9_goto_in_construct_frame` | 19 | 7.8s |  |
| 1123 | `swf_9_goto_in_enter_frame` | 17 | 7.5s |  |
| 1124 | `swf_9_goto_in_enter_frame_handler` | 19 | 7.5s |  |
| 1125 | `swf_9_goto_in_enter_frame_simple` | 15 | 7.5s |  |
| 1126 | `swf_9_goto_in_exit_frame_handler` | 19 | 1.2s |  |
| 1127 | `swf_9_goto_in_removed_from_stage_handler` | 19 | 7.3s |  |
| 1128 | `swf_9_queued_goto_scripts` | 6 | 26.6s |  |
| 1129 | `swf_9_queued_goto_scripts_construct` | 28 | 1.2s |  |
| 1130 | `swf_9_versioning` | 2 | 8.0s |  |
| 1131 | `swf_wrong_frame_count` | 38 | 8.3s |  |
| 1132 | `swf_wrong_frame_count_isplaying` | 22 | 7.9s |  |
| 1133 | `symbol_class_binary_data` | 8 | 7.8s |  |
| 1134 | `symbol_class_conflict` | 4 | 32.6s |  |
| 1135 | `symbol_class_root_not_zero` | 1 | 7.7s |  |
| 1136 | `symbolclass_invalid_utf8` | 2 | 7.8s |  |
| 1137 | `system_exit` | 3 | 7.7s |  |
| 1138 | `system_setclipboard_null` | 1 | 7.7s |  |
| 1139 | `tab_ordering_arrows` | 998 | 28.9s |  |
| 1140 | `tab_ordering_automatic_advanced` | 184 | 8.2s |  |
| 1141 | `tab_ordering_automatic_basic` | 45 | 7.6s |  |
| 1142 | `tab_ordering_children` | 116 | 7.7s |  |
| 1143 | `tab_ordering_custom_basic` | 34 | 30.6s |  |
| 1144 | `tab_ordering_properties` | 732 | 7.6s |  |
| 1145 | `tab_ordering_stage_tab_children` | 32 | 7.2s |  |
| 1146 | `tab_ordering_stage_tab_children_remove_root` | 5 | 7.1s |  |
| 1147 | `tab_ordering_tabbable` | 47 | 7.2s |  |
| 1148 | `tabstop_properties` | 105 | 25.5s |  |
| 1149 | `text_element_basic` | 34 | 7.2s |  |
| 1150 | `text_engine_fontdescription` | 27 | 7.3s |  |
| 1151 | `text_engine_groupelement` | 64 | 7.8s |  |
| 1152 | `text_run` | 7 | 7.0s |  |
| 1153 | `textblock_createline_errors` | 23 | 7.3s |  |
| 1154 | `textblock_createline_fte` | 9 | 25.4s |  |
| 1155 | `textblock_properties` | 118 | 7.5s |  |
| 1156 | `textblock_recreate_text_line_width` | 5 | 7.4s |  |
| 1157 | `textblock_releaselines` | 752 | 8.4s |  |
| 1158 | `textbox_click` | 37 | 25.7s |  |
| 1159 | `textfield_default_text_format_null` | 20 | 7.2s |  |
| 1160 | `textfield_event` | 66 | 7.4s |  |
| 1161 | `textfield_focusin_event` | 9 | 7.1s |  |
| 1162 | `textfield_get_text_format_args` | 567 | 7.2s |  |
| 1163 | `textfield_input_dead_keys_windows` | 15 | 7.1s |  |
| 1164 | `textfield_input_events` | 25 | 19.1s |  |
| 1165 | `textfield_set_text_format_args` | 904 | 7.3s |  |
| 1166 | `textfield_unload` | 39 | 25.4s |  |
| 1167 | `textformat` | 1134 | 7.2s |  |
| 1168 | `textformat_display` | 14 | 7.1s |  |
| 1169 | `textformat_font_max_length` | 4 | 7.1s |  |
| 1170 | `textjustifier_locale` | 132 | 7.3s |  |
| 1171 | `textline_atom_index_at_char_index` | 40 | 7.8s |  |
| 1172 | `textline_has_tabs` | 47 | 7.2s |  |
| 1173 | `textline_inapplicable_properties` | 10 | 7.1s |  |
| 1174 | `textline_metrics` | 20 | 7.2s |  |
| 1175 | `textline_name` | 1 | 7.0s |  |
| 1176 | `textline_raw_text_length` | 30 | 7.1s |  |
| 1177 | `textline_splitting_basic` | 76 | 7.3s |  |
| 1178 | `textline_throwerror` | 30 | 7.1s |  |
| 1179 | `textline_validity` | 162 | 7.2s |  |
| 1180 | `throw` | 3 | 7.1s |  |
| 1181 | `timeline_scripts` | 3 | 25.4s |  |
| 1182 | `timer` | 90 | 8.1s |  |
| 1183 | `timer_checks_per_frame` | 6 | 7.6s |  |
| 1184 | `timer_events` | 3 | 7.2s |  |
| 1185 | `timer_finished` | 11 | 7.3s |  |
| 1186 | `timer_invalid_delay` | 30 | 7.1s |  |
| 1187 | `timer_reset` | 8 | 27.4s |  |
| 1188 | `timer_setdelay` | 5 | 22.5s |  |
| 1189 | `timer_tie_order` | 64 | 7.2s |  |
| 1190 | `timer_timeout_ids` | 11 | 6.8s |  |
| 1191 | `trace` | 12 | 6.7s |  |
| 1192 | `truthiness` | 30 | 6.7s |  |
| 1193 | `try_catch` | 11 | 6.8s |  |
| 1194 | `try_catch_typed` | 12 | 7.0s |  |
| 1195 | `typeof` | 30 | 6.9s |  |
| 1196 | `uint_constr` | 92 | 6.8s |  |
| 1197 | `uint_toexponential` | 1215 | 6.8s |  |
| 1198 | `uint_tofixed` | 1215 | 6.6s |  |
| 1199 | `uint_toprecision` | 1125 | 6.7s |  |
| 1200 | `uint_tostring` | 3375 | 6.7s |  |
| 1201 | `uncaught_error_basic` | 2 | 6.7s |  |
| 1202 | `unchecked_function` | 15 | 6.8s |  |
| 1203 | `unescape` | 28 | 6.6s |  |
| 1204 | `url_loader` | 25 | 6.7s |  |
| 1205 | `url_vars` | 27 | 6.8s |  |
| 1206 | `urlrequest` | 18 | 6.7s |  |
| 1207 | `urlstream_basic` | 5 | 6.7s |  |
| 1208 | `urshift` | 1058 | 6.6s |  |
| 1209 | `utils3d` | 7 | 6.5s |  |
| 1210 | `vector3d` | 397 | 6.8s |  |
| 1211 | `vector3d_near_equals` | 80 | 6.8s |  |
| 1212 | `vector_class` | 36 | 6.6s |  |
| 1213 | `vector_class_call` | 11 | 6.5s |  |
| 1214 | `vector_coercion` | 66 | 6.6s |  |
| 1215 | `vector_concat` | 90 | 6.7s |  |
| 1216 | `vector_constr` | 107 | 7.4s |  |
| 1217 | `vector_enumeration` | 5 | 6.7s |  |
| 1218 | `vector_every` | 92 | 6.6s |  |
| 1219 | `vector_filter` | 95 | 7.5s |  |
| 1220 | `vector_holes` | 24 | 6.7s |  |
| 1221 | `vector_indexing_cutoffs` | 18 | 6.7s |  |
| 1222 | `vector_indexof` | 302 | 9.7s |  |
| 1223 | `vector_insertat` | 270 | 6.6s |  |
| 1224 | `vector_int_access` | 4 | 6.6s |  |
| 1225 | `vector_int_delete` | 11 | 6.7s |  |
| 1226 | `vector_join` | 58 | 6.7s |  |
| 1227 | `vector_join_reentrant` | 96 | 6.6s |  |
| 1228 | `vector_lastindexof` | 302 | 6.9s |  |
| 1229 | `vector_legacy` | 10 | 7.0s |  |
| 1230 | `vector_map` | 85 | 6.7s |  |
| 1231 | `vector_object_final` | 1 | 6.9s |  |
| 1232 | `vector_object_toString` | 10 | 29.1s |  |
| 1233 | `vector_prototype_some` | 125 | 23.9s |  |
| 1234 | `vector_pushpop` | 255 | 8.6s |  |
| 1235 | `vector_reborrow_bug` | 10 | 7.2s |  |
| 1236 | `vector_removeat` | 172 | 8.1s |  |
| 1237 | `vector_reverse` | 232 | 7.9s |  |
| 1238 | `vector_shiftunshift` | 252 | 7.0s |  |
| 1239 | `vector_slice` | 331 | 8.8s |  |
| 1240 | `vector_sort` | 905 | 13.8s |  |
| 1241 | `vector_sort_arguments` | 355 | 7.3s |  |
| 1242 | `vector_splice` | 693 | 9.9s |  |
| 1243 | `vector_splice_fixed_bug_compat` | 4 | 7.1s |  |
| 1244 | `vector_tostring` | 79 | 7.4s |  |
| 1245 | `verification` | 8 | 7.1s |  |
| 1246 | `verify_abnormal_loop` | 1 | 7.2s |  |
| 1247 | `verify_dxns_without_flag` | 3 | 7.3s |  |
| 1248 | `verify_exception_target_two_jumps` | 1 | 7.2s |  |
| 1249 | `verify_exception_targets_edge_case` | 1 | 6.9s |  |
| 1250 | `verify_illegal_opcode` | 1 | 3.0s |  |
| 1251 | `verify_jump_to_middle_of_op` | 1 | 7.2s |  |
| 1252 | `verify_lookup_switch_edge_case` | 1 | 7.2s |  |
| 1253 | `verify_method_info_oob` | 1 | 1.2s |  |
| 1254 | `verify_stack` | 5 | 7.2s |  |
| 1255 | `verify_typecheck` | 4 | 7.2s |  |
| 1256 | `verify_unreachable_exception` | 2 | 7.5s |  |
| 1257 | `versioned_isplaying` | 2 | 7.6s |  |
| 1258 | `virtual_properties` | 16 | 7.8s |  |
| 1259 | `weird_number_bound_methods` | 12 | 7.5s |  |
| 1260 | `weird_superinterface_properties` | 2 | 7.5s |  |
| 1261 | `with` | 4 | 7.5s |  |
| 1262 | `worker_terminate` | 56 | 7.8s |  |
| 1263 | `wrong_arg_count` | 7 | 7.6s |  |
| 1264 | `xml_abstract_equality` | 36 | 7.3s |  |
| 1265 | `xml_advanced` | 52 | 7.3s |  |
| 1266 | `xml_appendchild` | 10 | 7.2s |  |
| 1267 | `xml_appendchild_swf_v21` | 13 | 7.7s |  |
| 1268 | `xml_as_attribute` | 9 | 7.3s |  |
| 1269 | `xml_attribute` | 35 | 7.4s |  |
| 1270 | `xml_attribute_name` | 40 | 7.2s |  |
| 1271 | `xml_basic` | 33 | 7.2s |  |
| 1272 | `xml_child` | 25 | 7.3s |  |
| 1273 | `xml_childindex` | 7 | 7.2s |  |
| 1274 | `xml_children` | 43 | 8.2s |  |
| 1275 | `xml_class_call` | 9 | 7.5s |  |
| 1276 | `xml_contains` | 197 | 7.7s |  |
| 1277 | `xml_copy` | 20 | 37.8s |  |
| 1278 | `xml_ctor_from_tostring` | 23 | 32.0s |  |
| 1279 | `xml_delete` | 114 | 9.4s |  |
| 1280 | `xml_descendants` | 83 | 9.5s |  |
| 1281 | `xml_duplicate_attribute` | 14 | 9.2s |  |
| 1282 | `xml_elements` | 6 | 9.4s |  |
| 1283 | `xml_equals_namespace_check` | 2 | 9.3s |  |
| 1284 | `xml_explicit_use_namespace` | 5 | 9.3s |  |
| 1285 | `xml_getdescendants_qname` | 21 | 9.2s |  |
| 1286 | `xml_has_property_via_in` | 26 | 9.5s |  |
| 1287 | `xml_hasownproperty` | 6 | 8.8s |  |
| 1288 | `xml_ignore_white` | 6 | 9.0s |  |
| 1289 | `xml_length` | 2 | 9.1s |  |
| 1290 | `xml_list_as_attribute` | 9 | 9.3s |  |
| 1291 | `xml_list_concat` | 20 | 9.0s |  |
| 1292 | `xml_list_ctor_errors` | 34 | 9.4s |  |
| 1293 | `xml_list_delete_clear_parent` | 6 | 9.1s |  |
| 1294 | `xml_list_enumerate` | 4 | 9.1s |  |
| 1295 | `xml_many_namespace_declarations` | 2 | 9.2s |  |
| 1296 | `xml_methods_settings` | 3 | 9.1s |  |
| 1297 | `xml_mismatched_tag` | 45 | 9.1s |  |
| 1298 | `xml_namespace` | 39 | 8.8s |  |
| 1299 | `xml_namespace_methods` | 245 | 9.1s |  |
| 1300 | `xml_namespaced_property` | 7 | 9.2s |  |
| 1301 | `xml_no_namespace` | 1 | 8.8s |  |
| 1302 | `xml_nodekind` | 3 | 9.2s |  |
| 1303 | `xml_normalize` | 35 | 9.2s |  |
| 1304 | `xml_notification_bubbling` | 361 | 8.9s |  |
| 1305 | `xml_parent` | 8 | 9.0s |  |
| 1306 | `xml_set_children` | 17 | 9.0s |  |
| 1307 | `xml_set_name` | 34 | 9.4s |  |
| 1308 | `xml_settings` | 6 | 3.5s |  |
| 1309 | `xml_simple_complex_content` | 47 | 8.9s |  |
| 1310 | `xml_socket` | 11 | 9.1s |  |
| 1311 | `xml_text` | 7 | 9.0s |  |
| 1312 | `xml_tostring` | 6 | 9.1s |  |
| 1313 | `xml_tostring_namespace` | 12 | 9.0s |  |
| 1314 | `xml_unescaping` | 23 | 9.4s |  |
| 1315 | `xml_unescaping_nul_char_ref` | 19 | 9.5s |  |
| 1316 | `xml_weird_ignores` | 54 | 9.2s |  |
| 1317 | `xml_wildcard` | 11 | 9.3s |  |
| 1318 | `xmldocument` | 254 | 9.2s |  |
| 1319 | `xmldocument_tostring` | 32 | 9.0s |  |
| 1320 | `xmlnode` | 3540 | 9.3s |  |
| 1321 | `zero_frame_clip` | 3 | 9.9s |  |

## Ruffle-Matched Tests

**33 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `amf0_date_xml_reference` | 2 | 10 | 10.2s |  |
| 2 | `array_sort_swf10_64bit` | 1 | 1 | 0.9s |  |
| 3 | `bitmapdata_generatefilterrect_offset_up` | 10 | 10 | 8.4s |  |
| 4 | `blend_transform` | 1 | 1 | 11.3s |  |
| 5 | `bounds_mode` | 6 | 6 | 11.5s |  |
| 6 | `bytearray_read_write_bytes` | 772 | 772 | 10.9s |  |
| 7 | `coerce_property` | 1 | 3 | 7.4s |  |
| 8 | `coerce_to_primitive_side_effects_with_nulls` | 4 | 4 | 7.4s |  |
| 9 | `dictionary_weak_keys` | 1 | 1 | 33.4s |  |
| 10 | `displayobject_rotation_z` | 6 | 6 | 10.7s |  |
| 11 | `displayobjectcontainer_stopallmovieclips_nonconstructed` | 15 | 15 | 26.5s |  |
| 12 | `edittext_device_transform_layout` | 20 | 20 | 7.6s |  |
| 13 | `edittext_set_text_same_after_edits` | 48 | 52 | 7.9s |  |
| 14 | `edittext_tab_stops` | 6 | 6 | 7.7s |  |
| 15 | `error_1034_debug_string` | 19 | 19 | 10.9s |  |
| 16 | `gradient_values_readback` | 12 | 12 | 10.1s |  |
| 17 | `loader_events_2` | 30 | 30 | 10.7s |  |
| 18 | `number_convert_errors` | 706 | 706 | 7.5s |  |
| 19 | `primitive_bound_methods` | 1 | 1 | 8.4s |  |
| 20 | `simplebutton_childevents_multichild` | 101 | 101 | 8.7s |  |
| 21 | `simplebutton_childevents_script_order` | 4 | 4 | 8.8s |  |
| 22 | `slot_holes_fail` | 1 | 1 | 8.3s |  |
| 23 | `slot_id_exceeds_trait_count` | 3 | 3 | 8.3s |  |
| 24 | `soundchannel_position` | 74 | 74 | 28.1s |  |
| 25 | `soundchannel_soundcomplete` | 10 | 10 | 8.5s |  |
| 26 | `sprite_dropTarget` | 15 | 15 | 8.2s |  |
| 27 | `swf_9_goto_in_added_handler` | 7 | 7 | 27.4s |  |
| 28 | `swf_9_goto_in_added_handler_order` | 13 | 13 | 7.7s |  |
| 29 | `swf_9_goto_in_added_to_stage_handler` | 7 | 7 | 7.7s |  |
| 30 | `swf_9_goto_in_frame_constructed_handler` | 4 | 5 | 1.2s |  |
| 31 | `textblock_line_changes` | 42 | 44 | 7.7s |  |
| 32 | `textblock_recreateline` | 137 | 138 | 7.6s |  |
| 33 | `uncaught_errors_stringified` | 15 | 15 | 6.9s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**19 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `loader_load` | 97.7% | 125 | 128 | 3 |  |
| 2 | `allow_networking__internal` | 96.9% | 93 | 96 | 3 |  |
| 3 | `allow_networking` | 96.7% | 87 | 90 | 3 |  |
| 4 | `bitmapdata_palettemap_coercion` | 94.8% | 55 | 58 | 3 |  |
| 5 | `xml_list_put` | 92.1% | 2458 | 2668 | 210 |  |
| 6 | `get_qualified_class_name` | 91.7% | 22 | 24 | 2 |  |
| 7 | `shared_object` | 90.0% | 18 | 20 | 2 |  |
| 8 | `allow_networking__none` | 81.9% | 118 | 144 | 26 |  |
| 9 | `get_qualified_super_class_name` | 81.8% | 18 | 22 | 4 |  |
| 10 | `displayobject_rotation_nan_mirrored` | 80.0% | 4 | 5 | 1 |  |
| 11 | `date_invalid` | 79.8% | 376 | 471 | 95 |  |
| 12 | `bitmapdata_palettemap_index` | 75.0% | 3 | 4 | 1 |  |
| 13 | `date_parse_formats` | 74.3% | 113 | 152 | 39 |  |
| 14 | `loader_image_root` | 73.3% | 33 | 45 | 12 |  |
| 15 | `displacementmapfilter_components` | 70.8% | 34 | 48 | 14 |  |
| 16 | `bom` | 66.7% | 6 | 9 | 3 |  |
| 17 | `simplebutton_properties` | 64.4% | 38 | 59 | 21 |  |
| 18 | `regexp_split_empty_match` | 61.4% | 162 | 264 | 102 |  |
| 19 | `verify_method_info_duplicate` | 50.0% | 1 | 2 | 1 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**36 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `loader_load` | 97.7% | 125/128 | 128 | 128 |  |
| 2 | `allow_networking__internal` | 96.9% | 93/96 | 93 | 96 |  |
| 3 | `allow_networking` | 96.7% | 87/90 | 87 | 90 |  |
| 4 | `bitmapdata_palettemap_coercion` | 94.8% | 55/58 | 58 | 58 |  |
| 5 | `xml_list_put` | 92.1% | 2458/2668 | 2668 | 2668 |  |
| 6 | `get_qualified_class_name` | 91.7% | 22/24 | 24 | 24 |  |
| 7 | `shared_object` | 90.0% | 18/20 | 20 | 20 |  |
| 8 | `allow_networking__none` | 81.9% | 118/144 | 134 | 144 |  |
| 9 | `get_qualified_super_class_name` | 81.8% | 18/22 | 22 | 22 |  |
| 10 | `displayobject_rotation_nan_mirrored` | 80.0% | 4/5 | 5 | 5 |  |
| 11 | `date_invalid` | 79.8% | 376/471 | 471 | 465 |  |
| 12 | `bitmapdata_palettemap_index` | 75.0% | 3/4 | 4 | 4 |  |
| 13 | `date_parse_formats` | 74.3% | 113/152 | 152 | 152 |  |
| 14 | `loader_image_root` | 73.3% | 33/45 | 45 | 45 |  |
| 15 | `displacementmapfilter_components` | 70.8% | 34/48 | 48 | 48 |  |
| 16 | `bom` | 66.7% | 6/9 | 9 | 9 |  |
| 17 | `simplebutton_properties` | 64.4% | 38/59 | 59 | 59 |  |
| 18 | `regexp_split_empty_match` | 61.4% | 162/264 | 264 | 264 |  |
| 19 | `verify_method_info_duplicate` | 50.0% | 1/2 | 1 | 2 |  |
| 20 | `regexp_input_anchors` | 41.1% | 86/209 | 209 | 209 |  |
| 21 | `displayobject_globaltolocal` | 37.8% | 17/45 | 45 | 45 |  |
| 22 | `bitmapdata_merge` | 34.5% | 426/1235 | 1115 | 1235 |  |
| 23 | `sandbox_type_remote` | 33.3% | 1/3 | 1 | 3 |  |
| 24 | `bitmapdata_compare` | 29.2% | 62/212 | 187 | 212 |  |
| 25 | `enum_string_values` | 26.3% | 199/757 | 690 | 757 |  |
| 26 | `displayobject_rotation_fixed_point` | 25.5% | 28/110 | 110 | 110 |  |
| 27 | `displayobject_scale_fixed_point` | 24.1% | 19/79 | 79 | 79 |  |
| 28 | `avm1_root` | 20.7% | 12/58 | 34 | 58 |  |
| 29 | `stage_align_scale_mode` | 19.4% | 28/144 | 84 | 144 |  |
| 30 | `bitmapdata_generatefilterrect` | 12.0% | 33/275 | 267 | 275 |  |
| 31 | `graphics_draw_graphics_data` | 7.2% | 24/333 | 199 | 333 |  |
| 32 | `graphics_data_properties` | 2.9% | 39/1346 | 643 | 1346 |  |
| 33 | `sprite_properties` | 1.4% | 1/72 | 7 | 72 |  |
| 34 | `graphics_path_swf_12` | 0.0% | 0/6 | 2 | 6 |  |
| 35 | `loader_applicationDomain` | 0.0% | 0/4 | 0 | 4 |  |
| 36 | `swz` | 0.0% | 0/2 | 0 | 2 |  |
