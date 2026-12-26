# NO-GO register: work ruled not worth doing (and why)

**Maintained by:** each fan-out coordinator at closeout. Add new verdicts, move refuted ones to §2, and keep every
reopen criterion current. Companion doc: [`PROJECT_STATE.md`](PROJECT_STATE.md) (state + what IS worth doing).
**Compiled:** 2026-11-26, after session 28; **updated 2026-11-27 at s29 closeout** (arc §30, PB §28) **at s30 closeout** (arc §31, PB §29) **and at s31 closeout** (arc §32, PB §30) **and at s33 closeout** (arc §34, PB §32) **and at s34 closeout** (arc §35, PB §33), from the arc §20–§29, the playbook §18–§27, the s28 reports and the memory
notes. Each claim is cited to where it was ruled.


**Read this first.** Every entry below is a *claim to re-test*, not an instruction
(`memory/disposition-docs-age-into-instructions.md`). In s20, seven standing verdicts fell in one
session, and each one fell when someone built the thing and ran it, not when someone read about it. So every
row carries a reopen criterion. Since the 2026-11-24 ruling, the target is **Flash Player 32**. A NO-GO
whose reason was "it costs a Ruffle-golden pass" is suspect wherever the golden is not Flash.

**Statuses** come from the FINAL s29 results on master (`51ab63688`, run `45938113471`, graphics; NG `63bcc2dd8`). "rm" means
`ruffle_matched`. **Golden provenance** comes from `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance.md` (TP).

**Abbreviations**
- Arc: `polish-sweep-arc.md`
- PB: `graphics-fanout-playbook.md`
- s28/…: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/…`
- KF: `known_failure`
- RvF: `RUFFLE_VS_FLASH_DIFFERENCES.md`

---

## 1. Standing NO-GO / declined verdicts

### 1a. Trace axis

| item | rows affected | verdict + reason | ruled where | reopen criterion |
|---|---|---|---|---|
| ~~**action_order family**~~ | 0 | **CLOSED s31** (`99162544a` w1-exec-order, `d9e2d5856` w2-init-action-order): a removed clip frees its depth at once, onLoad / onUnload / goto replays run in Flash's order, and init actions queue at their tag's place. `ActionOrderTest3/4/5`, `PlaceAndRemove`, `extend_test`, `_test`, `_test6`, `_test10`, `loop_test6/7/10` pass; four goldens were cut short and carry `num_ticks` flash_fixes. Left: only `__fp9` variant rows, which record Flash Player 9 | s31/w1-exec-order, w2-init-action-order | none |
| ~~`global_proto_decls`, `global_instance_decls`~~ (PASS s32); `global_proto_decls_delete` | 1 avm1 (rm) | ACCEPTED: `_delete` equals Flash on Linux; its golden is a Windows recording that puts `System.capabilities.manufacturer` elsewhere | s32/w1-global-builders, s32/w2-global-instances. ACCEPTED Cat 15 | A ruling to grade it against Linux Flash |
| `globals_monkeypatch` | 1 avm1 (mismatch, KF) | NO-GO: the `_global` indirection arc. Upstream rewrote the test (drift), and +5 lines in s25 | Arc §22.5, §23.4. s23 w1-trace-tail §5. Arc §29.4 | FP32 cannot test the last 38 golden lines (they need a `FileReference.browse` host dialog, per TP). Reopen if a `_global`-indirection arc is funded for games |
| ~~`external_interface_monkeypatch`~~ (PASS s32, w2-avm1-paths) | 1 avm1 (mismatch, KF, 4/139) | NO-GO (L): needs an AS-level `ExternalInterface.as` port (`_initJS`/`_toJS`/`_callOut`…) | s23/w1-drift-avm1. s24/w1-avm1-tail. Arc §29.4 | Golden = Flash (TP). Reopen if an EI.as port is funded for another reason, such as games that monkeypatch EI |
| ~~`GradientFillTest`~~ (DONE s32, w2-gradients) | gnash misc-ming (`__fp9` passes; the Flash 10 row is 2 lines short) | Was NO-GO (L+): exact Flash gradient readback. `gradient_ramp.h` and `bd1_gradient_flush` (`action.c`) now have Flash's ramp, corner sample and tie rule | s18, s19, s22, s27, s32. `RUFFLE_VS_FLASH_DIFFERENCES.md` "s32 Gradients" | The 2 lines (225, 230) are a Flash 10 recording; FP32 on Windows equals the Flash 9 golden. A golden swap needs the maintainer's ruling |
| shumway `esc` | 1 (mismatch, 1/2 since s32) | NO-GO (AOT ceiling): the test compiles ABC with ESC at runtime and `loadBytes`es it. The compiler now runs to its end and makes its 388-byte SWF (the #1009 was `callproplex` passing a null `this` to a method, fixed in s32); only running that SWF is missing | s26 audit (re-priced). Arc §27.4, §29.4. s32/w3-avm2-media | Never under AOT, unless an ABC interpreter ships |
| `avm2/avm1_root` `_level0` | 1 (mismatch, KF, 12/58) | Measured NO-GO: a "temporal attachment state" rule. Flash's own file holds both answers ten lines apart. "Do not build a third gate" (two narrowing gates were built and refuted) | s20 (Arc §21.5). s24/w1-avm2-tail §0.3. s26 audit | A new mechanism hypothesis, plus a Flash fixture that pins the temporal rule. Golden = Flash (TP) |
| ~~`set_property_values/swf4`~~ (PASS s32, `a3b285c0c`: the Flash-exact SWF 4 `setProperty`) | 1 avm1 (mismatch, KF) | User ruling 2026-09-29 is to match Flash. The store-0 trade (+1 rm by demoting `swf4opcode`) is DECLINED: "do not re-price it". The "print 1/0" rider was refuted (it would match Ruffle, not Flash) | Arc §22.5. s26 audit | A Flash-exact SWF4 `setProperty` arc (L) gets funded. It covers the `"10x"` abandon, 16.16 `_xscale` quantisation, and `Object is not a function` warning lines. Golden = Flash with `--log-warnings` (TP) |
| `mixed_avm/avm1_loads_avm2` | 1 (mismatch, 3/7) | NO-GO (L): needs an AVM1-parent → AVM2-child arc | s22/w1-crossvm §4.3. s24 §0.3. s26 audit | That arc gets funded. Golden = Flash (TP) |
| ~~`sandbox_type_remote`~~ | 0 | **PASSES s31** (`c912f2536` w2-avm1-rows), both the AVM1 and the AVM2 row. The "needs a harness that serves a remote origin" premise fell | s31/w2-avm1-rows | none |
| ~~`avm2/verify_method_info_duplicate`~~ | 0 | **PASSES s31** (`da5017eeb` w1-avm2-lifecycle), and `_oob` still passes | s31/w1-avm2-lifecycle | none |
| `avm2/bom`, `avm2/loader_load` | 2 (mismatch) | **NO-GO: Flash-nondeterministic** (resolved s29). FP32 AVM2 for-in order is hash-scattered and changes between runs of the same SWF, so no deterministic model matches its golden. Same class as `eforin_*`. `loader_load` is 125/128 since s32: two lines are the order, the third is `Test/onFrame()` without its `[Test.as:63]` suffix, and that golden is Ruffle's (its `test.toml` says that the test does not run in Flash) | s29 coordinator FP32 captures (`w1-local-oracles/w1-disposition-audit/forin_order`). s29/w2-disposition-land. s32/w3-avm2-media | None while the oracle is nondeterministic |
| `avm2/coerce_property` | 1 (rm, 1 line of 36) | NO-GO: the line prints a heap address of the recording machine (`Object@ca74cb9`) | s32/w3-avm2-media | None |
| `avm2/soundchannel_position` | 1 (rm, 66/140) | NO-GO: the golden has two header lines of the recorder and the positions of a real sound device, read by the wall clock in steps of 1024 samples | s32/w3-avm2-media | None |
| `avm2/sprite_dropTarget` | 1 (rm) | OPEN QUESTION: the only difference is one `TypeError #1009` report (two lines) that we print for the script's own null access, and that the golden does not have | s32/w3-avm2-media | An FP32 capture with the mouse replayed: the probe `drop_target` of `w3-avm2-media-oracles`, which traces `ready` first (the test itself could not be captured). With the two lines: a `flash_fixes` golden. Without them: our error reporting is wrong here |
| `eforin_001`, `eforin_002` | 2 from_avmplus (mismatch) | ACCEPTED Cat 12: for-in order is implementation-defined | ACCEPTED Cat 12. s26 audit (wording fixed) | None. TP: FP32 for-in order is nondeterministic (run 1 ≠ run 2) |
| gnash `ButtonPropertiesTest` | 1 (rm) | OPEN, not a runtime gap: its `input.json` lacks a last mouse move, and ten golden lines lost a trailing blank. With both corrected it passes in both modes | s33/w1-trace-small | A Flash replay with the mouse; the one tried found no window to click |
| gnash `misc-mtasc.all/TextFieldTest` | 1 (rm, 1 line) | HOLD: the height of a field in the host's font. Ours 16, Flash on Linux 17, golden 17.05. Rounding ascent and descent up gives 17 but contradicts the `TextField-v*` goldens | s32/w1-device-text, s33/w1-trace-small | A height rule for AVM1 device fonts that fits both |
| `regression/avm2_gradient_focal_steps` | 1 (failing, ours) | HOLD: 1 of 81,920 pixels. Kept because it alone covers `draw` placement at LOW | s33/w2-gradient-spread | A capture that shows how Flash rounds that step |
| gnash `argstest-v8` | 1 (rm) | ACCEPTED Cat 3: the host order of `manufacturer`. **s33:** the third line was no value on Flash's stack, we left out `_global.o`; `-v6` and `-v7` pass against Linux captures (`20a9d325c`) | s33/w1-trace-small | A complete Linux capture of v8 |
| ~~gnash `RegisterClassTest4`~~ | 0 | **PASSES s31** (`99162544a`): its golden is an exact prefix of a longer FP32 run, so it carries a `num_ticks` flash_fix | s31/w1-exec-order | none |
| ~~gnash `matrix_accuracy_test1`~~ | 0 (its `__fp9` variant stays `ruffle_matched`) | **PASSES s31** (`fe43a6f76` w1-avm2-transform): storing display transforms in 16.16 fixed point reproduces the capture exactly | s31/w1-avm2-transform | none |
| ~~avm1 `pixelDissolve`~~ | 0 | **REOPENED AND CLOSED s31** (`w3-avm2-3d-strokes`): Flash's order was recovered (a maximal-length shift register, `pixel_dissolve.h`); the row passes | RUFFLE_VS_FLASH s31 | none |
| ~~avm1 `date`~~ (PASS s32, `e25750134`) | 1 (mismatch) | ACCEPTED (4 rows): platform UB NaN/Infinity casts, extreme-date TZ offset, inconsistent UTCHours at -8.64e15, and a spec-correct NaN preference | ACCEPTED Cat 1/2/4. s26 audit | None. FP32 is untestable here (wall-clock) |
| `movieclip_hittest_shapeflag` | 1 avm1 (mismatch, **4 lines**) | Golden == FP32 LNX. Lines 171–177 (4) stay ACCEPTED Cat 8 (device-font outlines, proprietary). **Lines 71 and 296 FIXED s30** (w2-drift-smalls-land: shape layer marker + scale-aware minimum stroke width) | ACCEPTED Cat 8 | The row cannot flip while 171–177 stand (needs Flash's device-font outlines) |
| `array_sort_swf10_32bit` / `_64bit` split | 2 avm2 (`_64bit` rm) | Declined (platform): the SWFs are byte-identical, and FP32 is 64-bit | Arc §29.4. s28/w1b-rm-avm2 refutation 2 | A flash_fix that swaps the `_32bit` golden to FP32's 64-bit output. Then the measured 64-bit atom model gives +1/0 |
| `displayobjectcontainer_stopallmovieclips_nonconstructed` | 1 avm2 (rm) | NO-GO by design: the SWF crashes FP, and the golden is the pre-crash output | s28/w1b-rm-avm2 bucket S | Never replicate a crash. ACCEPTED_DIFFS.md Category 4 |
| gnash `Inheritance-v5` | 4 (rm, with `-v6`, `-v7`, `-v8`) | NO-GO: a cyclic `instanceof` hangs Flash, and the golden is truncated at the hang | s28/w1b-rm-gnash B17. ACCEPTED 1a | Never replicate a hang. **s31:** the super-depth rule landed (`12953aa24`), so the hang line is now the ONLY difference in `-v5` to `-v8`; the same ruling covers all four |
| Platform-split rows (Windows-FP32 goldens; Linux FP32 differs) | avm2 `Number/cos`, ~~`html_text_img_parsing`~~ (PASS s30: the platform line was not the blocker; the load-count rule was), `soundchannel_soundcomplete`; avm1 ~~`asnative_instrument`~~ (Linux golden, ⚖ the maintainer 2026-12-24); gnash `ASnative-v5..8`, `Math-v5..8`, `Microphone-v6..8`; shumway `loader-events`, ~~`flash_text_TextField2`~~ (PASS s32: the gap was Flash's late re-layout after `width =`, not the platform) (all rm) | NO-GO (soft). Leave the dispositions | s28/w1b-rm-avm2 bucket R. w1b-rm-gnash B16/B16b. w1b-rm-avm1-misc | A decision to target Windows FP32, or a capture showing we're wrong on Linux FP32 too. s32: `MovieClipLoader-v7/8` and `uncaught_errors_stringified` left this row (runtime gaps, fixed). `Math`, `ASnative`, `Camera`, `Microphone` and `cos` are graded against Linux FP32 since 2026-12-24 (ruling of the maintainer), and `soundchannel_soundcomplete` has its sound device: closed |
| ~~`loader-events` root `httpStatus`~~ (PASS s32, `3b6a705a8`) | shumway `as3-loader/events/loader-events` | NO-GO by ruling: Ruffle-only (Flash prints progress) | Arc §23.4 (s22) | None. The row's rm residual is the platform-soft item above |
| w1b "priced, not worked" buckets (ruffle_matched rows with Flash goldens) | ~21 avm1-misc rows + 70 gnash rows over 20 mechanisms + avm2 buckets K–Q | Priced NO-GO at the current price, with a completion mechanism named per bucket. Includes `target_paths/swf5/6` (L), the device-font metrics family (`device_font_no_ink`, `flash_text_TextField`, `edittext_device_transform_metrics`, `EmbeddedFontTest`), AVM2 frame/event lifecycle (`loader_events_2`, `avm2_loads_avm1_events`, `simplebutton_childevents_*`, `swf_9_*goto*`, `LoaderTest`), `avm1movie` (L), typed nulls (L), hand-assembled ABC (`freestanding_superclass`, `weird_superinterface_properties`), debug line info (`event_handler_exception`), the FTE line model (`textblock_*`), and gnash B7–B9, B12, B14–B15, B17–B20 **s32 correction**: gnash `TextFormat-v7/8` were filed here under device fonts by mistake. Their font is Bitstream Vera Sans, imported from `Dejagnu.swf` as `dejafont`; the goldens are the same on Linux and Windows, and both rows pass since s32 `w2-embedded-text`. `flash_text_TextField` needs only Arial's metrics: with a face of the same metrics declared for the test it passes in both modes (s32/w3-avm2-media has the face and the `test.toml`; its picture still fails). **Of these, passing by s31**: `EmbeddedFontTest`, `swf_9_*goto*`, `simplebutton_childevents_multichild`, `textblock_*`. **All the others named here pass since s32**, except `simplebutton_childevents_script_order` (own row). The gnash buckets were not re-counted one by one; the current rows are in `RUFFLE_RESULTS_GRAPHICS.md` | s28/w1b-rm-{avm1-misc,gnash,avm2}. Arc §29.4 | These are real Flash gaps, NOT won't-fix. Each bucket's "completion" cell is its reopen criterion. Cheapest named: gnash B20e `ExternalInterface-v8` (S), B8 `loadVariables` meth (S, 0 standalone flips) |
| ~~Typed nulls: `avm2/coerce_to_primitive_side_effects_with_nulls`~~ (PASS s32, `f774a5165`) | 1 (rm, 4 lines) | Priced **L**: `Avm2Value` has one null kind. A `toString` returning a null typed as an object is not a primitive (#1050), a String null is | s31/w2-avm2-core item 7 | A second null kind through every coerce, compare and slot default is funded for another reason |
| ~~`avm2/primitive_bound_methods`~~ (PASS s32, `f774a5165`) | 1 (rm, 1 line) | Priced **L**: needs Flash's string identity rules (two evaluations of `"ab" + "c"` give one bound method), not a wider cache key | s31/w2-avm2-core item 7 | A string-identity model |
| `avm2/simplebutton_childevents_script_order` | 1 (rm, one moved line) | **NO-GO**: frame 1 runs the states Down, Main, Up, Over and frame 2 Main, Up, Down, Over | s31/w2-avm2-display. s32: FP32 `--no-pin` traces of four variants (`wave-1-captures/w2-avm2-rules/script_order_*`) give a fixed order per movie that follows neither record order, character nor role | A rule that fits all four variants |
| ~~15 gnash `TextField-v6..v8` rows (with variants)~~ (PASS s32, `b91f8341e`: the six bare and `__fp13` rows; the other nine record older players) | 15 (rm, 9 to 13 lines each) | OPEN, not a NO-GO: about 6 causes, listed in `w3-local-oracles/textfield-delete/README.md`. `132f9da2a` took the `delete` and empty-`restrict` causes | s31 coordinator | Ordinary session 32 work |
| ~~Secondary `_global` stubs~~ (DONE s32, w1-global-builders and w2-global-instances) | | The second `_global` is filled by the root's own builders now | | |

### 1b. Pixel axis

| item | rows affected | verdict + reason | ruled where | reopen criterion |
|---|---|---|---|---|
| **Residual convex-side curved-stroke excess** | the 6 FP32 stroke probes (`regression/avm2_stroke_curve_scale_*`), wide AS3 curved strokes | **NO-GO, MEASURED s30** (w2-stroke-geometry-land §3). After the 0.01 px flatten our strokes sit ON the exact Minkowski offset (±0.03 px); Flash is WIDER than exact, a half-width-dependent plateau (+0.2 px at hw 2 … +1.15–1.2 px at hw ≥ 32), flat along the curve. Fixed/angle/flatness/error-subdivided quad-offset models predict 0 or a mid-curve bump, never the plateau | s30 w2-stroke-geometry-land | A Flash stroker model (e.g. a decompiled offset rule) that predicts the plateau on all 6 probes |
| ~~LOW field-local pen **y** per font kind~~ | `text/style_changes_in_html` | **CLOSED s31** (`3c688e8a5`): the switch is the SWF version. A DefineFont3 baseline rounds in local y through SWF 9 and in world y from SWF 10, for every alignment (FP32). Against its FP32 LOW capture the row went 727 to 35 px with the path rasteriser | s31/w1-lowq-pixels, w3-low-residues | none |
| Timeline twin for embedded-font glyphs and morph stepping | 12 image + 225 trace (fonts); 11 morph comparisons | **NO-GO s30**: fonts move 2 PNGs by <0.5% L1 (glyph units already ≤0.023 px); morph comparisons md5-identical at 0.2 and 0.01 tw | s30 w2b-stroke-timeline | An FP32-graded row that moves |
| ~~Flash-exact HIGH coverage AA~~ (DONE: fills and strokes s32, w4-high-raster; mask edges and glyphs s33, w1-high-masks and w1-high-text; real-time builds s33, as the browser's default "accurate") | glyph AA, `acid-text-*`, `acid-mask` | Was NO-GO (s29): that model took exact x on 4 sub-scanlines. Flash's HIGH is its LOW rasteriser on a grid 4 times finer in x **and** y, the colours of the 16 sub-pixels averaged and cut to a whole level: `graphics_draw_triangles` 0 channels off, against 19 with exact x. `hqs_*` in `render_webgpu.c`, switch `HIGH_SCAN` (`stroke_snap.h`): 1 in graded builds, 2 in browser builds since `d457425b5`, chosen by the page's switch. The cost that kept it out (300 moving shapes, 14 to 26 ms of CPU) fell to about 2 ms when the scan moved into the fragment shader (`d0c6c6be5`) | s29/w1-aa-sizing, w1-text-pixels; s31/w2-high-sample-bias, w3-high-residues; s32/w4-high-raster | None left here. Browser builds still leave out `HIGH_SCENE` and `EXACT_BLEND`: reopen with a real-GPU timing of either |
| `acid-textfield` | shumway acid (fail, tol 0) | Pixels only (the TRACE passes since s31, `98b040a6f`). NO-GO: Flash anti-aliases CSMTextSettings/FlashType text even at LOW (golden has 795 colours, ours 7) | s28/w1-acid-flash #5 | A FlashType/subpixel grid-fit text rasteriser. Unwinnable at tol 0 otherwise |
| ~~`acid-shapes`~~ | shumway acid | **PASS s30** (`a18a0e033` w2-stroke-geometry-land: AVM2 drawing-API curves flattened at 0.01 px at HIGH). The s30 pre-launch claim "needs BOTH curved-stroke geometry and the HIGH AA rule" was wrong: the t16/t32 "AA-only" excess was chord geometry | s30 | — |
| ~~GPU display-filter growth~~ (DONE s32) | display blur/glow rows | Its one visible part, the length of the kernel's tail, is fixed: `regression/avm1_display_filter_growth_edge_scale` is within 1 level of Flash | s32/w2-filters | |
| "Flash-fidelity NO-GOs of record" (PB §25, minus the s27 swaps) | AVM2 `gfx_gen_ramp` twin (moves *away* from Flash); CPU `BitmapData.draw` gradient sampler; `colorconversion/h263` (3 px; h263-rs port; a float IDCT is a CI-determinism hazard); `bitmapdata_draw` (host-dependent tol-128 hinting); ~~FlashType text rows~~ (s33: Flash keeps no distance field; alignment zones and a ramp per hint make "advanced" text nearly exact, `39b361707`, `2e1562aea`) | NO-GO: the fix would not move toward FP32, or the golden's host can't be reproduced | PB §25 (s26). PB §26 "unchanged minus swaps". PB §27 | Per row: a Flash capture or model that proves movement toward FP32. **s33 correction (w1-text-rows): device text is NOT out of reach.** Flash on Linux draws FreeType's hinted bitmaps on whole-pixel pens. With the capture's (free) fonts declared, `device-font`, `font_lookup_as3`, `flash_text_TextField`, `hardwrap`, `MaskTest-2`, `stylesheet` and `captions` match FP32 within their own limits (`device_freetype.c`, tests only). The maintainer ruled for Linux captures as goldens (`20a9d325c`) |
| `graphics_simple_shapes`, `gradientTransform` | avm2, shumway | **Live Flash targets** (resolved s29). `gradientTransform` golden swapped to FP32 (flash_fixes, s29 w2-pixel-gaps-land, WIN == LNX). Neither is a NO-GO | PB §25; s29 | — (ordinary targets) |
| `definefont4`, `blend_scroll`, `bitmapdata_opaque`, `graphics_draw_path`, `strokes/scale` | 5 (fail) | No longer NO-GO: golden-swapped to Flash in s27 (`flash_fixes`). Since s32 three pass; `strokes/scale` (2,262 channels) and `definefont4` still fail. s33: `definefont4` 15,975 to 3,474 (w1-text-rows: TLF text is drawn), then to 24 channels, 8 px (w2-definefont4: the "fi" ligature, and the CFF outlines through Flash's LOW scan). Not kerning (the movie turns it off) and not stem hints (Flash draws these outlines unhinted). Left: how Flash rounds the midpoint of one curve of the "e" at LOW; reopen with a Flash LOW capture of more DefineFont4 glyphs | PB §26 (s27 swaps) | Ordinary Flash targets now. Price against FP32 |
| `sprite_with_frames` | avm2 (fail, 4944) | NO-GO until both the text AA and the LOW stroke rule land (the floor is two "Frame 1" labels) | s28/w1-avm2-vector-flash | s29: the "LOW stroke y rule" was refuted (w1-lowq-next) and the LOW stroke raster landed (`6a27fc2e0`); re-grade it vs an FP32 LOW capture. Text AA at LOW stays the floor |
| ~~`BeginBitmapFill`~~ | 0 | **PASSES s31** (`19bf231ed`): the floor was not the device-font label but the slanted edge of a bitmap fill, which now follows the solid-fill edge rule at LOW (336 to 45, budget 100) | s31/w3-bitmap-objects | none |
| 101 priced Flash-over-Ruffle pixel losses (s28) and `acid-color-0` (IJG JPEG, s27) | 101 comparisons (stroke snap 51, LOW model 54, drawing-API snap 3, filter residuals 2, minus recoveries); `acid-color-0` 18838 | DECLINED to recover. Each loss is against a Ruffle-made or exporter golden and was priced by name before landing. Never trade a Flash-correct model for a Ruffle golden | The maintainer's ruling 2026-11-24. Arc §29. PB §27. snap-pixel-audit. lowq-corner-rule §6 | Only an FP32 capture showing the landed model is wrong for that row. Otherwise the remedy is a golden swap through `flash_fixes` (needs FP32 proof; Windows check first for `invalidClipDepth`, `from_shumway/gradient`, `acid-gradient(-0)`, `acid-filter`) |
| Zero-headroom rows (s24) | `bevel_*`, `glow_with_alpha_strength`, `fills_and_lines`, `fallback_preferences` | **Obsolete** (resolved s29, w1-pixel-flash-gaps): the s28 Flash models moved every row, so "zero headroom vs Ruffle goldens" no longer applies. `fills_and_lines`: FP32 WIN ≠ LNX, golden kept (host-dependent, RvF) | PB §23; s29/w1-pixel-flash-gaps | Grade each against FP32, not its Ruffle golden |
| gnash `shape_test` open-fill parity | gnash misc-ming (fail) | **NO-GO (L)**: 89% of the residual is open-path fill parity across objects (Flash closes/fills per object differently); place_object_test's LOW glyph part DID land | s29/w1-pixel-flash-gaps | A Flash fill-rule model for unclosed paths across shape records, fitted to FP32 |
| LOW translation snap in WORLD space | LOW rows | **Measured negative** (keep): a world-translation snap fails the Flash LOW gate (row 3 nesting 234 px); Flash snaps PER display-list level (TSNAP, landed `1fcf2b1c1`) | s29/w1-lowq-next, w2-lowq-tsnap | None |
| `bitmapdata-clone` | shumway avm2 (pass) | Nothing to do: bit-exact vs Flash, 0 headroom vs its Ruffle golden. An RvF candidate if it ever flips | PB §26/§27 | It flips to fail. Then write the RvF, don't "fix" it |
| `avm1_edittext_rotated_glyphs` (vs Flash) | regression fixture (passes its own golden) | HOLD: 70% of the 1111 px are box borders (Flash's rotated hairline is 25–32% heavier) | s28/w1-text-glyph-aa #3. PB §27 | A rotated/sheared border model fitted to FP32 |
| LOW curves flattened at 10 twips | 40 LOW rows | **NO-GO, MEASURED s31**: 19 of 40 rows get worse. Superseded anyway: LOW shapes are now rasterised from their paths, and Flash steps a curve down the rows instead of flattening it | s31/w2-high-sample-bias, w3-low-residues | none |
| ~~`visual/cache_as_bitmap/avm1_color`~~ (DONE s32) | 1 | Was NO-GO on cost: Flash stores floor(coverage x colour) in the cached surface. The HIGH scan can cut the alpha of such a draw the same way without a surface (`hqs_cached` in `render_webgpu.c`, `m[11]` in `tag.c`): 230 channels -> 0 | s31/w3-high-residues item 4; s32 | |
| ~~`bitmapbuttons`~~ (DONE s33, `fb8712707`: bitmaps stay premultiplied) | shumway (14 px) | Was NO-GO: translucent drop shadow of a 1:1 JPEG3 bitmap | s31/w3-high-residues item 5 | A JPEG-alpha model that moves it |
| AVM1 fields without "use outlines" while `embedFonts` is false | 16 `avm1` rows, no picture among them | NO-GO, priced: Flash draws them with the machine's font. No row can be gained and 15 can be lost, because our embedded glyphs give the widths the traces expect | s33/w7-field-variables | A graded picture has such a field, or a game shows letters missing that an embedded subset lacks |
| ~~Curve steps of circles at HIGH, roots up to version 12~~ (DONE s34, w1-curve-steps) | `avm1_mask_edges_high`: 120 px, now 0 | Was NO-GO for another rounding (768 tried). The form was right and the precision wrong: points in 16.16, steps in 8.24, each cut down | s33/w7-scan-memory, s34/w1-curve-steps | closed |
| `HIGH_SCENE` and `EXACT_BLEND` as the browser's default | no graded row | NO-GO for now, timed: N 93 to 63 frames a second, 300 translucent shapes 82 to 15 (before the scene merge). Built in, off, `?scene=1&blend=1` | s34 `gpu-timing-2026-12-25/` | A scene in which most things move costs less than half of what it does |

### 1c. Infrastructure / perf

| item | rows affected | verdict + reason | ruled where | reopen criterion |
|---|---|---|---|---|
| AVM2 nursery/bump allocator + generational GC arc | AVM2 perf (RWK, Seedling) | RULED OUT: birth/death is ~6% at HEAD (tier-2 GC and lever 6 harvested it). The free-allocation ceiling is <1.10x. It would also fight the conservative ext scan and arena bitmap | memory `avm2-alloc-arc-ruled-out` (2026-07-20) | A fresh CDP profile of *current* HEAD (none exists on disk) shows the alloc cluster well above 6%. The biggest lever is property GET at 28.4% |
| Inline slots (object + slots in one o1heap block) | AVM2 heap | RULED OUT and reverted: o1heap bins to pow2(size+32), and `sizeof(Avm2Object)` = 208, so a slot tail crosses a bin. Live heap +22% for 1.2% Ir | memory `avm2-inline-slots-ruled-out-o1heap-binning` (2026-07-19). Comment on `avm2_object_alloc` | First shrink `Avm2Object` below the bin boundary, or give o1heap non-pow2 size classes. A bin-gated variant was also rejected |
| Pooled FlxQuadTree / FlxList | RWK quadtree (70.84% of frame) | DEAD: only 9.21% of the region is allocation. The native intrinsic is the lever | memory `avm2-quadtree-is-71pct-pooling-dead` | None. Use the native intrinsic |
| GC on `heap_alloc` failure / within-tick emergency collection | AVM2 runtime | NEVER: method locals and stacks are C locals invisible to the marker, so collection would cause a use-after-free that can look like a pass | memory `avm2-gc-cannot-run-mid-method`, `avm2-browser-footprint-truth` | Precise stack maps or a shadow stack for generated code (its own arc) |
| ABC_OPT -O2/-O3 | AVM2 perf | Ruled out: noise-identical | memory `avm2-findprop-scope-hit-ic` | A new optimizer pass with a measurable Ir win |
| Linking Ruffle's render crates into the runtime | renderer | RULED OUT (user decision 2026-07-29): wgpu-on-Emscripten is WebGL2 not WebGPU, there is no C ABI, the retained/immediate boundary doesn't match, and it is perf-neutral | memory `ruffle-code-reuse-ruled-out` | Only a new user decision. The two viable variants if revisited: lyon tessellator as a Rust staticlib in the *recompiler*, or porting Ruffle's MIT WGSL shaders (missing filters + 9 blend modes) |
| Perf numbers from WSL/WSLg Chrome | all browser perf | NEVER: it is SwiftShader. Use Windows Chrome via WSL interop | CLAUDE.md. `tools/divergence/perf/WINDOWS_PLAYWRIGHT_FROM_WSL.md` | None |
| Frame-rate A/Bs for sub-ms effects | browser perf | Not valid: noise at this size. Use an in-wasm timer (the drawing-API snap measured +0.11 ms, not ~0.7) | Arc §29.2 | None |
| Raising the fixed caps that are NO-GO | `MAX_PENDING_DIALOGS` 16 / `MAX_FILEREF_OPS` 8, `SWF_LOG_FETCH_MAX_QUEUED` 64, `MAX_LEVEL_ADVANCE` 128 / `MAX_DEFERRED_SHELL_CLEARS` 64, `WORKER_PENDING_MAX`, `MAX_WATCH_FIRING`, `MAX_SOUND_CHANNELS` 32 (= Flash's own), `MAX_PLAYING_SOUNDS`, `MAX_ACTIVE_NETSTREAMS` | NO-GO: unreachable in practice, harness-log-only, non-silent, or deliberate resource caps | s28/w1-leads (robustness table) | A row or game hits the cap. Other caps (`MAX_SCROLL_CROPS`, `TIMERS`, …) are still *open* robustness items, not NO-GO |
| ~~FileReference `download()` / `postData`~~ | 0 | **REOPENED AND CLOSED s31** (`7c112fedd` w1-net-fileref): AVM1 downloads fetch, and the three upstream rows `file_reference_{download_request,download_cancel_request,post_data}` pass. AVM2 `upload()` stays a stub, as in Ruffle | s31/w1-net-fileref | A graded row or a game that needs AVM2 `upload()` |
| Harness `G-d` tick emulation (`num_ticks` when runtime `stage.frameRate` ≠ header) | harness | HOLD until a row proves a gain | Arc §24.4 | A failing row whose diff is that tick mismatch |
| Rename `master` → `main` (repo cleanup D7) | every workflow and script that names the branch | DECLINED (the maintainer, 2026-11-28): Ruffle itself uses `master` (`ruffle-rs/ruffle`, checked 2026-11-28), so the audience gains nothing. A rename touches 43 workflows and scripts, `CLAUDE.md`, `.claude/pipeline-handoff.md`, memories, every worktree and cloud env, and the Pages config | `repo-cleanup-plan.md` §2 D7 | Ruffle renames its default branch, or a host/tool the project depends on requires `main` |
| Runtime player-version knob (variant grading step 2) | 49 lower-version `<test>__<variant>` rows (from_gnash) that fail only by a version-gated golden delta | DEFERRED, not a priority (the maintainer, 2026-11-28; it may still be added): no known need. Ruffle's `player_version` gates only 5 behaviours (Capabilities strings, language code <7, AVM1 local registers not falling back to globals <=10, Array `constructor` <=17, AVM2 `Error` stack traces >=18) and covers about 7 of the 49 rows. The rest would rest on lower-version goldens that the FP32 oracle cannot check, and the target is Flash Player 32 | `variant-grading.md` §"Failing lower-version variants, by cause" | A real game or a graded FP32 row needs an older player version. The cheapest partial step is porting Ruffle's two gates (registers, Array constructor) |

### 1d. Cancelled by user decision

| item | scope | decision | ruled where | reopen criterion |
|---|---|---|---|---|
| **N procgen substrate arc** | level load/detect substrate, level generator (`SWFRecomp-CC-history:SWFRecompDocs/plans/n-level-generator-plan.md`, P0–P2 done), portals (`SWFRecomp-CC-history:SWFRecompDocs/plans/n-portals-plan.md`), JS physics (`SWFRecomp-CC-history:SWFRecompDocs/plans/n-physics-js-reimplementation-plan.md`) | CANCELLED: the whole arc. Existing code stays in place; the docs moved to the history repo (`SWFRecomp-CC-history:SWFRecompDocs/plans/n-*`, repo-cleanup S2b, 2026-11-28). The N pixel-parity ladder is unaffected (parked) | The maintainer, 2026-11-26 | A new decision from the maintainer only |

---

## 2. Recently overturned in s26–s29 (do NOT cite these as NO-GO)

Session 26 = Arc §27.2. Session 27 = Arc §28.2. Session 28 = Arc §29.2, plus the s28 wave-2/3 reports.

- "Per-movie DL phase 3 is NO-GO (−2 on `cross_call`)": found GO and landed as w2-loaded-shell-land (s28 w1).
- "Per-movie display lists = L": phase 1 was M and gave +1 (s26).
- "A bare goto in a loaded movie routes to ROOT": it was silently dropped. Fixed `9fa68316e` (s26).
- "`acid-color-0` step 3 NO-GO, floor ~110": it flipped. It is now a priced Flash-over-Ruffle loss (s27).
- "`acid-shapes` 88 = translucent self-intersecting fills" (HOLD): refuted, 0 interior mismatches (s28).
- "`bitmapbuttons` NO-GO feature slice": 618042 → 52 (s26).
- "`pixelbender_dithering` needs a re-sync / only the CPU bitmap-fill arm": it passes against its Flash golden (s26/s27).
- gnash `sound` "no audio simulation" (ACCEPTED): it was SWF6 case-insensitive nav. It passes (s26).
- `pixelDissolve` ACCEPTED mechanism and `matrix_accuracy_test1` oracle: both were wrong (Flash 10 oracle). Docs were corrected (s26).
- "Native attached-clip button dispatch is CI-visible": it is not (0 rows) (s26).
- "AVM1 off-diagonal ColorMatrix needs the GPU pass": false for RGB (s26).
- "acid-clip fill-region order, priced ≤50%": it was cross-layer stroke-over-fill order, and it flipped (s26).
- "Land `glow_kernels` with Ruffle's trace": retired (s26). Then "glow_kernels / draw_filtered held for a Flash capture": captured, landed green (s27).
- "stage3d fractal/raytrace: a failing Context3D call": it was the CPU shading-budget latch (s26). Graphics builds shade on the GPU since s33 (`62c45e3ef`): raytrace passes; what fractal still misses is its text overlay, drawn in Flash's own font.
- "`action.c:10605` is a live miscompile": it was latent UB, fixed as prevention (s26).
- "The native soft-wrap gap may be a large family": 0 corpus rows. The s26 wordwrap fixture was Flash-invalid (s27).
- "Flash 32 decodes JPEG flat like stb": that was `draw()` mipmapping. The IJG model stands (s27).
- "N3 layer-group alpha: Ruffle is per-child like us": Flash groups for filters/blends/alpha (s27).
- "Both hitTest RvF candidates": they were the unpinned show-all scale race (s27).
- "Browser gaps are action.c arms": several lived in `tag.c`/`swf.c` (s27).
- "`ruffle_matched` ≈ pass": 212/259 have FLASH goldens. They are real gaps, and 73 are closed (s28).
- "gnash `place_object_test` / `shape_test` goldens are not Flash; deferred swap": VOID. The old PinStub never applied LOW. They ARE Flash goldens, so our miss is a real gap (s28).
- "The LOW corner paint rule is wrong": the corner rule is right. The defect was reflect/repeat spread (s28).
- "A closed stroke seam is a join": Flash CAPS it (s28).
- "test12 needs an SWF ≤ 7 gate": the rule is FP10's queued enterFrame on a removed clip. Landed (s28).
- "shapeflag hitTest needs a shape-flag fix": the rule is stale last-render bounds (s28).
- "Date TZ rows are gaps": they are harness timezone. "`toString_valueOf-v5` is a regression": refuted (s28).
- "The occupied-depth warning is a Ruffle artifact": Flash prints it under ErrorReporting (s28).
- "Our 4 own stroke fixtures have Flash goldens": none did (s28).
- "The Tetris wasm break is attached-goto code": it was stale RecompiledScripts (s28).
- **`avm2/number_tostring` ACCEPTED Cat 14 / "D2A port: 0 flips even if ported"**: the "corrupt digits" ARE Flash's printer. The avmplus D2A port passes it, and w1b bucket J gave +9 (s28 w2b-avm2-d2a).
- **gnash B10 `Selection.setSelection` HOLD** ("breaks `avm1/selection`"): the break was focus state. `Selection-v6..8` pass (s28 w2b-gnash-holds).
- **gnash B11 "Flash compares NaN by bit pattern"**: the rule is atom identity. `ops-v5..8` pass (s28).
- **gnash B6/B19** (Object-v5, Number-v5, Global-v6) were priced NO-GO in w1b and now pass (s28 w2b-gnash-holds).
- **`load_cancel_via_unloadmovie` HOLD**: it passes ("unloadMovie cancels a load"). `_unloadclip` is still rm (s28).
- **"Thin-stroke tie rule: the global prototype is NO-GO"** (w1-render-flash-headroom #4): superseded by the n-stroke-snap Flash model, which landed (s28).
- **"The harness should render at the golden's quality (HIGH)"**: refuted. `gradientTransform` got worse (s28 w1-render-flash-headroom #1). This is a measured negative; keep it.

**Session 29** (Arc §30.2):
- "`native_objects_swf6` ACCEPTED: we match Flash" / UNSURE: it was a 1-line gap, now pass (s29 w2-disposition-land `883d02f35`).
- "`avm2/bom` is a real Flash gap (TP)": FP32 AVM2 for-in order is hash-scattered AND differs between runs, so a single FP32 golden cannot be matched (s29 coordinator captures). Re-filed in §1a as Flash-nondeterministic.
- "`dependent_strings` is RvF / Ruffle-internal": FP32's empty lines are now the golden (flash_fix) and it passes (s29).
- "`globals_swf5` costs 3 gnash `-v5` passes": the trade was void; those gnash goldens are Flash too. It passes (s29 `883d02f35`).
- "`swz` / `loader_applicationDomain` = AOT ceiling (Cat 13)": FP32 refuses the unsigned SWZ with #2044/#2046. Both now print the Flash path (`loader_applicationDomain` pass s29 interim #3; `swz` pass at s29 FINAL via the URLLoader-ctor stack, w3). **Superseded 2026-11-29:** the #2046 was the `.swz`'s expired Adobe certificate, and Ruffle's goldens are FP32 inside its validity ([`2026-11-swz-signature.md`](../upstream-comparison/2026-11-swz-signature.md)). The swaps and the runtime #2046 path are retired. Both rows fail again on a missing feature (signed-SWZ `loadBytes`; ACCEPTED_DIFFS Cat 13) and are suite-ignored.
- "from_avmplus Date TZ rows are harness-only NO-GO": `mock_timezone` + per-timestamp DST landed; all 15 avmplus Date rows pass (s29 w2-rm-avm2-land `73d80aea1`).
- The s28 "Open HOLDs" `attach_movie_export_not_yet_run`, `tab_ordering_properties_tab_index_edge_case`, `load_cancel_via_unloadclip`: all three pass (s29 w2-rm-avm1-gnash-land / w2b-tabindex, FP32 fixtures). LocalConnection queue growth, gnash `Function-v5` and the B2' rule stay held (§1a "w1b priced" row).
- "`avm1_color` no-snap rule NO-GO": FP32 shows cacheAsBitmap snaps at LOW only; 1200 → 230 (s29 w2-pixel-gaps-land).
- "Flash HIGH = 4×4 SSAA": it is 4 sub-scanlines × exact x coverage, 1/16-quantised (s29 w1-text-pixels).
- "The LOW stroke y rule" (s28 board): masks are filled curves at fractional placement; the rule is TSNAP + the LOW stroke raster (s29).
- "goto(current frame) re-runs the frame (CI)": Flash is stop/play only, = Ruffle `no_op_goto` (s29 browser-gotoandstop-current).
- "gotoFrameFromInterval needs an after-enterFrame timer check": refuted by FP32; the rule is target children's frame-1 scripts in TAG order (s29 w1-timers-goto).
- "The s26 wordwrap golden is not Flash": it already is FP32 (s29 w1-text-pixels).
- "gnash `ExternalInterface-v8` B20e is S": half refuted; the rest is native enumeration (s29 w1-rm-avm1-gnash).

Older items that also fell (pre-s26; listed so they aren't re-cited):
- the `MovieClip-v8` NO-GO (s24 → rm);
- `swf13` (now pass);
- the `bug_483783`, `pcre_find_fixedlength`, `external_interface`, `embed_name_lookup` and audio-trio NO-GOs (all pass);
- `video_prototype_lazy_swf6_child` (pass);
- `mouse_pick_avm1_root` (pass);
- `blend_shader_luma_lighten` (image passes);
- `static_text_offstage`, `text-bind`, `shader_as_mask` (pass).

### Overturned in s30 (2026-11-27)

- "The layer_group LOW gap is ~80 k channels of compositing": draw() captures invalid for ALPHA/ERASE; vs FP32 `--screen` ours is 4 268 / 2 143.
- "`acid-shapes` needs geometry AND the HIGH AA rule": passes on geometry alone (0.01 px flatten).
- "action_order family: do not re-fund" (s17): the enterFrame half flipped `_test11` and `_test4`.
- "B20b setProperty in tellTarget (M)": `ASnative(901,0)` made no clip (S); setProperty-v5..v8 pass.
- "EmbeddedFontTest = DefineFont3 advance scale": DefineFont2 SmallText per-glyph ceil (+ whole-twip `_x`); passes.
- "Sound-v5 needs Ruffle's flag semantics": FP32 SetMember clears the native hide flag; passes.
- "`html_text_img_parsing` is a Windows-platform row": the load-count rule; passes.
- "Hide `__proto__` on every instance", "filter defaults are wrong": native-backed only; aliased ctors skipped initialisers.
- "`global_instance_decls` nondeterminism = uninitialised read": string pointer read as a float.
- "The DF2 advance ceil is an EditText-flag switch": it is the SWF version (≥ 7).
- "`manufacturer` position is run-to-run": host-dependent (ACCEPTED Category 15).
- "Unlisted native members enumerate last": FP32 lists them first (ButtonEventsTest).

### Overturned in s31 (2026-12-23 to 24)

- "action_order family: do not re-fund" and "RegisterClassTest4 ACCEPTED": the whole family passes. The goldens were exact prefixes of longer FP32 runs.
- "`matrix_accuracy_test1`: the remaining lines are NO-GO": 16.16 transforms reproduce them.
- "`swz` / `loader_applicationDomain` = AOT ceiling": both pass (`da5017eeb` handles the signed `.swz`).
- "`sandbox_type_remote` needs a remote origin", "`verify_method_info_duplicate` would demote `_oob`", "FileReference download and postData: nothing to do": all pass.
- "`acid-textfield` is a trace NO-GO": the trace passes. The pixel verdict stands.
- "The LOW pen y switch is not the font kind, HTML or zones" (open question since s30): it is the SWF version (10).
- "Pen coordinates do not round" (an s31 slot's own claim): they round to the nearest twip (FP32).
- "HIGH needs a 1/16 px sample bias" (an s31 slot's own claim): an average of three effects. The rule is vertices on the quarter-pixel grid.
- "The minified sampler of `acid-bitmap-fill` is Flash's HIGH sampler" (an s31 slot's own claim): that golden is a LOW recording graded at HIGH. LOW reads the nearest texel of a mip level; HIGH smoothed is bilinear inside the level.
- "`BeginBitmapFill`: the floor is the device-font label": it passes.
- "An empty `restrict` reads back null" (matched to one Ruffle row): from SWF 9 Flash always keeps the empty string; through SWF 8 only on a field that already had a restriction (`132f9da2a`).

### Overturned in s34 (2026-12-25 to 26)

- "Curve steps of circles: no other rounding will do" (s33): see §1b.
- "A movie of version 12 or less has its text half a pixel off" (s33): version 8 has; 8 and 9 round a half to the even pixel; from 10 on all are alike.
- "A text field cuts its letters at its box" (ours since the start): only in four cases.
- "Blur alone starts a new sum" (s33's board): every filter does.
- "In a browser build every translucent object copies the target" (s34's brief): that code needs one sample, and browser builds draw with four.

### Overturned in s33 (2026-12-24 to 26)

- "Real-time builds cannot afford Flash's HIGH edges" (s32): N, Snake and Doodle Jump lose no frames with them on a real GPU.
- "FlashType rows need Flash's exact distance field": there is none. See §1b.
- "Device text is out of reach": Flash on Linux draws FreeType's hinted bitmaps on whole-pixel pens.
- gnash "`KeyEventOrder` and `DefineTextTest` need runtime work": their `input.json` was wrong; both pass.
- gnash "`argstest`: one line is a value left on Flash's stack": it was `_global.o`, which we left out.
- "The edge rule at HIGH and LOW is one rule": it depends on the SWF version of the root movie, with the change at 13.

### Overturned in s32 (2026-12-24)

- "Flash-exact HIGH AA: 0 flips, -11 passes" (s29): that model kept exact crossings in x. On a 4 x 4 grid, cut to a whole level, `graphics_draw_triangles`, `acid-scale` and `lines_in_open_fill` are exact.
- "`avm1_color` needs a surface per cached clip" (s31): cutting the alpha at the draw is enough; exact.
- "`GradientFillTest`: exact gradient readback is L+": the ramp, the corner sample and the tie rule; passes.
- "GPU display-filter growth": only the length of the kernel's tail showed; fixed.
- "Typed nulls (L)", "`primitive_bound_methods` needs a string-identity model (L)", "`external_interface_monkeypatch` (L)", "`set_property_values/swf4` (L)", "`avm1movie` (L)": all pass.
- "avm1 `date`: platform casts, FP32 untestable": passes after the Date casts were captured.
- "`loader-events`: Ruffle-only `httpStatus`, no reopen criterion": passes on Flash's loader schedule.
- "gnash `TextFormat-v7/8` are device-font rows": their font is imported from a SWF; both pass.

---

## 3. ACCEPTED_DIFFS categories (`ruffle-tests/policy/ACCEPTED_DIFFS.md`)

The doc defines **14 categories**:
1. platform/UB-dependent expected output;
2. internally inconsistent expected output;
3. Flash quirks we don't replicate;
4. Flash UB we intentionally don't replicate;
5. test-harness limitations;
6. missing feature (image loading);
7. Ruffle known failures;
8. shape hit-test accuracy limits;
9. video decoder implementation differences;
10. watch-handler deep re-entrancy, **RESOLVED 2026-08-12**;
11. graphics MSAA-vs-Flash rasteriser differences;
12. implementation-defined `for…in` order;
13. AOT ceiling: runtime-loaded `.swz` ABC;
14. corrupt upstream oracle, **RESOLVED s28** (`number_tostring`).

The summary table has **35 rows**, of which 11 are marked RESOLVED/REMOVED/STALE. That leaves about **24 active rows across ~15 tests**. Most are trace-line residuals of a few lines each: `date` ×4, `array_sort` ×2, `movieclip_getbounds`, `movieclip_library_state_values` ×2, `native_objects_swf6`, `native_subclasses`, `tab_ordering_..._edge_case`, `movieclip_hittest_shapeflag` ×3, `verify_method_info_duplicate`, `eforin_001/002`, `swz`, `loader_applicationDomain`. The rest are the three Spark/H.263 video image rows.

**Staleness flags** (from today's final results):
- `avm1/netstream_play_flv` and `visual/video/deblocking` now **pass** their image comparisons, although the table still lists 44 and 104 outliers.
- `colorconversion/h263` is at 3 outliers, not 10 808.
- **s31:** `verify_method_info_duplicate`, `swz` and `loader_applicationDomain` now pass.
- `native_objects_swf6`, `tab_ordering_..._edge_case` and `swz`/`loader_applicationDomain` have premises that s28 trace-provenance contradicts (see the UNSURE rows above).

Prune or re-word these before anyone cites the table.

---

## 4. UNSURE items, collected

All 12 s28 UNSURE items were worked or re-graded in s29. Resolutions (detail in §1 rows and §2):

1. `global_proto_decls*` / `global_instance_decls`: **resolved**. The golden IS Flash; real gap, priced L (§1a, native-object table from the FP32 golden).
2. `native_objects_swf6`: **resolved, passes** (§2).
3. `avm2/bom`: **resolved, NO-GO**. FP32 for-in order is nondeterministic between runs (§1a).
4. `avm2/dependent_strings`: **resolved, passes** with the FP32 golden (§2).
5. `globals_swf5`: **resolved, passes**. The gnash `-v5` trade was void (§2).
6. `swz` / `loader_applicationDomain`: **resolved**. Both print the FP32 securityError path (§2; `swz` graded at s29 FINAL). **Superseded 2026-11-29:** the FP32 capture was an expired certificate; both rows are graded against Ruffle's (Flash) goldens again. **Both pass since s31** (`da5017eeb`).
7. `tab_ordering_properties_tab_index_edge_case`: **resolved, passes** (root accessor materialises on the first root lookup miss; §2).
8. `movieclip_hittest_shapeflag`: **resolved pre-s30** (FP32 run 2026-11-27): golden = Flash; 4 lines device-font ACCEPTED, lines 71/296 real gaps (§1a).
9. `acid-shapes`: **resolved, live target** (243 → 88 in s29, structural residue; §1b).
10. `cache_as_bitmap/avm1_color`: **resolved**. cacheAsBitmap snaps at LOW only; 1200 → 230 (§2).
11. `graphics_simple_shapes` / `gradientTransform`: **resolved, live targets**; `gradientTransform` golden is FP32 now (§1b).
12. s24 zero-headroom rows: **resolved, obsolete** (§1b).

New UNSURE items from s29:
- TextField `tabIndex = null`: we still coerce to 0; clips/buttons unset (FP32). Needs an FP32 text-field capture (s29 w3 lead).
- ~~`avm2/avm2_layer_group_alpha` / `_erase`~~: **resolved s30**: the s29 draw() captures were invalid for ALPHA/ERASE blends; FP32 `--screen` LOW (LNX ×2 deterministic) gives golden 13 763 / 11 979 vs ours 4 268 / 2 143; both re-goldened to the screen captures (no ~80 k gap). w2-lowq-land then took them to 3 731 / 1 509.
