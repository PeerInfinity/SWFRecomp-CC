# Browser-WASM gate inventory

**Generated** by `tools/gate_inventory.py` — do not hand-edit the
generated sections. Regenerate with:

```bash
python3 tools/gate_inventory.py --markdown \
    SWFRecompDocs/reference/browser-wasm-gate-inventory.md
```

Source commit: `f3d6f56b4` (2026-12-24). Sites are ordered by path then line, so
regenerated inventories diff cleanly.

## Config model

| Config | Known defined | Known undefined | Frame loop |
|---|---|---|---|
| no-graphics | `NO_GRAPHICS` | `HEADLESS_RENDER_ENABLED`, `OFFSCREEN_RENDER`, `USE_WEBGPU`, `__EMSCRIPTEN__` | `swf_core.c` |
| graphics-native | `NDEBUG`, `OFFSCREEN_RENDER`, `USE_WEBGPU` | `NO_GRAPHICS`, `__EMSCRIPTEN__` | `swf.c` |
| browser-WASM | `USE_WEBGPU`, `__EMSCRIPTEN__` | `NO_GRAPHICS`, `OFFSCREEN_RENDER` | `swf.c` |

Every other macro (`WITH_AP`, `SWF_HAVE_LIBAVCODEC`, `HEADLESS_RENDER_ENABLED`
in the graphics configs, `NDEBUG` outside graphics-native, platform macros,
…) is **unknown**: the evaluator uses three-valued logic and reports the site
as `depends` rather than guessing.

## What counts as a site

A *site* is one `#if`/`#elif`/`#else`/`#endif` group whose own arm conditions
name `NO_GRAPHICS`, `OFFSCREEN_RENDER`, or `__EMSCRIPTEN__`. Nested groups
count twice, deliberately: their lines roll up into the enclosing site's
per-config totals, and if the nested condition itself names a key symbol it is
also a site of its own, evaluated *with its enclosing gate stack applied*. A
config the enclosing stack excludes is reported `unreachable` and takes no
part in that site's classification — which is why an `__EMSCRIPTEN__` split
inside `#ifndef NO_GRAPHICS` is not counted as a no-graphics asymmetry, and
why almost everything in `swf.c` lands in `*-partial` (no-graphics never
compiles that file).

Line counts are non-blank, non-comment lines the config actually compiles,
counted recursively through nested gates.

## Summary

Total gate sites: **360** across 32 files.

| Category | Sites | Meaning |
|---|---:|---|
| `browser-none` | 52 | browser-WASM gets **zero** code; both native configs get code |
| `browser-none-partial` | 39 | browser-WASM gets zero code; exactly one native config gets code (the other gets none, or cannot reach the site) |
| `browser-stub` | 2 | browser-WASM takes an arm with only placeholder code (free args / push undefined / return) while a native arm does real work |
| `browser-thin` | 2 | browser-WASM's arm does at most 3 lines of real work where a native arm does 8+ (a constant return, one call); triage candidates |
| `browser-only` | 101 | only browser-WASM gets code (reachable native configs get none) |
| `native-asym` | 48 | no-graphics vs graphics-native disagree; browser-WASM gets code |
| `depends` | 28 | result hinges on a macro outside the three config sets |
| `browser-unreachable` | 10 | the enclosing gate stack excludes browser-WASM entirely |
| `all-configs` | 78 | every reachable config receives code (arms may still differ) |

### By file

| File | Sites | `browser-registry` | `browser-none` | `browser-none-partial` | `browser-stub` | `browser-thin` | `browser-only` | `native-asym` | `depends` | `browser-unreachable` | `all-configs` |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `SWFModernRuntime/include/audio/audio.h` | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| `SWFModernRuntime/include/avm2/avm2_globals.h` | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| `SWFModernRuntime/include/libswf/swf.h` | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| `SWFModernRuntime/include/libswf/tag.h` | 2 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| `SWFModernRuntime/include/rendering/render_webgpu.h` | 5 | 0 | 0 | 3 | 0 | 0 | 1 | 0 | 1 | 0 | 0 |
| `SWFModernRuntime/include/rendering/renderer.h` | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `SWFModernRuntime/src/actionmodern/action.c` | 73 | 0 | 18 | 2 | 0 | 0 | 20 | 11 | 5 | 0 | 17 |
| `SWFModernRuntime/src/actionmodern/action_queue.c` | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| `SWFModernRuntime/src/actionmodern/object.c` | 3 | 0 | 3 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `SWFModernRuntime/src/actionmodern/rando_ap_wasm.c` | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 |
| `SWFModernRuntime/src/amf_packet.c` | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| `SWFModernRuntime/src/audio/audio.c` | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| `SWFModernRuntime/src/audio/audio_output_web.c` | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 1 |
| `SWFModernRuntime/src/avm2/avm2_amf.c` | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| `SWFModernRuntime/src/avm2/avm2_bytearray.c` | 4 | 0 | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `SWFModernRuntime/src/avm2/avm2_display.c` | 7 | 0 | 0 | 3 | 0 | 0 | 2 | 1 | 0 | 0 | 1 |
| `SWFModernRuntime/src/avm2/avm2_error.c` | 2 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| `SWFModernRuntime/src/avm2/avm2_external.c` | 7 | 0 | 0 | 0 | 0 | 0 | 5 | 0 | 0 | 0 | 2 |
| `SWFModernRuntime/src/avm2/avm2_globals.c` | 2 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| `SWFModernRuntime/src/avm2/avm2_main.c` | 8 | 0 | 0 | 3 | 0 | 0 | 3 | 2 | 0 | 0 | 0 |
| `SWFModernRuntime/src/avm2/avm2_media.c` | 14 | 0 | 0 | 0 | 0 | 0 | 0 | 8 | 2 | 0 | 4 |
| `SWFModernRuntime/src/avm2/avm2_net.c` | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 2 | 0 | 0 |
| `SWFModernRuntime/src/libswf/graphics_stubs.c` | 6 | 0 | 0 | 1 | 0 | 0 | 4 | 1 | 0 | 0 | 0 |
| `SWFModernRuntime/src/libswf/ng_shared.c` | 5 | 0 | 0 | 0 | 0 | 0 | 0 | 4 | 0 | 0 | 1 |
| `SWFModernRuntime/src/libswf/swf.c` | 36 | 0 | 0 | 10 | 0 | 0 | 17 | 1 | 1 | 3 | 4 |
| `SWFModernRuntime/src/libswf/swf_core.c` | 5 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 4 | 0 |
| `SWFModernRuntime/src/libswf/tag.c` | 91 | 0 | 21 | 4 | 1 | 1 | 19 | 11 | 0 | 2 | 32 |
| `SWFModernRuntime/src/libswf/tag_stubs.c` | 19 | 0 | 5 | 4 | 0 | 0 | 8 | 0 | 0 | 0 | 2 |
| `SWFModernRuntime/src/memory/heap.c` | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 4 | 0 | 0 |
| `SWFModernRuntime/src/rendering/render_webgpu.c` | 38 | 0 | 0 | 5 | 1 | 0 | 19 | 3 | 0 | 0 | 10 |
| `SWFRecomp/wasm_wrappers/display_bridge.c` | 11 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 11 | 0 | 0 |
| `SWFRecomp/wasm_wrappers/main.c` | 5 | 0 | 1 | 0 | 0 | 0 | 1 | 1 | 0 | 1 | 1 |

## Flagged: browser-WASM receives no code

`triage` says whether a browser run shows a difference: `OPEN` (it does, or the
code leaves no doubt and the verdict says so), `closed` (no observable effect, or
the probe matched), `unprobed`. Verdicts are carried over on regeneration as long
as the gate itself is unchanged; an empty cell is a new or edited gate.
Absence of an `#else` **is** the signal: a site counts even when the missing
arm is next to a shared fallthrough.

Line columns are `no-graphics / graphics-native / browser-WASM` code lines
(`–` = the config cannot reach the site at all). The arms column gives each
arm's size and which configs take it (`ng`/`gn`/`bw`; a trailing `?` means the
selection depends on a macro outside the config sets).

### `browser-registry` — 0 sites

browser-WASM gets zero code at a definition-time table feed (`tagDefine*` body or `ng_record_*`/`ng_register_*` call) whose readers run in every config; invisible to the action.c browser-arms harness.

_None._

### `browser-none` — 52 sites

browser-WASM gets zero code; both native configs get code.

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/actionmodern/action.c`:39647-39668 | `scriptClipRemoved` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 4/4/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 4L → ng,gn | closed: storage; the browser definitions are in `graphics_stubs.c` |
| `SWFModernRuntime/src/actionmodern/action.c`:47496-47502 | `actionQueueMCOnLoad` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 3/3/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 3L → ng,gn | closed: `registerClassTest2` = golden in the browser |
| `SWFModernRuntime/src/actionmodern/action.c`:57266-57273 | `actionGetVariableImpl` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 6/6/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 6L → ng,gn | unprobed: `this` read by name after `tellTarget` |
| `SWFModernRuntime/src/actionmodern/action.c`:57942-57955 | `actionGetVariableImpl` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 5/5/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 5L → ng,gn | closed: `tell_target_invalid`, `target_clip_removed`, `opcode_guard_test` = golden in the browser |
| `SWFModernRuntime/src/actionmodern/action.c`:58469-58471 | `actionSetVariable` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | closed: `var_textfield_sync` green (the textfield binding registry does it) |
| `SWFModernRuntime/src/actionmodern/action.c`:58629-58637 | `actionSetVariable` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 6/6/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 6L → ng,gn | unprobed: display-entry copy of a bare `_alpha =` write |
| `SWFModernRuntime/src/actionmodern/action.c`:58952-58959 | `actionSetVariable` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 5/5/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 5L → ng,gn | closed: `var_textfield_sync` green (the textfield binding registry does it) |
| `SWFModernRuntime/src/actionmodern/action.c`:59322-59329 | `actionDefineLocal` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 5/5/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 5L → ng,gn | closed: `var_textfield_sync` green (the textfield binding registry does it) |
| `SWFModernRuntime/src/actionmodern/action.c`:59706-59715 | `actionGetProperty` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 7/7/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 7L → ng,gn | closed: `tell_target_invalid`, `target_clip_removed`, `opcode_guard_test` = golden in the browser |
| `SWFModernRuntime/src/actionmodern/action.c`:60379-60391 | `actionDelete2` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 11/11/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 11L → ng,gn | closed: `delete_child_mc` green (the gate repeats the line above it) |
| `SWFModernRuntime/src/actionmodern/action.c`:69262-69264 | `actionGetMemberImpl` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | unprobed for a clip a timeline tag scaled; `stage_object_properties` reads these three as golden |
| `SWFModernRuntime/src/actionmodern/action.c`:69267-69269 | `actionGetMemberImpl` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | unprobed for a clip a timeline tag scaled; `stage_object_properties` reads these three as golden |
| `SWFModernRuntime/src/actionmodern/action.c`:69272-69274 | `actionGetMemberImpl` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | unprobed for a clip a timeline tag scaled; `stage_object_properties` reads these three as golden |
| `SWFModernRuntime/src/actionmodern/action.c`:73764-73791 | `actionSetTarget` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 18/18/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 18L → ng,gn | unprobed: `tellTarget` of a clip found only through a variable |
| `SWFModernRuntime/src/actionmodern/action.c`:77743-77748 | `actionCallFunctionImpl` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 4/4/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 4L → ng,gn | unprobed: `getDepth` of a shape or static text (`movieclip_depth_methods` = golden, clips only) |
| `SWFModernRuntime/src/actionmodern/action.c`:86967-86978 | `actionCallMethod` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 5/5/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 5L → ng,gn | unprobed: `getDepth` of a shape or static text (`movieclip_depth_methods` = golden, clips only) |
| `SWFModernRuntime/src/actionmodern/action.c`:87335-87338 | `actionCallMethod` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 2/2/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 2L → ng,gn | unprobed: `swapDepths("name")` of two root clips does not swap the display list |
| `SWFModernRuntime/src/actionmodern/action.c`:92167-92240 | `actionUpdateHighlightState` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 48/48/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 48L → ng,gn | OPEN: no focus rectangle is drawn (the browser stub in `swf.c` returns 0; read from the code) |
| `SWFModernRuntime/src/actionmodern/object.c`:464-470 | `swfMemMarkUnsafeToWalk` | `!defined(__EMSCRIPTEN__)` | — | 5/5/0 | `!defined(__EMSCRIPTEN__)` 5L → ng,gn | closed: native-only memory diagnostics |
| `SWFModernRuntime/src/actionmodern/object.c`:474-478 | `swfMemReportAtExitIfEnabled` | `!defined(__EMSCRIPTEN__)` | — | 3/3/0 | `!defined(__EMSCRIPTEN__)` 3L → ng,gn | closed: native-only memory diagnostics |
| `SWFModernRuntime/src/actionmodern/object.c`:535-545 | `allocObject` | `!defined(__EMSCRIPTEN__)` | — | 8/8/0 | `!defined(__EMSCRIPTEN__)` 8L → ng,gn | closed: native-only memory diagnostics |
| `SWFModernRuntime/src/avm2/avm2_bytearray.c`:29-32 | — | `!defined(__EMSCRIPTEN__)` | — | 2/2/0 | `!defined(__EMSCRIPTEN__)` 2L → ng,gn | OPEN: no iconv, so legacy charsets (shift-jis, gb2312, ...) are read and written as UTF-8 (read from the code; AVM2) |
| `SWFModernRuntime/src/avm2/avm2_bytearray.c`:523-594 | `charset_classify` | `!defined(__EMSCRIPTEN__)` | — | 67/67/0 | `!defined(__EMSCRIPTEN__)` 67L → ng,gn | OPEN: no iconv, so legacy charsets (shift-jis, gb2312, ...) are read and written as UTF-8 (read from the code; AVM2) |
| `SWFModernRuntime/src/avm2/avm2_bytearray.c`:1104-1109 | `ba_write_multi_byte` | `!defined(__EMSCRIPTEN__)` | — | 4/4/0 | `!defined(__EMSCRIPTEN__)` 4L → ng,gn | OPEN: no iconv, so legacy charsets (shift-jis, gb2312, ...) are read and written as UTF-8 (read from the code; AVM2) |
| `SWFModernRuntime/src/avm2/avm2_bytearray.c`:1131-1136 | `ba_read_multi_byte` | `!defined(__EMSCRIPTEN__)` | — | 4/4/0 | `!defined(__EMSCRIPTEN__)` 4L → ng,gn | OPEN: no iconv, so legacy charsets (shift-jis, gb2312, ...) are read and written as UTF-8 (read from the code; AVM2) |
| `SWFModernRuntime/src/libswf/tag.c`:1232-1238 | `ng_set_script_only_mode` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 2/2/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 2L → ng,gn | closed: a forward declaration |
| `SWFModernRuntime/src/libswf/tag.c`:1442-1444 | `advance_sprite_frames` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | unprobed: no sprite advance during a goto catch-up |
| `SWFModernRuntime/src/libswf/tag.c`:2114-2116 | `advance_nested_sprite_frames` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | unprobed: no sprite advance during a goto catch-up |
| `SWFModernRuntime/src/libswf/tag.c`:2910-2912 | `presync_nested_sprite_currentframe` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | unprobed: no sprite advance during a goto catch-up |
| `SWFModernRuntime/src/libswf/tag.c`:7615-7620 | `ng_upgrade_attached_standalone_initialized` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 4/4/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 4L → ng,gn | unprobed: first `enterFrame` of the children of an attached clip |
| `SWFModernRuntime/src/libswf/tag.c`:14013-14031 | `queue_placed_mc_onload` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 7/7/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 7L → ng,gn | closed: only the clone slots of `tag_stubs.c` call it, which the browser does not use |
| `SWFModernRuntime/src/libswf/tag.c`:14059-14090 | `ng_queue_slot_unload_events` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 17/17/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 17L → ng,gn | closed: `avm1_attached_clip_tagorder` = golden in the browser (attached scripts run live there) |
| `SWFModernRuntime/src/libswf/tag.c`:14238-14244 | `tagPlaceObject2` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 4/4/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 4L → ng,gn | closed: `avm1_attached_clip_tagorder` = golden in the browser (attached scripts run live there) |
| `SWFModernRuntime/src/libswf/tag.c`:14254-14301 | `tagPlaceObject2` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 24/24/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 24L → ng,gn | unprobed: button children kept across a state change (needs a pointer) |
| `SWFModernRuntime/src/libswf/tag.c`:15190-15199 | `tagSetClipActions` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 4/4/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 4L → ng,gn | closed: `avm1_attached_clip_tagorder` = golden in the browser (attached scripts run live there) |
| `SWFModernRuntime/src/libswf/tag.c`:15450-15452 | `tagSetClipActions` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | unprobed: cached matrix after a MOVE tag with a ratio |
| `SWFModernRuntime/src/libswf/tag.c`:15825-15839 | `tagSetClipActions` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 6/6/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 6L → ng,gn | closed: nothing emits this tag any more (`1efd6158a`) |
| `SWFModernRuntime/src/libswf/tag.c`:15954-15960 | `dlr_rebase_queue_cb` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 5/5/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 5L → ng,gn | unprobed, memory safety: the browser queues these constructors too, so a display-list growth can leave their pointer stale |
| `SWFModernRuntime/src/libswf/tag.c`:16162-16170 | `dlr_scrub_queue_cb` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 7/7/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 7L → ng,gn | unprobed, memory safety: the browser queues these constructors too, so a display-list growth can leave their pointer stale |
| `SWFModernRuntime/src/libswf/tag.c`:17892-17894 | `tagSetColorMatrixLive` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | closed: `avm1_attached_clip_tagorder` = golden in the browser (attached scripts run live there) |
| `SWFModernRuntime/src/libswf/tag.c`:17909-17911 | `tagSetColorMatrixFolded` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | closed: `avm1_attached_clip_tagorder` = golden in the browser (attached scripts run live there) |
| `SWFModernRuntime/src/libswf/tag.c`:17933-17936 | `tagSetInstanceName` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | closed: `avm1_attached_clip_tagorder` = golden in the browser (attached scripts run live there) |
| `SWFModernRuntime/src/libswf/tag.c`:18031-18034 | `tagSetInstanceName` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 2/2/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 2L → ng,gn | closed: `conflicting_instance_names` and `default_names` = golden in the browser |
| `SWFModernRuntime/src/libswf/tag.c`:18038-18040 | `tagSetInstanceName` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | closed: `conflicting_instance_names` and `default_names` = golden in the browser |
| `SWFModernRuntime/src/libswf/tag.c`:18054-18128 | `tagSetInstanceName` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 59/59/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 59L → ng,gn | closed: `registerClassTest2`, `RegisterClassTest4` = golden in the browser |
| `SWFModernRuntime/src/libswf/tag.c`:18313-18324 | `hasClipEnterFrameHandlers` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 7/7/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 7L → ng,gn | closed: keeps a finished test movie alive; the browser never exits |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:774-808 | `ng_attachMovie` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 29/29/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 29L → ng,gn | closed: the browser queues the script live just above; `avm1_attached_clip_tagorder` = golden |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:841-878 | `ng_attachMovie` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 25/25/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 25L → ng,gn | closed: the browser draws these clips from the clip cache |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:2762-2811 | `ng_getTextFieldIdx` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 24/24/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 24L → ng,gn | closed: the browser draws clones from the clip cache; `clone_sprite_types` differs only in its video clip lines |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:3050-3090 | `ng_getTextFieldIdx` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 32/32/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 32L → ng,gn | closed: the browser draws clones from the clip cache; `clone_sprite_types` differs only in its video clip lines |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:3177-3183 | `ng_getTextFieldIdx` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 5/5/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 5L → ng,gn | closed: the browser draws clones from the clip cache; `clone_sprite_types` differs only in its video clip lines |
| `SWFRecomp/wasm_wrappers/main.c`:89-91 | `swf_ei_call_internal` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 1/1/0 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 1L → ng,gn | closed: declaration of the test input loader |

### `browser-none-partial` — 39 sites

browser-WASM gets zero code; exactly one native config gets code (the other gets none, or cannot reach the site).

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/include/libswf/tag.h`:44-49 | — | `defined(NO_GRAPHICS)` | — | 2/0/0 | `defined(NO_GRAPHICS)` 2L → ng | closed: no-graphics only |
| `SWFModernRuntime/include/rendering/render_webgpu.h`:253-255 | — | `!defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 1/0/0 | `!defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 1L → ng | closed: test capture or native window |
| `SWFModernRuntime/include/rendering/render_webgpu.h`:257-264 | — | `defined(OFFSCREEN_RENDER)` | — | 0/5/0 | `defined(OFFSCREEN_RENDER)` 5L → gn | closed: test capture or native window |
| `SWFModernRuntime/include/rendering/render_webgpu.h`:616-620 | `render_webgpu_bitmap_fill_style_word` | `defined(OFFSCREEN_RENDER)` | — | 0/2/0 | `defined(OFFSCREEN_RENDER)` 2L → gn | closed: test capture or native window |
| `SWFModernRuntime/include/rendering/renderer.h`:103-106 | — | `defined(OFFSCREEN_RENDER)` | `defined(USE_WEBGPU)` | –/2/0 | `defined(OFFSCREEN_RENDER)` 2L → gn | closed: test capture |
| `SWFModernRuntime/src/actionmodern/action.c`:44565-44570 | `actionGetURL` | `defined(OFFSCREEN_RENDER)` | — | 0/4/0 | `defined(OFFSCREEN_RENDER)` 4L → gn | closed: test-harness hook |
| `SWFModernRuntime/src/actionmodern/action.c`:62871-62876 | `actionGetURL2` | `defined(OFFSCREEN_RENDER)` | — | 0/4/0 | `defined(OFFSCREEN_RENDER)` 4L → gn | closed: test-harness hook |
| `SWFModernRuntime/src/avm2/avm2_display.c`:20872-20874 | `avm2_cpu_dump_frame` | `defined(OFFSCREEN_RENDER)` | `defined(OFFSCREEN_RENDER) \|\| (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))` | –/1/0 | `defined(OFFSCREEN_RENDER)` 1L → gn | closed: test capture |
| `SWFModernRuntime/src/avm2/avm2_display.c`:24287-24291 | `avm2_render_init` | `defined(OFFSCREEN_RENDER)` | `defined(OFFSCREEN_RENDER) \|\| (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))` | –/1/0 | `defined(OFFSCREEN_RENDER)` 1L → gn | closed: test capture |
| `SWFModernRuntime/src/avm2/avm2_display.c`:24294-24340 | `avm2_render_init` | `defined(OFFSCREEN_RENDER)` | `defined(OFFSCREEN_RENDER) \|\| (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))` | –/20/0 | `defined(OFFSCREEN_RENDER)` 20L → gn | closed: test capture |
| `SWFModernRuntime/src/avm2/avm2_globals.c`:8805-8811 | `global_fscommand` | `defined(OFFSCREEN_RENDER)` | — | 0/5/0 | `defined(OFFSCREEN_RENDER)` 5L → gn | closed: test capture |
| `SWFModernRuntime/src/avm2/avm2_main.c`:748-752 | `runSWF_avm2` | `defined(OFFSCREEN_RENDER)` | — | 0/3/0 | `defined(OFFSCREEN_RENDER)` 3L → gn | closed: test capture and native teardown |
| `SWFModernRuntime/src/avm2/avm2_main.c`:893-896 | `runSWF_avm2` | `defined(OFFSCREEN_RENDER)` | — | 0/1/0 | `defined(OFFSCREEN_RENDER)` 1L → gn | closed: test capture and native teardown |
| `SWFModernRuntime/src/avm2/avm2_main.c`:945-960 | `runSWF_avm2` | `defined(OFFSCREEN_RENDER)` | — | 0/10/0 | `defined(OFFSCREEN_RENDER)` 10L → gn | closed: test capture and native teardown |
| `SWFModernRuntime/src/libswf/graphics_stubs.c`:74-85 | — | `defined(OFFSCREEN_RENDER)` | `defined(USE_WEBGPU) && !defined(NO_GRAPHICS)` | –/10/0 | `defined(OFFSCREEN_RENDER)` 10L → gn | closed: definitions the browser gets elsewhere |
| `SWFModernRuntime/src/libswf/swf.c`:17-19 | — | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/1/0 | `defined(OFFSCREEN_RENDER)` 1L → gn | closed: test capture |
| `SWFModernRuntime/src/libswf/swf.c`:538-556 | `tagMain` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/7/0 | `defined(OFFSCREEN_RENDER)` 7L → gn | closed: script timeout of the test runner |
| `SWFModernRuntime/src/libswf/swf.c`:715-721 | `tagMain` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/1/0 | `defined(OFFSCREEN_RENDER)` 1L → gn | closed: test capture |
| `SWFModernRuntime/src/libswf/swf.c`:1253-1263 | `tagMain` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/6/0 | `defined(OFFSCREEN_RENDER)` 6L → gn | closed: the browser arm above flushes on a parked root |
| `SWFModernRuntime/src/libswf/swf.c`:1325-1441 | `tagMain` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/32/0 | `defined(OFFSCREEN_RENDER)` 15/32/15L → gn | closed: its browser twin runs earlier in the tick; the socket and file-dialog pumps are test drivers |
| `SWFModernRuntime/src/libswf/swf.c`:1485-1487 | `tagMain` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/1/0 | `defined(OFFSCREEN_RENDER)` 1L → gn | closed: the browser runs its pending root goto earlier in the tick |
| `SWFModernRuntime/src/libswf/swf.c`:1570-1601 | `tagMain` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/2/0 | `defined(OFFSCREEN_RENDER)` 2L → gn | closed: test capture and the `MAX_FRAMES` tail |
| `SWFModernRuntime/src/libswf/swf.c`:1770-1774 | `tagMain` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/2/0 | `defined(OFFSCREEN_RENDER)` 2L → gn | closed: script timeout of the test runner |
| `SWFModernRuntime/src/libswf/swf.c`:2010-2014 | `swfStart` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/1/0 | `defined(OFFSCREEN_RENDER)` 1L → gn | closed: test capture |
| `SWFModernRuntime/src/libswf/swf.c`:2072-2089 | `swfStart` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/8/0 | `defined(OFFSCREEN_RENDER)` 8L → gn | closed: test capture |
| `SWFModernRuntime/src/libswf/swf_core.c`:1-1882 | — | `defined(NO_GRAPHICS)` | — | 1061/0/0 | `defined(NO_GRAPHICS)` 1061/1029/1029L → ng | closed: the no-graphics frame loop |
| `SWFModernRuntime/src/libswf/tag.c`:5339-5368 | `render_single_object` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/19/0 | `defined(OFFSCREEN_RENDER)` 19L → gn | closed: other rendering arm for the browser in the same function |
| `SWFModernRuntime/src/libswf/tag.c`:6448-6470 | `render_display_list` | `defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/19/0 | `defined(OFFSCREEN_RENDER)` 19L → gn | closed: other rendering arm for the browser in the same function |
| `SWFModernRuntime/src/libswf/tag.c`:10852-10882 | `attached_pass_list` | `defined(OFFSCREEN_RENDER)` | — | 0/17/0 | `defined(OFFSCREEN_RENDER)` 17L → gn | closed: test-capture re-render |
| `SWFModernRuntime/src/libswf/tag.c`:10886-11365 | `offscreen_attached_pass_member` | `defined(OFFSCREEN_RENDER)` | — | 0/342/0 | `defined(OFFSCREEN_RENDER)` 342L → gn | closed: test-capture re-render |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:29-33 | — | `defined(NO_GRAPHICS)` | — | 3/0/0 | `defined(NO_GRAPHICS)` 3L → ng | closed: no-graphics only |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:512-514 | `ng_attachMovie` | `defined(NO_GRAPHICS)` | — | 1/0/0 | `defined(NO_GRAPHICS)` 1L → ng | closed: no-graphics only |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:3406-3421 | `ng_getTextFieldIdx` | `defined(NO_GRAPHICS)` | — | 8/0/0 | `defined(NO_GRAPHICS)` 8L → ng | closed: no-graphics only |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:3426-3462 | `finalizeBitmaps` | `defined(NO_GRAPHICS)` | — | 30/0/0 | `defined(NO_GRAPHICS)` 30L → ng | closed: no-graphics only |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:7367-7386 | `render_webgpu_close_pass` | `defined(OFFSCREEN_RENDER)` | — | 0/15/0 | `defined(OFFSCREEN_RENDER)` 15L → gn | closed: capture, native window or native teardown |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:7444-7448 | `render_webgpu_close_pass` | `defined(OFFSCREEN_RENDER)` | — | 1/0/0 | `defined(OFFSCREEN_RENDER)` 0L → gn; `!defined(__EMSCRIPTEN__)` 1L → ng | closed: capture, native window or native teardown |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:11192-11195 | `render_webgpu_free` | `!defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 2/0/0 | `!defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 2L → ng | closed: capture, native window or native teardown |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:11197-11202 | `render_webgpu_free` | `defined(OFFSCREEN_RENDER)` | — | 0/3/0 | `defined(OFFSCREEN_RENDER)` 3L → gn | closed: capture, native window or native teardown |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:11217-11299 | `render_webgpu_free` | `defined(OFFSCREEN_RENDER)` | — | 0/62/0 | `defined(OFFSCREEN_RENDER)` 62L → gn | closed: capture, native window or native teardown |

### `browser-stub` — 2 sites

browser-WASM takes an arm with only placeholder code (free args / push undefined / return) while a native arm does real work.

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/libswf/tag.c`:14477-14491 | `tagPlaceObject2` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 7/7/1 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 7L → ng,gn; `(else)` 1L → bw | unprobed: colour fields after a nested MOVE tag |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:3903-3939 | `render_webgpu_poll` | `defined(OFFSCREEN_RENDER)` | — | 28/2/1 | `defined(OFFSCREEN_RENDER)` 2L → gn; `defined(__EMSCRIPTEN__)` 1L → bw; `(else)` 28L → ng | closed: capture, native window or native teardown |

### `browser-thin` — 2 sites

browser-WASM's arm does at most 3 lines of real work where a native arm does 8+ (a constant return, one call); triage candidates.

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/avm2/avm2_error.c`:48-64 | `avm2_stack_guard_init` | `defined(__EMSCRIPTEN__)` | — | 10/10/2 | `defined(__EMSCRIPTEN__)` 2L → bw; `(else)` 10L → ng,gn | closed: the browser reads its stack limits from emscripten |
| `SWFModernRuntime/src/libswf/tag.c`:12494-12603 | `tagShowFrame` | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` | — | 79/80/2 | `defined(NO_GRAPHICS) \|\| defined(OFFSCREEN_RENDER)` 79/80/80L → ng,gn; `(else)` 2L → bw | closed: `sprite_content_bounds_twips`; the browser compiles the one in `graphics_stubs.c` |

## Secondary: browser-WASM-only arms

Sites where only browser-WASM compiles code — the mirror image; useful for
spotting web paths with no native equivalent (and therefore no test coverage
in either native mode).

### `browser-only` — 101 sites

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/include/rendering/render_webgpu.h`:622-665 | `render_webgpu_bitmap_fill_style_word` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/3 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 7/7/3L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:19-21 | — | `defined(__EMSCRIPTEN__)` | — | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:7718-7778 | `actionEI_call` | `defined(__EMSCRIPTEN__)` | — | 0/0/42 | `defined(__EMSCRIPTEN__)` 42L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:34082-34091 | `mcReadAlpha` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/4 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 4L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:42567-42573 | `actionPlay` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/5 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 5L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:42598-42604 | `actionStop` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/5 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 5L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:43102-43110 | `actionGotoFrame` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/7 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 7L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:43300-43313 | `actionGoToLabel` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/12 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 12L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:44732-44741 | `actionGetURL` | `defined(__EMSCRIPTEN__)` | — | 0/0/8 | `defined(__EMSCRIPTEN__)` 8L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:58373-58388 | `actionSetVariable` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/2 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 2L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:58505-58512 | `actionSetVariable` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/6 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 6L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:58584-58586 | `actionSetVariable` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:58589-58591 | `actionSetVariable` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:58594-58596 | `actionSetVariable` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:58599-58601 | `actionSetVariable` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:58604-58606 | `actionSetVariable` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:73733-73752 | `actionSetTarget` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/8 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 8L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:89041-89047 | `actionCallMethod` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/2 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 2L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:89057-89088 | `actionCallMethod` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/5 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 5L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:90039-90046 | `mc_get_pixel_aabb_ng` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:90204-90251 | `mc_get_pixel_aabb_ng` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/27 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 27L → bw |  |
| `SWFModernRuntime/src/actionmodern/action_queue.c`:330-348 | `actionDrainAllInPriorityOrder` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/9 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 9L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_amf.c`:2061-2128 | `so_new_data` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/56 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 56L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_display.c`:20875-20877 | `avm2_cpu_dump_frame` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | `defined(OFFSCREEN_RENDER) \|\| (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))` | –/0/1 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_display.c`:24342-24356 | `avm2_render_shutdown` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | `defined(OFFSCREEN_RENDER) \|\| (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))` | –/0/6 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 6L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_external.c`:46-48 | — | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_external.c`:98-244 | `ei_throw_2067` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/126 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 126L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_external.c`:522-524 | `ei_add_callback` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_external.c`:540-542 | `ei_add_callback` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_external.c`:584-644 | `ei_call` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/34 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 34L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_main.c`:41-52 | — | `defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/5 | `defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 5L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_main.c`:549-552 | `runSWF_avm2` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/2 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 2L → bw |  |
| `SWFModernRuntime/src/avm2/avm2_main.c`:767-842 | `runSWF_avm2` | `defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/55 | `defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 55L → bw |  |
| `SWFModernRuntime/src/libswf/graphics_stubs.c`:43-47 | — | `!defined(OFFSCREEN_RENDER)` | `defined(USE_WEBGPU) && !defined(NO_GRAPHICS)` | –/0/3 | `!defined(OFFSCREEN_RENDER)` 3L → bw |  |
| `SWFModernRuntime/src/libswf/graphics_stubs.c`:58-60 | — | `!defined(OFFSCREEN_RENDER)` | `defined(USE_WEBGPU) && !defined(NO_GRAPHICS)` | –/0/1 | `!defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/graphics_stubs.c`:64-66 | — | `!defined(OFFSCREEN_RENDER)` | `defined(USE_WEBGPU) && !defined(NO_GRAPHICS)` | –/0/1 | `!defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/graphics_stubs.c`:89-124 | — | `!defined(OFFSCREEN_RENDER)` | `defined(USE_WEBGPU) && !defined(NO_GRAPHICS)` | –/0/20 | `!defined(OFFSCREEN_RENDER)` 20L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:30-152 | — | `defined(__EMSCRIPTEN__)` | `!defined(NO_GRAPHICS)` | –/0/79 | `defined(__EMSCRIPTEN__)` 79L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:156-161 | — | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/2 | `!defined(OFFSCREEN_RENDER)` 2L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:520-530 | `tagMain` | `defined(__EMSCRIPTEN__)` | `!defined(NO_GRAPHICS)` | –/0/2 | `defined(__EMSCRIPTEN__)` 2L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:634-640 | `tagMain` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/1 | `!defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:681-683 | `tagMain` | `defined(__EMSCRIPTEN__)` | `!defined(NO_GRAPHICS)` | –/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:821-1058 | `tagMain` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/143 | `!defined(OFFSCREEN_RENDER)` 143L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1157-1179 | `tagMain` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/6 | `!defined(OFFSCREEN_RENDER)` 6L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1181-1183 | `tagMain` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/1 | `!defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1226-1242 | `tagMain` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/8 | `!defined(OFFSCREEN_RENDER)` 8L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1293-1324 | `tagMain` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/15 | `!defined(OFFSCREEN_RENDER)` 15L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1629-1638 | `tagMain` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/4 | `!defined(OFFSCREEN_RENDER)` 4L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1719-1722 | `tagMain` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/2 | `!defined(OFFSCREEN_RENDER)` 2L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1725-1727 | `tagMain` | `defined(__EMSCRIPTEN__)` | `!defined(NO_GRAPHICS)` | –/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1729-1731 | `tagMain` | `defined(__EMSCRIPTEN__)` | `!defined(NO_GRAPHICS)` | –/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1743-1766 | `tagMain` | `defined(__EMSCRIPTEN__)` | `!defined(NO_GRAPHICS)` | –/0/20 | `defined(__EMSCRIPTEN__)` 20L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:1781-1845 | `tagMain` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/35 | `!defined(OFFSCREEN_RENDER)` 14/14/35L → bw |  |
| `SWFModernRuntime/src/libswf/swf.c`:2113-2118 | `swfStart` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/4 | `!defined(OFFSCREEN_RENDER)` 4L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:16-18 | — | `defined(__EMSCRIPTEN__)` | — | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:1250-1252 | `ng_set_script_only_mode` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:1811-1834 | `advance_sprite_frames_impl` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/10 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 10L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:2013-2106 | `advance_sprite_frames_impl` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/54 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 54L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:2691-2700 | `ng_apply_pending_sprite_self_gotos` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/5 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 5L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:2734-2736 | `ng_apply_pending_sprite_self_gotos` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:2755-2772 | `ng_apply_pending_sprite_self_gotos` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/13 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 13L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:2956-2985 | `presync_nested_sprite_currentframe` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/18 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 18L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:7322-7368 | `btn_pick_offer` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/41 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 41L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:8033-8069 | `dispatch_root_enterframe_clip_actions` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/23 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 23L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:8077-8079 | `tagClipEFCollectRootPass` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:11415-11434 | `compute_mc_world_xform` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/13 | `!defined(OFFSCREEN_RENDER)` 13L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:11618-11620 | `ng_update_button_states_attached` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:11877-11895 | `tagShowFrame` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/11 | `!defined(OFFSCREEN_RENDER)` 11L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:12363-12384 | `tagShowFrame` | `!defined(OFFSCREEN_RENDER)` | `!defined(NO_GRAPHICS)` | –/0/10 | `!defined(OFFSCREEN_RENDER)` 10L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:13357-13366 | `init_cx_fields` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/2 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 2L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:14878-14891 | `tagPlaceObject2` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/4 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 4L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:15257-15299 | `tagSetClipActions` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/26 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 26L → bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:16584-16633 | `invalidate_descendants_of_mc` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/35 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 35L → bw |  |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:443-466 | `ng_fire_pending_attach_inits` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/19 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 19L → bw |  |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:557-576 | `ng_attachMovie` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/8 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 8L → bw |  |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:681-730 | `ng_attachMovie` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/12 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 12L → bw |  |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:761-772 | `ng_attachMovie` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/2 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 2L → bw |  |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:1500-1526 | `ng_gotoFrameByMC` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/10 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 10L → bw |  |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:1582-1608 | `ng_gotoFrameByMC` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/12 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 12L → bw |  |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:2105-2112 | `ng_setCTAlpha` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/5 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 5L → bw |  |
| `SWFModernRuntime/src/libswf/tag_stubs.c`:3191-3252 | `ng_getTextFieldIdx` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | — | 0/0/44 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 44L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:75-100 | — | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/16 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 16L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:1132-1150 | — | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/13 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 13L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:1174-1211 | — | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/15 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 15L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:1296-1299 | `create_dummy_texture` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/2 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 2L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:1304-1557 | `create_dummy_texture` | `defined(__EMSCRIPTEN__)` | — | 0/0/144 | `defined(__EMSCRIPTEN__)` 144L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:1659-1662 | `render_webgpu_init` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/2 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 2L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:1783-1803 | `render_webgpu_init` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/18 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 18L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:2559-2564 | `build_static_bitmap_pools` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/4 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 4L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:3038-3045 | `create_buffers_and_upload` | `defined(__EMSCRIPTEN__)` | — | 0/0/4 | `defined(__EMSCRIPTEN__)` 4L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:4019-4078 | `render_webgpu_upload_stage_transform` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/14 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 14L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:4086-4112 | `render_webgpu_open_pass` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/22 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 22L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:4137-4149 | `render_webgpu_open_pass` | `defined(__EMSCRIPTEN__)` | `else of render_webgpu.c:4131` | 0/–/7 | `defined(__EMSCRIPTEN__)` 7L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:7388-7409 | `render_webgpu_close_pass` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/15 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 15L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:7413-7415 | `render_webgpu_close_pass` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/1 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 1L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:7417-7425 | `render_webgpu_close_pass` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/5 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 5L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:7427-7442 | `render_webgpu_close_pass` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/8 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 8L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:7450-7465 | `render_webgpu_close_pass` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/5 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 5L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:11204-11209 | `render_webgpu_free` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/4 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 4L → bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:11313-11436 | `render_webgpu_save_png` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | — | 0/0/97 | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` 97L → bw |  |
| `SWFRecomp/wasm_wrappers/main.c`:26-87 | — | `defined(__EMSCRIPTEN__)` | — | 0/0/31 | `defined(__EMSCRIPTEN__)` 31L → bw |  |

## Secondary: graphics-native vs no-graphics asymmetry

Browser-WASM gets code, but the two native configs disagree. Mostly benign
(`NO_GRAPHICS` stubs vs real renderer), listed for completeness — this is the
population the graphics-per-change CI policy already covers.

### `native-asym` — 48 sites

#### `SWFModernRuntime/include/audio/audio.h` — 1

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/include/audio/audio.h`:27-154 | — | `!defined(NO_GRAPHICS)` | — | 0/74/74 | `!defined(NO_GRAPHICS)` 74L → gn,bw |  |

#### `SWFModernRuntime/include/libswf/swf.h` — 1

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/include/libswf/swf.h`:465-499 | — | `!defined(NO_GRAPHICS)` | — | 0/16/16 | `!defined(NO_GRAPHICS)` 16L → gn,bw |  |

#### `SWFModernRuntime/include/libswf/tag.h` — 1

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/include/libswf/tag.h`:27-29 | — | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |

#### `SWFModernRuntime/src/actionmodern/action.c` — 11

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/actionmodern/action.c`:16110-16113 | `bd1_timeline_list` | `!defined(NO_GRAPHICS)` | — | 0/2/2 | `!defined(NO_GRAPHICS)` 2L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:16118-16120 | `bd1_timeline_list` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:16134-16138 | `bd1_timeline_list` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:35356-35364 | `actionIterateTextFieldGlyphs` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:35504-35960 | `actionIterateTextFieldGlyphs` | `!defined(NO_GRAPHICS)` | — | 0/341/341 | `!defined(NO_GRAPHICS)` 341L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:73641-73643 | `actionSetTarget` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:73661-73663 | `actionSetTarget` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:73674-73676 | `actionSetTarget` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:73808-73810 | `actionSetTarget` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:89887-89894 | `actionWaitForFrame` | `!defined(NO_GRAPHICS)` | — | 0/4/4 | `!defined(NO_GRAPHICS)` 4L → gn,bw |  |
| `SWFModernRuntime/src/actionmodern/action.c`:90001-90010 | `actionWaitForFrame2` | `!defined(NO_GRAPHICS)` | — | 0/4/4 | `!defined(NO_GRAPHICS)` 4L → gn,bw |  |

#### `SWFModernRuntime/src/audio/audio.c` — 1

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/audio/audio.c`:1-677 | — | `!defined(NO_GRAPHICS)` | — | 0/533/533 | `!defined(NO_GRAPHICS)` 533L → gn,bw |  |

#### `SWFModernRuntime/src/audio/audio_output_web.c` — 1

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/audio/audio_output_web.c`:1-252 | — | `!defined(NO_GRAPHICS)` | — | 0/10/180 | `!defined(NO_GRAPHICS)` 10/10/180L → gn,bw |  |

#### `SWFModernRuntime/src/avm2/avm2_display.c` — 1

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/avm2/avm2_display.c`:20868-24358 | `avm2_cpu_dump_frame` | `defined(OFFSCREEN_RENDER) \|\| (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))` | — | 0/2206/2191 | `defined(OFFSCREEN_RENDER) \|\| (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))` 2183/2206/2191L → gn,bw |  |

#### `SWFModernRuntime/src/avm2/avm2_main.c` — 2

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/avm2/avm2_main.c`:539-554 | `runSWF_avm2` | `!defined(NO_GRAPHICS)` | — | 0/1/3 | `!defined(NO_GRAPHICS)` 1/1/3L → gn,bw |  |
| `SWFModernRuntime/src/avm2/avm2_main.c`:732-747 | `runSWF_avm2` | `defined(OFFSCREEN_RENDER) \|\| (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))` | — | 0/11/11 | `defined(OFFSCREEN_RENDER) \|\| (defined(__EMSCRIPTEN__) && !defined(NO_GRAPHICS))` 11L → gn,bw |  |

#### `SWFModernRuntime/src/avm2/avm2_media.c` — 8

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/avm2/avm2_media.c`:46-54 | — | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/avm2/avm2_media.c`:233-244 | `sound_channel_native_init` | `!defined(NO_GRAPHICS)` | — | 0/8/8 | `!defined(NO_GRAPHICS)` 8L → gn,bw |  |
| `SWFModernRuntime/src/avm2/avm2_media.c`:299-307 | `sc_set_sound_transform` | `!defined(NO_GRAPHICS)` | — | 0/7/7 | `!defined(NO_GRAPHICS)` 7L → gn,bw |  |
| `SWFModernRuntime/src/avm2/avm2_media.c`:317-326 | `sc_get_position` | `!defined(NO_GRAPHICS)` | — | 0/6/6 | `!defined(NO_GRAPHICS)` 6L → gn,bw |  |
| `SWFModernRuntime/src/avm2/avm2_media.c`:403-408 | `sm_set_sound_transform` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/avm2/avm2_media.c`:832-856 | `sound_play` | `!defined(NO_GRAPHICS)` | — | 0/20/20 | `!defined(NO_GRAPHICS)` 20L → gn,bw |  |
| `SWFModernRuntime/src/avm2/avm2_media.c`:1399-1407 | `media_poll_simulated` | `!defined(NO_GRAPHICS)` | — | 0/7/7 | `!defined(NO_GRAPHICS)` 7L → gn,bw |  |
| `SWFModernRuntime/src/avm2/avm2_media.c`:1455-1461 | `avm2_gc_mark_roots_media` | `!defined(NO_GRAPHICS)` | — | 0/5/5 | `!defined(NO_GRAPHICS)` 5L → gn,bw |  |

#### `SWFModernRuntime/src/libswf/graphics_stubs.c` — 1

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/libswf/graphics_stubs.c`:17-134 | — | `defined(USE_WEBGPU) && !defined(NO_GRAPHICS)` | — | 0/20/35 | `defined(USE_WEBGPU) && !defined(NO_GRAPHICS)` 35/20/35L → gn,bw |  |

#### `SWFModernRuntime/src/libswf/ng_shared.c` — 4

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/libswf/ng_shared.c`:3154-3159 | `ng_buildMovieRenderTables` | `!defined(NO_GRAPHICS)` | — | 0/2/2 | `!defined(NO_GRAPHICS)` 2L → gn,bw |  |
| `SWFModernRuntime/src/libswf/ng_shared.c`:3165-3168 | `ng_buildMovieRenderTables` | `!defined(NO_GRAPHICS)` | — | 0/2/2 | `!defined(NO_GRAPHICS)` 2L → gn,bw |  |
| `SWFModernRuntime/src/libswf/ng_shared.c`:3340-3360 | `ng_buildMovieRenderTables` | `!defined(NO_GRAPHICS)` | — | 0/17/17 | `!defined(NO_GRAPHICS)` 17L → gn,bw |  |
| `SWFModernRuntime/src/libswf/ng_shared.c`:3459-3465 | `ng_buildMovieRenderTables` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |

#### `SWFModernRuntime/src/libswf/swf.c` — 1

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/libswf/swf.c`:1-2156 | — | `!defined(NO_GRAPHICS)` | — | 0/678/942 | `!defined(NO_GRAPHICS)` 817/678/942L → gn,bw |  |

#### `SWFModernRuntime/src/libswf/tag.c` — 11

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/libswf/tag.c`:20-23 | — | `!defined(NO_GRAPHICS)` | — | 0/2/2 | `!defined(NO_GRAPHICS)` 2L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:2987-6625 | `upgrade_attached_clip_initialized` | `!defined(NO_GRAPHICS)` | — | 0/2178/2140 | `!defined(NO_GRAPHICS)` 1882/2178/2140L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:8211-10708 | `tagFlushPendingEnterFrame` | `!defined(NO_GRAPHICS)` | — | 0/1454/1454 | `!defined(NO_GRAPHICS)` 1420/1454/1454L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:10710-10776 | `tf_draw_filtered_root_entry` | `!defined(NO_GRAPHICS)` | — | 0/49/49 | `!defined(NO_GRAPHICS)` 49L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:10778-10850 | `attached_mc_world_cxform` | `!defined(NO_GRAPHICS)` | — | 0/59/59 | `!defined(NO_GRAPHICS)` 59L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:11368-11531 | `tagRerenderFrame` | `!defined(NO_GRAPHICS)` | — | 0/93/106 | `!defined(NO_GRAPHICS)` 106/93/106L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:11875-11938 | `tagShowFrame` | `!defined(NO_GRAPHICS)` | — | 0/3/33 | `!defined(NO_GRAPHICS)` 14/3/33L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:11940-12479 | `tagShowFrame` | `!defined(NO_GRAPHICS)` | — | 0/335/345 | `!defined(NO_GRAPHICS)` 345/335/345L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:16771-16773 | `tagRemoveObject` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:16979-16981 | `tagRemoveObject2` | `!defined(NO_GRAPHICS)` | — | 0/1/1 | `!defined(NO_GRAPHICS)` 1L → gn,bw |  |
| `SWFModernRuntime/src/libswf/tag.c`:18589-18601 | `ng_registerBitmapMetadata` | `!defined(NO_GRAPHICS)` | — | 0/10/10 | `!defined(NO_GRAPHICS)` 10L → gn,bw |  |

#### `SWFModernRuntime/src/rendering/render_webgpu.c` — 3

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFModernRuntime/src/rendering/render_webgpu.c`:1634-1636 | `render_webgpu_init` | `!defined(OFFSCREEN_RENDER)` | — | 1/0/1 | `!defined(OFFSCREEN_RENDER)` 1L → ng,bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:7471-7476 | `render_webgpu_close_pass` | `!defined(OFFSCREEN_RENDER)` | — | 2/0/2 | `!defined(OFFSCREEN_RENDER)` 2L → ng,bw |  |
| `SWFModernRuntime/src/rendering/render_webgpu.c`:7480-7482 | `render_webgpu_close_pass` | `!defined(OFFSCREEN_RENDER)` | — | 1/0/1 | `!defined(OFFSCREEN_RENDER)` 1L → ng,bw |  |

#### `SWFRecomp/wasm_wrappers/main.c` — 1

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | triage |
|---|---|---|---|---|---|---|
| `SWFRecomp/wasm_wrappers/main.c`:136-196 | `main` | `!defined(NO_GRAPHICS)` | — | 0/10/10 | `!defined(NO_GRAPHICS)` 10L → gn,bw |  |

## Sites whose outcome depends on non-config macros

Reported honestly rather than guessed. The `depends` column names the macros
that decide the site.

### `depends` — 28 sites

| site | function | condition | enclosing | lines ng/gn/bw | arms (size → configs) | depends | triage |
|---|---|---|---|---|---|---|---|
| `SWFModernRuntime/include/avm2/avm2_globals.h`:909-912 | `avm2_button_state_child` | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` | `!defined(AVM2_GLOBALS_H)` | 0/0/0 | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` 2L → gn?,bw? | `AVM2_GLOBALS_H`, `SWF_HARNESS_WITH_AUDIO` |  |
| `SWFModernRuntime/include/rendering/render_webgpu.h`:638-663 | `render_webgpu_bitmap_fill_style_word` | `defined(SWF_FRAME_DIGEST) && defined(__EMSCRIPTEN__)` | `defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` | –/–/0 | `defined(SWF_FRAME_DIGEST) && defined(__EMSCRIPTEN__)` 14L → bw?; `(else)` 4L → bw? | `SWF_FRAME_DIGEST` |  |
| `SWFModernRuntime/src/actionmodern/action.c`:173-184 | `ecmaToUint32` | `defined(_WIN32)` | `!defined(MOCK_PLATFORM)` | 0/0/0 | `defined(_WIN32)` 1L → ng?,gn?,bw?; `defined(__APPLE__)` 1L → ng?,gn?,bw?; `defined(__EMSCRIPTEN__)` 1L → bw?; `(else)` 1L → ng?,gn? | `MOCK_PLATFORM`, `_WIN32`, `__APPLE__` |  |
| `SWFModernRuntime/src/actionmodern/action.c`:926-942 | `actionSetTimeoutJmp` | `!defined(__EMSCRIPTEN__) && (defined(__linux__) \|\| defined(__APPLE__))` | — | 0/0/0 | `!defined(__EMSCRIPTEN__) && (defined(__linux__) \|\| defined(__APPLE__))` 15L → ng?,gn? | `__APPLE__`, `__linux__` |  |
| `SWFModernRuntime/src/actionmodern/action.c`:7780-8118 | `actionEI_call` | `defined(WITH_AP) && !defined(__EMSCRIPTEN__)` | — | 0/0/0 | `defined(WITH_AP) && !defined(__EMSCRIPTEN__)` 256L → ng?,gn? | `WITH_AP` |  |
| `SWFModernRuntime/src/actionmodern/action.c`:30123-30128 | `actionAvm1ChildSetRootPosition` | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` | `defined(SWF_AVM2)` | 0/0/2 | `!defined(NO_GRAPHICS) && !defined(OFFSCREEN_RENDER)` 2L → bw? | `SWF_AVM2` |  |
| `SWFModernRuntime/src/actionmodern/action.c`:53831-53864 | `ensureGlobalInit` | `defined(__EMSCRIPTEN__)` | — | 0/0/10 | `defined(__EMSCRIPTEN__)` 10L → bw; `defined(WITH_AP)` 8L → ng?,gn? | `WITH_AP` |  |
| `SWFModernRuntime/src/actionmodern/rando_ap_wasm.c`:17-133 | — | `defined(WITH_AP) && defined(__EMSCRIPTEN__)` | — | 0/0/0 | `defined(WITH_AP) && defined(__EMSCRIPTEN__)` 84L → bw? | `WITH_AP` |  |
| `SWFModernRuntime/src/avm2/avm2_media.c`:426-466 | `avm2_media_register_mixer_transform` | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` | — | 0/0/0 | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` 33L → gn?,bw? | `SWF_HARNESS_WITH_AUDIO` |  |
| `SWFModernRuntime/src/avm2/avm2_media.c`:876-878 | `sound_play` | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` | — | 0/0/0 | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` 1L → gn?,bw? | `SWF_HARNESS_WITH_AUDIO` |  |
| `SWFModernRuntime/src/avm2/avm2_net.c`:2569-2571 | `ns_video_tick` | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` | — | 0/0/0 | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` 1L → gn?,bw? | `SWF_HARNESS_WITH_AUDIO` |  |
| `SWFModernRuntime/src/avm2/avm2_net.c`:2597-2600 | `avm2_net_netstream_audio_window` | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` | — | 0/0/0 | `defined(SWF_HARNESS_WITH_AUDIO) && !defined(NO_GRAPHICS)` 2L → gn?,bw? | `SWF_HARNESS_WITH_AUDIO` |  |
| `SWFModernRuntime/src/libswf/swf.c`:1673-1677 | `tagMain` | `defined(OFFSCREEN_RENDER) && defined(MAX_FRAMES)` | `!defined(NO_GRAPHICS)` | –/0/1 | `defined(OFFSCREEN_RENDER) && defined(MAX_FRAMES)` 1L → gn?; `(else)` 1L → bw,gn? | `MAX_FRAMES` |  |
| `SWFModernRuntime/src/memory/heap.c`:52-89 | — | `defined(__wasi__)` | — | 0/0/0 | `defined(__wasi__)` 1L → ng?,gn?,bw?; `defined(__EMSCRIPTEN__) && defined(SWF_AVM2)` 1L → bw?; `defined(__EMSCRIPTEN__)` 1L → bw?; `!defined(__LP64__)` 1L → ng?,gn?; `(else)` 1L → ng?,gn? | `SWF_AVM2`, `__LP64__`, `__wasi__` |  |
| `SWFModernRuntime/src/memory/heap.c`:189-280 | `heap_shutdown` | `defined(__EMSCRIPTEN__) && defined(HEAP_TRACK_SITES)` | `else of heap.c:91` | 0/0/0 | `defined(__EMSCRIPTEN__) && defined(HEAP_TRACK_SITES)` 88L → bw? | `HEAP_PASSTHROUGH`, `HEAP_TRACK_SITES` |  |
| `SWFModernRuntime/src/memory/heap.c`:366-368 | `heap_alloc` | `defined(__EMSCRIPTEN__) && defined(HEAP_TRACK_SITES)` | `else of heap.c:91` | 0/0/0 | `defined(__EMSCRIPTEN__) && defined(HEAP_TRACK_SITES)` 1L → bw? | `HEAP_PASSTHROUGH`, `HEAP_TRACK_SITES` |  |
| `SWFModernRuntime/src/memory/heap.c`:415-417 | `heap_free` | `defined(__EMSCRIPTEN__) && defined(HEAP_TRACK_SITES)` | `else of heap.c:91` | 0/0/0 | `defined(__EMSCRIPTEN__) && defined(HEAP_TRACK_SITES)` 1L → bw? | `HEAP_PASSTHROUGH`, `HEAP_TRACK_SITES` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:20-22 | — | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:46-48 | — | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:55-57 | `dbgRootFrame` | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:65-67 | `dbgIsPlaying` | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:76-78 | `dbgLastKey` | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:92-94 | `dbgClipInfo` | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:128-130 | `dbgChildState` | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:139-141 | `dbgRootVarNum` | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:193-195 | `getDisplayListJSON` | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:270-272 | `getSpriteChildrenJSON` | `defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/1 | `defined(__EMSCRIPTEN__)` 1L → bw? | `HAS_DISPLAY_BRIDGE` |  |
| `SWFRecomp/wasm_wrappers/display_bridge.c`:312-379 | `getSpriteChildrenJSON` | `defined(USE_WEBGPU) && defined(__EMSCRIPTEN__)` | `defined(HAS_DISPLAY_BRIDGE)` | 0/0/54 | `defined(USE_WEBGPU) && defined(__EMSCRIPTEN__)` 54L → bw? | `HAS_DISPLAY_BRIDGE` |  |

<!-- BEGIN HAND-WRITTEN SECTIONS (preserved on regeneration) -->

## Trend: browser-WASM fix rate (hand-written, 2026-07-23)

Everything below the marker is hand-written and preserved when the tool
regenerates the sections above. It answers the Phase 5 question: *has the
browser-WASM bug discovery rate actually decayed, supporting "we caught most of
them"?*

### Raw counts

Commits whose subject mentions browser-WASM (`git log -i --grep='browser-wasm'`):

| Month | subject mentions browser-WASM | of those, `fix…` |
|---|---:|---:|
| 2026-05 | 66 | 1 |
| 2026-06 | 91 | 56 |
| 2026-07 (to the 23rd) | 15 | 5 |

Commits that changed a `#if`-family directive naming one of the three key
symbols under `SWFModernRuntime/` or `SWFRecomp/wasm_wrappers/`
(`git log -G` over the directive pattern) — i.e. gate churn rather than
subject-line self-reporting:

| Month | gate-directive commits | of those, `fix…` |
|---|---:|---:|
| 2026-04 | 25 | 2 |
| 2026-05 | 69 | 3 |
| 2026-06 | 47 | 34 |
| 2026-07 (to the 23rd) | 18 | 6 |

Read alone, this looks like decay: 56 browser-WASM fix commits in June, 5 in
July.

### …but the denominator moved

Weekly, alongside an exposure proxy — commits naming one of the AVM1 browser
games under active debug (pacman / tetris / minesweeper / snake / pong / dj /
glaiel / flasharchive):

| Week | game-debug commits (exposure) | browser-WASM commits | ratio |
|---|---:|---:|---:|
| 2026-W22 | 85 | 59 | 0.69 |
| 2026-W23 | 13 | 3 | 0.23 |
| 2026-W24 | 37 | 19 | 0.51 |
| 2026-W25 | 66 | 34 | 0.52 |
| 2026-W26 | 38 | 35 | **0.92** |
| 2026-W27 | 20 | 5 | 0.25 |
| 2026-W28 | 3 | 1 | — |
| 2026-W29 | 1 | 6 | — |
| 2026-W30 | 1 | 3 | — |

The `fix(browser-wasm)`-prefixed subset per week: W23 1, W24 11, W25 21,
W26 23, W27 4, W30 1.

**The decay is an exposure artifact, not exhaustion.** The per-exposure hit
rate was at its *highest* (0.92) in W26, the last full week of AVM1 browser
game debugging, and the campaign then stopped for reasons unrelated to running
out of bugs: July's browser-WASM commits are AVM2 bring-up features (Stage 13a
browser entry, live keyboard, real audio — 2026-07-13/15/16), not divergence
fixes, and July's overall commit mix is AVM2 perf, the AVM1 dispatch refactor,
and docs. When we stopped looking, we were still finding roughly one browser
branch bug per game-debug commit.

### What this means for the hypothesis

"By now we caught most of them" is **not supported** by the fix-rate curve. The
supporting evidence would be a falling hit rate under *constant* exposure; what
the log shows is constant-or-rising hit rate under *falling* exposure.

The surface that remains is quantified above: **157 sites where browser-WASM
compiles nothing while a native config does** (118 `browser-none` + 39
`browser-none-partial`), concentrated in `action.c` (61) and `tag.c` (49) —
exactly the two shared files where the historic bugs came from. Most are
presumably intentional (offscreen readback, replay input, capture); the triage
pass has to say which. Until then the honest position is: the index is 157
entries long and unread, not empty.

### Follow-up (not done here, deliberately)

1. **Triage pass** — fill the `triage` column (`intentional` / `suspicious` /
   `bug`). Needs deep runtime context; largest-first is a reasonable order
   (`action.c`:17312-17558 is 187 lines browser never sees).
2. **Probe prioritisation** — the `suspicious` rows tell
   `SWFRecomp-CC-history:SWFRecompDocs/plans/wasm-probe-suite.md` which probe SWFs pay off first.
3. **Ratchet** (Phase 5 step 4, optional) — CI-fail when the flagged count
   grows without a doc update. Deferred: the count is meaningless until the
   triage column exists, so a ratchet now would just pin 157.

## Triage pass (2026-07-23)

Method: sites whose enclosing function also contains a `browser-only` or
`all-configs` site were classified `intentional-paired` (the browser arm
lives elsewhere in the same function — 98 sites, spot-checked). The 59
unpaired sites were read individually. Verdicts:

- **`intentional-paired` (98)** — split implementations; presumption, not
  proof. Revisit a site only if a browser-specific bug lands in its function.
- **`intentional-model` (21)** — the native sprite-advance/goto machinery
  (`ng_*` helpers in tag.c, rewind cleanup, inline catch-up in
  `actionNextFrame`). Browser-WASM deliberately runs a different, lighter
  model (as of July 2026; most of it has been ported since, the wrap promotion
  in December, see the last section).
  Per-site absence is by design; the RISK is model drift, which per-site
  triage cannot close — that is what the wasm-probe-suite plan is for.
- **`intentional` (17)** — struct-field parity blocks, native-only
  diagnostics (object.c mem tracking), test-harness hooks (fscommand
  `capture`), stub files, headers, the swf_core.c whole-file site.
- **`suspicious` (21)** — browser-WASM silently no-ops or returns degraded
  values with NO parallel path found. None promoted to `bug` without a
  reproducing SWF; these were the probe-suite priority list, and the probe
  pass below has now adjudicated all ten clusters.

## Probe adjudication (2026-07-23)

One probe SWF per suspicious cluster, under
`SWFRecomp/tests/wasm_probes/` (group D in that suite's README). Method per
probe: hand-built swfmill SWF that both `trace()`s the value under test and
encodes it as a marker position, then

1. **Ruffle oracle** — `exporter --trace-log` gives Flash's answer as trace
   text *and* the golden PNG (`tools/capture_ruffle_golden.sh`, which now
   writes `<probe>/ruffle_trace.txt`);
2. **NO_GRAPHICS native** and **graphics-native** runs, to confirm the
   divergence is browser-only and not a probe that tests the wrong thing;
3. **browser-WASM** via `tools/wasm_probe_runner.py`, which as of this pass
   captures page console output and asserts it against `expected_trace.txt`.

Ruffle and both native modes agreed on every probe except
`droptarget_scripted` (see its row). Verdicts:

| cluster | sites | verdict | evidence |
|---|---|---|---|
| `transform.matrix` / `transform.colorTransform` setters | action.c 9072, 9146 | **bug → fixed** `b04b44512` (probe green) | assigning a `flash.geom.Matrix` and a `flash.geom.ColorTransform` is discarded: `_x` traces 40 (placement) vs 80 expected, the box neither moves nor tints, 4000 px differ from the Ruffle golden |
| `Color.getTransform` | action.c 10907 | **bug → fixed** `b04b44512` (probe green) | `setTransform({rb:255})` then `getTransform().rb` traces 0 vs 255; the box also renders un-tinted, so *both* halves of the round-trip are gated |
| `TextFormat` from fields | action.c 17312 | **bug → fixed** `b04b44512` (probe green) | `field.getTextFormat().size`/`.align` trace `undefined`/`undefined` vs 12/`left` |
| `GetProperty` display-truth reads | action.c 43212–43292 | **bug → fixed** `b04b44512` (probe green) | `_x`/`_y` of a purely timeline-moved clip trace **0, 0** vs 200, 100 — browser-WASM's `mc->x`/`mc->y` never track timeline MOVE tags at all, so the gated display-entry read is the only correct source. Widest blast radius of the set |
| …its invalid-tellTarget half | action.c 43212–43221 | **still suspicious, unprobed** | the pre-existing `settarget_failure_flag` probe is green, but it exercises `SetProperty` after a failed `SetTarget`, not `GetProperty` — this `g_settarget_invalid` early-return is a different site and nothing built here reads a property through it. One more probe would close it |
| `typeof` refinement | action.c 43511, 43545 | **bug → fixed** `b04b44512` (probe green) | SWF8 `typeof` traces `movieclip`/`movieclip` vs `object`/`object` for a textfield and a button |
| `_alpha` placement-cxform read | action.c 26084 | **bug → fixed** `b04b44512` (probe green) | `_alpha` of a clip faded to 50% by a placement CXFORM traces 100 vs 50. The *render* is correct — only the AS read is stale |
| `delete` child-MC guard | action.c 43861 | **intentional** (probe: `delete_child_mc` green) | the gated `success = false` is redundant with the unconditional `success = false` on the line above it; browser traces `false` / `movieclip`, matching Ruffle exactly |
| var→textfield sync on `var` declare | action.c 42849 | **intentional** (probe: `var_textfield_sync` green) | browser matches on `text` **and** on `length` (7, not INIT's 4), so the field's property bag genuinely tracks the write — the equivalent path is the un-gated TextField binding machinery (`actionRegisterTextFieldBinding` / the placement-time initial bind around action.c:21690–21760, mirroring Ruffle's `Avm1TextFieldBinding::bind_variables`), not the gated `ng_syncVarToTextFields` call |
| drag: `_droptarget` + virtual position | action.c 32895, 70182 | **couldn't probe** (probe: `droptarget_scripted`, KNOWN_RED) | browser traces `""` — **and so does Ruffle**. Ruffle derives `_droptarget` from mouse-driven `update_drag`, which never runs without pointer input, so the oracle is blind here; our native builds synthesize `/b` from the virtual hotspot, making the probe's red native-vs-browser rather than Flash-vs-browser. Adjudicating it needs pointer injection the runner lacks *and* the Ruffle exporter cannot mirror. Side finding: native and Ruffle genuinely disagree on scripted-drag `_droptarget` |
| focus rect info | action.c 71861 | **deferred, not probed** | needs Tab-key injection the runner doesn't have. Runner follow-up, tracked in `SWFRecomp-CC-history:SWFRecompDocs/plans/wasm-probe-suite.md` |
| ByteArray charset | avm2_bytearray.c 475, 1010, 1034 | **deferred, not probed** | AVM2, which uses a different browser harness. Logged under the AVM2 backlog rather than built here |

**Six bugs, two intentional, one couldn't-probe, two deferred, one still
open** (the invalid-tellTarget `GetProperty` row). The six reds
are the work list for a runtime-fix session; each ships with its probe as the
regression test. No runtime source was changed in this pass.

**Update 2026-07-23 (`b04b44512`): all six bugs are FIXED** — every group-D
probe flipped KNOWN_RED → required and the full suite runs 16 pass / 0 fail /
1 known-red (`droptarget_scripted`, the couldn't-probe row, untouched). The
fix shapes: straight un-gates (typeof, transform matrix/CT get+set,
TextFormat-from-field, GetProperty display-truth arms — every helper they
call already compiles in browser via tag_stubs.c/ng_shared.c), plus one
genuine metadata bridge: browser placement paths skip `ng_on_place_object2`,
so `init_cx_fields` (tag.c) gained a browser-only arm populating entry cx_*
from `cxform_data` (render-neutral; fixes `_alpha`/`Color.getTransform`
reads), and the Color/transform.colorTransform browser write paths now also
write the resolved display entry so dynamic tints render. Bug 6 needed no
architecture: `syncTransformIfNeeded` and the baked `transform_data` CPU
table were already available in browser, and render's dynamic transform
slots are pushed/restored around each frame so scripts only ever observe
baked ids.

The reds also answer the trend question at the top of this doc empirically:
of eight clusters that could be probed, six were real gaps. "By now we caught
most of them" is not just unsupported by the fix-rate curve — it is false on
the first eight clusters anyone actually tested.

Triage cells in the tables are preserved across regeneration
(`_harvest_triage` in the tool, added with this pass); a site whose line
numbers shift on regen drops its cell back to empty and should be re-keyed
from this section.

## State after the December 2026 ladder (2026-12-24)

The `triage` column above is current for all 95 flagged sites: 5 `OPEN`, 72
`closed`, 18 `unprobed`. Now in every `swf.c` build, so no longer listed: the
root timeline's end-of-movie wrap promotion, the text-field methods
`setTextFormat`, `replaceText` and `replaceSel`, the event pumps (LoadVars,
LocalConnection, sound-complete, NetStream, NetConnection), the rewind
cleanup in `ng_runPendingRootGoto`, the loaded-movie group (clip-event
`enterFrame` of a movie loaded into a script-made clip, the switch to the root
display list for `_root.x` and `/x` read from a loaded movie, the promotion of
queued MovieClipLoader loads and deferred unloads at the top of the tick),
`call()` on a clip, the root clip's `display_obj`, `url` and byte size, the
slash-path and variable resolvers, the unload of children a looping sprite
drops, and dragging (`startDrag` moves the clip, `_droptarget` is written).

Behaviour that is still CI-only:

| Gap | Row that differs in the browser |
|---|---|
| Read from the code only: focus rectangle, legacy charsets in ByteArray | none run |

Rows that differ but are not traced to a gate: `stage_object_properties`
(`_width` 702.150024 for 702.15), `clone_sprite_types` (video clip has no name).

The browser's main loop does not end when the timeline does. Native leaves it
once nothing is left to run and the input queue is empty; the browser used to
leave it too, for a loop that sends scripts no mouse or key event, so a
one-frame movie that only waits for a click was dead (`tagMain` in `swf.c`).

A gate can also hide in a macro: `ROOTDL_PUSH()` in `action.c` was defined as `0`
for the browser, so its callers looked ungated.
