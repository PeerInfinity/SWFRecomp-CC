# SWFRecomp vs Ruffle vs Flash Player 32

**Generated:** 2026-12-23 21:14 UTC by CI (`scripts/generate_ruffle_comparison.py`, called from `scripts/ci/publish_results.sh`). Don't edit by hand, and don't regenerate it locally.

**Last publishing run:** https://github.com/PeerInfinity/SWFRecomp-CC/actions/runs/51429328803

Per test, for every upstream suite (AVM1 and AVM2): **our verdict** (trace output, `mode=graphics`), **Ruffle's own state** (the `known_failure` / `ignore` flags in the upstream `test.toml`), and **the golden's FP32 status** where a real Flash Player 32 capture exists. The project targets Flash Player 32, not Ruffle, so the FP32 column outranks the Ruffle one. Image comparisons are a separate track and are not graded here.

**This is not a head-to-head run.** Two things to keep in mind:

- **Ruffle's figure counts flags, not a run.** Its column reads the `known_failure` / `ignore` flags in each upstream `test.toml`. Those flags are Ruffle's own list of open bugs, kept by Ruffle's developers; Ruffle was not run here, and a test it would pass today may still carry a stale flag. Our column is a CI run, graded against Ruffle's goldens with the `flash_fixes` FP32 corrections applied.
- **This corpus is this project's development target, not a held-out benchmark.** Much of the runtime work was aimed at the failing rows of exactly these tests, so a high pass rate here says less about Flash content outside the corpus.

## How to read it

- **Ours:** `pass`; `rm` (`ruffle_matched`: fails its golden, but every line we get wrong Ruffle also gets wrong in its own `output.ruffle.txt`); `fail` (any other status).
- **Ruffle:** *passes* (no `known_failure` on the graded output); *known_failure* (KF, including `.panic`); *doesn't run* (`ignore = true`, or no `test.toml`, which Ruffle's runner needs to find a test).
- **FP32:** *golden fixed* (`ruffle-tests/flash_fixes/` replaced the graded golden with an FP32 capture on that run); *= FP32* (the 2026-11-25 FP32 trace sweep printed the golden on real FP32, Linux, or Windows for *(Win)*); *≠ FP32*; *untestable* (network, host dialogs, wall clock, ...); blank = never checked. Source: `ruffle-tests/flash_fixes/fp32_trace_provenance.json`.
- **`rm` is not a pass against Flash.** Where the golden is FP32, an `rm` row is a real Flash gap that happens to be a Ruffle gap too.
- Totals sum top-level suites only. Nested results dirs already inside their parent are left out: `from_shumway/avm1` (in `from_shumway`). `regression` (this project's own fixtures) is reported apart.

## Summary by suite (upstream corpus)

| Suite | Tests | Both pass | We pass, Ruffle KF | rm | Both fail | Ruffle passes, we fail | Ruffle doesn't run, we pass | Ruffle doesn't run, we fail | Ruffle state unknown |
|---|---|---|---|---|---|---|---|---|---|
| audio | 5 | 5 | · | · | · | · | · | · | · |
| avm1 | 873 | 767 | 32 | 8 | 10 | 56 | · | · | · |
| avm2 | 1,390 | 1,262 | 54 | 33 | 12 | 24 | 5 | · | · |
| fonts | 11 | 8 | · | 1 | 1 | 1 | · | · | · |
| from_avmplus | 1,574 | 1,511 | 51 | 5 | 2 | · | 5 | · | · |
| from_gnash/actionscript.all | 371 | 102 | 96 | 111 | 62 | · | · | · | · |
| from_gnash/misc-ming.all | 120 | 69 | 10 | 30 | 11 | · | · | · | · |
| from_gnash/misc-mtasc.all | 9 | 6 | 1 | 2 | · | · | · | · | · |
| from_gnash/misc-swfc.all | 24 | 10 | 7 | 5 | 2 | · | · | · | · |
| from_gnash/misc-swfmill.all | 22 | 17 | 3 | 1 | · | 1 | · | · | · |
| from_shumway | 229 | 192 | 26 | 10 | · | 1 | · | · | · |
| import_assets | 3 | 3 | · | · | · | · | · | · | · |
| mixed_avm | 12 | 10 | · | 1 | · | 1 | · | · | · |
| stage3d | 9 | 9 | · | · | · | · | · | · | · |
| swf | 9 | 6 | 2 | · | · | · | 1 | · | · |
| text | 12 | 12 | · | · | · | · | · | · | · |
| timeline | 21 | 16 | 3 | 1 | · | 1 | · | · | · |
| visual | 157 | 153 | · | 2 | · | 2 | · | · | · |
| **Upstream corpus** | **4,851** | **4,158** | **285** | **210** | **100** | **87** | **11** | **0** | **0** |

- **We pass 4,454 of 4,851 (91.8%)** in CI, against the goldens as graded (Ruffle's, with the `flash_fixes` FP32 corrections applied).
- **Ruffle's flags: 4,245 rows** carry no `known_failure` or `ignore` in their `test.toml`. This is not a run of Ruffle and not a pass rate to compare with ours (see the note at the top); the per-test cross-tab below is the useful part.
- We pass **285** tests that Ruffle marks known_failure, and fail **87** that Ruffle passes. **22** of those 285 are graded against a `flash_fixes` golden (Ruffle's trace golden or `test.toml` corrected from an FP32 capture); the rest pass Ruffle's own golden.
- **154 rows are per-variant rows** `<test>__<variant>`: every further variant of a test whose `[subtests]` differ only by `player_options.version` or `allow_networking` is graded against its own golden, and the bare `<test>` row is the canonical variant (highest version; `SWFRecompDocs/plans/variant-grading.md`). Ruffle's test-level `known_failure` covers every variant row (a subtest's own flag applies to its row). The runtime has no player-version knob yet, so lower-version rows measure real gaps. 12 pass; 4 are in "We pass, Ruffle KF", 67 both fail, 71 `rm`, 4 Ruffle passes and we fail.
- **25 rows are graded on one variant of several.** These tests have two or more `[subtests]` that are not player-version or allow_networking sets (device-font renderer, platform filter or shared-object splits). Ruffle runs every variant, and its test-level `known_failure` covers all of them; our trace side grades only one golden (`output.txt` if present, else the first variant: `verify_output.py` `resolve_expected_filename`). So for these rows our verdict and Ruffle's flag are not the same measurement. They are marked *graded on one variant of N* in the rows below. 0 of them are in "We pass, Ruffle KF", 15 both pass, 7 `rm`, 0 both fail, 3 Ruffle passes and we fail.
- **Single-variant tests only (4,600 rows; no `[subtests]` set, or one subtest):** we pass 4,390 (95.4%); 4,208 carry no Ruffle `known_failure` flag; we pass **249** that Ruffle marks known_failure and fail **78** that Ruffle passes.

| Suite | Ruffle commit | Snapshot |
|---|---|---|
| audio | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| avm1 | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| avm2 | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| fonts | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| from_avmplus | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| from_gnash/actionscript.all | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| from_gnash/misc-ming.all | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| from_gnash/misc-mtasc.all | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| from_gnash/misc-swfc.all | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| from_gnash/misc-swfmill.all | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| from_shumway | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| import_assets | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| mixed_avm | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| stage3d | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| swf | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| text | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| timeline | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |
| visual | [`3e5914c74b`](https://github.com/ruffle-rs/ruffle/tree/3e5914c74b8000224216487897ad394362b99487) | 2026-12-23 |

## FP32 status of the graded golden × our verdict (upstream corpus)

| FP32 | pass | rm | fail | Total |
|---|---|---|---|---|
| golden fixed to FP32 | 31 | 4 | 1 | 36 |
| = FP32 | 118 | 70 | 16 | 204 |
| = FP32 (Win) | 5 | 20 | 1 | 26 |
| ≠ FP32 | 0 | 0 | 2 | 2 |
| FP10 variant | 0 | 4 | 0 | 4 |
| untestable | 8 | 31 | 12 | 51 |
| not checked | 4,292 | 81 | 155 | 4,528 |

94 `rm` rows are graded against a golden FP32 is known to print, so they fail against Flash. The sweep checked only the non-passing rows of 2026-11-25 plus a sample of passes, so a blank FP32 cell is "not checked", not "not Flash".

## This project's own suite

`regression`: 348 of 349 pass, 1 fail. These fixtures are not in Ruffle's corpus, so they have no Ruffle column.
- `avm1_hittest_hairline`: output_mismatch

## Rows

Every row except the plain "both pass" ones (we pass, Ruffle has no flag, FP32 never checked, one variant), which are counted above and are every other test in the suite's results file.

<details><summary><b>avm1</b>: 125 rows (<a href="../tests/swfs/avm1/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `allow_networking_import_assets` | pass | passes | untestable | Both pass |
| `allow_networking_import_assets2` | pass | passes | untestable | Both pass |
| `bitmap_data_thorough/paletteMap` | pass | passes | = FP32 | Both pass |
| `bitmapdata_custom_rectangle` | pass | passes | = FP32 | Both pass |
| `mcl_loadclip` | pass | passes | golden fixed to FP32 | Both pass |
| `mcl_mislabeled_target` | pass | passes | golden fixed to FP32 | Both pass |
| `mcl_target_gif87a` | pass | passes | golden fixed to FP32 | Both pass |
| `mcl_target_gif89a` | pass | passes | golden fixed to FP32 | Both pass |
| `mcl_target_jpg` | pass | passes | golden fixed to FP32 | Both pass |
| `mcl_target_png` | pass | passes | golden fixed to FP32 | Both pass |
| `mcl_unloadclip` | pass | passes | golden fixed to FP32 | Both pass |
| `root_onload` | pass | passes | = FP32 | Both pass |
| `shared_object_deserialize_amf0_date_constructor_fallbacks` | pass; graded on one variant of 2 (`initialize`) | passes |  | Both pass |
| `shared_object_deserialize_amf0_date_lookup_without_date` | pass; graded on one variant of 2 (`initialize`) | passes |  | Both pass |
| `shared_object_deserialize_amf0_native_date_constructor_declines` | pass; graded on one variant of 2 (`initialize`) | passes |  | Both pass |
| `shared_object_deserialize_amf0_native_date_without_constructor` | pass; graded on one variant of 2 (`initialize`) | passes |  | Both pass |
| `shared_object_deserialize_amf0_strict_array_date_detection` | pass; graded on one variant of 2 (`initialize`) | passes |  | Both pass |
| `shared_object_self_ref` | pass; graded on one variant of 2 (`initialize`) | passes |  | Both pass |
| `shared_object_serialize_xml_node_unsupported` | pass; graded on one variant of 2 (`initialize`) | passes |  | Both pass |
| `as_setup_error` | pass | KF |  | We pass, Ruffle KF |
| `asnative_sweep` | pass | KF | = FP32 | We pass, Ruffle KF |
| `attach_movie_export_not_yet_run` | pass | KF | = FP32 | We pass, Ruffle KF |
| `bitmap_data_thorough/copyPixels` | pass | KF | = FP32 | We pass, Ruffle KF |
| `bitmap_data_thorough/perlinNoise` | pass | KF | = FP32 | We pass, Ruffle KF |
| `bitmapdata_copypixels_alpha_point_infinity` | pass | KF (Ruffle panics) |  | We pass, Ruffle KF |
| `clone_sprite_types` | pass | KF |  | We pass, Ruffle KF |
| `edittext_html_duplicate_attributes` | pass | KF |  | We pass, Ruffle KF |
| `edittext_set_text_same_after_edits` | pass | KF |  | We pass, Ruffle KF |
| `form_loader_encoding_4` | pass | KF | = FP32 | We pass, Ruffle KF |
| `globals_swf5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `goto_rewind_movieclip_replace` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `html_text_img_numeric_attributes` | pass | KF |  | We pass, Ruffle KF |
| `load_cancel_via_unloadclip` | pass | KF | = FP32 | We pass, Ruffle KF |
| `load_cancel_via_unloadmovie` | pass | KF | = FP32 | We pass, Ruffle KF |
| `mcl_replace_root_swf7_to_swf5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `mcl_replace_root_swf7_to_swf6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `native_objects_swf6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `native_objects_swf7` | pass | KF |  | We pass, Ruffle KF |
| `native_objects_swf8` | pass | KF |  | We pass, Ruffle KF |
| `printjob_props_swf5` | pass | KF |  | We pass, Ruffle KF |
| `printjob_props_swf6` | pass | KF |  | We pass, Ruffle KF |
| `register_class_with_sound` | pass | KF |  | We pass, Ruffle KF |
| `string_paths_reference_launder` | pass | KF |  | We pass, Ruffle KF |
| `swf4_vars` | pass | KF |  | We pass, Ruffle KF |
| `tab_ordering_properties_tab_index_edge_case` | pass | KF | = FP32 | We pass, Ruffle KF |
| `textfield_props_swf5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `virtual_property_recursion_double_swf6` | pass | KF |  | We pass, Ruffle KF |
| `virtual_property_recursion_swf6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `watch_recursion_double_swf6` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `watch_recursion_swf6` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `watch_virtual_property` | pass | KF |  | We pass, Ruffle KF |
| `asnative_instrument` | rm | KF | = FP32 (Win) | rm |
| `edittext_onscroller` | rm | KF | untestable | rm |
| `global_instance_decls` | rm | KF | golden fixed to FP32 | rm |
| `jump_to_header` | rm | KF |  | rm |
| `movieclip_library_state_values` | rm | KF | untestable | rm |
| `netstream_prototype_lazy` | rm | KF |  | rm |
| `target_paths/swf5` | rm | KF | = FP32 | rm |
| `target_paths/swf6` | rm | KF | = FP32 | rm |
| `allow_networking` | fail (output_mismatch) | KF (subtest all) |  | Both fail |
| `allow_networking__internal` | fail (output_mismatch) | KF (subtest internal) |  | Both fail |
| `allow_networking__none` | fail (output_mismatch) | KF (subtest none) |  | Both fail |
| `bitmap_data_thorough/pixelDissolve` | fail (output_mismatch) | KF (Ruffle panics) | untestable | Both fail |
| `bitmapdata_copypixels_alpha_point_properties` | fail (output_mismatch) | KF |  | Both fail |
| `external_interface_monkeypatch` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `global_proto_decls` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `global_proto_decls_delete` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `globals_monkeypatch` | fail (output_mismatch) | KF | untestable | Both fail |
| `set_property_values/swf4` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `bitmapdata_copypixels_alpha_point` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `bitmapdata_generatefilterrect` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `button_nested` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `button_prototype_lazy` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `date` | fail (output_mismatch) | passes | untestable | Ruffle passes, we fail |
| `displacementmapfilter_components` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `file_reference_download_cancel_request` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `file_reference_download_request` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `file_reference_post_data` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `jump_to_unknown_tag` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `lazy_prototype_primitive` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `load_vars_allow_networking` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `load_vars_allow_networking__internal` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `load_vars_allow_networking__none` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_deserialize_amf0_constructor_probe` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_deserialize_amf0_date_argument_order` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_deserialize_amf0_date_constructor_throwing_callback` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_deserialize_amf0_date_constructor_throws` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_deserialize_amf0_date_mutating_global_getter` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_deserialize_amf0_date_native_constructor` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_deserialize_date_invalid_binding` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_serialize_deep_prototype_error` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_serialize_strict_array_xml_stringification_error` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_serialize_top_level_array_references` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_serialize_xml_node` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_serialize_xml_node_array` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_shared_reference_table` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_sibling_reference_state` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `localconnection_xml_reference_slot_behavior` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `movieclip_hittest_shapeflag` | fail (output_mismatch) | passes | golden fixed to FP32 | Ruffle passes, we fail |
| `netconnection_deserialize_amf0/array_constructor_unavailable` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `netconnection_deserialize_amf0/constructor_probe` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `netconnection_deserialize_amf0/date_constructor_throws` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `netconnection_deserialize_amf0/date_xml_edge_cases` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `netconnection_deserialize_amf0/ecma_array_length` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `netconnection_serialize_argument_order` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `netconnection_serialize_strict_array_xml_stringification_error` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `netconnection_serialize_xml_node` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `print_job_prototype_lazy` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `rotation_table` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `sandbox_type_remote` | fail (output_mismatch) | passes | untestable | Ruffle passes, we fail |
| `shared_object` | fail (output_mismatch); graded on one variant of 2 (`initialize`) | passes |  | Ruffle passes, we fail |
| `shared_object_deserialize_amf0_date_reference_limit` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `shared_object_deserialize_amf0_hidden_date_binding` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `shared_object_deserialize_amf0_strict_array_date_fallback` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `shared_object_localhost_network` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `shared_object_serialize_amf0_xml_array_stringification_error` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `shared_object_serialize_amf0_xml_stringification_error` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `shared_object_serialize_amf0_xml_stringification_error_persists` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `system_capabilities_player_type` | fail (output_mismatch); graded on one variant of 2 (`flash`) | passes |  | Ruffle passes, we fail |
| `text_field_movie_clip_loader_own_listeners` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `text_field_prototype_lazy` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `unload_movie_removed_clip_targets` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `xml_loaded` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `xml_prototype_lazy` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `xml_stringification_error_stops_later_attribute_conversions` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |

</details>

<details><summary><b>avm2</b>: 131 rows (<a href="../tests/swfs/avm2/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `bitmapdata_drawwithquality` | pass; graded on one variant of 2 (`output.txt`) | passes |  | Both pass |
| `dependent_strings` | pass | passes | golden fixed to FP32 | Both pass |
| `try_catch_typed` | pass | passes | golden fixed to FP32 | Both pass |
| `all_classes/events/swf10` | pass | KF |  | We pass, Ruffle KF |
| `all_classes/events/swf11` | pass | KF |  | We pass, Ruffle KF |
| `all_classes/events/swf12` | pass | KF |  | We pass, Ruffle KF |
| `all_classes/events/swf30` | pass | KF |  | We pass, Ruffle KF |
| `all_classes/events/swf9` | pass | KF |  | We pass, Ruffle KF |
| `amf_array_serialization` | pass | KF | untestable | We pass, Ruffle KF |
| `array_access_oob_interpreter` | pass | KF | = FP32 | We pass, Ruffle KF |
| `array_sort_arguments` | pass | KF |  | We pass, Ruffle KF |
| `bitmapdata_copypixels_alpha_merge` | pass | KF |  | We pass, Ruffle KF |
| `collator_compare_basic` | pass | KF | untestable | We pass, Ruffle KF |
| `content_element_basic` | pass | KF |  | We pass, Ruffle KF |
| `date_set_time_out_of_range` | pass | KF |  | We pass, Ruffle KF |
| `edittext_getcharboundaries_culling` | pass | KF | = FP32 | We pass, Ruffle KF |
| `edittext_getcharboundaries_missing_embedded_font` | pass | KF | = FP32 | We pass, Ruffle KF |
| `encode_uri_surrogate_pair_swf10` | pass | KF | = FP32 | We pass, Ruffle KF |
| `error_throwerror` | pass | KF |  | We pass, Ruffle KF |
| `event_handler_exception` | pass | KF | = FP32 | We pass, Ruffle KF |
| `freestanding_superclass` | pass | KF | = FP32 | We pass, Ruffle KF |
| `getouterscope_two_classobjects` | pass | KF |  | We pass, Ruffle KF |
| `getter_different_namespace_setter` | pass | KF |  | We pass, Ruffle KF |
| `goto_framescript_queued/swf13` | pass | KF |  | We pass, Ruffle KF |
| `goto_framescript_queued_next_prev` | pass | KF |  | We pass, Ruffle KF |
| `goto_isplaying` | pass | KF |  | We pass, Ruffle KF |
| `goto_queued_invalid/swf9` | pass | KF | = FP32 | We pass, Ruffle KF |
| `goto_scene_isplaying` | pass | KF |  | We pass, Ruffle KF |
| `graphics_draw_path` | pass | KF (image KF) | = FP32 | We pass, Ruffle KF |
| `groupelement_text` | pass | KF | = FP32 | We pass, Ruffle KF |
| `html_text_img_parsing` | pass | KF | = FP32 (Win) | We pass, Ruffle KF |
| `init_callee_cached` | pass | KF |  | We pass, Ruffle KF |
| `int_toexponential` | pass | KF | = FP32 | We pass, Ruffle KF |
| `int_toprecision` | pass | KF |  | We pass, Ruffle KF |
| `json_parse_numbers` | pass | KF | = FP32 | We pass, Ruffle KF |
| `matrix3d_append_rotation` | pass | KF |  | We pass, Ruffle KF |
| `matrix3d_recompose_edge_cases` | pass | KF | = FP32 | We pass, Ruffle KF |
| `netconnection_serialize_arrays` | pass | KF | untestable | We pass, Ruffle KF |
| `number_convert_edge_cases` | pass | KF |  | We pass, Ruffle KF |
| `number_to_string` | pass | KF | = FP32 | We pass, Ruffle KF |
| `simplebutton_childevents_sprite` | pass | KF |  | We pass, Ruffle KF |
| `stage3d_missing_vertex_stream` | pass | KF |  | We pass, Ruffle KF |
| `swf_9_goto_in_construct_frame` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `tab_ordering_stage_tab_children_remove_root` | pass | KF |  | We pass, Ruffle KF |
| `textblock_recreate_text_line_width` | pass | KF |  | We pass, Ruffle KF |
| `textblock_releaselines` | pass | KF | = FP32 | We pass, Ruffle KF |
| `textline_atom_index_at_char_index` | pass | KF | = FP32 | We pass, Ruffle KF |
| `timer_checks_per_frame` | pass | KF |  | We pass, Ruffle KF |
| `uint_toexponential` | pass | KF | = FP32 | We pass, Ruffle KF |
| `uint_toprecision` | pass | KF |  | We pass, Ruffle KF |
| `vector_indexing_cutoffs` | pass | KF | = FP32 | We pass, Ruffle KF |
| `vector_join_reentrant` | pass | KF |  | We pass, Ruffle KF |
| `vector_sort_arguments` | pass | KF |  | We pass, Ruffle KF |
| `verify_method_info_oob` | pass | KF |  | We pass, Ruffle KF |
| `weird_number_bound_methods` | pass | KF |  | We pass, Ruffle KF |
| `weird_superinterface_properties` | pass | KF | = FP32 | We pass, Ruffle KF |
| `xml_list_ctor_errors` | pass | KF |  | We pass, Ruffle KF |
| `amf0_date_xml_reference` | rm | KF |  | rm |
| `array_sort_swf10_64bit` | rm | KF | = FP32 | rm |
| `bitmapdata_generatefilterrect_offset_up` | rm | KF |  | rm |
| `blend_transform` | rm | KF | = FP32 | rm |
| `bounds_mode` | rm | KF | = FP32 | rm |
| `bytearray_read_write_bytes` | rm | KF |  | rm |
| `coerce_property` | rm | KF | untestable | rm |
| `coerce_to_primitive_side_effects_with_nulls` | rm | KF | = FP32 | rm |
| `dictionary_weak_keys` | rm | KF | = FP32 | rm |
| `displayobject_rotation_z` | rm | KF |  | rm |
| `displayobjectcontainer_stopallmovieclips_nonconstructed` | rm | KF | = FP32 | rm |
| `edittext_device_transform_layout` | rm; graded on one variant of 2 (`output.txt`) | KF | = FP32 | rm |
| `edittext_set_text_same_after_edits` | rm | KF | = FP32 | rm |
| `edittext_tab_stops` | rm | KF | = FP32 | rm |
| `error_1034_debug_string` | rm | KF | untestable | rm |
| `gradient_values_readback` | rm | KF | = FP32 | rm |
| `loader_events_2` | rm | KF | = FP32 | rm |
| `number_convert_errors` | rm | KF | = FP32 | rm |
| `primitive_bound_methods` | rm | KF | = FP32 | rm |
| `simplebutton_childevents_multichild` | rm | KF | = FP32 | rm |
| `simplebutton_childevents_script_order` | rm | KF | = FP32 | rm |
| `slot_holes_fail` | rm | KF | golden fixed to FP32 | rm |
| `slot_id_exceeds_trait_count` | rm | KF | golden fixed to FP32 | rm |
| `soundchannel_position` | rm | KF | untestable | rm |
| `soundchannel_soundcomplete` | rm | KF | = FP32 (Win) | rm |
| `sprite_dropTarget` | rm | KF | untestable | rm |
| `swf_9_goto_in_added_handler` | rm | KF |  | rm |
| `swf_9_goto_in_added_handler_order` | rm | KF |  | rm |
| `swf_9_goto_in_added_to_stage_handler` | rm | KF |  | rm |
| `swf_9_goto_in_frame_constructed_handler` | rm | KF |  | rm |
| `textblock_line_changes` | rm | KF | = FP32 | rm |
| `textblock_recreateline` | rm | KF | = FP32 | rm |
| `uncaught_errors_stringified` | rm | KF | = FP32 (Win) | rm |
| `allow_networking__none` | fail (output_mismatch) | KF (subtest none) |  | Both fail |
| `avm1_root` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `bitmapdata_merge` | fail (output_mismatch) | KF |  | Both fail |
| `date_invalid` | fail (output_mismatch) | KF |  | Both fail |
| `date_parse_formats` | fail (output_mismatch) | KF |  | Both fail |
| `displayobject_globaltolocal` | fail (output_mismatch) | KF |  | Both fail |
| `displayobject_rotation_nan_mirrored` | fail (output_mismatch) | KF |  | Both fail |
| `graphics_data_properties` | fail (output_mismatch) | KF |  | Both fail |
| `graphics_draw_graphics_data` | fail (output_mismatch) | KF |  | Both fail |
| `stage_align_scale_mode` | fail (output_mismatch) | KF |  | Both fail |
| `verify_method_info_duplicate` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `xml_list_put` | fail (output_mismatch) | KF |  | Both fail |
| `allow_networking` | fail (output_mismatch) | passes | untestable | Ruffle passes, we fail |
| `allow_networking__internal` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `bitmapdata_compare` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `bitmapdata_generatefilterrect` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `bitmapdata_palettemap_coercion` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `bitmapdata_palettemap_index` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `bom` | fail (output_mismatch) | passes | = FP32 | Ruffle passes, we fail |
| `displacementmapfilter_components` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `displayobject_rotation_fixed_point` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `displayobject_scale_fixed_point` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `enum_string_values` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `get_qualified_class_name` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `get_qualified_super_class_name` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `graphics_path_swf_12` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `loader_applicationDomain` | fail (output_mismatch) | passes | ≠ FP32 | Ruffle passes, we fail |
| `loader_image_root` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `loader_load` | fail (output_mismatch) | passes | untestable | Ruffle passes, we fail |
| `regexp_input_anchors` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `regexp_split_empty_match` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `sandbox_type_remote` | fail (output_mismatch) | passes | untestable | Ruffle passes, we fail |
| `shared_object` | fail (output_mismatch); graded on one variant of 2 (`initialize`) | passes |  | Ruffle passes, we fail |
| `simplebutton_properties` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `sprite_properties` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `swz` | fail (output_mismatch) | passes | ≠ FP32 | Ruffle passes, we fail |
| `bitmap_pixelsnapping` | pass | doesn't run (ignore = true) |  | Ruffle doesn't run, we pass |
| `bytearray_oom` | pass | doesn't run (ignore = true) |  | Ruffle doesn't run, we pass |
| `external_interface` | pass | doesn't run (no test.toml) |  | Ruffle doesn't run, we pass |
| `filereference_save_and_load` | pass | doesn't run (ignore = true) | untestable | Ruffle doesn't run, we pass |
| `number_tostring` | pass | doesn't run (ignore = true) | = FP32 | Ruffle doesn't run, we pass |

</details>

<details><summary><b>fonts</b>: 5 rows (<a href="../tests/swfs/fonts/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `device_font_glyph_fallback` | pass; graded on one variant of 2 (`output.txt`) | passes |  | Both pass |
| `device_font_kerning` | pass; graded on one variant of 2 (`output.txt`) | passes |  | Both pass |
| `device_font_no_ink` | rm; graded on one variant of 2 (`output.txt`) | KF | = FP32 | rm |
| `embed_name_font_info_brute_force` | fail (output_mismatch) | KF |  | Both fail |
| `embed_name_font_info_priority` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |

</details>

<details><summary><b>from_avmplus</b>: 63 rows (<a href="../tests/swfs/from_avmplus/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `as3/Array/insertremove` | pass | KF |  | We pass, Ruffle KF |
| `as3/Math/e15_1_2_2` | pass | KF | = FP32 | We pass, Ruffle KF |
| `as3/RegExp/replace` | pass | KF | = FP32 | We pass, Ruffle KF |
| `as3/RuntimeErrors/Error1095XmlUnterminatedAttr` | pass | KF | = FP32 | We pass, Ruffle KF |
| `as3/Types/Number/e15_7_4_6_1/swf14` | pass | KF | = FP32 | We pass, Ruffle KF |
| `as3/Types/Number/e15_7_4_6_1/swf15` | pass | KF | = FP32 | We pass, Ruffle KF |
| `e4x/Regress/regress-524214` | pass | KF |  | We pass, Ruffle KF |
| `e4x/Statements/e12_1` | pass | KF |  | We pass, Ruffle KF |
| `e4x/XML/bug_564468` | pass | KF | = FP32 | We pass, Ruffle KF |
| `e4x/XML/e13_4_4_30` | pass | KF | = FP32 | We pass, Ruffle KF |
| `e4x/XML/e13_4_4_36` | pass | KF |  | We pass, Ruffle KF |
| `e4x/XML/misc_errors` | pass | KF | = FP32 | We pass, Ruffle KF |
| `e4x/XMLList/e13_5_4_18` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_1_1_1` | pass | KF |  | We pass, Ruffle KF |
| `ecma3/Date/e15_9_1_1_2` | pass | KF |  | We pass, Ruffle KF |
| `ecma3/Date/e15_9_4_2_1` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_10` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_10_1` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_10_10` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_10_11` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_11` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_12` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_12_1` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_13` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_15_1` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_17_1` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_22_1` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_28_1` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_29_1` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_35_1` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_4` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `ecma3/Date/e15_9_5_5` | pass | KF |  | We pass, Ruffle KF |
| `ecma3/GlobalObject/e15_1_2_2_2` | pass | KF |  | We pass, Ruffle KF |
| `ecma3/GlobalObject/encodeURI` | pass | KF |  | We pass, Ruffle KF |
| `ecma3/JSON/Classes` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ecma3/JSON/adhoc` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ecma3/Number/e15_7_4_7_1` | pass | KF |  | We pass, Ruffle KF |
| `ecma3/Number/eregress_121952` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ecma3/Number/toStringLimits` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ecma3/TypeConversion/e9_3_1_3_rt` | pass | KF |  | We pass, Ruffle KF |
| `ecma3/TypeConversion/e9_4_1` | pass | KF |  | We pass, Ruffle KF |
| `ecma3/TypeConversion/e9_4_2` | pass | KF |  | We pass, Ruffle KF |
| `misc/bug_508617` | pass | KF | = FP32 | We pass, Ruffle KF |
| `recursion/pcre_find_fixedlength` | pass | KF |  | We pass, Ruffle KF |
| `regress/bug_420755` | pass | KF |  | We pass, Ruffle KF |
| `regress/bug_479786` | pass | KF | = FP32 | We pass, Ruffle KF |
| `regress/bug_558863_swf10` | pass | KF | = FP32 | We pass, Ruffle KF |
| `regress/bug_609416_swf10` | pass | KF | = FP32 | We pass, Ruffle KF |
| `regress/bug_638233` | pass | KF | = FP32 | We pass, Ruffle KF |
| `regress/bug_654807_swf12` | pass | KF |  | We pass, Ruffle KF |
| `regress/bug_654807_swf13` | pass | KF |  | We pass, Ruffle KF |
| `as3/Array/bug_535446` | rm | KF | = FP32 | rm |
| `as3/Array/length_mods` | rm | KF | = FP32 | rm |
| `as3/Types/Number/cos` | rm | KF | = FP32 (Win) | rm |
| `e4x/XML/setNotification` | rm | KF | = FP32 | rm |
| `regress/bug_539328` | rm | KF | = FP32 | rm |
| `ecma3/Statements/eforin_001` | fail (output_mismatch) | KF | untestable | Both fail |
| `ecma3/Statements/eforin_002` | fail (output_mismatch) | KF | untestable | Both fail |
| `as3/AMF/AMFSerializer` | pass | doesn't run (ignore = true) |  | Ruffle doesn't run, we pass |
| `as3/ByteArray/ByteArray_bug662851_32bit` | pass | doesn't run (ignore = true) |  | Ruffle doesn't run, we pass |
| `as3/ByteArray/ByteArray_bug662851_64bit` | pass | doesn't run (ignore = true) |  | Ruffle doesn't run, we pass |
| `as3/Definitions/Classes/ClassDef/StatClassSameNamePackage` | pass | doesn't run (ignore = true) |  | Ruffle doesn't run, we pass |
| `ecma3/Exceptions/bug127913` | pass | doesn't run (ignore = true) |  | Ruffle doesn't run, we pass |

</details>

<details><summary><b>from_gnash/actionscript.all</b>: 269 rows (<a href="../tests/swfs/from_gnash/actionscript.all/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `ExternalInterface-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Function-v6` | pass | KF |  | We pass, Ruffle KF |
| `Function-v7` | pass | KF |  | We pass, Ruffle KF |
| `Function-v8` | pass | KF |  | We pass, Ruffle KF |
| `Global-v5` | pass | KF |  | We pass, Ruffle KF |
| `Global-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Global-v7` | pass | KF |  | We pass, Ruffle KF |
| `Global-v8` | pass | KF |  | We pass, Ruffle KF |
| `HitTest-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `HitTest-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `HitTest-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Instance-v5` | pass | KF |  | We pass, Ruffle KF |
| `Instance-v6` | pass | KF |  | We pass, Ruffle KF |
| `Instance-v7` | pass | KF |  | We pass, Ruffle KF |
| `Instance-v8` | pass | KF |  | We pass, Ruffle KF |
| `Key-v5` | pass | KF |  | We pass, Ruffle KF |
| `LoadVars-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `LoadVars-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `LoadVars-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `LocalConnection-v5` | pass | KF |  | We pass, Ruffle KF |
| `LocalConnection-v6` | pass | KF |  | We pass, Ruffle KF |
| `LocalConnection-v7` | pass | KF |  | We pass, Ruffle KF |
| `LocalConnection-v8` | pass | KF |  | We pass, Ruffle KF |
| `MovieClip-v5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `MovieClip-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `MovieClip-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `MovieClip-v8` | pass | KF | = FP32 (Win) | We pass, Ruffle KF |
| `NetConnection-v5` | pass | KF |  | We pass, Ruffle KF |
| `NetStream-v6` | pass | KF |  | We pass, Ruffle KF |
| `NetStream-v7` | pass | KF |  | We pass, Ruffle KF |
| `NetStream-v8` | pass | KF |  | We pass, Ruffle KF |
| `Number-v5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Object-v5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Object-v5__fp18` | pass | KF |  | We pass, Ruffle KF |
| `Object-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Object-v6__fp18` | pass | KF |  | We pass, Ruffle KF |
| `Object-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Object-v7__fp18` | pass | KF |  | We pass, Ruffle KF |
| `Object-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Object-v8__fp18` | pass | KF |  | We pass, Ruffle KF |
| `Selection-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Selection-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Selection-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Sound-v5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `Sound-v6` | pass | KF | = FP32 (Win) | We pass, Ruffle KF |
| `Sound-v7` | pass | KF | = FP32 (Win) | We pass, Ruffle KF |
| `Sound-v8` | pass | KF | = FP32 (Win) | We pass, Ruffle KF |
| `Stage-v5` | pass | KF |  | We pass, Ruffle KF |
| `String-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `String-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `String-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `TextField-v5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `TextSnapshot-v6` | pass | KF |  | We pass, Ruffle KF |
| `TextSnapshot-v7` | pass | KF |  | We pass, Ruffle KF |
| `TextSnapshot-v8` | pass | KF |  | We pass, Ruffle KF |
| `Video-v5` | pass | KF |  | We pass, Ruffle KF |
| `Video-v6` | pass | KF |  | We pass, Ruffle KF |
| `Video-v7` | pass | KF |  | We pass, Ruffle KF |
| `Video-v8` | pass | KF |  | We pass, Ruffle KF |
| `XML-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `XML-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `XMLNode-v5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `XMLNode-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `XMLNode-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `XMLNode-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `XMLSocket-v5` | pass | KF |  | We pass, Ruffle KF |
| `XMLSocket-v6` | pass | KF |  | We pass, Ruffle KF |
| `XMLSocket-v7` | pass | KF |  | We pass, Ruffle KF |
| `XMLSocket-v8` | pass | KF |  | We pass, Ruffle KF |
| `delete-v5` | pass | KF |  | We pass, Ruffle KF |
| `delete-v6` | pass | KF |  | We pass, Ruffle KF |
| `delete-v7` | pass | KF |  | We pass, Ruffle KF |
| `delete-v8` | pass | KF |  | We pass, Ruffle KF |
| `flash-v5` | pass | KF |  | We pass, Ruffle KF |
| `flash-v6` | pass | KF |  | We pass, Ruffle KF |
| `flash-v7` | pass | KF |  | We pass, Ruffle KF |
| `flash-v8` | pass | KF |  | We pass, Ruffle KF |
| `getvariable-v5` | pass | KF |  | We pass, Ruffle KF |
| `getvariable-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `getvariable-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `getvariable-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ops-v5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ops-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ops-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ops-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `setProperty-v5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `setProperty-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `setProperty-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `setProperty-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `toString_valueOf-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `toString_valueOf-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `toString_valueOf-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `with-v5` | pass | KF | = FP32 | We pass, Ruffle KF |
| `with-v6` | pass | KF | = FP32 | We pass, Ruffle KF |
| `with-v7` | pass | KF | = FP32 | We pass, Ruffle KF |
| `with-v8` | pass | KF | = FP32 | We pass, Ruffle KF |
| `ASnative-v5` | rm; graded on one variant of 2 (`output.txt`) | KF | = FP32 (Win) | rm |
| `ASnative-v6` | rm; graded on one variant of 2 (`output.txt`) | KF | = FP32 (Win) | rm |
| `ASnative-v7` | rm; graded on one variant of 2 (`output.txt`) | KF | = FP32 (Win) | rm |
| `ASnative-v8` | rm; graded on one variant of 2 (`output.txt`) | KF | = FP32 (Win) | rm |
| `BitmapData-v8` | rm | KF | = FP32 | rm |
| `Camera-v6` | rm | KF | untestable | rm |
| `Camera-v7` | rm | KF | untestable | rm |
| `Camera-v8` | rm | KF | untestable | rm |
| `Date-v5` | rm | KF | FP10 variant | rm |
| `Date-v5__fp9` | rm | KF |  | rm |
| `Date-v6` | rm | KF | FP10 variant | rm |
| `Date-v6__fp9` | rm | KF |  | rm |
| `Date-v7` | rm | KF | FP10 variant | rm |
| `Date-v7__fp9` | rm | KF |  | rm |
| `Date-v8` | rm | KF | FP10 variant | rm |
| `Date-v8__fp9` | rm | KF |  | rm |
| `Function-v5` | rm | KF | = FP32 | rm |
| `Function-v5__fp13` | rm | KF |  | rm |
| `Global-v5__fp10` | rm | KF |  | rm |
| `Global-v5__fp9` | rm | KF |  | rm |
| `Inheritance-v5` | rm | KF | = FP32 | rm |
| `Inheritance-v6` | rm | KF | = FP32 | rm |
| `Inheritance-v7` | rm | KF | = FP32 | rm |
| `Inheritance-v8` | rm | KF | = FP32 | rm |
| `Math-v5` | rm | KF | = FP32 (Win) | rm |
| `Math-v6` | rm | KF | = FP32 (Win) | rm |
| `Math-v7` | rm | KF | = FP32 (Win) | rm |
| `Math-v8` | rm | KF | = FP32 (Win) | rm |
| `Microphone-v6` | rm | KF | = FP32 (Win) | rm |
| `Microphone-v7` | rm | KF | = FP32 (Win) | rm |
| `Microphone-v8` | rm | KF | = FP32 (Win) | rm |
| `MovieClip-v6__fp10` | rm | KF |  | rm |
| `MovieClip-v6__fp14` | rm | KF |  | rm |
| `MovieClip-v6__fp19` | rm | KF |  | rm |
| `MovieClip-v6__fp9` | rm | KF |  | rm |
| `MovieClip-v7__fp10` | rm | KF |  | rm |
| `MovieClip-v7__fp14` | rm | KF |  | rm |
| `MovieClip-v7__fp19` | rm | KF |  | rm |
| `MovieClip-v7__fp9` | rm | KF |  | rm |
| `MovieClip-v8__fp10` | rm | KF |  | rm |
| `MovieClip-v8__fp14` | rm | KF |  | rm |
| `MovieClip-v8__fp19` | rm | KF |  | rm |
| `MovieClip-v8__fp9` | rm | KF |  | rm |
| `MovieClipLoader-v7` | rm | KF | = FP32 (Win) | rm |
| `MovieClipLoader-v8` | rm | KF | = FP32 (Win) | rm |
| `NetConnection-v6` | rm | KF | untestable | rm |
| `NetConnection-v6__fp9` | rm | KF |  | rm |
| `NetConnection-v7` | rm | KF | untestable | rm |
| `NetConnection-v7__fp9` | rm | KF |  | rm |
| `NetConnection-v8` | rm | KF | untestable | rm |
| `NetConnection-v8__fp9` | rm | KF |  | rm |
| `Object-v5__fp19` | rm | KF |  | rm |
| `Object-v5__fp9` | rm | KF |  | rm |
| `Object-v6__fp19` | rm | KF |  | rm |
| `Object-v6__fp9` | rm | KF |  | rm |
| `Object-v7__fp19` | rm | KF |  | rm |
| `Object-v7__fp9` | rm | KF |  | rm |
| `Object-v8__fp19` | rm | KF |  | rm |
| `Object-v8__fp9` | rm | KF |  | rm |
| `Stage-v6` | rm | KF | untestable | rm |
| `Stage-v6__fp10` | rm | KF |  | rm |
| `Stage-v6__fp9` | rm | KF |  | rm |
| `Stage-v7` | rm | KF | untestable | rm |
| `Stage-v7__fp10` | rm | KF |  | rm |
| `Stage-v7__fp9` | rm | KF |  | rm |
| `Stage-v8` | rm | KF | untestable | rm |
| `Stage-v8__fp10` | rm | KF |  | rm |
| `Stage-v8__fp9` | rm | KF |  | rm |
| `String-v5` | rm | KF | = FP32 | rm |
| `TextField-v6` | rm | KF | untestable | rm |
| `TextField-v6__fp13` | rm | KF |  | rm |
| `TextField-v6__fp14` | rm | KF |  | rm |
| `TextField-v6__fp16` | rm | KF |  | rm |
| `TextField-v6__fp9` | rm | KF |  | rm |
| `TextField-v7` | rm | KF | untestable | rm |
| `TextField-v7__fp13` | rm | KF |  | rm |
| `TextField-v7__fp14` | rm | KF |  | rm |
| `TextField-v7__fp16` | rm | KF |  | rm |
| `TextField-v7__fp9` | rm | KF |  | rm |
| `TextField-v8` | rm | KF | untestable | rm |
| `TextField-v8__fp13` | rm | KF |  | rm |
| `TextField-v8__fp14` | rm | KF |  | rm |
| `TextField-v8__fp16` | rm | KF |  | rm |
| `TextField-v8__fp9` | rm | KF |  | rm |
| `TextFormat-v7` | rm | KF | = FP32 | rm |
| `TextFormat-v8` | rm | KF | = FP32 (Win) | rm |
| `TextFormat-v8__fp9` | rm | KF |  | rm |
| `Transform-v8` | rm | KF | = FP32 | rm |
| `Transform-v8__fp9` | rm | KF |  | rm |
| `XML-v5` | rm | KF | = FP32 | rm |
| `XML-v8` | rm | KF | = FP32 | rm |
| `XMLNode-v5__fp10` | rm | KF |  | rm |
| `XMLNode-v5__fp9` | rm | KF |  | rm |
| `XMLNode-v6__fp10` | rm | KF |  | rm |
| `XMLNode-v6__fp9` | rm | KF |  | rm |
| `XMLNode-v7__fp10` | rm | KF |  | rm |
| `XMLNode-v7__fp9` | rm | KF |  | rm |
| `XMLNode-v8__fp9` | rm | KF |  | rm |
| `array-v5` | rm | KF | = FP32 | rm |
| `array-v6` | rm | KF | = FP32 | rm |
| `array-v7` | rm | KF | = FP32 | rm |
| `array-v8` | rm | KF | = FP32 | rm |
| `flash-v8__fp9` | rm | KF |  | rm |
| `ops-v5__fp9` | rm | KF |  | rm |
| `ops-v6__fp9` | rm | KF |  | rm |
| `ops-v7__fp9` | rm | KF |  | rm |
| `setProperty-v5__fp9` | rm | KF |  | rm |
| `setProperty-v6__fp9` | rm | KF |  | rm |
| `setProperty-v7__fp9` | rm | KF |  | rm |
| `setProperty-v8__fp9` | rm | KF |  | rm |
| `toString_valueOf-v5` | rm | KF | = FP32 | rm |
| `Function-v5__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v5__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v6__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v6__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v6__fp18` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v6__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v7__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v7__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v7__fp18` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v7__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v8__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v8__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v8__fp18` | fail (output_mismatch) | KF |  | Both fail |
| `Function-v8__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `MovieClip-v6__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `MovieClip-v6__fp16` | fail (output_mismatch) | KF |  | Both fail |
| `MovieClip-v6__fp21` | fail (output_mismatch) | KF |  | Both fail |
| `MovieClip-v7__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `MovieClip-v7__fp16` | fail (output_mismatch) | KF |  | Both fail |
| `MovieClip-v7__fp21` | fail (output_mismatch) | KF |  | Both fail |
| `MovieClip-v8__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `MovieClip-v8__fp16` | fail (output_mismatch) | KF |  | Both fail |
| `MovieClip-v8__fp21` | fail (output_mismatch) | KF |  | Both fail |
| `XML-v5__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `XML-v6__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `XML-v7__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `XML-v8__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v6` | fail (output_mismatch) | KF | = FP32 (Win) | Both fail |
| `argstest-v6__fp10` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v6__fp11` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v6__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v6__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v6__fp18` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v6__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v7` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `argstest-v7__fp10` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v7__fp11` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v7__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v7__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v7__fp18` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v7__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v8` | fail (output_mismatch) | KF | untestable | Both fail |
| `argstest-v8__fp11` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v8__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v8__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `argstest-v8__fp18` | fail (output_mismatch) | KF |  | Both fail |
| `array-v6__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `array-v6__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `array-v6__fp17` | fail (output_mismatch) | KF |  | Both fail |
| `array-v6__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `array-v7__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `array-v7__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `array-v7__fp17` | fail (output_mismatch) | KF |  | Both fail |
| `array-v7__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `array-v8__fp13` | fail (output_mismatch) | KF |  | Both fail |
| `array-v8__fp14` | fail (output_mismatch) | KF |  | Both fail |
| `array-v8__fp17` | fail (output_mismatch) | KF |  | Both fail |
| `array-v8__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `getvariable-v5__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `getvariable-v6__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `getvariable-v7__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `getvariable-v8__fp9` | fail (output_mismatch) | KF |  | Both fail |

</details>

<details><summary><b>from_gnash/misc-ming.all</b>: 54 rows (<a href="../tests/swfs/from_gnash/misc-ming.all/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `action_order/action_execution_order_test11` | pass | passes | = FP32 | Both pass |
| `action_order/action_execution_order_test4` | pass | passes | = FP32 | Both pass |
| `matrix_test` | pass | passes | = FP32 | Both pass |
| `BitmapDataDraw` | pass | KF |  | We pass, Ruffle KF |
| `EmbeddedFontTest` | pass | KF | = FP32 | We pass, Ruffle KF |
| `attachExtImported` | pass | KF |  | We pass, Ruffle KF |
| `get_frame_number_test` | pass | KF (Ruffle panics) |  | We pass, Ruffle KF |
| `goto_frame_test` | pass | KF |  | We pass, Ruffle KF |
| `init_action/InitActionTest2` | pass | KF |  | We pass, Ruffle KF |
| `opcode_guard_test` | pass | KF |  | We pass, Ruffle KF |
| `place_object_test` | pass | KF (image KF) | golden fixed to FP32 | We pass, Ruffle KF |
| `place_object_test2` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `reverse_execute_PlaceObject2_test2` | pass | KF |  | We pass, Ruffle KF |
| `BitmapDataDraw__fp11` | rm | KF |  | rm |
| `BitmapDataDraw__fp9` | rm | KF |  | rm |
| `ButtonEventsTest` | rm | KF | untestable | rm |
| `ButtonPropertiesTest` | rm | KF | untestable | rm |
| `DefineTextTest` | rm | KF | untestable | rm |
| `DragDropTest` | rm | KF | untestable | rm |
| `DrawingApiTest` | rm | KF | = FP32 | rm |
| `KeyEventOrder` | rm | KF | untestable | rm |
| `NetStream-SquareTest` | rm | KF | untestable | rm |
| `PrototypeEventListeners` | rm | KF (subtest fp11) | untestable | rm |
| `TextSnapshotTest` | rm | KF | = FP32 | rm |
| `TextSnapshotTest__fp9` | rm | KF |  | rm |
| `action_order/action_execution_order_test` | rm | KF (subtest fp10) | = FP32 | rm |
| `action_order/action_execution_order_test6` | rm | KF | = FP32 | rm |
| `callFunction_test` | rm | KF | = FP32 | rm |
| `displaylist_depths/displaylist_depths_test` | rm | KF | = FP32 | rm |
| `displaylist_depths/displaylist_depths_test2` | rm | KF | = FP32 | rm |
| `displaylist_depths/displaylist_depths_test3` | rm | KF | = FP32 | rm |
| `duplicate_movie_clip_test` | rm | KF | = FP32 | rm |
| `init_action/InitActionTest` | rm | KF | = FP32 | rm |
| `key_event_test` | rm | KF | untestable | rm |
| `loading/LoadBitmapTest` | rm | KF | = FP32 | rm |
| `loading/loadMovieTest` | rm | KF | untestable | rm |
| `loop/loop_test10` | rm | KF | = FP32 | rm |
| `loop/loop_test6` | rm | KF | = FP32 | rm |
| `loop/loop_test7` | rm | KF | = FP32 | rm |
| `masks_test` | rm | KF | untestable | rm |
| `path_format_test` | rm | KF | golden fixed to FP32 | rm |
| `register_class/registerClassTest2` | rm | KF | = FP32 | rm |
| `replace_buttons1test` | rm | KF | = FP32 | rm |
| `GradientFillTest` | fail (output_mismatch) | KF | untestable | Both fail |
| `GradientFillTest__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `action_order/ActionOrderTest3` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `action_order/ActionOrderTest4` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `action_order/ActionOrderTest5` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `action_order/PlaceAndRemove` | fail (output_mismatch) | KF (Ruffle panics) | untestable | Both fail |
| `action_order/PlaceAndRemove__fp9` | fail (output_mismatch) | KF (Ruffle panics) |  | Both fail |
| `action_order/action_execution_order_extend_test` | fail (output_mismatch) | KF | = FP32 | Both fail |
| `action_order/action_execution_order_extend_test__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `loading/LoadBitmapTest__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `register_class/RegisterClassTest4` | fail (output_mismatch) | KF | = FP32 | Both fail |

</details>

<details><summary><b>from_gnash/misc-mtasc.all</b>: 3 rows (<a href="../tests/swfs/from_gnash/misc-mtasc.all/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `implementsOpTest` | pass | KF |  | We pass, Ruffle KF |
| `TextFieldTest` | rm | KF | untestable | rm |
| `levels` | rm | KF | = FP32 | rm |

</details>

<details><summary><b>from_gnash/misc-swfc.all</b>: 14 rows (<a href="../tests/swfs/from_gnash/misc-swfc.all/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `action_execution_order_test12` | pass | KF | = FP32 | We pass, Ruffle KF |
| `gotoFrameFromInterval` | pass | KF | = FP32 | We pass, Ruffle KF |
| `gotoFrameFromInterval2` | pass | KF | = FP32 | We pass, Ruffle KF |
| `movieclip_destruction_test3` | pass | KF |  | We pass, Ruffle KF |
| `movieclip_destruction_test4` | pass | KF |  | We pass, Ruffle KF |
| `soft_reference_test1` | pass | KF |  | We pass, Ruffle KF |
| `swf4opcode` | pass | KF |  | We pass, Ruffle KF |
| `action_execution_order_test10` | rm | KF | = FP32 | rm |
| `matrix_accuracy_test1__fp9` | rm | KF |  | rm |
| `movieclip_destruction_test1` | rm | KF | = FP32 | rm |
| `movieclip_destruction_test3__fp9` | rm | KF |  | rm |
| `registerclass_test3` | rm | KF | = FP32 | rm |
| `action_execution_order_test12__fp9` | fail (output_mismatch) | KF |  | Both fail |
| `matrix_accuracy_test1` | fail (output_mismatch) | KF | = FP32 | Both fail |

</details>

<details><summary><b>from_gnash/misc-swfmill.all</b>: 6 rows (<a href="../tests/swfs/from_gnash/misc-swfmill.all/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `trace-as2/root_onload` | pass | passes | = FP32 | Both pass |
| `initaction_in_definesprite` | pass | KF |  | We pass, Ruffle KF |
| `tags_after_last_showframe` | pass | KF | untestable | We pass, Ruffle KF |
| `zeroframe_definesprite` | pass | KF | = FP32 | We pass, Ruffle KF |
| `trace-as2/arguments__fp10` | rm | KF (subtest fp10) |  | rm |
| `registers__fp10` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |

</details>

<details><summary><b>from_shumway</b>: 37 rows (<a href="../tests/swfs/from_shumway/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `MaskTest-3` | pass | KF | = FP32 | We pass, Ruffle KF |
| `as3-loader/loaderinfo/loaded-content-properties` | pass | KF |  | We pass, Ruffle KF |
| `avm1/moviecliploader` | pass | KF |  | We pass, Ruffle KF |
| `avm2/flash/geom/matrix3d/TransformBasics` | pass | KF |  | We pass, Ruffle KF |
| `avm2/flash/geom/transform/pixelBounds` | pass | KF | = FP32 | We pass, Ruffle KF |
| `bitmapdata/getpixel-from-embedded` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/1276557624e197ee764676c0aa9cb8ee52156dc7269956ee9b3e131a6f7b6dd0` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/33c31f96f8d026037b9024c497870471636f0c31dccb624be67775662b37b096` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/356bf4ddf127739c3a1e3ea06b5cee9261dfc55a5ea4755013927647455e7c77` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/42f71d860e22e456a9bd61c2d9e8c8da9536152b879a131dd7a400ff61a4a3e3` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/4935e4aed5e63f07d9e6cc76e97d080f042b029a838630fb2b276b5da0affd26` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/4949de464f5408bc3eaaa543d2e2346e01961965a6aa057dba9a6903fcf1c822` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/5d828b99311b51073db245c0c3468e9f12d9cc8226ecbf00916cb725c02528cd` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/65f0c0a49528b4350e0521d10c632e475a5670010f817d406246b9771a1c2121` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/7318344161196391b369e91217937687ebc437e42fdcc10c4c456bde55e0db61` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/887c02ab98dbdd3ae22b2363b212dba005565738a572a2156e703dd3bf9b40af` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/a86fee6d68f77c63cd83f33d136be2c48f0ab7ab0414a93a0b711ec2a19c6883` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/ac649dcf28572cc8250759cc0f8571a4111361fb6923db34ff02901095cdc580` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/b480790b84c3a62fe6fa3486d26fd23988a5acd038261c04349ad4368107e6ca` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/c24e6e559fd66b092283a3bdcd925792e8dd7ca55ce1c7729d44d5b315ad8f75` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/cf67270dbe5367af59f1bf029f413b8b7b0fb7000cbd0ee534d369087d20601b` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/e5b0ab65b5f16ff7117db5cb636de47c5132352253497256c2abcdec7e785897` | pass | KF |  | We pass, Ruffle KF |
| `fuzz/f40458686ee60b6b4bd4fe59188ccadc6aeb4094f38536977c11e02430143052` | pass | KF |  | We pass, Ruffle KF |
| `hittesting/hittesting` | pass | KF |  | We pass, Ruffle KF |
| `hittesting/mask-hit-test` | pass | KF | untestable | We pass, Ruffle KF |
| `timeline/nav/clipDepth` | pass | KF | golden fixed to FP32 | We pass, Ruffle KF |
| `acid/acid-shapes-testing` | rm | KF (image KF) | = FP32 | rm |
| `acid/acid-text-x` | rm | KF | = FP32 | rm |
| `acid/acid-textfield` | rm | KF (image KF) | = FP32 | rm |
| `as3-loader/LoaderTest` | rm | KF | = FP32 | rm |
| `as3-loader/events/loader-events` | rm | KF | = FP32 (Win) | rm |
| `avm1movie` | rm | KF | = FP32 | rm |
| `flash_net_SharedObject` | rm | KF | untestable | rm |
| `flash_text_TextField` | rm | KF (image KF) | = FP32 | rm |
| `flash_text_TextField2` | rm | KF | = FP32 (Win) | rm |
| `getobjectsunderpoint` | rm | KF | = FP32 | rm |
| `esc` | fail (output_mismatch) | passes | = FP32 | Ruffle passes, we fail |

</details>

<details><summary><b>mixed_avm</b>: 2 rows (<a href="../tests/swfs/mixed_avm/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `avm2_loads_avm1_events` | rm | KF | = FP32 | rm |
| `avm1_loads_avm2` | fail (output_mismatch) | passes | = FP32 | Ruffle passes, we fail |

</details>

<details><summary><b>swf</b>: 5 rows (<a href="../tests/swfs/swf/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `define_shape_style_count/swf1` | pass; graded on one variant of 2 (`output.txt`) | passes |  | Both pass |
| `define_shape_style_count/swf2` | pass; graded on one variant of 2 (`output.txt`) | passes |  | Both pass |
| `lzma_length_too_long` | pass | KF | = FP32 | We pass, Ruffle KF |
| `swf_length_too_long` | pass | KF | = FP32 | We pass, Ruffle KF |
| `swf_length_zero` | pass | doesn't run (ignore = true) |  | Ruffle doesn't run, we pass |

</details>

<details><summary><b>timeline</b>: 5 rows (<a href="../tests/swfs/timeline/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `swf_9_event_goto_frame_script` | pass | KF | = FP32 | We pass, Ruffle KF |
| `swf_9_frame_script_dynamic_goto` | pass | KF | = FP32 | We pass, Ruffle KF |
| `swf_9_frame_script_goto_later_clip` | pass | KF |  | We pass, Ruffle KF |
| `frame_script_button_order` | rm | KF | = FP32 | rm |
| `frame_script_cleanup_replace_then_goto` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |

</details>

<details><summary><b>visual</b>: 7 rows (<a href="../tests/swfs/visual/_results/results_graphics.md">our results</a>)</summary>

| Test | Ours | Ruffle | FP32 | Bucket |
|---|---|---|---|---|
| `edittext/edittext_device_transform_basic` | pass; graded on one variant of 2 (`output.txt`) | passes |  | Both pass |
| `edittext/edittext_selection_color` | pass; graded on one variant of 2 (`output.txt`) | passes |  | Both pass |
| `fonts/leading_device_font` | pass; graded on one variant of 2 (`output.txt`) | passes |  | Both pass |
| `edittext/edittext_device_transform_metrics` | rm; graded on one variant of 2 (`output.txt`) | KF | = FP32 | rm |
| `edittext/edittext_device_transform_negative` | rm | KF | untestable | rm |
| `avm1_beginfill_undefined` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |
| `avm2_fill_u32max` | fail (output_mismatch) | passes |  | Ruffle passes, we fail |

</details>

