> **Historical log, last substantive update 2026-07-29.** Current state: [`SWFRecompDocs/plans/PROJECT_STATE.md`](../../../../../SWFRecompDocs/plans/PROJECT_STATE.md) and the results table [`RUFFLE_RESULTS_GRAPHICS.md`](../../../../results/RUFFLE_RESULTS_GRAPHICS.md).

# Current Ruffle Test Status

Last updated: 2026-07-29 — **the AMF codec group is CLOSED** (net/socket arc
tranche 7, `702d38a35` + `698bdddfa`, CI `30494443127` graphics/full). All
**eleven** AMF / `NetConnection.call` / `SharedObject` targets pass, against a
predicted +7; suite `avm1` **675 → 686** effective, corpus **3939 → 3950/4420**,
zero regressions. Full postmortem and the byte-level rules:
`SWFRecomp-CC-history:SWFRecompDocs/plans/net-socket-arc.md` §6-7.

New: `SWFModernRuntime/src/actionmodern/avm1_amf.c` (the AMF0 writer/reader,
`SharedObject.getLocal`'s same-run cache, and the per-connection
`NetConnection.call` queue) plus `src/amf_packet.c` (remoting packet framing,
VM-agnostic so AVM2's tranche 8 reuses it). `LocalConnection` is now a real wire
channel — arguments serialize at `send()` and deserialize at delivery, which is
what `localconnection_top_level` grades. Three of the eleven are `known_failure`
upstream and pass FULLY, because the implementation follows Flash rather than
Ruffle on the three points where they differ (the uniform array rule at every
nesting level, nested typed objects, and a reference table that counts only
referenceable values).

Landed with it, each surfaced by one of the targets rather than by review:
`addProperty` now creates an ordinary *enumerable* property (`setProperty`
force-hides the names `constructor`/`__proto__`; Flash's `addProperty` does not);
a `SUPER` thisArg binds the instance it proxies, so `super.m.apply(super, args)`
no longer lands on `_global`; Flash's array-index scanner is integer-only, so
`arr[2.5]` and huge exponent-form subscripts no longer bump `length`; and
`setArrayElement`'s capacity arithmetic no longer overflows u32 into an
out-of-bounds write.

**Filtered failures are down to 11** (from 20): `set_property_values/*` ×4
(blocked, see below), the `looping_child_swf*` trio + `load_cancel_via_
removemovieclip` + `remove_different_level` (multi-SWF child-frame execution),
`shared_stack` (11/16 — the AVM1 value stack shared across clips within a tick,
NOT SharedObject; net/socket arc bucket Z, a cheap standalone fix), and
`textfield_asbroadcaster` (0/14). The AMF and FileReference infrastructure
blockers named in the entry below are both gone.

Prior entry: 2026-07-27 — **navigator log (+2), implemented but REVERTED**
(`d05e75eb2`): it triggers an `avm2/edittext_align` segfault (6/6 vs 6/6
against baseline — `SWFRecomp-CC-history:SWFRecompDocs/plans/loader-arc.md` §7 has the run table
and the isolation experiment that should free it). When it lands:
`geturl_target_normalize` 0 → 89/89 and `geturl_opcode_target_normalize`
0 → 45/45. Both are pure
`log_fetch` tests: the runtime now emits Ruffle's `TestNavigatorBackend`
`Navigator::navigate_to_url:` block from `actionGetURL` (the opcode) and from
`actionGetURL2`'s `getURL` tail, and `MovieClip.prototype.getURL` became a
real function instead of a no-op stub (a bare `getURL(url, window)` in a
timeline script resolves through the prototype chain to it). The emitter is
shared with the AVM2 runtime in `SWFModernRuntime/src/utils.c` and compiles
to nothing without `-DLOG_FETCH`, which `verify_output.py` sets only for
tests whose `test.toml` says `log_fetch = true`. Arc doc:
`SWFRecomp-CC-history:SWFRecompDocs/plans/loader-arc.md` §7.

**Still short in this family:** `geturl` (4/7) and `loadvariables_method`
(0/7) need the `Param:`/`Body:` form values, i.e. the timeline's variables in
AVM1 enumeration order. Root-timeline variables live in the global
`var_array`/`var_map`, not in `root_movieclip.dynamic_props`, so there is no
insertion order to walk — the same gap `for (i in _root)` has. Fixing it is
a variable-storage change, not a navigator one.

Prior entry: 2026-07-02 (doc sync against merged CI of 2026-06-30, SHA
`56970ac27` — no new fixes that entry). Suite is now **704 tests** (upstream
sync keeps growing it); filtered **639/661 effective (96.7%)** = 627 pass +
12 ruffle_matched, **20 non-ignored filtered failures**. All 20 are triaged in
`SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/NEW_UPSTREAM_AVM1_TRIAGE.md` (see its 2026-07-02 update): the bulk are
infrastructure-blocked (AMF codec ×4, FileReference dialogs ×3, multi-SWF
child-frame execution ×5), plus blocked `set_property_values/*` ×4,
`sound_setters` (soft-ref rebinding), and three new untriaged tests
(`virtual_property_recursion_double_swf7`, `virtual_property_recursion_scope`,
`bitmapdata_hittest_threshold`). Notable since the 2026-06-19 entry below:
`array_unshift`, `array_reverse`, `coerce_to_primitive_resolve` → PASS;
`virtual_property_special_recursion_{swf6,double_swf6}` → RM/PASS
(`63f7af229`); upstream **renamed** `watch_special_recursion_*` →
`watch_recursion_*` and `virtual_property_special_recursion_*` →
`virtual_property_recursion_*` (byte-identical SWFs; `ignored_tests.txt`
re-pointed to the new swf7 watch names on 2026-07-02).

Last updated: 2026-06-19 (pending CI — **watch deep-recursion SEGFAULTS fixed**.
Upstream added ~47 new avm1 tests since the last doc snapshot (suite is now 701,
not 654); among them four `watch_special_recursion_*` `known_failure` tests that
**segfaulted** (unbounded C-stack recursion). Root cause: setting a watched
property from inside its own `watch` handler re-fired the handler with no bound.
Flash re-fires version-specifically — SWF6 once, SWF7+ 65 (single) / 130 (mutual)
levels — then commits without re-firing. Fix in
`SWFModernRuntime/src/actionmodern/action.c`: a per-`(object, property)` firing
stack (`g_watch_firing` / `watch_firing_depth`) capped at `accessorReentryLimit()`
(1 for SWF6, 65 for SWF7+ — the same limit the `addProperty` getter/setter
re-entry already uses), plus a combined `MAX_SPECIAL_DEPTH` safety cap so the
mutually-recursive "double" case cannot overflow the stack. Results:
`watch_special_recursion_swf6` + `watch_special_recursion_double_swf6` →
**ruffle_matched** (o1 matches Flash exactly); `watch_special_recursion_swf7` +
`watch_special_recursion_double_swf7` → segfault eliminated, now clean
output_mismatch (o1 matches Flash; residual is the o2 addProperty+watch interplay
and Flash's 130-deep recursion that overflows recursively — both unreachable).
The two swf7 variants added to `ignored_tests.txt` + ACCEPTED_DIFFS.md Category 10.
No regressions across a 14-test setMember/property/watch battery (the lone fail,
`global_proto_decls`, is pre-existing + ignored). NOTE: other new upstream avm1
tests remain non-passing (coerce_to_primitive_resolve, shared_stack, array_reverse,
amf_*, geturl_*_normalize, set_property_values, etc.) — not yet triaged.)

Last updated: 2026-05-29 (pending CI — `with` output_mismatch → PASS. Upstream
added `with(undefined)` / `with(null)` cases to the test; we were tracing
`Error: A 'with' action failed because the specified object did not exist.`
which Flash's standalone player never emits (only Ruffle does). Removed the
three error emissions in `actionWithStart` (body is still skipped). Same fix
promotes gnash `with-v5/v6/v7/v8` to ruffle_matched. No regressions across
case-v5/6/7/8, closure_scope, set_variable_scope, function_base_clip,
tell_target.)

Last updated: 2026-05-22 (pending CI — Sound owner re-resolution: `sound_getters`, `sound_nested_clips`, `sound_start_stop`, `sound_owner_reference` flipped output_mismatch → PASS (+4 PASSes). Mirrors Ruffle's caebd7f57 "Fix behavior of `Sound` ownership": Sound constructor now coerces args[0] to a string path (instead of caching the MOVIECLIP pointer) and stores it as `__sound_target__`; getter/setter dispatch re-resolves the path on every call via `resolveSoundOwner`. Sounds with no arg / null / undefined are flagged `__sound_use_global__` and read/write the global transform. `attachSound`/`loadSound`/`start`/`stop`/`getDuration`/`getPosition` + the `duration`/`position` property getters all gate on a new `soundHasValidOwner` helper. `sound_setters` line-match dropped from 31/43 → 12/43 (still output_mismatch); the rename + setVolume sub-case requires `_root.<varname>` to survive `mc._name = "changed"` (Ruffle's path resolver falls back to stage-object property lookup, ours doesn't because the `_name=` setter proactively clears var_map["<old_name>"] — leaving this for a follow-up since soft_reference_test1 still requires the sync). No regressions across 14-test AVM1 sound/movieclip/var-binding battery, 8 broader AVM1 path/scope tests, gnash `soft_reference_test1` (still ruffle_matched).)

Last updated: 2026-05-13 (textfield-variable-binding plan complete: Phase A `fda90c99` adds an orphan TF display-list render walk; Phase B `a05dfc7c` eagerly creates the TF MovieClip wrapper at PlaceObject2 and consolidates the two existing init blocks into `actionTryBindTextFieldVariable` with an `unbound_text_fields` retry queue; Phase C `b20ee462` adds a per-container `avm1_text_field_bindings` registry consulted by `actionNotifyPropertyChange`. AVM1 pass counts unchanged (605/654 default, 605/654 graphics). The affected variable-bound TFs are mostly in `from_gnash/misc-ming.all`; AVM1's own EditText tests already had MC-wrapped TFs through normal script access and were unaffected. See `SWFRecomp-CC-history:SWFRecompDocs/plans/completed/textfield-variable-binding-plan.md`.)

Last updated: 2026-05-07 (CI `8fdf3311`: `placeobject_occupied_depth` + `textsnapshot_available_text` recovered via place-before-define narrowing fix — both regressed in CI `873e520e` then restored. AVM1 filtered effective pass remains 100%. Earlier CI `035950cf`: `try_catch_stack` PASS via catch-entry stack truncate.).

## Latest CI snapshot (commit `035950cf`, 2026-05-07)

| Metric | Raw | Filtered |
|--------|-----|----------|
| Total | 648 | 608 |
| Pass | 605 | 604 |
| Ruffle-matched | 9 | 4 |
| Effective pass | 614 (94.8%) | 608 (100.0%) |
| Fail | 34 | 0 |

Zero filtered failures. The 34 raw fails are all in `ignored_tests.txt` (accepted diffs, Ruffle-vs-Flash differences, infrastructure blockers — see `ACCEPTED_DIFFS.md` / `RUFFLE_VS_FLASH_DIFFERENCES.md` / `RUFFLE_COMPAT_TWEAKS.md` / `FLASH_BUGS_REPLICATED.md`).

## Latest fix: `try_catch_stack` (16/16)

Landed in CI at `035950cf` (2026-05-07). `ExceptionFrame` gained a
`saved_sp` field; `actionTryBegin` snapshots `app_context->sp`;
`actionCatchEnter` truncates the value stack to that snapshot **only if**
the try body net-pushed values that survived the throw (`sp < saved_sp`;
the stack grows downward). Mirrors Ruffle commit `0fc689cce`
(`Vec::truncate(original_stack_size)`) exactly: pushes that survive the
body are dropped, but pops are not undone. The asymmetry is load-bearing
— symmetric restore would resurrect the test's "in reverse" Pop and put
`3` (or stale `"error"`) at the top of stack instead of the expected
`2`. Plan moved to `SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/complete/TRY_CATCH_STACK_PLAN.md`.

## Latest fixes (in CI at `c5994ec1`, landed 2026-05-04 sessions)

- **`assetnative_ids` PASS (10/10) and `assetnative` PASS (81/81).** Recent upstream sync added 4 `assetnative*` tests; both non-accessor variants now PASS after `ASSetNative` was implemented (was a noop) plus the version-gating refinement. The implementation parses comma-separated names with optional version-flag digit prefix stripping (`1`/`6`/`7`/`8`/`9`/`10`) and binds `ASnative(major, minor + position)` on the target. Empty-name slots still consume an index (matches `ASSetNative(d, 103, ",getTime3", 15)` → getTime3 = ASnative(103, 16) = `getTime`). `valueOf` errors on the `minor` arg propagate through the existing setjmp/longjmp try/catch. Version-gating handles three sub-cases from `assetnative` under SWF 7: own exists → overwrite with function; own absent + inherited → install with inherited value; own absent + nothing inherited → install undefined.

- **`assetnativeaccessor` and `assetnativeaccessor_ids` PASS (post-CI 2026-05-05).** `ASSetNativeAccessor` builtin and ConvolutionFilter (class 1109) `ASnative` dispatch implemented. Comma-split + version-flag-prefix logic mirrors `ASSetNative`; the binding step uses `setAddProperty(target, name, getter, setter)` for version-met cases (with getter = ASnative(major, minor + 2*pos), setter = ASnative(major, minor + 2*pos + 1)). Version-gated cases install a plain own value derived from the proto chain (skipping own), overwriting any existing own. Class 1109 dispatch maps minor 1..18 → {matrixX, matrixY, matrix, divisor, bias, preserveAlpha, clamp, color, alpha} × {get, set}; each accessor reads/writes the corresponding property name on `this_obj`. Plan moved to `SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/complete/ASSETNATIVEACCESSOR_PLAN.md`.

## Latest fixes (2026-05-01, in CI at 25231855425)

- **`loadvars_tostring` PASS (5/5).** `builtin_loadvars_toString`
  iterated own_props and serialized `p->value` directly, ignoring
  addProperty-defined virtual properties. For an entry registered via
  `lv.addProperty(name, getter, setter)`, `p->value` is the placeholder
  undefined while the live value comes from invoking the getter; the
  old code yielded `name=undefined`. Fix: when `p->getter` is
  non-NULL, call `invokePropertyGetter(lv)` and serialize the returned
  value; otherwise keep using `p->value`. Throws inside the getter
  still longjmp through to the bytecode-level try/catch via
  `g_exception_state` (matches the test's `Caught: some error` path);
  self-recursive getters (`return this.k` on a `k` virtual prop) hit
  `MAX_SPECIAL_DEPTH` and return `undefined`, matching Ruffle.
  Verified: 22-test AVM1 LoadVars/addProperty/watch/external_interface/
  closure/goto/unload regression battery (22/22), plus 3 pre-existing
  accepted failures (`load_vars`, `loadvariables_method`,
  `watch_virtual_property` — all on `ignored_tests.txt`) unchanged.
  Brings filtered AVM1 to 603/603 effective (100%) — zero filtered
  failures across the suite.

- **`bitmap_filters` PASS (548/548).** Two changes: (1) timeline filter
  reconstruction (`actionGetMember` on `mc.filters` → FilterListData path
  in action.c around line 43670+) reorders properties to match Flash's
  enumeration order: `BevelFilter` from `..., blurX, blurY, strength,
  quality, type, knockout` to `..., quality, strength, knockout, blurX,
  blurY, type`; `DropShadowFilter` from `..., blurX, blurY, strength,
  quality, inner, knockout, hideObject` to `..., quality, inner,
  knockout, blurX, blurY, strength, hideObject`; `GlowFilter` and
  `GradientGlow/GradientBevel` analogous. The fallback `ftype != 0`
  path (line 43964+) was already in the right order; only the multi-
  filter `FilterListData` block needed reordering. (2) `verify_output.py`
  now honors `[approximations.number_patterns]` in test.toml, mirroring
  Ruffle's framework: each regex's capture groups are compared as
  floats with the configured `epsilon`, then the matched substring is
  stripped and the remainder must match exactly. Closes the residual
  4 angle-precision diffs (default `BevelFilter().angle == 45` vs
  Flash's `44.9999999772279` from deg→rad→deg roundtrip — a
  Flash-vs-Ruffle difference documented in `RUFFLE_VS_FLASH_DIFFERENCES.md`)
  using the test's own `number_patterns = ["angle=([\\d.]+)"]` +
  `epsilon = 0.001` config. Removed from `ignored_tests.txt`. Verified:
  9-test approximation/array battery (math_swf6/7/8, bitmap_filters,
  bitmap_data, bitmap_data_colortransform, depth_replacement_audio_unloading,
  shumway/avm1/filters, plus 9 unrelated AVM1 tests including
  array_constructor, watch, action_to_integer, parse_int, typeof,
  enumerate, array_sort, string_coercion, watch_textfield — all PASS).

## Quick Summary

- **Pass rate (CI `30480184835`, 2026-07-29, graphics/full)**: **675 / 717
  effective** (658 pass + 17 ruffle_matched, 42 fail). The suite grew from 648
  to 717 tests with the 2026-07-24 full-corpus import (no AVM-filtering any
  more), so the older figures below
  are not comparable — they were measured against the filtered 648-test
  mirror. Recent movement is the net/socket arc
  (`SWFRecomp-CC-history:SWFRecompDocs/plans/net-socket-arc.md`): tranche 2 +5 (`xml_socket*`),
  tranche 3 +5 (`file_reference_*` browse), tranche 3b +7
  (`file_reference_{download,upload}_*`).
- **Pass rate (CI `035950cf`, historical, 648-test filtered mirror)**: 605/648 (93.4%) raw, **614/648 (94.8%) effective** (raw + 9 ruffle_matched), **608/608 (100.0%) filtered** — zero filtered failures.
- **Test count**: 648 (unchanged). 40 tests in `ignored_tests.txt` (accepted diffs / Ruffle-vs-Flash / Ruffle known_failure).
- **Image test baseline**: 14/31 strict image match, 10/31 tolerance pass.
- **Main failure types** (raw): output_mismatch (34), runtime_error/segfault/timeout (0), compile_fail (0).
- **Filtered effective pass: 100.0%.** No actionable AVM1 failures remain.
- **Change from 2026-05-06 doc snapshot:** `try_catch_stack` flipped 14/16 → 16/16 PASS; net effective +1.
- **Latest fixes (2026-04-18, this session)**:
  - **`bitmap_data_thorough/threshold` PASS** — opaque BMD `getPixel32` returns raw stored pixel (no un-premul); `mask` arg defaults to `0xFFFFFFFF` only when missing (undefined coerces to 0).
  - **`bitmap_data_thorough/noise` PASS** — `high` arg defaults to `0xFF` only when missing (undefined → 0); alpha-channel RNG only fires for transparent BMDs; seed/low/high coerced via `doubleToUint32` so NaN/Infinity → 0 (ECMA ToInt32).
  - **`bitmap_data_thorough/paletteMap` ruffle_matched** — channel-array args treat OBJECT (e.g. `{}`) as well as ARRAY, mask each LUT entry with `& 0xFF`. *(Superseded: the `& 0xFF` mask was later dropped to match FP32 — Flash wrap-adds the full 32-bit entries — and the row now PASSES 951/951; upstream `31e07df77` also removed its `known_failure`. s29 w2-palettemap-land.)*
  - **`bitmap_data_thorough/pixelDissolve` improved** (97.2%) — require 5 args minimum, validate rect props, empty region returns `random_seed`. Remaining diffs in Feistel return values are Flash-specific; test added to `ignored_tests.txt` (Ruffle panics on this test, no `output.ruffle.txt` to subset against).
  - **`bitmap_data_thorough/copyChannel` PASS** — bumped `MAX_BITMAP_NATIVES` 256 → 8192. The side table was overflowing partway through the Opaque iteration; new BMDs went unregistered → `bdHeightGetter` returned -1 → `printBmd` skipped its loop.
  - **`bitmap_data_thorough/perlinNoise` ruffle_matched** (98.8%) — `MAX_BITMAP_NATIVES` bump unblocked it; further fixes for SWF7+ null/undefined→NaN coercion (baseX/Y), `channel_options=undefined` → 0 (was defaulting to 7), and ECMA ToInt32 NaN→0 for seed/numOctaves brought our diffs to a strict subset of Ruffle's.
  - **`function_as_function` PASS** — `Function()` without `new` returns a bare object with no `__proto__`; toString falls through to `[type Object]` and `.__proto__` is undefined (matches Flash).
  - **`depth_replacement_audio_unloading` PASS** — `verify_output.py` extracts all 14 raw-data arrays from a child SWF's `draws.c` (sound_data, transform_data, bitmap_data, …), prefixes them, and emits forward externs; strips `quit_swf = 1` from child frame functions; `actionFirePendingLoadInits` Phase 2 saves/restores global `is_playing` so a child's `stop()` doesn't terminate the parent's frame loop.
- **Latest fixes (2026-04-16)**:
  - **Primitive auto-boxing in GetMember / convertFloat** (cffa1dd8) — Number/Boolean primitives now resolve properties via Number.prototype / Boolean.prototype. Gnash: Number-v5..v8 improved; Color-v6 now PASS.
  - **`coerce_to_object_monkeypatch` regression fix** (998e879a, post-CI) — primitive `getPropertyWithPrototype` path needed a guard.
- **Latest fixes (2026-04-08)**: +5 new passes (is_finite, is_finite_swf6, swf5/6/7_global_funcs). native_objects_swf7/swf8 now PASS. string_relational_compare correctly fails (1 diff, Flash-correct behavior restored). timeout now passes (0 expected lines).
- **Latest fixes (2026-04-07, session 5)**:
  - **CONSTRUCT/constructor ordering investigation** — Investigated whether FLVPlayback component video rendering could work with correct CONSTRUCT-before-constructor ordering. Confirmed Flash/Ruffle ordering (CONSTRUCT first) via Ruffle source (`core/src/player.rs:2174-2188`). FLVPlayback's contentPath setter stores value when `_vp` doesn't exist but never triggers `play()` post-constructor. Component does NOT use V2 lifecycle (`callLater`/`invalidate`). Created `SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/blocked/CONSTRUCT_PARAMETER_REPLAY_PLAN.md` in `incomplete/` for future fix.
- **Latest fixes (2026-04-07, session 4)**:
  - **native_objects_swf7 PASS (115/115)** — Upstream tests expanded from 84→115 lines with new readonly proto detection and flash.* namespace classes. Fixed: makeProtoReadOnly on 8 singletons (Accessibility, Key, Math, Mouse, Selection, Color, System.Product), PROPERTY_FLAG_PERM_READONLY for NetConnection (survives ASSetPropFlags), Function() without new returns proper object, StyleSheet constructor sets NATIVE_STYLESHEET, FileReference NATIVE_FILEREF in actionNewMethod, ExternalInterface type 2 constructor.
  - **native_objects_swf8 PASS (115/115)** — Same fixes plus ExternalInterface `new` returns object, FileReference native backing.
  - **native_objects_swf6 114/115** — Same fixes. 1 remaining diff is pre-existing accepted (SWF6 TextField).
- **Latest fixes (2026-04-07, session 3)**:
  - **swf5_xml_event_handler_context PASS (2/2)** — XML.load() implementation using embedded data file registry (findDataFile). Fires onLoad callback synchronously via soundFireCallback pattern. Child SWF (SWF7) loads into _level2 via existing getURL2 infrastructure. Removed from ignored_tests.txt. SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN moved from blocked/ to complete/.
  - **xml_load PASS (2/2)** — Same XML.load() implementation. Loads whataload.xml from embedded data, parses XML, fires onLoad(true). Removed from ignored_tests.txt.
- **Latest fixes (2026-04-07, session 2)**:
  - **sound_id3 PASS (633/633)** — Full ID3v2.3 tag parser: frame headers, Latin1/UTF-16/UTF-8 text encoding, COMM frame array collection, friendly-name aliases (genre, artist, album, etc.). valueOf override returns undefined for Flash ID3 object semantics (id3==undefined true, typeof=="object"). soundFireCallback updated to pass success=true arg. id3 property getter with Place 0 pattern support. SOUND_ID3_PLAN moved to complete/.
  - **sound_id3_prop PASS (138/138)** — Same ID3 implementation. Tests id3 property access lifecycle across Place 0/1/2 patterns (pre-set, during onID3, during onLoad).
- **Latest fixes (2026-04-07)**:
  - **localconnection improved (74→433/579, 12.8%→74.8%)** — Full LocalConnection protocol implementation: channel registry, connect/send/close/domain with real semantics, message queue with Ruffle-compatible snapshot delivery (send-time vs delivery-time checks), onStatus callback dispatch, method invocation on receivers. Remaining 146 lines require child SWF communication (avm1child/avm2child). LOCALCONNECTION_PLAN moved from blocked/ to incomplete/.
  - **Array index function call fix** — `actionCallMethod` on ARRAY with numeric method name (e.g., `arr[1]()`) now correctly looks up the array element and calls it as a function. Previously fell through to pushUndefined. General runtime fix affecting any test using `arr[N]()` patterns.
- **Latest fixes (2026-04-06, session 4)**:
  - **movieclip_methods_with_loaded_image PASS (4/4)** — `actionDelete2` now checks current MovieClip's `dynamic_props` (mirroring Ruffle's Target scope), with fall-through to global var_map cleanup for root MC. Fixed `delete onEnterFrame` in onEnterFrame handlers. Removed from ignored_tests.txt.
  - **movieclip_state_values removed from ACCEPTED_DIFFS** — now fully passing (114/114). Removed from ignored_tests.txt. LOADMOVIE_REMAINING_PLAN moved from blocked/ to complete/.
- **Latest fixes (2026-04-06, session 3)**:
  - **movieclip_state_values PASS (114/114)** — Image loading via loadMovie. PNG/JPEG children detected by magic bytes in verify_output.py, synthetic MovieEntry with swf_version=0 generated. Runtime: image dims stored on MovieClip, _width/_height/getBounds/getRect/pixelBounds return image dimensions, getSWFVersion returns -1. LOADMOVIE_MULTI_SWF_PLAN moved to complete/.
- **Latest fixes (2026-04-06, session 2)**:
  - **netstream_play_flv_screen PASS (0/0)** — FLVPlayback component crash fix: safety checks in object.c `getProperty`/`getPropertyWithPrototype`/`findPropertyRaw` reject corrupt ASObjects (num_used > 16384). Root cause: FLVPlayback's `createVideoPlayer` called with NULL this, leading to corrupt pointer dereference in addProperty setter chain.
  - **ScreenVideo decoder** — `screenvideo_decode_frame()` decodes FLV Screen Video codec (block-based zlib-compressed BGR). `flv_decode_first_frame()` extracts first video keyframe from FLV container. Decoded RGBA stored in `g_video_frames[]` for future headless rendering.
  - **VIDEO_PLAYBACK_PLAN created** — 3/5 phases complete. Remaining: Video display object integration + headless rendering.
- **Latest fixes (2026-04-06)**:
  - **netstream_play_flv PASS (21/21)** — FLV playback via onStatus event dispatch. FLV container demuxer (header + AMF script tag parsing), NetStream state machine (play/seek/pause), frame-based event scheduling. Frame loop exit condition fix (past-end-of-frames check).
  - **netstream_seek_flv PASS (25/25)** — seek() fires Seek.Notify synchronously, pause() returns undefined, onMetaData dispatched from FLV script tag.
  - **FLV_PLAYBACK_PLAN moved to incomplete/** — 2/3 tests pass (netstream_play_flv_screen now also PASS).
- **Latest fixes (2026-04-03, session 2)**:
  - **asfunction PASS (11/11)** — Hyperlink click handler for `<a href="asfunction:...">` in text fields. Nested sprite text field initialization fix (`findDisplayEntryInParent`). Function resolution with correct `this` binding (MC vs _global).
  - **edittext_ime_focus_lost PASS (7/7)** — IME preedit/commit event pipeline (verify_output.py → swf_core.c → action.c). Composition state tracking. Deferred onChanged from replaceSel.
  - **PIXEL_TEXT_LAYOUT_PLAN complete** — all 4 phases done (char layout, asfunction, drag select, IME)
- **Latest fixes (2026-04-03)**:
  - **Drawing API gradient rendering fixes** — Three bugs fixed in beginGradientFill/lineGradientStyle: (1) focal type upgrade applied to linear gradients, (2) varToDouble garbage for string args, (3) linearRGB ramp stored in sRGB instead of linear color space. Image outliers: movieclip_begin_gradient_fill 77089→10943 (86% reduction), movieclip_line_gradient_style 32510→6053 (81% reduction). See `SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/RENDERING_PIPELINE_COMPARISON.md`.
  - **libtess2 tessellation** — Replaced Drawing API fan triangulation with constrained Delaunay (libtess2 library). Added adaptive bezier flattening (1/4/8/16 segments based on curvature).
  - **Gradient coordinate normalization** — Inverse gradient matrix now outputs [0,1] UVs matching Ruffle's conventions.
  - **displacementmapfilter_mappoint_throw_error PASS (13/13)** — valueOf throw propagation in mapPoint setter. Local setjmp exception handlers around tsArgToDouble_ctx coercion; state commits before re-throw. Moved ExceptionState types earlier in action.c.
- **Latest fixes (2026-04-02)**:
  - **bitmap_data_colortransform image PASS** (0 outliers, max diff 4) — Flash bug: colorTransform with only aMult > 1 has no effect. Added early-return check.
  - **bitmap_data_copypixels image PASS** (0 outliers, pixel-perfect) — Three fixes:
    1. MAX_DYNAMIC_BITMAPS 32→64 (test needs ~48 texture layers)
    2. copyPixels restructured with two-path logic: transparent alpha bitmap (OOB skip, modulation, blend when mergeAlpha||!dest_transparent) vs no-alpha/opaque-alpha (blend when src_transparent&&!dest_transparent || mergeAlpha)
    3. Non-transparent alpha bitmaps ignored for alpha computation (matching Ruffle)
  - **BITMAPDATA_RENDERING_PLAN completed** — all 6/6 image tests now passing
- **Latest fixes (2026-04-01, session 4)**:
  - **global_proto_decls blocker reclassified** — "constructor/__proto__ DONT_ENUM conflict" is a Ruffle vs Flash difference: Ruffle makes Object.prototype methods ENUMERABLE by default and sets constructor as own property on all objects, while Flash uses DONT_ENUM and inherits constructor. See RUFFLE_VS_FLASH_DIFFERENCES.md.
  - **AsBroadcaster function own_props** — g_ab_addListener/removeListener/broadcastMessage now have own_props (constructor + __proto__) + selective prototype creation (addListener/removeListener get prototypes, broadcastMessage does not)
  - **global_proto_decls improved (742→742)** — no net line change from session 3 total, but blocker understanding clarified
- **Latest fixes (2026-04-01, session 3)**:
  - **global_proto_decls improved (551→742)** — System.IME method own_props + no_lazy_prototype, System.security (PolicyFileResolver + 5 method stubs + sandboxType READ_ONLY + __constructor__), System.capabilities (27 new properties), Object.prototype reordering + toLocaleString, Object constructor own_props flags, function enumeration __proto__ chain walking, constructor inheritance filtering
  - **global_proto_decls_delete improved (283→287)** — IME method own_props alignment
- **Latest fixes (2026-04-01, session 2)**:
  - **global_proto_decls improved (276→551)** — ColorTransform/Point/Rectangle virtual properties, flash.filters (order + 75 virtual props + clone inheritance + __constructor__), BitmapData (own_props order + prototype reorder + 4 virtual props), TextRenderer own_props, System (6 new props + rewrite), System.IME (6 methods + 8 constants + flag fixes)
  - **global_proto_decls_delete improved (255→283)** — filter order alignment, clone on BitmapFilter.prototype (CONFIGURABLE), constructor deleted from subclass prototypes
  - **Gnash misc-mtasc: 4/9 passing** — hello, enum, exception, implementsOpTest all PASS
- **Latest fixes (2026-04-01)**:
  - **color image test PASS** — alpha blend state fix (SrcAlpha→One for alpha channel), max diff 48→1
  - **Stage.width/height initialized to FRAME_WIDTH/FRAME_HEIGHT** — was 0, causing Drawing API layout bugs (movieclip_setmask 202400→10096 outliers)
  - **_global plain property resolution** — actionGetVariable now finds plain properties on _global in root context (enables Gnash misc-mtasc AS2 class resolution)
  - display_object_properties, mask_reapply, frame_size_*, movieclip_create_text_field image tests confirmed passing
  - focusrect_swf5: 9/12 captures pass (3 fail due to focus rect rendering as solid fill instead of outline)
- **Latest fixes (2026-03-31, session 2)**:
  - global_proto_decls improved (250→276) — Point/Matrix/Rectangle/ColorTransform prototype enumeration order, geometry constructor own_props UNDEFINED placeholder fix
  - ensureBuiltinPrototypeProps + ensureCtorOwnProps now handle UNDEFINED placeholders correctly
  - Investigated near-miss tests: native_objects_swf6 (Flash vs Ruffle difference), tab_ordering_properties_tab_index_edge_case (conflicting expectations), movieclip_library_state_values (already accepted diffs)
- **Latest fixes (2026-03-31)**:
  - netconnection_close PASS (39/39) — NetConnection connect/close state machine + onStatus dispatch
  - sound_load_start PASS (3/3) — loadSound with embedded MP3 data registry lookup
  - sound_multiple_load PASS (1/1) — loadSound replaces previous load
  - sound_duration_position_props PASS (290/290) — getPosition, duration/position native getters, onID3/onLoad/onSoundComplete lifecycle
  - global_proto_decls improved (237→250) — Transform.prototype 5 READ_ONLY properties
  - global_proto_decls_delete (255→255) — Transform.prototype CONFIGURABLE flag fix
  - sound_id3_prop improved (1→8), sound_id3 improved (11→17) — bonus from onID3 dispatch
  - Sound playback simulation: processSoundPlayback in frame loop, hasPlayingSounds exit condition
- **Latest fixes (2026-03-29, session 2)**:
  - bitmap_data_fillrect image PASS (0 outliers) — fillRect negative dimensions + removed bare Rectangle global
  - BitmapData.loadBitmap(exportName) — full implementation with defineBitmap char_id metadata, R/B byte swap
  - bitmap_data_colortransform image: 78561→726 outliers — loadBitmap working, remaining 2× precision issue
  - copyPixels alpha bitmap path (6-arg form), merge() method implementation
  - bitmap_data_copypixels: 190726→188581 outliers (partial progress)
- **Latest fixes (2026-03-29, session 1)**:
  - bitmap_data_pixeldissolve PASS (1075/1075) — Feistel network PRNG implementation
  - bitmap_data_perlinnoise image PASS (0 outliers) — W3C SVG feTurbulence port
  - bitmap_data_pixeldissolve_image image PASS (0 outliers) — same Feistel implementation
  - bitmapdata_applyfilter_colormatrix image PASS (0 outliers, max diff 1) — ColorMatrixFilter constructor fix
  - bitmap_filters SEGFAULT→MISMATCH (~496/548) — filter clone, property validation, mc.filters, NULL stub fix
  - Added --asan flag to verify_output.py for crash debugging
- **Latest fixes (2026-03-28)**:
  - movieclip_create_text_field image PASS (0 outliers) — fixed createTextField negative dimension rendering
  - Headless glyph rendering pipeline — device font tessellation via bundled Noto Sans TTF + stb_truetype
  - edittext_tag_indent/edittext_stylesheet: glyphs now render (still fail on text layout/color)
- **Latest fixes (2026-03-26)**:
  - array_constructor PASS (Array.join HOLE→"undefined" fix)
  - array_properties PASS (same fix)
  - external_interface_toxml_basic PASS (same fix)
  - global_array PASS (same fix)
  - tab_ordering_properties PASS (tabIndex coercion, previous fix now confirmed)
  - string_relational_compare: runtime_error→output_mismatch (verify_output.py UTF-8 error handling)
- **Latest fixes (2026-03-15)**:
  - text_blocks_clicks PASS (DefineText bounds for _droptarget)
  - issue_2030 PASS (MC.attachBitmap stub)
  - unload_nested_child PASS (nested MC click fix, recursive child unload detection, deferred UNLOAD in catch_up_mode)
  - target_clip_removed PASS (char_id guard in upgrade_sprite_initialized)
  - issue_2084 PASS (nested attachMovie with registerClass — onLoad queue, initObject ordering)
  - coerce_to_object_monkeypatch PASS (primitive auto-boxing, addProperty getter lookup, this fallback to _global)
  - clone_sprite_edittext_dynamic PASS (TF clone property copy, rotated bounding box)
  - bitmap_data_draw_cliprect PASS (BitmapData.draw() with inverse matrix transform + clipRect)
  - bitmap_data_copypixels PASS (alpha compositing in copyPixels mergeAlpha=true)

## Crashes and Errors

No crashes or segfaults remain. All previous crashes have been fixed.

## Remaining Filtered Failures

> **SUPERSEDED (2026-06-19).** The "0 filtered failures" below reflected the
> 648/654-test snapshot (CI `035950cf`). Upstream has since grown the suite to
> **701 tests**, adding real failures. Current state (CI `1bef9e7b1`): **21
> non-ignored filtered failures**, fully triaged in
> `SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/NEW_UPSTREAM_AVM1_TRIAGE.md` (infra-blocked AMF/FileReference/multi-SWF
> clusters + a handful of tractable candidates: `coerce_to_primitive_resolve`,
> `virtual_property_special_recursion_swf6/double_swf6`, `set_property_values/*`,
> `array_unshift`/`array_reverse`). The four `watch_special_recursion_*`
> segfaults were fixed this session. The text below is retained for history.

### (historical, CI `035950cf`) Remaining Filtered Failures: 0

The 34 raw fails not in the filtered set are in `ignored_tests.txt` (accepted diffs documented in `ACCEPTED_DIFFS.md` / `RUFFLE_VS_FLASH_DIFFERENCES.md` / `RUFFLE_COMPAT_TWEAKS.md` / `FLASH_BUGS_REPLICATED.md`).

### `bitmap_data_thorough/*` final status (20 sub-tests, all effectively pass)

Plan moved to `SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/complete/BITMAP_DATA_THOROUGH_PLAN.md`. Final breakdown:

| Status | Count | Notes |
|--------|-------|-------|
| PASS (100%) | 17 | colorTransform, compare, constructor, copyChannel, fillRect, floodFill, getColorBoundsRect, getPixel, getPixel32, hitTest, merge, noise, paletteMap, scroll, setPixel, setPixel32, threshold |
| ruffle_matched | 2 | copyPixels (94.3%), perlinNoise (98.8%) — diff sets are strict subsets of Ruffle's (historical snapshot; paletteMap moved to PASS once the `& 0xFF` mask was dropped for FP32 — s29) |
| Ignored / accepted | 1 | pixelDissolve (97.2%) — Flash-specific Feistel coercion, Ruffle panics so no `output.ruffle.txt` for promotion |

## Near-Passing Tests (previously)

All previously near-passing tests (146 tracked through the pipeline) are now fully passing — see `SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/SESSION_NOTES.md` and git history for details. The new near-passing list above is a different set, dominated by the `bitmap_data_thorough` split.

## FrameLabelEntry compile_fail (FIXED)
202 tests had stale `FrameLabelEntry` typedef in generated tagMain.c conflicting with tag.h. Fixed by removing the stale typedefs from all generated files.

## Plan Implementation Status

### Completed plans
| Plan | Tests Passing |
|------|--------------|
| IMAGE_PLAN_01 | display_object_properties, color (trace); 2/31 image tests |
| BITMAPDATA_RENDERING | 6/6 image tests pixel-perfect (colortransform, copypixels, fillrect, perlinnoise, pixeldissolve, colormatrix) |
| DATE_PLAN | 8+ tests; `date` at ~99.2% |
| TRY_CATCH_PLAN | `try_catch_finally` 118/118 |
| MATH_PLAN | 4/4 |
| ENUMERATION_PLAN | 5/5 |
| XML_PLAN | 26/26 active tests |
| ARRAY_METHODS_PLAN | All tests |
| OBJECT_WATCH_PLAN | 4/4 |
| STRING_PLAN (Phases 1-4) | 4/4 method tests + string_ops_swf6 |
| TEXTFIELD_PLAN | 62/62 |
| WITH_SCOPE_PLAN | 2/2 |
| PARSING_FUNCTIONS_PLAN | 3/3 |
| COLOR_OBJECT_PLAN | extends_native_type |
| GEOMETRY_CLASSES_PLAN | transform, local_to_global partial |
| STAGE_PLAN | 7/7 |
| STAGE_FRAME_PROPS_PLAN | 9/9 |
| INPUT_EVENTS_PLAN | 40+ tests |
| SELECTION_PLAN | 454/454 |
| OOP_SUPER_EXTENDS_PLAN | 9/9 |
| REGISTERCLASS_PLAN | 16/16 |
| PROTOTYPE_OBJECT_PLAN | 11/12 (remaining: recompiler MTASC nested function bug) |
| NATIVE_INTROSPECTION_PLAN | 4/5 (remaining: ignored diffs) |
| TIMER_PLAN | 2/3 (timeout deferred) |
| FOCUS_SYSTEM_PLAN | 7/7 |
| TAB_ORDERING_PLAN | 16/16 |
| DRAG_DROP_PLAN | 4/4 |
| LOADVARIABLES_PLAN | 3/4 (remaining: log_fetch infra) |
| ASNATIVE_ASNEW_PLAN | 34/34 + 34/34 |
| ASSETNATIVEACCESSOR_PLAN | assetnativeaccessor + assetnativeaccessor_ids PASS |
| BUTTON_PLAN | 14/14 |
| SWF_VERSION_SEMANTICS_PLAN | 5/5 |
| THIS_BINDING_PLAN | 5/5 |
| EXTERNAL_INTERFACE_PLAN (Phases 1-3) | 6/7 (Phase 4 blocked: no JS env) |
| MOUSE_EVENTS_ADVANCED_PLAN | 7 tests |
| LOCKROOT_PLAN | 29/29 |
| PRIMITIVE_COERCION_ADDPROPERTY_PLAN | 17/17 |
| DEFAULT_NAMES_PLAN | 52/52 |
| SCRIPT_HALTING_PLAN | 15/15 + 5/5 + 29/29 |
| CUSTOM_CLIP_METHODS_PLAN | 4/4 |
| GETTEXTSNAPSHOT_CONSTRUCTOR_PLAN | 112/112 |
| FOCUS_FOCUSRECT_PLAN | 4/4 (1237 lines each) |
| SOUND_CLASS_PLAN (Phase 0) | register_class_with_sound, sound |
| SOUND_ID3_PLAN | 633/633 + 138/138 |
| NATIVE_OBJECTS_UPDATED_PLAN | swf7 115/115, swf8 115/115 (swf6 114/115 accepted) |
| UNLOAD_PLAN | 5/6 (unload_nested_child now PASS) |
| DISPLACEMENTMAPFILTER_PLAN | 13/13 |
| TELLTARGET_PLAN | 20/22 (2 accepted/ignored) |
| DRAWING_API_RENDERING | mask_with_drawing IMAGE PASS; gradient outliers reduced 80-86% |
| PIXEL_TEXT_LAYOUT_PLAN | 3/3 (asfunction, edittext_drag_select, edittext_ime_focus_lost) |
| SWF5_XML_EVENT_HANDLER_CONTEXT_PLAN | 2/2 + xml_load 2/2 |
| VECTOR_PATH_HITTEST_PLAN | 329/338 (9 accepted diffs) |
| FLV_PLAYBACK_PLAN | 3/3 trace + headless image pixel-perfect |

### Blocked plans
| Plan | Status | Blocker |
|------|--------|---------|
| GLOBALS_PLAN (Phase 8) | 23/30 pass | Enumeration order + 20 missing globals |
| MOVIECLIP_PLAN | 27 tests pass | loadMovie, pixel hitTest |
| CLONE_DUPLICATE_PLAN | 4/8 pass | Textfield mouse events |
| LOADMOVIE_PLAN | 32/35 pass | mcl_replace_root accepted diffs |
| ROOT_REPLACEMENT_PLAN | 1/4 pass | MTASC class support + cross-version scope |
| HIT_TESTING_PLAN | 5+ pass | movieclip_hittest_shapeflag now accepted diffs |
| LOADMOVIE_REMAINING_PLAN | **4/5 COMPLETE** | Moved to complete/ (1 accepted diffs) |
| DRAWING_API_RENDERING | 3 tests improved | Focal radial precision, edge anti-aliasing (see SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/RENDERING_PIPELINE_COMPARISON.md) |
| RUNTIME_SETMASK | **COMPLETE** | Moved to complete/ (masking infra done; image diff is Drawing API edge AA) |

## Recommended Work Order (updated 2026-05-07)

The AVM1 filtered suite is at 100.0% effective pass — zero outstanding
filtered failures. Useful next targets are in *other* suites (line-level
numbers from the same CI run):

- **`from_gnash/actionscript.all`** (133/190 effective, 70.0%): near-passing
  candidates are Number-v5..v8 (gnash float-to-string rounding), Selection-v6/7/8
  (selection-API edge cases), ExternalInterface-v8 (object enumeration order).
- **`from_gnash/misc-mtasc.all`** (8/9): only `levels` fails — needs multi-level
  SWF loading (`_level5`, `_level87`, `_level99`).
- **`from_gnash/misc-swfmill.all`** (15/18): three timeline-tag-order failures
  (`tags_after_last_showframe`, `jump_to_prev_block`, `trace-as2/root_onload`).
- **`from_shumway/avm1`** (45/47, 95.7%): `doactionorder` and `moviecliploader`
  both fail on timeline execution order (load events vs. parent frame scripts).

### Remaining non-filtered failures (41 tests in ignored_tests.txt)
Permanently ignored (accepted diffs, Ruffle-vs-Flash differences, infrastructure
blockers). No actionable work.

### Remaining blocked work (from blocked/ plans)
- **GLOBALS_PLAN Phase 8** — BLOCKED by enumeration order + missing globals.
- **MC_REMOVAL_LIFECYCLE_PLAN** — call() early termination, SetTarget on removed base_clip.

### Dependency Blockers (plans blocking other plans)
- **LOADMOVIE_PLAN**: 32/35 core tests PASS. loadmovie_registerclass PASS. mcl_replace_root accepted diffs.
- **FOCUS_SYSTEM_PLAN**: 7/7 PASS. TAB_ORDERING_PLAN fully complete (16/16).
