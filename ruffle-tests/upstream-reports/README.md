# Upstream reports: Ruffle goldens checked against Flash Player 32

Where a real Flash Player 32 capture disagrees with one of Ruffle's test goldens, this directory holds a report on it: the upstream test in `ruffle-rs/ruffle`, Ruffle's golden, the FP32 capture, the diff, and how the capture was made. **Nothing has been filed upstream yet.** The reports are held for the maintainer to file in person, rather than having an automated session open issues on `ruffle-rs/ruffle`.

**For a Ruffle developer, the short version:** 3 clear finding with nothing found upstream, and 2 that Ruffle already knows about. The other 192 are not worth filing one by one: 90 come from the capture host or are trivial (time zone, file I/O, the debug player, trailing spaces, a Ruffle-only debug hook), and 102 are pixel goldens, judged separately.

## The findings

**Worth filing** (trace, strong: a clear FP32 disproof of a deterministic golden, nothing found upstream):
- [`avm1/movieclip_hittest_shapeflag`](avm1/movieclip_hittest_shapeflag.md): three `hitTest(x, y, true)` calls are false in FP32 and true in the golden; Linux (pinned twice, unpinned) and Windows agree. Upstream: none found; possibly related ([#3244](https://github.com/ruffle-rs/ruffle/issues/3244)): nothing upstream names this test. #3244 (open) says FP32's `shapeFlag` hitTest needs a hit in both the current and the previous frame, which could explain the three false results; unverified.
- [`from_shumway/acid/acid-bitmap-fill`](from_shumway/acid/acid-bitmap-fill.md): the golden is a quality=low recording but the test runs at high: FP32 LOW is 3 channels from it, FP32 HIGH 298,085; Windows HIGH is within 4 channels of Linux.
- [`from_shumway/flash_net_SharedObject`](from_shumway/flash_net_SharedObject.md): FP32 prints 50 for the size of the stored AMF0 data on Linux and on Windows; the golden says 24 and Ruffle prints 42. Upstream: none found; possibly related ([PR #12081](https://github.com/ruffle-rs/ruffle/pull/12081)): searched 2026-12-24. PR #12081 (merged) added `SharedObject.size`; the test is marked `known_failure`.

**Known upstream** (the same finding is in an open Ruffle issue or PR; don't file):
- [`avm1/goto_rewind_movieclip_replace`](avm1/goto_rewind_movieclip_replace.md): FP32 does not re-run `Child A frame 1` after the frame-3 `gotoAndStop(1)` rewind; Linux and Windows agree, and FP32 equals Ruffle's own output. Upstream: known upstream ([PR #25344](https://github.com/ruffle-rs/ruffle/pull/25344)): PR #25344 (open) swaps in a Flash-recorded golden with the same finding, tried in 12 Flash versions. Don't file; our `flash_fixes` entry becomes redundant when it merges.
- [`mixed_avm/avm2_loads_avm1`](mixed_avm/avm2_loads_avm1.md): FP32 prints `Load complete!` before the loaded movie's first script runs; Linux and Windows agree, and the test's own `test.toml` says so. Upstream: known upstream ([its test.toml](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/mixed_avm/avm2_loads_avm1/test.toml)): a comment in the test's `test.toml` names the Flash order and blames Ruffle's chunked loading.

**Ruffle design choice** (a clear FP32 disproof of behaviour Ruffle keeps on purpose; held, not a bug):
- None. The two `.swz` rows that were here were retired on 2026-11-29: FP32's Error #2046 came from the file's expired Adobe certificate, and inside its validity FP32 prints Ruffle's goldens ([`2026-11-swz-signature.md`](../../SWFRecompDocs/upstream-comparison/2026-11-swz-signature.md)).

Upstream status comes from a keyword search of Ruffle's issues and PRs and a scan of its open PRs on 2026-11-29 (Ruffle `ebaaae867`; [`SWFRecompDocs/upstream-comparison/2026-11-ruffle-issue-search.md`](../../SWFRecompDocs/upstream-comparison/2026-11-ruffle-issue-search.md)). "None found" means none of the searched phrasings hit, not that no discussion exists.

## The rest, by kind

- **Host-dependent or trivial** (90): the difference comes from the capture host (time zone, file I/O, the debug player), a test-harness convention, or is one character. Each row in the table below says which.
- **Image** (102): pixel goldens that FP32 renders differently. They are judged separately from trace output.

## What is counted

**197 reports:**
- 192 tests with a `flash_fixes` correction (216 `fixes.json` entries; a test with several corrected files has one report), see [`../flash_fixes/README.md`](../flash_fixes/README.md);
- 3 image rows whose golden FP32 disproves but which have no swap (our output is not FP32 either);
- 2 rows reported as not reproducible (FP32 for-in order is nondeterministic).

By kind: config 30, image 102, image/toml 8, input 2, nondeterministic 2, toml/trace 5, trace 48. `config` means the correction is to `test.toml` (time zone, capture instant, or warnings), not to the golden. `input` means it is to `input.json`: the recording got other events.

Excluded: entries that the Flash Player 32 audit of the policy docs found Ruffle's golden to be right about ([`../policy/B1_RVF_AUDIT.md`](../policy/B1_RVF_AUDIT.md)).

**Regenerate:** `python3 scripts/generate_upstream_reports.py` (needs the upstream mirrors downloaded, which also applies the fixes). Image metrics use Ruffle's metric: outliers counted per RGBA channel above the test's tolerance. **Re-run it after every `fixes.json` edit:** `python3 ruffle-tests/apply_flash_fixes.py --check` fails while a `fixes.json` test has no report, a report outlives its entry, or this index disagrees with the report files (it reads `manifest.json`, so it needs no download); the weekly full CI run diffs a fresh generation against this tree in its job summary.

## All reports

| test | kind | strength | source | finding (golden vs FP32) | upstream | report |
|---|---|---|---|---|---|---|
| `avm1/asnative_instrument` | trace | host-dependent or trivial (both files are real Flash output; the upstream host had a camera and a microphone) | flash_fixes ×1 | +2 / −2 lines |  | [report](avm1/asnative_instrument.md) |
| `avm1/bitmapdata_applyfilter_colormatrix` | image | image | flash_fixes ×1 | 0 ch over tol 1 (max Δ 1) |  | [report](avm1/bitmapdata_applyfilter_colormatrix.md) |
| `avm1/file_reference_list_browse_cancel` | trace | host-dependent or trivial (the golden comes from the test harness's own dialog, not from a recording) | flash_fixes ×1 | +2 / −2 lines |  | [report](avm1/file_reference_list_browse_cancel.md) |
| `avm1/file_reference_list_browse_select` | trace | host-dependent or trivial (only line 1 is from a Flash recording; the other lines are upstream's and were not recorded) | flash_fixes ×1 | +1 / −1 lines |  | [report](avm1/file_reference_list_browse_select.md) |
| `avm1/form_loader_encoding_2` | trace | host-dependent or trivial (the log was converted from windows-1252 to UTF-8 as a whole after recording) | flash_fixes ×1 | +1 / −1 lines |  | [report](avm1/form_loader_encoding_2.md) |
| `avm1/get_variable_in_scope` | trace | host-dependent or trivial (the golden is an older recording; Flash 32 prints a debug line twice more) | flash_fixes ×1 | +2 / −0 lines |  | [report](avm1/get_variable_in_scope.md) |
| `avm1/global_instance_decls` | config | host-dependent or trivial (capture-host time zone in one `Date` line) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](avm1/global_instance_decls.md) |
| `avm1/global_proto_decls_delete` | trace | host-dependent or trivial (both files are real Flash output; on Linux one line stands three lines earlier than on Windows) | flash_fixes ×1 | +1 / −1 lines |  | [report](avm1/global_proto_decls_delete.md) |
| `avm1/goto_rewind_movieclip_replace` | trace | known upstream | flash_fixes ×1 | +0 / −1 lines | known upstream: [PR #25344](https://github.com/ruffle-rs/ruffle/pull/25344) | [report](avm1/goto_rewind_movieclip_replace.md) |
| `avm1/mcl_loadclip` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +40 / −1 lines |  | [report](avm1/mcl_loadclip.md) |
| `avm1/mcl_mislabeled_target` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_mislabeled_target.md) |
| `avm1/mcl_target_gif87a` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_target_gif87a.md) |
| `avm1/mcl_target_gif89a` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_target_gif89a.md) |
| `avm1/mcl_target_jpg` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_target_jpg.md) |
| `avm1/mcl_target_png` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_target_png.md) |
| `avm1/mcl_unloadclip` | trace | host-dependent or trivial (host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read) | flash_fixes ×1 | +1 / −0 lines |  | [report](avm1/mcl_unloadclip.md) |
| `avm1/movieclip_begin_gradient_fill` | image | image | flash_fixes ×1 | 33,800 ch over tol 6 (max Δ 255) |  | [report](avm1/movieclip_begin_gradient_fill.md) |
| `avm1/movieclip_hittest_shapeflag` | trace | strong | flash_fixes ×1 | +3 / −3 lines | none found; possibly related: [#3244](https://github.com/ruffle-rs/ruffle/issues/3244) | [report](avm1/movieclip_hittest_shapeflag.md) |
| `avm1/movieclip_line_gradient_style` | image | image | flash_fixes ×1 | 15,126 ch over tol 6 (max Δ 255) |  | [report](avm1/movieclip_line_gradient_style.md) |
| `avm1/watch_recursion_double_swf6` | trace | host-dependent or trivial (trailing spaces on four lines) | flash_fixes ×1 | +4 / −4 lines |  | [report](avm1/watch_recursion_double_swf6.md) |
| `avm1/watch_recursion_swf6` | trace | host-dependent or trivial (one trailing space) | flash_fixes ×1 | +1 / −1 lines |  | [report](avm1/watch_recursion_swf6.md) |
| `avm2/array_sort_swf10_32bit` | config | host-dependent or trivial (both files are real Flash output; this one comes from a 32-bit player, and our own config names it) | flash_fixes ×1 | test.toml +2 / −0 lines |  | [report](avm2/array_sort_swf10_32bit.md) |
| `avm2/bitmapdata_applyfilter_blur` | image | image | flash_fixes ×1 | 73,140 ch over tol 12 (max Δ 246) |  | [report](avm2/bitmapdata_applyfilter_blur.md) |
| `avm2/bitmapdata_opaque` | image | image | flash_fixes ×1 | 2 ch over tol 0 (max Δ 255) |  | [report](avm2/bitmapdata_opaque.md) |
| `avm2/blend_scroll` | image | image | flash_fixes ×1 | 174 ch over tol 0 (max Δ 255) |  | [report](avm2/blend_scroll.md) |
| `avm2/blend_transform` | image | image | flash_fixes ×1 | 7,500 ch over tol 0 (max Δ 1) |  | [report](avm2/blend_transform.md) |
| `avm2/dependent_strings` | trace | host-dependent or trivial (the golden prints a Ruffle-only debug hook (`isDependent`), not a Flash API) | flash_fixes ×1 | +38 / −38 lines |  | [report](avm2/dependent_strings.md) |
| `avm2/displayobject_mask` | image | image | flash_fixes ×1 | 56 ch over tol 0 (max Δ 255) |  | [report](avm2/displayobject_mask.md) |
| `avm2/displayobject_opaque_background` | image | image | flash_fixes ×1 | 484 ch over tol 1 (max Δ 255) |  | [report](avm2/displayobject_opaque_background.md) |
| `avm2/displayobject_scrollrect` | image | image | flash_fixes ×1 | 428 ch over tol 0 (max Δ 255) |  | [report](avm2/displayobject_scrollrect.md) |
| `avm2/error_1034_debug_string` | config | host-dependent or trivial (capture-host time zone in one `Date` line) | flash_fixes ×1 | test.toml +2 / −0 lines |  | [report](avm2/error_1034_debug_string.md) |
| `avm2/graphics_bad_direct_commands` | image | image | flash_fixes ×1 | 588 ch over tol 1 (max Δ 255) |  | [report](avm2/graphics_bad_direct_commands.md) |
| `avm2/graphics_draw_path` | image | image | flash_fixes ×1 | 56 ch over tol 0 (max Δ 255) |  | [report](avm2/graphics_draw_path.md) |
| `avm2/loader_events` | image | image | flash_fixes ×1 | 188 ch over tol 0 (max Δ 255) |  | [report](avm2/loader_events.md) |
| `avm2/loader_loadbytes_events` | image | image | flash_fixes ×1 | 188 ch over tol 0 (max Δ 255) |  | [report](avm2/loader_loadbytes_events.md) |
| `avm2/mouse_pick_dobj_mask` | image | image | flash_fixes ×1 | 177 ch over tol 1 (max Δ 255) |  | [report](avm2/mouse_pick_dobj_mask.md) |
| `avm2/mouse_pick_non_interactive_dobj_mask` | image | image | flash_fixes ×1 | 168 ch over tol 1 (max Δ 255) |  | [report](avm2/mouse_pick_non_interactive_dobj_mask.md) |
| `avm2/slot_holes_fail` | trace | host-dependent or trivial (Ruffle's convention leaves the golden empty for uncaught errors) | flash_fixes ×1 | +2 / −0 lines |  | [report](avm2/slot_holes_fail.md) |
| `avm2/slot_id_exceeds_trait_count` | trace | host-dependent or trivial (Ruffle's convention leaves the golden empty for uncaught errors) | flash_fixes ×1 | +3 / −0 lines |  | [report](avm2/slot_id_exceeds_trait_count.md) |
| `avm2/soundchannel_soundcomplete` | config | host-dependent or trivial (the golden was recorded with a sound device and ran two ticks longer) | flash_fixes ×1 | test.toml +6 / −1 lines |  | [report](avm2/soundchannel_soundcomplete.md) |
| `avm2/sprite_dropTarget` | trace | host-dependent or trivial (two debug-player error lines, recorded with one extra script in the SWF that prints `ready`) | flash_fixes ×1 | +2 / −0 lines |  | [report](avm2/sprite_dropTarget.md) |
| `avm2/swf_9_goto_in_construct_frame` | trace | host-dependent or trivial (the golden stops one line into a tick; the fix cuts at the tick boundary) | flash_fixes ×1 | +0 / −1 lines |  | [report](avm2/swf_9_goto_in_construct_frame.md) |
| `avm2/symbol_class_conflict` | image | image | flash_fixes ×1 | 5,293 ch over tol 0 (max Δ 255) |  | [report](avm2/symbol_class_conflict.md) |
| `avm2/try_catch_typed` | trace | host-dependent or trivial (debug-player-only `[file:line]` suffixes in stack traces) | flash_fixes ×1 | +2 / −2 lines |  | [report](avm2/try_catch_typed.md) |
| `from_avmplus/as3/Types/Number/cos` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +1 / −1 lines |  | [report](from_avmplus/as3/Types/Number/cos.md) |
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
| `from_gnash/actionscript.all/ASnative-v5` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +5 / −5 lines |  | [report](from_gnash/actionscript.all/ASnative-v5.md) |
| `from_gnash/actionscript.all/ASnative-v6` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +5 / −5 lines |  | [report](from_gnash/actionscript.all/ASnative-v6.md) |
| `from_gnash/actionscript.all/ASnative-v7` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +5 / −5 lines |  | [report](from_gnash/actionscript.all/ASnative-v7.md) |
| `from_gnash/actionscript.all/ASnative-v8` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +5 / −5 lines |  | [report](from_gnash/actionscript.all/ASnative-v8.md) |
| `from_gnash/actionscript.all/Camera-v6` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +57 / −57 lines |  | [report](from_gnash/actionscript.all/Camera-v6.md) |
| `from_gnash/actionscript.all/Camera-v7` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +57 / −57 lines |  | [report](from_gnash/actionscript.all/Camera-v7.md) |
| `from_gnash/actionscript.all/Camera-v8` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +57 / −57 lines |  | [report](from_gnash/actionscript.all/Camera-v8.md) |
| `from_gnash/actionscript.all/Date-v5` | config | host-dependent or trivial (host settings: the golden was recorded in Central European Time, after April 2007) | flash_fixes ×1 | test.toml +2 / −0 lines |  | [report](from_gnash/actionscript.all/Date-v5.md) |
| `from_gnash/actionscript.all/Date-v6` | config | host-dependent or trivial (host settings: the golden was recorded in Central European Time, after April 2007) | flash_fixes ×1 | test.toml +2 / −0 lines |  | [report](from_gnash/actionscript.all/Date-v6.md) |
| `from_gnash/actionscript.all/Date-v7` | config | host-dependent or trivial (host settings: the golden was recorded in Central European Time, after April 2007) | flash_fixes ×1 | test.toml +2 / −0 lines |  | [report](from_gnash/actionscript.all/Date-v7.md) |
| `from_gnash/actionscript.all/Date-v8` | config | host-dependent or trivial (host settings: the golden was recorded in Central European Time, after April 2007) | flash_fixes ×1 | test.toml +2 / −0 lines |  | [report](from_gnash/actionscript.all/Date-v8.md) |
| `from_gnash/actionscript.all/Math-v5` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +5 / −5 lines |  | [report](from_gnash/actionscript.all/Math-v5.md) |
| `from_gnash/actionscript.all/Math-v6` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +5 / −5 lines |  | [report](from_gnash/actionscript.all/Math-v6.md) |
| `from_gnash/actionscript.all/Math-v7` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +5 / −5 lines |  | [report](from_gnash/actionscript.all/Math-v7.md) |
| `from_gnash/actionscript.all/Math-v8` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +5 / −5 lines |  | [report](from_gnash/actionscript.all/Math-v8.md) |
| `from_gnash/actionscript.all/Microphone-v6` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +31 / −31 lines |  | [report](from_gnash/actionscript.all/Microphone-v6.md) |
| `from_gnash/actionscript.all/Microphone-v7` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +31 / −31 lines |  | [report](from_gnash/actionscript.all/Microphone-v7.md) |
| `from_gnash/actionscript.all/Microphone-v8` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +31 / −31 lines |  | [report](from_gnash/actionscript.all/Microphone-v8.md) |
| `from_gnash/actionscript.all/Stage-v6` | toml/trace | host-dependent or trivial (both recordings are real Flash; the upstream one holds another host's screen size and window manager) | flash_fixes ×2 | +2 / −4 lines; test.toml +2 / −0 lines |  | [report](from_gnash/actionscript.all/Stage-v6.md) |
| `from_gnash/actionscript.all/Stage-v7` | toml/trace | host-dependent or trivial (both recordings are real Flash; the upstream one holds another host's screen size and window manager) | flash_fixes ×2 | +2 / −4 lines; test.toml +2 / −0 lines |  | [report](from_gnash/actionscript.all/Stage-v7.md) |
| `from_gnash/actionscript.all/Stage-v8` | toml/trace | host-dependent or trivial (both recordings are real Flash; the upstream one holds another host's screen size and window manager) | flash_fixes ×2 | +2 / −4 lines; test.toml +2 / −0 lines |  | [report](from_gnash/actionscript.all/Stage-v8.md) |
| `from_gnash/actionscript.all/argstest-v6` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +1 / −1 lines |  | [report](from_gnash/actionscript.all/argstest-v6.md) |
| `from_gnash/actionscript.all/argstest-v7` | trace | host-dependent or trivial (both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade against the Linux recording because that is the machine we imitate) | flash_fixes ×1 | +1 / −1 lines |  | [report](from_gnash/actionscript.all/argstest-v7.md) |
| `from_gnash/actionscript.all/getvariable-v6` | trace | host-dependent or trivial (the golden is a Flash 10 recording; Flash 32 prints a debug line more) | flash_fixes ×1 | +1 / −0 lines |  | [report](from_gnash/actionscript.all/getvariable-v6.md) |
| `from_gnash/actionscript.all/getvariable-v7` | trace | host-dependent or trivial (the golden is a Flash 10 recording; Flash 32 prints a debug line more) | flash_fixes ×1 | +2 / −0 lines |  | [report](from_gnash/actionscript.all/getvariable-v7.md) |
| `from_gnash/actionscript.all/getvariable-v8` | trace | host-dependent or trivial (the golden is a Flash 10 recording; Flash 32 prints a debug line more) | flash_fixes ×1 | +2 / −0 lines |  | [report](from_gnash/actionscript.all/getvariable-v8.md) |
| `from_gnash/misc-ming.all/ButtonEventsTest` | trace | host-dependent or trivial (trailing blanks on three lines) | flash_fixes ×1 | +3 / −3 lines |  | [report](from_gnash/misc-ming.all/ButtonEventsTest.md) |
| `from_gnash/misc-ming.all/DefineTextTest` | input | host-dependent or trivial (test input: `input.json` holds five clicks more than the golden counts; the golden is unchanged) | flash_fixes ×1 | input.json +0 / −80 lines |  | [report](from_gnash/misc-ming.all/DefineTextTest.md) |
| `from_gnash/misc-ming.all/GradientFillTest` | trace | host-dependent or trivial (the golden is a Flash 10 recording; Flash 32 gives one gradient pixel another value) | flash_fixes ×1 | +6 / −6 lines |  | [report](from_gnash/misc-ming.all/GradientFillTest.md) |
| `from_gnash/misc-ming.all/KeyEventOrder` | input | host-dependent or trivial (test input: the first key of `input.json` comes before the movie listens; the golden is unchanged) | flash_fixes ×1 | input.json +3 / −0 lines |  | [report](from_gnash/misc-ming.all/KeyEventOrder.md) |
| `from_gnash/misc-ming.all/NetStream-SquareTest` | toml/trace | host-dependent or trivial (one trailing space, and `num_ticks` 100 ends inside the second playback) | flash_fixes ×2 | test.toml +1 / −1 lines; +1 / −1 lines |  | [report](from_gnash/misc-ming.all/NetStream-SquareTest.md) |
| `from_gnash/misc-ming.all/action_order/ActionOrderTest3` | config | host-dependent or trivial (harness config: `num_ticks` does not match the length of a looping movie's recording) | flash_fixes ×1 | test.toml +1 / −1 lines |  | [report](from_gnash/misc-ming.all/action_order/ActionOrderTest3.md) |
| `from_gnash/misc-ming.all/action_order/ActionOrderTest4` | config | host-dependent or trivial (harness config: `num_ticks` does not match the length of a looping movie's recording) | flash_fixes ×1 | test.toml +1 / −1 lines |  | [report](from_gnash/misc-ming.all/action_order/ActionOrderTest4.md) |
| `from_gnash/misc-ming.all/action_order/PlaceAndRemove` | config | host-dependent or trivial (harness config: `num_ticks` does not match the length of a looping movie's recording) | flash_fixes ×1 | test.toml +1 / −1 lines |  | [report](from_gnash/misc-ming.all/action_order/PlaceAndRemove.md) |
| `from_gnash/misc-ming.all/loading/loadMovieTest` | trace | host-dependent or trivial (trailing blanks on nine lines) | flash_fixes ×1 | +9 / −9 lines |  | [report](from_gnash/misc-ming.all/loading/loadMovieTest.md) |
| `from_gnash/misc-ming.all/loop/simple_loop_test` | image | image | flash_fixes ×6 | 6 files: 242 ch over tol 1 (max Δ 255); 482 ch over tol 1 (max Δ 255); … |  | [report](from_gnash/misc-ming.all/loop/simple_loop_test.md) |
| `from_gnash/misc-ming.all/morph_test1` | image | image | flash_fixes ×6 | 6 files: 393 ch over tol 5 (max Δ 255); 1,563 ch over tol 5 (max Δ 255); … |  | [report](from_gnash/misc-ming.all/morph_test1.md) |
| `from_gnash/misc-ming.all/path_format_test` | toml/trace | host-dependent or trivial (harness convention: this gnash golden was recorded with ErrorReporting off (`log_warnings = false`)) | flash_fixes ×2 | test.toml +3 / −0 lines; +1 / −0 lines |  | [report](from_gnash/misc-ming.all/path_format_test.md) |
| `from_gnash/misc-ming.all/place_object_test` | config | host-dependent or trivial (harness convention: this gnash golden was recorded with ErrorReporting off (`log_warnings = false`)) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_gnash/misc-ming.all/place_object_test.md) |
| `from_gnash/misc-ming.all/place_object_test2` | config | host-dependent or trivial (harness convention: this gnash golden was recorded with ErrorReporting off (`log_warnings = false`)) | flash_fixes ×1 | test.toml +3 / −0 lines |  | [report](from_gnash/misc-ming.all/place_object_test2.md) |
| `from_gnash/misc-ming.all/register_class/RegisterClassTest4` | config | host-dependent or trivial (harness config: `num_ticks` does not match the length of a looping movie's recording) | flash_fixes ×1 | test.toml +1 / −1 lines |  | [report](from_gnash/misc-ming.all/register_class/RegisterClassTest4.md) |
| `from_shumway/MaskTest` | image | image | flash_fixes ×1 | 187 ch over tol 0 (max Δ 255) |  | [report](from_shumway/MaskTest.md) |
| `from_shumway/MaskTest-2` | image/toml | host-dependent or trivial (device text: Flash's picture on a Linux host with free fonts, which `test.toml` names) | flash_fixes ×2 | 8,377 ch over tol 3 (max Δ 253); test.toml +10 / −1 lines |  | [report](from_shumway/MaskTest-2.md) |
| `from_shumway/acid/acid-bitmap-draw_quality_low` | image | image | flash_fixes ×1 | 66,861 ch over tol 5 (max Δ 149) |  | [report](from_shumway/acid/acid-bitmap-draw_quality_low.md) |
| `from_shumway/acid/acid-bitmap-fill` | image/toml | strong | flash_fixes ×2 | 49,166 ch over tol 12 (max Δ 154); test.toml +6 / −14 lines |  | [report](from_shumway/acid/acid-bitmap-fill.md) |
| `from_shumway/acid/acid-blend` | image | image | flash_fixes ×1 | 10,161 ch over tol 11 (max Δ 255) |  | [report](from_shumway/acid/acid-blend.md) |
| `from_shumway/acid/acid-chars` | image | image | flash_fixes ×1 | 3,024 ch over tol 0 (max Δ 255) |  | [report](from_shumway/acid/acid-chars.md) |
| `from_shumway/acid/acid-color` | image | image | flash_fixes ×2 | 675 ch over tol 3 (max Δ 6); 2 ch over tol 3 (max Δ 4) |  | [report](from_shumway/acid/acid-color.md) |
| `from_shumway/acid/acid-filter` | image | image | flash_fixes ×1 | 536 ch over tol 4 (max Δ 255) |  | [report](from_shumway/acid/acid-filter.md) |
| `from_shumway/acid/acid-gradient` | image | image | flash_fixes ×1 | 75,465 ch over tol 1 (max Δ 172) |  | [report](from_shumway/acid/acid-gradient.md) |
| `from_shumway/acid/acid-gradient-0` | image | image | flash_fixes ×1 | 69,205 ch over tol 1 (max Δ 11) |  | [report](from_shumway/acid/acid-gradient-0.md) |
| `from_shumway/acid/acid-gradient-1` | image | image | flash_fixes ×1 | 384 ch over tol 1 (max Δ 255) |  | [report](from_shumway/acid/acid-gradient-1.md) |
| `from_shumway/acid/acid-gradient-2` | image | image | flash_fixes ×1 | 3,002 ch over tol 1 (max Δ 255) |  | [report](from_shumway/acid/acid-gradient-2.md) |
| `from_shumway/acid/acid-large` | image | image | flash_fixes ×1 | 178,720 ch over tol 11 (max Δ 115) |  | [report](from_shumway/acid/acid-large.md) |
| `from_shumway/acid/acid-text` | image | image | flash_fixes ×1 | 18,522 ch over tol 0 (max Δ 255) |  | [report](from_shumway/acid/acid-text.md) |
| `from_shumway/acid/acid-text-6` | image | image | flash_fixes ×1 | 13,110 ch over tol 0 (max Δ 255) |  | [report](from_shumway/acid/acid-text-6.md) |
| `from_shumway/acid/acid-text-escape` | image | image | flash_fixes ×1 | 13,844 ch over tol 0 (max Δ 255) |  | [report](from_shumway/acid/acid-text-escape.md) |
| `from_shumway/acid/acid-text-x` | image | image | flash_fixes ×1 | 21,534 ch over tol 0 (max Δ 255) |  | [report](from_shumway/acid/acid-text-x.md) |
| `from_shumway/captions` | image/toml | host-dependent or trivial (device text: Flash's picture on a Linux host with free fonts, which `test.toml` names) | flash_fixes ×2 | 6,834 ch over tol 3 (max Δ 255); test.toml +7 / −1 lines |  | [report](from_shumway/captions.md) |
| `from_shumway/doubleAndRegister` | image | image | flash_fixes ×1 | 772 ch over tol 0 (max Δ 255) |  | [report](from_shumway/doubleAndRegister.md) |
| `from_shumway/flash_net_SharedObject` | trace | strong | flash_fixes ×1 | +1 / −1 lines | none found; possibly related: [PR #12081](https://github.com/ruffle-rs/ruffle/pull/12081) | [report](from_shumway/flash_net_SharedObject.md) |
| `from_shumway/flash_text_TextField` | image/toml | host-dependent or trivial (device text: the picture is Flash's on a Linux host with free fonts, which `test.toml` names (SIL OFL 1.1); the trace golden is unchanged) | flash_fixes ×2 | test.toml +7 / −2 lines; 639 ch over tol 3 (max Δ 15) |  | [report](from_shumway/flash_text_TextField.md) |
| `from_shumway/gradient` | image | image | flash_fixes ×1 | 15,897 ch over tol 3 (max Δ 9) |  | [report](from_shumway/gradient.md) |
| `from_shumway/gradientTransform` | image | image | flash_fixes ×1 | 9 ch over tol 3 (max Δ 15) |  | [report](from_shumway/gradientTransform.md) |
| `from_shumway/hardwrap` | image/toml | host-dependent or trivial (device text: Flash's picture on a Linux host with free fonts, which `test.toml` names) | flash_fixes ×2 | 3,891 ch over tol 3 (max Δ 255); test.toml +10 / −1 lines |  | [report](from_shumway/hardwrap.md) |
| `from_shumway/invalidClipDepth` | image | image | flash_fixes ×1 | 1,800 ch over tol 0 (max Δ 1) |  | [report](from_shumway/invalidClipDepth.md) |
| `from_shumway/stylesheet` | image/toml | host-dependent or trivial (device text: Flash's picture on a Linux host with free fonts, which `test.toml` names) | flash_fixes ×2 | 3,345 ch over tol 5 (max Δ 255); test.toml +10 / −1 lines |  | [report](from_shumway/stylesheet.md) |
| `from_shumway/timeline/nav/clipDepth` | config | host-dependent or trivial (harness config: `num_ticks` 3 cuts a 4-tick golden) | flash_fixes ×1 | test.toml +1 / −1 lines | already tracked: [#12142](https://github.com/ruffle-rs/ruffle/issues/12142) | [report](from_shumway/timeline/nav/clipDepth.md) |
| `mixed_avm/avm2_loads_avm1` | trace | known upstream | flash_fixes ×1 | +5 / −5 lines | known upstream: [its test.toml](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/mixed_avm/avm2_loads_avm1/test.toml) | [report](mixed_avm/avm2_loads_avm1.md) |
| `text/auto_size/height` | image | image | flash_fixes ×1 | 7,797 ch over tol 0 (max Δ 255) |  | [report](text/auto_size/height.md) |
| `text/auto_size/return` | image | image | flash_fixes ×1 | 8,043 ch over tol 0 (max Δ 255) |  | [report](text/auto_size/return.md) |
| `text/auto_size/width` | image | image | flash_fixes ×1 | 15,642 ch over tol 0 (max Δ 255) |  | [report](text/auto_size/width.md) |
| `text/style_changes_in_html` | image | image | flash_fixes ×1 | 24,446 ch over tol 0 (max Δ 103) |  | [report](text/style_changes_in_html.md) |
| `visual/avm2_button_scroll_rect` | image | image | flash_fixes ×1 | 54 ch over tol 0 (max Δ 255) |  | [report](visual/avm2_button_scroll_rect.md) |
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
| `visual/cache_as_bitmap/color_transform` | image | image | flash_fixes ×1 | 364,500 ch over tol 0 (max Δ 1) |  | [report](visual/cache_as_bitmap/color_transform.md) |
| `visual/cache_as_bitmap/morph` | image | image | flash_fixes ×1 | 2,832 ch over tol 0 (max Δ 1) |  | [report](visual/cache_as_bitmap/morph.md) |
| `visual/cache_as_bitmap/nested_rotation` | image | image | flash_fixes ×1 | 387 ch over tol 0 (max Δ 204) |  | [report](visual/cache_as_bitmap/nested_rotation.md) |
| `visual/definefont4` | image | image | flash_fixes ×1 | 18,993 ch over tol 1 (max Δ 255) |  | [report](visual/definefont4.md) |
| `visual/drawing_api/cursor` | image | image | flash_fixes ×1 | 798 ch over tol 0 (max Δ 255) |  | [report](visual/drawing_api/cursor.md) |
| `visual/drawing_api/drawing_order` | image | image | flash_fixes ×1 | 11,831 ch over tol 0 (max Δ 255) |  | [report](visual/drawing_api/drawing_order.md) |
| `visual/drawing_api/gradient_focal_point` | image | image | flash_fixes ×1 | 28,805 ch over tol 13 (max Δ 232) |  | [report](visual/drawing_api/gradient_focal_point.md) |
| `visual/filters/bevel` | image | image | flash_fixes ×1 | 116,897 ch over tol 3 (max Δ 254) |  | [report](visual/filters/bevel.md) |
| `visual/filters/bevel_full` | image | image | flash_fixes ×1 | 110,141 ch over tol 4 (max Δ 254) |  | [report](visual/filters/bevel_full.md) |
| `visual/filters/bevel_inner` | image | image | flash_fixes ×1 | 73,381 ch over tol 4 (max Δ 254) |  | [report](visual/filters/bevel_inner.md) |
| `visual/filters/bevel_outer` | image | image | flash_fixes ×1 | 126,477 ch over tol 3 (max Δ 255) |  | [report](visual/filters/bevel_outer.md) |
| `visual/filters/blur_pass_scaling` | image | image | flash_fixes ×1 | 0 ch over tol 3 (max Δ 2) |  | [report](visual/filters/blur_pass_scaling.md) |
| `visual/filters/blur_quality` | image | image | flash_fixes ×1 | 205,332 ch over tol 6 (max Δ 9) |  | [report](visual/filters/blur_quality.md) |
| `visual/filters/blur_scales_with_screen` | image | image | flash_fixes ×1 | 59,192 ch over tol 2 (max Δ 30) |  | [report](visual/filters/blur_scales_with_screen.md) |
| `visual/filters/blur_size_grows` | image | image | flash_fixes ×1 | 99,011 ch over tol 3 (max Δ 230) |  | [report](visual/filters/blur_size_grows.md) |
| `visual/filters/color_matrix` | image | image | flash_fixes ×1 | 16,717 ch over tol 0 (max Δ 255) |  | [report](visual/filters/color_matrix.md) |
| `visual/filters/displacement_map` | image | image | flash_fixes ×1 | 38,375 ch over tol 20 (max Δ 254) |  | [report](visual/filters/displacement_map.md) |
| `visual/filters/displacement_map_scales_with_screen` | image | image | flash_fixes ×1 | 2,609 ch over tol 4 (max Δ 255) |  | [report](visual/filters/displacement_map_scales_with_screen.md) |
| `visual/filters/displacement_map_through_filters` | image | image | flash_fixes ×1 | 0 ch over tol 4 (max Δ 2) |  | [report](visual/filters/displacement_map_through_filters.md) |
| `visual/filters/drop_shadow` | image | image | flash_fixes ×1 | 49,187 ch over tol 2 (max Δ 255) |  | [report](visual/filters/drop_shadow.md) |
| `visual/filters/drop_shadow_angles` | image | image | flash_fixes ×1 | 68,725 ch over tol 2 (max Δ 255) |  | [report](visual/filters/drop_shadow_angles.md) |
| `visual/filters/drop_shadow_scales_with_screen` | image | image | flash_fixes ×1 | 1,200 ch over tol 2 (max Δ 255) |  | [report](visual/filters/drop_shadow_scales_with_screen.md) |
| `visual/filters/glow` | image | image | flash_fixes ×1 | 31,905 ch over tol 2 (max Δ 255) |  | [report](visual/filters/glow.md) |
| `visual/filters/glow_pass_scaling` | image | image | flash_fixes ×1 | 0 ch over tol 100 (max Δ 100) |  | [report](visual/filters/glow_pass_scaling.md) |
| `visual/filters/glow_with_alpha_strength` | image | image | flash_fixes ×1 | 67,343 ch over tol 4 (max Δ 254) |  | [report](visual/filters/glow_with_alpha_strength.md) |
| `visual/filters/glow_without_composite_source` | image | image | flash_fixes ×1 | 30,907 ch over tol 3 (max Δ 255) |  | [report](visual/filters/glow_without_composite_source.md) |
| `visual/fonts/device-font` | image/toml | host-dependent or trivial (device text: Flash's picture on a Linux host with free fonts, which `test.toml` names) | flash_fixes ×2 | 10,611 ch over tol 0 (max Δ 255); test.toml +7 / −0 lines |  | [report](visual/fonts/device-font.md) |
| `visual/fonts/duplicate_font` | image | image | flash_fixes ×1 | 8,070 ch over tol 0 (max Δ 255) |  | [report](visual/fonts/duplicate_font.md) |
| `visual/fonts/font_lookup_as3` | image/toml | host-dependent or trivial (device text: Flash's picture on a Linux host with free fonts, which `test.toml` names) | flash_fixes ×2 | 65,163 ch over tol 1 (max Δ 255); test.toml +53 / −2 lines |  | [report](visual/fonts/font_lookup_as3.md) |
| `visual/fonts/glyph` | image | image | flash_fixes ×1 | 1,656 ch over tol 0 (max Δ 255) |  | [report](visual/fonts/glyph.md) |
| `visual/opaque_background` | image | image | flash_fixes ×1 | 6,248 ch over tol 1 (max Δ 255) |  | [report](visual/opaque_background.md) |
| `visual/simple_shapes/gradients/focal_radial` | image | image | flash_fixes ×1 | 10,366 ch over tol 13 (max Δ 204) |  | [report](visual/simple_shapes/gradients/focal_radial.md) |
| `visual/simple_shapes/gradients/gradients` | image | image | flash_fixes ×1 | 6,959 ch over tol 1 (max Δ 255) |  | [report](visual/simple_shapes/gradients/gradients.md) |
| `visual/simple_shapes/gradients/radial` | image | image | flash_fixes ×1 | 67,449 ch over tol 1 (max Δ 255) |  | [report](visual/simple_shapes/gradients/radial.md) |
| `visual/simple_shapes/gradients/reflect` | image | image | flash_fixes ×1 | 644,343 ch over tol 1 (max Δ 255) |  | [report](visual/simple_shapes/gradients/reflect.md) |
| `visual/simple_shapes/gradients/repeat` | image | image | flash_fixes ×1 | 649,083 ch over tol 1 (max Δ 255) |  | [report](visual/simple_shapes/gradients/repeat.md) |
| `visual/simple_shapes/heavy_tesselation` | image | image | flash_fixes ×1 | 69,352 ch over tol 0 (max Δ 155) |  | [report](visual/simple_shapes/heavy_tesselation.md) |
| `visual/simple_shapes/layers` | image | image | flash_fixes ×1 | 1,759 ch over tol 0 (max Δ 255) |  | [report](visual/simple_shapes/layers.md) |
| `visual/simple_shapes/masks` | image | image | flash_fixes ×1 | 4,119 ch over tol 0 (max Δ 255) |  | [report](visual/simple_shapes/masks.md) |
| `visual/simple_shapes/masks_equal_clipdepth` | image | image | flash_fixes ×1 | 4,119 ch over tol 0 (max Δ 255) |  | [report](visual/simple_shapes/masks_equal_clipdepth.md) |
| `visual/simple_shapes/overlaps` | image | image | flash_fixes ×1 | 1,795 ch over tol 0 (max Δ 255) |  | [report](visual/simple_shapes/overlaps.md) |
| `visual/simple_shapes/scroll_rect_mask` | image | image | flash_fixes ×1 | 11,612 ch over tol 0 (max Δ 255) |  | [report](visual/simple_shapes/scroll_rect_mask.md) |
| `visual/simple_shapes/strokes/scale` | image | image | flash_fixes ×1 | 10,767 ch over tol 5 (max Δ 192) |  | [report](visual/simple_shapes/strokes/scale.md) |
| `visual/simple_shapes/text_field_mask` | image | image | flash_fixes ×1 | 2,378 ch over tol 0 (max Δ 255) |  | [report](visual/simple_shapes/text_field_mask.md) |
| `from_shumway/acid/acid-color-0` | image | image | no swap | 26,477 ch over tol 3 (max Δ 255); no swap |  | [report](from_shumway/acid/acid-color-0.md) |
| `visual/drawing_api/fills_and_lines` | image | image | no swap | 36,155 ch over tol 2 (max Δ 255); no swap |  | [report](visual/drawing_api/fills_and_lines.md) |
| `visual/video/colorconversion/h263` | image | image | no swap | 563,018 ch over tol 0 (max Δ 8); no swap |  | [report](visual/video/colorconversion/h263.md) |
| `avm2/bom` | nondeterministic | host-dependent or trivial (FP32 `for-in` order is nondeterministic) | not reproducible | FP32 for-in order is nondeterministic; golden = one order |  | [report](avm2/bom.md) |
| `avm2/loader_load` | nondeterministic | host-dependent or trivial (FP32 `for-in` order is nondeterministic) | not reproducible | FP32 for-in order is nondeterministic; golden = one order |  | [report](avm2/loader_load.md) |

## Every `flash_fixes` entry

All 216 [`fixes.json`](../flash_fixes/fixes.json) entries, in manifest order, with their report.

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
| 52 | `visual/cache_as_bitmap/nested_rotation` | `output.expected.png` | image | 2026-11-25 | [report](visual/cache_as_bitmap/nested_rotation.md) |
| 53 | `visual/drawing_api/gradient_focal_point` | `output.expected.png` | image | 2026-11-25 | [report](visual/drawing_api/gradient_focal_point.md) |
| 54 | `visual/filters/color_matrix` | `output.expected.png` | image | 2026-11-25 | [report](visual/filters/color_matrix.md) |
| 55 | `visual/fonts/glyph` | `output.expected.png` | image | 2026-11-25 | [report](visual/fonts/glyph.md) |
| 56 | `visual/simple_shapes/gradients/focal_radial` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/gradients/focal_radial.md) |
| 57 | `visual/simple_shapes/layers` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/layers.md) |
| 58 | `visual/simple_shapes/gradients/gradients` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/gradients/gradients.md) |
| 59 | `visual/simple_shapes/gradients/reflect` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/gradients/reflect.md) |
| 60 | `visual/simple_shapes/gradients/repeat` | `output.expected.png` | image | 2026-11-25 | [report](visual/simple_shapes/gradients/repeat.md) |
| 61 | `visual/opaque_background` | `output.expected.png` | image | 2026-11-25 | [report](visual/opaque_background.md) |
| 62 | `from_shumway/invalidClipDepth` | `output.expected.png` | image | 2026-11-26 | [report](from_shumway/invalidClipDepth.md) |
| 63 | `from_shumway/acid/acid-filter` | `output.expected.png` | image | 2026-11-26 | [report](from_shumway/acid/acid-filter.md) |
| 64 | `avm2/dependent_strings` | `output.txt` | trace | 2026-11-26 | [report](avm2/dependent_strings.md) |
| 65 | `visual/simple_shapes/text_field_mask` | `output.expected.png` | image | 2026-11-26 | [report](visual/simple_shapes/text_field_mask.md) |
| 66 | `from_shumway/gradientTransform` | `output.expected.png` | image | 2026-11-26 | [report](from_shumway/gradientTransform.md) |
| 67 | `from_avmplus/ecma3/Date/e15_9_5_22_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_22_1.md) |
| 68 | `from_avmplus/ecma3/Date/e15_9_5_28_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_28_1.md) |
| 69 | `from_avmplus/ecma3/Date/e15_9_5_29_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_29_1.md) |
| 70 | `from_avmplus/ecma3/Date/e15_9_5_35_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_35_1.md) |
| 71 | `from_avmplus/ecma3/Date/e15_9_5_10_10` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_10_10.md) |
| 72 | `from_avmplus/ecma3/Date/e15_9_5_10_11` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_10_11.md) |
| 73 | `from_avmplus/ecma3/Date/e15_9_5_10` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_10.md) |
| 74 | `from_avmplus/ecma3/Date/e15_9_5_11` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_11.md) |
| 75 | `from_avmplus/ecma3/Date/e15_9_5_12` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_12.md) |
| 76 | `from_avmplus/ecma3/Date/e15_9_5_13` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_13.md) |
| 77 | `from_avmplus/ecma3/Date/e15_9_5_15_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_15_1.md) |
| 78 | `from_avmplus/ecma3/Date/e15_9_5_17_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_17_1.md) |
| 79 | `from_avmplus/ecma3/Date/e15_9_5_10_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_10_1.md) |
| 80 | `from_avmplus/ecma3/Date/e15_9_5_12_1` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_12_1.md) |
| 81 | `from_avmplus/ecma3/Date/e15_9_5_4` | `test.toml` | toml | 2026-11-26 | [report](from_avmplus/ecma3/Date/e15_9_5_4.md) |
| 82 | `avm2/try_catch_typed` | `output.txt` | trace | 2026-11-26 | [report](avm2/try_catch_typed.md) |
| 83 | `avm2/slot_holes_fail` | `output.txt` | trace | 2026-11-26 | [report](avm2/slot_holes_fail.md) |
| 84 | `avm2/slot_id_exceeds_trait_count` | `output.txt` | trace | 2026-11-26 | [report](avm2/slot_id_exceeds_trait_count.md) |
| 85 | `from_shumway/acid/acid-color` | `output.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-color.md) |
| 86 | `from_shumway/acid/acid-color` | `frame1.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-color.md) |
| 87 | `from_shumway/acid/acid-gradient-1` | `output.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-gradient-1.md) |
| 88 | `visual/drawing_api/drawing_order` | `output.expected.png` | image | 2026-11-27 | [report](visual/drawing_api/drawing_order.md) |
| 89 | `visual/drawing_api/cursor` | `output.expected.png` | image | 2026-11-27 | [report](visual/drawing_api/cursor.md) |
| 90 | `from_shumway/acid/acid-large` | `output.expected.png` | image | 2026-11-27 | [report](from_shumway/acid/acid-large.md) |
| 91 | `from_shumway/timeline/nav/clipDepth` | `test.toml` | toml | 2026-11-27 | [report](from_shumway/timeline/nav/clipDepth.md) |
| 92 | `avm2/swf_9_goto_in_construct_frame` | `output.txt` | trace | 2026-11-27 | [report](avm2/swf_9_goto_in_construct_frame.md) |
| 93 | `visual/simple_shapes/overlaps` | `output.expected.png` | image | 2026-11-27 | [report](visual/simple_shapes/overlaps.md) |
| 94 | `visual/simple_shapes/heavy_tesselation` | `output.expected.png` | image | 2026-11-27 | [report](visual/simple_shapes/heavy_tesselation.md) |
| 95 | `avm1/global_instance_decls` | `test.toml` | toml | 2026-11-27 | [report](avm1/global_instance_decls.md) |
| 96 | `from_gnash/misc-ming.all/action_order/ActionOrderTest3` | `test.toml` | toml | 2026-12-23 | [report](from_gnash/misc-ming.all/action_order/ActionOrderTest3.md) |
| 97 | `from_gnash/misc-ming.all/action_order/ActionOrderTest4` | `test.toml` | toml | 2026-12-23 | [report](from_gnash/misc-ming.all/action_order/ActionOrderTest4.md) |
| 98 | `from_gnash/misc-ming.all/register_class/RegisterClassTest4` | `test.toml` | toml | 2026-12-23 | [report](from_gnash/misc-ming.all/register_class/RegisterClassTest4.md) |
| 99 | `from_gnash/misc-ming.all/action_order/PlaceAndRemove` | `test.toml` | toml | 2026-12-23 | [report](from_gnash/misc-ming.all/action_order/PlaceAndRemove.md) |
| 100 | `visual/filters/blur_quality` | `output.expected.png` | image | 2026-12-23 | [report](visual/filters/blur_quality.md) |
| 101 | `avm2/symbol_class_conflict` | `output.expected.png` | image | 2026-12-23 | [report](avm2/symbol_class_conflict.md) |
| 102 | `avm1/form_loader_encoding_2` | `output.txt` | trace | 2026-12-23 | [report](avm1/form_loader_encoding_2.md) |
| 103 | `from_shumway/acid/acid-bitmap-fill` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/acid/acid-bitmap-fill.md) |
| 104 | `from_shumway/acid/acid-bitmap-fill` | `test.toml` | toml | 2026-12-24 | [report](from_shumway/acid/acid-bitmap-fill.md) |
| 105 | `from_shumway/doubleAndRegister` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/doubleAndRegister.md) |
| 106 | `from_shumway/MaskTest` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/MaskTest.md) |
| 107 | `from_shumway/acid/acid-gradient-2` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/acid/acid-gradient-2.md) |
| 108 | `from_shumway/acid/acid-blend` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/acid/acid-blend.md) |
| 109 | `avm2/displayobject_opaque_background` | `output.expected.png` | image | 2026-12-24 | [report](avm2/displayobject_opaque_background.md) |
| 110 | `visual/simple_shapes/masks` | `output.expected.png` | image | 2026-12-24 | [report](visual/simple_shapes/masks.md) |
| 111 | `visual/simple_shapes/masks_equal_clipdepth` | `output.expected.png` | image | 2026-12-24 | [report](visual/simple_shapes/masks_equal_clipdepth.md) |
| 112 | `from_gnash/actionscript.all/Camera-v6` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Camera-v6.md) |
| 113 | `from_gnash/actionscript.all/Camera-v7` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Camera-v7.md) |
| 114 | `from_gnash/actionscript.all/Camera-v8` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Camera-v8.md) |
| 115 | `from_gnash/actionscript.all/Microphone-v6` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Microphone-v6.md) |
| 116 | `from_gnash/actionscript.all/Microphone-v7` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Microphone-v7.md) |
| 117 | `from_gnash/actionscript.all/Microphone-v8` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Microphone-v8.md) |
| 118 | `from_gnash/actionscript.all/Math-v5` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Math-v5.md) |
| 119 | `from_gnash/actionscript.all/Math-v6` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Math-v6.md) |
| 120 | `from_gnash/actionscript.all/Math-v7` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Math-v7.md) |
| 121 | `from_gnash/actionscript.all/Math-v8` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Math-v8.md) |
| 122 | `from_gnash/actionscript.all/ASnative-v5` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/ASnative-v5.md) |
| 123 | `from_gnash/actionscript.all/ASnative-v6` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/ASnative-v6.md) |
| 124 | `from_gnash/actionscript.all/ASnative-v7` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/ASnative-v7.md) |
| 125 | `from_gnash/actionscript.all/ASnative-v8` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/ASnative-v8.md) |
| 126 | `from_avmplus/as3/Types/Number/cos` | `output.txt` | trace | 2026-12-24 | [report](from_avmplus/as3/Types/Number/cos.md) |
| 127 | `avm2/error_1034_debug_string` | `test.toml` | toml | 2026-12-24 | [report](avm2/error_1034_debug_string.md) |
| 128 | `avm2/soundchannel_soundcomplete` | `test.toml` | toml | 2026-12-24 | [report](avm2/soundchannel_soundcomplete.md) |
| 129 | `from_shumway/flash_net_SharedObject` | `output.txt` | trace | 2026-12-24 | [report](from_shumway/flash_net_SharedObject.md) |
| 130 | `from_gnash/actionscript.all/Date-v5` | `test.toml` | toml | 2026-12-24 | [report](from_gnash/actionscript.all/Date-v5.md) |
| 131 | `from_gnash/actionscript.all/Date-v6` | `test.toml` | toml | 2026-12-24 | [report](from_gnash/actionscript.all/Date-v6.md) |
| 132 | `from_gnash/actionscript.all/Date-v7` | `test.toml` | toml | 2026-12-24 | [report](from_gnash/actionscript.all/Date-v7.md) |
| 133 | `from_gnash/actionscript.all/Date-v8` | `test.toml` | toml | 2026-12-24 | [report](from_gnash/actionscript.all/Date-v8.md) |
| 134 | `from_gnash/misc-ming.all/NetStream-SquareTest` | `test.toml` | toml | 2026-12-24 | [report](from_gnash/misc-ming.all/NetStream-SquareTest.md) |
| 135 | `from_gnash/misc-ming.all/NetStream-SquareTest` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/misc-ming.all/NetStream-SquareTest.md) |
| 136 | `avm2/array_sort_swf10_32bit` | `test.toml` | toml | 2026-12-24 | [report](avm2/array_sort_swf10_32bit.md) |
| 137 | `avm2/blend_transform` | `output.expected.png` | image | 2026-12-24 | [report](avm2/blend_transform.md) |
| 138 | `from_gnash/actionscript.all/Stage-v6` | `output.fp32.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Stage-v6.md) |
| 139 | `from_gnash/actionscript.all/Stage-v6` | `test.toml` | toml | 2026-12-24 | [report](from_gnash/actionscript.all/Stage-v6.md) |
| 140 | `from_gnash/actionscript.all/Stage-v7` | `output.fp32.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Stage-v7.md) |
| 141 | `from_gnash/actionscript.all/Stage-v7` | `test.toml` | toml | 2026-12-24 | [report](from_gnash/actionscript.all/Stage-v7.md) |
| 142 | `from_gnash/actionscript.all/Stage-v8` | `output.fp32.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/Stage-v8.md) |
| 143 | `from_gnash/actionscript.all/Stage-v8` | `test.toml` | toml | 2026-12-24 | [report](from_gnash/actionscript.all/Stage-v8.md) |
| 144 | `from_gnash/actionscript.all/getvariable-v6` | `output.fp10.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/getvariable-v6.md) |
| 145 | `from_gnash/actionscript.all/getvariable-v7` | `output.fp10.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/getvariable-v7.md) |
| 146 | `from_gnash/actionscript.all/getvariable-v8` | `output.fp10.txt` | trace | 2026-12-24 | [report](from_gnash/actionscript.all/getvariable-v8.md) |
| 147 | `from_gnash/misc-ming.all/path_format_test` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/misc-ming.all/path_format_test.md) |
| 148 | `avm1/asnative_instrument` | `output.txt` | trace | 2026-12-24 | [report](avm1/asnative_instrument.md) |
| 149 | `mixed_avm/avm2_loads_avm1` | `output.txt` | trace | 2026-12-24 | [report](mixed_avm/avm2_loads_avm1.md) |
| 150 | `visual/filters/glow_pass_scaling` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/glow_pass_scaling.md) |
| 151 | `visual/filters/displacement_map_through_filters` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/displacement_map_through_filters.md) |
| 152 | `visual/filters/blur_pass_scaling` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/blur_pass_scaling.md) |
| 153 | `visual/filters/bevel` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/bevel.md) |
| 154 | `visual/filters/bevel_full` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/bevel_full.md) |
| 155 | `visual/filters/bevel_inner` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/bevel_inner.md) |
| 156 | `visual/filters/bevel_outer` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/bevel_outer.md) |
| 157 | `visual/filters/glow` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/glow.md) |
| 158 | `visual/filters/glow_with_alpha_strength` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/glow_with_alpha_strength.md) |
| 159 | `visual/filters/glow_without_composite_source` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/glow_without_composite_source.md) |
| 160 | `visual/filters/drop_shadow` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/drop_shadow.md) |
| 161 | `visual/filters/drop_shadow_angles` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/drop_shadow_angles.md) |
| 162 | `visual/filters/displacement_map` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/displacement_map.md) |
| 163 | `visual/filters/blur_size_grows` | `output.expected.png` | image | 2026-12-24 | [report](visual/filters/blur_size_grows.md) |
| 164 | `avm2/bitmapdata_applyfilter_blur` | `output.expected.png` | image | 2026-12-24 | [report](avm2/bitmapdata_applyfilter_blur.md) |
| 165 | `from_shumway/gradient` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/gradient.md) |
| 166 | `from_shumway/acid/acid-gradient-0` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/acid/acid-gradient-0.md) |
| 167 | `avm1/movieclip_line_gradient_style` | `output.expected.png` | image | 2026-12-24 | [report](avm1/movieclip_line_gradient_style.md) |
| 168 | `avm1/movieclip_begin_gradient_fill` | `output.expected.png` | image | 2026-12-24 | [report](avm1/movieclip_begin_gradient_fill.md) |
| 169 | `visual/simple_shapes/gradients/radial` | `output.expected.png` | image | 2026-12-24 | [report](visual/simple_shapes/gradients/radial.md) |
| 170 | `from_shumway/acid/acid-gradient` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/acid/acid-gradient.md) |
| 171 | `from_gnash/misc-ming.all/GradientFillTest` | `output.fp10.txt` | trace | 2026-12-24 | [report](from_gnash/misc-ming.all/GradientFillTest.md) |
| 172 | `avm1/global_proto_decls_delete` | `output.txt` | trace | 2026-12-24 | [report](avm1/global_proto_decls_delete.md) |
| 173 | `avm1/get_variable_in_scope` | `output.txt` | trace | 2026-12-24 | [report](avm1/get_variable_in_scope.md) |
| 174 | `from_gnash/misc-ming.all/loading/loadMovieTest` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/misc-ming.all/loading/loadMovieTest.md) |
| 175 | `from_gnash/misc-ming.all/ButtonEventsTest` | `output.txt` | trace | 2026-12-24 | [report](from_gnash/misc-ming.all/ButtonEventsTest.md) |
| 176 | `from_shumway/acid/acid-bitmap-draw_quality_low` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/acid/acid-bitmap-draw_quality_low.md) |
| 177 | `text/auto_size/width` | `output.expected.png` | image | 2026-12-24 | [report](text/auto_size/width.md) |
| 178 | `text/auto_size/height` | `output.expected.png` | image | 2026-12-24 | [report](text/auto_size/height.md) |
| 179 | `text/auto_size/return` | `output.expected.png` | image | 2026-12-24 | [report](text/auto_size/return.md) |
| 180 | `from_shumway/acid/acid-text-6` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/acid/acid-text-6.md) |
| 181 | `from_shumway/acid/acid-text-x` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/acid/acid-text-x.md) |
| 182 | `visual/simple_shapes/scroll_rect_mask` | `output.expected.png` | image | 2026-12-24 | [report](visual/simple_shapes/scroll_rect_mask.md) |
| 183 | `visual/avm2_button_scroll_rect` | `output.expected.png` | image | 2026-12-24 | [report](visual/avm2_button_scroll_rect.md) |
| 184 | `from_shumway/acid/acid-text-escape` | `output.expected.png` | image | 2026-12-24 | [report](from_shumway/acid/acid-text-escape.md) |
| 185 | `avm1/file_reference_list_browse_cancel` | `output.txt` | trace | 2026-12-24 | [report](avm1/file_reference_list_browse_cancel.md) |
| 186 | `avm1/file_reference_list_browse_select` | `output.txt` | trace | 2026-12-24 | [report](avm1/file_reference_list_browse_select.md) |
| 187 | `avm2/sprite_dropTarget` | `output.txt` | trace | 2026-12-24 | [report](avm2/sprite_dropTarget.md) |
| 188 | `from_shumway/flash_text_TextField` | `test.toml` | toml | 2026-12-24 | [report](from_shumway/flash_text_TextField.md) |
| 189 | `avm1/bitmapdata_applyfilter_colormatrix` | `output.expected.png` | image | 2026-12-25 | [report](avm1/bitmapdata_applyfilter_colormatrix.md) |
| 190 | `text/style_changes_in_html` | `output.expected.png` | image | 2026-12-25 | [report](text/style_changes_in_html.md) |
| 191 | `visual/cache_as_bitmap/morph` | `output.expected.png` | image | 2026-12-25 | [report](visual/cache_as_bitmap/morph.md) |
| 192 | `visual/fonts/device-font` | `output.expected.png` | image | 2026-12-25 | [report](visual/fonts/device-font.md) |
| 193 | `visual/fonts/device-font` | `test.toml` | toml | 2026-12-25 | [report](visual/fonts/device-font.md) |
| 194 | `from_shumway/flash_text_TextField` | `output.expected.png` | image | 2026-12-25 | [report](from_shumway/flash_text_TextField.md) |
| 195 | `from_shumway/stylesheet` | `output.expected.png` | image | 2026-12-25 | [report](from_shumway/stylesheet.md) |
| 196 | `from_shumway/stylesheet` | `test.toml` | toml | 2026-12-25 | [report](from_shumway/stylesheet.md) |
| 197 | `from_shumway/captions` | `output.expected.png` | image | 2026-12-25 | [report](from_shumway/captions.md) |
| 198 | `from_shumway/captions` | `test.toml` | toml | 2026-12-25 | [report](from_shumway/captions.md) |
| 199 | `from_shumway/hardwrap` | `output.expected.png` | image | 2026-12-25 | [report](from_shumway/hardwrap.md) |
| 200 | `from_shumway/hardwrap` | `test.toml` | toml | 2026-12-25 | [report](from_shumway/hardwrap.md) |
| 201 | `from_shumway/MaskTest-2` | `output.expected.png` | image | 2026-12-25 | [report](from_shumway/MaskTest-2.md) |
| 202 | `from_shumway/MaskTest-2` | `test.toml` | toml | 2026-12-25 | [report](from_shumway/MaskTest-2.md) |
| 203 | `visual/fonts/font_lookup_as3` | `output.expected.png` | image | 2026-12-25 | [report](visual/fonts/font_lookup_as3.md) |
| 204 | `visual/fonts/font_lookup_as3` | `test.toml` | toml | 2026-12-25 | [report](visual/fonts/font_lookup_as3.md) |
| 205 | `visual/filters/drop_shadow_scales_with_screen` | `output.expected.png` | image | 2026-12-25 | [report](visual/filters/drop_shadow_scales_with_screen.md) |
| 206 | `visual/filters/displacement_map_scales_with_screen` | `output.expected.png` | image | 2026-12-25 | [report](visual/filters/displacement_map_scales_with_screen.md) |
| 207 | `avm2/loader_events` | `output.expected.png` | image | 2026-12-25 | [report](avm2/loader_events.md) |
| 208 | `from_gnash/actionscript.all/argstest-v6` | `output.fp32.txt` | trace | 2026-12-25 | [report](from_gnash/actionscript.all/argstest-v6.md) |
| 209 | `from_gnash/actionscript.all/argstest-v7` | `output.fp32.txt` | trace | 2026-12-25 | [report](from_gnash/actionscript.all/argstest-v7.md) |
| 210 | `from_gnash/misc-ming.all/KeyEventOrder` | `input.json` | input | 2026-12-25 | [report](from_gnash/misc-ming.all/KeyEventOrder.md) |
| 211 | `from_gnash/misc-ming.all/DefineTextTest` | `input.json` | input | 2026-12-25 | [report](from_gnash/misc-ming.all/DefineTextTest.md) |
| 212 | `visual/filters/blur_scales_with_screen` | `output.expected.png` | image | 2026-12-25 | [report](visual/filters/blur_scales_with_screen.md) |
| 213 | `visual/cache_as_bitmap/color_transform` | `output.expected.png` | image | 2026-12-25 | [report](visual/cache_as_bitmap/color_transform.md) |
| 214 | `from_shumway/acid/acid-text` | `output.expected.png` | image | 2026-12-25 | [report](from_shumway/acid/acid-text.md) |
| 215 | `from_shumway/acid/acid-chars` | `output.expected.png` | image | 2026-12-25 | [report](from_shumway/acid/acid-chars.md) |
| 216 | `visual/fonts/duplicate_font` | `output.expected.png` | image | 2026-12-25 | [report](visual/fonts/duplicate_font.md) |
