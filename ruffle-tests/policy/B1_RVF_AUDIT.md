# B1 audit: `RUFFLE_VS_FLASH_DIFFERENCES.md` against Flash Player 32 (2026-11-28)

Repo cleanup slice B1 (plan §16, ruling D13a). Every entry of [`RUFFLE_VS_FLASH_DIFFERENCES.md`](RUFFLE_VS_FLASH_DIFFERENCES.md) (the CORRECTED and REMOVED ones now live in [`RUFFLE_VS_FLASH_RETIRED.md`](RUFFLE_VS_FLASH_RETIRED.md)) was re-checked
with the local FP32 oracle (`tools/flash-oracle/`, LNX 32,0,0,465). Traces used direct pinned mode; images used the `draw()` wrapper at
the test's quality, or `--screen` for the non-LAYER blends. The FP32 output was compared with the graded golden (Ruffle's `output.txt`, or the
`flash_fixes` swap where one exists), with the upstream original in `~/CC/ruffle`, and with `output.ruffle.txt`. Our verdict is the
graphics-mode CI status at `70492af29`.

**Summary:** 66 headings, every one with a verdict: 54 capture-backed (some with harness-limited rows noted), 6
corrected, 4 removed, and 2 sub-sections of a capture-backed entry. The one entry the first pass left unverified
(`destpoint_edges`) was captured in the follow-up below. One runtime change: the AVM1 filter
default angle (`bitmap_filters` is now byte-identical to FP32). The three project-authored `output.flash.txt` files
(our own output, labelled as Flash since 2026-04) were replaced with FP32 captures. Re-run totals: 22 pre-oracle tests,
30 shumway fuzz rows, and 170 tests named by the later entries (159 traces and 112 images, plus 11 regression fixtures).

## Corrected and removed entries (the pre-oracle claims)

| entry | test(s) | FP32 vs Ruffle `output.txt` | ours | verdict |
|---|---|---|---|---|
| For-in order | `avm1/xml_attributes_read` | identical (forward order) | pass | CORRECTED: the claim "Flash = reverse order" was wrong |
| Sprite frame 0 visibility | `avm1/stage_object_enumerate` | identical | pass | REMOVED: obsolete |
| SWF6 `new TextField()` | `avm1/native_objects_swf6` | identical (`non-object: undefined`) | pass 115/115 (fixed s29) | CORRECTED: the blind review's finding is confirmed |
| SetTarget on removed base | `avm1/removed_base_clip_tell_target` | identical | pass | REMOVED: resolved |
| MCL unset param in SWF7 | `avm1/mcl_replace_root_swf7_to_swf{5,6}` | identical except the host `_url` lines; FP32 prints `rest=` | pass | CORRECTED: `rest=undefined` is not Flash |
| String relational compare | `avm{1,2}/string_relational_compare` | identical | pass | REMOVED: resolved |
| Filter angle precision | `avm1/bitmap_filters` | identical (`angle=44.9999999772279`) | pass only via epsilon → **byte-identical after B1's fix** | CORRECTED + runtime fix |
| Object.prototype ENUMERABLE | `avm1/global_proto_decls{,_delete}`, `global_instance_decls` | identical (`_delete`: host capabilities order; instance: host TZ) | ruffle_matched / mismatch | CORRECTED: the claim was inverted; real Flash gap (NO-GO L); fabricated `output.flash.txt` replaced |
| SWF5 LocalConnection etc. | `avm1/globals_swf5` | identical | pass | REMOVED: resolved s29 |
| Image reference semantics | (general note) | n/a | n/a | CORRECTED: `output.expected.png` is not always Flash |

## Capture-backed pre-oracle entries

| entry | test(s) | FP32 result | ours |
|---|---|---|---|
| Place-before-define | 30 × `from_shumway/fuzz/*` | 30/30 == golden | 30/30 pass |
| getBounds full thickness | gnash `DrawingApiTest`, `matrix_test` | == golden | ruffle_matched 92/93, pass |
| gotoFrameFromInterval runaway | gnash `gotoFrameFromInterval` | == golden (`output.ruffle.txt` is the runaway) | pass |
| URLVariables order | `avm2/bom`, `avm2/loader_load` | `bom` == golden this run (FP32 order is nondeterministic, s29); `loader_load` `Navigator::fetch` lines are Ruffle-harness-only (**unverified**) | mismatch (ACCEPTED_DIFFS Cat. 12) |
| `ruffle::isDependent()` | `avm2/dependent_strings` | == swapped golden | pass |
| AVM1 root name under a Loader | `avm2/avm1_root` | == golden | mismatch (open cross-VM work) |
| JSON.parse leading zeros | `avm2/json_parse_numbers` | == golden | pass |
| SWF4 setProperty unparseable | gnash `swf4opcode` | == golden | pass |
| goto past last frame | `avm2/goto_queued_invalid/swf9` | == golden (+3 overrun lines) | pass |
| draw() at LOW anti-aliases | `avm2/bitmapdata_opaque`, `blend_scroll` | == flash_fixes golden, 0 outliers | fail by decision (vs Flash: 4 ch / 195 px) |
| ConvolutionFilter convolves | `avm2/bitmapdata_applyfilter_destpoint_edges` | direct-mode screenshot == golden, 0 channels (the wrapper throws #1009) | known_failure |

## Every entry

| # | heading | verdict |
|---|---|---|
| 1 | ~~For-In Enumeration Order~~ (CORRECTED, B1) | CORRECTED |
| 2 | ~~Sprite Frame 0 Child Visibility~~ (REMOVED, B1) | REMOVED |
| 3 | ~~SWF6 `new TextField()` Returns Object, Not Undefined~~ (CORRECTED, B1) | CORRECTED |
| 4 | ~~SetTarget Debug Trace on Removed Base Clip~~ (RESOLVED upstream 2026-06-11) | REMOVED |
| 5 | ~~MCL Callback Unset Parameter Concatenation in SWF7~~ (CORRECTED, B1) | CORRECTED |
| 6 | ~~String Relational Comparison Uses UTF-8 Bytes vs UTF-16 Code Units~~ — RESOLVED 2026-08-01 | REMOVED |
| 7 | ~~Filter Angle Property Precision~~ (CORRECTED, B1) | CORRECTED |
| 8 | ~~Object.prototype Methods ENUMERABLE by Default~~ (CORRECTED, B1) | CORRECTED |
| 9 | ~~SWF5 Constructor Visibility: LocalConnection, NetConnection, Video (RESOLVED s29: see EOF)~~ (REMOVED, B1) | REMOVED |
| 10 | PlaceObject Before DefineSprite (Place-Before-Define) | CAPTURE-BACKED |
| 11 | Drawing-API `getBounds` Stroke Expansion: Full Thickness vs Geometric Half | CAPTURE-BACKED |
| 12 | `gotoFrameFromInterval`: Ruffle's Expected Output Is an Unbounded Runaway | CAPTURE-BACKED |
| 13 | ~~Image tests: reference semantics, and the inverse case (we match Ruffle, not Flash)~~ (CORRECTED, B1) | CORRECTED |
| 14 | AVM2 dynamic-property enumeration order: `URLVariables.toString` | CAPTURE-BACKED |
| 15 | Same mechanism, second test: `avm2/bom` | sub-section of #14 (CAPTURE-BACKED) |
| 16 | Ignore-list scope for `loader_load` / `bom` (corrected 2026-08-06, session 13) | sub-section of #14 (CAPTURE-BACKED) |
| 17 | Ruffle-internal rope-string introspection: `ruffle::isDependent()` | CAPTURE-BACKED |
| 18 | The name of an AVM1 root loaded by an AVM2 `Loader`: `_root` vs `_level-61440` | CAPTURE-BACKED |
| 19 | AVM2 `JSON.parse` number grammar: Flash's leading zeros vs serde's strict ECMA-404 | CAPTURE-BACKED |
| 20 | SWF4 `setProperty` with an unparseable string: Flash abandons the set, Ruffle stores 0 | CAPTURE-BACKED |
| 21 | AVM2 goto past the last frame: SWF ≤ 9 still runs the landing frame's script (Flash), Ruffle never does | CAPTURE-BACKED |
| 22 | AVM2 `BitmapData.draw()` at stage quality LOW: Flash anti-aliases, Ruffle does not (pixel axis) | CAPTURE-BACKED |
| 23 | AVM2 `applyFilter` ConvolutionFilter: Flash convolves, Ruffle copies (pixel axis) | CAPTURE-BACKED (follow-up: direct screenshot) |
| 24 | `avm2/bitmapdata_applyfilter_blur` (image) — golden is Ruffle's own blur, cropped at the sourceRect (s26) | CAPTURE-BACKED |
| 25 | AVM1 typing into an HTML TextField at index 0: Flash keeps the run's format, Ruffle drops it (`c0=0`) | CAPTURE-BACKED |
| 26 | AVM1 `BitmapData.applyFilter` onto an OPAQUE target, and live PlaceObject3 ColorMatrix caches (s27 w2b-avm1-applyfilter-flash) | CAPTURE-BACKED |
| 27 | `visual/filters/blur_quality` (image): the golden is not Flash, and ours is pixel-identical to Flash (s27 golden-provenance) | CAPTURE-BACKED |
| 28 | JPEG chroma upsampling: Flash's IJG-v7+ DCT-scaled decode vs Ruffle's triangle filter (pixel axis) | CAPTURE-BACKED |
| 29 | s27 golden swaps: five Ruffle image goldens replaced by Flash Player 32 captures (`ruffle-tests/flash_fixes/`) | CAPTURE-BACKED |
| 30 | s28 trace-provenance: Ruffle trace goldens checked against Flash Player 32 (2026-11-25) | CAPTURE-BACKED |
| 31 | s28 w2-glyph-quarter-snap: embedded glyph outlines snap to 1/4 px; slanted text-box borders are heavier and unshifted | CAPTURE-BACKED |
| 32 | s28 w1b-rm-avm1-misc B8: watch_recursion goldens lost FP32's trailing spaces (2026-11-25) | CAPTURE-BACKED |
| 33 | gnash action_execution_order_test12 (fp10): onEnterFrame of a clip removed later in the same tick | CAPTURE-BACKED |
| 34 | s28: `hitTest(x, y, true)` uses the clip's last-RENDERED bounds in the frame its transform changes | CAPTURE-BACKED |
| 35 | Display DropShadow at a fractional offset: Flash interpolates, Ruffle snaps to the nearest pixel (s28 w2-filter-residuals-land) | CAPTURE-BACKED |
| 36 | gnash `simple_loop_test` (image): Flash pixel-snaps the 1-px outline; the Ruffle golden AA-straddles it (s28 n-stroke-snap) | CAPTURE-BACKED |
| 37 | s28 stroke snap at quality LOW: 31 image comparisons lose a Ruffle golden while moving toward Flash (s28 snap-pixel-audit) | CAPTURE-BACKED |
| 38 | Unfiltered cacheAsBitmap: no pixel snap at quality HIGH (s28 w2-lowq-sample-point) | CAPTURE-BACKED |
| 39 | s28 w2-loaded-shell-land: MovieClipLoader fires `onLoadProgress` twice per load (2026-11-25) | CAPTURE-BACKED |
| 40 | AVM2 TextField selection background is tinted by the field's colour transform (Ruffle draws it untinted) | CAPTURE-BACKED |
| 41 | s28: PlaceObject onto an occupied depth — SWF 5 keeps both; and the "Failed to place" warning is Flash (ErrorReporting) | CAPTURE-BACKED |
| 42 | s28 w2b-gnash-holds: gnash hidden-gap HOLDs answered by FP32 (2026-11-25) | CAPTURE-BACKED |
| 43 | Drawing-API strokes: Flash's device-space stroke rule (s28 n-drawapi-stroke-snap) | CAPTURE-BACKED |
| 44 | s28 lowq-recapture: quality=LOW image goldens that are not FP32 at LOW (2026-11-25) | CAPTURE-BACKED |
| 45 | Flash quality=LOW gradient paint: corner sample, spread translation 255/256, snapped placement (s28 lowq-corner-rule) | CAPTURE-BACKED |
| 46 | s29 LOW swap candidates: Windows FP32 check (s29 coordinator, 2026-11-26) | CAPTURE-BACKED |
| 47 | AVM2 `BitmapData.paletteMap` reads `arr[i]`; Ruffle reads `arr[i-1]` (s29 w2-palettemap-land, 2026-11-26) | CAPTURE-BACKED |
| 48 | s29 skewed text box: Flash does not size-snap a sheared/rotated EditText box; HIGH coverage is 4 sub-scanlines x exact x (s29 w2-text-coverage-land, 2 | CAPTURE-BACKED |
| 49 | s29 w1-disposition-audit / w2-disposition-land: corrections and new Ruffle≠Flash entries (2026-11-26) | CAPTURE-BACKED |
| 50 | Two image goldens swapped to FP32 LOW: `text_field_mask`, `gradientTransform` (s29 w2-pixel-gaps-land, 2026-11-26) | CAPTURE-BACKED |
| 51 | AVM2 rm pool landed: Date capture host, debug `[file:line]`, freestanding `super`, interface aliases, `scrollV` (s29 w2-rm-avm2-land, 2026-11-26) | CAPTURE-BACKED |
| 52 | s29 LOW TSNAP golden swaps (s29 coordinator, 2026-11-27) | CAPTURE-BACKED |
| 53 | s29 w2b-tabindex: `_root.tabIndex` raw-property mode (2026-11-27) | CAPTURE-BACKED |
| 54 | goto target frame runs its children in TAG order (Ruffle runs the frame's DoActions first) | CAPTURE-BACKED |
| 55 | s29 MovieClip method rules: super() on a clip `this`, `meth` hook, `_width` sign, form BOM, blendMode 0/15, 16.16 rotation matrix (s29 w2-rm-avm1-gnas | CAPTURE-BACKED |
| 56 | s29 LOW stroke raster golden swaps (s29 coordinator, 2026-11-27) | CAPTURE-BACKED |
| 57 | s30 acid-large FP32 LOW swap (s30 coordinator, 2026-11-27) | CAPTURE-BACKED |
| 58 | s30 AVM2 layer-group fixtures: Ruffle golden → FP32 `--screen` (s30 coordinator, 2026-11-27) | CAPTURE-BACKED |
| 59 | s30 w2-rm-avm2-land: eight AVM2 rules from `w1-rm-avm2`, plus pixelBounds, clip layers, two golden fixes (2026-11-27) | CAPTURE-BACKED |
| 60 | s30 `avm2/array_sort_swf10_32bit` / `_64bit`: both goldens are Flash; the split is the HOST projector's bitness (2026-11-27) | CAPTURE-BACKED |
| 61 | s30 w2-lowq-land FP32 LOW grading (coordinator, 2026-11-27) | CAPTURE-BACKED |
| 62 | s30 ALPHA blend: a PAINTED alpha-0 child pixel erases the layer (w1-lowq-residues → w2-lowq-land, 2026-11-27) | CAPTURE-BACKED |
| 63 | s30 LOW DefineFont2 advances round UP to a whole px, SWF 7+ only (w2-lowq-land → w2b-lowq-text, 2026-11-27) | CAPTURE-BACKED |
| 64 | s30 `XML.prototype.load` on a non-XML receiver (s30 w2-rm-avm1-gnash-land, 2026-11-27) | CAPTURE-BACKED |
| 65 | s30 SetMember on a version-hidden native MovieClip.prototype member (s30 w2-rm-avm1-gnash-land, 2026-11-27) | CAPTURE-BACKED |
| 66 | s30 ASnative(900/901, n) identity: fresh object per call at SWF6+ (s30 w2-rm-avm1-gnash-land, 2026-11-27) | CAPTURE-BACKED |

## Per-test FP32 re-run of the s26–s30 entries

Traces: FP32 lines differing from the graded golden (0 = byte-identical after trailing-whitespace trim). Images: channels over the
test's tolerance against the graded golden, after `apply_flash_fixes.py`.

| test | trace diff lines | image vs graded golden |
|---|---:|---|
| `avm1/goto_rewind_movieclip_replace` | 0 |  |
| `avm1/mcl_loadclip` | 1 |  |
| `avm1/mcl_mislabeled_target` | 1 |  |
| `avm1/mcl_target_png` | 1 | ch>tol=424993 (AVM1 loadMovie child in the AS3 wrapper never loads) |
| `avm1/mcl_unloadclip` | 0 |  |
| `avm1/mouse_events_visible_enabled` | 12 | ch>tol=598288 (input.json mouse) |
| `avm1/movieclip_hittest_shapeflag` | 0 |  |
| `avm1/placeobject_occupied_depth` | 0 |  |
| `avm1/tab_ordering_properties_tab_index_edge_case` | 0 |  |
| `avm1/watch_recursion_double_swf6` | 0 |  |
| `avm1/watch_recursion_swf6` | 0 |  |
| `avm2/array_sort_swf10_32bit` | 2 |  |
| `avm2/array_sort_swf10_64bit` | 0 |  |
| `avm2/bitmapdata_applyfilter_blur` | 0 | 73140 ch: Ruffle golden ≠ FP32, as the entry states |
| `avm2/bitmapdata_filter_sourcerect` | 0 | 0 |
| `avm2/bitmapdata_opaque` | 0 | 0 |
| `avm2/bitmapdata_palettemap_opaque` | 0 |  |
| `avm2/blend_scroll` | 0 | 0 |
| `avm2/displayobject_mask` | 0 | 0 |
| `avm2/displayobject_scrollrect` | 0 | 0 |
| `avm2/edittext_getcharboundaries_culling` | 0 |  |
| `avm2/freestanding_superclass` | 0 |  |
| `avm2/graphics_bad_direct_commands` | 0 | 0 |
| `avm2/graphics_draw_path` | 0 | 0 |
| `avm2/graphics_gradients` | 0 | 0 |
| `avm2/loader_applicationDomain` | 0 |  |
| `avm2/loader_loadbytes_events` | 212 | 0 |
| `avm2/mouse_pick_dobj_mask` | 4 | 0 |
| `avm2/slot_holes_fail` | 0 |  |
| `avm2/slot_id_exceeds_trait_count` | 0 |  |
| `avm2/stage3d_texture` | 0 | ch>tol=623338 (Stage3D not captured by draw()) |
| `avm2/swf_9_goto_in_construct_frame` | 1242 |  |
| `avm2/swz` | 0 |  |
| `avm2/symbol_class_conflict` | 0 | 5293 ch: Ruffle golden ≠ FP32, as the entry states |
| `avm2/textblock_releaselines` | 0 |  |
| `avm2/textline_atom_index_at_char_index` | 0 |  |
| `avm2/try_catch_typed` | 0 |  |
| `avm2/verify_method_info_duplicate` | 2 |  |
| `avm2/weird_superinterface_properties` | 0 |  |
| `from_avmplus/as3/Math/e15_1_2_2` | 0 |  |
| `from_avmplus/as3/Types/Number/cos` | 2 |  |
| `from_avmplus/regress/bug_479786` | 0 |  |
| `from_avmplus/regress/bug_558863_swf10` | 0 |  |
| `from_gnash/actionscript.all/LoadVars-v6` | 0 |  |
| `from_gnash/actionscript.all/Sound-v5` | 0 |  |
| `from_gnash/misc-ming.all/BeginBitmapFill` | 0 | 24 ch, within the test's max_outliers: FP32 passes against the golden |
| `from_gnash/misc-ming.all/loop/simple_loop_test` | 0 | swap (frameN comparisons (swap graded s28)) |
| `from_gnash/misc-ming.all/matrix_test` | 0 |  |
| `from_gnash/misc-ming.all/morph_test1` | 0 | swap (frameN comparisons (swap graded s28)) |
| `from_gnash/misc-swfc.all/action_execution_order_test12` | 22 |  |
| `from_gnash/misc-swfc.all/gotoFrameFromInterval` | 0 |  |
| `from_shumway/MaskTest-3` | 0 | 0 |
| `from_shumway/acid/acid-chars` | 0 | 3024 ch: Ruffle golden ≠ FP32, as the entry states |
| `from_shumway/acid/acid-color` | 0 | 0 |
| `from_shumway/acid/acid-color-0` | 0 | 26477 ch: Ruffle golden ≠ FP32, as the entry states |
| `from_shumway/acid/acid-filter` | 0 | 0 |
| `from_shumway/acid/acid-gc` | 0 | 0 |
| `from_shumway/acid/acid-gradient` | 0 | 75465 ch: Ruffle golden ≠ FP32, as the entry states |
| `from_shumway/acid/acid-gradient-0` | 0 | 69205 ch: Ruffle golden ≠ FP32, as the entry states |
| `from_shumway/acid/acid-gradient-1` | 0 | 0 |
| `from_shumway/acid/acid-gradient-2` | 0 | 3002 ch: Ruffle golden ≠ FP32, as the entry states |
| `from_shumway/acid/acid-large` | 0 | 0 |
| `from_shumway/acid/acid-scale` | 0 | 0 |
| `from_shumway/acid/acid-text` | 0 | 18522 ch: Ruffle golden ≠ FP32, as the entry states |
| `from_shumway/avm2/flash/geom/transform/pixelBounds` | 0 |  |
| `from_shumway/doubleAndRegister` | 0 | 772 ch: Ruffle golden ≠ FP32, as the entry states |
| `from_shumway/gradient` | 0 | 15897 ch: Ruffle golden ≠ FP32, as the entry states |
| `from_shumway/gradientTransform` | 0 | 0 |
| `from_shumway/invalidClipDepth` | 0 | 0 |
| `from_shumway/timeline/nav/clipDepth` | 0 |  |
| `regression/avm1_applyfilter_bevel` | 0 |  |
| `regression/avm1_applyfilter_blur` | 0 |  |
| `regression/avm1_applyfilter_convolution` | 0 |  |
| `regression/avm1_applyfilter_glow` | 0 |  |
| `regression/avm1_asnative_mc_probe_swf5` | 0 |  |
| `regression/avm1_asnative_mc_probe_swf6` | 0 |  |
| `regression/avm1_edittext_html_typed_runs` | 2 |  |
| `regression/avm1_edittext_rotated_borders` | 0 | 0 |
| `regression/avm1_edittext_rotated_color` | 0 | 0 |
| `regression/avm1_edittext_rotated_glyphs` | 0 | 0 |
| `regression/avm1_gnash_flash_probes` | 0 |  |
| `regression/avm1_gnash_flash_probes_v5` | 0 |  |
| `regression/avm1_gnash_flash_probes_v6` | 0 |  |
| `regression/avm1_hittest_shape_stale_matrix` | 0 |  |
| `regression/avm1_mc_super_native_probe` | 0 |  |
| `regression/avm1_mcl_load_tick` | 0 |  |
| `regression/avm1_nested_po3_filters` | 0 | 0 |
| `regression/avm1_rotation_matrix_fixed` | 0 |  |
| `regression/avm1_runtime_filters` | 0 | 0 |
| `regression/avm1_tabindex_fn2_root_raw` | 0 |  |
| `regression/avm1_tabindex_fresh_child_coerce` | 0 |  |
| `regression/avm1_tabindex_read_first_coerce` | 0 |  |
| `regression/avm2_bitmapdata_palettemap_index` | 0 |  |
| `regression/avm2_edittext_selection_cxform` | 0 | 0 |
| `regression/avm2_layer_group_alpha` | 0 | 0 (`--screen`; the swapped golden is a screen capture) |
| `regression/avm2_layer_group_erase` | 0 | 0 (`--screen`; the swapped golden is a screen capture) |
| `regression/avm2_mask_removal_script` | 0 |  |
| `regression/avm2_pixelbounds_offlist` | 0 |  |
| `regression/group_alpha_shadow_shape_a50` | 0 | 0 |
| `regression/lowq_glyph_probe_df2` | 0 | 0 |
| `regression/lowq_gradient_orient_probe` | 0 | 0 |
| `regression/lowq_stroke_probe` | 0 | 0 |
| `regression/lowq_tsnap_tie_probe` | 0 | 0 |
| `text/br_at_start` | 0 | 0 |
| `text/style_changes_in_html` | 0 | ch>tol=24446 (device font (host)) |
| `timeline/swf_9_event_goto_frame_script` | 0 |  |
| `timeline/swf_9_frame_script_dynamic_goto` | 0 |  |
| `visual/blend_modes/add` | 0 | 0 |
| `visual/blend_modes/alpha_no_layer` | 0 | 0 (`--screen`; the swapped golden is a screen capture) |
| `visual/blend_modes/darken` | 0 | 0 |
| `visual/blend_modes/difference` | 0 | 0 |
| `visual/blend_modes/erase_no_layer` | 0 | 0 (`--screen`; the swapped golden is a screen capture) |
| `visual/blend_modes/hardlight` | 0 | 0 |
| `visual/blend_modes/invert` | 0 | 0 |
| `visual/blend_modes/layer_alpha` | 0 | 0 (`--screen`; the swapped golden is a screen capture) |
| `visual/blend_modes/layer_erase` | 0 | 0 (`--screen`; the swapped golden is a screen capture) |
| `visual/blend_modes/lighten` | 0 | 0 |
| `visual/blend_modes/masked_layer_cached_children` | 0 | 0 |
| `visual/blend_modes/multiply` | 0 | 0 |
| `visual/blend_modes/overlay` | 0 | 0 |
| `visual/blend_modes/overlay_onto_stage` | 0 | 12407 ch, within the test's max_outliers: FP32 passes against the golden |
| `visual/blend_modes/screen` | 0 | 0 |
| `visual/blend_modes/shader_as_mask` | 0 | 0 |
| `visual/blend_modes/shader_without_shader` | 0 | 0 |
| `visual/blend_modes/subtract` | 0 | 0 |
| `visual/cache_as_bitmap/avm1_color` | 0 | 0 |
| `visual/cache_as_bitmap/avm2_button` | 0 | 826 ch: Ruffle golden ≠ FP32, as the entry states |
| `visual/cache_as_bitmap/drawing_api` | 0 | 0 |
| `visual/cache_as_bitmap/edittext_scroll` | 0 | 1264 (no capture written (device text row)) |
| `visual/definefont4` | 0 | 0 |
| `visual/drawing_api/cursor` | 0 | 0 |
| `visual/drawing_api/drawing_order` | 0 | 0 |
| `visual/drawing_api/fills_and_lines` | 0 | 36155 ch: Ruffle golden ≠ FP32, as the entry states |
| `visual/drawing_api/gradient_focal_point` | 0 | 0 |
| `visual/edittext/edittext_border_transform` | 0 | 141 (multi-tick comparison, not re-graded) |
| `visual/filters/any_blur_scales_with_screen` | 0 | (80, (stage scale (SIZE)) |
| `visual/filters/avm1_convolution_initialization` | 0 |  |
| `visual/filters/bevel` | 0 | ch>tol=116897 (default device font (host)) |
| `visual/filters/bevel_full` | 0 | ch>tol=110141 (default device font (host)) |
| `visual/filters/bevel_inner` | 0 | ch>tol=73381 (default device font (host)) |
| `visual/filters/bevel_outer` | 0 | ch>tol=126477 (default device font (host)) |
| `visual/filters/blur_fractional` | 0 | 0 |
| `visual/filters/blur_pass_scaling` | 0 | 0 |
| `visual/filters/blur_quality` | 0 | 205332 ch: Ruffle golden ≠ FP32, as the entry states |
| `visual/filters/blur_scales_with_screen` | 0 | (200, (stage scale (SIZE)) |
| `visual/filters/blur_size_grows` | 0 | 99011 ch: Ruffle golden ≠ FP32, as the entry states |
| `visual/filters/color_matrix` | 0 | 0 |
| `visual/filters/displacement_map` | 0 | 38375 ch: Ruffle golden ≠ FP32, as the entry states |
| `visual/filters/displacement_map_scales_with_screen` | 0 | (400, (stage scale (SIZE)) |
| `visual/filters/displacement_map_through_applyFilter` | 0 | 0 |
| `visual/filters/displacement_map_through_filters` | 0 | 0 |
| `visual/filters/drop_shadow` | 0 | ch>tol=49187 (default device font (host)) |
| `visual/filters/drop_shadow_angles` | 0 | 68725 ch: Ruffle golden ≠ FP32, as the entry states |
| `visual/filters/drop_shadow_scales_with_screen` | 0 | (400, (stage scale (SIZE)) |
| `visual/filters/empty_child_filter_bounds` | 0 | 0 |
| `visual/filters/glow` | 0 | ch>tol=31905 (default device font (host)) |
| `visual/filters/glow_pass_scaling` | 0 | 0 |
| `visual/filters/glow_with_alpha_strength` | 0 | ch>tol=67343 (default device font (host)) |
| `visual/filters/glow_without_composite_source` | 0 | ch>tol=30907 (default device font (host)) |
| `visual/fonts/glyph` | 0 | 0 |
| `visual/opaque_background` | 0 | 0 |
| `visual/simple_shapes/gradients/focal_radial` | 0 | 0 |
| `visual/simple_shapes/gradients/gradients` | 0 | 0 |
| `visual/simple_shapes/gradients/reflect` | 0 | 0 |
| `visual/simple_shapes/layers` | 0 | 0 |
| `visual/simple_shapes/masks` | 0 | 4119 ch: Ruffle golden ≠ FP32, as the entry states |
| `visual/simple_shapes/masks_equal_clipdepth` | 0 | 4119 ch: Ruffle golden ≠ FP32, as the entry states |
| `visual/simple_shapes/overlaps` | 0 | 0 |
| `visual/simple_shapes/strokes/scale` | 0 | 0 |
| `visual/simple_shapes/text_field_mask` | 0 | 0 |

## Capture-backed "Ruffle golden is wrong": input for slice U1

1. Every `ruffle-tests/flash_fixes/fixes.json` entry (100 at B1; 9 re-graded here: the 6 blend/layer-group screen swaps, `bitmapdata_opaque`, `blend_scroll` and `dependent_strings`, all == FP32).
2. Rows whose upstream golden B1's FP32 run shows is not Flash, with no swap (we do not equal Flash either, so there is nothing to swap in):
   - `avm2/bitmapdata_applyfilter_blur` (image, 73140 outliers over tolerance 12 (limit 0), max 246)
   - `avm2/symbol_class_conflict` (image, 5293 outliers over tolerance 0 (limit 0), max 255)
   - `from_shumway/acid/acid-chars` (image, 3024 outliers over tolerance 0 (limit 0), max 255)
   - `from_shumway/acid/acid-color-0` (image, 26477 outliers over tolerance 3 (limit 3), max 255)
   - `from_shumway/acid/acid-gradient` (image, 75465 outliers over tolerance 1 (limit 0), max 172)
   - `from_shumway/acid/acid-gradient-0` (image, 69205 outliers over tolerance 1 (limit 0), max 11)
   - `from_shumway/acid/acid-gradient-2` (image, 3002 outliers over tolerance 1 (limit 0), max 255)
   - `from_shumway/acid/acid-text` (image, 18522 outliers over tolerance 0 (limit 0), max 255)
   - `from_shumway/doubleAndRegister` (image, 772 outliers over tolerance 0 (limit 0), max 255)
   - `from_shumway/gradient` (image, 15897 outliers over tolerance 3 (limit 0), max 9)
   - `visual/cache_as_bitmap/avm2_button` (image, 826 outliers over tolerance 1 (limit 0), max 255)
   - `visual/drawing_api/fills_and_lines` (image, 36155 outliers over tolerance 2 (limit 0), max 255)
   - `visual/filters/blur_quality` (image, 205332 outliers over tolerance 6 (limit 0), max 9)
   - `visual/filters/blur_size_grows` (image, 99011 outliers over tolerance 3 (limit 0), max 230)
   - `visual/filters/displacement_map` (image, 38375 outliers over tolerance 20 (limit 72), max 254)
   - `visual/filters/drop_shadow_angles` (image, 68725 outliers over tolerance 2 (limit 0), max 255)
   - `visual/simple_shapes/masks` (image, 4119 outliers over tolerance 0 (limit 0), max 255)
   - `visual/simple_shapes/masks_equal_clipdepth` (image, 4119 outliers over tolerance 0 (limit 0), max 255)
   - `visual/video/colorconversion/h263` (image, 563 018 channels, max 8; FP32 Linux draw() == Linux screen == Windows draw(); found in the follow-up)
   - `visual/filters/blur_quality` and `avm2/bitmapdata_applyfilter_blur` are included above (Ruffle renders; see their RvF entries).
3. `avm2/loader_load` / `avm2/bom`: the goldens are one Ruffle hash order; FP32's order is nondeterministic (report it as "not reproducible", not as "wrong").

Not U1 input: the CORRECTED entries above, where Ruffle's golden was right.

## Follow-up: the other three policy docs (2026-11-28)

The maintainer asked for the "unverified (pre-oracle)" markers in `ACCEPTED_DIFFS.md`, `RUFFLE_COMPAT_TWEAKS.md` and
`FLASH_BUGS_REPLICATED.md` to be tested as well. All 23 were run through FP32, and each marker is replaced by a
`B1 follow-up` verdict line in its doc. Captures are in `captures/b1/`.

| doc | entry | FP32 result | verdict |
|---|---|---|---|
| AD | `date` × 4 (NaN year, TimezoneOffset, UTCHours, Infinity getters) | with `TZ=NPT-5:45`, == golden except the 5 current-time lines | **REFUTED**: our 46 diff lines are deterministic Flash output; `date` removed from `ignored_tests.txt` |
| AD | `native_subclasses` | == golden (test TZ) | OBSOLETE (passes) |
| AD | `array_sort` × 2 | == golden | OBSOLETE (passes) |
| AD | `movieclip_getbounds` | == golden | OBSOLETE (passes) |
| AD | `movieclip_library_state_values` × 2 | `_xmouse = 0` (host pointer); `_url` == golden | capture-backed (host and harness limits) |
| AD | Category 6 | n/a | moot (empty) |
| AD | `movieclip_hittest_shapeflag` drawing API | == golden | OBSOLETE |
| AD | `h263` | 563 018 ch off the golden (Linux == Windows == screen) | **golden is NOT Flash**; U1 candidate |
| AD | `masks` × 2 | 4 119 ch off the golden | golden is NOT Flash (as RvF s28 found) |
| AD | `bitmapdata_applyfilter_blur` residual | the golden is Ruffle's; the text band is a host font | partly verified |
| AD | `eforin_002` | order differs from the golden again | capture-backed (nondeterministic, Cat. 12) |
| RCT | text field +1 px | direct screenshot: 21×11 box, minus the bottom-right corner pixel | **capture-backed: it is Flash behaviour** |
| RCT | Matrix3D.recompose tolerance | `recompose_edge_cases` == golden; we were ruffle_matched (16 lines) | **REFUTED, then FIXED**: FP composes with full 4x4 products (NaN propagation); now byte-identical |
| RCT | bound methods on String receivers | `primitive_bound_methods` == golden; we print `false` where Flash prints `true` | **REFUTED**: real gap |
| FBR | `Function.length`, `Vector3D.nearEquals`, colorTransform aMult, duplicateMovieClip TextSnapshot | == golden, and all pass | capture-backed |

Also in the follow-up:
- `regression/avm1_edittext_html_typed_runs`, re-run with `--type CD`: 2/2 runs == golden.
- New tool: `tools/flash-oracle/direct_shot.py`, a direct-mode (pinned) screenshot. It reached `destpoint_edges`
  and `frame_size_translated_*`, which the `draw()` wrapper cannot render.

**Still out of reach:**
- mouse-input rows (`mouse_events_visible_enabled`, `mouse_pick_dobj_mask`, the `frame_size_translated` click
  line): `xgrab` has no mouse injection;
- `*_scales_with_screen`: the viewport scale is not modelled;
- `loader_load`'s `Navigator::fetch` lines: Ruffle-harness output;
- device- and default-font rows: host fonts.

**New real gaps:**
- `avm2/matrix3d_recompose_edge_cases` (16 lines): FIXED in the follow-up.
- `avm1/date` (46 lines, about five mechanisms): Ruffle passes this test, so porting its AVM1 date arithmetic is the route.
- `avm2/primitive_bound_methods` (1 line): needs an avmplus source read.
