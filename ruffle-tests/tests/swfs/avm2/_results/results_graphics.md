# Ruffle Test Results (Unfiltered)

**Date**: 2026-12-23 23:04 UTC

**Git SHA**: `12953aa24a`

**Run Duration**: 291m 40s

## Summary

| Metric | Value |
|--------|-------|
| Total tests | 1391 |
| Passing | **1326** (95.3%) |
| Ruffle-matched | 33 (diffs ⊆ Ruffle's against Flash) |
| Effective pass | **1359** (97.7%) |
| Failing | 32 |
| Total expected lines | 174768 |
| Matching lines | 168427 (96.4%) |
| Mismatched lines | 6341 |

### Failure Breakdown

| Category | Count | % of Failures |
|----------|-------|---------------|
| Output Mismatch | 32 | 100.0% |

## Passing Tests

**1326 tests passing**

| # | Test | Lines | Duration | Notes |
|---|------|-------|----------|-------|
| 1 | `abstract_classes` | 132 | 36.9s |  |
| 2 | `accessibility` | 1 | 10.1s |  |
| 3 | `accessibilityimplementation` | 18 | 35.0s |  |
| 4 | `activation_class` | 6 | 10.1s |  |
| 5 | `add` | 1058 | 19.9s |  |
| 6 | `agal_compiler` | 13 | 13.1s |  |
| 7 | `air_datagram_socket` | 1 | 37.4s |  |
| 8 | `air_hidden_lookup` | 2 | 10.0s |  |
| 9 | `air_ifilepromise` | 1 | 10.0s |  |
| 10 | `all_classes/accessibility/swf10` | 88 | 10.1s |  |
| 11 | `all_classes/accessibility/swf30` | 88 | 1.6s |  |
| 12 | `all_classes/accessibility/swf9` | 73 | 1.6s |  |
| 13 | `all_classes/display/swf10` | 2569 | 10.1s |  |
| 14 | `all_classes/display/swf11` | 2593 | 1.6s |  |
| 15 | `all_classes/display/swf12` | 2593 | 1.6s |  |
| 16 | `all_classes/display/swf13` | 2671 | 1.6s |  |
| 17 | `all_classes/display/swf30` | 2936 | 1.5s |  |
| 18 | `all_classes/display/swf9` | 1959 | 1.5s |  |
| 19 | `all_classes/display3D/swf12` | 61 | 10.1s |  |
| 20 | `all_classes/display3D/swf13` | 326 | 1.5s |  |
| 21 | `all_classes/display3D/swf30` | 412 | 1.5s |  |
| 22 | `all_classes/errors/swf10` | 140 | 10.0s |  |
| 23 | `all_classes/errors/swf30` | 140 | 1.5s |  |
| 24 | `all_classes/errors/swf9` | 121 | 1.5s |  |
| 25 | `all_classes/events/swf10` | 1638 | 10.1s |  |
| 26 | `all_classes/events/swf11` | 1750 | 1.5s |  |
| 27 | `all_classes/events/swf12` | 1814 | 1.5s |  |
| 28 | `all_classes/events/swf30` | 2353 | 1.6s |  |
| 29 | `all_classes/events/swf9` | 1030 | 1.5s |  |
| 30 | `all_classes/security/swf11` | 3 | 10.1s |  |
| 31 | `all_classes/security/swf12` | 19 | 1.5s |  |
| 32 | `all_classes/security/swf13` | 53 | 1.5s |  |
| 33 | `all_classes/security/swf30` | 53 | 1.5s |  |
| 34 | `all_classes/xml/swf30` | 116 | 10.0s |  |
| 35 | `all_classes/xml/swf9` | 116 | 1.5s |  |
| 36 | `allow_networking` | 90 | 38.5s |  |
| 37 | `allow_networking__internal` | 96 | 28.7s |  |
| 38 | `allow_networking__none` | 144 | 27.8s |  |
| 39 | `amf_array_serialization` | 17 | 10.5s |  |
| 40 | `amf_custom_obj` | 26 | 10.1s |  |
| 41 | `amf_dictionary` | 9 | 9.9s |  |
| 42 | `amf_function` | 46 | 10.1s |  |
| 43 | `amf_invalid_date` | 2 | 9.9s |  |
| 44 | `amf_missing_prop` | 6 | 10.1s |  |
| 45 | `amf_nondynamic_function_prop` | 6 | 9.9s |  |
| 46 | `amf_sealed_class_dynamic_properties` | 16 | 10.1s |  |
| 47 | `amf_setter_error` | 8 | 27.5s |  |
| 48 | `amf_vector` | 40 | 7.5s |  |
| 49 | `amf_xml` | 6 | 7.3s |  |
| 50 | `amf_xmllist` | 12 | 7.4s |  |
| 51 | `appdomain_lookup_edge_cases` | 32 | 7.8s |  |
| 52 | `application_domain` | 4 | 7.3s |  |
| 53 | `applicationdomain_getqualifieddefinitionnames` | 9 | 26.0s |  |
| 54 | `applicationdomain_hasdefinition_null` | 2 | 7.2s |  |
| 55 | `array_access` | 18 | 7.3s |  |
| 56 | `array_access_interpreter` | 4 | 7.2s |  |
| 57 | `array_access_no_pubns` | 2 | 7.2s |  |
| 58 | `array_access_oob_interpreter` | 1 | 7.2s |  |
| 59 | `array_call_element` | 2 | 26.2s |  |
| 60 | `array_concat` | 41 | 7.4s |  |
| 61 | `array_constr` | 10 | 7.3s |  |
| 62 | `array_constructor` | 234 | 7.6s |  |
| 63 | `array_delete` | 44 | 7.4s |  |
| 64 | `array_enumeration` | 10 | 7.3s |  |
| 65 | `array_enumeration_elements` | 11 | 7.3s |  |
| 66 | `array_every` | 8 | 7.3s |  |
| 67 | `array_filter` | 6 | 7.2s |  |
| 68 | `array_foreach` | 18 | 7.3s |  |
| 69 | `array_hasownproperty` | 11 | 7.3s |  |
| 70 | `array_holes` | 9 | 7.3s |  |
| 71 | `array_index_max` | 84 | 7.2s |  |
| 72 | `array_indexof` | 25 | 7.4s |  |
| 73 | `array_join` | 26 | 7.4s |  |
| 74 | `array_join_reentrant` | 68 | 7.7s |  |
| 75 | `array_lastindexof` | 29 | 7.4s |  |
| 76 | `array_length` | 14 | 7.3s |  |
| 77 | `array_literal` | 3 | 7.3s |  |
| 78 | `array_map` | 8 | 7.2s |  |
| 79 | `array_pop` | 52 | 7.5s |  |
| 80 | `array_push` | 24 | 7.4s |  |
| 81 | `array_reborrow_bug` | 6 | 7.3s |  |
| 82 | `array_reverse` | 28 | 7.5s |  |
| 83 | `array_shift` | 51 | 2.7s |  |
| 84 | `array_slice` | 39 | 7.5s |  |
| 85 | `array_some` | 8 | 7.4s |  |
| 86 | `array_sort` | 297 | 8.0s |  |
| 87 | `array_sort_arguments` | 442 | 7.7s |  |
| 88 | `array_sort_fun_swf12` | 2 | 7.4s |  |
| 89 | `array_sort_fun_swf13` | 2 | 1.1s |  |
| 90 | `array_sort_random` | 210 | 7.4s |  |
| 91 | `array_sort_swf10_32bit` | 1 | 7.4s |  |
| 92 | `array_sorton` | 545 | 8.2s |  |
| 93 | `array_sparse_ops` | 41 | 37.6s |  |
| 94 | `array_splice` | 133 | 34.8s |  |
| 95 | `array_splice2` | 428 | 10.6s |  |
| 96 | `array_splice_types` | 48 | 10.4s |  |
| 97 | `array_storage` | 8 | 10.4s |  |
| 98 | `array_tolocalestring` | 9 | 10.3s |  |
| 99 | `array_tostring` | 12 | 10.4s |  |
| 100 | `array_unshift` | 24 | 10.3s |  |
| 101 | `array_valueof` | 9 | 10.2s |  |
| 102 | `array_vector_null_callback` | 10 | 10.6s |  |
| 103 | `astype` | 28 | 10.5s |  |
| 104 | `astypelate` | 24 | 10.5s |  |
| 105 | `astypelate_propagates` | 1 | 10.2s |  |
| 106 | `asymmetric_key_events` | 11 | 10.3s |  |
| 107 | `audio_computespectrum` | 118 | 60.1s |  |
| 108 | `automation_classes` | 122 | 10.8s |  |
| 109 | `av_classes` | 340 | 10.7s |  |
| 110 | `avm1movie_addcallback_call` | 14 | 10.2s |  |
| 111 | `avm2_catchup_dobj` | 158 | 11.0s |  |
| 112 | `away3d_advanced_shallow_water_demo` | 0 | 120.2s |  |
| 113 | `bevel_filter` | 187 | 10.6s |  |
| 114 | `bitand` | 1058 | 22.3s |  |
| 115 | `bitmap_constr` | 17 | 10.5s |  |
| 116 | `bitmap_data` | 1000 | 21.5s |  |
| 117 | `bitmap_filter_abstract` | 6 | 10.5s |  |
| 118 | `bitmap_pixelsnapping` | 2 | 35.3s |  |
| 119 | `bitmap_properties` | 23 | 10.3s |  |
| 120 | `bitmap_subclass` | 7 | 12.3s |  |
| 121 | `bitmap_subclass_properties` | 9 | 35.0s |  |
| 122 | `bitmap_timeline` | 9 | 10.9s |  |
| 123 | `bitmapdata_accuracy` | 1 | 50.5s |  |
| 124 | `bitmapdata_applyfilter_blur` | 0 | 36.0s |  |
| 125 | `bitmapdata_applyfilter_colormatrix` | 0 | 11.2s |  |
| 126 | `bitmapdata_applyfilter_destpoint` | 0 | 34.8s |  |
| 127 | `bitmapdata_applyfilter_destpoint_edges` | 0 | 35.3s |  |
| 128 | `bitmapdata_applyfilter_identity` | 4 | 34.8s |  |
| 129 | `bitmapdata_clone` | 13 | 34.5s |  |
| 130 | `bitmapdata_colortransform` | 0 | 10.6s |  |
| 131 | `bitmapdata_colortransform_oob` | 2 | 10.4s |  |
| 132 | `bitmapdata_constr` | 22 | 4.0s |  |
| 133 | `bitmapdata_constructor_from_timeline` | 1 | 10.6s |  |
| 134 | `bitmapdata_copychannel` | 0 | 36.5s |  |
| 135 | `bitmapdata_copypixels` | 23 | 35.7s |  |
| 136 | `bitmapdata_copypixels_alpha_combine` | 13 | 10.3s |  |
| 137 | `bitmapdata_copypixels_alpha_merge` | 9 | 10.2s |  |
| 138 | `bitmapdata_copypixels_blend` | 1029 | 39.1s |  |
| 139 | `bitmapdata_copypixels_blend_over` | 1 | 10.8s |  |
| 140 | `bitmapdata_copypixels_self` | 612 | 10.9s |  |
| 141 | `bitmapdata_copypixelstobytearray` | 39 | 10.7s |  |
| 142 | `bitmapdata_dispose` | 7 | 10.7s |  |
| 143 | `bitmapdata_draw` | 0 | 37.1s |  |
| 144 | `bitmapdata_draw_alpha_erase` | 8 | 35.3s |  |
| 145 | `bitmapdata_draw_cab_quality` | 0 | 37.1s |  |
| 146 | `bitmapdata_draw_colortransform` | 0 | 36.1s |  |
| 147 | `bitmapdata_draw_cpu_overwrite_gpu` | 0 | 36.0s |  |
| 148 | `bitmapdata_draw_filters` | 0 | 35.3s |  |
| 149 | `bitmapdata_draw_masks` | 0 | 10.5s |  |
| 150 | `bitmapdata_draw_rotation` | 0 | 10.6s |  |
| 151 | `bitmapdata_draw_self_via_graphic` | 0 | 10.4s |  |
| 152 | `bitmapdata_draw_stage` | 0 | 35.7s |  |
| 153 | `bitmapdata_drawwithquality` | 0 | 47.0s |  |
| 154 | `bitmapdata_embedded` | 9 | 10.4s |  |
| 155 | `bitmapdata_encode` | 147 | 12.4s |  |
| 156 | `bitmapdata_encode_jpeg_visual` | 0 | 34.3s |  |
| 157 | `bitmapdata_encode_png_roundtrip` | 33 | 10.3s |  |
| 158 | `bitmapdata_encode_png_visual` | 0 | 10.2s |  |
| 159 | `bitmapdata_fillrect` | 0 | 10.3s |  |
| 160 | `bitmapdata_filter_sourcerect` | 0 | 35.0s |  |
| 161 | `bitmapdata_floodfill` | 35 | 10.3s |  |
| 162 | `bitmapdata_getpixels` | 39 | 34.8s |  |
| 163 | `bitmapdata_getvector` | 27 | 28.9s |  |
| 164 | `bitmapdata_histogram` | 59 | 4.0s |  |
| 165 | `bitmapdata_hittest` | 112 | 11.4s |  |
| 166 | `bitmapdata_hittest_threshold` | 18 | 10.7s |  |
| 167 | `bitmapdata_opaque` | 0 | 10.9s |  |
| 168 | `bitmapdata_palettemap_opaque` | 9 | 10.6s |  |
| 169 | `bitmapdata_pixeldissolve` | 1037 | 11.2s |  |
| 170 | `bitmapdata_pixeldissolve_image` | 0 | 10.8s |  |
| 171 | `bitmapdata_rectangle_rounding` | 16 | 10.2s |  |
| 172 | `bitmapdata_setpixels` | 286 | 10.4s |  |
| 173 | `bitmapdata_setvector` | 26 | 10.6s |  |
| 174 | `bitmapdata_sync` | 0 | 36.2s |  |
| 175 | `bitmapdata_threshold` | 176 | 11.4s |  |
| 176 | `bitmapdata_zero_size` | 8 | 10.6s |  |
| 177 | `bitnot` | 46 | 10.8s |  |
| 178 | `bitor` | 1058 | 22.3s |  |
| 179 | `bitxor` | 1058 | 22.3s |  |
| 180 | `blend_mode_null` | 1 | 35.9s |  |
| 181 | `blend_multiply_alpha` | 0 | 39.1s |  |
| 182 | `blend_scroll` | 0 | 10.5s |  |
| 183 | `blend_shader_luma_lighten` | 3 | 11.4s |  |
| 184 | `blur_filter` | 43 | 10.7s |  |
| 185 | `boolean_constr` | 32 | 10.2s |  |
| 186 | `boolean_negation` | 30 | 10.2s |  |
| 187 | `boolean_tostring` | 8 | 10.5s |  |
| 188 | `broadcast_event` | 7 | 10.4s |  |
| 189 | `button_bounds` | 1 | 10.5s |  |
| 190 | `button_hittest` | 2 | 35.4s |  |
| 191 | `button_nested_frame` | 48 | 35.7s |  |
| 192 | `button_nested_frame_simple` | 27 | 10.7s |  |
| 193 | `bytearray` | 48 | 10.6s |  |
| 194 | `bytearray_amf3_shared_references` | 4 | 10.4s |  |
| 195 | `bytearray_bad_symbol_class` | 3 | 10.3s |  |
| 196 | `bytearray_bad_symbol_class_other_movie` | 6 | 10.7s |  |
| 197 | `bytearray_compress` | 31 | 10.2s |  |
| 198 | `bytearray_errors` | 24 | 10.9s |  |
| 199 | `bytearray_insertion_reborrow` | 5 | 10.9s |  |
| 200 | `bytearray_method_serialization` | 1 | 10.8s |  |
| 201 | `bytearray_oom` | 3 | 11.1s |  |
| 202 | `bytearray_readobject_amf0` | 50 | 10.9s |  |
| 203 | `bytearray_readobject_amf3` | 53 | 10.4s |  |
| 204 | `bytearray_readutf8bytes_with_bom` | 16 | 10.3s |  |
| 205 | `bytearray_serialization` | 3 | 10.2s |  |
| 206 | `bytearray_string_null` | 19 | 10.5s |  |
| 207 | `bytearray_tostring` | 15 | 10.2s |  |
| 208 | `bytearray_utf16` | 8 | 10.2s |  |
| 209 | `bytearray_writeobject` | 24 | 10.0s |  |
| 210 | `callee_in_initializer` | 6 | 10.0s |  |
| 211 | `callproplex_class` | 1 | 10.0s |  |
| 212 | `capabilities_resolution` | 8 | 36.1s |  |
| 213 | `casi32` | 166 | 10.2s |  |
| 214 | `catch_class` | 6 | 10.1s |  |
| 215 | `catch_scope_slot` | 7 | 10.2s |  |
| 216 | `checkfilter` | 4 | 3.8s |  |
| 217 | `class_call` | 32 | 10.4s |  |
| 218 | `class_cast_call` | 14 | 10.2s |  |
| 219 | `class_enumeration` | 4 | 10.2s |  |
| 220 | `class_has_own_property` | 2 | 10.1s |  |
| 221 | `class_init_interpreter_mode` | 1 | 10.1s |  |
| 222 | `class_is` | 32 | 10.3s |  |
| 223 | `class_methods` | 5 | 33.3s |  |
| 224 | `class_object_properties` | 10 | 9.5s |  |
| 225 | `class_singleton` | 18 | 9.6s |  |
| 226 | `class_supercalls_errors` | 35 | 9.8s |  |
| 227 | `class_supercalls_mismatched` | 26 | 9.6s |  |
| 228 | `class_superclass_wrong_order` | 1 | 33.1s |  |
| 229 | `class_to_locale_string` | 2 | 9.5s |  |
| 230 | `class_to_string` | 2 | 9.3s |  |
| 231 | `class_value_of` | 2 | 9.4s |  |
| 232 | `click_block` | 5 | 34.0s |  |
| 233 | `click_invisible` | 3 | 9.7s |  |
| 234 | `closures` | 12 | 9.4s |  |
| 235 | `coerce_return_type` | 40 | 9.6s |  |
| 236 | `coerce_return_type_fail` | 2 | 9.4s |  |
| 237 | `coerce_return_void` | 3 | 9.4s |  |
| 238 | `coerce_string` | 86 | 9.5s |  |
| 239 | `coerce_string_precision` | 28 | 9.5s |  |
| 240 | `coerce_to_primitive_side_effects` | 29 | 9.6s |  |
| 241 | `collator_compare_basic` | 93 | 9.7s |  |
| 242 | `collator_flags` | 111 | 9.5s |  |
| 243 | `collator_locale_ids_windows` | 120 | 9.6s |  |
| 244 | `color_matrix_filter` | 19 | 9.7s |  |
| 245 | `construct_errors_swf10` | 8 | 9.6s |  |
| 246 | `construct_frame_list` | 22 | 33.3s |  |
| 247 | `construct_interface` | 3 | 9.4s |  |
| 248 | `constructor_call` | 3 | 9.4s |  |
| 249 | `constructors_vs_timeline` | 5 | 33.4s |  |
| 250 | `constructprop_dynamic_primitive` | 7 | 9.6s |  |
| 251 | `constructprop_method` | 2 | 9.4s |  |
| 252 | `constructsuper_null` | 2 | 3.3s |  |
| 253 | `content_element_basic` | 50 | 9.8s |  |
| 254 | `context3d_clear_mask` | 4 | 3.3s |  |
| 255 | `context3d_creation` | 9 | 36.7s |  |
| 256 | `context3d_draw_to_bitmap_data` | 15 | 36.8s |  |
| 257 | `control_flow_bool` | 4 | 9.5s |  |
| 258 | `control_flow_stricteq` | 8 | 9.5s |  |
| 259 | `convert_boolean` | 30 | 9.5s |  |
| 260 | `convert_integer` | 90 | 9.6s |  |
| 261 | `convert_number` | 56 | 9.6s |  |
| 262 | `convert_uinteger` | 90 | 9.7s |  |
| 263 | `convolution_filter` | 89 | 9.8s |  |
| 264 | `core_exceptions` | 47 | 10.8s |  |
| 265 | `cpool_index_invalid_bytecode_1` | 6 | 9.6s |  |
| 266 | `cpool_index_invalid_bytecode_2` | 3 | 9.5s |  |
| 267 | `cpool_index_invalid_bytecode_3` | 1 | 9.4s |  |
| 268 | `cross_api_version_call_newer` | 12 | 27.0s |  |
| 269 | `cross_api_version_call_older` | 12 | 7.3s |  |
| 270 | `cryptscore` | 11 | 7.6s |  |
| 271 | `currency_parse_result` | 7 | 24.6s |  |
| 272 | `date` | 30 | 8.2s |  |
| 273 | `date_parse` | 36 | 7.2s |  |
| 274 | `date_set_time_out_of_range` | 62 | 7.3s |  |
| 275 | `declocal` | 46 | 3.0s |  |
| 276 | `declocal_i` | 46 | 7.1s |  |
| 277 | `decode_uri` | 71 | 7.3s |  |
| 278 | `decrement` | 46 | 7.0s |  |
| 279 | `decrement_i` | 46 | 2.7s |  |
| 280 | `default_values` | 7 | 7.1s |  |
| 281 | `delayed_symbolclass` | 28 | 24.0s |  |
| 282 | `dependent_strings` | 83 | 7.7s |  |
| 283 | `describe_type_basic` | 152 | 8.0s |  |
| 284 | `describe_type_json` | 301 | 7.9s |  |
| 285 | `describe_type_metadata` | 125 | 7.3s |  |
| 286 | `describe_type_native` | 23 | 7.3s |  |
| 287 | `dictionary_access` | 62 | 7.2s |  |
| 288 | `dictionary_access_no_pubns` | 2 | 7.7s |  |
| 289 | `dictionary_delete` | 101 | 7.8s |  |
| 290 | `dictionary_foreach` | 42 | 7.8s |  |
| 291 | `dictionary_hasownproperty` | 63 | 7.7s |  |
| 292 | `dictionary_in` | 62 | 7.6s |  |
| 293 | `dictionary_iter_modify` | 8 | 7.5s |  |
| 294 | `dictionary_namespaces` | 36 | 7.4s |  |
| 295 | `dictionary_qname_keys` | 45 | 7.6s |  |
| 296 | `displacement_map_filter` | 61 | 7.5s |  |
| 297 | `displacement_map_filter_disposed_map` | 8 | 7.7s |  |
| 298 | `displayobject_alpha` | 277 | 7.6s |  |
| 299 | `displayobject_blendmode` | 0 | 27.4s |  |
| 300 | `displayobject_colortransform_nested` | 0 | 25.1s |  |
| 301 | `displayobject_early_init` | 54 | 9.4s |  |
| 302 | `displayobject_filters` | 17 | 7.8s |  |
| 303 | `displayobject_from_enterframe` | 1 | 25.7s |  |
| 304 | `displayobject_getbounds_shape` | 0 | 25.0s |  |
| 305 | `displayobject_getrect` | 16 | 7.7s |  |
| 306 | `displayobject_height` | 6052 | 26.0s |  |
| 307 | `displayobject_hittestobject` | 32 | 7.8s |  |
| 308 | `displayobject_hittestpoint` | 49 | 7.9s |  |
| 309 | `displayobject_hittestpoint_boundary` | 65 | 26.8s |  |
| 310 | `displayobject_hittestpoint_root` | 13 | 34.5s |  |
| 311 | `displayobject_invalid_floats` | 60 | 32.5s |  |
| 312 | `displayobject_invalid_props` | 3 | 3.2s |  |
| 313 | `displayobject_mask` | 3 | 36.8s |  |
| 314 | `displayobject_mask_self_referential` | 0 | 9.3s |  |
| 315 | `displayobject_metaData` | 3 | 9.2s |  |
| 316 | `displayobject_name` | 22 | 32.8s |  |
| 317 | `displayobject_name_from_timeline` | 24 | 9.4s |  |
| 318 | `displayobject_opaque_background` | 6 | 33.0s |  |
| 319 | `displayobject_parent` | 12 | 9.4s |  |
| 320 | `displayobject_root` | 24 | 9.4s |  |
| 321 | `displayobject_rotation` | 1284 | 9.5s |  |
| 322 | `displayobject_scrollrect` | 33 | 10.1s |  |
| 323 | `displayobject_set_matrix_nested` | 0 | 33.0s |  |
| 324 | `displayobject_set_name_loaded` | 3 | 9.8s |  |
| 325 | `displayobject_subclass` | 2 | 9.4s |  |
| 326 | `displayobject_transform` | 89 | 9.5s |  |
| 327 | `displayobject_visible` | 23 | 9.4s |  |
| 328 | `displayobject_width` | 4852 | 33.5s |  |
| 329 | `displayobject_x` | 614 | 9.4s |  |
| 330 | `displayobject_y` | 617 | 9.5s |  |
| 331 | `displayobject_z` | 38 | 33.9s |  |
| 332 | `displayobjectcontainer_addchild` | 32 | 9.5s |  |
| 333 | `displayobjectcontainer_addchild_lazy_sprite` | 1 | 9.3s |  |
| 334 | `displayobjectcontainer_addchild_timelinepull0` | 58 | 9.7s |  |
| 335 | `displayobjectcontainer_addchild_timelinepull1` | 60 | 9.5s |  |
| 336 | `displayobjectcontainer_addchild_timelinepull2` | 62 | 9.5s |  |
| 337 | `displayobjectcontainer_addchildat` | 42 | 9.5s |  |
| 338 | `displayobjectcontainer_addchildat_timelinelock0` | 34 | 3.5s |  |
| 339 | `displayobjectcontainer_addchildat_timelinelock1` | 34 | 9.5s |  |
| 340 | `displayobjectcontainer_addchildat_timelinelock2` | 34 | 9.5s |  |
| 341 | `displayobjectcontainer_contains` | 66 | 32.8s |  |
| 342 | `displayobjectcontainer_getchildat` | 4 | 9.5s |  |
| 343 | `displayobjectcontainer_getchildbyname` | 9 | 9.3s |  |
| 344 | `displayobjectcontainer_getchildbyname_wrongcase` | 5 | 9.3s |  |
| 345 | `displayobjectcontainer_getchildindex` | 28 | 9.3s |  |
| 346 | `displayobjectcontainer_getobjectsunderpoint` | 15 | 32.7s |  |
| 347 | `displayobjectcontainer_remove_reentrant` | 257 | 10.0s |  |
| 348 | `displayobjectcontainer_remove_reparent` | 189 | 10.0s |  |
| 349 | `displayobjectcontainer_removechild` | 10 | 9.2s |  |
| 350 | `displayobjectcontainer_removechild_errors` | 4 | 9.5s |  |
| 351 | `displayobjectcontainer_removechild_timelinemanip_remove1` | 38 | 9.4s |  |
| 352 | `displayobjectcontainer_removechildat` | 18 | 9.3s |  |
| 353 | `displayobjectcontainer_removechildren` | 51 | 31.7s |  |
| 354 | `displayobjectcontainer_removechildren_events` | 56 | 31.0s |  |
| 355 | `displayobjectcontainer_setchildindex` | 42 | 9.4s |  |
| 356 | `displayobjectcontainer_stopallmovieclips` | 2 | 31.0s |  |
| 357 | `displayobjectcontainer_swapchildren` | 42 | 8.7s |  |
| 358 | `displayobjectcontainer_swapchildrenat` | 42 | 8.7s |  |
| 359 | `displayobjectcontainer_timelineinstance` | 48 | 29.9s |  |
| 360 | `divide` | 1058 | 18.1s |  |
| 361 | `doabc_and_symbolclass_script_init_goto` | 7 | 30.1s |  |
| 362 | `doabc_and_symbolclass_script_init_normal` | 6 | 8.7s |  |
| 363 | `doabc_is_eager` | 1 | 29.9s |  |
| 364 | `documentclass` | 9 | 8.8s |  |
| 365 | `domain_memory` | 133 | 30.9s |  |
| 366 | `drag_drop` | 10 | 8.9s |  |
| 367 | `drop_shadow_filter` | 172 | 9.0s |  |
| 368 | `duplicate_defs` | 1 | 8.5s |  |
| 369 | `eager_init` | 1 | 8.6s |  |
| 370 | `east_asian_justifier_clone` | 8 | 8.7s |  |
| 371 | `edit_text_linkage` | 7 | 9.3s |  |
| 372 | `edittext_align` | 60 | 9.3s |  |
| 373 | `edittext_always_show_selection` | 0 | 33.5s |  |
| 374 | `edittext_antialiastype` | 296 | 8.9s |  |
| 375 | `edittext_at_point_methods_basic` | 16 | 9.8s |  |
| 376 | `edittext_autosize` | 39 | 9.2s |  |
| 377 | `edittext_autosize_align` | 0 | 28.3s |  |
| 378 | `edittext_autosize_height_dynamic` | 60 | 27.9s |  |
| 379 | `edittext_autosize_height_input` | 60 | 8.3s |  |
| 380 | `edittext_autosize_lazy_bounds_events` | 65 | 8.6s |  |
| 381 | `edittext_autosize_lazy_bounds_interactions` | 19 | 8.5s |  |
| 382 | `edittext_autosize_lazy_bounds_props` | 490 | 11.3s |  |
| 383 | `edittext_autosize_lazy_bounds_visual` | 0 | 28.9s |  |
| 384 | `edittext_autosize_lazy_bounds_vs_relayout` | 106 | 8.6s |  |
| 385 | `edittext_bottom_scroll_v_basic` | 210 | 8.8s |  |
| 386 | `edittext_bounds_scale` | 24 | 29.0s |  |
| 387 | `edittext_bullet` | 30 | 9.0s |  |
| 388 | `edittext_default_format` | 221 | 9.5s |  |
| 389 | `edittext_default_format_empty` | 136 | 9.3s |  |
| 390 | `edittext_empty_text_format` | 7 | 9.0s |  |
| 391 | `edittext_event_link_case_insensitive` | 1 | 9.1s |  |
| 392 | `edittext_focus_selection` | 5 | 9.0s |  |
| 393 | `edittext_font_size` | 45 | 9.0s |  |
| 394 | `edittext_format_empty_font` | 8 | 3.4s |  |
| 395 | `edittext_get_char_index_at_point` | 4 | 31.5s |  |
| 396 | `edittext_get_line_index_at_point` | 2 | 29.9s |  |
| 397 | `edittext_get_line_index_of_char` | 76 | 9.7s |  |
| 398 | `edittext_getcharboundaries` | 172 | 24.0s |  |
| 399 | `edittext_getcharboundaries_culling` | 305 | 21.9s |  |
| 400 | `edittext_getcharboundaries_missing_embedded_font` | 7 | 6.8s |  |
| 401 | `edittext_getcharboundaries_missing_glyphs` | 63 | 6.8s |  |
| 402 | `edittext_getcharboundaries_scroll` | 85 | 6.7s |  |
| 403 | `edittext_getlinemetrics` | 146 | 23.0s |  |
| 404 | `edittext_html` | 3101 | 7.4s |  |
| 405 | `edittext_html_condensewhite` | 487 | 6.9s |  |
| 406 | `edittext_html_entity` | 4 | 7.0s |  |
| 407 | `edittext_html_font_size_swf12` | 267 | 7.0s |  |
| 408 | `edittext_html_font_size_swf13` | 273 | 6.6s |  |
| 409 | `edittext_html_roundtrip` | 17 | 6.8s |  |
| 410 | `edittext_ime_focus_lost` | 9 | 22.3s |  |
| 411 | `edittext_input_control` | 12 | 6.9s |  |
| 412 | `edittext_leading` | 9 | 7.1s |  |
| 413 | `edittext_letter_spacing` | 15 | 6.7s |  |
| 414 | `edittext_line_methods` | 294 | 7.6s |  |
| 415 | `edittext_line_metrics` | 11 | 22.9s |  |
| 416 | `edittext_margins` | 25 | 6.8s |  |
| 417 | `edittext_max_scroll_h_basic` | 475 | 6.8s |  |
| 418 | `edittext_max_scroll_v_basic` | 1000 | 6.6s |  |
| 419 | `edittext_mouse_selection` | 363 | 22.9s |  |
| 420 | `edittext_mousedown` | 3 | 6.7s |  |
| 421 | `edittext_mouseenabled` | 26 | 6.8s |  |
| 422 | `edittext_newline_character` | 22 | 6.8s |  |
| 423 | `edittext_newline_stripping` | 64 | 12.3s |  |
| 424 | `edittext_newlines` | 30 | 6.8s |  |
| 425 | `edittext_paragraph_methods` | 257 | 6.9s |  |
| 426 | `edittext_paste_events` | 8 | 6.8s |  |
| 427 | `edittext_paste_maxchars` | 4 | 7.1s |  |
| 428 | `edittext_paste_restrict` | 16 | 6.8s |  |
| 429 | `edittext_restrict` | 191 | 7.0s |  |
| 430 | `edittext_restrict_events` | 22 | 6.9s |  |
| 431 | `edittext_scroll_event` | 37 | 7.0s |  |
| 432 | `edittext_scrollh` | 10 | 2.8s |  |
| 433 | `edittext_selected_text` | 9 | 6.8s |  |
| 434 | `edittext_set_html_same` | 17 | 7.0s |  |
| 435 | `edittext_set_text_same` | 115 | 7.8s |  |
| 436 | `edittext_set_text_vs_html` | 9 | 7.1s |  |
| 437 | `edittext_stylesheet` | 536 | 7.7s |  |
| 438 | `edittext_stylesheet_custom_tag` | 76 | 7.6s |  |
| 439 | `edittext_stylesheet_display` | 272 | 7.2s |  |
| 440 | `edittext_tag_indent` | 49 | 24.2s |  |
| 441 | `edittext_underline` | 40 | 7.2s |  |
| 442 | `edittext_width_height` | 103 | 7.4s |  |
| 443 | `edittext_wordwrap_word` | 150 | 34.9s |  |
| 444 | `edittext_wrap_breaks` | 2375 | 10.1s |  |
| 445 | `element_format_clone` | 44 | 9.7s |  |
| 446 | `element_format_constructor_order` | 64 | 33.7s |  |
| 447 | `element_format_properties` | 301 | 11.1s |  |
| 448 | `empty_bounds` | 1 | 9.4s |  |
| 449 | `encode_uri_surrogate_pair_invalid` | 8 | 9.4s |  |
| 450 | `encode_uri_surrogate_pair_swf10` | 15 | 9.4s |  |
| 451 | `encode_uri_surrogate_pair_swf11` | 15 | 9.1s |  |
| 452 | `enter_frame_non_display_dispatcher` | 23 | 9.7s |  |
| 453 | `equals` | 512 | 13.2s |  |
| 454 | `error_geterrormessage` | 779 | 9.5s |  |
| 455 | `error_prototype` | 15 | 9.5s |  |
| 456 | `error_stack_trace` | 45 | 9.4s |  |
| 457 | `error_stack_trace_class_names` | 135 | 9.7s |  |
| 458 | `error_stack_trace_debug_swf17` | 0 | 33.3s |  |
| 459 | `error_stack_trace_debug_swf18` | 0 | 9.2s |  |
| 460 | `error_stack_trace_edge_cases` | 6 | 9.4s |  |
| 461 | `error_stack_trace_limit` | 674 | 9.6s |  |
| 462 | `error_stack_trace_release_swf17` | 0 | 9.5s |  |
| 463 | `error_stack_trace_release_swf18` | 0 | 9.2s |  |
| 464 | `error_throwerror` | 103 | 9.5s |  |
| 465 | `error_tostring` | 29 | 9.4s |  |
| 466 | `error_tostring_more` | 86 | 9.5s |  |
| 467 | `es3_inheritance` | 31 | 9.5s |  |
| 468 | `es4_inheritance` | 30 | 9.5s |  |
| 469 | `es4_interfaces` | 30 | 9.4s |  |
| 470 | `es4_method_binding` | 8 | 3.3s |  |
| 471 | `es4_oop_prototypes` | 14 | 9.7s |  |
| 472 | `es4_protected_inheritance` | 6 | 9.5s |  |
| 473 | `escape` | 71 | 9.5s |  |
| 474 | `escape_multi_byte` | 45 | 9.8s |  |
| 475 | `event_bubbles` | 2 | 9.4s |  |
| 476 | `event_cancelable` | 2 | 9.3s |  |
| 477 | `event_clone` | 20 | 9.4s |  |
| 478 | `event_clone_error_redispatch` | 3 | 9.4s |  |
| 479 | `event_clone_on_redispatch` | 10 | 9.5s |  |
| 480 | `event_formattostring` | 31 | 9.5s |  |
| 481 | `event_handler_exception` | 11 | 9.6s |  |
| 482 | `event_isdefaultprevented` | 12 | 9.3s |  |
| 483 | `event_target_getter` | 5 | 3.2s |  |
| 484 | `event_target_set` | 9 | 9.3s |  |
| 485 | `event_type` | 1 | 9.3s |  |
| 486 | `event_valueof_tostring` | 18 | 9.5s |  |
| 487 | `eventdispatcher_dispatchevent` | 12 | 9.4s |  |
| 488 | `eventdispatcher_dispatchevent_cancel` | 20 | 32.8s |  |
| 489 | `eventdispatcher_dispatchevent_handlerorder` | 22 | 29.9s |  |
| 490 | `eventdispatcher_dispatchevent_indirect` | 9 | 8.9s |  |
| 491 | `eventdispatcher_dispatchevent_this` | 5 | 8.7s |  |
| 492 | `eventdispatcher_haseventlistener` | 25 | 8.9s |  |
| 493 | `eventdispatcher_interface_invoke` | 1 | 8.7s |  |
| 494 | `eventdispatcher_tostring` | 10 | 8.6s |  |
| 495 | `eventdispatcher_willtrigger` | 25 | 8.5s |  |
| 496 | `external_interface` | 105 | 8.8s |  |
| 497 | `falsiness` | 30 | 8.7s |  |
| 498 | `fast_index_access` | 12 | 8.8s |  |
| 499 | `filefilter_properties` | 4 | 8.7s |  |
| 500 | `filereference_browse_cancel` | 3 | 8.6s |  |
| 501 | `filereference_browse_select` | 9 | 8.8s |  |
| 502 | `filereference_load` | 31 | 3.8s |  |
| 503 | `filereference_save` | 16 | 8.7s |  |
| 504 | `filereference_save_and_browse` | 42 | 8.7s |  |
| 505 | `filereference_save_and_load` | 22 | 8.7s |  |
| 506 | `filereference_uninitialized` | 8 | 8.8s |  |
| 507 | `filereferencelist_browse_cancel` | 6 | 3.3s |  |
| 508 | `filereferencelist_browse_select` | 7 | 8.7s |  |
| 509 | `filter_rewind` | 8 | 30.8s |  |
| 510 | `filters_array_holes` | 25 | 33.2s |  |
| 511 | `finddef` | 3 | 8.8s |  |
| 512 | `findprop_global_prototype` | 6 | 9.0s |  |
| 513 | `flash_media_video_constructor` | 156 | 9.6s |  |
| 514 | `flash_media_video_rotation_probe` | 27 | 8.9s |  |
| 515 | `flash_media_video_setter` | 40 | 9.0s |  |
| 516 | `flash_trace` | 17 | 8.8s |  |
| 517 | `flash_ui_mouse_cursor` | 35 | 9.2s |  |
| 518 | `flash_xml` | 29 | 8.9s |  |
| 519 | `flash_xml_cloneNode` | 22 | 8.6s |  |
| 520 | `flash_xml_namespace` | 109 | 8.6s |  |
| 521 | `flash_xml_removeNode` | 60 | 8.8s |  |
| 522 | `focus_events_code` | 161 | 29.8s |  |
| 523 | `focus_events_key_basic` | 132 | 29.2s |  |
| 524 | `focus_events_key_navigation` | 53 | 29.2s |  |
| 525 | `focus_events_key_same_object` | 26 | 9.1s |  |
| 526 | `focus_events_mixed_avm_edittext` | 49 | 9.5s |  |
| 527 | `focus_events_mixed_key_mouse` | 100 | 29.8s |  |
| 528 | `focus_events_mouse_basic` | 260 | 29.3s |  |
| 529 | `focus_events_mouse_focusable` | 112 | 29.0s |  |
| 530 | `focus_events_mouse_same_object` | 40 | 8.4s |  |
| 531 | `focus_remove` | 20 | 28.5s |  |
| 532 | `focus_root_movie` | 4 | 33.4s |  |
| 533 | `focus_stage` | 1 | 28.7s |  |
| 534 | `focusrect` | 18 | 34.0s |  |
| 535 | `focusrect_focuslost` | 9 | 8.2s |  |
| 536 | `focusrect_property` | 110 | 28.7s |  |
| 537 | `font_description_clone` | 14 | 8.2s |  |
| 538 | `font_embedded` | 24 | 29.3s |  |
| 539 | `font_enumeratefonts` | 41 | 8.8s |  |
| 540 | `font_enumeratefonts_filter` | 4 | 8.8s |  |
| 541 | `font_enumeratefonts_order` | 9 | 9.3s |  |
| 542 | `font_hasglyphs` | 40 | 8.7s |  |
| 543 | `font_registerfont` | 129 | 9.1s |  |
| 544 | `framelabel_constr` | 5 | 8.1s |  |
| 545 | `freestanding_superclass` | 4 | 8.1s |  |
| 546 | `function_call` | 12 | 8.3s |  |
| 547 | `function_call_arguments` | 46 | 8.3s |  |
| 548 | `function_call_arguments_enumerate` | 5 | 8.1s |  |
| 549 | `function_call_coercion` | 108 | 8.4s |  |
| 550 | `function_call_default` | 6 | 8.2s |  |
| 551 | `function_call_rest` | 22 | 8.2s |  |
| 552 | `function_call_types` | 3 | 8.1s |  |
| 553 | `function_call_via_apply` | 11 | 8.1s |  |
| 554 | `function_call_via_call` | 3 | 8.1s |  |
| 555 | `function_display_anonymous` | 7 | 2.8s |  |
| 556 | `function_length` | 6 | 8.1s |  |
| 557 | `function_object` | 2 | 8.1s |  |
| 558 | `function_proto` | 5 | 8.1s |  |
| 559 | `function_proto_created` | 61 | 8.1s |  |
| 560 | `function_to_locale_string` | 4 | 8.0s |  |
| 561 | `function_to_string` | 4 | 7.9s |  |
| 562 | `function_type` | 6 | 8.1s |  |
| 563 | `function_unbound_this` | 51 | 8.2s |  |
| 564 | `function_value_of` | 4 | 2.8s |  |
| 565 | `game_input` | 4 | 8.1s |  |
| 566 | `generate_random_bytes` | 3 | 8.1s |  |
| 567 | `geom_transform` | 74 | 29.3s |  |
| 568 | `get_definition_by_name` | 11 | 8.2s |  |
| 569 | `get_slot_edge_cases` | 1 | 8.1s |  |
| 570 | `get_timer` | 2 | 2.9s |  |
| 571 | `getglobalslot` | 1 | 8.1s |  |
| 572 | `getouterscope` | 8 | 8.0s |  |
| 573 | `getouterscope_two_classobjects` | 13 | 8.1s |  |
| 574 | `getter_different_namespace_setter` | 2 | 8.0s |  |
| 575 | `glow_filter` | 127 | 8.4s |  |
| 576 | `goto_button_nested_framescript` | 28 | 29.0s |  |
| 577 | `goto_framescript_queued/swf10` | 59 | 28.8s |  |
| 578 | `goto_framescript_queued/swf13` | 59 | 36.2s |  |
| 579 | `goto_framescript_queued/swf9` | 52 | 1.8s |  |
| 580 | `goto_framescript_queued_next_prev` | 20 | 34.4s |  |
| 581 | `goto_framescript_queued_same_frame` | 4 | 34.6s |  |
| 582 | `goto_in_constructframe` | 12 | 34.5s |  |
| 583 | `goto_in_scene_last_frame` | 2 | 34.3s |  |
| 584 | `goto_isplaying` | 28 | 10.2s |  |
| 585 | `goto_methods` | 56 | 34.5s |  |
| 586 | `goto_methods_swfver10` | 8 | 10.2s |  |
| 587 | `goto_nested_construct_sibling` | 18 | 10.8s |  |
| 588 | `goto_nested_framescript` | 9 | 10.5s |  |
| 589 | `goto_on_orphan` | 15 | 34.8s |  |
| 590 | `goto_queued_invalid/swf10` | 34 | 34.9s |  |
| 591 | `goto_queued_invalid/swf11` | 43 | 1.7s |  |
| 592 | `goto_queued_invalid/swf9` | 32 | 1.7s |  |
| 593 | `goto_scene_isplaying` | 24 | 10.4s |  |
| 594 | `gradient_bevel_filter` | 206 | 10.6s |  |
| 595 | `gradient_glow_filter` | 206 | 10.1s |  |
| 596 | `graphic_linkage` | 9 | 10.2s |  |
| 597 | `graphics_bad_direct_commands` | 5 | 39.1s |  |
| 598 | `graphics_bitmap_fill` | 0 | 37.1s |  |
| 599 | `graphics_bitmaps` | 0 | 10.8s |  |
| 600 | `graphics_direct_commands` | 0 | 10.7s |  |
| 601 | `graphics_draw_path` | 101 | 35.2s |  |
| 602 | `graphics_draw_triangles` | 98 | 35.3s |  |
| 603 | `graphics_gradients` | 0 | 10.8s |  |
| 604 | `graphics_gradients_nulls` | 0 | 34.6s |  |
| 605 | `graphics_path` | 56 | 4.1s |  |
| 606 | `graphics_round_rects` | 0 | 13.8s |  |
| 607 | `graphics_simple_shapes` | 0 | 10.8s |  |
| 608 | `greaterequals` | 512 | 15.2s |  |
| 609 | `greaterthan` | 512 | 14.8s |  |
| 610 | `groupelement_text` | 156 | 10.5s |  |
| 611 | `has_own_property` | 102 | 10.9s |  |
| 612 | `hasownproperty_namespaces` | 2 | 10.3s |  |
| 613 | `hello_world` | 1 | 10.2s |  |
| 614 | `hit_test_scroll_rect` | 99 | 10.8s |  |
| 615 | `hittest_morph` | 30 | 10.3s |  |
| 616 | `html_text_img_parsing` | 600 | 10.5s |  |
| 617 | `id3_info` | 8 | 34.9s |  |
| 618 | `if_eq` | 10 | 10.2s |  |
| 619 | `if_gt` | 1 | 10.2s |  |
| 620 | `if_gte` | 10 | 26.4s |  |
| 621 | `if_lt` | 1 | 7.4s |  |
| 622 | `if_lte` | 10 | 7.0s |  |
| 623 | `if_ne` | 7 | 3.0s |  |
| 624 | `if_stricteq` | 6 | 7.6s |  |
| 625 | `if_strictne` | 11 | 7.5s |  |
| 626 | `ime_linux_dead_keys` | 10 | 25.1s |  |
| 627 | `in` | 102 | 7.6s |  |
| 628 | `inclocal` | 46 | 2.9s |  |
| 629 | `inclocal_i` | 46 | 7.3s |  |
| 630 | `increment` | 46 | 7.2s |  |
| 631 | `increment_i` | 46 | 7.2s |  |
| 632 | `indexing_delete` | 75 | 7.2s |  |
| 633 | `indexof_xml` | 10 | 7.5s |  |
| 634 | `init_callee_cached` | 24 | 7.2s |  |
| 635 | `instanceof` | 58 | 7.6s |  |
| 636 | `instantiate_root_character` | 4 | 7.5s |  |
| 637 | `instantiation_on_enter_frame` | 7 | 24.5s |  |
| 638 | `instantiation_on_enterframe_gotoandstop` | 8 | 7.1s |  |
| 639 | `int_constr` | 92 | 7.1s |  |
| 640 | `int_edge_cases` | 19 | 7.4s |  |
| 641 | `int_instanceof` | 3 | 7.1s |  |
| 642 | `int_toexponential` | 1215 | 7.3s |  |
| 643 | `int_tofixed` | 1215 | 7.3s |  |
| 644 | `int_toprecision` | 1125 | 7.2s |  |
| 645 | `int_tostring` | 3375 | 7.3s |  |
| 646 | `interactiveobject_enabled` | 25 | 7.3s |  |
| 647 | `interface_namespaces` | 78 | 7.5s |  |
| 648 | `invalid_utf8` | 12 | 7.2s |  |
| 649 | `is_finite` | 46 | 7.4s |  |
| 650 | `is_nan` | 46 | 7.1s |  |
| 651 | `is_prototype_of` | 12 | 7.3s |  |
| 652 | `issue_10221` | 2 | 7.3s |  |
| 653 | `issue_13780` | 12 | 7.5s |  |
| 654 | `issue_14901` | 1 | 7.4s |  |
| 655 | `issue_17675_edittext_paste_maxchars` | 1 | 7.4s |  |
| 656 | `issue_5292` | 5 | 7.3s |  |
| 657 | `issue_8630` | 2 | 7.3s |  |
| 658 | `issue_8630_placeremoveplace` | 15 | 7.5s |  |
| 659 | `issue_8630_placeremoveplace_scriptremove` | 16 | 7.4s |  |
| 660 | `issue_8630_scriptremove` | 11 | 7.4s |  |
| 661 | `istype` | 24 | 2.8s |  |
| 662 | `istypelate` | 58 | 7.3s |  |
| 663 | `istypelate_coerce` | 198 | 7.7s |  |
| 664 | `jpeg_loader_context` | 6 | 7.0s |  |
| 665 | `json_errors` | 9 | 24.1s |  |
| 666 | `json_parse` | 21 | 33.0s |  |
| 667 | `json_parse_errors` | 84 | 9.0s |  |
| 668 | `json_parse_numbers` | 131 | 9.0s |  |
| 669 | `json_stringify` | 12 | 9.1s |  |
| 670 | `json_stringify_function` | 12 | 9.0s |  |
| 671 | `json_stringify_order` | 1 | 9.1s |  |
| 672 | `json_version_gated` | 1 | 9.0s |  |
| 673 | `key_input_80percent` | 1812 | 32.5s |  |
| 674 | `key_input_location` | 126 | 9.0s |  |
| 675 | `key_input_numpad` | 384 | 8.9s |  |
| 676 | `large_preload_from_bytes` | 51 | 12.1s |  |
| 677 | `large_preload_from_url` | 27 | 10.7s |  |
| 678 | `large_preload_image_from_bytes` | 25 | 10.8s |  |
| 679 | `lazyinit` | 17 | 8.5s |  |
| 680 | `lessequals` | 512 | 11.9s |  |
| 681 | `lessthan` | 512 | 11.6s |  |
| 682 | `loader_bitmap_transparency` | 14 | 9.2s |  |
| 683 | `loader_bytes_unknown_content` | 14 | 9.0s |  |
| 684 | `loader_child_getdefinition` | 5 | 9.0s |  |
| 685 | `loader_duplicate_class` | 48 | 10.8s |  |
| 686 | `loader_duplicate_coerce` | 3 | 9.0s |  |
| 687 | `loader_duplicate_coerce_new_domain` | 4 | 9.2s |  |
| 688 | `loader_error_in_root_ctor` | 4 | 9.0s |  |
| 689 | `loader_events` | 92 | 34.9s |  |
| 690 | `loader_image` | 8 | 9.9s |  |
| 691 | `loader_jpegxr` | 2 | 31.8s |  |
| 692 | `loader_jpegxr_alpha` | 1 | 30.9s |  |
| 693 | `loader_loadbytes_events` | 30 | 9.9s |  |
| 694 | `loader_loadbytes_invalid_png` | 4 | 9.5s |  |
| 695 | `loader_loadbytes_url` | 12 | 9.2s |  |
| 696 | `loader_loaderurl` | 6 | 9.5s |  |
| 697 | `loader_method` | 85 | 9.2s |  |
| 698 | `loader_noninteractive_try_click_root` | 5 | 30.8s |  |
| 699 | `loader_reuse` | 38 | 8.7s |  |
| 700 | `loader_try_click_root` | 16 | 8.8s |  |
| 701 | `loader_unknown_content` | 24 | 8.9s |  |
| 702 | `loader_unloadandstop_subclass` | 1 | 8.9s |  |
| 703 | `loader_visibility_interactive` | 1 | 8.7s |  |
| 704 | `loaderinfo_child_progress` | 9 | 9.0s |  |
| 705 | `loaderinfo_events` | 7 | 8.5s |  |
| 706 | `loaderinfo_loadurl` | 12 | 8.8s |  |
| 707 | `loaderinfo_more` | 6 | 10.0s |  |
| 708 | `loaderinfo_properties` | 18 | 33.0s |  |
| 709 | `loaderinfo_properties_not_loaded` | 23 | 31.6s |  |
| 710 | `loaderinfo_quine` | 1005 | 8.9s |  |
| 711 | `loaderinfo_root` | 10 | 8.9s |  |
| 712 | `loaderinfo_root_allows` | 2 | 8.9s |  |
| 713 | `loaderinfo_root_progress` | 7 | 9.0s |  |
| 714 | `loaderinfo_root_progress_goto` | 10 | 8.9s |  |
| 715 | `local_connection_allow_networking` | 30 | 8.8s |  |
| 716 | `local_connection_allow_networking__internal` | 30 | 25.7s |  |
| 717 | `local_connection_allow_networking__none` | 30 | 25.5s |  |
| 718 | `localconnection` | 890 | 9.9s |  |
| 719 | `localconnection_send` | 4 | 8.8s |  |
| 720 | `lshift` | 1058 | 8.9s |  |
| 721 | `mask_reapply` | 1 | 31.7s |  |
| 722 | `math` | 497 | 8.9s |  |
| 723 | `matrix` | 338 | 8.9s |  |
| 724 | `matrix3d` | 57 | 31.3s |  |
| 725 | `matrix3d_append` | 16 | 8.8s |  |
| 726 | `matrix3d_append_prepend_scale` | 86 | 8.7s |  |
| 727 | `matrix3d_append_prepend_translation` | 42 | 8.7s |  |
| 728 | `matrix3d_append_rotation` | 23 | 9.0s |  |
| 729 | `matrix3d_compose` | 34 | 8.7s |  |
| 730 | `matrix3d_constructor_clone` | 15 | 8.7s |  |
| 731 | `matrix3d_copy_column` | 83 | 8.8s |  |
| 732 | `matrix3d_copy_from` | 19 | 8.7s |  |
| 733 | `matrix3d_copy_raw_data_from` | 55 | 3.3s |  |
| 734 | `matrix3d_copy_raw_data_to` | 38 | 8.7s |  |
| 735 | `matrix3d_copy_row` | 83 | 8.8s |  |
| 736 | `matrix3d_copy_to_matrix3d` | 19 | 8.8s |  |
| 737 | `matrix3d_determinant` | 182 | 8.8s |  |
| 738 | `matrix3d_interpolate` | 21 | 8.8s |  |
| 739 | `matrix3d_invert` | 18 | 2.9s |  |
| 740 | `matrix3d_position` | 19 | 8.8s |  |
| 741 | `matrix3d_precision` | 28 | 8.7s |  |
| 742 | `matrix3d_prepend` | 16 | 8.8s |  |
| 743 | `matrix3d_raw_data` | 33 | 8.9s |  |
| 744 | `matrix3d_recompose_edge_cases` | 198 | 8.9s |  |
| 745 | `matrix3d_transform_vector` | 52 | 9.4s |  |
| 746 | `matrix3d_transpose` | 5 | 8.9s |  |
| 747 | `method_association` | 5 | 9.1s |  |
| 748 | `method_without_body` | 3 | 31.7s |  |
| 749 | `missing_external_interface` | 10 | 8.8s |  |
| 750 | `modulo` | 1058 | 8.7s |  |
| 751 | `morph_shape` | 2 | 31.7s |  |
| 752 | `mouse_children` | 192 | 32.1s |  |
| 753 | `mouse_click_events` | 90 | 31.5s |  |
| 754 | `mouse_double_click_events` | 188 | 23.3s |  |
| 755 | `mouse_empty_parent` | 4 | 6.9s |  |
| 756 | `mouse_over_while_dragging` | 3 | 23.0s |  |
| 757 | `mouse_pick_avm1_root` | 2 | 22.4s |  |
| 758 | `mouse_pick_button_mode` | 2 | 7.0s |  |
| 759 | `mouse_pick_dobj_mask` | 4 | 22.7s |  |
| 760 | `mouse_pick_loader_avm1` | 42 | 7.3s |  |
| 761 | `mouse_pick_masking` | 7 | 23.3s |  |
| 762 | `mouse_pick_non_interactive_bitmap_mask` | 4 | 23.5s |  |
| 763 | `mouse_pick_non_interactive_dobj_mask` | 3 | 7.2s |  |
| 764 | `mouse_pick_scroll_rect` | 27 | 22.6s |  |
| 765 | `mouse_pick_scroll_rect_button` | 5 | 6.8s |  |
| 766 | `mouse_pick_scroll_rect_loader` | 5 | 7.5s |  |
| 767 | `mouse_pick_text` | 8 | 7.4s |  |
| 768 | `mouse_sibling` | 8 | 7.3s |  |
| 769 | `mouse_wheel_events` | 36 | 25.5s |  |
| 770 | `mouseevent_constr` | 66 | 7.1s |  |
| 771 | `mouseevent_stagexy` | 35 | 7.0s |  |
| 772 | `mouseevent_valueof_tostring` | 28 | 7.0s |  |
| 773 | `movieclip_addframescript` | 3 | 23.1s |  |
| 774 | `movieclip_addframescript_error` | 9 | 7.2s |  |
| 775 | `movieclip_child_property` | 16 | 7.1s |  |
| 776 | `movieclip_constr` | 21 | 7.2s |  |
| 777 | `movieclip_currentlabels` | 17 | 23.6s |  |
| 778 | `movieclip_currentlabels_dupes1` | 46 | 23.6s |  |
| 779 | `movieclip_currentlabels_dupes2` | 30 | 7.1s |  |
| 780 | `movieclip_currentlabels_dupes3` | 67 | 7.2s |  |
| 781 | `movieclip_currentscene` | 12 | 24.0s |  |
| 782 | `movieclip_dispatchevent` | 430 | 7.4s |  |
| 783 | `movieclip_dispatchevent_cancel` | 102 | 7.7s |  |
| 784 | `movieclip_dispatchevent_handlerorder` | 251 | 7.5s |  |
| 785 | `movieclip_dispatchevent_selfadd` | 80 | 7.1s |  |
| 786 | `movieclip_dispatchevent_target` | 899 | 7.3s |  |
| 787 | `movieclip_displayevents` | 96 | 23.7s |  |
| 788 | `movieclip_displayevents_clickgoto` | 676 | 23.5s |  |
| 789 | `movieclip_displayevents_clickgoto2` | 2001 | 7.8s |  |
| 790 | `movieclip_displayevents_clickplay` | 575 | 7.4s |  |
| 791 | `movieclip_displayevents_clicksymbol` | 562 | 7.6s |  |
| 792 | `movieclip_displayevents_constructframegoto` | 140 | 7.6s |  |
| 793 | `movieclip_displayevents_constructframeplay` | 50 | 7.6s |  |
| 794 | `movieclip_displayevents_constructframesymbol` | 144 | 7.4s |  |
| 795 | `movieclip_displayevents_dblhandler` | 21 | 7.2s |  |
| 796 | `movieclip_displayevents_enterframegoto` | 149 | 7.6s |  |
| 797 | `movieclip_displayevents_enterframeplay` | 48 | 7.5s |  |
| 798 | `movieclip_displayevents_enterframesymbol` | 149 | 24.1s |  |
| 799 | `movieclip_displayevents_exitframegoto` | 106 | 7.5s |  |
| 800 | `movieclip_displayevents_exitframeplay` | 44 | 32.9s |  |
| 801 | `movieclip_displayevents_exitframesymbol` | 135 | 33.1s |  |
| 802 | `movieclip_displayevents_looping` | 63 | 33.3s |  |
| 803 | `movieclip_displayevents_stopped` | 113 | 33.5s |  |
| 804 | `movieclip_displayevents_swap` | 96 | 9.5s |  |
| 805 | `movieclip_displayevents_timeline` | 128 | 33.3s |  |
| 806 | `movieclip_drawrect` | 54 | 9.4s |  |
| 807 | `movieclip_frameconstruct_skipped` | 9 | 9.2s |  |
| 808 | `movieclip_goto_during_frame_script` | 15 | 9.4s |  |
| 809 | `movieclip_goto_overwrite` | 14 | 33.0s |  |
| 810 | `movieclip_goto_scene_last_frame_int` | 1 | 33.0s |  |
| 811 | `movieclip_goto_scene_last_frame_label` | 1 | 3.0s |  |
| 812 | `movieclip_gotoandplay` | 15 | 33.0s |  |
| 813 | `movieclip_gotoandstop` | 13 | 9.3s |  |
| 814 | `movieclip_gotoandstop_children` | 4 | 9.3s |  |
| 815 | `movieclip_gotoandstop_framescripts1` | 4 | 9.2s |  |
| 816 | `movieclip_gotoandstop_framescripts2` | 4 | 3.1s |  |
| 817 | `movieclip_gotoandstop_framescripts_self` | 7 | 32.5s |  |
| 818 | `movieclip_gotoandstop_queueing` | 12 | 9.5s |  |
| 819 | `movieclip_hittest` | 67 | 9.5s |  |
| 820 | `movieclip_next_frame` | 2 | 9.2s |  |
| 821 | `movieclip_next_scene` | 6 | 9.3s |  |
| 822 | `movieclip_play` | 3 | 3.1s |  |
| 823 | `movieclip_prev_frame` | 3 | 9.2s |  |
| 824 | `movieclip_prev_scene` | 7 | 9.3s |  |
| 825 | `movieclip_properties` | 79 | 33.2s |  |
| 826 | `movieclip_queued_noop_goto_swf10` | 9 | 9.2s |  |
| 827 | `movieclip_queued_noop_goto_swf9` | 7 | 1.4s |  |
| 828 | `movieclip_scenes` | 11 | 9.2s |  |
| 829 | `movieclip_soundtransform` | 831 | 34.9s |  |
| 830 | `movieclip_stop` | 1 | 9.1s |  |
| 831 | `movieclip_super_is_symbol` | 20 | 9.6s |  |
| 832 | `movieclip_symbol_constr` | 8 | 9.5s |  |
| 833 | `movieclip_text_mousedown` | 1 | 9.5s |  |
| 834 | `movieclip_willtrigger` | 5 | 9.5s |  |
| 835 | `multiply` | 1058 | 20.3s |  |
| 836 | `namespace_constr` | 253 | 9.7s |  |
| 837 | `namespace_constr_args` | 1 | 9.2s |  |
| 838 | `namespace_enumeration_order` | 7 | 32.7s |  |
| 839 | `nan_scale` | 9 | 9.2s |  |
| 840 | `native_menu_basic` | 19 | 35.2s |  |
| 841 | `navigateToURL_target_normalize` | 107 | 35.8s |  |
| 842 | `negate` | 30 | 9.3s |  |
| 843 | `negative_volume_panned` | 0 | 30.7s |  |
| 844 | `nested_iteration` | 11 | 9.2s |  |
| 845 | `net_getClassByAlias` | 3 | 9.2s |  |
| 846 | `net_navigateToURL` | 57 | 37.1s |  |
| 847 | `net_stream_play_options` | 6 | 10.0s |  |
| 848 | `netconnection_call_with_responder` | 6 | 33.7s |  |
| 849 | `netconnection_close` | 55 | 10.0s |  |
| 850 | `netconnection_properties` | 78 | 10.0s |  |
| 851 | `netconnection_send_remote` | 50 | 10.2s |  |
| 852 | `netconnection_serialize_arrays` | 6 | 9.9s |  |
| 853 | `netfilterevent` | 10 | 9.9s |  |
| 854 | `netstream_client` | 10 | 10.1s |  |
| 855 | `netstream_connect` | 7 | 9.9s |  |
| 856 | `netstream_flv_date` | 4 | 10.5s |  |
| 857 | `netstream_play_flv` | 16 | 38.4s |  |
| 858 | `netstream_play_stop_replay` | 11 | 37.0s |  |
| 859 | `netstream_seek_flv` | 49 | 33.9s |  |
| 860 | `newactivation_in_script_init` | 3 | 9.8s |  |
| 861 | `newclass_mismatched` | 4 | 9.8s |  |
| 862 | `newclass_twice` | 3 | 9.8s |  |
| 863 | `nonconflicting_declarations` | 0 | 9.9s |  |
| 864 | `null_void_types` | 8 | 9.9s |  |
| 865 | `number_autoconv` | 21 | 3.8s |  |
| 866 | `number_autoconv_amf` | 132 | 9.9s |  |
| 867 | `number_autoconv_array_sort_32bit` | 1 | 9.8s |  |
| 868 | `number_constr` | 58 | 10.0s |  |
| 869 | `number_convert_edge_cases` | 180 | 33.3s |  |
| 870 | `number_to_string` | 353 | 10.5s |  |
| 871 | `number_toexponential` | 378 | 10.0s |  |
| 872 | `number_toexponential2` | 35 | 9.9s |  |
| 873 | `number_tofixed` | 378 | 9.8s |  |
| 874 | `number_toprecision` | 350 | 9.9s |  |
| 875 | `number_tostring` | 1050 | 10.1s |  |
| 876 | `obfuscated_class_names` | 3 | 9.9s |  |
| 877 | `object_enumeration` | 10 | 9.9s |  |
| 878 | `object_prototype` | 4 | 9.9s |  |
| 879 | `object_to_locale_string` | 2 | 9.9s |  |
| 880 | `object_to_string` | 2 | 3.6s |  |
| 881 | `object_value_of` | 2 | 3.6s |  |
| 882 | `op_coerce` | 54 | 3.8s |  |
| 883 | `op_coerce_x` | 54 | 9.9s |  |
| 884 | `op_escxattr` | 2 | 9.8s |  |
| 885 | `op_escxelem` | 2 | 9.9s |  |
| 886 | `op_lookupswitch` | 4 | 9.9s |  |
| 887 | `optimize_coerce` | 1 | 9.8s |  |
| 888 | `orphan_movie_complex` | 80 | 10.5s |  |
| 889 | `orphan_movie_reorder` | 111 | 33.8s |  |
| 890 | `orphan_removeobject` | 636 | 34.4s |  |
| 891 | `package_namespace` | 7 | 7.2s |  |
| 892 | `param_default_value_has_zero_cpool_index` | 1 | 7.1s |  |
| 893 | `parent_early_access_child` | 16 | 25.7s |  |
| 894 | `parse_float` | 81 | 7.3s |  |
| 895 | `parse_float_swf10` | 81 | 7.0s |  |
| 896 | `parse_int` | 135 | 7.5s |  |
| 897 | `perspective_projection` | 1443 | 25.8s |  |
| 898 | `perspective_projection_basic` | 40 | 7.2s |  |
| 899 | `perspective_projection_center` | 34 | 7.3s |  |
| 900 | `pixelbender_ceil` | 77 | 7.2s |  |
| 901 | `pixelbender_conditional` | 138 | 7.4s |  |
| 902 | `pixelbender_conversions` | 270 | 7.4s |  |
| 903 | `pixelbender_dithering` | 8 | 30.9s |  |
| 904 | `pixelbender_div` | 36 | 7.3s |  |
| 905 | `pixelbender_effect_BlurredFocus` | 0 | 32.4s |  |
| 906 | `pixelbender_effect_glassDisplace` | 0 | 12.3s |  |
| 907 | `pixelbender_effect_glassDisplace_shaderfilter` | 4 | 29.4s |  |
| 908 | `pixelbender_effect_smudge` | 0 | 10.1s |  |
| 909 | `pixelbender_effect_tintype` | 0 | 9.4s |  |
| 910 | `pixelbender_effect_twirl` | 0 | 10.6s |  |
| 911 | `pixelbender_eof` | 7 | 7.1s |  |
| 912 | `pixelbender_images` | 0 | 9.1s |  |
| 913 | `pixelbender_input` | 103 | 28.5s |  |
| 914 | `pixelbender_logicalnot` | 20 | 7.1s |  |
| 915 | `pixelbender_malformed_data` | 190 | 25.9s |  |
| 916 | `pixelbender_multiple_out_params` | 1 | 2.4s |  |
| 917 | `pixelbender_no_out_param` | 6 | 7.1s |  |
| 918 | `pixelbender_ordered_dither` | 16 | 25.7s |  |
| 919 | `pixelbender_outputs` | 13 | 7.3s |  |
| 920 | `pixelbender_padding_bytes` | 22 | 7.1s |  |
| 921 | `pixelbender_param_qualifier` | 512 | 7.2s |  |
| 922 | `pixelbender_parameters` | 1563 | 7.5s |  |
| 923 | `pixelbender_parameters_bool` | 240 | 7.4s |  |
| 924 | `pixelbender_parameters_int_vs_bool` | 54 | 7.2s |  |
| 925 | `pixelbender_parse_errors` | 6 | 7.2s |  |
| 926 | `pixelbender_rsqrt` | 24 | 7.2s |  |
| 927 | `pixelbender_select_kinds` | 8 | 7.3s |  |
| 928 | `pixelbender_shaderdata` | 49 | 7.2s |  |
| 929 | `pixelbender_shaderdata_setter` | 99 | 7.4s |  |
| 930 | `pixelbender_shaderjob_output_channels` | 16 | 25.5s |  |
| 931 | `pixelbender_sign` | 60 | 7.3s |  |
| 932 | `pixelbender_vector_output` | 11 | 7.3s |  |
| 933 | `place_and_lookup/swf10` | 33 | 7.2s |  |
| 934 | `place_and_lookup/swf9` | 33 | 1.1s |  |
| 935 | `place_multiple` | 17 | 7.3s |  |
| 936 | `place_object_replace` | 9 | 25.9s |  |
| 937 | `place_object_replace_2` | 24 | 34.0s |  |
| 938 | `place_object_same_depth_frame` | 1 | 10.2s |  |
| 939 | `point` | 132 | 10.8s |  |
| 940 | `primitive_edge_cases` | 1 | 33.9s |  |
| 941 | `primitive_keys` | 54 | 10.1s |  |
| 942 | `primitive_toString` | 277 | 10.3s |  |
| 943 | `primitive_valueOf` | 285 | 9.9s |  |
| 944 | `print_job_options` | 3 | 10.1s |  |
| 945 | `property_is_enumerable` | 114 | 11.3s |  |
| 946 | `property_is_enumerable_reset` | 23 | 10.1s |  |
| 947 | `property_priority` | 22 | 10.5s |  |
| 948 | `property_priority_chained` | 4 | 10.0s |  |
| 949 | `property_priority_definition_names_order` | 2 | 10.4s |  |
| 950 | `property_priority_three_level` | 6 | 10.2s |  |
| 951 | `propertyisenumerable_namespaces` | 6 | 10.1s |  |
| 952 | `prototype_set_null` | 7 | 10.0s |  |
| 953 | `proxy_callproperty` | 24 | 10.1s |  |
| 954 | `proxy_deleteproperty` | 64 | 10.2s |  |
| 955 | `proxy_enumeration` | 34 | 10.1s |  |
| 956 | `proxy_getproperty` | 77 | 10.2s |  |
| 957 | `proxy_hasownproperty` | 8 | 10.0s |  |
| 958 | `proxy_hasproperty` | 32 | 10.2s |  |
| 959 | `proxy_not_overridden` | 54 | 10.1s |  |
| 960 | `proxy_serialize` | 9 | 10.1s |  |
| 961 | `proxy_setproperty` | 42 | 10.2s |  |
| 962 | `qname_as_lazy_name_attribute_multiname` | 1 | 10.0s |  |
| 963 | `qname_constr` | 32 | 10.2s |  |
| 964 | `qname_constr_namespace` | 24 | 10.1s |  |
| 965 | `qname_enumeration` | 9 | 10.1s |  |
| 966 | `qname_indexing` | 23 | 10.2s |  |
| 967 | `qname_tostring` | 25 | 10.2s |  |
| 968 | `qname_valueof` | 29 | 10.2s |  |
| 969 | `rectangle` | 1094 | 11.0s |  |
| 970 | `regexp_constr` | 148 | 10.4s |  |
| 971 | `regexp_exec` | 19 | 10.2s |  |
| 972 | `regexp_extended` | 47 | 10.0s |  |
| 973 | `regexp_multiargs` | 1 | 10.0s |  |
| 974 | `regexp_test` | 27 | 3.9s |  |
| 975 | `regexp_toString` | 10 | 10.2s |  |
| 976 | `register_script_refresh` | 35 | 34.8s |  |
| 977 | `remove_child_clear_field` | 88 | 10.4s |  |
| 978 | `remove_dobj` | 3 | 10.0s |  |
| 979 | `resolve_order` | 4 | 10.1s |  |
| 980 | `responder_null_callbacks` | 1 | 20.5s |  |
| 981 | `rng` | 1 | 7.2s |  |
| 982 | `rootless` | 42 | 6.4s |  |
| 983 | `rshift` | 1058 | 12.6s |  |
| 984 | `rtqname_not_namespace` | 12 | 6.3s |  |
| 985 | `sandbox_type_inherited` | 2 | 6.6s |  |
| 986 | `sandbox_type_local_file` | 1 | 6.2s |  |
| 987 | `sandbox_type_local_network` | 1 | 6.2s |  |
| 988 | `scene_constr` | 8 | 6.2s |  |
| 989 | `scope_optimizations` | 4 | 6.3s |  |
| 990 | `scopes_dont_cache/order-1` | 1 | 20.8s |  |
| 991 | `scopes_dont_cache/order-2` | 1 | 0.9s |  |
| 992 | `security_domain_current` | 2 | 2.8s |  |
| 993 | `selection` | 239 | 6.9s |  |
| 994 | `selection_onsetfocus_mixed_avm` | 5 | 21.0s |  |
| 995 | `set_local_0` | 31 | 6.3s |  |
| 996 | `set_property_is_enumerable` | 85 | 6.6s |  |
| 997 | `shaderparameter_value` | 4 | 6.2s |  |
| 998 | `shape_drawrect` | 54 | 6.3s |  |
| 999 | `shared_object` | 20 | 6.5s |  |
| 1000 | `shared_object__reload` | 41 | 0.9s |  |
| 1001 | `shared_object_get_local_error` | 21 | 6.4s |  |
| 1002 | `shared_object_no_root` | 3 | 6.3s |  |
| 1003 | `simplebutton_added_to_stage` | 45 | 21.0s |  |
| 1004 | `simplebutton_childevents` | 86 | 21.3s |  |
| 1005 | `simplebutton_childevents_nested` | 54 | 6.6s |  |
| 1006 | `simplebutton_childevents_sprite` | 13 | 6.4s |  |
| 1007 | `simplebutton_childprops` | 144 | 6.6s |  |
| 1008 | `simplebutton_childshuffle` | 23 | 6.3s |  |
| 1009 | `simplebutton_constr` | 36 | 6.6s |  |
| 1010 | `simplebutton_constr_childevents` | 48 | 6.7s |  |
| 1011 | `simplebutton_constr_params` | 42 | 6.5s |  |
| 1012 | `simplebutton_mouseenabled` | 26 | 6.4s |  |
| 1013 | `simplebutton_multi_children` | 19 | 6.4s |  |
| 1014 | `simplebutton_soundtransform` | 887 | 22.1s |  |
| 1015 | `simplebutton_structure` | 27 | 6.6s |  |
| 1016 | `simplebutton_symbolclass` | 68 | 6.6s |  |
| 1017 | `slot_disp_id_shared_numbering` | 1 | 20.7s |  |
| 1018 | `slots_force_autoassigned` | 1 | 6.4s |  |
| 1019 | `socket_after_disconnect` | 1 | 6.5s |  |
| 1020 | `socket_close` | 2 | 35.7s |  |
| 1021 | `socket_connect` | 4 | 10.4s |  |
| 1022 | `socket_errors` | 56 | 10.9s |  |
| 1023 | `socket_read_big` | 48 | 10.5s |  |
| 1024 | `socket_read_little` | 48 | 3.9s |  |
| 1025 | `socket_read_write_object` | 8 | 10.4s |  |
| 1026 | `socket_write_big` | 15 | 10.6s |  |
| 1027 | `socket_write_little` | 14 | 10.5s |  |
| 1028 | `sound_constructor_with_args` | 6 | 10.8s |  |
| 1029 | `sound_embeddedprops` | 26 | 10.8s |  |
| 1030 | `sound_load_multiple` | 19 | 11.9s |  |
| 1031 | `sound_play` | 19 | 10.9s |  |
| 1032 | `sound_rootless` | 7 | 10.5s |  |
| 1033 | `sound_valueof` | 33 | 10.7s |  |
| 1034 | `soundchannel_position_after_end` | 6 | 33.0s |  |
| 1035 | `soundchannel_soundtransform` | 835 | 38.5s |  |
| 1036 | `soundchannel_soundtransform_exists` | 5 | 35.7s |  |
| 1037 | `soundchannel_stop` | 8 | 36.5s |  |
| 1038 | `soundmixer_buffertime` | 5 | 10.8s |  |
| 1039 | `soundmixer_soundtransform` | 900 | 13.3s |  |
| 1040 | `soundmixer_stopall` | 6 | 36.6s |  |
| 1041 | `soundtransform` | 442 | 11.3s |  |
| 1042 | `space_justifier_clone` | 12 | 4.1s |  |
| 1043 | `sprite_with_frames` | 0 | 42.8s |  |
| 1044 | `stage3d_agal_cross_product` | 0 | 40.8s |  |
| 1045 | `stage3d_agal_upload_errors` | 66 | 43.5s |  |
| 1046 | `stage3d_bitmap` | 0 | 43.9s |  |
| 1047 | `stage3d_blend` | 81 | 42.2s |  |
| 1048 | `stage3d_context3d_string_args` | 158 | 12.2s |  |
| 1049 | `stage3d_errors` | 7 | 10.8s |  |
| 1050 | `stage3d_errors_atf` | 3 | 12.6s |  |
| 1051 | `stage3d_errors_swf_29` | 6 | 10.9s |  |
| 1052 | `stage3d_float1_index` | 0 | 39.9s |  |
| 1053 | `stage3d_fractal` | 0 | 42.4s |  |
| 1054 | `stage3d_ignore_sampler_override` | 0 | 40.7s |  |
| 1055 | `stage3d_missing_vertex_stream` | 37 | 10.9s |  |
| 1056 | `stage3d_multistage_triangle` | 3 | 14.8s |  |
| 1057 | `stage3d_program_constants_bytearray_be` | 0 | 42.3s |  |
| 1058 | `stage3d_program_constants_bytearray_le` | 0 | 15.0s |  |
| 1059 | `stage3d_program_constants_invalid_input` | 21 | 12.0s |  |
| 1060 | `stage3d_raytrace` | 0 | 46.3s |  |
| 1061 | `stage3d_rotating_cube` | 0 | 15.1s |  |
| 1062 | `stage3d_sampler` | 0 | 9.9s |  |
| 1063 | `stage3d_sampler_partial_upload` | 0 | 9.5s |  |
| 1064 | `stage3d_stencil` | 0 | 31.4s |  |
| 1065 | `stage3d_texture` | 0 | 33.7s |  |
| 1066 | `stage3d_texture_bytearray` | 0 | 10.9s |  |
| 1067 | `stage3d_texture_bytearray_compressed_alpha` | 0 | 10.2s |  |
| 1068 | `stage3d_texture_bytearray_compressed_raw_alpha` | 0 | 11.0s |  |
| 1069 | `stage3d_triangle` | 0 | 9.7s |  |
| 1070 | `stage3d_triangle_bytes4` | 0 | 9.7s |  |
| 1071 | `stage3d_triangle_float1` | 0 | 9.7s |  |
| 1072 | `stage3d_triangle_index_upload` | 0 | 9.7s |  |
| 1073 | `stage3d_x_y` | 22 | 7.2s |  |
| 1074 | `stage_access` | 10 | 2.5s |  |
| 1075 | `stage_display_state` | 6 | 7.2s |  |
| 1076 | `stage_displayobject_properties` | 24 | 7.2s |  |
| 1077 | `stage_domain_getQualifiedDefinitionNames` | 5 | 7.2s |  |
| 1078 | `stage_framerate_nan` | 7 | 21.1s |  |
| 1079 | `stage_framerate_negative` | 6 | 7.2s |  |
| 1080 | `stage_framerate_zero` | 6 | 7.2s |  |
| 1081 | `stage_invalidate` | 38 | 7.4s |  |
| 1082 | `stage_loaderinfo_properties` | 24 | 26.2s |  |
| 1083 | `stage_mousechildren` | 2 | 7.2s |  |
| 1084 | `stage_mouseenabled` | 15 | 7.2s |  |
| 1085 | `stage_overriden_setters` | 31 | 7.3s |  |
| 1086 | `stage_properties` | 30 | 7.2s |  |
| 1087 | `stage_properties2` | 213 | 7.5s |  |
| 1088 | `stage_scale_factor` | 12 | 30.5s |  |
| 1089 | `stage_stage3Ds_vector` | 1 | 7.2s |  |
| 1090 | `static_length` | 24 | 7.4s |  |
| 1091 | `static_text` | 3 | 7.5s |  |
| 1092 | `static_var_with_this_in_ctor` | 2 | 7.3s |  |
| 1093 | `statictext_text` | 8 | 7.6s |  |
| 1094 | `stored_properties` | 11 | 7.6s |  |
| 1095 | `strict_equality` | 34 | 7.6s |  |
| 1096 | `string_call` | 13 | 7.5s |  |
| 1097 | `string_case` | 23 | 7.5s |  |
| 1098 | `string_char_at` | 27 | 7.5s |  |
| 1099 | `string_char_code_at` | 28 | 7.4s |  |
| 1100 | `string_concat_fromcharcode` | 37 | 7.6s |  |
| 1101 | `string_constr` | 25 | 7.6s |  |
| 1102 | `string_indexof_lastindexof` | 87 | 7.7s |  |
| 1103 | `string_length` | 16 | 7.4s |  |
| 1104 | `string_locale_compare` | 39 | 7.7s |  |
| 1105 | `string_match` | 51 | 7.6s |  |
| 1106 | `string_relational_compare` | 4 | 7.3s |  |
| 1107 | `string_replace` | 51 | 24.9s |  |
| 1108 | `string_search` | 41 | 23.6s |  |
| 1109 | `string_slice_substr_substring` | 170 | 8.2s |  |
| 1110 | `string_split` | 29 | 7.7s |  |
| 1111 | `string_substr_negative` | 21 | 7.5s |  |
| 1112 | `string_substr_weird` | 182 | 7.7s |  |
| 1113 | `stylesheet` | 221 | 7.9s |  |
| 1114 | `stylesheet_parse_color` | 69 | 7.3s |  |
| 1115 | `stylesheet_transform` | 307 | 7.4s |  |
| 1116 | `sub_super_same_field` | 12 | 2.9s |  |
| 1117 | `subclass_superclass_linked_symbol` | 4 | 7.7s |  |
| 1118 | `subtract` | 1058 | 14.3s |  |
| 1119 | `super_get_call` | 12 | 7.2s |  |
| 1120 | `supercall_two_classobjects` | 2 | 7.2s |  |
| 1121 | `supercalls_coerce` | 8 | 7.0s |  |
| 1122 | `supercalls_weird` | 2 | 7.2s |  |
| 1123 | `superinterface_call` | 20 | 7.2s |  |
| 1124 | `superinterface_instanceof` | 18 | 7.1s |  |
| 1125 | `swf8` | 1 | 7.0s |  |
| 1126 | `swf_10_queued_goto_scripts_construct` | 52 | 24.0s |  |
| 1127 | `swf_9_goto_in_construct_frame` | 19 | 7.3s |  |
| 1128 | `swf_9_goto_in_enter_frame` | 17 | 7.4s |  |
| 1129 | `swf_9_goto_in_enter_frame_handler` | 19 | 7.4s |  |
| 1130 | `swf_9_goto_in_enter_frame_simple` | 15 | 7.1s |  |
| 1131 | `swf_9_goto_in_exit_frame_handler` | 19 | 1.3s |  |
| 1132 | `swf_9_goto_in_removed_from_stage_handler` | 19 | 7.2s |  |
| 1133 | `swf_9_queued_goto_scripts` | 6 | 22.6s |  |
| 1134 | `swf_9_queued_goto_scripts_construct` | 28 | 1.3s |  |
| 1135 | `swf_9_versioning` | 2 | 6.9s |  |
| 1136 | `swf_wrong_frame_count` | 38 | 7.2s |  |
| 1137 | `swf_wrong_frame_count_isplaying` | 22 | 6.9s |  |
| 1138 | `symbol_class_binary_data` | 8 | 6.9s |  |
| 1139 | `symbol_class_conflict` | 4 | 25.8s |  |
| 1140 | `symbol_class_root_not_zero` | 1 | 6.8s |  |
| 1141 | `symbolclass_invalid_utf8` | 2 | 7.0s |  |
| 1142 | `system_exit` | 3 | 7.0s |  |
| 1143 | `system_setclipboard_null` | 1 | 7.1s |  |
| 1144 | `tab_ordering_arrows` | 998 | 24.4s |  |
| 1145 | `tab_ordering_automatic_advanced` | 184 | 7.6s |  |
| 1146 | `tab_ordering_automatic_basic` | 45 | 7.1s |  |
| 1147 | `tab_ordering_children` | 116 | 7.3s |  |
| 1148 | `tab_ordering_custom_basic` | 34 | 27.4s |  |
| 1149 | `tab_ordering_properties` | 732 | 7.7s |  |
| 1150 | `tab_ordering_stage_tab_children` | 32 | 7.3s |  |
| 1151 | `tab_ordering_stage_tab_children_remove_root` | 5 | 7.2s |  |
| 1152 | `tab_ordering_tabbable` | 47 | 7.4s |  |
| 1153 | `tabstop_properties` | 105 | 26.4s |  |
| 1154 | `text_element_basic` | 34 | 7.4s |  |
| 1155 | `text_engine_fontdescription` | 27 | 7.4s |  |
| 1156 | `text_engine_groupelement` | 64 | 8.0s |  |
| 1157 | `text_run` | 7 | 7.2s |  |
| 1158 | `textblock_createline_errors` | 23 | 7.5s |  |
| 1159 | `textblock_createline_fte` | 9 | 26.4s |  |
| 1160 | `textblock_properties` | 118 | 7.7s |  |
| 1161 | `textblock_recreate_text_line_width` | 5 | 7.4s |  |
| 1162 | `textblock_releaselines` | 752 | 8.4s |  |
| 1163 | `textbox_click` | 37 | 25.8s |  |
| 1164 | `textfield_default_text_format_null` | 20 | 7.2s |  |
| 1165 | `textfield_event` | 66 | 7.5s |  |
| 1166 | `textfield_focusin_event` | 9 | 7.2s |  |
| 1167 | `textfield_get_text_format_args` | 567 | 7.3s |  |
| 1168 | `textfield_input_dead_keys_windows` | 15 | 7.3s |  |
| 1169 | `textfield_input_events` | 25 | 19.5s |  |
| 1170 | `textfield_set_text_format_args` | 904 | 7.4s |  |
| 1171 | `textfield_unload` | 39 | 25.7s |  |
| 1172 | `textformat` | 1134 | 7.3s |  |
| 1173 | `textformat_display` | 14 | 7.2s |  |
| 1174 | `textformat_font_max_length` | 4 | 2.4s |  |
| 1175 | `textjustifier_locale` | 132 | 7.3s |  |
| 1176 | `textline_atom_index_at_char_index` | 40 | 7.9s |  |
| 1177 | `textline_has_tabs` | 47 | 7.2s |  |
| 1178 | `textline_inapplicable_properties` | 10 | 7.2s |  |
| 1179 | `textline_metrics` | 20 | 7.2s |  |
| 1180 | `textline_name` | 1 | 7.1s |  |
| 1181 | `textline_raw_text_length` | 30 | 7.1s |  |
| 1182 | `textline_splitting_basic` | 76 | 7.2s |  |
| 1183 | `textline_throwerror` | 30 | 7.2s |  |
| 1184 | `textline_validity` | 162 | 7.3s |  |
| 1185 | `throw` | 3 | 7.2s |  |
| 1186 | `timeline_scripts` | 3 | 25.6s |  |
| 1187 | `timer` | 90 | 8.2s |  |
| 1188 | `timer_checks_per_frame` | 6 | 7.6s |  |
| 1189 | `timer_events` | 3 | 7.3s |  |
| 1190 | `timer_finished` | 11 | 2.6s |  |
| 1191 | `timer_invalid_delay` | 30 | 7.2s |  |
| 1192 | `timer_reset` | 8 | 26.1s |  |
| 1193 | `timer_setdelay` | 5 | 24.7s |  |
| 1194 | `timer_tie_order` | 64 | 2.2s |  |
| 1195 | `timer_timeout_ids` | 11 | 1.7s |  |
| 1196 | `trace` | 12 | 1.7s |  |
| 1197 | `truthiness` | 30 | 1.7s |  |
| 1198 | `try_catch` | 11 | 1.7s |  |
| 1199 | `try_catch_typed` | 12 | 1.7s |  |
| 1200 | `typeof` | 30 | 1.7s |  |
| 1201 | `uint_constr` | 92 | 1.8s |  |
| 1202 | `uint_toexponential` | 1215 | 1.7s |  |
| 1203 | `uint_tofixed` | 1215 | 1.7s |  |
| 1204 | `uint_toprecision` | 1125 | 1.7s |  |
| 1205 | `uint_tostring` | 3375 | 1.7s |  |
| 1206 | `uncaught_error_basic` | 2 | 1.7s |  |
| 1207 | `unchecked_function` | 15 | 1.7s |  |
| 1208 | `unescape` | 28 | 1.7s |  |
| 1209 | `url_loader` | 25 | 1.7s |  |
| 1210 | `url_vars` | 27 | 1.7s |  |
| 1211 | `urlrequest` | 18 | 1.7s |  |
| 1212 | `urlstream_basic` | 5 | 1.7s |  |
| 1213 | `urshift` | 1058 | 1.7s |  |
| 1214 | `utils3d` | 7 | 1.8s |  |
| 1215 | `vector3d` | 397 | 1.7s |  |
| 1216 | `vector3d_near_equals` | 80 | 1.7s |  |
| 1217 | `vector_class` | 36 | 1.7s |  |
| 1218 | `vector_class_call` | 11 | 1.7s |  |
| 1219 | `vector_coercion` | 66 | 1.7s |  |
| 1220 | `vector_concat` | 90 | 1.7s |  |
| 1221 | `vector_constr` | 107 | 1.7s |  |
| 1222 | `vector_enumeration` | 5 | 1.7s |  |
| 1223 | `vector_every` | 92 | 1.7s |  |
| 1224 | `vector_filter` | 95 | 1.7s |  |
| 1225 | `vector_holes` | 24 | 1.7s |  |
| 1226 | `vector_indexing_cutoffs` | 18 | 1.7s |  |
| 1227 | `vector_indexof` | 302 | 1.7s |  |
| 1228 | `vector_insertat` | 270 | 1.7s |  |
| 1229 | `vector_int_access` | 4 | 1.7s |  |
| 1230 | `vector_int_delete` | 11 | 1.7s |  |
| 1231 | `vector_join` | 58 | 1.8s |  |
| 1232 | `vector_join_reentrant` | 96 | 1.7s |  |
| 1233 | `vector_lastindexof` | 302 | 1.7s |  |
| 1234 | `vector_legacy` | 10 | 1.7s |  |
| 1235 | `vector_map` | 85 | 1.7s |  |
| 1236 | `vector_object_final` | 1 | 1.7s |  |
| 1237 | `vector_object_toString` | 10 | 35.2s |  |
| 1238 | `vector_prototype_some` | 125 | 34.4s |  |
| 1239 | `vector_pushpop` | 255 | 11.8s |  |
| 1240 | `vector_reborrow_bug` | 10 | 10.0s |  |
| 1241 | `vector_removeat` | 172 | 11.5s |  |
| 1242 | `vector_reverse` | 232 | 11.6s |  |
| 1243 | `vector_shiftunshift` | 252 | 9.9s |  |
| 1244 | `vector_slice` | 331 | 12.1s |  |
| 1245 | `vector_sort` | 905 | 20.9s |  |
| 1246 | `vector_sort_arguments` | 355 | 10.2s |  |
| 1247 | `vector_splice` | 693 | 14.8s |  |
| 1248 | `vector_splice_fixed_bug_compat` | 4 | 10.2s |  |
| 1249 | `vector_tostring` | 79 | 11.0s |  |
| 1250 | `verification` | 8 | 10.3s |  |
| 1251 | `verify_abnormal_loop` | 1 | 10.1s |  |
| 1252 | `verify_dxns_without_flag` | 3 | 10.6s |  |
| 1253 | `verify_exception_target_two_jumps` | 1 | 10.1s |  |
| 1254 | `verify_exception_targets_edge_case` | 1 | 10.1s |  |
| 1255 | `verify_illegal_opcode` | 1 | 4.3s |  |
| 1256 | `verify_jump_to_middle_of_op` | 1 | 10.1s |  |
| 1257 | `verify_lookup_switch_edge_case` | 1 | 10.0s |  |
| 1258 | `verify_method_info_oob` | 1 | 1.5s |  |
| 1259 | `verify_stack` | 5 | 10.2s |  |
| 1260 | `verify_typecheck` | 4 | 3.9s |  |
| 1261 | `verify_unreachable_exception` | 2 | 10.0s |  |
| 1262 | `versioned_isplaying` | 2 | 10.2s |  |
| 1263 | `virtual_properties` | 16 | 10.4s |  |
| 1264 | `weird_number_bound_methods` | 12 | 10.3s |  |
| 1265 | `weird_superinterface_properties` | 2 | 10.1s |  |
| 1266 | `with` | 4 | 10.2s |  |
| 1267 | `worker_terminate` | 56 | 10.6s |  |
| 1268 | `wrong_arg_count` | 7 | 10.3s |  |
| 1269 | `xml_abstract_equality` | 36 | 10.5s |  |
| 1270 | `xml_advanced` | 52 | 10.1s |  |
| 1271 | `xml_appendchild` | 10 | 10.2s |  |
| 1272 | `xml_appendchild_swf_v21` | 13 | 4.2s |  |
| 1273 | `xml_as_attribute` | 9 | 10.1s |  |
| 1274 | `xml_attribute` | 35 | 10.3s |  |
| 1275 | `xml_attribute_name` | 40 | 10.2s |  |
| 1276 | `xml_basic` | 33 | 10.3s |  |
| 1277 | `xml_child` | 25 | 10.2s |  |
| 1278 | `xml_childindex` | 7 | 10.2s |  |
| 1279 | `xml_children` | 43 | 10.9s |  |
| 1280 | `xml_class_call` | 9 | 10.1s |  |
| 1281 | `xml_contains` | 197 | 10.4s |  |
| 1282 | `xml_copy` | 20 | 37.8s |  |
| 1283 | `xml_ctor_from_tostring` | 23 | 35.8s |  |
| 1284 | `xml_delete` | 114 | 10.6s |  |
| 1285 | `xml_descendants` | 83 | 10.8s |  |
| 1286 | `xml_duplicate_attribute` | 14 | 10.9s |  |
| 1287 | `xml_elements` | 6 | 10.8s |  |
| 1288 | `xml_equals_namespace_check` | 2 | 10.7s |  |
| 1289 | `xml_explicit_use_namespace` | 5 | 11.0s |  |
| 1290 | `xml_getdescendants_qname` | 21 | 10.7s |  |
| 1291 | `xml_has_property_via_in` | 26 | 10.8s |  |
| 1292 | `xml_hasownproperty` | 6 | 10.6s |  |
| 1293 | `xml_ignore_white` | 6 | 10.8s |  |
| 1294 | `xml_length` | 2 | 10.8s |  |
| 1295 | `xml_list_as_attribute` | 9 | 10.5s |  |
| 1296 | `xml_list_concat` | 20 | 10.7s |  |
| 1297 | `xml_list_ctor_errors` | 34 | 10.5s |  |
| 1298 | `xml_list_delete_clear_parent` | 6 | 10.5s |  |
| 1299 | `xml_list_enumerate` | 4 | 10.4s |  |
| 1300 | `xml_many_namespace_declarations` | 2 | 10.4s |  |
| 1301 | `xml_methods_settings` | 3 | 10.7s |  |
| 1302 | `xml_mismatched_tag` | 45 | 10.6s |  |
| 1303 | `xml_namespace` | 39 | 4.3s |  |
| 1304 | `xml_namespace_methods` | 245 | 11.1s |  |
| 1305 | `xml_namespaced_property` | 7 | 10.5s |  |
| 1306 | `xml_no_namespace` | 1 | 10.4s |  |
| 1307 | `xml_nodekind` | 3 | 10.6s |  |
| 1308 | `xml_normalize` | 35 | 10.9s |  |
| 1309 | `xml_notification_bubbling` | 361 | 11.0s |  |
| 1310 | `xml_parent` | 8 | 10.7s |  |
| 1311 | `xml_set_children` | 17 | 11.0s |  |
| 1312 | `xml_set_name` | 34 | 10.9s |  |
| 1313 | `xml_settings` | 6 | 4.2s |  |
| 1314 | `xml_simple_complex_content` | 47 | 11.1s |  |
| 1315 | `xml_socket` | 11 | 11.0s |  |
| 1316 | `xml_text` | 7 | 10.8s |  |
| 1317 | `xml_tostring` | 6 | 10.9s |  |
| 1318 | `xml_tostring_namespace` | 12 | 10.8s |  |
| 1319 | `xml_unescaping` | 23 | 11.1s |  |
| 1320 | `xml_unescaping_nul_char_ref` | 19 | 11.1s |  |
| 1321 | `xml_weird_ignores` | 54 | 10.9s |  |
| 1322 | `xml_wildcard` | 11 | 10.9s |  |
| 1323 | `xmldocument` | 254 | 10.7s |  |
| 1324 | `xmldocument_tostring` | 32 | 10.8s |  |
| 1325 | `xmlnode` | 3540 | 10.7s |  |
| 1326 | `zero_frame_clip` | 3 | 11.7s |  |

## Ruffle-Matched Tests

**33 tests promoted** — our diffs against Flash's `output.txt` are a proper subset of Ruffle's diffs against the same file (i.e. we are at least as good as Ruffle on every line of these tests). Each carries `known_failure = true` upstream with a sidecar `output.ruffle.txt`.

| # | Test | Our diffs | Ruffle diffs | Duration | Notes |
|---|------|-----------|--------------|----------|-------|
| 1 | `amf0_date_xml_reference` | 2 | 10 | 10.5s |  |
| 2 | `array_sort_swf10_64bit` | 1 | 1 | 0.9s |  |
| 3 | `bitmapdata_generatefilterrect_offset_up` | 10 | 10 | 10.2s |  |
| 4 | `blend_transform` | 1 | 1 | 10.5s |  |
| 5 | `bounds_mode` | 6 | 6 | 10.9s |  |
| 6 | `bytearray_read_write_bytes` | 772 | 772 | 11.4s |  |
| 7 | `coerce_property` | 1 | 3 | 9.6s |  |
| 8 | `coerce_to_primitive_side_effects_with_nulls` | 4 | 4 | 9.6s |  |
| 9 | `dictionary_weak_keys` | 1 | 1 | 25.2s |  |
| 10 | `displayobject_rotation_z` | 6 | 6 | 9.4s |  |
| 11 | `displayobjectcontainer_stopallmovieclips_nonconstructed` | 15 | 15 | 31.0s |  |
| 12 | `edittext_device_transform_layout` | 20 | 20 | 9.4s |  |
| 13 | `edittext_set_text_same_after_edits` | 48 | 52 | 7.2s |  |
| 14 | `edittext_tab_stops` | 6 | 6 | 7.4s |  |
| 15 | `error_1034_debug_string` | 19 | 19 | 9.4s |  |
| 16 | `gradient_values_readback` | 12 | 12 | 10.6s |  |
| 17 | `loader_events_2` | 30 | 30 | 9.5s |  |
| 18 | `number_convert_errors` | 706 | 706 | 10.2s |  |
| 19 | `primitive_bound_methods` | 1 | 1 | 10.2s |  |
| 20 | `simplebutton_childevents_multichild` | 101 | 101 | 6.5s |  |
| 21 | `simplebutton_childevents_script_order` | 4 | 4 | 6.7s |  |
| 22 | `slot_holes_fail` | 1 | 1 | 6.3s |  |
| 23 | `slot_id_exceeds_trait_count` | 3 | 3 | 6.3s |  |
| 24 | `soundchannel_position` | 74 | 74 | 36.9s |  |
| 25 | `soundchannel_soundcomplete` | 10 | 10 | 10.9s |  |
| 26 | `sprite_dropTarget` | 15 | 15 | 10.7s |  |
| 27 | `swf_9_goto_in_added_handler` | 7 | 7 | 23.2s |  |
| 28 | `swf_9_goto_in_added_handler_order` | 13 | 13 | 7.5s |  |
| 29 | `swf_9_goto_in_added_to_stage_handler` | 7 | 7 | 7.2s |  |
| 30 | `swf_9_goto_in_frame_constructed_handler` | 4 | 5 | 1.3s |  |
| 31 | `textblock_line_changes` | 42 | 44 | 7.7s |  |
| 32 | `textblock_recreateline` | 137 | 138 | 7.7s |  |
| 33 | `uncaught_errors_stringified` | 15 | 15 | 1.8s |  |

## Near-Passing Tests

Tests with output mismatch but >= 50% line match rate (low-hanging fruit).

**15 tests** within reach

| # | Test | Match Rate | Matching | Total | Diff Lines | Notes |
|---|------|------------|----------|-------|------------|-------|
| 1 | `loader_load` | 97.7% | 125 | 128 | 3 |  |
| 2 | `bitmapdata_palettemap_coercion` | 94.8% | 55 | 58 | 3 |  |
| 3 | `xml_list_put` | 92.1% | 2458 | 2668 | 210 |  |
| 4 | `get_qualified_class_name` | 91.7% | 22 | 24 | 2 |  |
| 5 | `get_qualified_super_class_name` | 81.8% | 18 | 22 | 4 |  |
| 6 | `displayobject_rotation_nan_mirrored` | 80.0% | 4 | 5 | 1 |  |
| 7 | `date_invalid` | 79.8% | 376 | 471 | 95 |  |
| 8 | `bitmapdata_palettemap_index` | 75.0% | 3 | 4 | 1 |  |
| 9 | `date_parse_formats` | 74.3% | 113 | 152 | 39 |  |
| 10 | `loader_image_root` | 73.3% | 33 | 45 | 12 |  |
| 11 | `displacementmapfilter_components` | 70.8% | 34 | 48 | 14 |  |
| 12 | `bom` | 66.7% | 6 | 9 | 3 |  |
| 13 | `simplebutton_properties` | 64.4% | 38 | 59 | 21 |  |
| 14 | `regexp_split_empty_match` | 61.4% | 162 | 264 | 102 |  |
| 15 | `verify_method_info_duplicate` | 50.0% | 1 | 2 | 1 |  |

## Segfaults

No segfaults.

## Runtime Errors

No runtime errors.

## Timeouts

No timeouts.

## All Output Mismatches

**32 tests** with output mismatch, sorted by match rate (best first)

| # | Test | Match Rate | Matching/Total | Actual | Expected | Notes |
|---|------|------------|----------------|--------|----------|-------|
| 1 | `loader_load` | 97.7% | 125/128 | 128 | 128 |  |
| 2 | `bitmapdata_palettemap_coercion` | 94.8% | 55/58 | 58 | 58 |  |
| 3 | `xml_list_put` | 92.1% | 2458/2668 | 2668 | 2668 |  |
| 4 | `get_qualified_class_name` | 91.7% | 22/24 | 24 | 24 |  |
| 5 | `get_qualified_super_class_name` | 81.8% | 18/22 | 22 | 22 |  |
| 6 | `displayobject_rotation_nan_mirrored` | 80.0% | 4/5 | 5 | 5 |  |
| 7 | `date_invalid` | 79.8% | 376/471 | 471 | 465 |  |
| 8 | `bitmapdata_palettemap_index` | 75.0% | 3/4 | 4 | 4 |  |
| 9 | `date_parse_formats` | 74.3% | 113/152 | 152 | 152 |  |
| 10 | `loader_image_root` | 73.3% | 33/45 | 45 | 45 |  |
| 11 | `displacementmapfilter_components` | 70.8% | 34/48 | 48 | 48 |  |
| 12 | `bom` | 66.7% | 6/9 | 9 | 9 |  |
| 13 | `simplebutton_properties` | 64.4% | 38/59 | 59 | 59 |  |
| 14 | `regexp_split_empty_match` | 61.4% | 162/264 | 264 | 264 |  |
| 15 | `verify_method_info_duplicate` | 50.0% | 1/2 | 1 | 2 |  |
| 16 | `regexp_input_anchors` | 41.1% | 86/209 | 209 | 209 |  |
| 17 | `displayobject_globaltolocal` | 37.8% | 17/45 | 45 | 45 |  |
| 18 | `bitmapdata_merge` | 34.5% | 426/1235 | 1115 | 1235 |  |
| 19 | `sandbox_type_remote` | 33.3% | 1/3 | 1 | 3 |  |
| 20 | `bitmapdata_compare` | 29.2% | 62/212 | 187 | 212 |  |
| 21 | `enum_string_values` | 26.3% | 199/757 | 690 | 757 |  |
| 22 | `displayobject_rotation_fixed_point` | 25.5% | 28/110 | 110 | 110 |  |
| 23 | `displayobject_scale_fixed_point` | 24.1% | 19/79 | 79 | 79 |  |
| 24 | `avm1_root` | 20.7% | 12/58 | 34 | 58 |  |
| 25 | `stage_align_scale_mode` | 19.4% | 28/144 | 84 | 144 |  |
| 26 | `bitmapdata_generatefilterrect` | 12.0% | 33/275 | 267 | 275 |  |
| 27 | `graphics_draw_graphics_data` | 7.2% | 24/333 | 199 | 333 |  |
| 28 | `graphics_data_properties` | 2.9% | 39/1346 | 643 | 1346 |  |
| 29 | `sprite_properties` | 1.4% | 1/72 | 7 | 72 |  |
| 30 | `graphics_path_swf_12` | 0.0% | 0/6 | 2 | 6 |  |
| 31 | `loader_applicationDomain` | 0.0% | 0/4 | 0 | 4 |  |
| 32 | `swz` | 0.0% | 0/2 | 0 | 2 |  |
