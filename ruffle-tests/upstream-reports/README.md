# Upstream reports: Ruffle goldens checked against Flash Player 32

One report per Ruffle test whose expected output a real Flash Player 32 capture disproves, or (two rows) shows to be not reproducible in Flash. Each report names the upstream test in `ruffle-rs/ruffle`, links Ruffle's golden and the FP32 capture, shows the diff, and says how the capture was made, so it can be filed as-is. **Nothing has been filed upstream yet.** The reports are ready to file; they are held for the maintainer to file in person, rather than having an automated session open issues on `ruffle-rs/ruffle`. Most are not worth filing: the triage under "Strength" says which are.

**110 reports:**
- 89 tests with a `flash_fixes` correction (100 `fixes.json` entries; a test with several corrected files has one report), see [`../flash_fixes/README.md`](../flash_fixes/README.md);
- 19 image rows whose golden FP32 disproves but which have no swap (our output is not FP32 either);
- 2 rows reported as not reproducible (FP32 for-in order is nondeterministic).

By kind: config 20, image 70, nondeterministic 2, trace 18. `config` means the correction is to `test.toml` (time zone, capture instant, or warnings), not to the golden.

Excluded: entries that the Flash Player 32 audit of the policy docs found Ruffle's golden to be right about ([`../policy/B1_RVF_AUDIT.md`](../policy/B1_RVF_AUDIT.md)).

**Regenerate:** `python3 scripts/generate_upstream_reports.py` (needs the upstream mirrors downloaded, which also applies the fixes). Image metrics use Ruffle's metric: outliers counted per RGBA channel above the test's tolerance. **Re-run it after every `fixes.json` edit:** `python3 ruffle-tests/apply_flash_fixes.py --check` fails while a `fixes.json` test has no report, a report outlives its entry, or this index disagrees with the report files (it reads `manifest.json`, so it needs no download); the weekly full CI run diffs a fresh generation against this tree in its job summary.

## Strength

Each report is triaged so the strongest can be filed first, and the rest are not sent as a batch:
- **strong** (1): a clear FP32 disproof of a deterministic golden, with nothing found upstream;
- **known upstream** (1): a clear FP32 disproof that Ruffle already has, in an open issue or PR with the same finding; don't file;
- **Ruffle design choice** (2): a clear FP32 disproof of behaviour Ruffle keeps on purpose; held, and not filed as a bug;
- **host-dependent or trivial** (36): the difference comes from the capture host (time zone, file I/O, the debug player), a test-harness convention, or is one character;
- **image** (70): pixel goldens, judged separately.

Upstream status comes from a keyword search of Ruffle's issues and PRs and a scan of its open PRs on 2026-11-29 (Ruffle `ebaaae867`; [`SWFRecompDocs/upstream-comparison/2026-11-ruffle-issue-search.md`](../../SWFRecompDocs/upstream-comparison/2026-11-ruffle-issue-search.md)). "None found" means none of the searched phrasings hit, not that no discussion exists.

**File these first** (trace, strong):
- [`avm1/movieclip_hittest_shapeflag`](avm1/movieclip_hittest_shapeflag.md): three `hitTest(x, y, true)` calls are false in FP32 and true in the golden; Linux (pinned twice, unpinned) and Windows agree. Upstream: none found; possibly related ([#3244](https://github.com/ruffle-rs/ruffle/issues/3244)): nothing upstream names this test. #3244 (open) says FP32's `shapeFlag` hitTest needs a hit in both the current and the previous frame, which could explain the three false results; unverified.

**Known upstream** (don't file):
- [`avm1/goto_rewind_movieclip_replace`](avm1/goto_rewind_movieclip_replace.md): FP32 does not re-run `Child A frame 1` after the frame-3 `gotoAndStop(1)` rewind; Linux and Windows agree, and FP32 equals Ruffle's own output. Upstream: known upstream ([PR #25344](https://github.com/ruffle-rs/ruffle/pull/25344)): PR #25344 (open) swaps in a Flash-recorded golden with the same finding, tried in 12 Flash versions. Don't file; our `flash_fixes` entry becomes redundant when it merges.

**Ruffle design choice** (held):
- [`avm2/loader_applicationDomain`](avm2/loader_applicationDomain.md): FP32 refuses a `URLRequest.digest` (signed `.swz`) load with Error #2046; Ruffle loads it (Linux == Windows).
- [`avm2/swz`](avm2/swz.md): the same #2046 refusal as `loader_applicationDomain`.
- Upstream: Ruffle stubs `URLRequest.digest` on purpose (it is "just for caching purposes", #8069 review thread) and serves SWZs to real Flex content (#22168), so "Ruffle should refuse" is unlikely to be accepted. Held: if filed at all, as a golden-provenance note (these goldens are not FP32 output), not a behaviour request. Why FP32 rejects the signature (an aged-out Adobe certificate, the digest value, or local-file mode) is not yet explained; a separate session is testing that.

## All reports

| test | kind | strength | source | finding (golden vs FP32) | upstream | report |
|---|---|---|---|---|---|---|
| `avm1/global_instance_decls` | config | host-dependent or trivial (capture-host time zone in one `Date` line) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](avm1/global_instance_decls.md) |
| `avm1/goto_rewind_movieclip_replace` | trace | known upstream | flash_fixes ×1 | +0 / −1 lines | known upstream: [PR #25344](https://github.com/ruffle-rs/ruffle/pull/25344) | [report](avm1/goto_rewind_movieclip_replace.md) |
| `avm1/mcl_loadclip` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +40 / −1 lines |  | [report](avm1/mcl_loadclip.md) |
| `avm1/mcl_mislabeled_target` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_mislabeled_target.md) |
| `avm1/mcl_target_gif87a` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_target_gif87a.md) |
| `avm1/mcl_target_gif89a` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_target_gif89a.md) |
| `avm1/mcl_target_jpg` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_target_jpg.md) |
| `avm1/mcl_target_png` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_target_png.md) |
| `avm1/mcl_unloadclip` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_unloadclip.md) |
| `avm1/movieclip_hittest_shapeflag` | trace | strong | flash_fixes ×1 | +3 / −3 lines | none found; possibly related: [#3244](https://github.com/ruffle-rs/ruffle/issues/3244) | [report](avm1/movieclip_hittest_shapeflag.md) |
| `avm1/watch_recursion_double_swf6` | trace | host-dependent or trivial (trailing spaces on four lines) | flash_fixes ×1 | +4 / −4 lines |  | [report](avm1/watch_recursion_double_swf6.md) |
| `avm1/watch_recursion_swf6` | trace | host-dependent or trivial (one trailing space) | flash_fixes ×1 | +1 / −1 lines |  | [report](avm1/watch_recursion_swf6.md) |
| `avm2/bitmapdata_opaque` | image | image | flash_fixes ×1 | 2 ch over tol 0 (max Δ 255) |  | [report](avm2/bitmapdata_opaque.md) |
| `avm2/blend_scroll` | image | image | flash_fixes ×1 | 174 ch over tol 0 (max Δ 255) |  | [report](avm2/blend_scroll.md) |
| `avm2/dependent_strings` | trace | host-dependent or trivial (the golden prints a Ruffle-only debug hook (`isDependent`), not a Flash API) | flash_fixes ×1 | +38 / −38 lines |  | [report](avm2/dependent_strings.md) |
| `avm2/displayobject_mask` | image | image | flash_fixes ×1 | 56 ch over tol 0 (max Δ 255) |  | [report](avm2/displayobject_mask.md) |
| `avm2/displayobject_scrollrect` | image | image | flash_fixes ×1 | 428 ch over tol 0 (max Δ 255) |  | [report](avm2/displayobject_scrollrect.md) |
| `avm2/graphics_bad_direct_commands` | image | image | flash_fixes ×1 | 588 ch over tol 1 (max Δ 255) |  | [report](avm2/graphics_bad_direct_commands.md) |
| `avm2/graphics_draw_path` | image | image | flash_fixes ×1 | 56 ch over tol 0 (max Δ 255) |  | [report](avm2/graphics_draw_path.md) |
| `avm2/loader_applicationDomain` | trace | Ruffle design choice | flash_fixes ×1 | +3 / −4 lines | Ruffle design choice: [PR #8069](https://github.com/ruffle-rs/ruffle/pull/8069), [PR #22168](https://github.com/ruffle-rs/ruffle/pull/22168) | [report](avm2/loader_applicationDomain.md) |
| `avm2/loader_loadbytes_events` | image | image | flash_fixes ×1 | 188 ch over tol 0 (max Δ 255) |  | [report](avm2/loader_loadbytes_events.md) |
| `avm2/mouse_pick_dobj_mask` | image | image | flash_fixes ×1 | 177 ch over tol 1 (max Δ 255) |  | [report](avm2/mouse_pick_dobj_mask.md) |
| `avm2/mouse_pick_non_interactive_dobj_mask` | image | image | flash_fixes ×1 | 168 ch over tol 1 (max Δ 255) |  | [report](avm2/mouse_pick_non_interactive_dobj_mask.md) |
| `avm2/slot_holes_fail` | trace | host-dependent or trivial (Ruffle's convention leaves the golden empty for uncaught errors) | flash_fixes ×1 | +2 / −0 lines |  | [report](avm2/slot_holes_fail.md) |
| `avm2/slot_id_exceeds_trait_count` | trace | host-dependent or trivial (Ruffle's convention leaves the golden empty for uncaught errors) | flash_fixes ×1 | +4 / −0 lines |  | [report](avm2/slot_id_exceeds_trait_count.md) |
| `avm2/swf_9_goto_in_construct_frame` | trace | host-dependent or trivial (the golden stops one line into a tick; the fix cuts at the tick boundary) | flash_fixes ×1 | +0 / −1 lines |  | [report](avm2/swf_9_goto_in_construct_frame.md) |
| `avm2/swz` | trace | Ruffle design choice | flash_fixes ×1 | +3 / −2 lines | Ruffle design choice: [PR #8069](https://github.com/ruffle-rs/ruffle/pull/8069), [PR #22168](https://github.com/ruffle-rs/ruffle/pull/22168) | [report](avm2/swz.md) |
| `avm2/try_catch_typed` | trace | host-dependent or trivial (debug-player-only `[file:line]` suffixes in stack traces) | flash_fixes ×1 | +2 / −2 lines |  | [report](avm2/try_catch_typed.md) |
| `from_avmplus/ecma3/Date/e15_9_5_10` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +5 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_10.md) |
| `from_avmplus/ecma3/Date/e15_9_5_10_1` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +5 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_10_1.md) |
| `from_avmplus/ecma3/Date/e15_9_5_10_10` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_10_10.md) |
| `from_avmplus/ecma3/Date/e15_9_5_10_11` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_10_11.md) |
| `from_avmplus/ecma3/Date/e15_9_5_11` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +5 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_11.md) |
| `from_avmplus/ecma3/Date/e15_9_5_12` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +5 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_12.md) |
| `from_avmplus/ecma3/Date/e15_9_5_12_1` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +5 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_12_1.md) |
| `from_avmplus/ecma3/Date/e15_9_5_13` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +5 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_13.md) |
| `from_avmplus/ecma3/Date/e15_9_5_15_1` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +5 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_15_1.md) |
| `from_avmplus/ecma3/Date/e15_9_5_17_1` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +5 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_17_1.md) |
| `from_avmplus/ecma3/Date/e15_9_5_22_1` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_22_1.md) |
| `from_avmplus/ecma3/Date/e15_9_5_28_1` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_28_1.md) |
| `from_avmplus/ecma3/Date/e15_9_5_29_1` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_29_1.md) |
| `from_avmplus/ecma3/Date/e15_9_5_35_1` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_35_1.md) |
| `from_avmplus/ecma3/Date/e15_9_5_4` | config | host-dependent or trivial (capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference) | flash_fixes ×1 | test.toml +5 / −0 lines |  | [report](from_avmplus/ecma3/Date/e15_9_5_4.md) |
| `from_gnash/misc-ming.all/loop/simple_loop_test` | image | image | flash_fixes ×6 | 6 files: 242 ch over tol 1 (max Δ 255); 482 ch over tol 1 (max Δ 255); … |  | [report](from_gnash/misc-ming.all/loop/simple_loop_test.md) |
| `from_gnash/misc-ming.all/morph_test1` | image | image | flash_fixes ×6 | 6 files: 393 ch over tol 5 (max Δ 255); 1,563 ch over tol 5 (max Δ 255); … |  | [report](from_gnash/misc-ming.all/morph_test1.md) |
| `from_gnash/misc-ming.all/path_format_test` | config | host-dependent or trivial (harness convention: this gnash golden was recorded with ErrorReporting off (`log_warnings = false`)) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_gnash/misc-ming.all/path_format_test.md) |
| `from_gnash/misc-ming.all/place_object_test` | config | host-dependent or trivial (harness convention: this gnash golden was recorded with ErrorReporting off (`log_warnings = false`)) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_gnash/misc-ming.all/place_object_test.md) |
| `from_gnash/misc-ming.all/place_object_test2` | config | host-dependent or trivial (harness convention: this gnash golden was recorded with ErrorReporting off (`log_warnings = false`)) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_gnash/misc-ming.all/place_object_test2.md) |
| `from_shumway/acid/acid-color` | image | image | flash_fixes ×2 | 675 ch over tol 3 (max Δ 6); 2 ch over tol 3 (max Δ 4) |  | [report](from_shumway/acid/acid-color.md) |
| `from_shumway/acid/acid-filter` | image | image | flash_fixes ×1 | 536 ch over tol 4 (max Δ 255) |  | [report](from_shumway/acid/acid-filter.md) |
| `from_shumway/acid/acid-gc` | image | image | flash_fixes ×1 | 3,792 ch over tol 0 (max Δ 255) |  | [report](from_shumway/acid/acid-gc.md) |
| `from_shumway/acid/acid-gradient-1` | image | image | flash_fixes ×1 | 384 ch over tol 1 (max Δ 255) |  | [report](from_shumway/acid/acid-gradient-1.md) |
| `from_shumway/acid/acid-large` | image | image | flash_fixes ×1 | 178,720 ch over tol 11 (max Δ 115) |  | [report](from_shumway/acid/acid-large.md) |
| `from_shumway/acid/acid-scale` | image | image | flash_fixes ×1 | 11,240 ch over tol 0 (max Δ 255) |  | [report](from_shumway/acid/acid-scale.md) |
| `from_shumway/gradientTransform` | image | image | flash_fixes ×1 | 9 ch over tol 3 (max Δ 15) |  | [report](from_shumway/gradientTransform.md) |
| `from_shumway/invalidClipDepth` | image | image | flash_fixes ×1 | 1,800 ch over tol 0 (max Δ 1) |  | [report](from_shumway/invalidClipDepth.md) |
| `from_shumway/timeline/nav/clipDepth` | config | host-dependent or trivial (harness config: `num_ticks` 3 cuts a 4-tick golden) | flash_fixes ×1 | test.toml +1 / −1 lines | already tracked: [#12142](https://github.com/ruffle-rs/ruffle/issues/12142) | [report](from_shumway/timeline/nav/clipDepth.md) |
| `visual/blend_modes/add` | image | image | flash_fixes ×1 | 5,465 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/add.md) |
| `visual/blend_modes/alpha_no_layer` | image | image | flash_fixes ×1 | 12,301 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/alpha_no_layer.md) |
| `visual/blend_modes/darken` | image | image | flash_fixes ×1 | 8,513 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/darken.md) |
| `visual/blend_modes/difference` | image | image | flash_fixes ×1 | 7,535 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/difference.md) |
| `visual/blend_modes/erase_no_layer` | image | image | flash_fixes ×1 | 11,990 ch over tol 3 (max Δ 255) |  | [report](visual/blend_modes/erase_no_layer.md) |
| `visual/blend_modes/hardlight` | image | image | flash_fixes ×1 | 11,610 ch over tol 4 (max Δ 255) |  | [report](visual/blend_modes/hardlight.md) |
| `visual/blend_modes/invert` | image | image | flash_fixes ×1 | 12,800 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/invert.md) |
| `visual/blend_modes/layer_alpha` | image | image | flash_fixes ×1 | 13,763 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/layer_alpha.md) |
| `visual/blend_modes/layer_erase` | image | image | flash_fixes ×1 | 11,579 ch over tol 3 (max Δ 255) |  | [report](visual/blend_modes/layer_erase.md) |
| `visual/blend_modes/lighten` | image | image | flash_fixes ×1 | 5,980 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/lighten.md) |
| `visual/blend_modes/multiply` | image | image | flash_fixes ×1 | 8,659 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/multiply.md) |
| `visual/blend_modes/overlay` | image | image | flash_fixes ×1 | 10,463 ch over tol 2 (max Δ 251) |  | [report](visual/blend_modes/overlay.md) |
| `visual/blend_modes/screen` | image | image | flash_fixes ×1 | 5,839 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/screen.md) |
| `visual/blend_modes/subtract` | image | image | flash_fixes ×1 | 5,797 ch over tol 2 (max Δ 255) |  | [report](visual/blend_modes/subtract.md) |
| `visual/cache_as_bitmap/drawing_api` | image | image | flash_fixes ×1 | 1,798 ch over tol 1 (max Δ 255) |  | [report](visual/cache_as_bitmap/drawing_api.md) |
| `visual/cache_as_bitmap/nested_rotation` | image | image | flash_fixes ×1 | 387 ch over tol 0 (max Δ 204) |  | [report](visual/cache_as_bitmap/nested_rotation.md) |
| `visual/definefont4` | image | image | flash_fixes ×1 | 18,993 ch over tol 1 (max Δ 255) |  | [report](visual/definefont4.md) |
| `visual/drawing_api/cursor` | image | image | flash_fixes ×1 | 798 ch over tol 0 (max Δ 255) |  | [report](visual/drawing_api/cursor.md) |
| `visual/drawing_api/drawing_order` | image | image | flash_fixes ×1 | 11,831 ch over tol 0 (max Δ 255) |  | [report](visual/drawing_api/drawing_order.md) |
| `visual/drawing_api/gradient_focal_point` | image | image | flash_fixes ×1 | 28,805 ch over tol 13 (max Δ 232) |  | [report](visual/drawing_api/gradient_focal_point.md) |
| `visual/filters/color_matrix` | image | image | flash_fixes ×1 | 16,717 ch over tol 0 (max Δ 255) |  | [report](visual/filters/color_matrix.md) |
| `visual/fonts/glyph` | image | image | flash_fixes ×1 | 1,656 ch over tol 0 (max Δ 255) |  | [report](visual/fonts/glyph.md) |
| `visual/opaque_background` | image | image | flash_fixes ×1 | 6,248 ch over tol 1 (max Δ 255) |  | [report](visual/opaque_background.md) |
| `visual/simple_shapes/gradients/focal_radial` | image | image | flash_fixes ×1 | 10,366 ch over tol 13 (max Δ 204) |  | [report](visual/simple_shapes/gradients/focal_radial.md) |
| `visual/simple_shapes/gradients/gradients` | image | image | flash_fixes ×1 | 6,959 ch over tol 1 (max Δ 255) |  | [report](visual/simple_shapes/gradients/gradients.md) |
| `visual/simple_shapes/gradients/reflect` | image | image | flash_fixes ×1 | 644,343 ch over tol 1 (max Δ 255) |  | [report](visual/simple_shapes/gradients/reflect.md) |
| `visual/simple_shapes/gradients/repeat` | image | image | flash_fixes ×1 | 649,083 ch over tol 1 (max Δ 255) |  | [report](visual/simple_shapes/gradients/repeat.md) |
| `visual/simple_shapes/heavy_tesselation` | image | image | flash_fixes ×1 | 69,352 ch over tol 0 (max Δ 155) |  | [report](visual/simple_shapes/heavy_tesselation.md) |
| `visual/simple_shapes/layers` | image | image | flash_fixes ×1 | 1,759 ch over tol 0 (max Δ 255) |  | [report](visual/simple_shapes/layers.md) |
| `visual/simple_shapes/overlaps` | image | image | flash_fixes ×1 | 1,795 ch over tol 0 (max Δ 255) |  | [report](visual/simple_shapes/overlaps.md) |
| `visual/simple_shapes/strokes/scale` | image | image | flash_fixes ×1 | 10,767 ch over tol 5 (max Δ 192) |  | [report](visual/simple_shapes/strokes/scale.md) |
| `visual/simple_shapes/text_field_mask` | image | image | flash_fixes ×1 | 2,378 ch over tol 0 (max Δ 255) |  | [report](visual/simple_shapes/text_field_mask.md) |
| `avm2/bitmapdata_applyfilter_blur` | image | image | no swap | 73,140 ch over tol 12 (max Δ 246); no swap |  | [report](avm2/bitmapdata_applyfilter_blur.md) |
| `avm2/symbol_class_conflict` | image | image | no swap | 5,293 ch over tol 0 (max Δ 255); no swap |  | [report](avm2/symbol_class_conflict.md) |
| `from_shumway/acid/acid-chars` | image | image | no swap | 3,024 ch over tol 0 (max Δ 255); no swap |  | [report](from_shumway/acid/acid-chars.md) |
| `from_shumway/acid/acid-color-0` | image | image | no swap | 26,477 ch over tol 3 (max Δ 255); no swap |  | [report](from_shumway/acid/acid-color-0.md) |
| `from_shumway/acid/acid-gradient` | image | image | no swap | 75,465 ch over tol 1 (max Δ 172); no swap |  | [report](from_shumway/acid/acid-gradient.md) |
| `from_shumway/acid/acid-gradient-0` | image | image | no swap | 69,205 ch over tol 1 (max Δ 11); no swap |  | [report](from_shumway/acid/acid-gradient-0.md) |
| `from_shumway/acid/acid-gradient-2` | image | image | no swap | 3,002 ch over tol 1 (max Δ 255); no swap |  | [report](from_shumway/acid/acid-gradient-2.md) |
| `from_shumway/acid/acid-text` | image | image | no swap | 18,522 ch over tol 0 (max Δ 255); no swap |  | [report](from_shumway/acid/acid-text.md) |
| `from_shumway/doubleAndRegister` | image | image | no swap | 772 ch over tol 0 (max Δ 255); no swap |  | [report](from_shumway/doubleAndRegister.md) |
| `from_shumway/gradient` | image | image | no swap | 15,897 ch over tol 3 (max Δ 9); no swap |  | [report](from_shumway/gradient.md) |
| `visual/cache_as_bitmap/avm2_button` | image | image | no swap | 826 ch over tol 1 (max Δ 255); no swap |  | [report](visual/cache_as_bitmap/avm2_button.md) |
| `visual/drawing_api/fills_and_lines` | image | image | no swap | 36,155 ch over tol 2 (max Δ 255); no swap |  | [report](visual/drawing_api/fills_and_lines.md) |
| `visual/filters/blur_quality` | image | image | no swap | 205,332 ch over tol 6 (max Δ 9); no swap |  | [report](visual/filters/blur_quality.md) |
| `visual/filters/blur_size_grows` | image | image | no swap | 99,011 ch over tol 3 (max Δ 230); no swap |  | [report](visual/filters/blur_size_grows.md) |
| `visual/filters/displacement_map` | image | image | no swap | 38,375 ch over tol 20 (max Δ 254); no swap |  | [report](visual/filters/displacement_map.md) |
| `visual/filters/drop_shadow_angles` | image | image | no swap | 68,725 ch over tol 2 (max Δ 255); no swap |  | [report](visual/filters/drop_shadow_angles.md) |
| `visual/simple_shapes/masks` | image | image | no swap | 4,119 ch over tol 0 (max Δ 255); no swap |  | [report](visual/simple_shapes/masks.md) |
| `visual/simple_shapes/masks_equal_clipdepth` | image | image | no swap | 4,119 ch over tol 0 (max Δ 255); no swap |  | [report](visual/simple_shapes/masks_equal_clipdepth.md) |
| `visual/video/colorconversion/h263` | image | image | no swap | 563,018 ch over tol 0 (max Δ 8); no swap |  | [report](visual/video/colorconversion/h263.md) |
| `avm2/bom` | nondeterministic | host-dependent or trivial (FP32 `for-in` order is nondeterministic) | not reproducible | FP32 for-in order is nondeterministic; golden = one order |  | [report](avm2/bom.md) |
| `avm2/loader_load` | nondeterministic | host-dependent or trivial (FP32 `for-in` order is nondeterministic) | not reproducible | FP32 for-in order is nondeterministic; golden = one order |  | [report](avm2/loader_load.md) |

## Every `flash_fixes` entry

All 100 [`fixes.json`](../flash_fixes/fixes.json) entries, in manifest order, with their report.

| # | test | file | kind | added | report |
|---:|---|---|---|---|---|
| 1 | `visual/simple_shapes/strokes/scale` | `output.expected.png` | image | 2026-11-24 | [report](visual/simple_shapes/strokes/scale.md) |
| 2 | `avm2/graphics_draw_path` | `output.expected.png` | image | 2026-11-24 | [report](avm2/graphics_draw_path.md) |
| 3 | `avm2/bitmapdata_opaque` | `output.expected.png` | image | 2026-11-24 | [report](avm2/bitmapdata_opaque.md) |
| 4 | `avm2/blend_scroll` | `output.expected.png` | image | 2026-11-24 | [report](avm2/blend_scroll.md) |
| 5 | `visual/definefont4` | `output.expected.png` | image | 2026-11-24 | [report](visual/definefont4.md) |
| 6 | `avm1/goto_rewind_movieclip_replace` | `output.txt` | trace | 2026-11-25 | [report](avm1/goto_rewind_movieclip_replace.md) |
| 7 | `avm1/movieclip_hittest_shapeflag` | `output.txt` | trace | 2026-11-25 | [report](avm1/movieclip_hittest_shapeflag.md) |
| 8 | `avm1/watch_recursion_swf6` | `output.txt` | trace | 2026-11-25 | [report](avm1/watch_recursion_swf6.md) |
| 9 | `avm1/watch_recursion_double_swf6` | `output.txt` | trace | 2026-11-25 | [report](avm1/watch_recursion_double_swf6.md) |
| 10 | `avm1/mcl_unloadclip` | `output.txt` | trace | 2026-11-25 | [report](avm1/mcl_unloadclip.md) |
| 11 | `avm1/mcl_loadclip` | `output.txt` | trace | 2026-11-25 | [report](avm1/mcl_loadclip.md) |
| 12 | `avm1/mcl_target_png` | `output.txt` | trace | 2026-11-25 | [report](avm1/mcl_target_png.md) |
| 13 | `avm1/mcl_target_jpg` | `output.txt` | trace | 2026-11-25 | [report](avm1/mcl_target_jpg.md) |
| 14 | `avm1/mcl_target_gif87a` | `output.txt` | trace | 2026-11-25 | [report](avm1/mcl_target_gif87a.md) |
| 15 | `avm1/mcl_target_gif89a` | `output.txt` | trace | 2026-11-25 | [report](avm1/mcl_target_gif89a.md) |
| 16 | `avm1/mcl_mislabeled_target` | `output.txt` | trace | 2026-11-25 | [report](avm1/mcl_mislabeled_target.md) |
| 17 | `from_gnash/misc-ming.all/place_object_test` | `test.toml` | toml | 2026-11-25 | [report](from_gnash/misc-ming.all/place_object_test.md) |
| 18 | `from_gnash/misc-ming.all/place_object_test2` | `test.toml` | toml | 2026-11-25 | [report](from_gnash/misc-ming.all/place_object_test2.md) |
| 19 | `from_gnash/misc-ming.all/path_format_test` | `test.toml` | toml | 2026-11-25 | [report](from_gnash/misc-ming.all/path_format_test.md) |
| 20 | `from_gnash/misc-ming.all/loop/simple_loop_test` | `frame1.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/loop/simple_loop_test.md) |
| 21 | `from_gnash/misc-ming.all/loop/simple_loop_test` | `frame2.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/loop/simple_loop_test.md) |
| 22 | `from_gnash/misc-ming.all/loop/simple_loop_test` | `frame3.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/loop/simple_loop_test.md) |
| 23 | `from_gnash/misc-ming.all/loop/simple_loop_test` | `frame5.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/loop/simple_loop_test.md) |
| 24 | `from_gnash/misc-ming.all/loop/simple_loop_test` | `frame6.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/loop/simple_loop_test.md) |
| 25 | `from_gnash/misc-ming.all/loop/simple_loop_test` | `frame7.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/loop/simple_loop_test.md) |
| 26 | `avm2/displayobject_mask` | `output.expected.png` | image | 2026-11-25 | [report](avm2/displayobject_mask.md) |
| 27 | `avm2/displayobject_scrollrect` | `output.expected.png` | image | 2026-11-25 | [report](avm2/displayobject_scrollrect.md) |
| 28 | `avm2/graphics_bad_direct_commands` | `output.expected.png` | image | 2026-11-25 | [report](avm2/graphics_bad_direct_commands.md) |
| 29 | `avm2/loader_loadbytes_events` | `output.expected.png` | image | 2026-11-25 | [report](avm2/loader_loadbytes_events.md) |
| 30 | `avm2/mouse_pick_dobj_mask` | `output.expected.png` | image | 2026-11-25 | [report](avm2/mouse_pick_dobj_mask.md) |
| 31 | `avm2/mouse_pick_non_interactive_dobj_mask` | `output.expected.png` | image | 2026-11-25 | [report](avm2/mouse_pick_non_interactive_dobj_mask.md) |
| 32 | `from_gnash/misc-ming.all/morph_test1` | `frame1.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/morph_test1.md) |
| 33 | `from_gnash/misc-ming.all/morph_test1` | `frame2.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/morph_test1.md) |
| 34 | `from_gnash/misc-ming.all/morph_test1` | `frame3.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/morph_test1.md) |
| 35 | `from_gnash/misc-ming.all/morph_test1` | `frame4.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/morph_test1.md) |
| 36 | `from_gnash/misc-ming.all/morph_test1` | `frame5.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/morph_test1.md) |
| 37 | `from_gnash/misc-ming.all/morph_test1` | `frame6.expected.png` | image | 2026-11-25 | [report](from_gnash/misc-ming.all/morph_test1.md) |
| 38 | `visual/blend_modes/add` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/add.md) |
| 39 | `visual/blend_modes/darken` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/darken.md) |
| 40 | `visual/blend_modes/difference` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/difference.md) |
| 41 | `visual/blend_modes/hardlight` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/hardlight.md) |
| 42 | `visual/blend_modes/invert` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/invert.md) |
| 43 | `visual/blend_modes/lighten` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/lighten.md) |
| 44 | `visual/blend_modes/multiply` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/multiply.md) |
| 45 | `visual/blend_modes/overlay` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/overlay.md) |
| 46 | `visual/blend_modes/screen` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/screen.md) |
| 47 | `visual/blend_modes/subtract` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/subtract.md) |
| 48 | `visual/blend_modes/alpha_no_layer` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/alpha_no_layer.md) |
| 49 | `visual/blend_modes/erase_no_layer` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/erase_no_layer.md) |
| 50 | `visual/blend_modes/layer_alpha` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/layer_alpha.md) |
| 51 | `visual/blend_modes/layer_erase` | `output.expected.png` | image | 2026-11-25 | [report](visual/blend_modes/layer_erase.md) |
| 52 | `visual/cache_as_bitmap/drawing_api` | `output.expected.png` | image | 2026-11-25 | [report](visual/cache_as_bitmap/drawing_api.md) |
| 53 | `visual/cache_as_bitmap/nested_rotation` | `output.expected.png` | image | 2026-11-25 | [report](visual/cache_as_bitmap/nested_rotation.md) |
| 54 | `visual/drawing_api/gradient_focal_point` | `output.expected.png` | image | 2026-11-25 | [report](visual/drawing_api/gradient_focal_point.md) |
| 55 | `visual/filters/color_matrix` | `output.expected.png` | image | 2026-11-25 | [report](visual/filters/color_matrix.md) |
| 56 | `visual/fonts/glyph` | `output.expected.png` | image | 2026-11-25 | [report](visual/fonts/glyph.md) |
| 57 | `visual/simple_shapes/gradients/focal_radial` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/gradients/focal_radial.md) |
| 58 | `visual/simple_shapes/layers` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/layers.md) |
| 59 | `visual/simple_shapes/gradients/gradients` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/gradients/gradients.md) |
| 60 | `visual/simple_shapes/gradients/reflect` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/gradients/reflect.md) |
| 61 | `visual/simple_shapes/gradients/repeat` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/gradients/repeat.md) |
| 62 | `visual/opaque_background` | `output.expected.png` | image | 2026-11-25 | [report](visual/opaque_background.md) |
| 63 | `from_shumway/invalidClipDepth` | `output.expected.png` | image | 2026-11-26 | [report](from_shumway/invalidClipDepth.md) |
| 64 | `from_shumway/acid/acid-filter` | `output.expected.png` | image | 2026-11-26 | [report](from_shumway/acid/acid-filter.md) |
| 65 | `avm2/dependent_strings` | `output.txt` | trace | 2026-11-26 | [report](avm2/dependent_strings.md) |
| 66 | `avm2/loader_applicationDomain` | `output.txt` | trace | 2026-11-26 | [report](avm2/loader_applicationDomain.md) |
| 67 | `avm2/swz` | `output.txt` | trace | 2026-11-26 | [report](avm2/swz.md) |
| 68 | `visual/simple_shapes/text_field_mask` | `output.expected.png` | image | 2026-11-26 | [report](visual/simple_shapes/text_field_mask.md) |
| 69 | `from_shumway/gradientTransform` | `output.expected.png` | image | 2026-11-26 | [report](from_shumway/gradientTransform.md) |
| 70 | `from_avmplus/ecma3/Date/e15_9_5_22_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_22_1.md) |
| 71 | `from_avmplus/ecma3/Date/e15_9_5_28_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_28_1.md) |
| 72 | `from_avmplus/ecma3/Date/e15_9_5_29_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_29_1.md) |
| 73 | `from_avmplus/ecma3/Date/e15_9_5_35_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_35_1.md) |
| 74 | `from_avmplus/ecma3/Date/e15_9_5_10_10` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_10_10.md) |
| 75 | `from_avmplus/ecma3/Date/e15_9_5_10_11` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_10_11.md) |
| 76 | `from_avmplus/ecma3/Date/e15_9_5_10` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_10.md) |
| 77 | `from_avmplus/ecma3/Date/e15_9_5_11` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_11.md) |
| 78 | `from_avmplus/ecma3/Date/e15_9_5_12` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_12.md) |
| 79 | `from_avmplus/ecma3/Date/e15_9_5_13` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_13.md) |
| 80 | `from_avmplus/ecma3/Date/e15_9_5_15_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_15_1.md) |
| 81 | `from_avmplus/ecma3/Date/e15_9_5_17_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_17_1.md) |
| 82 | `from_avmplus/ecma3/Date/e15_9_5_10_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_10_1.md) |
| 83 | `from_avmplus/ecma3/Date/e15_9_5_12_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_12_1.md) |
| 84 | `from_avmplus/ecma3/Date/e15_9_5_4` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_4.md) |
| 85 | `avm2/try_catch_typed` | `output.txt` | trace | 2026-11-26 | [report](avm2/try_catch_typed.md) |
| 86 | `avm2/slot_holes_fail` | `output.txt` | trace | 2026-11-26 | [report](avm2/slot_holes_fail.md) |
| 87 | `avm2/slot_id_exceeds_trait_count` | `output.txt` | trace | 2026-11-26 | [report](avm2/slot_id_exceeds_trait_count.md) |
| 88 | `from_shumway/acid/acid-color` | `output.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-color.md) |
| 89 | `from_shumway/acid/acid-color` | `frame1.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-color.md) |
| 90 | `from_shumway/acid/acid-gc` | `output.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-gc.md) |
| 91 | `from_shumway/acid/acid-gradient-1` | `output.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-gradient-1.md) |
| 92 | `visual/drawing_api/drawing_order` | `output.expected.png` | image | 2026-11-27 | [report](visual/drawing_api/drawing_order.md) |
| 93 | `visual/drawing_api/cursor` | `output.expected.png` | image | 2026-11-27 | [report](visual/drawing_api/cursor.md) |
| 94 | `from_shumway/acid/acid-large` | `output.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-large.md) |
| 95 | `from_shumway/timeline/nav/clipDepth` | `test.toml` | toml | 2026-11-27 | [report](from_shumway/timeline/nav/clipDepth.md) |
| 96 | `avm2/swf_9_goto_in_construct_frame` | `output.txt` | trace | 2026-11-27 | [report](avm2/swf_9_goto_in_construct_frame.md) |
| 97 | `from_shumway/acid/acid-scale` | `output.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-scale.md) |
| 98 | `visual/simple_shapes/overlaps` | `output.expected.png` | image | 2026-11-27 | [report](visual/simple_shapes/overlaps.md) |
| 99 | `visual/simple_shapes/heavy_tesselation` | `output.expected.png` | image | 2026-11-27 | [report](visual/simple_shapes/heavy_tesselation.md) |
| 100 | `avm1/global_instance_decls` | `test.toml` | toml | 2026-11-27 | [report](avm1/global_instance_decls.md) |
