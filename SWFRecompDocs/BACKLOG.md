# Backlog

Known issues, deferred work, and bugs noted but not yet exercised by a
failing test. Add an entry when you find something worth coming back
to but not worth fixing right now. Remove it when fixed (or when it
turns out to be irrelevant).

**One line per item.** Subsystem heading + bullet with short title,
file:line if applicable, 1-2 sentences body. Date of entry in
parentheses at the end. Sort within each section by date (newest
first).

## What does NOT belong here

- **Parity gaps between graphics-native and NO_GRAPHICS.** CI already
  produces `_results/results_graphics_diff.md` per suite, which lists
  every test that flipped status. Use those during a session; don't
  mirror them here. (This is why the envisioned
  `_investigation/swf_c_parity_backlog.md` never got built.)
- **Test-output divergences with a documented explanation.** Those go
  in `ACCEPTED_DIFFS.md` / `RUFFLE_VS_FLASH_DIFFERENCES.md` /
  `RUFFLE_COMPAT_TWEAKS.md` / `FLASH_BUGS_REPLICATED.md`.
- **In-flight work.** Use a plan doc under `SWFRecompDocs/plans/` for
  anything you're actively designing/executing on.

## Runtime — frame loop / exit gates

- **`swf_core.c` root-stopped exit gate ignores long-lived
  subsystems.** `swf_core.c:1433-1454` breaks the loop when
  `is_playing=0` and no playing sprites/timers/enter-frame handlers/
  events/pending-MCL, but does *not* consult `hasActiveNetStreams()`,
  `hasPlayingSounds()`, or `hasClipEnterFrameHandlers()` the way the
  quit-swf gate at `swf_core.c:1056-1065` does. Currently masks bugs
  (early exit silently terminates the subsystem before it can
  produce wrong output) rather than breaking tests; uncovered while
  diagnosing `avm1/netstream_seek_flv` (2026-05-11) — see playbook
  gotcha #15 for the symptom signature.

## Browser-WASM — rendering

- **Gradient capacity: one ramp per ROW caps a movie at `maxTextureDimension2D`
  gradients** (8192 on SwiftShader and the WebGPU defaults, 16,384 on real GPUs).
  Castle Hero has 47,509: before `a39a8ab0c` its gradient texture was invalid
  on every device (black canvas); now the rows clamp and the gradients past
  the last row draw as garbage (black or blue blobs in its preloader). Fix:
  pack N ramps per row (`sample_gradient`'s textureLoad coordinate + the static
  and dynamic uploads). `SWFRecomp-CC-history:SWFRecompDocs/status/bitmap-pool-layer-cap.md` §8. (2026-09-11)
- **Stage-sized render targets, the displacement-map texture and `flashbang.c`
  are not planned against the device's texture limits.** Everything else is
  (`SWFRecomp-CC-history:SWFRecompDocs/status/bitmap-pool-layer-cap.md` §3). A canvas over
  `maxTextureDimension2D` (8192 by default) would still make invalid targets.
  After an unforeseen creation failure, the downstream invalid-object errors
  still flood natively; they are capped at 8 lines in the browser. Swapping in
  the dummy view on failure would keep the bind group valid, but the error
  callback is asynchronous in the browser. (2026-09-11)
- **Headless-Chromium WebGPU needs `--enable-features=Vulkan
  --use-vulkan=swiftshader` to present; unverified on a CI runner.** With the
  usual `--use-angle=swiftshader` headless flags, Chromium loses the device at
  the first canvas present (no shared-image backing for the WebGPU swapchain on
  ANGLE-SwiftShader GL). The runtime now survives that, but draws nothing. The
  Vulkan flags give a live device and real pixels on this box, on Chromium 1194
  and 145. Not yet tried on GitHub's ubuntu image, and no headless page check
  runs in CI (`tools/browser-test/webgpu_headless_smoke.py` is the check to
  wire). Also still open: the 1–4 unhandled rejections at the moment of loss are
  emdawnwebgpu's glue (upstream text in
  `SWFRecomp-CC-history:SWFRecompDocs/status/browser-webgpu-device-lost.md` §8). (2026-09-11)
- **Attached-clip morph shapes can't ratio-interpolate per-instance.**
  Morph interpolation is a per-CHARACTER pre-pass into a SHARED vertex
  buffer run over the ROOT display_list only (`tag.c` ~5802);
  `render_display_list` / `render_single_object` draw attached/nested
  morph shapes at `morph_start_offset` (ratio 0). So a morph clip
  reached via `render_attached_child` (attachMovie'd) can't show its
  animated in-between frames, and two on-screen instances of the same
  morph character would collide on the shared buffer. Surfaced by
  Metanet "N"'s particles (DefineMorphShapes animated by per-frame
  ratio): the current N fix (`c9d729168`) sidesteps it —
  `natural_oneshot` "pfx*" particles keep their frame-0 appearance and
  just self-remove on lifetime end (no animation, but no corruption +
  the fps/leftover-line wins). **Proper fix:** per-instance morph
  interpolation — interpolate verts at each instance's `obj->ratio` into
  a dynamic vertex region per draw (like the drawing-API
  `dyn_vtx_staging` path) instead of the shared per-character buffer.
  USER-CONFIRMED current behavior is "good enough for N"; do the proper
  fix when a game needs faithful nested/attached morph animation.
  (2026-06-27)
- **A morph shape's hitTest bounding box is its START bounds and does not
  follow the ratio.** `ng_computeBoundsFromDL_matrix` (and every other bounds
  walk) calls `ng_getCharBounds`, which returns what `tagDefineMorphShape`
  recorded — the START rectangle. `ng_getCharBoundsForRatio` exists and IS used
  by the shape-accurate morph hit test's own fallback, but the AABB fast reject
  in FRONT of that walk is not ratio-aware, so a morph placed at a high ratio
  can be rejected before its outline is ever compared. Surfaced while building
  `regression/avm1_parent_child_morph`, which works around it by giving the
  morph a START rectangle that contains its END one. Cheap fix: give the bounds
  walks the entry's `ratio` and route them through `ng_getCharBoundsForRatio`.
  (2026-09-04)

## Browser-WASM — player identity

- **The Emscripten build cannot see the browser's OS, so it reports Linux.**
  `MOCK_PLATFORM` (`action.c`, mirrored in `avm2_globals.c`) picks the player
  platform at compile time from `_WIN32` / `__APPLE__`, which is correct for
  native builds but meaningless for WASM: the real host is the *browser's* OS,
  not the build machine's. The `__EMSCRIPTEN__` arm defaults to Linux, matching
  Ruffle-web, which reports `LNX 32,0,0,0` on every host. Fix: read
  `navigator.platform` (or `navigator.userAgentData.platform`) at startup and
  set the four strings at runtime rather than via `#if`. Affects `$version` on
  the root plus `System.capabilities.version`/`os`/`manufacturer` and the AVM2
  `serverString`, i.e. anything a real SWF sniffs to branch on platform.
  Native builds and all graded tests are unaffected (tests pin `MOCK_PLATFORM`
  explicitly). (2026-09-22, session 20)

## Native windowed graphics (assessment: `reference/native-windowed-graphics-assessment.md`)

- **flashbang backend: delete or fold into render_webgpu.c.** Second
  SDL3-GPU renderer (`src/flashbang/`, 993 lines) with shaders frozen at
  Nov 2025, a Vulkan+glslc toolchain the primary path avoids, weaker
  input, no CI; render_webgpu.c already serves all three surface configs.
  Still the default CMake graphics branch — flip that when removing.
  (2026-07-23)
- **Playable native windowed AVM1 game ≈ Medium, 3 steps.** Build wiring
  (S — `build_test.sh --graphics native` omits sdl3webgpu.c + SDL3/Dawn
  link; SDL3 vendoring itself was repaired in `8d843cd8e`), keyboard
  events → AVM (S — native SDL pumps are ESC-only; mouse already works),
  SDL3 audio sink (S-M — native `audio_output_*` arm is an empty stub).
  Also: native pacing is vsync-only, SWF frameRate ignored. (2026-07-23)

## AVM2 — GC / memory

- **Reevaluate the two accepted GC leak residuals** when requirements
  change (e.g. truly indefinite/overnight browser sessions, or a game
  that churns listener-bearing orphans). (1) `fn_scope` over-retain,
  ~1.03 KB/tick in RWK gameplay: freeing at closure sweep is a PROVEN
  UAF (`avm2_op_newactivation` aliases the chain as `method_scope` in
  activation vtables — memory `avm2-raw-alloc-reclamation`); the real
  fix is refcounted or GC-traced scope chains, a dedicated project.
  (2) Orphan display objects WITH event listeners never die: the
  enterFrame broadcast registry (`avm2_events.c g_broadcast`) is
  deliberately STRONG (Ruffle's is weak) so listener-bearing orphans
  tick deterministically under `AVM2_GC_STRESS=1`; weakening it would
  regress orphan tests (memory `avm2-weak-orphan-registry`). Current
  burn rates (~1.85 MB/min RWK worst case, ≈1.85 GB headroom → 16+ h)
  make both harmless today; revisit if headroom shrinks or session
  lengths grow. (2026-07-18)

## AVM2 — performance

- **Seedling's first `Game.update` after a level load takes ~10 s: the
  generic value helpers cost ~100× a JIT per operation in a hot AS3
  loop.** Profiled on the shipped `seedling_original` build (a
  `--profiling-funcs` relink of the same objects; name section stripped
  = the pinned bytes) with the CDP sampling profiler at ~205 µs. The
  frame is FlashPunk's one-shot `check()` pass: every `Tile.check()`
  makes four `Entity.collide("Tile", …)` calls and `collide` walks the
  whole Tile type list, so L12 (2,400 tiles) does ~11.7 M AABB tests in
  one frame — the quadratic is the game's. The 10 s is ours: 77 % of the
  frame is runtime helpers called from the compiled loop body —
  property gets through the inline cache 38.5 %
  (`avm2_op_getproperty_static_ic` `SWFModernRuntime/src/avm2/avm2_ops.c:798`
  2.16 s, `resolved_get` 1.59 s, `avm2_value_vtable`
  `avm2_class.c:1640` 0.34 s), boxed numeric add/coerce 15.9 %
  (`avm2_op_add_values` `avm2_value.c:970`, `coerce_to_primitive`,
  `coerce_to_number`), type checks 12.8 % (`avm2_value_is_of_type`
  `avm2_class.c:1733`, `coerce_to_class`, `coerce_to_type_mn`); the
  compiled body itself (`abc0_m96`) is 21.9 %; allocator + GC 1.5 %;
  E4X 0 %. Measured cost per inner iteration ≈ 800 ns (p4d's L0 boot
  pass: ≈ 980 ns); the same loop as plain JS on V8 ≈ 7.5 ns (`jitcontrol.mjs`).
  Candidates, unmeasured: keep unboxed Numbers/ints through `add`
  on the locals the loop touches; a monomorphic fast path in the
  property-get IC for a slot on a sealed class instance; hoist the
  `is_of_type` checks the loop repeats per element. Nothing in
  Archipelago-CC's gates drives this frame (the tier and wasm gates
  drive p4d, whose boot pass is 0.33 s), so this is a game-speed item,
  not a gate. Evidence: `tools/divergence/perf/seedling_c4_2026-09-14/`
  (`demo-load.cpuprofile` and `p4d-boot.cpuprofile`, deleted in `db8023b5e`; recover with
  `git checkout db8023b5e^ -- tools/divergence/perf/seedling_c4_2026-09-14/`; `results.txt` and the
  phase/JIT-control scripts); the write-up is Archipelago-CC's plan
  `NewDocs/plans/seedling-headless-webgpu-plan.md` §23.1.3. (2026-09-14)
  **Update 2026-09-16 (`2973513c4`):** the property-get share is fixed —
  counters showed 99.97 % IC *hits*, and inlining the slot hit took the frame
  12.2 → 8.7 s (1.41x, same-session headless A/B). Still open, each ~2.2 s of
  the remaining frame and counted: `add` of Number+int (19.96 M per frame,
  none take `add_values`' same-kind arms) and `coerce Entity` (11.93 M at
  superclass depth 1). `SWFRecomp-CC-history:SWFRecompDocs/status/seedling-collide-hotloop.md` §7.
- **`Sound.play` decodes the whole mp3 synchronously on the main
  thread.** `sound_play` (`SWFModernRuntime/src/avm2/avm2_media.c:663`) →
  minimp3 (`src/audio/audio.c`): the music starting in Seedling's first
  `Game.update` costs 0.75 s on p4d's boot frame (58 % of it) and 0.52 s
  on the demo's. Same profile as above. Candidates: decode lazily per
  buffer from the audio callback, or decode once off-thread/at load.
  (2026-09-14)

## Multi-SWF (loaded children)

- ~~**The child-movie char-id offset list is hand-maintained and known
  incomplete.**~~ **DONE 2026-09-03.** The list is gone. The recompiler now
  wraps every character id it emits in `CHARID(...)` (identity macro in
  `SWFModernRuntime/include/libswf/tag.h`, emitted by `charId()` in
  `SWFRecomp/src/swf.cpp`), so `generate_child_movie_file` does **one**
  value-keyed substitution — reaching struct-initialiser fields
  (`FramePlacement.char_id`, `SpriteFrameScriptEntry.char_id`) that no
  call-name-keyed scheme could see. Completeness is now detected rather than
  hoped for: `scripts/check_charid_wrapping.py` derives the char-id argument
  positions and struct field indices from the runtime headers and hard-fails
  `generate_child_movie_file` on a bare integer literal in one. Anchored by
  `regression/avm1_parent_child_sprite_meta`. Two corrections to the entry
  this replaces: `tagSetSpriteLabels` was NOT broken (it takes no
  `app_context`, so no regex ever matched it, and its raw registration happened
  to be the only one with that key — it worked by accident, and two movies with
  sprites at the same raw id would have shadowed each other); and the old
  regexes **offset char id 0**, turning every Modify `PlaceObject2` in a loaded
  child into a place of character 1000 — 0 is the "no character" sentinel and
  is now excluded. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/child-movie-charid-wrapper.md`. (2026-09-03)
- ~~**The AVM1 and AVM2 child-character-id strides disagree.**~~
  **DONE 2026-09-03.** One stride, owned by the recompiler. `charId()`
  (`SWFRecomp/src/swf.cpp`) adds `Config::char_id_base` to every character id
  the TAG pipeline emits, alongside the ABC/AVM2 emissions that already had
  it, and the harness's `CHARID()` substitution is gone (the wrapper is still
  emitted — `scripts/check_charid_wrapping.py` keys on it). `char_id_base`
  now means what `config.hpp` always said it meant.
  **Stride ruling: 1000, unifying DOWNWARD**, because the AVM1 dictionary is
  `INITIAL_DICTIONARY_CAPACITY` = 8192 and a 10000 stride puts the FIRST
  child's characters past it. Anchored by
  `regression/avm2_parent_child_symbol_stride` (a lock — no trace-visible
  repro of the disagreement exists, since AVM2 never reads the AVM1
  dictionary) and `regression/avm1_parent_child_modify_place`. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/child-charid-stride-unify.md`. (2026-09-03)
- **The dictionary bound is checked against a CONSTANT in places, and against
  the growable variable in others.** `tag.c` grows `dictionary` with
  `ENSURE_SIZE(..., dictionary_capacity, ...)` and mostly bounds-checks
  against that variable — but `tag_stubs.c` (NO_GRAPHICS / HEADLESS, whose
  `swf_core.c` never grows the array at all) checks
  `char_id >= INITIAL_DICTIONARY_CAPACITY` at :414/:883/:1511 and indexes
  `dictionary[cid]` UNGUARDED at :1509, and `action.c`'s three button-MC
  probes (:54533, :55121, :55189 — every build mode, not just no-graphics)
  compare against the constant too. tag.c's own browser-WASM-only arms
  (:9628, :9647, :10190, :10204) do the same. So any character id at or above
  8192 reads back as "no such character" in code that looks bounds-safe, and
  in NO_GRAPHICS worse than that. Nothing trips it today — the stride is 1000
  and the corpus has at most two children — but it is what caps a child at
  999 characters, and it is the work item for whoever needs to raise the
  stride. (2026-09-03)
- ~~**`embedded_bitmap_for_char` never consults child movies.**~~
  **DONE 2026-09-03**, and it was three defects with two layers each, not one
  six-line loop. The table fall-through the entry described is necessary and
  **not sufficient**: every embedded-asset constructor keys on
  `avm2_display_char_for_class`, whose `g_symbol_map` is built once at stage
  build from the MAIN movie's SymbolClass rows, so a child-defined asset class
  resolved to char **0** and never reached any payload table. Both layers are
  load-bearing (reverting either alone puts `child:pix` back to `0x0`). The
  same two-layer miss was then reproduced and fixed on the other two embedded
  tables — `[Embed(mimeType="application/octet-stream")]` -> `ByteArray`
  (`avm2_bytearray.c` `ba_native_init`, read `length 0`) and `[Embed]` MP3 ->
  `Sound` (`avm2_media.c` `sound_ctor` / `sound_data_for_char`, read
  `length 0`). Ruling: these key on the **defining** movie, the opposite of the
  transform-table case, because the thing looked up is a payload and both ends
  of the lookup are already the class's own movie. `import_assets` 3/3 and
  gnash `attachImported`/`attachExtImported` confirmed unmoved. Anchored by
  three new rows in `regression/avm2_parent_child_symbol_stride`. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/child-embedded-asset-lookup.md`. (2026-09-03)
- ~~**A loaded AS3 child's timeline-placed characters never get their
  SymbolClass class** (`avm2/loader_duplicate_class` 32/48).~~ **DONE
  2026-09-11**, and the cause was not the MAIN-only `g_symbol_map` that session 18's
  diagnosis blamed. `class_for_char` already fell through to every child's
  `symbol_classes` and found the row by id. It then resolved the class NAME in
  the ROOT domain, and a child loaded with the default `LoaderContext` defines
  its classes in a FRESH domain, so the lookup returned NULL and the character
  came up a bare `MovieClip`. The key is (char id, domain of the placing movie
  INSTANCE), per Ruffle's `preload_symbol_class`. It cannot come from the
  tables, because one SWF loaded twice shares one `Avm2MovieTables` across two
  domains. The domain now rides on each display object
  (`Avm2DisplayObjectExt.movie_scope`: stamped on a loaded root, inherited by
  every timeline child, and taken from the class's own ABC file for a
  script-created symbol instance). 48/48 in both modes. Anchored by
  `regression/avm2_parent_child_symbolclass_domain`, whose `script:` rows grade
  the arm the corpus test does not. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/avm2-child-symbolclass-binding.md`. (2026-09-11)
- **A loaded child's `SimpleButton` has no states.** `button_data_for_char`
  (`avm2_display.c`) scans `avm2_generated_buttons` only. It has no
  `g_child_movies` fall-through, although `Avm2MovieTables` carries `buttons`.
  So a child's `DefineButton2` instantiates as a `SimpleButton` whose every
  `button_create_state` returns NULL. Found by code reading while threading
  `movie_scope` through `button_create_state`; not yet reproduced, and no corpus
  test is known to grade it. (2026-09-11)
- ~~**`_x` on a loaded child's TAG-PLACED clip reads uninitialized memory.**~~
  **DONE 2026-09-03.** It was an out-of-bounds read, not an unwritten field: a
  display entry's `transform_id` indexes the transform table of the movie whose
  TAG placed it, and every AVM1 reader indexed the MAIN movie's
  `transform_data` — `float transform_data[1][16]` for an MTASC parent with no
  timeline content, so a child's tid 1 read past the end. `ng_cache_transform`
  now records the placing movie's table on the entry
  (`DisplayObject::place_transform_data`) and the readers go through
  `ng_entryTransformData`. `regression/avm1_parent_child_modify_place` pins
  `_x`/`_y` and now DISCRIMINATES on the char-id-0 sentinel as well. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/child-placed-clip-uninit.md`. (2026-09-03)
- ~~**A loaded child movie's timeline never advances past frame 0.**~~
  **DONE 2026-09-03**, and the entry's own framing was half wrong. The per-tick
  child-movie playhead already existed (`g_level_advance` /
  `actionAdvancePlayingLevels`), was already wired into both main loops, and
  `MovieClipLoader.loadClip` already registered clip targets with it. What was
  frozen was the DIRECT `loadMovie` path alone: its registration carried an
  extra `loads[i].is_level &&`. Dropping that gate is the core of the fix.
  Around it: the playhead's frame cursor AND play flag live on the advance-table
  entry (the only per-LOAD thing there is), routed to explicitly at four sites
  that all used to fall through to the ROOT's `is_playing` -- `actionStop` /
  `actionPlay` reached from the movie's own frame script, and the `stop`/`play`
  arms of `actionCallMethod` reached as `holder.stop()` from the parent (which
  stopped the ROOT); a load no longer runs two of the movie's frames on its load
  tick (direct clip loads only -- see the next entry); and two further defects
  fell out. The recompiler's end-of-movie wrap emission (`next_frame = 0;
  manual_next_frame = 1;`) is the MAIN movie's globals and a child reaching its
  last frame rewound the PARENT (guarded in the runtime at all three
  `MovieEntry` frame-call sites -- the harness strips the sibling
  `quit_swf = 1;` but never saw this one); and registering the playhead AFTER
  the movie's frame 1 overwrote a `stop()` in that frame (the preloader shape;
  hoisted ahead of `frame_funcs[0]` in both loader paths). Anchored by three
  new fixtures -- `regression/avm1_child_timeline_advance`,
  `avm1_child_timeline_holder_stop`, `avm1_child_timeline_frame1_stop` -- each
  asserting a per-tick SEQUENCE with negative controls in both directions.
  AVM1 only; AVM2 `Loader.load` was never frozen (its AVM1 children run on
  `g_avm1u2`, which already loops). **Looping is NOT part of this** -- see the
  next entry. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/child-timeline-advance.md`. (2026-09-03)
- ~~**A loaded movie does not LOOP, because it does not own its display
  children.**~~ **DONE 2026-09-03** -- and it did NOT need per-movie display
  lists. A loaded movie now wraps from its last frame to its frame 1 (Ruffle
  `determine_next_frame` -> `NextFrame::First`), clearing its own display
  children on the way. Ownership is one field on the display entry --
  `DisplayObject::placed_by_holder`, the HOLDER whose frame tag placed it,
  written at the two new-entry `PlaceObject2` sites from
  `actionCurrentChildMovieMC()` -- not a private `sprite_display_list`.
  **Deviation from the entry this replaces: the field records the holder, not
  `g_current_movie_id`.** The two disagree for the same file loaded into two
  different holders, which is one movie id but two independent playheads;
  looping is a per-LOAD question. Two defects fell out of the audit: the clear
  has to walk BOTH the active list and the global one, because the driver swaps
  to a timeline-clip holder's private sprite list but neither loader does (so
  such a movie's frame 1 is in one list and its frames 2..N in the other -- a
  pre-existing asymmetry); and the driver's copy-out **resurrected a playhead
  that `unloadMovie` had unregistered mid-frame**, the same class as the
  predecessor's `stop()` write-back bug, now fixed by re-reading the live slot.
  Anchored by `regression/avm1_child_timeline_loop` (two out-of-phase loaded
  movies, so every wrap is a live over-clearing control) plus the deliberate
  flips of `avm1_child_timeline_advance` and `avm1_child_timeline_holder_stop`,
  whose park rows the predecessor wrote as a lock to be broken. CI corpus-clean
  in BOTH modes at `82f27e5f9`, `categories=full`, `images=false` -- graphics
  run `33833019835` (4365 effective, +0, every bucket unmoved) and no-graphics
  run `33835560435` (4366, +0); `regression` 81/81 in both. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/per-movie-display-list-ownership.md`. (2026-09-03)
- **Per-movie display-list ownership (Route 1) is a SUB-ARC, and its shape is
  now measured.** The brief's decisive question -- what
  `avm1/movieclip_invalid_get_bounds_1..8` actually read from `display_obj` --
  has one answer: **the onEnterFrame eligibility gate** (`action.c:37058`),
  whose `enterframe_eligible` flag is armed by a display-list walk that a
  loaded movie's root is not in. The runtime already had the escape hatch for
  the identical `_levelN` case (`actionIsLoadedLevelRootMC`); widening that one
  predicate is two lines and recovers six of the eight. (All eight PASS
  today: they regress only once a loaded holder is given a `display_obj`,
  i.e. under item (2), so item (1) is its prerequisite, not a fix owed to
  the corpus now.) So the 48
  `display_obj != NULL` sites do NOT need a different predicate -- 47 were
  never the problem. Three work items remain, in order: (1) widen the
  predicate; (2) make the loaders swap for clip targets like the driver does,
  and fix the fallout (`getBounds`'s loaded-child fallback becomes dead code,
  `unloadMovie` must clear a list it now owns, the two-list clear collapses to
  one); (3) the hard one -- **the swap is call-scoped, not movie-scoped**.
  `avm1/swf{5_to_6,6_to_5}_cross_call` was bisected to the direct-`loadMovie`
  swap alone and then instrumented: the child calls back into `_root.onLoaded()`
  during its own frame 1, so the parent's whole test block runs INSIDE the swap
  and resolves names against the child's list. A single global `display_list`
  pointer cannot express ownership while two movies' code is on the stack, so
  either name resolution takes its list from the clip being resolved against,
  or the swap is pushed down to the placement/lookup sites. `_levelN` has
  carried the same hazard all along, ungraded. Detail:
  `SWFRecomp-CC-history:SWFRecompDocs/status/per-movie-display-list-ownership.md` §1-2. (2026-09-03)
- **Our MovieClipLoader load completes a tick later than Flash's.** A loaded
  movie used to run TWO of its frames on its load tick (the loader calls
  `frame_funcs[0]`; the per-tick driver runs in the same tick right after it).
  Direct `loadMovie` clip targets now get one frame per tick; `_levelN` and MCL
  targets deliberately keep the double step, because removing it breaks
  `from_shumway/avm1/moviecliploader` -- `num_frames = 3`, and it only reaches
  its loadee's `loadee frame 2` because of the double step. So the double step
  is compensating for a load that lands a tick late. Fixing the load timing
  would let `armed` apply uniformly. Also open on the same paths:
  `holder.gotoAndStop(n)` does not target the loaded movie's frames (the
  `ng_goto*` entry points need a `CHAR_TYPE_SPRITE` dictionary character and a
  loaded holder has none), and a second load into the same holder does not
  clear the first movie's children -- now
  CHEAP to fix, since `actionRegisterChildMovieAdvance` replacing an entry is
  the exact moment and `actionClearChildMoviePlacements` is the exact call;
  left undone deliberately in slice 6 (a behaviour change on the
  `mcl_replace_root_*` / `load_cancel_*` cluster with no fixture demanding it).
  (2026-09-03)
- ~~**A loaded child movie does not render at all — the renderer has no
  per-movie tables.**~~ **DONE 2026-09-04.** A loaded child's shapes reach the
  GPU with per-movie bases, and its solid, gradient and bitmap fills all sample
  the right rows. Three re-basing strategies, because the three kinds of index
  are known at three different moments: the vertex offset is baked into the
  CHARACTER at `tagDefineShape` (one site instead of the ~10
  `renderer_draw_shape` calls); the colour / gradient / bitmap indices are baked
  into the VERTEX at combine time, because a fill style's style word is written
  at recompile time and no draw-time argument can reach it; and `transform_id` /
  `cxform_id` are re-based at PLACEMENT time inside `ng_cache_transform`, which
  all 14 `tagPlaceObject*` sites already funnel through — that single write
  makes the id a combined-table index for all ~45 of its readers without
  touching one of them (keyed on `g_active_transform_data`, the only signal that
  tracks the placing movie through both the loaders and `exec_sprite_frame`).
  **The entry's own correction: the growable static slot table with a re-entrant
  finalize is NOT needed and would have been the wrong answer.** The set of
  movies a build can load is fixed at link time, so every child's bitmap count
  and sizes are static data: the recompiler now emits `bitmap_descs[][4]` beside
  the pixels and `ng_predeclareChildBitmaps()` fills the child slots between
  `renderer_init` and the root's `tagInit`, leaving `build_static_bitmap_pools`
  dimensioned exactly once with no growth and no texture freed under a recorded
  draw. And there IS a trace-visible assertion for the shape half, which slice
  4's ruling (correct for bitmaps) had been generalised too far: `path_data` is
  a second per-movie geometry array read by `shape_hit_test.c`, so
  `mc.hitTest(x, y, true)` on a child's shape tested the ROOT's outline. Anchored
  by `regression/avm1_parent_child_render` (5 hitTest rows, 2 of which flip, plus
  a 4-square tolerance-0 image comparison) and
  `regression/avm1_parent_child_bitmap_fill` (pixels only). CI corpus-clean in
  BOTH modes, `categories=full`, `images=false` — graphics `33849507561`
  (4367 effective, every bucket +0) and no-graphics `33854435965` (4368, +0);
  totals 4492 -> 4494 graded, the +2 being the two fixtures. One deliberate
  `images=true` run (`33857494837`) moved the pixel baseline **+1 beyond those
  fixtures, 0 regressions**: `import_assets/avm1_imports_avm1` flipped
  fail -> pass, attribution confirmed by a local revert A/B (17755 outliers
  reverted, 459 with the slice) while the run's two other movers measured
  IDENTICAL both ways and belong to the 16-day gap since the previous images
  run. That test is the correction to this entry's own framing: an
  `ImportAssets` character is DEFINED by the child, so it hits the same
  `tagDefineShape` re-base a `loadMovie`'d one does — the `import_assets` suite
  is a standing canary for this mechanism. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/per-movie-render-tables.md`; what it does NOT cover is
  §5 there and the next four entries here. (2026-09-04)
- ~~**Static text and morph shapes in a loaded child still draw the root's
  glyphs.**~~ DONE 2026-09-04 (multi-SWF slice 8). `text_data`,
  `text_char_codes` and `glyph_data` are combined in EVERY build mode (the CPU
  glyph hit tester and TextSnapshot read them in NO_GRAPHICS too);
  `morph_end_shape_data` / `morph_end_color_data` in graphics builds only,
  matching `color_data`. `tagDefineText` re-bases `text_start`,
  `transform_start` and `cxform_id`; `tagDefineMorphShape` re-bases
  `morph_end_offset`, `morph_color_start` and `morph_end_color_start`;
  `tagDefineFontGlyphBase` re-bases the font's glyph base. Two arrays needed
  their CONTENTS re-written at combine time as well (a `text_data` row is a
  glyph index, a `glyph_data` row is a vertex offset), and the SOLID style
  word's high half — the morph END colour index — joined the style-word
  re-base. Three readers were the §2 trap again: `textfield_glyph_render_cb`
  bounded a raw-symbol read with the COMBINED length,
  `shape_hit_test.c`'s static-text branch read three raw symbols with
  re-based ids, and `textSnapshotCapture` read two. Both arms have
  trace-visible assertions and a fixture each
  (`regression/avm1_parent_child_text`, `..._morph`); the morph one exposed a
  defect the array grep could not see — `ng_record_morph_path` never recorded
  the defining movie's `path_data` table, so a child's morph hit-tested the
  ROOT's outline. CI corpus-clean in BOTH modes, `categories=full`,
  `images=false`: graphics `33864764556` (4369->4369, every bucket +0),
  no-graphics `33868110233` (4370->4370); totals 4494->4496 graded, the +2
  being the two fixtures, `regression` 84/84 -> 86/86. Local sweep of the 348
  tests that bundle a second SWF: 0 regressions, 0 gains. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/child-static-text-and-morphs.md`. (2026-09-04)
- ~~**An AVM2 (Loader-loaded AS3) child's shapes still do not render.**~~
  **DONE 2026-09-04** (multi-SWF slice 9). The reason was bigger than a missing
  base: `ng_buildMovieRenderTables` had exactly two call sites,
  `swf.c::swfStart` and `swf_core.c::runSWF`, both AVM1 entry points, so on the
  AVM2 boot no combined table was ever built. It is now called from
  `runSWF_avm2` at the earliest point that satisfies BOTH AVM1 orderings
  ("before any define tag re-bases an offset" = `resolve_shape_geom` at place
  time; "before the renderer reads app_context's tables" = `avm2_render_init`),
  with `ng_predeclareChildBitmaps()` one line after `avm2_render_init` as
  `swf.c:1719` does. `resolve_shape_geom` adds the defining movie's
  `shape_vert_base` / `morph_end_vert_base`, found by pointer-comparing the
  character's `Avm2MovieTables` against the generated registry; `shape_geom_for`,
  `statictext_for` and `avm2_display_char_is_defined` gained the
  `g_child_movies` fall-through; and the raw-symbol readers in
  `avm2_display.c` / `avm2_cpu_raster.c` went to the combined tables with the
  established NULL fallback. **Two corrections to the site list this entry
  carried.** (a) A FOURTH MAIN-only lookup was load-bearing and unlisted: the
  generic display allocator resolved a class to its character through
  `char_for_class`, whose `g_symbol_map` holds the MAIN movie's SymbolClass
  rows only — so a child's own `new Art()` of its embedded symbol produced an
  EMPTY sprite, and every geometry fix was invisible until that line moved to
  `avm2_display_child_char_for_class` (gated on `g_child_movie_count > 0`).
  (b) AVM2 static text needed **no base**: a child's `Avm2StaticGlyph` rows
  live in the CHILD's `static_glyphs` array and `glyph_start` is numbered from
  0 there, so it is a REGISTRY lookup keyed on the `Avm2StaticTextData*`
  pointer, not an index re-base. Also forced: `color_data`, `gradient_data`,
  `uninv_mat_data` and both morph END tables move to ALL build modes, because
  `avm2_cpu_raster.c` is reachable in NO_GRAPHICS via `BitmapData.draw` and
  would otherwise read the ROOT's arrays at a child's index (`cxform_data` and
  `bitmap_data` stay graphics-only — nothing outside the renderer indexes
  them). Anchored by `regression/avm2_parent_child_render`: `chd:in`
  false->true (`hitTestPoint`, the triangle walk) and `chd:px` ffffff->ff
  (`BitmapData.draw` + `getPixel`, the only trace-visible read of a fill
  COLOUR) in BOTH modes, plus a tolerance-0 image comparison that moves 22964
  outlier channels -> 96. CI corpus-clean in BOTH modes, serial,
  `categories=full`, `images=false`: graphics `33883489039` (4371->4371, every
  bucket +0), no-graphics `33879642365` (4372->4372); totals 4496 -> **4497
  graded**, `regression` 86/86 -> 87/87; local sweep 87/87 in both modes, zero
  upstream drift. **One caveat worth carrying:** the FIRST graphics run
  (`33875683111`) reported `from_shumway/as3-loader/bug1157243/empty` as
  pass -> output_mismatch with EMPTY output. It is not reproducible (200 serial
  + 240 parallel runs of the built binary, 24 `verify_output` runs with the
  slice, 32 on the reverted tree — zero failures) and the slice is provably
  inert on that test at runtime, so it is recorded as an intermittent in the
  closeout's §8, not as a regression. Also: a `-f single_test=empty` dispatch
  FAILS for an unrelated reason — that job resolves a bare name against `avm1/`
  only, and this test lives in `from_shumway/as3-loader/bug1157243/`. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/avm2-child-render-arm.md`; ~~§7 there is what it does
  NOT cover (AVM2 static text is implemented but ungraded — its fixture needs
  the `avm2_static_text/build_statictext.py` splice run against
  `child.swf`)~~ — **graded 2026-09-04 by slice 10, see the next entry; §7
  now closes at 6/6**. (2026-09-04)
- ~~**The AVM2 child static-text lookup ships ungraded.**~~ **DONE 2026-09-04**
  (multi-SWF slice 10). `avm2_display_static_glyphs_for()` — the registry keyed
  on the `Avm2StaticTextData*` pointer, which answers which movie's
  `static_glyphs` array a run's `glyph_start` indexes — had no test behind it
  because mxmlc cannot emit a placed `DefineText`. `regression/avm2_parent_child_static_text`
  is that grade, and slice 9's code **was correct as shipped**: no defect found,
  no runtime or recompiler source changed. Built by the predecessor's recipe (a
  parameterised copy of `avm2_static_text/build_statictext.py` splices a
  DefineFont3 + DefineText + PlaceObject2 into BOTH mxmlc bases) plus one
  addition it did not name — a differing glyph CODE grades `StaticText.text`,
  but the second reader (`avm2_cpu_raster_statictext` via `BitmapData.draw` +
  `getPixel`) needs a differing COLOUR and PEN X too. Parent: glyph 'A', red,
  pen 200 twips; child: glyph 'B', blue, pen 4200. Both runs sit at
  `glyph_start` 0 / `glyph_count` 2 of their own array, so a read against the
  ROOT's array lands on real in-bounds data. Both graded rows run in BOTH build
  modes (ordinary AS + the unconditionally-compiled CPU raster), so no image
  comparison was needed. **Three child arms were reverted individually** rather
  than wholesale, so each row is attributed: reverting
  `avm2_display_static_glyphs_for` moves `chd:txt` BB->AA **and** `chd:px`
  ff->ffffff; reverting `statictext_font_by_id`'s child fall-through moves
  `chd:txt` BB->null **alone**; reverting `statictext_for`'s moves both. Two
  additions to the predecessor's §5 reader table: (a) there are **two** font
  lookups on this path — `avm2_display.c statictext_font_by_id` serves
  `StaticText.text`, `avm2_text.c font_by_id` serves the raster — and they are
  independent, neither masking the other; (b) unlike the shape path, **the
  reachability half was already covered here** (`chd:kids` stays 1 under all
  three reverts), because a timeline placement resolves through
  `timeline_for_char` on the loaded root rather than through the MAIN-only
  SymbolClass map — so all three probes land on the lookup layer. CI
  corpus-clean in BOTH modes, serial, `categories=full`, `images=false`:
  graphics `33890031783` (4372->4372, every bucket +0), no-graphics
  `33893826974` (4373->4373); both `completed success`, `regression` 87/87 ->
  **88/88** in both, totals 4497 -> **4498 graded**. Nothing could have moved —
  no runtime or recompiler source changed. **The brief's baselines were one run
  stale**: read fresh, graphics at `91c7c99f1` is 4372 not 4371, and the +1 over
  `9925cac7c` is exactly `from_shumway/as3-loader/bug1157243/empty` going
  output_mismatch -> pass — the intermittent slice 9 adjudicated, moving as its
  472 local runs predicted. **The graphics corpus total is intermittent-dependent
  by ±1**; re-read the results branch rather than carrying a number forward.
  Closeout: `SWFRecomp-CC-history:SWFRecompDocs/status/avm2-child-static-text-grade.md`.
- **A loaded child whose stage HEIGHT differs from the root's renders shifted.**
  The recompiler bakes the y-flip into every vertex as `FRAME_HEIGHT - y`, per
  movie, so a 200-high child loaded into a 400-high parent is 200 px off. Both
  render fixtures use equal stage sizes. Untested and unmeasured; the fix is
  either a per-movie flip applied at combine time or a per-movie stage matrix.
  (2026-09-04)
- ~~**Browser-WASM does not re-base a loaded movie's placement ids.**~~
  **DONE 2026-09-04**, and both halves of the entry's framing were wrong. The
  "moot until browser-WASM advances a loaded movie at all" premise was
  understated, not mistaken: browser-WASM did not **load** a child movie at
  all. Every loaded-movie drain — `actionFirePendingDirectLoads`,
  `actionProcessDeferredFailedLoads`, `actionAdvancePlayingLevels`,
  `actionFirePendingLoadInits` — lives inside `swf.c`'s `#ifdef
  OFFSCREEN_RENDER` block (`:1034`-`:1331`), and `tagShowFrame`'s two
  `actionFirePendingLoadInits` calls are inside `NO_GRAPHICS ||
  OFFSCREEN_RENDER` arms, so there was no fallback. Measured in a browser
  before any fix: not one frame of the child ever ran. Fixed by giving the
  browser-WASM arm the same drains in the same order. **And the re-base itself
  was one site, not "several".** Of the seven `ng_cache_transform` calls behind
  that gate, six sit inside blocks the browser never executes (button-state
  preservation, backward-goto survives-rewind, cross-frame sprite REPLACE, two
  ratio arms) — the browser takes its own parallel arms at `tag.c:9002` /
  `:10049`, which already called it. The one real gap was `tagPlaceObject2`'s
  `char_id == 0` timeline-Move arm, where the raw `transform_id` assignment ran
  but the `ng_cache_transform` funnel that re-bases it did not, so a loaded
  child's every Move indexed the ROOT's transform rows: `holder.a._x` read
  10, 10, 0, 0 where native reads 10, 20, 30, 30. All seventeen graded
  behaviours of the ten-slice arc now reach browser-WASM, four of them
  pixel-identical to their Ruffle goldens. Both edits are preprocessor-identical
  in both CI modes (proven with `cpp`). Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/browser-wasm-loaded-child-parity.md`. Harness:
  `tools/browser-test/child_probe/`. (2026-09-04)
- ~~**`MovieClipLoader.loadClip` in browser-WASM is code-complete but
  unprobed**~~ — PROBED 2026-09-04, and it **works**. An MTASC parent
  `loadClip`ping a hand-built 3-frame child into a `createEmptyMovieClip`
  holder produced the same events in the same order as native
  (`onLoadStart` → `c1` → `onLoadInit` → `c2` → `c3`), the same child display
  children and the same end state. Two residues, neither in the MCL path
  itself:
  - **A one-tick phase offset on the ROOT's `onEnterFrame`**, not on the load:
    the browser fires an extra enterFrame tick before the child's frame 2, so
    `t1` reads `cf:0 b:undefined` where native's `t1` already reads `cf:2`, and
    every later row is shifted by one. Rows converge from `t3`. Belongs to the
    browser frame-loop phase family (`browser_wasm_frame_func_rerun`,
    `mcl_load_timing`). Not promoted to a fixture because a stable expectation
    needs that phase settled first.
  - **An MCL-loaded holder reports `_totalframes` 1** while its `_currentframe`
    walks 1→3 — in BOTH builds equally, so not a browser gap. The
    direct-`loadMovie` fixtures read `tf:5` correctly, so MCL's registration is
    not setting the holder's frame count. FIXED 2026-09-11, entry below.
  - **The probe's `onLoadInit h cf:0` was a bug too, not Flash behaviour.**
    Ruffle reads `_currentframe` **1** in `onLoadInit`, because the loaded
    movie's first frame has run by then, and 0 only in
    `onLoadProgress`/`onLoadComplete` before it. Measured with the local
    exporter and confirmed in `loader.rs` (`movie_clip_loaded` fires only for
    clips that have run their first frame). Fixed with the `_totalframes` entry
    below. (2026-09-11)
  Detail: `SWFRecomp-CC-history:SWFRecompDocs/status/browser-root-side-gaps.md` §6.
- ~~**`MovieClipLoader.loadClip` leaves the holder's `_totalframes` at 1.**~~
  **DONE 2026-09-11.** The MCL drain (`actionFirePendingLoadInits`) wrote the
  frame counts onto its target only for a ROOT replacement or an image, while
  the direct-`loadMovie` drain always did. A `createEmptyMovieClip` holder
  therefore kept its own `tf:1 fl:1` forever, and read `cf:0` at `onLoadInit`,
  until the per-tick driver first advanced it. Now the Pre-phase writes
  `totalframes`/`framesloaded` (and clears `load_failed`) next to the existing
  `byte_size` write, and Phase 2 sets `currentframe = 1` before the movie's
  frame 1, mirroring the direct path. `getBytesLoaded`/`getBytesTotal` read
  `byte_size` and were already right. Anchored by
  `regression/avm1_mcl_holder_totalframes` (with a direct-`loadMovie` holder as
  the negative control). Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/avm1-mcl-holder-totalframes.md`. (2026-09-11)
- **MovieClipLoader's `onLoadStart` does not see Ruffle's loading state.**
  Ruffle puts the target into an "initial loading" movie before `onLoadStart`
  (`loader.rs` `load_initial_loading_swf`), so the handler reads
  `_totalframes` 0, `_framesloaded` 0, `getBytesLoaded()` 0 and
  `getBytesTotal()` 0. The real movie replaces it before `onLoadProgress`. Our
  MCL Pre-phase writes the loaded movie's values before Phase 1 fires
  `onLoadStart`, so the handler reads them early (`tf:4 fl:4 bl:35 bt:35` on
  a 4-frame, 35-byte child). The byte half predates the `_totalframes` fix.
  No corpus test reads these inside `onLoadStart`. Grading it needs care:
  `from_gnash/actionscript.all/MovieClipLoader-v5..v8` assert on
  `getProgress()` bytes inside the handlers. Scratch probe and Ruffle trace:
  `SWFRecomp-CC-history:SWFRecompDocs/status/avm1-mcl-holder-totalframes.md` §2. (2026-09-11)
- ~~**`_root._currentframe` reads `undefined` in browser-WASM**~~ and
  ~~**`typeof` a root-placed named bare `DefineShape` is `object`**~~ — DONE
  2026-09-04. **One owner for both, and it was neither the playhead nor
  display-object identity: `_root` was a TextField.** `root_movieclip`'s static
  initializer set `.ng_textfield_idx = -1` inside a
  `#if defined(NO_GRAPHICS) || defined(OFFSCREEN_RENDER)`, while the field is
  declared unconditionally — so every build defining neither macro got C's
  implicit `0`, which means "static textfield #0", and `MC_IS_TEXTFIELD(root)`
  evaluated TRUE. That single predicate gates exactly the four wrong rows:
  `_currentframe` / `_totalframes` / `_framesloaded` are the only members in
  `actionGetMember` carrying `&& !MC_IS_TEXTFIELD(mc)`, and `actionTypeof`
  answers `"object"` for a MOVIECLIP when `MC_IS_TEXTFIELD(mc) &&
  g_swf_version >= 6`. Scope was browser-WIDE — an ordinary single-movie SWF
  with no child at all — and wider than the browser: `-DUSE_WEBGPU` with
  neither macro is also what `build_test.sh` passes for the **native windowed**
  player, so every live-render configuration was affected and only the two
  headless CI harnesses were not. With identity fixed, the brief's original
  lead turned out to be a REAL second defect it had been hiding: `swf.c`'s
  natural-advance `root_movieclip.currentframe` sync sat inside the tick's
  `#ifdef OFFSCREEN_RENDER` with no parallel arm (`cpp -P -DUSE_WEBGPU` counts
  0 writes vs OFFSCREEN's 1), so `_currentframe` then read `1` forever;
  hoisted out of the gate, OFFSCREEN byte-identical. The goto family needed
  nothing — `action.c` compiles 5 of its 13 root-`currentframe` writes in the
  browser, and a hand-built probe driving `gotoAndStop` / `nextFrame` /
  `prevFrame` matched the native oracle exactly. Graded by
  `regression/avm1_root_identity_and_playhead` (all five columns flip on
  revert, in the BROWSER harness — the corpus cannot see either defect) and by
  `avm1_parent_child_bitmap_fill`'s `ctl:` row. Closeout:
  `SWFRecomp-CC-history:SWFRecompDocs/status/browser-root-side-gaps.md`.
- **The browser-WASM arms added to `swf.c` exclude the native windowed
  player.** `#if defined(__EMSCRIPTEN__) && !defined(OFFSCREEN_RENDER)` guards
  the loaded-movie drains and the pending-removal finalize + dead-child
  reclaim, but a native `build_test.sh --graphics` build defines neither
  `__EMSCRIPTEN__` nor `OFFSCREEN_RENDER`, so it gets none of them. Same shape
  of hole as the root-initializer bug above, one gate over. Unmeasured.
  (2026-09-04)
- **`flashbang_upload_bitmap`'s offset bug is fixed but untested.** The SDL3
  backend read `((u32*)context->bitmap_data)[bitmap_pixel]` — the start of the
  array — for every bitmap, so every bitmap after the first uploaded the first
  one's pixels. Fixed 2026-09-03 in passing when the call started taking a
  pointer. Nothing in CI grades flashbang (see "flashbang backend: delete or
  fold into render_webgpu.c" above), so the fix is unverified beyond
  inspection. (2026-09-03)

## Tooling — build scripts

- ~~**Graphics and no-graphics disagree on exactly one test.**~~ **CLOSED
  2026-09-04 (session 18, `78ab05fda`).** `swf_core.c:1544-1548` drains the
  orphaned-action queue before the frame advance; `swf.c` never did, so the
  graphics loop ran one surplus root frame. Ported outside every mode `#ifdef`
  (swf.c has the timer/MCL drains twice). `gotoFrameFromInterval2` is
  `ruffle_matched` in both modes on CI (`33939123188` / `33943558051`); mode
  parity is complete. Sibling `gotoFrameFromInterval` is workflow-excluded on
  purpose (`ruffle-tests.yml --exclude`): two 0.0001 ms setIntervals with no
  minimum-interval floor in `timer.c` — a 10 ms floor is the lead
  (`SWFRecomp-CC-history:SWFRecompDocs/plans/session18-fanout-reports/w2-avm1-goto-report.md`).
- **`$version=` is still in the divergence harness's `NOISE_PATTERNS` and no
  longer needs to be.** `tools/divergence/divergence_test.py:57` filters the line
  on the 2026-05-24 finding that it is "pure platform metadata; can never
  match" — true then, because we hardcoded `WIN` and Ruffle hardcodes `LNX`.
  Since `19ba53372` both sides agree under `MOCK_PLATFORM`, so the filter is
  now **suppressing a real comparison**: a genuine `$version` divergence
  against the Ruffle oracle would be silently swallowed. Remove the pattern and
  re-run a game capture to confirm it stays quiet. General point worth keeping:
  a noise filter outlives its cause, and every one still in the list is a
  comparison the harness has given up. (2026-09-22, session 20)
- **`SWFRecomp/build/run-SWFRecomp.sh` hardcodes the LIVE tree's binary.** The
  wrapper is untracked (`build/` is gitignored) and its only line is
  `exec <live repo root>/SWFRecomp/build/SWFRecomp "$@"` (an absolute path), so any
  worktree-based build that goes through the wrapper silently runs the live
  tree's recompiler instead of its own. Harmless whenever the two binaries
  agree — which is how it has gone unnoticed — and silently wrong the moment a
  worktree carries a recompiler change, i.e. exactly when a worktree is being
  used to isolate one. No tracked script calls the wrapper (checked
  2026-09-11), so only hand-typed commands can hit this. (2026-09-03)
- **The recompiler treats `--help` as a config-file path** and aborts on a toml
  parse error rather than printing usage. (2026-09-03)

## Deferred test failures

- **`avm2/edittext_align` intermittent segfault after byte-correct output
  (60/60) in graphics CI.** Seen once (run 30053137733, 2026-07-23);
  passed the 5 prior CI runs and 4/4 locally. This is the exact
  SIGABRT/segfault-after-correct-output signature of case-v6 (entry
  below), which sat mislabeled as a "CI flake" for two months and was
  actually 3 heap bugs — and was DETERMINISTIC under ASAN where bare
  runs were ~50/50. If it recurs even once: do not triage-and-move-on;
  run `verify_output.py --test=edittext_align --mode=graphics --asan`
  first. (2026-07-23)

- ~~**`from_gnash/actionscript.all/case-v6` CI-only flake.**~~ FIXED
  2026-05-30. Was never CI-environment-specific — it was a real
  heap bug masked by heap layout. `case-v5` reproduced the same
  SIGABRT-after-correct-output locally in `--mode=graphics`; ASAN
  pinned three distinct OOBs (all fixed): (1) `compose_children`
  read CPU `transform_data[]` at a runtime-allocated dynamic GPU
  transform slot (no CPU backing) for the gnash `_xtrace_win` trace
  overlay; (2) `textfield_glyph_render_cb` indexed the `glyph_data`
  global for a metrics-only/built-in font with no outlines; (3) the
  load-bearing one — a heap-use-after-free in the variable map:
  `actionSetVariable`/`actionDefineLocal` freed an `old_hash`
  `ActionVar` still owned by `var_array` (SWF≤6 case-folded
  `_LEVEL0`/`_level0` collide to one hashmap key but get distinct
  `var_array` slots), leaving a dangling slot that `freeMap` reads.
  Guarded the free with `variableIsArrayOwned`. case-v5 + case-v6
  now 10/10 in graphics, both still pass NO_GRAPHICS, ASAN clean
  (only pre-existing `u16_concat` Dejagnu leaks). (2026-05-30)
- ~~**The EditText border's bottom-right corner is binary, where Flash's is
  63 % covered.**~~ **CLOSED 2026-09-22 (session 20, `6cf74920c`): +11 pixel
  comparisons, `visual/edittext/edittext_caret_empty` `output.{01,02,04..12}`,
  all at 0 outliers / max diff 31 against a tolerance of 64.** Two corrections
  worth keeping. (a) **This entry named the wrong owner file.** The test is SWF
  v8 / AVM1, so its painter is `tag.c::textfield_render_cb`, not
  `avm2_render_textbox`; the agent patched the owner named here first, got a
  byte-identical render, and that is how it surfaced. Both painters are fixed.
  (b) **The fix proposed here would have REGRESSED three passing rows.** Giving
  the rects "their true fractional device extent" breaks
  `edittext_border_transform` `.01-.03` (tolerance 0), which pass *because*
  `corner_missing` drops the corner on fractional extents. The real mechanism:
  Ruffle draws one `LineStrip [0,1,2,3,0]` whose bottom and right segments
  terminate at the **centre** of the BR pixel (left half + top half = 3/4) while
  top and left run through the other three corners — goldens show BR = 95 or
  111, never 0 or 255. Ending the bottom rect half a device pixel short and the
  right half a pixel long makes them meet there; MSAA resolves 64. The
  `MSAA_SAMPLES > 1` note above was right to be doubted. `edittext_caret_multiline`
  is NOT this bug — it is a missing caret (20 px of solid black bar at three
  positions), still open and unowned. Full account: playbook §19 and
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session20-fanout-reports/w2-gfx-text-smalls-report.md`.
