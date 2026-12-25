# Flash fixes: Ruffle goldens corrected to real Flash Player output

The upstream mirrors (`tests/swfs/avm1`, `avm2`, `from_*`, `visual`, …) are re-downloaded from Ruffle on every CI run
and are not git-tracked. Some of their goldens are not what Flash produces: Ruffle rendered them, or they come from a
host we can't reproduce. **The project matches Flash, not Ruffle** (user rulings 2026-09-29 and 2026-11-24). So when a
real Flash Player 32 capture proves a golden wrong, the corrected file is stored here and re-applied after every
download.

- **Where:** `flash_fixes/<suite>/<test>/<file>` + one manifest entry in `fixes.json`.
- **When:** `download_tests.sh` runs `apply_flash_fixes.py` at its end, for the categories it just downloaded. CI
  therefore applies the fixes on every run. Locally: `python3 ruffle-tests/apply_flash_fixes.py [--check]`.
- **What happens:** the downloaded original is kept next to the fixed file as `<file>.upstream`. `verify_output.py`
  never serves `.upstream` files as data.
- **Safety:** each entry records the sha256 of the upstream file it corrects. If upstream changes that file, the fix
  is NOT applied and the entry prints `STALE`; re-check the new golden against Flash. If upstream ships our fix byte
  for byte, it prints `UPSTREAMED`; delete the entry.

**`fp32_trace_provenance.json`** (not read by `apply_flash_fixes.py`): the verdicts of the s28 trace-provenance sweep
(2026-11-25), 315 rows saying whether FP32 prints each graded trace golden. It was imported verbatim from
`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance.md`. Its only reader is the FP32
column of [`../results/RUFFLE_COMPARISON.md`](../results/RUFFLE_COMPARISON.md), where a `fixes.json` entry applied on
the run takes precedence. When a new trace sweep supersedes s28, replace the file rather than merging into it.

## Rules for adding an entry

1. **The evidence is a real Flash Player 32 capture** (`tools/flash-oracle/`), never a Ruffle render and never our own
   output.
   - It must be reproducible: Linux == Windows, or the capture mode documented (AVM1 direct pinned; `--screen` for
     non-LAYER blends; quality as the test runs).
   - Archive the capture under `SWFRecompDocs/plans/…` and name it in `evidence`.
2. **Write the RvF entry** in `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md`, with test,
   evidence, pixel or line deltas, and the date. Every Ruffle≠Flash difference we find is documented there, whether or
   not it gets a fix here.
3. **Grade the move by name in the next CI run.** A swap changes what the row is graded against. A row can go
   pass → fail when it only ever matched Ruffle; that is the honest residual (Flash over Ruffle), not a regression.
4. **Fix only what Flash proves.** Platform- or host-dependent goldens (device fonts, ClearType text) stay as they
   are. Give them a disposition instead. Exception by ruling (the maintainer, 2026-12-24): the 15 rows of the s32
   host batch below, where Linux Flash without devices is the machine we imitate; and, by a second ruling (2026-12-25), the seven
   device-text rows and `argstest-v6`, `-v7` of the s33 batch.

An entry can also replace a test's `input.json` (`kind: "input"`, s33): for a golden that is Flash's while the input file is not the recording's. The file must be a
list of known events; if it is not, the entry prints `INVALID`, is not applied, and the script exits 1. Two rows use it, by a ruling for each. Tests:
`python3 ruffle-tests/test_apply_flash_fixes.py`.

## Entries

Every entry has an upstream report, a self-contained write-up for the Ruffle developers (test, Ruffle's golden, the
FP32 capture, the diff, the capture method): see the **[upstream reports index](../upstream-reports/README.md)**, which
also lists all `fixes.json` entries one by one. **After editing `fixes.json`, re-run `python3 scripts/generate_upstream_reports.py`:**
`python3 ruffle-tests/apply_flash_fixes.py --check` enforces the coverage (it exits 1 while an entry's test has no
report, a report outlives its entry, or the index counts disagree; no download needed), and the weekly full CI run
reports any drift from a fresh generation in its job summary. The table below groups entries by batch and is not exhaustive;
`fixes.json` is the source of truth.

| test | file | added | evidence | effect when added | report |
|---|---|---|---|---|---|
| `visual/simple_shapes/strokes/scale` | `output.expected.png` | 2026-11-24 | s27 golden-provenance r2 goal 4 (LNX == WIN == root) | fails either way; residual vs Flash 7797 px | [scale](../upstream-reports/visual/simple_shapes/strokes/scale.md) |
| `avm2/graphics_draw_path` | `output.expected.png` | 2026-11-24 | same (LNX == WIN; wrapper, AVM2 low quality) | fails either way; 387 px vs Flash | [graphics_draw_path](../upstream-reports/avm2/graphics_draw_path.md) |
| `avm2/bitmapdata_opaque` | `output.expected.png` | 2026-11-24 | same (LNX == WIN) | fails either way; 4 channels vs Flash at tol 0 | [bitmapdata_opaque](../upstream-reports/avm2/bitmapdata_opaque.md) |
| `avm2/blend_scroll` | `output.expected.png` | 2026-11-24 | same (LNX == WIN) | fails either way; 195 px vs Flash | [blend_scroll](../upstream-reports/avm2/blend_scroll.md) |
| `visual/definefont4` | `output.expected.png` | 2026-11-24 | same (LNX == WIN; embedded DefineFont4) | fails either way; we are closer to Flash (5325) than the old golden was (6331) | [definefont4](../upstream-reports/visual/definefont4.md) |
| `avm1/goto_rewind_movieclip_replace` | `output.txt` | 2026-11-25 | s28 trace-provenance (LNX pinned ×2 == no-pin == WIN) | expected `ruffle_matched` → pass (ours == FP32) | [goto_rewind_movieclip_replace](../upstream-reports/avm1/goto_rewind_movieclip_replace.md) |
| `avm1/movieclip_hittest_shapeflag` | `output.txt` | 2026-11-25 | same | stays `output_mismatch`; 9 lines vs Flash | [movieclip_hittest_shapeflag](../upstream-reports/avm1/movieclip_hittest_shapeflag.md) |
| `from_gnash/misc-ming.all/loop/simple_loop_test` | `frame{1,2,3,5,6,7}.expected.png` | 2026-11-25 | s28 snap-pixel-audit (draw, quality low, LNX == WIN) | 6 × fail → pass (ours == FP32, 0 channels) | [simple_loop_test](../upstream-reports/from_gnash/misc-ming.all/loop/simple_loop_test.md) |
| 33 quality=low image rows (28 tests: 6 avm2, `morph_test1` ×6, 14 `blend_modes`, `cache_as_bitmap/{drawing_api,nested_rotation}` (`drawing_api` since retired), `gradient_focal_point`, `color_matrix`, `fonts/glyph`, `gradients/focal_radial`, `simple_shapes/layers`) | `*.expected.png` | 2026-11-25 | s28 lowq-recapture: FP32 `--quality low` (LNX ×2 deterministic, WIN == LNX in tol; 4 non-LAYER blends from `--screen`) | **land only together with the w2-lowq-sample-point model.** Without it every row fails vs Flash; with it all fail except `focal_radial` (PASS). Report: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/lowq-recapture-report.md` §6 | [index](../upstream-reports/README.md) |
| `visual/simple_shapes/gradients/{gradients,reflect,repeat}`, `visual/opaque_background` | `output.expected.png` | 2026-11-25 | s28 lowq-corner-rule (same FP32 LOW captures; LNX == WIN exact) | **land with the lowq model** (`lowq-final.patch`). Ours vs Flash: master → model 5 874 → 3, 645 528 → 5 628, 649 083 → 5 628, 3 474 → 1 956 channels; all still fail (gradients by 3). Report: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/lowq-corner-rule-report.md` | [gradients](../upstream-reports/visual/simple_shapes/gradients/gradients.md), [reflect](../upstream-reports/visual/simple_shapes/gradients/reflect.md), [repeat](../upstream-reports/visual/simple_shapes/gradients/repeat.md), [opaque_background](../upstream-reports/visual/opaque_background.md) |
| `avm2/dependent_strings` | `output.txt` | 2026-11-26 | s28 trace-provenance `avm2__dependent_strings.r1.txt` (Linux == Windows) | mm → pass (no code). Added with `avm2/{loader_applicationDomain,swz}`, which were retired on 2026-11-29 (see §Retired entries) | [dependent_strings](../upstream-reports/avm2/dependent_strings.md) |
| `from_shumway/invalidClipDepth`, `from_shumway/acid/acid-filter` | `output.expected.png` | 2026-11-26 | s28 lowq-corner-rule LNX FP32 LOW + s29 coordinator WIN FP32 LOW (WIN == LNX exact) | invalidClipDepth expected fail → pass (ours == FP32); acid-filter stays fail (104 vs Flash) | [invalidClipDepth](../upstream-reports/from_shumway/invalidClipDepth.md), [acid-filter](../upstream-reports/from_shumway/acid/acid-filter.md) |
| `visual/simple_shapes/text_field_mask` | `output.expected.png` | 2026-11-26 | s29 coordinator FP32 LOW (LNX == WIN byte for byte; `SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w1-pixel-flash-gaps/`) | **land with w2-pixel-gaps-land prototype A** (LOW glyph pen → whole device px). Golden (Ruffle) is 2 378 ch from Flash. Ours vs Flash: master 2 404 → A 1 336 ch; fails either way | [text_field_mask](../upstream-reports/visual/simple_shapes/text_field_mask.md) |
| `from_shumway/gradientTransform` | `output.expected.png` | 2026-11-26 | same dir: FP32 LOW (LNX == WIN byte for byte); FP32 HIGH == upstream golden exactly | golden was Flash HIGH on a quality=low row. Ours vs Flash LOW: 3 ch over tol 3 (max 21), was 6 over vs the HIGH golden; fails either way | [gradientTransform](../upstream-reports/from_shumway/gradientTransform.md) |
| 15 `from_avmplus/ecma3/Date/e15_9_5_*` (`4`, `10`, `10_1`, `10_10`, `10_11`, `11`, `12`, `12_1`, `13`, `15_1`, `17_1`, `22_1`, `28_1`, `29_1`, `35_1`) | `test.toml` (`kind: "toml"`) | 2026-11-26 | s28 trace-provenance (goldens are FP32, US-Pacific host) + s29 coordinator Linux FP32 of `35_1` under `TZ=PST8PDT,M3.2.0,M11.1.0` == golden | adds `mock_timezone` (+ `mock_date_time` = printed capture instant). With s29 per-timestamp DST: 15 × `ruffle_matched` → pass (6 of them pass on `mock_date_time` alone) | [index](../upstream-reports/README.md) |
| `avm2/try_catch_typed` | `output.txt` | 2026-11-26 | s29 coordinator FP32 (`w1-local-oracles/w1-rm-avm2/try_catch_typed.fp32.txt`) | `[file:line]` suffixes; stays pass with the s29 debug-line info (fails without it) | [try_catch_typed](../upstream-reports/avm2/try_catch_typed.md) |
| `avm2/slot_holes_fail`, `avm2/slot_id_exceeds_trait_count` | `output.txt` | 2026-11-26 | s28 trace-provenance `avm2__slot_*.r1.txt` | empty golden → FP32 VerifyError #1107 (+ #1065); stay `ruffle_matched` (O3 not implemented) | [slot_holes_fail](../upstream-reports/avm2/slot_holes_fail.md), [slot_id_exceeds_trait_count](../upstream-reports/avm2/slot_id_exceeds_trait_count.md) |
| `from_shumway/acid/acid-large` | `output.expected.png` | 2026-11-27 | s29 coordinator pre-s30 FP32 LOW (LNX == WIN byte for byte; `SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/pre-launch-oracles/`) | stays fail; golden (Ruffle) 178 720 ch from Flash, ours 138 478 | [acid-large](../upstream-reports/from_shumway/acid/acid-large.md) |
| `visual/simple_shapes/overlaps` | `output.expected.png` | 2026-11-27 | s30 coordinator FP32 LOW (LNX == WIN 0 ch; same dir) | stays fail; golden (Ruffle) 1 795 ch from Flash, ours 1 091 (w2-lowq-land: 747) | [overlaps](../upstream-reports/visual/simple_shapes/overlaps.md) |
| `visual/simple_shapes/heavy_tesselation` | `output.expected.png` | 2026-11-27 | s30 coordinator FP32 LOW (WIN vs LNX 42 ch; `w1-local-oracles/w2-lowq-land/screen/`) | stays fail; golden (Ruffle) 69 352 ch from Flash, ours 44 486 | [heavy_tesselation](../upstream-reports/visual/simple_shapes/heavy_tesselation.md) |
| `avm1/global_instance_decls` | `test.toml` | 2026-11-27 | `mock_timezone` CEST: the FP32 golden's capture host TZ (pre-launch §6) | stays mismatch; fixes the one Date line (needs w2b-native-residues date.c) | [global_instance_decls](../upstream-reports/avm1/global_instance_decls.md) |
| `from_shumway/timeline/nav/clipDepth` | `test.toml` (`kind: "toml"`) | 2026-11-27 | s30 coordinator FP32 LNX direct 6 frames (`SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/w1-local-oracles/w1-rm-avm2/from_shumway_timeline_nav_clipDepth.f6.lnx.txt`) == the 8-line golden | `num_ticks` 3 → 4 (the golden covers frame 4's goto). **Land with s30 w2-rm-avm2-land** (getObjectsUnderPoint skips clip layers + their maskees): `ruffle_matched` → pass; without it the row stays rm/mismatch | [clipDepth](../upstream-reports/from_shumway/timeline/nav/clipDepth.md) |
| `avm2/swf_9_goto_in_construct_frame` | `output.txt` | 2026-11-27 | s30 coordinator FP32 LNX direct 6 frames ×2 (`…/w1-rm-avm2/avm2_swf_9_goto_in_construct_frame.f6{,r2}.lnx.txt`) | golden ended mid-tick (line 20 opens tick 3); fix = FP32 cut at the tick boundary after line 19. **Land with s30 w2-rm-avm2-land** (R2): `ruffle_matched` → pass | [swf_9_goto_in_construct_frame](../upstream-reports/avm2/swf_9_goto_in_construct_frame.md) |
| gnash `misc-ming.all`: `action_order/ActionOrderTest3`, `action_order/ActionOrderTest4`, `action_order/PlaceAndRemove`, `register_class/RegisterClassTest4` | `test.toml` (`kind: "toml"`) | 2026-12-23 | s31 coordinator FP32 LNX + WIN direct (`SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w1-local-oracles/w1-exec-order/`): each golden is an exact prefix of a longer run | `num_ticks` 30 → 10, 10, 192, 8. Rows pass with the s31 exec-order patch (`PlaceAndRemove` with any code; its `__fp9` variant stays failing) | [index](../upstream-reports/README.md) |
| `visual/filters/blur_quality` | `output.expected.png` | 2026-12-23 | s31 coordinator FP32 LOW (LNX == WIN 0 ch) | fail → pass; ours equals Flash exactly | [blur_quality](../upstream-reports/visual/filters/blur_quality.md) |
| `avm2/symbol_class_conflict` | `output.expected.png` | 2026-12-23 | same | stays fail; golden (Ruffle) 5 293 ch from Flash, ours 449 | [symbol_class_conflict](../upstream-reports/avm2/symbol_class_conflict.md) |
| `from_shumway/acid/acid-bitmap-fill` | `output.expected.png`, `test.toml` | 2026-12-24 | s31 minified-bitmap (FP32 HIGH; LNX == WIN within 4 channels). The upstream golden is an FP32 LOW recording | stays pass, now against Flash at the test's own quality with budgets of 54 over tolerance 2 and 0 over 12 | [acid-bitmap-fill](../upstream-reports/from_shumway/acid/acid-bitmap-fill.md) |
| `from_shumway/{doubleAndRegister,MaskTest}`, `from_shumway/acid/{acid-gradient-2,acid-blend}`, `avm2/displayobject_opaque_background`, `visual/simple_shapes/{masks,masks_equal_clipdepth}` | `output.expected.png` | 2026-12-24 | s32 coordinator FP32 LOW, Linux and Windows (`SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/pre-launch-oracles/win-vs-lnx/`; 0 to 25 channels apart; `acid-blend` from `--screen`) | all stay fail; we are closer to Flash than to the old goldens | [index](../upstream-reports/README.md) |
| host batch: gnash `Camera-v6..8`, `Microphone-v6..8`, `Math-v5..8`, `ASnative-v5..8`; `from_avmplus/as3/Types/Number/cos` | `output.txt` | 2026-12-24 | s28 trace-provenance `*.r1.txt` (FP32 Linux). The upstream files are real Flash too, from Windows or a machine with a device; they are kept as `output.recorded-on-another-host.txt` | 15 × `ruffle_matched` → pass | [index](../upstream-reports/README.md) |
| `avm2/error_1034_debug_string`, `avm2/soundchannel_soundcomplete` | `test.toml` | 2026-12-24 | s32 w1-platform-rows report | time zone of the recording; sound on and 27 ticks. 2 × `ruffle_matched` → pass (sound: graphics mode only) | [index](../upstream-reports/README.md) |
| `from_shumway/flash_net_SharedObject` | `output.txt` | 2026-12-24 | s28 trace-provenance (Linux) == s32 `wave-1-captures/SharedObject.win.txt` (Windows): size 50, the golden says 24 | `ruffle_matched` → pass | [flash_net_SharedObject](../upstream-reports/from_shumway/flash_net_SharedObject.md) |
| gnash `Date-v5..8` | `test.toml` | 2026-12-24 | s32 w1-gnash-core report; s28 trace-provenance `Date-v*.r1.txt` | time zone and clock of the recording. 4 × `ruffle_matched` → pass | [index](../upstream-reports/README.md) |
| gnash `NetStream-SquareTest` | `output.txt`, `test.toml` | 2026-12-24 | s28 trace-provenance `NetStream-SquareTest.r1.txt` line 141 (trailing space); `num_ticks` 160 | `ruffle_matched` → pass | [NetStream-SquareTest](../upstream-reports/from_gnash/misc-ming.all/NetStream-SquareTest.md) |
| `avm2/array_sort_swf10_32bit` | `test.toml` | 2026-12-24 | s30 captures (Windows prints this golden, Linux the `_64bit` one) | `mock_avm2_atom_bits = 32`; stays pass now that 64-bit is the default (ruling of the maintainer, 2026-12-24) | [array_sort_swf10_32bit](../upstream-reports/avm2/array_sort_swf10_32bit.md) |
| `avm2/blend_transform` | `output.expected.png` | 2026-12-24 | FP32 LOW, Linux (s27) == Windows (s32 `wave-1-captures/w1-avm2-small/`) | stays pass; the old golden was Ruffle's, one level off | [blend_transform](../upstream-reports/avm2/blend_transform.md) |
| gnash `Stage-v6..8` | `output.fp32.txt`, `test.toml` | 2026-12-24 | s28 trace-provenance `Stage-v*.r1.txt` (Linux); rule confirmed by s32 `w2-avm1-media/oracle/stage_fullscreen` | `mock_screen_size`; 3 × `ruffle_matched` → pass (ruling of the maintainer, 2026-12-24). The upstream recording is kept beside the fix as `output.recorded-on-another-host.txt` | [index](../upstream-reports/README.md) |
| `avm1/asnative_instrument` | `output.txt` | 2026-12-24 | s28 trace-provenance `asnative_instrument.r1.txt` (Linux) | no camera or microphone on our host. `ruffle_matched` → pass (ruling of the maintainer, 2026-12-24) | [index](../upstream-reports/README.md) |
| `mixed_avm/avm2_loads_avm1` | `output.txt` | 2026-12-24 | s32 `w2-avm2-loaders` (4 Linux and 3 Windows runs, identical; the mouse click on Linux) | the loaded movie's first script runs after `complete`. pass → pass, with the runtime change of the same slot | [avm2_loads_avm1](../upstream-reports/mixed_avm/avm2_loads_avm1.md) |
| `visual/filters/glow_pass_scaling`, `displacement_map_through_filters`, `blur_pass_scaling` | `output.expected.png` | 2026-12-24 | s32 `w2-filters` (Linux == Windows, quality low) | pass → pass; ours equals Flash exactly | [index](../upstream-reports/README.md) |
| gnash `getvariable-v6..8` | `output.fp10.txt` | 2026-12-24 | FP32, Linux (s28) == Windows (s32 `wave-1-captures/w2-avm1-paths/`) | one or two debug lines more than Flash 10 printed; stays pass (ruling of the maintainer, 2026-12-24) | [index](../upstream-reports/README.md) |
| gnash `path_format_test` | `output.txt` | 2026-12-24 | FP32, Linux (s28) == Windows (s32, same folder) | one debug line missing from the golden; stays pass | [path_format_test](../upstream-reports/from_gnash/misc-ming.all/path_format_test.md) |
| device text: `visual/fonts/{device-font,font_lookup_as3}`, `from_shumway/{flash_text_TextField,hardwrap,MaskTest-2,stylesheet,captions}` | `output.expected.png`, `test.toml` | 2026-12-25 | FP32 Linux captures of s27, s28 and s32, named per entry | drawn with the free faces in `fonts/`. 7 × picture fail → pass (ruling of the maintainer, 2026-12-25, for exactly these) | [index](../upstream-reports/README.md) |
| `visual/filters/{drop_shadow,displacement_map,blur}_scales_with_screen`, `avm2/loader_events` | `output.expected.png` | 2026-12-25 | FP32 Linux, s33 `wave-1-captures/w1-pixel-tail/` | 4 × fail → pass (two rulings of the maintainer, 2026-12-25, for exactly these) | [index](../upstream-reports/README.md) |
| `visual/cache_as_bitmap/color_transform` | `output.expected.png` | 2026-12-25 | s33: FP32 `--quality low`, LNX == WIN | pass; 0 channels off Flash | [color_transform](../upstream-reports/visual/cache_as_bitmap/color_transform.md) |
| gnash `argstest-v6`, `-v7` | `output.fp32.txt` | 2026-12-25 | FP32 Linux, s30 `pre-launch-oracles/native-table/` | 2 × `ruffle_matched` → pass; the Windows recordings are kept as `output.recorded-on-another-host.txt` (ruling of the maintainer, 2026-12-25) | [index](../upstream-reports/README.md) |
| gnash `KeyEventOrder`, `DefineTextTest` | `input.json` (`kind: "input"`) | 2026-12-25 | FP32 Linux prints the goldens with such input, s33 `wave-1-captures/w1-trace-small/` | 2 × `ruffle_matched` → pass (ruling of the maintainer, 2026-12-25, for exactly these two) | [index](../upstream-reports/README.md) |

**Graded** in run `45547012629` at `7c3cfdcb7` (results `e1425f417`) vs `cb14cd063`: 0 status moves in either axis.
Excess channels vs the new Flash goldens:
- `blend_scroll` 296 → 391
- `strokes/scale` 19 287 → 23 391
- `graphics_draw_path` 664 → 704
- `definefont4` 16 086 → 15 975 (closer)
- `bitmapdata_opaque` unchanged

That is the honest residual against Flash.

## Retired entries

Entries removed because a later FP32 capture showed the "fix" was not Flash behaviour. The `RUFFLE_VS_FLASH_DIFFERENCES.md`
entry moves to `RUFFLE_VS_FLASH_RETIRED.md` with the same note.

| test | file | added | retired | why |
|---|---|---|---|---|
| `avm2/swz`, `avm2/loader_applicationDomain` | `output.txt` | 2026-11-26 | 2026-11-29 | The FP32 #2046 capture was an expired certificate, not Flash behaviour. The signed `.swz`'s Adobe Flex leaf certificate expired on 2026-02-25 20:42:57 UTC. With the projector's clock faked inside the validity, FP32 loads the file and prints Ruffle's golden byte for byte (both tests). Ruffle's goldens are graded again, and the runtime no longer raises #2046 for `URLRequest.digest`. Evidence: [`2026-11-swz-signature.md`](../../SWFRecompDocs/upstream-comparison/2026-11-swz-signature.md) |
| `visual/cache_as_bitmap/drawing_api`, `from_shumway/acid/acid-gc`, `from_shumway/acid/acid-scale` | `output.expected.png` | 2026-11-25 / 2026-11-27 | 2026-12-23 | Upstream replaced its goldens with Flash Player output rendered at HIGH and set the tests to that quality (Ruffle `c59c9f96f`, `8d49031f6`, `15385df78`). Our swaps corrected the old quality=low goldens. A fresh FP32 capture equals the new goldens: `drawing_api` and `acid-gc` in every pixel, `acid-scale` within the test's own tolerance (35 px, max 32 of 130). Evidence: `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/pre-launch-oracles/upstream-images-fp32/` |
