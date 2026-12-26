# Near-Pass Polish Sweep Arc

Created 2026-07-30. Ranked #1 by `feature-priority-map.md` §"Re-rank
2026-07-30": **172 of the 422 remaining corpus failures (41%) are
near-passes missing ≤5 expected lines.** The board's head is polish
*density*, not a mechanism, so this arc is a triage-then-batch sweep
rather than a feature build.

Baseline: `9277e0e1b` / CI `30519577386` — corpus **3999/4421 effective
(90.5%)**, histogram `runtime_error 7`, `recomp_fail 1`, no segfault /
timeout / compile_fail bucket.

## 0. Tranche 0 method (mechanized)

Candidate regeneration (`scratchpad/near_pass.py`):

- Read `results_graphics.json` from the **19 top-level leaf suites**
  only — `avm1`, `avm2`, `from_avmplus`, `from_shumway`, the five
  `from_gnash/*`, `regression`, and the nine misc categories. The five
  *nested* `_results` dirs (`from_avmplus/as3/Vector`,
  `.../Vector/nonindexproperty`, `from_gnash/misc-ming.all/displaylist_depths`,
  `from_shumway/avm1`, `from_shumway/timeline`) are already inside their
  parents — including them double-counts tests
  (`corpus-denominator-double-counts-nested`).
- Keep every test whose `status ∉ {pass, ruffle_matched}` and
  `expected_lines - matching_lines ≤ 5`.

Result: **exactly 172 candidates**, matching the re-rank's count.

| suite | candidates |
|---|---|
| avm2 | 82 |
| from_avmplus | 48 |
| from_shumway | 21 |
| avm1 | 9 |
| mixed_avm | 6 |
| visual | 2 |
| audio / fonts / text / from_gnash misc-swfc.all | 1 each |

Gap histogram: `0:4  1:68  2:47  3:22  4:18  5:13`.
Status: `output_mismatch 168`, `runtime_error 4`.

Diffs were collected by batched local runs into `scratchpad/jobs/*.txt`.
**Sizing note for a future session:** the first attempt ran one
invocation per suite sequentially and cost ~10 min for 9 tests. Separate
`/tmp/swf_verify_*` working dirs mean *parallel* invocations are safe, so
the sweep was re-shaped into **28 eight-test batches at `-P 5`** and the
whole 172-test corpus triaged in ~12 minutes. Always pin `--tests-dir`
per suite and never run a suite without `--test` filters.

### 0.1 Ignore-listed tests still count — hard vs soft on the trace axis ★★

**Added 2026-08-12 (session 14 wave-1 board audit §2.2).** Every wave-1 audit
from s12 on — including s14's own first regeneration — reported the near-pass
window as "N rows, of which M are ignore-listed", implying the flagged rows were
out of play. **They are not.** `verify_output.py:3514` computes
`effective_pass = pass + ruffle_matched` with **no ignore filtering anywhere**,
and both ignore files say so in their own headers: *"the headline corpus figure
is the UNFILTERED effective_pass, and ignored tests are run and counted there
either way. It only fixes the filtered report."* An ignore-listed near-pass is
worth exactly the same **+1 effective** as any other row if it is winnable; at
s14 that was 16 of the 35 rows at gap ≤ 5.

So the trace axis now uses **the pixel axis's hard/soft split** (the same rule
`scripts/image_triage.py` applies to image dispositions):

- **HARD** = backed by an entry in a disposition doc (`ACCEPTED_DIFFS.md`,
  `RUFFLE_VS_FLASH_DIFFERENCES.md`) that explains why the diff is permanent.
  Unwinnable; drop it from the board.
- **SOFT** = a suite-local `ignored_tests.txt` entry with no doc backing. Still
  a **candidate** — it only affects the *filtered* report. The suite-local lists
  were seeded mechanically from directory-name prefixes before any AVM2
  implementation existed (see the `avm2/ignored_tests.txt` header), which is
  precisely the provenance that made the pixel axis introduce the split.

When a board is regenerated, resolve each flag against the disposition docs
before writing it off, and state which of the two it is. A soft flag is a
bookkeeping fact about the filtered report, not a ruling about the test.

## 1. Triage table (bucketed by CAUSE)

Ranked by yield-per-effort. "Lines" = expected−matching summed over
members.

### Ranked, takeable

| # | Bucket | Owner | Tests | Lines | Example diff |
|---|---|---|---|---|---|
| B1 | **avmplus-format VerifyError messages** — the verifier already *detects* every one of these and already carries the right `Error #NNNN` code in `fail(err, code, …)`; only the message TEXT is our own generic prose, so the tests' `e.toString()` / `e.errorID` assertions miss | recompiler (`abc_verifier.cpp`) | 9 | 18 | `verify_stack`: exp `VerifyError: Error #1023: Stack overflow occurred.` / act `VerifyError: stack overflow at op 1 (depth 2 > max_stack 1)` |
| B2 | **`Math` is neither callable nor constructible** — `Math()` must throw TypeError #1075, `new Math()` #1076. We treat Math as an ordinary builtin class, so `Math()` takes the one-arg coercion path (#1112) and `new Math()` succeeds | avm2 runtime (`avm2_number.c`) | 6 | 6 | `ecma3/Exceptions/expression_005_rt`: exp `threw TypeError: Error #1076: Math is not a constructor` / act `[object Math]` |
| B3 | **`from_shumway/timeline/nav` — PlaceObject state not AS-visible / not reset on backward nav.** Two sub-causes, same family: (a) tag-set properties never reach the AS property (`cacheAsBitmap`, `colorTransform`, `blendMode`); (b) backward navigation must *re-create* the character rather than reuse it (`matrix`, `morphShape`, `ratio`, `ratio2`). **Do not implement (b) as a blanket rule:** `ratio` expects `New object placed on frame 1: true` while `ratio2` expects `false` on the same shape of test, so the recreate decision is a precise per-field comparison, not "backward nav always recreates" | avm1+avm2 timeline / display list | 8 (+2 riders `blendmode/blendmode_1`, `blendmode_2`) | 12 (+3) | `timeline/nav/colorTransform`: exp `redMultiplier=0` / act `redMultiplier=1`; `timeline/nav/blendMode`: exp `Blend mode: invert` / act `normal` |
| B4 | **hit-testing and interactive bounds** — button/shape-level hit tests and the bounds they derive from | avm2 runtime + bounds engine | 8 | 13 | `displayobject_hittestpoint` lines 35/47: exp `false` / act `true`; `button_bounds`: exp `(x=188.8,…)` / act `(x=0,y=0,w=0,h=0)` |
| B5 | **4-byte UTF-8 → surrogate pair** — our decoder rejects astral-plane sequences and emits replacement chars | avm2 runtime string decode | 2 | 2 | `invalid_utf8`: exp `🐌` / act `������`; `stylesheet`: exp `😜` / act `��` |
| B6 | **#1081 vs #1069 on a sealed read** — avmplus routes `isAttr() \|\| !containsAnyPublicNamespace()` to #1081; `getproperty_common` only has `dynamic \|\| mn_attr`, so a non-public multiname off a *sealed* receiver wrongly gets #1069 | avm2 runtime (`avm2_ops.c:561`) | 2 | 3 | `as3/RuntimeErrors/Error1081ReadSealedErrorNs`: exp `#1081` / act `#1069` |
| B7 | **`Function.prototype.apply`/`call` arity** — `.length` is 2 and 1, we report 0 | avm2 runtime | 2 | 2 | `ecma3/Function/e15_3_4_3_1`: exp `2` / act `0` |
| B8 | **e4x `processingInstructions('@name')`** — an `@`-prefixed argument matches no PI and must yield the empty list | avm2 runtime (`avm2_e4x.c`) | 2 | 2 | `e4x/XML/e13_4_4_28`: exp `` (empty) / act `<?xml-stylesheet href='mystyle.xsl'?>` |
| B9 | **namespace-qualified property names in error messages** (the map's long-standing polish row, still live) — #1074/#1069 must print `Package1:ns1::classItem7`, and definition-name dumps must print `p1::Same` | avm2 runtime | 2 | 3 | `as3/Definitions/Variable/ConstVariables_custom1`: exp `read-only property Package1:ns1::classItem7` / act `… property classItem7` |
| B10 | **CSS `StyleSheet` colour + transform parsing** — `#rrggbb` parses to 0; a few `transform` rows disagree | avm2 runtime (`avm2_text.c`) | 2 | 7 | `stylesheet_parse_color`: exp `parsed color: ff0000` / act `parsed color: 0` |
| B11 | **avm1 charset decoding for `loadVariables`** — Latin-1 and Shift-JIS payloads decode wrong (`System.useCodepage` family) | avm1 runtime | 2 | 5 | `form_loader_encoding_3`: exp `Shift Jis: 片仮名` / act `Շɼּ` |
| B12 | **private-member access must throw** — `super.privateMethod()` → #1070, cross-class private var read → #1069; we silently succeed | avm2 runtime | 2 | 2 | `as3/Definitions/Super/SuperRuntimeError`: exp `PASSED!` / act `FAILED! expected: ReferenceError: Error #1070 got: no exception thrown` |

### Deferred with a diagnosed cause (not taken this arc)

| Bucket | Owner | Tests | Why not now |
|---|---|---|---|
| **Uncaught-error tracing re-land** (`3b401b5f9`, reverted `d1c307c51`) | avm2 runtime, 34 lines | 4 (`uncaught_error_basic`, `loader_method`, `loader_load` tail, `bitmapdata_zero_size`) + `avm2/verify_illegal_opcode`, `verify_method_info_oob`, `verify_method_info_duplicate` | The revert message names the tripwire census. Its Stage3D/ShaderJob half is now closed by the shader arc, but `BlurFilter`, `ColorMatrixFilter`, `PNGEncoderOptions`, `BitmapDataChannel`, `GraphicsBitmapFill`, `CapsStyle`, `BreakOpportunity`, `drawRoundRectComplex`, `lineBitmapStyle` are **all still absent** from the tree — the filter half belongs to the **filters arc**. Re-land it as that arc's closeout, not here. |
| **AVM1↔AVM2 cross-VM child SWF execution** | infrastructure | 6 `mixed_avm/*` + `avm1/shared_stack`, `remove_different_level`, `sandbox_type_remote`, `avm2/sandbox_type_remote`, `selection_onsetfocus_mixed_avm` | The known "multi-SWF child-frame execution" blocker plus `AVM1Movie`. Real infrastructure, not polish. |
| **Filters** | filters arc | `timeline/nav/filters`, `visual/filters/avm1_convolution_initialization`, `acid/acid-filter`, `pixelbender_effect_glassDisplace_shaderfilter` | Explicitly out of scope; needs its own scoping pass. |
| **`recursion/pcre_find_fixedlength`** | — | 1 | Documented **ceiling** (libregexp stores capture indices as bytes; the last row wants 500 real capture values). Not fixable. |
| **`from_shumway/fuzz/f404586…`** | — | 1 | Low-confidence oracle material per the re-rank. |
| **`avm2/verify_typecheck`** | recompiler | 1 | Wants real type checking (#1058/#1051/#1026), not a message reformat. Bigger than a polish batch. |

### Flagged separately, per the tranche-0 brief

**(a) `matching == expected` — extra or misordered actual lines** (a
different failure class from "missing lines"; a fix here must *remove*
or *reorder* output, so these can silently regress a neighbour):

| Test | Shape |
|---|---|
| `avm1/load_cancel_via_removemovieclip` | 4 extra lines: `MovieClipLoader.onLoadStart` / `onLoadInit` fire after the clip was removed — the load should have been cancelled. Cross-VM/child-SWF family. |
| `avm2/button_nested_frame_simple` | 12 extra lines: we keep ticking frames past the expected end (frame-loop overrun). |
| `from_gnash/misc-swfc.all/sound` | 5 extra lines: the harness's own `FAILED: TOTAL tests run: 1, expected: 2` — one sub-assertion never runs. |
| `mixed_avm/avm1_loads_avm2_doaction` | 2 extra lines explicitly marked `this shouldn't print` — the inner SWF's DoAction/DoInitAction must NOT execute. |

Also worth noting three near-passes whose actual is *misordered* rather
than missing, and which therefore belong with (a) in spirit:
`avm2/doabc_and_symbolclass_script_init_normal` (script-init order),
`avm2/subclass_superclass_linked_symbol` (super-ctor trace order),
`avm2/loader_load` + `bom` (URL-variable emission order —
`cccc=true&aaa=bbb` vs `aaa=bbb&cccc=true`, i.e. hash order, likely
RUFFLE_VS_FLASH material like `loader_load`'s already-retired lines).

**(b) Accepted-diff / RUFFLE_VS_FLASH candidates** — routed to the avm1
investigation docs rather than fixed. Candidates found: the
`loader_load`/`bom` URL-variable ordering above (hashbrown enumeration
order — `loader_load` already has a RUFFLE_VS_FLASH entry for exactly
this), and `recursion/pcre_find_fixedlength` (already documented as a
ceiling in the ByteArray/PCRE arc). No new platform-UB cases surfaced —
this sweep's failures are overwhelmingly real, fixable behaviour.

**(c) `as3/RuntimeErrors` members** — 10 candidates. Standing policy
holds: never an arc, only riders. Their causes as diagnosed:
`Error1075MathNotAFunction` and `Error1076MathNotAConstructor` ride
**B2**; `Error1081ReadSealedErrorNs` rides **B6**;
`Error1074IllegalWriteToReadOnlyProp` rides **B9**. The remaining six
(`Error1052InvalidUriPassed`, `Error1064CannotCallMethodAsConstructor`,
`Error1120CannotDeleteProperty`, `Error1050CannotConvertToPrimitive`,
`Error1117InvalidXmlName`, `Error1119DeleteDoesNotSupportXMLListOperand`)
are six unrelated one-assertion causes — left on the board.

### Full inventory (generated)

`SWFRecomp-CC-history:ruffle-tests/tests/swfs/_investigation/NEAR_PASS_TRIAGE_2026-07-30.md`
carries all 172 candidates as a table — suite, test, gap, post-sweep
status, bucket, and the first differing line — with the machine-readable
candidate list beside it as `SWFRecomp-CC-history:ruffle-tests/tests/swfs/_investigation/near_pass_candidates_2026-07-30.json`. It is
generated from the tranche-0 diff sweep and is the working input for every
bucket below that is still open.

Accurate split from that table (the hand-written list further down was
incomplete — it named ~55 of them):

| | count |
|---|---:|
| candidates | 172 |
| shipped by session 1 | 19 |
| **still open, in a named bucket** | **56** |
| **still open, unbucketed single cause** | **97** |

So the tail is *larger* than this arc doc's prose first suggested: after
the ranked buckets are exhausted there are ~97 tests that each need their
own diagnosis-to-fix, which is the real reason a polish session yields
+19 rather than +40-60. The named-bucket remainder (56) is where the
next session's leverage is, and B3/B4 are 17 of it.

### Leftover singles with a diagnosed cause (for a future session)

*(a partial hand list, superseded by the generated table above)*

`avm2/accessibility` (`Accessibility.active`), `air_ifilepromise`
(`IFilePromise` class), `security_domain_current` (`SecurityDomain`),
`swz` (`ByteArrayAsset`/`BitmapAsset`), `print_job_options`
(`PrintJobOptions`), `game_input` (`GameInput` family),
`generate_random_bytes` (`flash.crypto`), `loader_applicationDomain`
(`PropertyChangeEvent`, `ByteArrayAsset`),
`stage_domain_getQualifiedDefinitionNames`, `av_tag_data`,
`textline_name`, `perspective_projection_basic`
(`PerspectiveProjection` — the flash.geom-3D tail),
`netstream_flv_date`, `sound_rootless`, `sound_constructor_with_args`,
`audio/g711` (A-law/µ-law FLV), `fonts/device_font_kerning`,
`text/links_in_scrolled_text`, `avm1/geturl` (`$version` + POST params),
`avm1/native_objects_swf6`, `avm1/string_relational_compare`
(code-point vs code-unit relational compare),
`avm2/parse_int`, `parse_float_swf10`, `activation_class`,
`method_association`, `newclass_mismatched`, `constructsuper_null`,
`constructprop_method`, `supercalls_weird`, `property_priority_chained`,
`scopes_dont_cache/order-{1,2}`, `scope_optimizations`,
`getouterscope_two_classobjects`, `superinterface_call`,
`place_and_lookup/swf{9,10}` (`[object Video]`), `static_text`
(`StaticText$` cannot be instantiated), `system_exit`,
`system_setclipboard_null`, `blend_mode_null`, `graphic_linkage`,
`issue_8630_placeremoveplace{,_scriptremove}`,
`instantiate_root_character`, `property_is_enumerable_reset`,
`displayobject_opaque_background`, `cross_api_version_call_newer`,
`applicationdomain_hasdefinition_null`, `bitmapdata_draw_alpha_erase`,
`bitmapdata_zero_size`, `error_tostring_more` (`DRMManagerError`),
`xml_appendchild_swf_v21`, `from_shumway/acid/*`, `stroke1`,
`esc`, `bitmapdata/getpixel-from-embedded`, `as3-loader/*`,
`visual/avm2_button_scroll_rect`, plus the `ecma3` singles
(`ObjectObjects/hasOwnProperty`, `Statements/e12_10`,
`Unicode/utf8count`), `e4x/{QName/e13_3_2, XML/e13_4_4_17,
XML/e13_4_4_32/v9, Namespace/e13_2_5}`, `regress/bug_483783`,
`regress/bug_550958`.

(The generated table is authoritative for the complete set.)

## 2. Fix batches

Every batch was predicted before coding and canary-checked before push,
with canaries chosen by **content-grep**, not by name (the encoding1
lesson — a name-based list misses the tests that reach a mechanism
through their data).

| Batch | Commit | Bucket | Predicted | Actual | Notes |
|---|---|---|---|---|---|
| 1 | `f50ac436b` | B1 avmplus VerifyError messages | +7 | **+8** | +1 CI-only rider: `cpool_index_invalid_bytecode_1` sat OUTSIDE the ≤5-line window and passed anyway |
| 2 | `846ef6538` | B2 `Math` not callable/constructible | +6 | **+6** | one cause, two suites |
| 3 | `c045e044c` | B6 `#1081` split + B7 apply/call arity | +5 | **+2** | B5 dropped mid-batch; `#1081` half REVERTED in `0241861f4` after CI (see §3) |
| 4 | `22404706d` | B9 qualified names in `#1074` + B8 e4x PI AttributeName | +3 | **+3** | |

**Final: +19, zero regressions, zero other status moves.** Verified by CI
`30548659769` (graphics/`categories=full`) against baseline `dae7ec9e7`:
corpus **3999 → 4018 / 4421**, avm2 998 → 1006 (+8), from_avmplus
1510 → 1521 (+11). Histogram otherwise flat — `runtime_error` 7 → 7,
`recomp_fail` 1 → 1, `ruffle_matched` 241 → 241, and still no
segfault / timeout / compile_fail bucket. The intermediate run
`30526275513` (batches 1–3) read +17 / 2 regressions before the revert.

The `ruffle_matched` count holding at 241 is the load-bearing check for
this arc specifically: two batches changed error-message TEXT, and a
`ruffle_matched` grade depends on our output staying a subset of Ruffle's
diffs, so it can flip without crossing the pass/fail line. Read the
"OTHER STATUS MOVES" line, not just regressions, after any
message-formatting change.

### Session 2 — the two medium buckets, plus two riders

Baseline `cbdddd750` (corpus 4041/4421). Predictions were re-made from
this session's own reading of the diffs, not carried over from §1.

| Batch | Commit | Bucket | Predicted | Actual (local) | Notes |
|---|---|---|---|---|---|
| 5 | `f1a80bdc8` | B3 timeline/nav PlaceObject state + rewind recreate | +9 of 10 | **+9 (+1)** | `nav/filters` had already been closed by the filters arc; `blendmode_3` already passed. `nav/clipDepth`, outside the window, rose to `ruffle_matched` |
| 6 | `92ca512ed` | B4 hit-test + interactive bounds | +7 of 8 | **+12** | 4 mechanisms, not 1; the integer-twips quantization carried four unpredicted riders |
| R1 | `387cfce60` | embedded JPEG characters for AVM2 | 0 corpus | **0 corpus** | closes 2 of the 4 uncaught-error worklist blockers; `define_bits_jpeg2_huge` 2 → 13 lines |
| R2 | `ff7151c15` | away3d `#1069 implicitPartition` | 0 corpus | **0 corpus** | a real property-resolution bug of ours; see §4 |

**Final: +21, zero regressions, zero other status moves.** CI
`30583810264` (graphics/`categories=full`) against `cbdddd750`: corpus
**4041 → 4062 / 4421 (91.9%)**, avm2 1026 → 1035 (+9), from_shumway
185 → 196 (+11), visual 137 → 138 (+1). Histogram otherwise flat —
`runtime_error` 7 → 7, `recomp_fail` 1 → 1, and still no segfault /
timeout / compile_fail bucket at all. No shard was lost.

The 21: the seven `timeline/nav` targets, `blendmode_1`, `blendmode_2`,
the six B4 targets, `visual/avm2_button_scroll_rect`, and **five CI-only
riders** — `tab_ordering_arrows` and `flash_media_video_rotation_probe`
(integer twips, both predicted locally), plus `blend_mode_null` (the new
`#2008` validation), `from_shumway/stroke1` (integer twips) and
`timeline/nav/clipDepth`, which was outside the ≤5-line window entirely
and rose to `ruffle_matched`.

## 3. Postmortem

### The one regression pair, and what it taught

Batch 3 widened the sealed-read error split from `dynamic || mn_attr` to
`mn_attr || !mn_public`, which won
`as3/RuntimeErrors/Error1081ReadSealedErrorNs` and lost **two** passing
tests: `avm2/catch_class` (`AS3::hasOwnProperty` on the catch scope
object) and `as3/Definitions/Classes/Ext/AccStatPropViaSubClass` (a
static in the base class's namespace, reached through the subclass). Both
pin **#1069** for a non-public **QName** miss on a sealed receiver, so
`!mn_public` is simply the wrong generalization — it traded two for one.
Reverted in `0241861f4`.

The valuable part is why the surviving target is unreachable from there.
`Error1081ReadSealedErrorNs` reads `a.name` — a **public** name — off a
sealed, interface-typed receiver. Ruffle's split
(`script_object.rs::get_dynamic_property`) is
`!valid_dynamic_name() && has_multiple_ns()`, where `valid_dynamic_name`
is `contains_public_namespace() && !is_attribute()`. For a public name
that predicate is TRUE, so the branch never fires: **that #1081 comes
from a different site entirely.** Finding that site is the follow-up;
broadening `getproperty_common` is not, and both the code comment and
`0241861f4`'s message say so explicitly to stop a re-attempt.

Canaries did not catch this, and could not have as chosen: they were
picked by content-grep for `Error #1069` / `1081` in **expected output**,
and `AccStatPropViaSubClass`'s expected text is just `PASSED!` — the
error code lives in its *assertion*, not its output. For an
error-taxonomy change, grep the test **sources** for the code too, not
only the expected output.

### Method notes worth reusing

- **Triage economics.** `verify_output.py` gives each invocation its own
  `/tmp/swf_verify_*` dir, so invocations are parallel-safe: 28
  eight-test batches at `-P 5` triaged all 172 candidates in ~12 minutes,
  where the first sequential attempt was ~10 minutes for 9 tests. Also:
  `--recompile` regenerates RecompiledScripts but does **not** rebuild
  the recompiler binary — a recompiler fix looks like a no-op until you
  `cmake --build SWFRecomp/build`.
- **A stale census makes the cheapest-looking batch a trap.** The
  uncaught-error-tracing re-land reads as 34 lines for +4, and half its
  blocker census closed with the shader arc — but re-checking the other
  half against today's tree found every filter class still absent. It
  belongs to the filters arc's closeout.
- **Predictions were accurate where the bucket was one mechanism**
  (B1, B2, B8, B9 all landed exactly) and wrong where "same missing line
  shape" hid two rules (B6). Same-symptom is not same-cause even inside
  one error code.

### Things that cost prediction accuracy

- **`fail()`'s code was already right, only its text was wrong.** The
  entire B1 bucket was a *message-formatting* bug, not a detection gap —
  every one of those verifier faults was already being caught with the
  correct `Error #NNNN`. Two codes *were* genuinely wrong
  (method-index → #1027, class-index → #1060, dxns → #1015 not #1114),
  and those were only visible because the corpus asserts the number.
- **A mechanism can need fixing twice in one file.** e4x has separate
  `xml_kind_filter` and `list_kind_filter`; fixing the XML one made
  `e13_4_4_28` pass and left `e13_5_4_17` failing on the identical
  assertion. Always check whether XMLList has its own copy.
- **`Function.prototype.apply.length` reads the ivtable trait, not the
  prototype function.** The prototype copies already declared the right
  arities; the shadowing ivtable methods (per
  `avm2-typed-prototype-trait-shadowing`) did not. Registering an ES3
  method in two places means declaring its arity in two places.
- **B5 (astral-plane UTF-8) was dropped after diagnosis, not after a
  failed fix.** `invalid_utf8` line 11 and `stylesheet` line 70 need a
  CESU-8 surrogate pair to survive round-trip, and the runtime carries a
  documented constraint — *our strings are UTF-8 and cannot hold a lone
  surrogate* — so every decoder deliberately maps a surrogate-range code
  point to U+FFFD. Making 🐌 work needs WTF-8 storage or a
  pair-combining pass across every UTF-8 decoder. That is its own
  scoping job, not a polish edit.
- **Two of the four `matching == expected` tests are "stop producing
  output" fixes**, which no amount of added behaviour will reach.
  `mixed_avm/avm1_loads_avm2_doaction` literally expects the inner SWF's
  DoAction *not* to run.

## 4. Session-2 postmortem (B3, B4, and the two riders)

### B3 — the paired tests ARE the specification

The triage's warning was load-bearing and worth generalising. `ratio`
wants `New object placed on frame 1: true` and `ratio2` wants `false` off
the *same* test shape; `ratio3` wants `false` again. Diffing the three
SWFs gives the rule directly — the only thing that changes between them
is which `ratio` value frame 1's `PlaceObject` carries and which value
the object is holding when the rewind starts. So the decision is
`old.ratio == final_placement.ratio`, not anything about direction. Our
old code compared the placement's ratio against the **constant 0**
instead of against the object, which is why we got `ratio` and `ratio2`
wrong in *opposite* directions — a shape that reads like two bugs and is
one.

Two details of Ruffle's `survives_rewind` are invisible from the diffs
and have to be read out of the source:

- **The field set depends on the object's TYPE.** A shape/text/morph
  compares id, ratio, clipDepth, matrix and colour transform; a
  button/edittext/bitmap/video skips the transform; a MovieClip is
  decided by its **ratio alone**. Comparing everything for everything
  (what we did) is not a conservative approximation — it makes a
  MovieClip that merely moved fail to survive.
- **A morph shape is re-checked even when it predates the target
  frame.** Every other child that old is waved through untouched. That
  single `&& old_object.as_morph_shape().is_none()` is the whole of
  `nav/morphShape`.

The other half of B3 was simpler than it looked: `colorTransform`,
`blendMode` and `cacheAsBitmap` were being **parsed and thrown away** by
the recompiler — `skipCxform`, `if (has_blend) r.u8();`. Same shape as
the filters arc's finding (a tag field that never reaches the AS
property), and worth checking for first whenever a "tag state not
visible" row appears: look at the *parser* before the runtime.

The rewind default-fill (`GotoPlaceObject::new`'s
`get_or_insert_default` on matrix / cxform / ratio / blend / cache /
filters) is what makes those properties *reset* on the way back — and it
is easy to miss because the tag being replayed genuinely has no such
field. Note what Ruffle purposely omits: name, clipDepth and
**visibility**, which persists across a rewind unlike everything else.

### B4 — one bucket label, four mechanisms

B4 was filed as "hit-testing and interactive bounds" and predicted +5 of
8. It is really four unrelated gaps that happen to be graded by the same
kind of assertion:

1. `hitTestPoint` ignored `shapeFlag` entirely, and the exact-shape walk
   it needed had *already been written* by the input arc
   (`hit_test_shape_obj`). The fix was three lines of routing plus the
   on-stage gate.
2. `hitTestPoint`'s coordinates are **root-relative for the player's own
   root** and stage-relative everywhere else. Nothing about the failing
   lines says so; it comes out of Ruffle's `is_player_root` branch.
3. SimpleButton had no bounds at all, because its state children are not
   in the render list.
4. `scrollRect` was a stub, and — the part that would have bitten a
   careless fix — it **shared its accessors with `scale9Grid`**, so
   making it real would silently have made a `scale9Grid` assignment
   resize the object.

**The lesson to carry: a bucket label that names a SYMPTOM ("hit
testing") predicts nothing about effort.** This is the same trap as
`worklist-labels-name-symptoms-not-owners`, one level up: there, a
worklist row named a symptom rather than an owner; here, a whole bucket
did. B3 by contrast was one family and landed exactly on prediction.

### The integer-twips quantization, finally taken

`ruffle-geometry-is-integer-twips` had recorded "still open: the
DisplayObject property getters return unquantized geometry… quantizing
them is corpus-wide and wants its own scoped item", and named
`avm2/tab_ordering_arrows` as the sole test blocked on it. It turned out
to be **two functions**: `mat_mul` and `rect_union_xform` (`mat_invert`
already did it). Ruffle rounds the f32 rotate/scale product half-to-even
into an i32 twip *before* adding the already-integral translation, at
every matrix compose and every `Matrix * Point`. Doing the same made
`width` read back `21` instead of `20.999999046325684`, which is what
`tab_ordering_arrows` had been failing on, and carried
`flash_media_video_rotation_probe` and `localconnection` with it.

**It was corpus-wide but not risky, for a reason worth stating:** the
expected outputs come from Flash, which is *also* integer twips, so
quantizing can only move us toward the oracle. 176 content-grepped
canaries across the bounds / hit-test / focus / transform families
showed zero regressions and zero status losses, and `bounds_mode` gained
20 matching lines. When a memory says "corpus-wide, wants its own scoped
item", check whether the *change* is corpus-wide or only its *blast
radius* — those are different, and only the first is expensive.

### Rider 1 — the fix was already in the other recompiler

The uncaught-error worklist recorded "embedded JPEG assets for AVM2" as a
residual blocker needing "a decode hop". In fact the **AVM1 tag
recompiler has decoded DefineBits/JPEG2/3/4 with stb_image since
forever**, including the two SWF quirks that make raw stb refuse the data
(the spurious `FF D9 FF D8` Flash's exporter leaves in the stream, and
the stripped trailing EOI). Hoisting three static helpers into a shared
header and writing ~90 lines over them was the whole job.

Generalisation: **before pricing a recompiler feature, check whether the
OTHER recompiler already has it.** The two paths (`swf.cpp` for AVM1
tags, `abc/abc_timeline.cpp` for AVM2 characters) parse the same tag
stream and have drifted apart feature by feature; `abc_timeline.cpp` is
the younger one and is missing things `swf.cpp` solved years ago. The
same check is worth making for the other named blocker, name-only font
characters.

Corpus delta is zero, as predicted — `stage3d_raytrace` and
`stage3d_texture` have empty expected output and already "passed" while
throwing #1009 on stderr. The value is that two of the worklist's four
blockers are closed, and any AVM2 game with a JPEG asset now renders it.

### Rider 2 — a getter/setter pair is TWO declarations

away3d's `#1069 implicitPartition` was a genuine property-resolution bug:
`Entity` overrides only the **setter** of the inherited
`arcane::implicitPartition` and calls `super.implicitPartition = value`
inside it. Our vtable kept one `defining_class` per property, and the
setter-merge path updated the method pointer without it — so the
overriding setter ran bound to `ObjectContainer3D`, and `super` resolved
to `Object3D`, which does not declare the property.

**AS3 lets the two halves of an accessor be declared by different
classes.** Anything that stores "the class that declared this property"
as a single field is wrong for a half-override, in both directions (a
getter-only override must not re-bind the setter it inherited either).

Two method notes from finding it:

- The `#1069` did **not** come from `getproperty_common`, which is where
  a "property not found" bug obviously lives. It came from
  `avm2_op_setsuper`. An `AVM2_DEBUG_1069` print at the site that
  actually threw took two minutes and pointed straight at
  `bound=ObjectContainer3D super=Object3D`, which named the bug outright.
  For an error thrown from N sites, instrument before reasoning.
- The demo is a **chain** of gaps, not one: past `#1069` it hit `#1074`
  on `ContextMenu.customItems` (declared `public var` in AS3, so a
  read-only accessor was simply wrong — now a real per-instance Array),
  and past that a `#1009` on a null `.width`, which is Stage3D-side and
  is recorded in the worklist rather than chased here. A demo SWF is a
  *sequence* of one-line blockers; each fix buys the next one, and the
  right stopping point is where the next cause changes subsystem.

### Prediction accuracy, session 2

+21 against +16 predicted, and every unit of the overshoot came from
**one** change — the integer-twips quantization, which is a *shared
mechanism* and therefore overshoots by the same rule
`shared-mechanism-fixes-overshoot-estimates` already records. The
per-bucket predictions themselves were good (B3 exactly right; B4's
+7-of-8 target list was right and the extra came from the rider).

Both CI-only riders that surprised us were **outside the ≤5-line
near-pass window** — `blend_mode_null`, `from_shumway/stroke1`,
`timeline/nav/clipDepth` — which is the same thing session 1 saw with
`cpool_index_invalid_bytecode_1`. **The near-pass candidate list is a
lower bound on a batch's yield, never an upper one:** it is filtered by
line gap, and a mechanism fix does not care how many lines a test was
missing.

## 5. Session 3 — the re-triage, and the missing-class cluster

Baseline `af2ac0795` (corpus **4079/4422**). The session opened with a
mandatory re-verification, and it paid for itself immediately: the
tranche-0 ledger is several arcs stale.

### 5.1 Step 0 — what the re-triage found

Regenerating the near-pass list from today's `results_graphics.json`
(same rule, same 19 leaf suites):

| | tranche 0 | now |
|---|---:|---:|
| candidates | 172 | **136** |
| avm2 | 82 | 67 |
| from_avmplus | 48 | 37 |
| from_shumway | 21 | 12 |

42 ledger rows are gone (fixed by sessions 1–2, the FTE arc, the filters
arc and the shader arc), and **6 candidates are NEW** —
`flash_media_video_setter`, `xml_list_delete_clear_parent`, from_shumway
`Matrix3DClass` / `PerspectiveProjectionClass` / `hittesting`, and
`visual/simple_shapes/heavy_tesselation` (a `recomp_fail`). The new ones
are all *near-passes created by a prior arc's partial fix* — a test that
was 40 lines short is now 4 short. **The near-pass list regenerates
itself as the corpus improves; never carry one forward.**

Of the 130 survivors, only ~15 are still in a named bucket (B1 verifier
messages 6, B10/B11/B12/B9 two each, B4 one). The rest is the 93-single
tail plus 12 `D-crossvm` and the standing skips.

### 5.2 The uncaught-error re-land is still blocked — by two tests

The corpus-wide query (`status == pass AND error_signature != null`)
returns exactly **2** survivors, down from 22 → 4:

| test | signature today | expected output |
|---|---|---|
| `avm2/away3d_advanced_shallow_water_demo` | `#1065 ContextMenuEvent is not defined` | **0 bytes** |
| `visual/definefont4` | `#1009 … (accessing field: getEffectiveLineHeight)` | **0 bytes** |

Both have `expected_lines == 0`, so **any** traced line flips them
pass → fail. The re-land measures +2 / −2 today; it is not landed, and
`ac2325c6f` stays.

What the query *did* show is that both survivors' causes have MOVED
since the last attempt, which is the useful part:

- `definefont4`'s blocker is no longer `#1065 ContentElement` — the FTE
  arc built that, so TLF now runs much further and dies on a null
  `getEffectiveLineHeight`. It is still "the Text Layout Framework", but
  a strictly later part of it, and the fix is now "finish TLF" rather
  than "start TLF".
- away3d's is no longer the Stage3D `#1009 width` recorded in
  `SWFRecomp-CC-history:SWFRecompDocs/plans/uncaught-error-worklist.md` §6 — it is `#1065 ContextMenuEvent`, an
  ordinary missing class, and past it the chain continues. **A demo
  SWF's blocker is a moving target: re-read the signature before pricing
  it, because each landed fix buys the next link and the recorded one
  goes stale.**

The `ruffle_matched` half of the risk set (7 tests) is unchanged and
still harmless for the reason §4.5 of the worklist records: Ruffle
traces the same line, so its reference output already contains it.

### 5.3 Batches

| Batch | Commit | Cluster | Predicted | Actual (CI) |
|---|---|---|---|---|
| 7 | `a62c4ce61` | missing playerglobal classes | +10 | **+10** |
| 8 | `da8a5f5df` | parseInt numerics + placed Video | +5 | **+5** |

**Final: +15, zero regressions, zero other status moves, histogram
completely flat.** Corpus **4079 -> 4094 / 4422 (92.6%)**.

- CI `30599630053` (graphics/`categories=full`, baseline `af2ac0795`):
  4079 -> 4089, avm2 1052 -> 1062. `output_mismatch` 335 -> 325,
  `ruffle_matched` 242 -> 242, `runtime_error` 7 -> 7, `recomp_fail`
  1 -> 1, no segfault / timeout / compile_fail bucket on either side.
- CI `30601250181` (same dispatch, baseline `7f26178e3`): 4089 -> 4094,
  avm2 1062 -> 1065, from_avmplus 1521 -> 1523. Histogram otherwise
  identical.

**Both batches landed EXACTLY on prediction, with zero CI-only riders** —
the first session in this arc where that happened. Sessions 1 and 2 each
overshot (+8 vs +7, +21 vs +16) and the overshoot always came from a
*shared* mechanism carrying tests outside the near-pass window. Neither
of this session's clusters is shared: a class that does not exist blocks
exactly the tests that name it, and `AVM2_CHAR_VIDEO` reaches exactly
the movies that place a video. **Prediction accuracy is a property of
the cluster's blast radius, not of the estimator** — a *name*-keyed
cluster prices exactly, a *behaviour*-keyed one overshoots.

**Batch 7 — the missing-class cluster.** Clustering the 93 singles by
their *current* `error_signature` rather than by their ledger bucket
made one group jump out: nine tests whose first `getlex` throws
`#1065 Variable X is not defined`, i.e. a playerglobal class that simply
does not exist. Nine unrelated-looking singles, one mechanism.

Adding the classes also closed `avm2/abstract_classes` (132 lines), the
FTE arc's "endgame, no partial credit" rider — because eight of the
fourteen classes it was missing were already on the batch's list. The
census `fte-arc.md` §6 recorded was **off by one**: `WorkerDomain` is
also absent, so it was 14 remaining, not 13.

**Batch 8 — parseInt + Video.** Two clusters of one mechanism each; see
the commit message for the numeric rule.

### 5.4 Postmortem

**Clustering by `error_signature` beats clustering by symptom.** The
tranche-0 ledger's bucket column called all nine of batch 7's tests
"single", because their *first differing lines* look nothing alike
(`false`, `[class IFilePromise]`, `test string`, `785077`, …). Their
error signatures are identical in shape. `results_graphics.json` already
carries the field; one `Counter` over it found in seconds what a
diff-reading pass had classified as nine separate problems. This is the
converse of `bucket-by-vm` and of B4's lesson: a SYMPTOM prices nothing,
but a THROWN ERROR names its own owner.

**A "class exists" fix has an inverse assertion somewhere.** Adding
`flash.desktop.IFilePromise` for `air_ifilepromise` would have broken
`air_hidden_lookup`, a passing test that asserts the very same name is
**inaccessible** from a plain Flash Player SWF. The discriminator was
already in the tree (`[player_options] runtime = "AIR"` →
`-DSWF_RUNTIME_AIR`). Content-grepping the PASSING corpus for each new
class name is what caught it, and it is the check to repeat for every
future class-stub batch: **before adding a name, grep for a test that
wants it absent.**

**Distinguishing a script `new` from an internal mint was free.** Twenty
already-registered classes needed the #2012 abstract gate, and the
runtime mints most of them itself. Both prior gates in the tree
(`TextLine`, `MorphShape`) carry an ad-hoc boolean for exactly this. The
general discriminator turned out to cost nothing: `avm2_construct_value`
is called ONLY from `avm2_ops.c`'s `construct*` opcodes, so it arms a
flag the first `alloc_instance` consumes — which also, correctly, makes
a constructor body's own internal mints not-a-script-new. New gates
should use `avm2_class_alloc_is_script_new()` rather than a new boolean.
The one exception is a class whose internal mint bypasses
`avm2_class_alloc_instance` entirely (`Stage`, via
`display_alloc_instance`) — there the flag is simply false already, and
the class needs its own chained hook only because it already had a
native_init to preserve.

**avmplus's parseInt is exact for a power-of-two radix and inexact
otherwise, and only three graded lines reveal it.** Two of them wanted
the exact answer and one wanted the double chain's — which is what
turned a plausible "just be exact everywhere" fix (which broke a
previously-passing line) into the right rule. **When two lines pull one
way and a third pulls the other, the third is the specification**, the
same shape as B3's `ratio`/`ratio2` pair in §4.

**The parallel canary sweep produces floating-point false positives.**
`verify-output-parallel-batching` records that `verify_output.py` is
parallel-safe, and it is — for *triage*. At `-P 6` with `--save-actual`,
seven number-formatting tests (`utils3d`, `number_tofixed`,
`number_toprecision`, `number_toexponential`, `coerce_string_precision`,
`parse_float`, …) reported f64-instead-of-f32 values and full-precision
instead of shortest-round-trip printing. **Every one passed on a clean
sequential re-run.** So: parallel sweeps are fine for reading diffs and
for finding *structural* regressions, but any floating-point mismatch
they report must be re-run sequentially before it is believed. Related
hazard, also observed: do not edit runtime sources while a sweep is
running — a test that compiles mid-edit reports garbage.

### 5.5 Diagnosed causes left on the board (not taken)

- **`avm2/scopes_dont_cache/order-{1,2}`** (+ the related
  `scope_optimizations`, `getouterscope_two_classobjects`) — a
  hand-generated ABC (`generate.py` upstream) whose `findpropstrict`
  uses a **MultinameL**: the name arrives on the runtime stack, and the
  namespace SET is `{outer, inner}`. Our scope walk resolves through
  `avm2_vtable_find_mn(vtable, data, mn_idx)`, which is keyed on the
  static multiname index alone and therefore cannot match a
  runtime-named multiname at all — hence `#1065 Variable value is not
  defined` on the very first lookup. Fixing it means threading a runtime
  name through `findproperty_scope_walk` (and the recompiler's
  emission). A real feature, not a polish edit.
- **`avm2/issue_8630_placeremoveplace{,_scriptremove}`** — a
  place/remove/place cycle where the re-placed child's `width` should be
  `2.75` and reads `0.75` (and, in the `_scriptremove` variant, should
  return to `0` and stays `2.75`). A TextField-bounds × timeline
  interaction, not a one-liner.
- **`avm2/parse_float_swf10`** — three causes in one test: two
  exponent-precision rows and the SWF≤10 `parseFloat("1.2345.678")`
  quirk (Flash yields `12345.678`, i.e. it drops the FIRST decimal
  point). Left as a genuine single.
- The **B1 verifier-message remainder** (6), **B9/B10/B11/B12** (2 each)
  and **B6** (the documented dead end) are unchanged from §1.

## 6. Session 4 — the error-taxonomy cluster, and a dry signature well

Baseline `a28b3e2cb` (corpus **4094/4422**, results from CI
`30604886586`). CI `30638028597` (graphics/`categories=full`,
`images=false`): **4094 -> 4110 / 4422 (92.9%)**, avm2 1065 -> 1072
(+7), from_avmplus 1523 -> 1532 (+9). `output_mismatch` 320 -> 304,
`ruffle_matched` 242 -> 242, `runtime_error` 7 -> 7, `recomp_fail`
1 -> 1, still no segfault / timeout / compile_fail bucket on either
side. **Zero regressions, zero other status moves.**

### 6.1 Step 0 — the list regenerated again

Same rule, same 19 leaf suites:

| | tranche 0 | session 3 | now |
|---|---:|---:|---:|
| candidates | 172 | 136 | **122** |
| avm2 | 82 | 67 | 55 |
| from_avmplus | 48 | 37 | 35 |
| from_shumway | 21 | 12 | 12 |

Gap histogram `0:5 1:42 2:31 3:14 4:17 5:13`; status `output_mismatch
117`, `runtime_error 4`, `recomp_fail 1`. The regeneration cost about
five minutes and is still mandatory — §5.1's finding holds every time.

One schema note for whoever writes the next script: the per-test line
counts live under a nested `lines` object
(`t['lines']['expected_lines']`), not at the top level. Reading them
with `t.get('expected_lines', 0)` silently yields 0 for every test and
produces a "328 candidates, all gap 0" list that looks plausible.

### 6.2 Step 1 — the signature well is dry, so cluster on the THROW ITSELF

Session 3's headline move was a `Counter` over `error_signature`. Run
again here it returns almost nothing: **only 18 of the 122 candidates
carry a signature at all**, and the largest group is 3. Session 3
harvested that vein — the missing-class batch removed exactly the tests
whose first `getlex` threw.

What replaced it: read the candidates' first differing line for the
*shape* `expected: Error #NNNN got: no error`. That is not a symptom, it
is a **thrown error that never happened** — the same "the error names its
owner" property as a signature, recorded on the expected side instead of
the actual side. Nine of the 122 have it, and they cluster by the SITE
that should have thrown, not by the error number:

| rule | tests |
|---|---|
| `delete` on a primitive -> #1120 | `Error1120CannotDeleteProperty`, `ecma3/String/e15_5_5_1` |
| construct a class-bound method -> #1064 | `Error1064CannotCallMethodAsConstructor`, `avm2/constructprop_method` |
| `delete` with an XMLList operand -> #1119 | `Error1119DeleteDoesNotSupportXMLListOperand` |
| `XML.setName(undefined)` -> #1117 | `Error1117InvalidXmlName` |
| `isXMLName` absent -> #1050 not #1065 | `Error1050CannotConvertToPrimitive`, `e4x/Global/isXMLNameTypeErr` |

Note what this does to the standing `as3/RuntimeErrors` policy. Six of
those tests are RuntimeErrors members, which §1(c) called "six unrelated
one-assertion causes, left on the board". They were unrelated *as a
directory*; they are five two-line fixes once each is keyed by its
throw site, and two of them carry a non-RuntimeErrors sibling with them.
**The policy ("never an arc, only riders") is right, but a rider needs a
mechanism to ride — this session's mechanism was "read the assertion for
the throw that should have happened".**

### 6.3 Batches

| Batch | Cluster | Predicted | Actual (CI) |
|---|---|---|---|
| 9 | error taxonomy: 5 targeted throws | +8 | **+9** |
| 10 | ApplicationDomain: gQDN / hasDefinition(null) / currentDomain identity | +3 | **+4** |
| 11 | object model: enumerable tombstones, isPrototypeOf on primitives, opaqueBackground | +3 | **+3** |

Shipped as one commit (`a28b3e2cb`) because all three touch
`avm2_globals.c`; attribution above is by test name, which is exact.

The **two CI-only riders** were both outside the ≤5-line window, as in
every prior session: `avm2/applicationdomain_getqualifieddefinitionnames`
(a second gQDN test — the name-keyed batch found it without being told)
and `from_avmplus/e4x/Expressions/e11_3_1` (the #1119 rule). +16 against
+14 predicted.

### 6.4 What each fix actually was

- **#1120 is about the RECEIVER'S KIND, not about traits.** Ruffle's
  `Value::delete_property` answers true/false for every *object* and
  throws unconditionally for every *primitive*. Our code returned `false`
  for non-objects, which is the ES3 answer. The reason this reaches an
  ecma3 String test at all is that `new String()` yields a String
  **value** in AVM2, so `delete s.length` is a delete on a primitive.
  Reading the rule off Ruffle's match arms took two minutes; reasoning
  from the three failing assertions would have suggested "sealed traits
  throw", which is wrong and would have broken
  `as3/Vector/initializer_expressions` and `ecma3/Number/e15_7_3_1_1`,
  both of which assert `delete <trait>` === **false**.
- **#1064 keys on the method's bound class**, so it fires for a method
  closure, a prototype method and `arguments.callee` alike, and never for
  a `newfunction` closure. Our function objects already carried
  `fn_bound_class` for exactly the set Ruffle gates on; the fix was the
  gate, not the plumbing.
- **#1119's operand is the property NAME, not the receiver.** `delete
  books.book.(@publisher == "Adobe")` compiles to a filter that leaves an
  XMLList on the stack *as the runtime name*, so the check belongs in the
  `_dyn` (runtime-name) delete op and nowhere else.
- **`setName(undefined)` is a QName-constructor rule.** setName routes
  its argument through `new QName(name)`, and the QName constructor maps
  a single `undefined` to the EMPTY local name rather than the string
  `"undefined"`. Empty is not an XML name, so the existing #1117 check
  fires on its own once the argument is mapped correctly. A fix in the
  *caller's* argument handling, not in the validator.
- **`isXMLName` was simply absent**, and its absence was *disguised*:
  both its tests reported `expected Error #1050 got Error #1065`, which
  reads like a taxonomy bug in the coercion path. It is a missing global
  — and #1050 already worked, so registering the function was the whole
  fix for both. **`#1065 Variable X is not defined` inside a "wrong error
  code" assertion is the missing-name signal wearing a disguise.**
- **`propertyIsEnumerable` matched TOMBSTONES.** `delete` leaves the
  entry in the dynamic-property list with its `dont_enum` intact, and a
  later assignment appends a *fresh, enumerable* entry behind it; the
  enumerable accessors were the only readers in the file not skipping
  `p->dead`. Everything else — enumeration, lookup, set — already did,
  which is why the property both "iterated over" and reported
  non-enumerable in the same trace. **A contradiction between two lines
  of the same test names the reader that is out of step.**
- **`isPrototypeOf` must walk a primitive's chain** (its class's
  prototype object). Same root cause as #1120: `new String("x")` is a
  value.
- **`opaqueBackground` is declared `Object`,** so assigning `undefined`
  stores the AS3 coercion — `null`. A one-line consequence of a
  *signature*, invisible from the runtime code.
- **`getQualifiedDefinitionNames` was free** — the domain already stores
  every script definition with its scope and namespace; the method is a
  filtered walk of `ctx->domain.entries`. `currentDomain === currentDomain
  === false` cost more: it means minting a fresh wrapper per read, so the
  scope now travels in the wrapper's `native_ext` and many wrappers can
  name one scope (`scope->obj` stays the cached wrapper that GC-marks the
  domain).

### 6.5 Method notes

- **The parallel canary sweep has a SECOND false-positive mode: compile
  timeouts.** §5.4 recorded floating-point noise at `-P 6`. At `-P 8`,
  `ecma3/Statements/eregress_74474_{002,003}` reported FAIL — they each
  need ~65 s of *gcc* (not run) time, and lose the race under load. Both
  pass sequentially. Generalised rule: **any parallel-sweep failure whose
  test has a long `phases.compile` in `results_graphics.json` is presumed
  false** — check that field before believing it, the same way §5.4 says
  to re-run float mismatches.
- **Capture the verify verdict from the SUMMARY block, not the progress
  line.** A sweep keyed on `grep -o '\.\.\. \(PASS\|FAIL\)'` returned
  `NORUN` for all 228 tests inside a nested-quoted `bash -c`, which the
  status comparison then reported as 68 regressions. Parsing
  `^Pass: *N` / `^Fail: *N` is quoting-proof and unambiguous.
- **Restricting canaries to baseline-PASSING tests halves the sweep.**
  229 canaries at `-P 8` took ~11 minutes; the unrestricted 320-directory
  version would have been ~40. A regression is by definition a
  pass -> fail move, so nothing is lost.

### 6.6 Left on the board (diagnosed, not taken)

Everything in §5.5 still stands, plus:

- **`ecma3/ObjectObjects/hasOwnProperty`** — `str.hasOwnProperty("split")`
  must be **false** for a String primitive. Our String class registers
  its methods as PUBLIC ivtable traits, where avmplus has them in the
  `AS3` namespace with only the prototype copy public. Fixing this test
  means moving that surface, which is [[avm2-es3-prototype-surface]]'s
  job, not a polish edit. (`isPrototypeOf`, its neighbour in the same
  cluster, was independent and shipped.)
- **`ecma3/Statements/e12_10`** — `with (7) x = valueOf()` must yield a
  *number*. Ruffle's scope stack holds a `Value`, ours holds an
  `Avm2Object*`, so `pushwith` on a primitive boxes it and `valueOf`
  returns the box. Widening `Avm2ScopeEntry` is a recompiler+runtime
  change.
- **`avm2/system_exit`** — wants a three-line `getStackTrace()` including
  a native frame (`at flash.system::System$/exit()`). The #2017 throw is
  trivial; the stack-trace format is the actual work.
- **`avm2/newclass_mismatched`** — three hand-built ABC cases wanting
  #1034 / #1009 / #1108 where we give #1108 first. Our `newclass`
  base-class check is both too strict and too early; it also blanks
  `as3/RuntimeErrors/Error1074IllegalWriteToReadOnlyProp` (a VALID
  program we reject with #1108). Worth taking next — it is one site with
  two graded tests — but it needs the ABC disassembled to order the three
  cases.

## 7. Session 5 — the namespace axis

Baseline `b4d4457f1` / CI `30659262052` (graphics/`categories=full`,
`images=false`): **4110 -> 4121 / 4422 (93.2%)**, avm2 1072 -> 1074 (+2),
from_avmplus 1532 -> 1541 (+9), regression 70 -> 70. `output_mismatch`
304 -> 293, `ruffle_matched` 242 -> 242, `runtime_error` 7 -> 7,
`recomp_fail` 1 -> 1, still no segfault / timeout / compile_fail bucket.
**Zero unexplained regressions, zero other status moves.** (The run itself
scored 4120 with one flagged regression — `regression/avm2_findprop_this_resolution`,
whose expected output this session's own fix invalidated; see §7.5.)

### 7.1 Step 0 — the list keeps regenerating

| | tranche 0 | s3 | s4 | now |
|---|---:|---:|---:|---:|
| candidates | 172 | 136 | 122 | **110** |
| avm2 | 82 | 67 | 55 | 50 |
| from_avmplus | 48 | 37 | 35 | 28 |
| from_shumway | 21 | 12 | 12 | 12 |

Gap histogram `0:5 1:37 2:26 3:14 4:16 5:12`; status `output_mismatch 105`,
`runtime_error 4`, `recomp_fail 1`. The nested-`lines` schema note from
§6.1 is still the one thing that silently corrupts the list.

### 7.2 Step 1 — BOTH prior keys are dry; the third axis is the NAMESPACE

- Session 3's key (`Counter` over `error_signature`): **16 of 110** carry a
  signature, largest group **2**. Dry, as §6.2 already found.
- Session 4's key (`expected: Error #NNNN got: no error` on the expected
  side): **zero hits**. That session harvested its own vein completely.

The replacement came from reading the 108 collected diffs for a shared
*mechanism* rather than a shared spelling, and one appeared in three
different corners at once:

| corner | tests |
|---|---|
| private-member access must fail across classes | `AccessPrivateClassVariable_rt`, `ExtPublicClassPriv`, `SuperRuntimeError` |
| a namespace-qualified name must be SPELLED in the error | `core_exceptions` |
| a namespaced/wildcard name must reach the right resolver | `WildcardOperator`, `e4x/QName/e13_3_2`, `e4x/Expressions/e11_1_1`, `e4x/Namespace/e13_2_5` |

Nothing in the diff TEXT groups these — `subclass PASSED!`, `Cannot create
property ns::asdf`, `|value3| got ||`, `|true| got |false|` look unrelated.
They group by *which part of a multiname the runtime got wrong*.
**When both the actual-side and expected-side error keys run dry, cluster on
the ENGINE STRUCTURE the tests exercise, not on any string in the diff.**

### 7.3 Batches

| Batch | Cluster | Predicted | Actual (CI) |
|---|---|---|---|
| 12 | newclass ordering + read-only class traits | +2 | **+3** |
| 13 | private-namespace IDENTITY | +3 | **+3** |
| 14 | qualified spellings, wildcards, E4X names | +5 | **+5** |

Shipped as one commit (`b4d4457f1`) — batches 13 and 14 both rewrite
`avm2_ops.c`'s key construction. The single CI-only rider,
`as3/Definitions/Classes/ClassDef/Bug118272Package` (0/6 -> 6/6), was
outside the ≤5-line window, as in every prior session. +11 against +10.

### 7.4 What each fix actually was

- **The #1108 we threw was a VICTIM, not a cause.** The brief named
  `newclass_mismatched` + `Error1074IllegalWriteToReadOnlyProp` as one site
  with two graded tests, on the evidence that both showed
  `VerifyError #1108: OP_newclass ... incorrect base class`. They are two
  unrelated bugs. Error1074's program is `Object = new Object()`, which
  must throw **#1074** — class traits are read-only (Ruffle vtable.rs:
  `TraitKind::Const | TraitKind::Class => new_const_slot`). We allowed the
  write, so the global's `Object` slot became a plain object, and the
  *next* script init to push `Object` as a newclass base died on #1108
  before printing a line. **The test's NAME named its owner; the error we
  emitted named a downstream victim three scripts away.** Our builtins are
  native rather than a playerglobal ABC, so `avm2_builtin_class` and the
  three global constants had to be given the const flag by hand.
- **newclass has three ordered arms, and ours had one.** Ruffle coerces the
  base VALUE to `Class` first (a non-class base is a failed **coercion**,
  #1034), then rejects a null base under a declared super (#1009), and only
  then compares against the declared superclass (#1108). Our #1108 check
  compares the base's **QName against `super_mn`**, not object identity:
  Ruffle compares `Class` objects, but two domains can legitimately hold
  distinct class objects for one declared superclass, and identity would
  throw #1108 on a valid program.
- **Private namespaces are compared by IDENTITY, and we compared URIs.**
  ASC emits one PrivateNamespace pool entry per class, *all with the same
  empty name* — Ruffle's `namespace.rs` says so in a comment: "private
  namespaces are always compared by pointer identity of the enclosing Gc".
  A URI compare therefore makes every class's privates alias every other
  class's, so `Class2` could read `Class1`'s `private var`. `Avm2PropKey`
  gains `ns_priv` (the pool record's address — unique per (file, index),
  stable for the process), consulted **only when both keys are private**,
  which is why the ~60 hand-built keys that never carry kind 0x05 needed no
  audit beyond a NULL init.
- **The same rule was needed TWICE in the recompiler, in two different
  matchers.** `nsKeysMatch` is a documented mirror of `avm2_propkey_matches`
  and took the identical two-line change (within one ABC the pool index IS
  the identity). But fixing it changed nothing for
  `ExtPublicClassPriv` lines 4-5, because `this.privArray` never reaches a
  runtime multiname match at all: `analyzeSlotSpec`'s lever A resolves it
  through `findUniqueSlot`, which searches the superclass chain **by local
  name only** and bakes a `getproperty_slot`. It now requires the found
  trait to ns-match the site multiname. *A "mirror the runtime" comment on
  one function does not mean the file has only one matcher* — grep for the
  other consumers of the same fact before believing a single edit covers
  the recompiler.
- **#1056/#1069 qualify a name only when the site multiname has EXACTLY ONE
  namespace with a non-empty URI** (Ruffle `Multiname::as_uri`). That is
  what makes the rule safe corpus-wide: a compiled `obj.name` carries a
  whole ns SET and keeps printing bare; only an explicit `obj.ns::name`
  qualifies.
- **A wildcard name (`obj.*`) is #1081 on an object and #1069 on a
  primitive**, and the sealed/dynamic split does not apply. Ruffle spells
  this out in a comment on `get_dynamic_property`'s `local_name() == None`
  arm; the failing assertions alone suggest "dynamic receivers should
  throw", which would have broken every expando read in the corpus.
- **A QName as a runtime property name was intercepted before the xmlish
  check**, so `x1.bravo.@[q3]` resolved as a generic `uri::local` key and
  never reached E4X. One `&& !avm2_value_is_xmlish(recv)`.
- **`ns::*` passed the EMPTY string where NULL (any-name) was meant.**
  `avm2_op_getproperty_rtns` builds the E4X name from `avm2_mn_name`, which
  returns `""` for multiname name index 0 — the ABC any-name sentinel. An
  empty local name matches no node, so `y1.@ns::*` counted 0 instead of 2.
- **`Namespace.prefix`/`.uri` report `propertyIsEnumerable == true`**
  (namespace_object.rs overrides it). QName has no such override, so its
  `uri`/`localName` enumerate in for-in yet report **false** — and
  `e4x/Namespace/e13_2_5` pins both halves. Same shape as §6.4's tombstone
  bug: our for-in already yielded them, so the two readers contradicted
  each other and the odd one out was the one to fix.

### 7.5 The one regression was a test this project wrote to predict it

`regression/avm2_findprop_this_resolution` went pass -> output_mismatch on
line 8 (`sub.readShadowed`). Its own README had carried this since it was
written:

> mxmlc emits private namespaces with EMPTY uris (unique only by pool
> index); our runtime compares namespaces by (kind, uri) … Real Flash keeps
> private namespaces distinct per class and would print `base-shadowed` …
> **if private-ns identity is ever fixed, update this line.**

Expected output and README updated. `Base.readShadowed()` reads BASE's
`private var shadowed` even on a `Sub` receiver, because private members
are not virtual — which is what the fix now produces.

Two process lessons, both cheap:

- **A hand-written regression test can be a NOTE TO THE FUTURE, and the
  note is in its README, not in the corpus.** Before committing an
  engine-semantics change, grep `ruffle-tests/tests/swfs/regression/*/README.md`
  for the mechanism — this one names it outright.
- **`regression` was the one suite the canary set omitted**, because the
  canary was built from `avm2` / `from_avmplus` / `from_shumway` results
  alone. It is 70 tests and takes ~5 minutes. Always include it: it is the
  suite most likely to pin OUR behavior rather than the oracle's.

### 7.6 Method notes

- **A header change makes a local canary sweep ~5x more expensive.** This
  session touched `avm2_class.h`, so every test's build recompiled the
  whole runtime and ccache could not help across tests (per-test
  `MOCK_DATE_TIME` already splits the cache). Measured throughput was
  **~13 tests/min at `-P 7` on 8 cores** (load average ~11 — saturated),
  where a source-only change runs several times faster. A 636-test canary
  was abandoned mid-run for a 310-test focused one; the focused set went
  310/310 in ~25 min. **Price the canary AFTER deciding whether the change
  touches a header** — and remember CI grades 4422 tests in 33 minutes on
  30 shards, which is ~50x the local rate, so past ~300 canaries the right
  move is to push.
- **`git checkout <file>` to drop debug instrumentation also drops the real
  edits in that file.** `avm2_ops.c` held both the `fprintf` probes and the
  newclass fix; the checkout reverted all of it silently and the loss was
  only visible because `git diff --stat` stopped listing the file. Strip
  probes with a targeted edit, or commit the real work first.
- **Instrument at the throw site, then print the RECEIVER, not the code.**
  Two `fprintf`s inside the #1108 branch — first the value kind, then
  `class_name_of` — turned "newclass rejects a valid program" into "the
  global's `Object` slot holds an Object instance", which named the real
  bug (a missing #1074) in one step. This is §4's "for an error thrown from
  N sites, instrument before reasoning", one level further: instrument the
  VALUE, not just the site.
- **The eager-snprintf trap from §4 nearly repeated.** The first cut of the
  qualified-name change computed `mn_display_name` on every static
  getproperty and every dynamic-property store. Both were moved onto the
  throw path before the canary ran.

### 7.7 Left on the board

Everything in §5.5 and §6.6 still stands, minus `newclass_mismatched` and
`Error1074IllegalWriteToReadOnlyProp` (shipped). New this session:

- **`avm2/activation_class`** — an activation object wants #1069 for a
  missing method (we give #1006), #1069 for `AS3::hasOwnProperty` (we give
  #1081) and #1056 for a dynamic write (we produce nothing). Three
  different rules on one receiver KIND; needs the activation object's
  sealed/dynamic model settled first, not three patches.
- **`avm2/property_priority_chained`** — a chained-shadowing read picks the
  superclass field where the subclass's is wanted. Adjacent to the
  recompiler slot lever this session touched (`findUniqueSlot` /
  `subclassRedeclares`), and worth taking next by whoever has that code
  paged in.
- **`e4x/XML/e13_4_4_36`** — `setNamespace` must MINT a prefix (`aaa:`) for
  the re-namespaced child rather than re-declaring a default `xmlns`. A
  prefix-allocation rule, not a matching rule.
- **`e4x/Regress/regress-524214`** — `x.@* = 1` (wildcard attribute
  ASSIGNMENT) writes the wrong attribute set. The read half of the
  wildcard rule shipped this session; the write half is its own site.

## 8. Session 6 — the runtime-name half of the multiname

Baseline `a9055f5e3` (CI `30659262052` + `30661785041`). Commits
`569a215e4` + `2ab0c01be`; CI `30670004778` then `30673203712`
(graphics/`categories=full`, `images=false`):
**4121 -> 4129 / 4422 (93.4%)**, avm2 1074 -> 1078 (+4), from_avmplus
1541 -> 1545 (+4). `pass` 3879 -> 3886, `ruffle_matched` 242 -> 243,
`output_mismatch` 293 -> 290, **`runtime_error` 7 -> 2**, `recomp_fail`
1 -> 1, still no segfault / timeout / compile_fail bucket.
**Zero regressions.** One other status move, and it is the intended one:
`avm2/rtqname_not_namespace` runtime_error -> output_mismatch (0/12 ->
9/12 lines). The first CI run also moved
`avm2/getter_different_namespace_setter` pass -> ruffle_matched, which
looked free and was not — §8.5.

Run `30670004778` first came back red with `Shard 26/30` failed. Every
*verify* step in that shard succeeded; the only failed step was
**"Upload misc results"**, an artifact-upload flake, which then failed
`Combine Results` with `INCOMPLETE RUN`. `gh run rerun <id> --failed`
recovered it. Worth checking the failing shard's STEP list before
treating a red `categories=full` run as a code problem — the step name
tells you immediately whether any test actually ran badly.

### 8.1 Step 0 — the list regenerated again

| | tranche 0 | s3 | s4 | s5 | now |
|---|---:|---:|---:|---:|---:|
| candidates | 172 | 136 | 122 | 110 | **102** |
| avm2 | 82 | 67 | 55 | 50 | 48 |
| from_avmplus | 48 | 37 | 35 | 28 | 22 |
| from_shumway | 21 | 12 | 12 | 12 | 12 |

Gap histogram `0:5 1:33 2:23 3:15 4:15 5:11`; status `output_mismatch 97`,
`runtime_error 4`, `recomp_fail 1`. Predicted ~99, got 102 — the list
keeps regenerating rather than depleting, for the fifth session running.

### 8.2 Step 1 — one dead key, one that CAME BACK, and the axis that paid

- Session 3's key (`Counter` over `error_signature`): **15 of 102** carry a
  signature, largest group **2**. Still dry, as §6.2 and §7.2 found.
- Session 4's key (`expected: Error #NNNN got: no error` on the expected
  side) returned **zero** in session 5. It returns **nine** here.
  **A mined-out key is not permanently dead — it refills as other fixes
  push tests into the window.** Re-run both cheap keys every session; they
  cost about a minute. (Those nine were not worth taking as a group this
  time — six want the uncaught-error trace, which is still blocked, and
  three want verifier operand typing — but the *measurement* is what
  stops you from skipping the key next session on a stale belief.)

The axis that paid is the direct continuation of session 5's. Session 5
clustered on **the multiname's NAMESPACE half**; this session's cluster is
**the multiname's NAME half — the runtime-named (`{rt-name}` / MultinameL)
forms**. Nothing in the diff text groups them: `inner-value` vs `||`,
`sanity check base object 3 FAILED!`, `superclass-field1`, an
`AVM2: unimplemented op` abort and a `AVM2 fatal:` abort all turned out to
be the same structure mishandled in five different places.

The tell was **`status == runtime_error`**, one of the structural axes the
session-5 brief listed as unmined. There are only 7 in the whole corpus,
so reading all 7 costs minutes — and 4 of them printed a stderr line
naming the mechanism outright:

| test | stderr |
|---|---|
| `from_avmplus/misc/bug_508617` | `unimplemented op InitProperty mn[66] {ns-set 6}::{rt-name}` |
| `from_avmplus/as3/Definitions/Super/SuperProps` | `unimplemented op InitProperty mn[84] {ns-set 4}::{rt-name}` |
| `from_avmplus/as3/Definitions/Super/SuperInForLoop` | `unimplemented op SetSuper mn[52] {ns-set 1}::{rt-name}` |
| `avm2/rtqname_not_namespace` | `lazy-ns property op: popped namespace is not a Namespace value` |

**`runtime_error` is the cheapest axis in the corpus to read** — the
population is tiny and each member hands you a stderr string that names
its own mechanism, which is more than any diff line does. Run it first.

### 8.3 Batches

| Batch | Cluster | Predicted | Actual |
|---|---|---|---|
| 15 | MultinameL resolution: scope walk, InitProperty/SetSuper emission | +5 | **+5** |
| 16 | ns-set trait priority: most-derived DEFINING CLASS wins | +1 | **+2** |
| 17 | two `avm2_fatal`s that should be catchable errors | +1 | **+1** |
| 18 | E4X wildcard attribute WRITE (§7.7 leftover) | +1 | **+1** |

Batch 16 scored +2 rather than +1 on its second cut: the first cut
(entry-index order) took `property_priority_chained` but silently pushed
`getter_different_namespace_setter` from Flash-correct to Ruffle-bug
compatible — see §8.5. The `defining_class` rule takes both.

### 8.4 What each fix actually was

- **`avm2_op_findproperty_dyn` did `(void) mn_idx`.** A MultinameL takes
  its local name off the stack but its namespace SET is still static, and
  we threw the set away and searched public-only. The correct order is
  **the whole ns set at EACH scope level**, never one namespace across the
  whole chain: `scopes_dont_cache` is built precisely to pin that — its set
  is `{outer, inner}` and the answer is the inner global *only* because it
  sits higher on the scope stack, so a namespace-outer loop returns
  `outer-value` and looks plausible. `avm2_vtable_find_mn_named` was
  already the right per-level primitive and was already in the tree; it
  just had no caller on the scope path.
- **The lazy-multiname arms existed for four ops and were missing for
  five.** GetProperty / SetProperty / DeleteProperty / FindProperty all had
  `mnLazyName` / `mnLazyNs` arms; InitProperty, GetSuper, SetSuper,
  CallSuper and CallSuperVoid `return false` and fell through to
  `avm2_unimplemented_op`. The verifier's stack model already accounted for
  the extra lazy pops (`pops = 2 + lazy`), so the emission was a two-line
  arm per op once the runtime entry points existed. InitProperty differs
  from SetProperty by exactly one flag (`allow_const`), and Get/SetSuper by
  exactly how `name` and the super-vtable entry are obtained — all three
  became shared bodies rather than copies.
- **A ns-set trait lookup can match SEVERAL entries, and the winner is the
  one whose DEFINING CLASS is most derived.** `property_priority_chained`
  has the base declare `field1` *internal* + `field2` *public* and the
  subclass declare `field1` *public* + `field2` *internal*, with a read
  site whose set holds both — so two vtable entries match and only priority
  decides. Ruffle's rule reads as "most recently inserted", encoded
  entirely in `PropertyMap::insert` doing **`bucket.insert(0, ...)`** — it
  PREPENDS, so `get_for_multiname`'s `.next()` yields it.
  **The one-line behaviour of a container (`insert(0, ..)` vs `push`) can
  BE the semantics** — reading `get_trait` alone says nothing.
  But copying that as "our flattened vtable appends, so take the LAST
  match" is **wrong**, and the corpus says so: see §8.5. The rule that
  satisfies both directions is *per-vtable, most-derived class first*,
  which on a flattened vtable means comparing each match's
  `defining_class` depth and, on a TIE, keeping the FIRST — so every
  single-match lookup (the overwhelming majority, and all builtins, whose
  entries carry no defining class) behaves exactly as before. Exact-key
  lookups are untouched: one `(name, ns)` pair has one entry.
- **The `!mn_public` gate was too narrow.** `getproperty_dyn` /
  `setproperty_dyn` consulted the ns-set trait lookup only when the set had
  no public namespace ("dict.test::[name]"). But ASC's ns set for
  `obj[expr]` inside a class routinely holds the package/internal
  namespaces **alongside** public — `SuperProps` reads an `internal var y`
  as `this["y"]` from such a site — so a public-key-only lookup misses the
  fixed property entirely and returns the `String` slot default `null`.
  A trait also beats a dynamic property (Ruffle runs `VTable::get_trait`
  first), so the widened lookup runs *before* the public-key resolve.
- **Two `avm2_fatal`s were catchable errors.** An RTQName/RTQNameL whose
  namespace operand is not a Namespace is a **VerifyError #1058** reported
  at the op, and a declared-but-bodyless ABC method is a **VerifyError
  #1001** reported at the CALL. Both tests catch the throw and print
  `e.errorID`, so a fatal loses the whole test rather than one line. #1001
  names the method the way a stack frame does (`Class/method()`), which is
  `avm2_class_qname_colons_buf` + the debug name, not the debug name alone.
- **The E4X wildcard-attribute WRITE was one early `return`.**
  `x.@* = 1` must keep the FIRST matching attribute, delete the rest and
  assign to it, and must never CREATE one. `avm2_e4x_remove_matching`
  already implemented exactly that (`any_name` included), and
  `xml_set_local` bailed on `name->local == NULL` two lines before reaching
  it. Session 5 shipped the read half; the write half was a deletion.

### 8.5 A `ruffle_matched` status move hid a real regression

The first CI run (`30670004778`) scored **+8 with zero regressions** — and
its `OTHER STATUS MOVES` line carried one entry that was not harmless:

```
avm2/getter_different_namespace_setter: pass -> ruffle_matched
```

`pass` and `ruffle_matched` are both effective passes, so the corpus
counter did not move and no regression check fires. But the two statuses
mean opposite things about correctness: the test had been matching
`output.txt` (**Flash**) and was now matching `output.ruffle.txt`
(**Ruffle**) — and its `test.toml` carries `known_failure = true`, i.e.
upstream knows Ruffle gets it wrong. The "last match wins" shortcut had
turned a Flash-correct test into a Ruffle-bug-compatible one.

**A `pass -> ruffle_matched` move is a REGRESSION in disguise whenever the
test is a `known_failure` upstream.** It costs nothing in the score, so
nothing flags it; the only defence is reading the OTHER STATUS MOVES line
and asking, for each entry, which oracle each side was matching. (This is
the mirror image of the `known_failure upstream = Ruffle NOT the oracle`
lesson: there it stops you *trusting* Ruffle's output, here it stops you
*drifting into* it.)

Better still, the answer was written down in advance. The same
`test.toml` says:

> Correct handling requires per-vtable lookup; with flattened vtables,
> overridden traits would need to be hackily promoted ahead of inherited
> traits.

That is a precise description of the shortcut *and* of why it fails —
sitting in the config file of the test the shortcut breaks. **Before
implementing a resolution-order rule, read the `test.toml` of every test
that exercises it, not just the one you are fixing**; upstream comments
its known-hard cases where the failure will happen, not where the fix
goes.

The fix (§8.4) compares `defining_class` depth instead of entry index.
Under it, `getter_different_namespace_setter` is a full **`pass`** —
Flash-correct, and strictly better than Ruffle, which still fails it.

### 8.6 Method notes

- **`runtime_error` is a 7-element population that self-describes.** See
  §8.2. Compare with the ≤5-line diff window, which is 102 rows of text
  you have to interpret.
- **Re-measure a "dead" clustering key every session.** Session 4's key
  went 9 -> 0 -> 9. Beliefs about which axis is mined out go stale exactly
  as fast as the candidate list regenerates.
- **The perf shape of a widened lookup matters more than the widening.**
  Removing the `!mn_public` gate put `avm2_vtable_find_mn_named` on the
  dynamic-property path for *every* `obj[expr]`, and it was written as a
  find-per-namespace loop — 7-9 hashes and 7-9 bucket walks for one
  bucket's worth of work. It was rewritten to hash once and walk the
  bucket once, testing each same-name entry against the whole set, before
  the gate was widened. (Same shape as §7.6's eager-`snprintf` trap: fix
  the cost before you multiply the call count.)
- **Instrument the vtable BUILD, not the lookup.** `property_priority_chained`
  looked like a lookup-order bug and is one — but the fact that made it
  legible was a four-line probe at the trait-append site printing the ns
  KIND of each entry. It showed `field1` internal/`field2` public in the
  base and the reverse in the subclass, which is the entire test. Guessing
  from the read side would have suggested "the subclass override didn't
  replace", which is false — there was never anything to replace.
- **Strip probes with a targeted edit** (§7.6's lesson, applied): the
  probe and the real fix were both in `avm2_class.c`, and a
  `git checkout` would have taken both.

### 8.7 Taken and deliberately NOT taken

Reached but not finished, and why — all still on the board:

- **`avm2/verify_typecheck` (+ case 3 of `avm2/rtqname_not_namespace`, +
  `avm2/scope_optimizations`)** all want the same missing thing: a
  **static type lattice in the ABC verifier**. `verify_typecheck` wants
  #1058 for `lookupswitch` on a Number, #1051 for `getslot` through a
  `CoerceA`'d value and #1026 twice for a slot index past `slotCount`;
  `rtqname_not_namespace` case 3 passes a REAL Namespace that has been
  `CoerceA`'d to `*`, which avmplus rejects at verify time on the static
  type alone. This is a genuine feature, and its failure mode is
  dangerous in a way the others are not: the rule is "throw when the
  operand is not PROVABLY typed", so any gap in our inference becomes a
  spurious #1058 on working code. Size it as its own arc, with the
  conservative direction settled first.
  (`rtqname_not_namespace` still improved 0/12 -> 9/12 and left
  `runtime_error`.)
- **`avm2/supercalls_weird`** — `super.hasOwnProperty(...)` in a SCRIPT
  init. Flash prints `true`; we (and, reading `activation.rs`
  `bound_superclass_object: None` plus the `type_aware.rs` `CallSuper`
  arm, Ruffle) throw #1035. The site is shared with the condition
  `array_access_interpreter` pins, so it is exactly the brief's "never
  widen a condition" trap. Needs evidence about what avmplus binds as a
  script init's class before touching it.
- **`avm2/getouterscope_two_classobjects`** — two causes (`null` vs
  `undefined` on line 1, and a `#1065 field` after line 9), so the
  MultinameL fix alone cannot land it.

Everything in §5.5, §6.6 and §7.7 still stands, minus
`property_priority_chained` and `e4x/Regress/regress-524214` (shipped).

## 9. Session 7 (2026-07-31/08-01) — the parallel fan-out: +24 vs +21 predicted, ONE predicted regression

Baseline `46dcf3a06` (4129/4424) → **4153/4424 (93.9%)**, CI `30679378384`
(graphics/`categories=full`, success). avm2 1078→**1095** (+17),
from_avmplus 1545→**1553** (+8), visual 138→137 (−1). Histogram:
output_mismatch 292→268, ruffle_matched +1 (a GAIN —
`uncaught_errors_stringified`), runtime_error/recomp_fail flat, OTHER
STATUS MOVES: **zero** (no disguised `pass → ruffle_matched`).

**Method: two-wave multi-agent fan-out, run in one evening.** Wave 1 = six
parallel read-only diagnosis/scoping agents (triage regen, verifier-lattice
scoping, pixel viewport, two singles deep-dives, fonts + uncaught re-measure).
Wave 2 = seven parallel implementation agents in ISOLATED WORKTREES, each
delivering a patch + canary report; patches applied to master serially with
per-patch headline re-verification, one trivial conflict, one combined CI run.
Eight commits `77bb5e660`..`73c786e3f`.

Landed: child-movie font tables (+2) · activation class /
`with(primitive)` box / callstatic scope (+3) · e4x prefix minting /
parseFloat SWF≤10 / per-depth tag queue / String AS3 keys (+4) ·
setClipboard #2007 / Fixed16 saturation / root-class binding (+3) ·
uncaught-error re-land bundle (measured net +4 in isolation) · viewport-size
offscreen capture (trace +0 BY DESIGN — image-axis measurement fix) ·
WTF-8 string storage (+5). Also: the ABC-verifier type-lattice arc is
SCOPED (`abc-verifier-type-lattice-arc.md`, +2 predicted, conservative
direction settled).

**The regression is the predicted one**: `visual/definefont4`
pass→output_mismatch — a 0-byte-silence test now printing the #1009 the
re-landed tracing surfaces; the root cause is a TLF compose invariant
(`TextFlowLine.getLineLeading` walks past the paragraph's leaf chain),
diagnosed in the bundle report and owned by a future TLF arc. The bundle's
OTHER predicted regression (`away3d_advanced_shallow_water_demo`) did NOT
materialize — it is a full pass on the merged tree: a sibling wave-2 patch
(most plausibly the root-class character binding; Flex `BitmapAsset` is a
child-SWF character class) closed the chain the bundle exposed in
isolation. **Cross-patch synergy is real: an in-isolation ledger is a
LOWER bound for a merged wave.**

### 9.1 Corrections to earlier sections (measured this session)

- §5.5 `issue_8630_placeremoveplace{,_scriptremove}`: NOT "TextField-bounds
  × timeline" — no TextField exists in either SWF. It is same-frame
  place/remove queue semantics (Ruffle `QueuedTagList`: a queued Remove
  annihilates an earlier queued Add). Shipped, minus the
  `transformed_by_script` gate (one line of `_scriptremove`, deferred).
- §5.5 `parse_float_swf10`: NOT "three causes" — one cause (SWF≤10
  accumulator span, bugzilla-513018), 4 lines. Shipped.
- §5.5 `scopes_dont_cache/order-{1,2}`: shipped in session 6, stale entry.
- §6.6 `hasOwnProperty`: NOT the ES3 prototype surface — String's instance
  methods were public-keyed instead of AS3-keyed. Shipped.
- §8.7 `supercalls_weird`: the "shared condition with
  `array_access_interpreter`" trap DOES NOT EXIST (that test contains no
  super opcode; the code comment at the throw site is a misattribution).
  Real remaining blocker: `super.prototype` in a STATIC method needs a
  class-side super chain. Script-init super binds to Object (~8 lines,
  ready) but does not land the test alone.
- Session-1's astral-plane verdict ("WTF-8 storage or pair-combining in
  every decoder — not polish") was HALF wrong: the decoders were already
  WTF-8-shaped; only six `cp=0xFFFD` discard sites + a concat seam-fold
  were needed. Population was 5 direct (+`stylesheet` as a bonus), not 2.
- The uncaught-error ledger goes stale on BOTH sides: the "+2" gain had
  been carried unmeasured since 2026-07-26 and was really +6; blocker 1
  (away3d #1065) was just a missing `ContextMenuEvent`.

### 9.2 Still open with diagnosed causes

From §8.7 minus shipped: `supercalls_weird` (class-side super chain),
`verify_typecheck` + `rtqname_not_namespace` case 3 (the scoped
type-lattice arc), `scope_optimizations` (static early binding — NOT the
lattice arc). New from session 7: `_scriptremove` final line
(`transformed_by_script`, six setters, wide blast radius); `avm2/bom`
(three causes: BOM strip, UTF-16 decode, URLVariables order — the last is
dispositioned RUFFLE_VS_FLASH); `e13_1_2_1` (XML 1.0 name-char tables,
the predicate exists TWICE); `avm1/form_loader_encoding_{2,3}` (AVM1
legacy charsets); main-movie root-class binding + child non-root bindings
(riders follow-up); embedded Flex `BitmapAsset` chain (away3d's next
error if the character-binding synergy ever regresses).

## 10. Session 8 (2026-07-31/08-01) — second fan-out: +23, one reverted trap

Baseline `1c7c23761` (4153/4424) → `07c119c50`: **4176/4424 (94.4%)**, CI
`30687131663` then corrective `30688965712` (both graphics/`categories=full`,
success). avm1 687→690, avm2 1095→**1107** (+12), from_avmplus
1553→**1560** (+7), from_shumway 196→197. Histogram: `pass` 3909→3932,
`output_mismatch` 268→246, **`runtime_error` 2→1**, `ruffle_matched` flat
at 244, `recomp_fail` 1. **Final: zero regressions, zero other status
moves.** Raw agent reports: `SWFRecomp-CC-history:SWFRecompDocs/plans/session8-fanout-reports/`.

**Method: the §9 two-wave fan-out, repeated.** Wave 1 = five read-only
diagnosis agents (triage regen + the §9.2 board) with the already-scoped
lattice arc's implementation launched immediately alongside; wave 2 = seven
implementation agents in isolated worktrees. Eight patches applied to
master serially (`3e36127c9`..`3ebcb54f1`), one trivial conflict
(`ul_set_data` — resolved to exactly Ruffle's shape: `strip_bom` feeding
the URLVariables ctor), one combined CI, one corrective commit.

### 10.1 Ledger (23 = 22 predicted-and-landed + 1 CI-only rider)

| Patch | Commit | Yield |
|---|---|---|
| AVM1 charsets (B11: cp1252 + generated Shift-JIS, Ruffle detection order) | `3e36127c9` | +2 |
| escapeMultiByte/unescapeMultiByte + URLVariables ctor/decode | `daaee588b` | +2 |
| E4X name-parts C1 (ns KIND for any-ns; attr/any-name on write+delete; two version gates) | `9c67067f2` | +7 |
| super in script inits / class-side frames + class-object scope fallback | `7ccca2c18` | +1 |
| XML 1.0 name tables (both predicate copies) + shared `avm2_strip_bom` | `b74aa0a82` | +1 |
| ABC verifier type lattice, Stage 0+1 (arc doc shipped as scoped) | `a835b09fb` | +2 |
| `transformed_by_script` gate (10 set sites, not the brief's 6) | `2a7715b7c` | +1 |
| C2 singles + C3 file-level ABC error path | `3ebcb54f1` | +7 → **+6** after revert |
| TextField-gate revert | `07c119c50` | +7 recovered, −1 given back |

CI-only rider: `avm2/superinterface_instanceof`, carried by the
superinterface cache-lifetime fix — outside the ≤5-line window, as in
every session (§4.5's rule holds: the near-pass list is a lower bound).

### 10.2 The one regression event — chasing an already-dispositioned test

CI `30687131663` scored +17 with **7 regressions**, all from one line of
the C2 batch: gating the `TextField` global to SWF7+ to win
`avm1/native_objects_swf6` line 56. Seven tests (avm1 `globals_swf6`,
`textfield_props_swf5/6`, `focusrect_property_swf6`; gnash `TextField-v5`,
`toString_valueOf-v5/v6`) pin the global as `[type Function]` and
`new TextField()` as an object at v5/v6. The test the gate won is
`known_failure` upstream, its Flash capture contradicts the Ruffle-passing
`textfield_props_swf6` on the same behavior at the same SWF version — and
this project had **already dispositioned it**: `ACCEPTED_DIFFS.md`
Category 2 carries the exact entry and the test sits in
`ignored_tests.txt`. Full revert (`07c119c50`); the narrow middle ground
(gate construction only) was measured and scores WORSE than reverting
(5-of-7 recovered vs 7-of-7).

**New brief rule (memory `triage-check-accepted-diffs-first`): every
triage row and every wave-2 brief checks its targets against
`ACCEPTED_DIFFS.md`, `RUFFLE_VS_FLASH_DIFFERENCES.md` and
`ignored_tests.txt` before pricing** — the near-pass regeneration reads
`results_graphics.json`, which has no memory of dispositions.

### 10.3 Wave-1 findings worth keeping

- **The near-pass list is almost a true inventory now**: 78 candidates,
  refilled by exactly ONE row after s7's +24 (prior sessions refilled
  5–10). `error_signature` is fully dry (max group 1). The paying keys
  were structural: an E4X ops-layer cluster, a `--dump-abc` corpus census,
  and the `runtime_error` population (still the cheapest read).
- **`avm2/bom` can NEVER pass** — no `output.ruffle.txt` exists (Ruffle
  passes it) and 3 lines are URLVariables enumeration order (fixture is
  `lastName`-first; ours is insertion order = Flash). Dispositioned in
  RUFFLE_VS_FLASH_DIFFERENCES.md; ceiling measured at 6/9. The adjacent
  find (`escapeMultiByte` + `URLVariables.decode`) was worth more than the
  target.
- **Two session-7 sizings were wrong in opposite directions**:
  `supercalls_weird` needed no "class-side super chain" (Ruffle binds a
  static frame's super flatly to `Class` — ~20 lines, one file), while
  `transformed_by_script` had TEN set sites, not six.
- Root-class binding riders: **NO-GO measured** — zero corpus tests
  blocked; main-movie binding would regress the 177 from_avmplus tests
  whose expected output ends at the #2023 throw. New finding filed:
  `class_for_char`'s child arm resolves via the ROOT domain scope, the
  larger half of `loader_duplicate_class`.

### 10.4 Left on the board

§9.2 minus shipped, plus: `e12_1` (needs recompiler `SETS_DXNS` + an
oracle ruling on single-arg `new QName(n)` DXNS capture — Ruffle does NOT
capture, avmplus does), `scope_optimizations` (lattice Stage 3, separate
arc), C3.3 (trailing #1065 after file-level VerifyError: net 0, wins
`verify_method_info_duplicate` but demotes `verify_method_info_oob`),
`loader_duplicate_class` (3 independent fixes incl. the child-domain
resolution above), and the stale `avm2/ignored_tests.txt` bucket
(`url_vars`, `url_loader`, `urlrequest` listed but passing — prune pass
wanted).


## 11. Session 10 (2026-08-01) — the DUAL-AXIS fan-out: trace +12 exact, pixels +45 vs +34

Baseline `feb8882b0` (4176/4424 trace, 172/566 pixels) → `c4496a4c8`:
**trace 4188/4424 (94.7%)**, **pixels 217/566 (38.3%)**. ONE CI run
`30713776612` (graphics/`categories=full`/`images=true`) graded both axes.
**Zero regressions on either axis, zero other status moves.** 8 commits
`734a0fc2f`..`c4496a4c8`; raw reports `SWFRecomp-CC-history:SWFRecompDocs/plans/session10-fanout-reports/` (8 wave-1
+ 8 wave-2). First session drawing targets from BOTH boards
per the user's dual-axis direction; the two-wave shape held unchanged.

### 11.1 Ledger

Trace +12: hygiene (heavy_tesselation recomp-timeout 30→300s, e12_1 DXNS
×2 sites) · symbols (B5 AS3-tag suppression, B8a never-placed-binding gate)
· singles (StyleSheet ×2, StaticText.text ×2, hittesting full-pass +
getobjectsunderpoint rider) · taxonomy (toLocaleString_rt→ruffle_matched,
Error1081 full pass). Pixels +45 (predicted +34; 11 riders): text 14+
(edittext_selection_leading ×12 + autosize riders) · phase-cxform 13
(border_transform 4, cxform 5, attached-bitmap 3, loop-phase 1) · button 5
· blend 2 flips + 15 band moves 56–96% · riders incl. acid-blend-2 ×2 more
frames, define_font_glyph_table_overlap, acid-child. Band accounting:
improved 65 / worsened 22, ALL worsened fail→fail (caret_empty hairline
family +36 channels from the device-box corner-pixel trade; place_object_test
+73%; cab/masks .03/.04 ~+70% — flag for the next pixel board).

### 11.2 Method notes (what changed vs s7–s9)

1. **The near-pass well is a closed inventory**: 59 candidates, ZERO refill
   after s8's +23. Both error-string keys stayed dry; the paying key was
   capability-gap × oracle-conflict cross-checking.
2. **Wave-1 evidence-finishing agents now REFUTE briefs, profitably.**
   Four brief errors caught before they cost anything: PerspectiveProjection
   was NOT an oracle conflict (test.toml tolerance already covers it — back
   in the live pool); C3.3's "net 0" hid a ruffle_matched demotion; the B7
   GC-retry probe was use-after-free by construction (locals are invisible
   to the collector — scoped as the "GC during long loops" arc, do NOT
   re-file as polish); B6's diagnosis was inverted (state children must be
   ADDED to getObjectsUnderPoint, and reporting the SUBTREE beats Ruffle).
3. **The 8-patch serial merge hit ONE textual + ONE semantic conflict, same
   file**: text's alpha-only `avm2_text_slots` vs phase-cxform's full
   `avm2_alloc_cx_slot` (resolved: full cxform wins), and button's new
   `avm2_render_node` call site vs phase-cxform's widened signature
   (compile_fail at merge, fixed by passing `&node_cx`). When two patches
   restructure the same walk, headline-re-check EVERY patch pair that
   touches it — the per-patch checks caught it immediately.
4. **Graphics slices priced by mechanism flip cleanly; near-pass counts do
   not.** simple_loop_test "5 flips" was 1 flip + 4 demotions-to-hairline
   (the phase fix was still right — the residue is now single-mechanism).
   Blend "12 of 23" was 2 flips + 15 near-total band moves: `max_outliers=0`
   means only zero-residual flips, and the residual is ONE pre-existing
   extra element inside blend groups (visible pre-patch; the follow-on lead
   that likely unlocks the whole directory).
5. **Trade recorded**: EditText device-box now draws its bottom-right corner
   (3 border_transform flips) at the cost of edittext_device_transform_
   small_rotation sitting at exactly 11/11 outliers and caret_empty's
   hairline excess rising 48→84. Revert = `line_rect = 0` in the device_box
   branch of `textfield_render_cb`, cost −3 flips.

### 11.3 Left on the board

Trace: `graphic_linkage` (script-`new` vs timeline instantiation
discriminator in `display_native_init` — own batch, high-traffic arm);
B8b lazy script inits (rewrite of the step-3/4 contract the from_avmplus
drivers pin); B9 device-font test.toml TTFs (scope first); B7 → the GC arc
(shadow stack vs conservative C-stack scan, w2-taxonomy report §B7);
PerspectiveProjectionClass (~2 mechanisms, +1); loader_duplicate_class
cause C; heavy_tesselation is now a pixel candidate.
Pixels: blend residual extra-element (one mechanism, likely most of
`visual/blend_modes`); masks (4 defects, A=stencil-union gating 2 flips
HIGH risk, full slice needs the AVM2 T7 arc — wave1-gfx-masks report);
`avm2_button_scroll_rect`/`bitmapbuttons` (need AVM2 clipping / bitmap
fills); button2 states ×3 (Fix B landed, needs mouse-driven repro);
cacheAsBitmap = CARRIER (7 real cmps = alpha-mask path + size gates, pair
with a Filters arc); cab/masks .03/.04 + place_object_test worsened bands.

## 12. Session 11 (2026-08-05) — dual-axis fan-out #3: trace +17, pixels +40, zero regressions

Baseline `c4496a4c8`-run (4188/4424, 217/566) → `6de650432`: **trace
effective 4203/4422 intersection (+17 vs +15 predicted, 0 regressions, 0
other status moves)**, **pixels 257/566 (45.4%, +40, 0 regressions, bands
improved 73 / worsened 0)**. ONE CI run `31075033086`
(graphics/`categories=full`/`images=true`). 8 wave-1 + 8 wave-2 Opus agents,
9 commits `bed9d894b`..`6de650432` + results merge. Reports:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session11-fanout-reports/`.

### 12.1 Ledger

Trace +17: triage-batch +7 (B1 malformed-sibling IOError ×2, DocType case,
constructsuper #1009, System.exit #2017, B4 dual load-cancel queues, B5
SWF≥17 API gate) · b9-fonts +4 (device-font TTF trio + scale_x rider; 2 more
at known_failure ceiling → ruffle_matched) · display-singles +2
(graphic_linkage, PerspectiveProjectionClass) · b8b-lazyinit +2 (doabc
normal+goto; delayed_symbolclass 16/28→2/28 blocked on frame-1 LAZY,
out of charter) · 2 unattributed riders. Pixels +40: quality-MSAA 24
(17 predicted + 7 sweep) · caret_empty ×12 · button2 ×3 · acid-clip 1
(masks clobber fix). masks excess 248261→1686 (defect-A × MSAA combined,
better than either alone). New `regression/mask_sibling_union` (first mask
regression test, byte-exact golden).

### 12.2 Method notes (deltas vs s10)

1. **The dominant pixel mechanism was found by CONVERGENCE**: three
   independent wave-1 agents (blend, masks, clipping) each hit the same
   wall — goldens exported at `quality="low"` = 1-sample vs our hard-coded
   4× MSAA. The "one extra element in blend groups" premise from s10 was
   REFUTED; the probe pixel was an AA fringe saturating under `add`.
2. **Wave-1 refutations again paid before implementation**: GC arc (census
   = 1 test, and even a perfect collector converts it OOM→timeout — real
   owner is a dependent-string arc, 2-3 sessions for +1, not scheduled);
   B8b "arc-sized rewrite" (real blast radius: 9 SWFs corpus-wide);
   loader_duplicate_class cause C (only pays as full A+B+C batch); CAB
   standalone (6 of 7 cmps are mask-arc debt); bitmapbuttons (whole-stage
   AVM2 static-bitmap upload gap, not a button bug).
3. **A stalled wave-2 agent was revived by SendMessage** after ~105 min
   idle (detached background sweep = no wake-up ever). Probe first
   (transcript mtime + ps + deliverables), then message with "resume
   actively, cap the sweep, finalize" — it delivered +24 within the hour.
4. **Serial merge: 8 patches, ZERO textual conflicts** (agents were told
   siblings' file lists up front and kept edits localized/wrapper-shaped);
   the quality×masks `render_webgpu.c` semantic pair was CI-ruled clean.
5. **Upstream corpus drift observed at CI**: download_tests.sh removed
   `avm2/av_networking_params` + `av_tag_data` (passing locally from cache)
   and added 4 new failing tests (`av_classes`,
   `avm1movie_addcallback_call`, `flash_trace`, `groupelement_text`) —
   denominator moves, not regressions.

### 12.3 Left on the board

Trace: triage's B2 verifier method_info is a hard oracle conflict
(verify_method_info_oob pins the opposite — leave); B6 morph hit-test is
recompiler-side (stroke tessellation missing from shape_data); the 4 new
upstream tests; `edittext_device_transform_layout` (bounds.x_min+GUTTER
layout offset, wide blast radius, ~+1); number→string tie-break
(half-away-from-zero vs tie-to-even; corpus-wide risk, isolated by the PP
work, 14 lines in avm2/perspective_projection); gap 6-10 shoulder (37
tests); dependent-string arc (bug_483783, 2-3 sessions, +1 — not
scheduled). Pixels: masks residual now single-mechanism c_small (1686) —
next mask defects B/C/D per wave1-gfx-masks; `avm2/mask_reapply` tag-path
no-op mask (new unowned bucket); scrollRect stencil sketch ready
(wave1-gfx-clipping §8) but needs its flips unblocked; blend_modes capped
at a_epsilon by sub-pixel ties (do NOT scope); F5 layer groups + F7-AVM2
remain; AVM2 static-bitmap upload (bitmapbuttons blocker) unscoped.

## 13. Session 12 (2026-08-06) — dual-axis fan-out #4: trace +25, pixels +28, zero regressions

### 13.1 Ledger

Closeout run `31090651530` at `1f8396f57` (10 commits `2ed78f692`..`1f8396f57`,
results merge `9c7a2dcb2`): trace effective **4204 → 4229 intersection (+25,
vs ~+25 predicted)**, pixels **258 → 286/567 (50.4%, +28)**, **zero
regressions and zero worsened bands on both axes**, 38 bands improved.
7 wave-1 + 9 wave-2 + 1 rider + 1 reconciliation agent; 11 patches, reports
in `SWFRecomp-CC-history:SWFRecompDocs/plans/session12-fanout-reports/`.

Per-patch trace yield: w2-xs +8 (8/8 exact-pin singles), w2-errframes +8
(T1 stack-trace frames, 41% of live mismatched lines), w2-avclasses +5,
w2-avm1movie +1, w2-singles +2, w2-textblock +1 eff. Pixels: bitmapmax+masks
pair +23 predicted → acid×16 + acid-clip-3×2 + acid-color/image/big +4 +
mask_reapply, plus riders pixelbender_effect_twirl, acid-textfield-scroll,
flash_text_TextField2; autosize +2 (auto_size/width at exactly 18=limit,
leading_define_font). Filters pair: 0 flips by design, 12/13 comparisons
-17..-93%, two engine-wide bug fixes (uniform ring: writeBuffer-vs-Submit
ordering made every blur single-axis; radians-vs-degrees filter angles).

### 13.2 Method notes (deltas vs s11)

- Mid-flight scope collision (bitmapmax and masks both implementing AVM2
  clipDepth) was resolved by SendMessage: warn the still-running agent, then
  delegate the reconciliation to it (superset merge, union canary). Cost one
  extra agent-cycle; caught before merge by `git apply --check` stacking.
- Rider-on-top-of-sibling-patch worked: filters-inner applied
  w2-gfx-filters.patch in its worktree, committed locally, delivered a
  stacked diff. Pair landed as one commit (land-together-or-drop).
- The isolation guard can block worktree agents from writing deliverables to
  the main tree — copy them out of `<worktree>/SWFRecompDocs/...` instead.
- "s11 worsened textblock_line_changes" was refuted by bisect: upstream
  REWROTE the test (expected_lines 158→282). Gap-histogram diffs must also
  diff expected_lines; stale local mirrors report the old numbers.
- Wave-1 refutation rate stayed high and profitable: F5 (0 flips), fonts
  "cheap head" (unit error: channels ≠ comparisons), acid "gradient ramp"
  (actually missing AVM2 clipDepth), B6 morph "recompiler emits it" (only
  into the AVM1 tag stream), filters "~11 cmps" (budgets vs residual).

### 13.3 Left on the board

Trace: T7 describeType is the largest mechanism (24 live tests, ~6800
lines) — needs a scoping doc, not a patch. loaderinfo_quine (1004 lines,
LoaderInfo.bytes). ImportAssets fetch-queue one-liner (+1, action.c:34563
entry==NULL early return). mixed_avm/avm2_loads_avm1_v9 one line from pass
(needs AVM1 child execution, dual-VM arc). advance_u16 recompiler s16→u16
(solved in w2-gfx-autosize-report §7, unshipped: generated-ABI reach).
C3b MethodInfo-N naming needs ABC debug_name modeling (recompiler item).
s11 hygiene never applied: ignore-list recs for avm2/loader_applicationDomain
+ avm2/swz (need ACCEPTED_DIFFS entries first). Pixels: mask defect B (s10
design has a UAF — redesign), defect C AVM2 scrollRect half (~20 lines,
w2-gfx-masks v1 report §6.1); char-id-0 "empty depth" sentinel blocks all 5
embedded-video tests (h263 blank + VP6 worth 0 until fixed, 21 tag.c sites);
acid-blend-2 B-channel halving in blend composite (may re-open capped
blend_modes rows); filters struck from flip leads (shared low-amplitude
render residual vs 0-18 budgets); simple_shapes/masks 1686 = rasterizer tie
at MSAA=1, reclassify hairline_edge_drift, do NOT re-book as mask work.

## 14. Session 13 (2026-08-06) — dual-axis fan-out #5: trace +8, pixels +15, zero regressions

Commits `8fdda9ca9..fb36ba110` (9 patches + hygiene, 10 commits), results
merge from run `31130292354` (graphics/full/images=true). Trace effective
4229→**4237** (+8, intersection 4427, histogram clean — no new crash
statuses). Pixels 286→**301/567 (53.1%)** (+15, denominator stable).
6 wave-1 + 9 wave-2 + 1 hygiene agent; reports in
`SWFRecomp-CC-history:SWFRecompDocs/plans/session13-fanout-reports/`.

### 14.1 Ledger

Trace (+8): describeType P0-P2 (+3: describe_type_basic, describe_type_json,
bug_539328 ruffle_matched); action-order rider (+2: remove_different_level
level-root enterFrame eligibility, action_execution_order_test via
subtest-scoped known_failure harness fix); trace singles (+3:
loaderinfo_quine root_swf_bytes weak-symbol embed, avm1_non_swf_import
tag_init preload fetch, error_stack_trace all-four naming rules).

Pixels (+15): video VP6 family ×4 (char-id-0 recompiler alias + BT.601
exact YUV); curve-subdiv ×7 (acid-blend-2 output.15 + timeline_loop ×6);
pixel rider ×2 (release_swf17 getStackTrace null, drawing_api/cursor
moveTo/lineStyle path-split); advance_u16 ×1; cache_as_bitmap/masks
output.07 ×1 (mask work bonus). avm2_button_scroll_rect landed a_epsilon
(9 excess) — predicted flip became near-pass. Band moves: 15 improved
(text_field_mask −100%, h263 −98%, scroll_rect_mask −97%,
displayobject_scrollrect −94%, cache_as_bitmap/masks family −75..−95%,
netstream_play_flv −97%); worsened: simple_shapes/masks tie pair +56%
(c_small→c_small, dispositioned rasterizer tie, curve-geometry side
effect) and bevel family +6-7% (fail→fail, filters already struck).

### 14.2 Method notes (deltas vs s12)

- Wave-1 refutation rate was the session's defining feature: 8 material
  refutations before implementation spent anything (T7 "scoping" label
  collision + 2.6× line undercount; char-id-0 21-sites→56 killed the
  occupied-flag refactor; acid-blend-2 B-halving → single stray pixel →
  curve flattening; mask-B s10 pricing 2 flips→0-1; ImportAssets one-liner
  wrong layer; lroundf refuted empirically; output.26 chord-joint pixel).
- `refs/stash` is SHARED across worktrees — two agents popped each other's
  stashes (both recovered). Worktree A/B legs must use `git diff` +
  `git apply -R`, never stash.
- Curve-subdiv grading: local Dawn reproduced all 67 CI comparison numbers
  exactly (before leg), making local grading CI-fidelity for tests where
  local==CI-actual — check per test, don't assume either way.
- Detached-sweep stale pollers re-notify the coordinator repeatedly after
  agent completion; harmless, ignore them.
- Serial merge with per-patch headline re-check: 9 patches, zero textual
  and zero semantic conflicts (sibling-files-in-brief practice held).

### 14.3 Left on the board

Trace: T7 P3 (recompiler ABC metadata → describe_type_metadata, +1) and
P4 playerglobal descriptor slices (+3/+11/+6, arc-sized;
describe_type_native is the clean pilot); AVM1 tick-pipeline arc (test11:
per-clip EF+advance adjacency, 3 of 5 assertions — an arc, not a rider);
avm2_loads_avm1 needs AVM1-child-execution AND LocalConnection bridge (two
arcs). Pixels: vertex-placement defect at curve joints (acid-blend-2
output.26, spun out of curve-subdiv); bitmap-fill U-pinning
(acid-bitmap-fill 100k + acid-bitmap-draw_quality ×194k — biggest single
pixel lead); Equal/IncrementClamp stencil intersection (3 named
beneficiaries incl. displayobject_scrollrect residual 12382);
AVM1 scrollRect translate (scroll_rect_mask residual 11310, transform-
composition work); deblocking (MAX_EMBEDDED_VIDEO_STREAMS 8→16 + flags
byte + 559-line deblock port); hairline_edge_drift is ≥2 mechanisms —
splitter is "large-deviation DefineShape quadratic present", worth a
re-triage after curve-subdiv.

## 15. Session 14 (2026-08-12) — dual-axis fan-out #6: trace +28, pixels +9, zero code regressions

Commits `f552cf8af..bf585e448` (9 code patches + hygiene, 10 commits), CI run
`31647430265` at `bf585e448` (graphics/full/images=true), results merge
`b15b9cbdf`. Trace effective **4237 → 4269 / 4443** = intersection **+28**
(29 gains, histogram clean, runtime_error flat) + **+4 drift** on 16 new
upstream tests (denominator 4427→4443). Pixels **301/567 → 310/569 (54.5%)**:
+8 intersection flips + the new `regression/mask_nested_intersect` passing;
bands improved 7 / worsened 0. 7 wave-1 + 10 wave-2 agents; reports in
`SWFRecomp-CC-history:SWFRecompDocs/plans/session14-fanout-reports/`.

### 15.1 Ledger

Trace (+28 intersection, exactly the four patches' predictions):
describeType T7 P0 gate + P3 metadata + P4 pilot (+9); fuzz block AVM1
timeline-order — ASF_SORT_CAP depth-index-vs-count + unterminated
DefineSprite (+15, fuzz suite 14/30→29/30, both prior ruffle_matched rows
upgraded to exact pass); host-I/O bucket re-cost (+3); watch re-entry
unified counter (+2, ACCEPTED_DIFFS Cat 10 RESOLVED). Pixels (+9):
stencil Equal/IncrementClamp nesting model (6× cache_as_bitmap/masks +
regression/mask_nested_intersect); AVM1 scrollRect end-to-end
(scroll_rect_scaled); bitmap-fill content-size tiling (acid-bitmap-fill).
Band moves: deblocking 2 906 999→104 (−99.996%, filter ported, 11/12
streams byte-exact); displayobject_scrollrect 12382→10;
scroll_rect_mask 11310→42; netstream_play_flv 1654→44;
scroll_rect 18378→2056; simple_shapes/masks pair 2624→1738 (wrong→right,
disposition partially refuted, flagged for re-baseline).

### 15.2 Accounting corrections (vs the wave-1 audit)

- The "regression" `avm2/textblock_line_changes` (ruffle_matched→
  output_mismatch) is an upstream TEST REWRITE: 282-line fixture at
  baseline, 481 lines in this run — the s12 trap on the same test family.
  Zero code regressions both axes.
- The audit's "+9 free drift on 11 on-disk ungraded tests" was WRONG in
  detail: upstream de-duplicated those dirs (they never reached CI); actual
  drift was a new matrix3d/textblock batch, +4 effective of 16 new tests.
  The watch_special pair flips booked to nothing.
- Wave-1 refutation rate stayed the defining feature: fuzz "error-recovery"
  premise (actually timeline order), morph P1 "+7" (zero quadratics in the
  named tests), U-pinning label (padded-layer tiling), test11 "one defect"
  (three), stencil rider set, scrollRect rounding rule, board §5 stale
  dispositions (already applied). Board pricing survived contact at ~50%;
  mechanism GO/NO-GO verdicts survived at 100%.

### 15.3 Left on the board

Trace: T10-playerglobal-descriptor arc (13 all_classes rows, ~16.5k lines,
needs typed member registration); fuzz 16th row (`e152812e2cfc`, depth-1015
placement warning, +1 self-contained, canary set named in the fuzz report);
watch_virtual_property dispatch-ordering (+1, watch must precede the
virtual-setter walk); textblock_line_changes re-triage vs the new 481-line
fixture (arrived with textblock_releaselines + textline_raw_text_length —
likely one FTE mechanism); matrix3d batch (9 failing rows, one class —
biggest new cluster); action_order arc DEFERRED with full plan
(wave1-avm1-tick.md = diagnosis of record, pair with extend_test for +2
ceiling). Pixels: displayobject_scrollrect at 10 channels (1-sample edge
tie, budget 0 — lavapipe AA class); morph ratio plumbing (end positions
never reach the rasteriser); morph path-command pairing half (~40 lines →
avm1/movieclip_hittest_shapeflag); scale-aware tolerance leg B HELD
(re-measure at 2 twips; archived patch beside the morph report);
acid-bitmap-draw_quality = dynamic_bitmap_max size-gate decision (VRAM
17→67 MB per AVM2 movie); blend-layer alpha defect (acid-blend-2 output.26,
renderer, one-dump bisect); blur_fractional/blur_quality structural extra
ink (774k/821k, un-struck by hygiene); displacement-map trio.

## 16. Session 15 (2026-08-13) — dual-axis fan-out #7: trace +29, pixels +14, zero regressions

Commits `98c6f99bd..82ec2a359` (15 code/doc patches + header fix + results
merge), CI run `31748059158` at `3db858cbc` (graphics/full/images=true).
Trace effective **4269 → 4298 / 4443** (+29 intersection, 29 gains, 0
regressions, histogram clean; +3 bonus ruffle_matched→pass upgrades:
int/uint_toprecision, e15_7_4_7_1). Pixels **310 → 324 / 569 (56.9%)**:
+14 flips, 0 regressions, bands improved 13 / worsened 0, drift 0/0.
7 wave-1 + 12 wave-2 agents; reports in `SWFRecomp-CC-history:SWFRecompDocs/plans/session15-fanout-reports/`.

### 16.1 Ledger (trace +29)

watch-on-addProperty (+1, full pass vs Flash oracle; watcher never fired at
all on addProperty props — un-ignored from ignored_tests.txt, entry had no
backing disposition); Matrix3D member semantics (+9, one file, missing-class
premise refuted); smalls (+3: asbroadcaster MOVIECLIP receiver,
sub_super_same_field static early-bind, number_convert_edge_cases);
AVM1-child-under-AVM2 timelines (+3 of a 14-row cluster that proved to be
3 unrelated problems); textblock FTE (+4 incl. visual/definefont4 TLF free
rider); T10 playerglobal descriptors slices 1-5 (+8 exactly as priced);
fuzz 16th row (+1, fuzz 30/30, block closed).

### 16.2 Ledger (pixels +14)

s16→s32 shape-delta sign fix (acid-blend, acid-blend-2.26 — 17-bit SB
fields, mis-signed |Δ|≥32768); capture cap 16→32 (acid .17/.18);
hasPlayingSprites recursion (acid-video .10/.20); lossless2 format 4
(+ grow-on-Z_BUF_ERROR); blur plumbing + budgeted bitmap capacity
(blur_fractional, bitmapdata_filter_sourcerect) + displacement CPU rider;
runtime lyon/Levien flattening leg R (displayobject_mask, loader_events ×2);
free rider avm2_button_state. Band moves: applyfilter_blur −94%,
blur_quality −80%, morph_test1 −76% ×5 (OOB fix + stroke end-colors).

### 16.3 Incident of record

First closeout run `31746548765` was POISONED: `git add -u` silently
skipped the new `curve_flatten.h` created by `git apply`, so every CI test
compile_failed (0 passes all suites). The WASM link-smoke job caught it;
results never merged; header committed at `3db858cbc`, re-dispatched clean.
RULE: after `git apply`, stage by name including NEW files from
`git apply --stat`; never bare `git add -u`.

### 16.4 Left on the board (session 16)

Trace: all_classes/display 6-row surface (+6 all-or-nothing; slices 1-5
built every mechanism except the declaredBy/defining_class re-point shape,
which the s15 XMLDocument fix now demonstrates); AVM1-child remainder
(depth constant −77824 for Loader-loaded AVM1 roots — derive from Ruffle's
depth model, 2 of 4 remaining lines on avm2_loads_avm1; mouse/focus
bridging rows are a separate cluster); number_convert_errors (int/uint
primitive dispatch, structural); bug_483783 NO-GO stands (arena genuinely
99.998% full; third-arc option: avmplus dependent strings, needs GC
single-block-free change); gnash array/MovieClip v6-8 and eforin NO-GO
evidence recorded in wave1-trace-board.md; action_order re-priced to +1
with a named −1 (test12 onLoad gate tag.c:772-788) — DEFER stands;
ignored_tests.txt "Permanently accepted diffs" heading: 6 remaining names
have no backing disposition entries (w2-watch-order-report.md §6) — audit.

Pixels: flattening leg C HELD for a SOLO dispatch (recompiler lyon port:
masks 1738→1497, −25-38% vertices, bounds shrink ~1 twip trace effect —
never bundle; patch archived in SWFRecomp-CC-history:SWFRecompDocs/plans/session15-fanout-reports/); AVM2 filters
Route 2 = offscreen/composite arc (~250-350 lines, five traps incl.
object-sized FilterSource vs our stage-sized textures); morph
end-color per-character offset (tag.c:6966 + avm2 twin :3197 index from c
not morph_end_color_start+c — needs tagDefineMorphShape signature change);
simple_shapes/masks 0.62px offset is a scale/transform defect (slope
differs — NOT flattening, NOT the old disposition); acid-large OOM (2.52GB
VK_ERROR_OUT_OF_DEVICE_MEMORY — dynamic-layer budgeting arc);
bitmapdata_applyfilter_blur residual is device-font text; morph pixel
ceiling +1 gated on gradient morph fill (tranche); cache_as_bitmap/morph
(2832, max diff 1) → disposition. Method note: on max_outliers=0 rows band
count is not monotone in correctness — compare changed-region bbox +
colour histogram vs golden before ruling NO-GO.

---

## 17. Session 16 (2026-08-14/15) — dual-axis fan-out #8: trace +15 (4313/4443 eff; +19 gains, 3 drift), pixels +13 (337/569, 59.2%), 2 regressions fixed post-run

Commits `cd04f80b9..86434112a` (13 session commits, 11 wave-2 merges + the
wave-1 archive), closeout CI run `31874872388` at `86434112a`
(graphics / full / images=true). Baseline was trace **4298 / 4443 effective**
and pixels **324 / 569 (56.9 %)** from run `31748059158` at `3db858cbc`.
**Predicted: trace +19, pixels +12.** Measured: trace **4298 → 4313/4443 eff (+15 intersection = 19 gains − 4 effective→fail, of which 3 are upstream drift on gnash Sound-v6/7/8 and 1 is a real regression fixed post-run)**,
pixels **324 → 337/569 (59.2%; +13 = 14 gains − 1 regression fixed post-run)**, 2 real regressions both fixed in the follow-up commit (avm2/verify_method_info_oob: load-rejected ABC must ignore DoABC2 LAZY_INITIALIZE; visual/define_bits_lossless2_rgb15: bitmap smoothing only exists from SWF 8 — Ruffle read.rs) and re-graded by run 31877239992 at `aeebf9ede` (results merge `c7b284034`): both rows back to pass, 0 regressions either axis → final trace **4317/4453 eff** (denominator +10 upstream arrivals: avm1/sound_load_* ×7, avm2/matrix3d_* ×3) and pixels **338/569 (59.4%)**, bands 32 improved / 2 worsened (acid-scale 302→320, strokes/scale 66243→70119, both <7%), drift 0 new / 0 gone in the graded intersection; upstream master has since added avm1/sound_load_* ×7 + avm2/matrix3d_* ×3 and rewritten from_gnash Sound-v6/7/8 output.ruffle.txt (loadSound/onSoundComplete — new AVM1 Sound lead).
7 wave-1 + 11 wave-2 agents; reports and patches in
`SWFRecomp-CC-history:SWFRecompDocs/plans/session16-fanout-reports/`.

Merge order (each merged as its own commit with a per-patch ledger in the
message): w2-ignore-bucket · w2-all-classes-display · w2-gfx-filters · w2-geom ·
w2-trace-smalls · w2-gfx-shapes-morph · w2-avm1-child · w2-gfx-vram ·
w2-gfx-gradient (+ w2-gfx-opaque's bitmapfill leg) · w2-gfx-opaque ·
w2-gfx-flatten-legC.

### 17.1 Ledger (trace +19 predicted)

- **ignore-bucket +2** — `avm2/bitmapdata_draw_alpha_erase` (BlendMode
  ALPHA/ERASE on the CPU `BitmapData.draw` path; exact-integer premul round trip
  through `FLASH_PREMUL_FACTOR` — the naive float unmultiply is off by one) and
  `avm2/edittext_tag_indent` (DefineEditText `Indent` is **SI16**, not UI16;
  SWF19 is wrong and Ruffle carries the same note — our AVM1 reader was already
  right, only `abc_timeline.cpp` was unsigned; exactly 2 SWFs corpus-wide carry
  a negative indent, and they are the same fixture).
- **all_classes/display +6** (swf9/10/11/12/13/30, all-or-nothing, all six pass).
  Derived — not transcribed — from Ruffle's playerglobal `.as` stubs by a new
  checked-in generator (`tools/descriptor/`, 4 Python files, none compiled);
  `check_model.py` grades the model against the six expected files at **0 / ~2900
  element mismatches** with no build, which is why the arc landed in one build
  cycle. 497 member rows / 82 parameter lists / 18 ctors / 115 constants /
  54 declaredBy re-points / 7 hides / 1 shadow row = 1,114 generated lines
  spliced into `avm2_globals.c` between markers. 14 new classes, 32 class API
  gates, 6 marker interfaces, and the
  `StageQuality.{EIGHT,SIXTEEN}_X_LINEAR → HIGH_8X8[_LINEAR]/HIGH_16X16[_LINEAR]`
  correctness fix. New describe-only mechanisms: `DtDescRedecl` (re-point OR
  hide, applied as a post-pass — deliberately **not** the s15 `defining_class`
  mutation), `DtDescClass.chain_lookup`, `access` on the non-synthetic path.
- **geom +3** — `avm2/matrix`, `avm2/geom_transform`,
  `from_shumway/avm2/flash/geom/matrix3d/TransformBasics`. Five gaps:
  `Matrix.copyRowTo`/`copyColumnTo` never registered; `copyColumnFrom` **is
  literally `copyRowFrom`** in Flash (an FP bug Ruffle replicates and the oracle
  proves); `createBox`'s rotation argument is optional; `Transform.matrix` /
  `.matrix3D` duality via Ruffle's `has_matrix3d_stub` bit (carried as a
  `dont_enum` dynamic prop, **no new struct field**); `getRelativeMatrix3D` +
  Error #2189 (an FP rule Ruffle does **not** have — its own
  `output.ruffle.txt` is doubly stale, so `ruffle_matched` was never reachable
  and full Flash parity was).
- **trace-smalls +4** — `avm2/delayed_symbolclass` (`runSWF_avm2` step 3 eagerly
  init'd every ABC's last script regardless of `LAZY_INITIALIZE`; the deferred
  SymbolClass machinery was already correct, 17 lines, gated on `root_class`);
  `from_shumway/acid/acid-morph` (MorphShape excluded from `has_pick_geometry`,
  so hit tests fell back to the START shape's bounds — new ratio-lerped
  triangle arm in `shape_contains_local`, same math the CPU rasteriser draws
  with); `from_shumway/as3-loader/LoaderTest2` (`loader_boot_child_swf` called
  `run_frame_internal` but never `flush_queued_places`, so the loaded root had
  no named children when `complete` fired); `import_assets/avm1_imports_avm1`
  (`actionImportAssets` sets `catch_up_mode` **and** `g_tag_skip_mode`, and the
  emitted guard `if (!catch_up_mode || g_tag_skip_mode)` is then true — the
  imported movie's own frame-1 DoAction ran).
- **avm1-child +4** — `mixed_avm/avm2_loads_avm1{,_v9,_v10}` and
  `avm2/localconnection` (890 expected lines, **unpriced by wave 1**). Four
  legs: Loader-loaded AVM1 root depth `-77824` (Ruffle
  `LOADER_INSERTED_AVM1_DEPTH + AVM_DEPTH_BIAS`); `addChild(AVM1Movie)` → #2180
  for a root SWF > 9; an AVM1 mouse **broadcast** bridge under AVM2; a cross-VM
  LocalConnection bridge in both directions (two `has_channel`/`deliver` pairs,
  never a merged registry) plus an `AVM1Movie` x/y mirror into the AVM1 root.
  `mixed_avm` now has exactly one row left (`avm1_loads_avm2`, the build arc).
- Doc riders: `avm2/avm1_root` written up as a RUFFLE_VS_FLASH row (`_level-61440`
  vs `_root`); `avm2/ignored_tests.txt`'s stale "needs graphics renderer"
  heading re-triaged by name and owner; `geom_transform` pruned from that list.

### 17.2 Ledger (pixels +12 predicted)

- **filters +4** — `visual/filters/glow_pass_scaling` (**byte-identical to the
  golden**, max diff 0), `visual/cache_as_bitmap/contains_grown_filter`,
  `visual/filters/blur_quality`, `visual/filters/blur_pass_scaling` (needs both
  legs). Three routes: AVM2 `DisplayObject.filters` cut 1 (stage-space offscreen
  capture through the existing `filter_tex_a/b` ping-pong — no new pipeline, no
  `render_stub.c` twin, ~240 lines in `avm2_display.c`); a nested-sprite filter
  arm in `tag.c::render_display_list` gated on `!g_clip_mask_capture` and a new
  `g_filter_capture_depth`; and CPU `applyFilter` blur rounding
  (`denom = 255 * full_size`, `floor` not `floor(x+0.5)` — two substantive
  lines).
- **shapes-morph +1** — `visual/cache_as_bitmap/morph` 2832 → **0**. AVM1 morph
  colour lerp must **truncate** on the u8 scale like Ruffle's `lerp_color`
  (ratio 43691 on RED→BLUE gives `84.9975`; we rounded to 85). Our AVM2 twin
  already truncated. Also landed, no pixels: mask stencil omits strokes for
  timeline-character maskers (`simple_shapes/masks` and `masks_equal_clipdepth`
  1738 → 359 each), and the per-character morph end-colour base fix (hygiene).
- **vram +1** — `from_shumway/acid/acid-large` `no_render` → **pass** (0
  outliers, max 3 vs tol 11). `BITMAP_ARRAY_HARD_LIMIT` = 1.5 GiB in
  `plan_dynamic_bitmaps` (lavapipe's 2 GiB `maxMemoryAllocationSize`) **plus**
  per-fill bitmap smoothing (SWF fill bytes `0x40/0x41` → a second Linear
  sampler; `0x42/0x43` keep Nearest through the unchanged expression).
- **gradient +4** — `visual/gradient_nonsequential_ratios`,
  `gradient_same_ratios`, `gradient_radial_same_ratios`, `gradient_issue_9892`
  (the last needs the linearRGB leg). One shared texel-indexed ramp walk
  (`SWFModernRuntime/include/gradient_ramp.h`, **new file**) ported from
  `CommonGradient::new`: one cursor step per texel, `alpha = 0` pin on equal
  ratios, never sorts, always exactly 256 rows. The old segment walk emitted
  **336** rows into a 256-row slot for `gradient_nonsequential_ratios`.
- **ignore-bucket +2** — both trace fixes above also flip their image
  comparison (15 000 → 0 and 7 884 → 0). Neither was on the pixel board's flip
  list; the gfx board carried them only as soft `[trace-ign]` rows.
- **Band moves, no flips**: `visual/opaque_background` 231 232 → 3 856 and
  `avm2/displayobject_opaque_background` 17 004 → 20 (opaqueBackground now
  implemented on all three paths — PlaceObject3 BackgroundColor kept by the
  recompiler under Ruffle's `version >= 11` + `alpha > 0` rules, AVM1 property,
  AVM2 accessors, painted before the mask/scrollRect push at cxform slot 0);
  `avm2/graphics_bitmap_fill` 136 030 → 76 870 and `avm2/graphics_bitmaps`
  185 430 → 43 013 (AVM2 `beginBitmapFill` routed to the existing
  `renderer_draw_bitmap_tris`); `from_shumway/acid/acid-filter`
  152 866 → **482** (watch, tol 4 / max_outliers 0);
  `blur_scales_with_screen` 69 254 → 30 810; `acid-gradient-2` 12 555 → **79**;
  `graphics_gradients_nulls` 117 600 → **600**; `acid-bitmap-fill`
  67 908 → 63 432 (97.0 % → 90.6 % of budget); `acid-color-0` 34 323 → 32 532.
  Leg C adds `simple_shapes/masks` 1738 → 1497 alone (**181** stacked with the
  mask-stroke fix), `filters/drop_shadow` −436, `scroll_rect_mask` 42 → 20,
  `blend_modes/multiply` 37 → 19, `doubleAndRegister` 32 → 26,
  `avm2_button_scroll_rect` 9 → 6.
- **On-budget / watch rows to check first in the closeout run**:
  `acid-blend-2 [output.15]` (leg C costs +50, leaving **74** of a 6000 budget —
  the intended fix if it flips is raising that row's `max_outliers` to 6500, it
  is a blend instrument not a curve instrument); `blur_quality` at max 6 vs
  tol 6 and `blur_fractional` at max 5 vs tol 5; `acid-filter`'s 482 residual
  (all antialiased edge — the `hairline_edge_drift` class, exactly where local
  Dawn and CI lavapipe disagree).

### 17.3 Incidents and method notes

1. **The weekly usage limit killed the entire wave-2 fleet mid-flight.** All ten
   wave-2 Opus agents in flight at ~22:30 PT were terminated by the weekly cap
   and resumed via `SendMessage` after the midnight reset. **Every worktree
   preserved its partial work; zero loss.** The fan-out worktree model is what
   made this survivable — record it as a property of the method, not luck.
2. **`verify_output.py`'s per-file gcc timeout is 300 s, and under fan-out load
   it manufactures false `compile_fail`s.** Four separate agents lost 40+ min
   each to it (measured `c=301.08s`, `c=302.68s`, `c=304s`; load average 25–43
   on 8 cores with ~10 agents). Re-running at the same ceiling just reproduces
   it — **the ceiling has to move**: `SWFRECOMP_COMPILE_TIMEOUT=2400`. This is
   now mandatory in `BRIEFS_COMMON.md`. Its cousin: zero-byte logs are the same
   event with the process killed before printing, and OOM-killed gcc reads as
   `compile_fail` too.
3. **Unscoped `pkill -f` is a cross-agent kill.** Two agents ran
   `pkill -f "render_canary.py capture"` / `pkill -f verify_output.py` to stop
   their own runs and took down siblings' `before` captures (orphaned children
   kept running, so the damage was "capture aborted", not corruption; one
   orphan later `rmtree`d a build directory out from under a restarted run).
   The standing `pkill-f-self-match` note covers self-matching only — **widen
   it: select by worktree hash or PID**
   (`pgrep -af <worktree-hash> | grep verify_output | awk '{print $1}' | xargs kill`).
4. **The session scratchpad is shared across agents**, keyed by session and not
   by agent. Two agents had `base.py` / `copy_canaries.sh` / `ledger.py`
   overwritten mid-run by siblings using the same generic basenames. Namespace
   every scratch file (`w2gfxgrad/`, `w2shapes/`, `w2acd/`).
5. **One textual merge conflict, in `avm2_display.c`**: w2-gfx-opaque and
   w2-gfx-filters both inserted a new static function immediately above
   `avm2_render_node`. Resolved by keeping both. Every other pair of the 11
   merges applied clean — the sibling-overlap audits in the briefs worked.
6. **`--recompile` applies to canary directories too, not just headline rows.**
   Six canaries came back `COMPILE_FAIL` (`undefined reference to
   avm2_generated_symbol_class_frames`) or, worse, a *plausible-looking*
   `output_mismatch` (every caret at column 0) purely because `cp -r`'d test
   dirs carried stale/partial `Recompiled*` caches. The mismatch flavour is the
   dangerous one — it does not announce itself as a build artefact.
7. **A long-running foreground Bash command can process-group-kill every
   background task in the same worktree** (exit 144), destroying partial
   captures. `setsid nohup` survives it.
8. **The corpus-wide recompiler A/B is cheap and should be standard for any
   `SWFRecomp/` change**: run both binaries over all 4492 `test.swf` in temp
   dirs and diff the generated C (~25 min at `-P 2`). Leg C used it to convert
   "which tests might this touch?" into an exact **418-test** list, and it found
   the two pixel rows (`filters/drop_shadow`, `blend_modes/multiply`) the s15
   census had missed entirely. w2-gfx-gradient ran the same audit over the 411
   image-bearing tests and corrected the board's blast radius from 4 to 9.
   Promote `scratchpad/legC/sweep.sh` into `ruffle-tests/`.
9. **Trace-axis A/B against the stored `results_graphics.json` fingerprint**
   (`status` + `lines.{actual,expected,matching}` + `detail`) halves the work:
   a probe test that returns the baseline fingerprint needs no base-leg run.
   Only mismatches need attribution — leg C had 3 of 138, all of which turned
   out to be **stale baseline rows**, not effects.

**Wave-1 refutation yield: 19 named refutations across the 7 boards** (trace
board §7 ×5, shapes-morph §4 ×5, all-classes ×4, filters §9 ×3, vram ×2), plus a
full re-verification of every §16.4 / playbook-§14 lead. Wave 2 then refuted
several of wave 1's own prices. The ones worth carrying:

- **"The six unbacked `ignored_tests.txt` entries" (s15 §16.4) — REFUTED: all
  six are backed.** The genuinely unbacked bucket is one file over
  (`avm2/ignored_tests.txt`), and re-checking all 52 of its entries found three
  that are **`pass`** (`int_toprecision`, `uint_toprecision` — both s15 fixes
  hiding in the filtered report — plus `bytearray_oom`, deliberately kept
  because it records an upstream `ignore = true`). Related and permanent:
  **editing an ignore list moves the graded number by exactly zero** —
  `verify_output.py` never opens it, `corpus_status_diff.py` reads the
  unfiltered stem, and `filter_results.py` is a separate post-pass. Removing a
  *failing* row makes the filtered number go **down**.
- **s15's "our double→string is not shortest-round-trip" — REFUTED.**
  `avm2_value.c::shortest_digits()` already does the Rust/Ruffle-identical
  shortest round trip plus the exact-decimal-tie away-from-zero re-round glibc
  gets wrong. The cited pairs are **different doubles**, both already shortest;
  the gap was arithmetic (L1's missing twip quantization). Do not brief a
  formatting probe.
- **The s15 API-version formula in `avm2_globals.c` was WRONG below ordinal 12**
  and mis-stated the AIR rule (AIR ordinals are hidden at every version — mapped
  to `VM_INTERNAL` — not rounded up). It would have put ~30 of 51 member gates
  and ~25 of 32 class gates on the wrong version, and all five lower
  `all_classes/display` rows depend on getting it right. Fixed once, in
  `as_model.api_min_swf`, and the shipped comment corrected with it.
- **AVM2 filters Route 2 was priced at "~250–350 lines across `avm2_display.c` +
  `render_webgpu.c` + a `render_stub.c` twin, risk high". Actual: ~140 lines
  (240 as shipped with comments), ONE file, no renderer change, no stub twin,
  risk low.** The 250–350 estimate belongs to the *displacement* pipeline
  (cut 2), which is the only place trap 1 (object-sized `FilterSource`) binds.
  Route 2 also owns **7** of the filters family's **27** live rows, not "much of
  15" — 17 are AVM1-tag-path rows that already have a renderer.
- **L1 (twip-quantize `localToGlobal`/`globalToLocal`) priced +1/+2/+4 and
  delivered 0 flips.** The arithmetic is confirmed digit-for-digit against the
  Flash oracle and `displayobject_scrollrect` went 14 diff lines → 6, but every
  row the board priced for it is limited by a *different* mechanism
  (`hittestpoint_boundary` never calls localToGlobal; `bounds_mode` is
  pixelBounds + width-setter ULPs; `stage_scale_factor` needs a simulated 2×
  display; `matrix` was pure L2). **A diff-line lead is not a flip lead** —
  price the *limiting* mechanism per row, not the shared signature.
- **P2 `opaqueBackground` priced +2, delivered 0** (−99.2 % excess). Both
  residuals are a different, precisely-named defect: cacheAsBitmap
  `PixelSnapping::Always` (the whole left block is 1 px right and 1 px down;
  arithmetic closes exactly at 35.5 → 36) and 10 circle-edge pixels.
- **VRAM clamp A alone is a ledger trap**: it converts the corpus's only
  `no_render` into a **139 500-outlier visible failure** and flips nothing. Ship
  A+B or neither. Also refuted: the brief's "plumb the smoothing bit from the
  recompiler through bit 15 of `style_id`" — the raw fill-type byte was already
  in the vertex buffer (`0x41` in `acid-large`'s emitted shape data), so B is
  100 % runtime.
- **The s15/shapes-morph `blur_quality` NO-GO ("max diff 9 vs tol 6, needs a
  Ruffle intermediate-pass dump") is REFUTED — 2 lines, +2 comparisons, no
  regression.** The rule is in `blur.wgsl` line 68 and `blur.rs:245`: Ruffle
  divides by `full_size` while its weight sum is up to 2/255 smaller (the
  `alpha` weight is quantized down), so a uniform field *decays* on every pass,
  and the per-pass `floor` costs another half level. An exact numeric model
  reproduces the observed max diff **9** to the level and predicts (correctly)
  that it appears only on EVEN blur sizes. The feared `blur_fractional`
  regression does not happen at all — s15's "48 outlier channels" prediction was
  measuring something else.
- **Leg C's "solo CI dispatch" premise is REFUTED.** s15 held it because
  `processShape()` derives `shape.min/max` from flattened vertices and that was
  believed to feed `getBounds`/`_width`/`_height`. It does not: AS-visible
  bounds come from the SWF tag's declared `ShapeBounds` **RECT** in our
  recompiler *and* in Ruffle (`Graphic::self_bounds` → `shape_bounds` →
  `read_rectangle()`); `processShape()`'s extremes never leave the recompiler.
  Verified corpus-wide, not sampled: 4492 SWFs recompiled on both binaries,
  418 differ, **0 bounds-argument changes, 0 structural changes, 0
  `ng_record_char_path` changes**, and 138/138 trace probes byte-unchanged.
  Free win: **−39.2 % emitted shape vertices** (10.36 M → 6.30 M rows). It was
  bundled.
- **Gradient P3/P4 confirmed as mechanisms, refuted as flips** —
  `graphics_gradients_nulls` 117 600 → 600 and `acid-gradient-2` 12 555 → 79,
  both blocked by `max_outliers = 0`. The board's gradient blast radius was
  **9 graded tests, not 4** (its scanner could not see the LINESTYLE2
  gradient-stroke path); all 9 were already failing, so no passing test's
  recompiler output changed. The linearRGB leg, by contrast, *does* reach five
  passing tests — 4 byte-identical, `focal_radial` moved strictly toward the
  golden — which is why it shipped as a separately-revertable patch.
- **`all_classes/events` is NOT a free rider on the display generator.** Same
  grader gives **113 element mismatches** across 5 versions (vs 0 for display);
  6 are real Ruffle-vs-playerglobal `.as` divergences (AIR-era constructor
  params on KeyboardEvent/MouseEvent/TouchEvent/…), plus an interface-`uri`
  mechanism display's empty markers never exercise — for **0 flips** (all five
  rows are upstream `known_failure`).

### 17.4 Left on the board (session 17)

**Trace.**

- `text/links_in_scrolled_text` — patch delivered but **HELD** (0 flips). Half
  the row is closed: AVM1 `TextField.scroll`/`.hscroll` are author-set view
  offsets the hit test never added back (`scroll_lines` threaded through
  `ng_getCharIndexAtPoint`, strict no-op for every unscrolled field). The
  residual is the **vertical line model**: the click lands one line low on the
  phantom empty 15th line our HTML→text conversion produces for a trailing
  `</p>`, which also inflates `maxscroll` to 8. **Completion mechanism:** grade
  `maxscroll`/`bottomScroll` for this field against Flash first — if Flash says
  7, exclude the phantom line from the scroll window and the held patch carries
  the rest; if 8, the line-height estimate is short by one line. Owner is
  whoever holds `ng_shared.c`'s line model, paired canary
  `text/text_caret_placement_scroll`.
- `avm2/method_association` — **+1, two commits, recompiler + runtime.** The
  five expected lines are `1107 / 1107 / 1034 / Passed / Passed`; the third and
  fifth are both `test3`. (1) `abc_emit.cpp`: build the set of method_infos
  bound to any trait / `iinit` / `cinit` / script init, then per body emit
  `avm2_throw_verify_error(act, 1107)` as the **first statement, ahead of
  `avm2_try_push_frame`** for `NewFunction <bound>` or `CallStatic <unbound>` —
  avmplus raises it at verify time, before the method's own `try` frame exists,
  which is why a runtime-only throw lands in the wrong `catch`. (2)
  `avm2_op_callstatic` coerces the receiver to
  `method_env_class[method_index]` and throws #1034. Neither alone flips it.
  Grade `avm2/verify_method_info_duplicate` in the same slot; `categories=full`.
- `avm2/scope_optimizations` — **+1, recompiler-only, ~1 slot.** Opcode window
  identified exactly (`abc0_methods.c`, `Test/Test` method 10, ops 17–23): a
  `Coerce Superclass` before `PushScope` gives the scope entry a *static* type
  that lacks the trait, so avmplus's verifier skips that entry and the lookup
  falls through to the global class. Fix: track a per-stack-slot static class
  from `Coerce`, remember it at `PushScope`, and at `FindProperty[Strict]`
  **reduce the emitted `scope_n`** past trailing entries whose static class is
  sealed, fully known in this ABC, and provably lacks the name. The
  sealed-class restriction is what keeps it sound (`with` scopes are
  `is_with = 1` and must never be skipped).
- `avm2/supercalls_coerce` (**L6, +1, untaken**) — every `super` property
  get/set/call whose argument or return fails coercion must raise **#1034**; we
  raise five different codes and on the first two do not raise at all. One rule,
  seven lines.
- `all_classes/events` ×5 — **0 flips**, but ~1 mechanism + ~6 adjudications
  with `tools/descriptor/` reusable verbatim (`check_model.py <suite-dir>
  flash.events` already grades it). Correctness/foundation item only.
- `avm2/number_convert_errors` — DEFER stands, structural
  (`Number$/_convert` + `builtin::` frames + int/uint primitive forwarders).
- **Cross-VM hit test (leg E)** — `avm2/mouse_pick_avm1_root` (1 line),
  `avm2/mouse_pick_loader_avm1` (37). Three requirements: the AVM2 pick walk
  must descend into an AVM1 child's display list and attribute the hit to the
  wrapping `Loader`; a hit on AVM1 content must NOT also produce an AVM2 `click`
  on the Stage; and **AVM1 timers must run under AVM2** —
  `actionTickAvm1ChildrenUnderAvm2` deliberately excludes `processTimers` for
  want of an honest frame budget. **Flip condition:** hand the AVM2 frame loop's
  real frame duration to `processTimers`, plus the pick-walk descent. s16's
  LocalConnection drain is the precedent for adding a second AVM1 phase to that
  tick, so the timer arm is now a small gated edit, not plumbing.
- **Cross-VM focus / Tab / `Selection` (leg F)** —
  `avm2/selection_onsetfocus_mixed_avm` (5 lines, we emit **zero**),
  `avm2/focus_events_mixed_avm_edittext` (48). No cheap slice: needs AVM2 focus
  changes broadcasting into AVM1's `Selection` listener list with `null` for
  AVM2 objects, AVM1 TextFields in the AVM2 tab order, and AVM1
  `onSetFocus`/`onKillFocus` dispatch — **all three together**.
- **Timeline-order arc (12 rows, worth its own solo session)** — action_order ×7
  (`ActionOrderTest3/4/5`, `PlaceAndRemove`, `extend_test`, `test6`, `test11`),
  `timeline/missing_frame_scripts`, `avm1/looping_child_swf{5,9,32}`, and
  `avm2/button_nested_frame_simple` (miss 0, 12 EXTRA lines: two spare tick
  cycles past `num_ticks = 3` **and** child framescripts firing twice — two
  distinct timeline-core defects). Note leg C's finding that the stored
  `results_graphics.json` rows for `ActionOrderTest3/4` and
  `RegisterClassTest4` are **stale relative to `cd04f80b9`** — re-baseline them
  before pricing. *(s17: RegisterClassTest4 is dispositioned twice — struck; the stale-row warning applied to the no-graphics results.json only.)*
- **Committed scroll rect** — Ruffle's `next_scroll_rect → scroll_rect` latched
  per frame plus `Matrix::translate(-x_min,-y_min)` folded into
  `display_world_matrix()` for self and each ancestor. Worth the remaining 6
  diff lines of `displayobject_scrollrect` and the correct `hitTestPoint` crop.
  **Must be driven by the frame loop, not the renderer**, for mode parity.
- `avm2/displayobject_hittestpoint_boundary` is **much closer than the board
  thinks and is NOT a geometry-quantisation row**: its 18 "missing" lines are
  one leading blank line (the fixture opens with `trace("")`; check whether the
  harness or the runtime eats it) plus a shape-hit-test **edge-exclusivity**
  rule — a point exactly on an octagon vertex/edge must read `false`. Two small
  independent fixes and it flips.
- Unowned single-mechanism clusters found while pricing L1/L2:
  `transform.pixelBounds` (10 rows in `bounds_mode`; a 0.75 px origin offset),
  the quality-scaled `concatenatedMatrix` family (22 rows in
  `displayobject_transform`, 5 more in `bounds_mode`'s neighbours), and
  `width=`/`height=` setter ULPs (`3.076923076923077` vs `3.0769230769230775`
  for `200/65`, 6 rows, no `[approximations]` cover). Also
  `Stage.localToGlobal` ignores the Stage's own matrix in Flash — a one-line
  rule that only pays if a test other than `stage_scale_factor` exercises it
  (that one needs a simulated 2× display and can never pass here).
- Standing NO-GOs re-verified at `cd04f80b9`, do not re-cost: `bug_483783`
  (arena genuinely 99.998 % full; third-arc option is avmplus dependent strings
  + a GC single-block-free change), gnash `array-v5..v8` /
  `MovieClip-v6/7/8` / `argstest-v6/7/8`, `eforin_001/002` (avmplus
  `InlineHashtable` probe order — every passing for-in test depends on our
  insertion order), `avm1/set_property_values/swf4-7` (documented float
  blocker), `avm2/{loader_load,bom}` (hashbrown order),
  `avm2/{swz,loader_applicationDomain}` (ACCEPTED_DIFFS Cat 13),
  `verify_method_info_duplicate` (fixing it demotes the passing `_oob`),
  `from_avmplus/recursion/pcre_find_fixedlength` (+1 for a regex
  capture-semantics rewrite), `from_gnash/misc-swfc.all/sound` (**unpassable by
  construction** — its `output.txt` is a truncated capture of an abandoned
  Ruffle run; write it up).
- Ignore-list hygiene left undone (0 flips, but it keeps costing sessions):
  16 `from_shumway/fuzz/*` entries and `avm2/{int,uint}_toprecision` are `pass`
  and meet the files' own prune criterion; **34 entries have no rationale in any
  of the four disposition docs**; and the four surviving rows in the re-triaged
  `avm2` image-comparison block should be deleted on merit as their leads land
  (deleting them drops the *filtered* count by 4 and the graded count by 0).

**Pixels.**

- **cacheAsBitmap `PixelSnapping::Always` — the top new lead, +1 to +4.**
  Mechanism named and arithmetic closed: for a `BitmapCache` object the blit
  goes back at `bounds.x_min` in world twips and Ruffle rounds 35.5 → 36 /
  59.5 → 60 (`display_object.rs:1109`). **Completion mechanism:** capture
  PlaceObject3's `BitmapCache` byte (currently `swf.cpp:4313`, `cur_pos += 1`)
  onto the display entry, and for such an entry translate its world matrix by
  `(round(x_min_px) − x_min_px, round(y_min_px) − y_min_px)` before drawing — a
  dynamic transform slot + an `xform_override` push, machinery
  `compose_children` already owns. It almost certainly owns the existing
  `offset_translation` cluster (`cache_as_bitmap/text`,
  `cache_as_bitmap/edittext_hscroll`, `text/br_at_start`; cluster yield 1.00),
  part of `extra_element` (`cab_mask_alpha`, `cab_mask_transform`), and
  `visual/opaque_background`'s 3 856 residual.
- **`drawGraphicsData` is validation-only** — `gfx_draw_graphics_data`
  (`avm2_display.c:8819`) walks the vector to raise #2004/#2008 and draws
  **nothing**. It is a blank-render owner for *every* fill kind, not just
  bitmaps, and blocks half of `avm2/graphics_bitmap_fill` (2 of its 4 quadrants)
  today. Its sibling `lineBitmapStyle` (bitmap **strokes**) blocks the other
  half of both P5 rows and needs the stroke tessellator to carry a bitmap style.
  Recommend `drawGraphicsData` as its own s17 lead — it is the bigger prize.
- **`avm2/displayobject_opaque_background`'s 10 circle-edge pixels** — anchor
  and control points are already identical to Ruffle's `UNIT_CIRCLE_POINTS` and
  the flattener is already lyon's, so the residual is sub-chord rasterisation
  phase. **Refuted:** quantizing `gfx_add_cmd` coordinates to integer twips made
  it *worse* (20 → 28), so the standing "quantize first" lesson is not the
  answer here. Completion mechanism: a sub-pixel A/B of the AVM2 fill rasteriser
  against lyon+wgpu at `quality = "low"` (1 sample).
- **`acid-filter`'s 482 residual** is a coin flip at tol 4 / `max_outliers` 0 —
  all antialiased edge on two rotated diamonds, i.e. `hairline_edge_drift`,
  precisely where local Dawn and CI lavapipe disagree. Read it off the closeout
  run before spending a slot.
- **`simple_shapes/masks` 181** (mask-stroke fix stacked with leg C, from 1738).
  The remaining transitions are *balanced* saturated-palette swaps in both
  directions, ≤4 px per row — the 1-sample tessellation-tie signature. The
  ACCEPTED_DIFFS entry is now narrowed to that; the old "scale/transform defect
  (slope differs)" framing is refuted (the slope came from fitting straight
  lines to an elliptical arc).
- **`blank_render` (41 live) is now the board's multi-mechanism trap** — 25
  Stage3D + 2 jpegxr + 2 `graphics_bitmap*` + 2 oversize masks + `acid-gradient-2`
  + `acid-shapes` + `definefont4` + device-font + 2 netstream + `h264_multinalu`
  + `acid-bitmap-draw_quality_high` + `graphics_gradients_nulls`. Anyone briefed
  on it as one item will mis-scope it the way s15's `no_render` brief would
  have. (`no_render` is now **empty**.)
- **`acid-blend-2` slack**: `[output.15]` sits at **74 / 6000** after leg C
  (1.2 %). It is the canary's only curve-bearing image-passing member, so it is
  both the instrument and the exposure. If CI flips it, raise its
  `max_outliers` to 6500 rather than unwinding leg C.
- **`blur_scales_with_screen`** 30 810 residual (the filter now renders, the
  blurred result still misses) and the **displacement trio**
  (`displacement_map` 123 279, `_scales_with_screen` 99 353, `_through_filters`
  27 565) — the latter is filters cut 2 and **the only place trap 1 binds**:
  wrap/clamp are defined on the source rect, so a stage-sized port wraps the
  *stage*. Cut 2 must pass the object's screen rect as uniforms. Also
  `cab_mask_filters` (4 968, filters on a masker) and the fourteen AVM1-route
  accuracy rows (blur profile / AA) that no structural fix reaches.
- **EditText `background` / `border` (P6, 31 live comparisons, largest unowned
  family) — at least TWO mechanisms; do not brief as one.** (A) certain
  background/border configurations are never emitted at all
  (`edittext_{background,border}_basic{,_scale2}`, `missing_ink` 0.564–0.689 —
  Ruffle draws a wide black bar and two magenta squares we never draw); (B)
  device-font glyph placement under a matrix (`edittext_device_transform_*`,
  `fonts/leading_device_font`, `fonts/device_font_kerning`, and the
  `bitmapdata_applyfilter_blur` residual). Scope one agent to (A) only.
- `graphics_gradients_nulls`'s 600 and `acid-gradient-2`'s 79: the first is a
  band-boundary disagreement against an **FP-generated** golden (a disposition
  question before a code question); the second is stroke-outline edge — regrade
  it off the closeout run now that leg C has landed.
- Runtime gradient per-channel arithmetic still diverges from Ruffle by ≤1
  channel (both VM builders round where Ruffle truncates, and quantise linearRGB
  endpoints to u8 before lerping). Both are now single-constant changes
  (`GRADIENT_RAMP_ROUND → _TRUNC`, `GRADIENT_RAMP_LINEAR_U8 → _LINEAR`) at two
  call sites — but they move every dynamic gradient in the corpus by ±1, i.e. a
  full-corpus A/B. `parseMorphFillStyles` still carries a fourth copy of the old
  segment walk (10 lines, needs a morph A/B owner).
- Recompiler-output movers nobody rendered: `avm2/away3d_advanced_shallow_water_demo`,
  `from_shumway/3_joystick`, `from_shumway/bitmapbuttons`,
  `from_shumway/gradientTransform` — all already failing, all changed by the
  gradient patch, none graded locally. **Read their movement off the closeout
  run rather than spending a slot.**
- `Bitmap.smoothing` / `attachBitmap(..., smoothing)` — the sampler machinery
  now exists; `draw_bitmap_quad_scaled` asks for Nearest explicitly via
  `render_webgpu_bitmap_fill_style_word(0, 0)` and that call site is the one
  line to change when someone wires the AS3/AS2 flag through.
- Parked arcs, unchanged: Stage3D/AGAL 29 family-wide, h264 11 + FLV seek,
  `avm2/netstream_play_flv` (live and untriaged since s15's hygiene landed),
  `visual/definefont4`, `acid-shapes`, jpegxr ×2, `bitmapbuttons`, the 9 capped
  `blend_modes` `a_epsilon` rows, the fonts near-pass family (re-check `glyph` /
  `duplicate_font` / `match_style` / `fallback_preferences` now that leg C has
  landed — they showed the flattening direction signature), and
  `cache_as_bitmap/oversize/swf_{9,10}_masks` (NO-GO without a mask owner; 2
  comparisons at `max_outliers = 0`).
- **Canary additions suggested:** `from_shumway/acid/acid-bitmap-fill` — the
  only CI-passing test with a `0x40` repeating smoothed fill, i.e. the standing
  set's blind spot for any bitmap-sampler change. (`acid-blend-2`'s fill is
  `0x43` and cannot see one.)
- **Tooling to promote:** the full-corpus recompiler A/B sweep
  (`scratchpad/legC/sweep.sh` + `boundscheck.sh`) into `ruffle-tests/` — it
  turns any `SWFRecomp/` change from a guess into an exact affected-test list,
  and it is the only audit that catches rows no census predicts.

## 18. Session 17 (2026-08-18/19) — dual-axis fan-out #9: trace +37 (4354/4453 eff), pixels +21 (359/569, 63.1%), 3 regressions fixed post-run

Commits `e4c7e4bfa..a946ee183` (21 session commits: 17 wave-2 merges, 3 post-run
fixes, 1 CI hardening), grading CI run `32254809391` at `9d038c750`
(graphics / full / images=true; the first pair `32228932599`/`32228942789` sat
5 h in a wedged `apt-get` and was cancelled), verification run `32267473014` at
`a946ee183`. Baseline was trace **4317 / 4453 effective** and pixels
**338 / 569 (59.4 %)** from run `31877239992` at `aeebf9ede` (merge `c7b284034`).
**Predicted: trace +37, pixels +14 (then +5 from the follow-up wave).** Measured at
the grading run: trace **4317 → 4354/4453 eff (+37 = 37 gains, 0 regressions —
the ledger exactly)**, pixels **338 → 352/569 (+14 = 16 gains − 2 regressions)**.
Three defects were hidden by that run and fixed before verification:
(1) `avm2/getouterscope_two_classobjects` `pass → ruffle_matched` — the new
CallStatic receiver coercion threw #1034 on a class-side receiver / an instance
of a second class object minted from the same ABC class (Flash prints 50; fix
= identity by defining file + iinit, `8a77db488`); (2)+(3)
`visual/cache_as_bitmap/oversize/swf_{9,10}_too_big` `pass → fail` (120 660) —
the new alpha-mask path ignored Ruffle's BitmapCache size rule (SWF ≤ 9 both
sides < 2880 px; SWF ≥ 10 < 8191 and area < 16 777 215; oversize objects are
not cached so their masks stay stencil, `7f6d5daad`). Verification run:
trace 4354/4453 intersection (4358/4463 with 10 new upstream names), 0 regressions, getouterscope back to pass; pixels 352 -> 359/569 (+7: the five edittext-bg rows + the two too_big rows), 0 regressions -> final trace **+37** and pixels **+21 = 338 -> 359/569 (63.1 %)**, 16 bands improved / 1 worsened (from_shumway/acid/acid-color-0 20 014 -> 44 817, an EditText-interleave side effect, new board item). 4 wave-1 + 17 wave-2 agents (14 early/board-derived + 3
follow-up); reports and patches in `SWFRecomp-CC-history:SWFRecompDocs/plans/session17-fanout-reports/`.

Merge order: w2-scope-opt · w2-avm2-smalls · w2-sound-load · w2-crossvm-legE ·
w2-gfx-smalls · w2-gfx-filters-cut2 · w2-avm2-display · w2-gfx-drawgraphicsdata ·
w2-gfx-cab-pixelsnap · w2-all-classes-events · w2-trace-smalls ·
w2-matrix3d-classes · w2-timeline-s1s2 · w2-tooling-hygiene ·
w2-gfx-acid-shapes-aabb · w2-gfx-cab-mask-stencil · w2-gfx-edittext-bg.

### 18.1 Ledger (trace +37 predicted, +37 measured)

| agent | rows | predicted | measured at `32254809391` |
|---|---|---:|---:|
| w2-sound-load | `avm1/sound_load_{props,start_remote,streaming_stop_remote,multiple_remote}`, gnash `Sound-v6/7/8` | +7 | +7 |
| w2-trace-smalls (T6) | `displayobject_early_init`, `textfield_input_events`, `large_preload_image_from_bytes`, `appdomain_lookup_edge_cases`, `large_preload_from_url`, shumway `loaded-content-properties` | +6 | +6 |
| w2-all-classes-events (T4) | `all_classes/events/swf{9,10,11,12,30}` | +5 (board: 0/+3/+5) | +5 |
| w2-matrix3d-classes (T2+T7) | `matrix3d_{raw_data,determinant,precision}`, `native_menu_basic`, `automation_classes` | +5 | +5 |
| w2-timeline-s1s2 | `button_nested_frame_simple`, `looping_child_swf{5,9,32}`, `shared_stack` | +5 | +5 |
| w2-avm2-smalls | `method_association`, `supercalls_coerce`, `displayobject_hittestpoint_boundary` (+1 px) | +3 | +3 |
| w2-avm2-display (T1/T3/T5b) | `displayobject_transform`, `displayobject_scrollrect`, `bounds_mode` (→ruffle_matched) | +3 | +3 |
| w2-scope-opt | `scope_optimizations` | +1 | +1 |
| w2-crossvm-legE | `mouse_pick_avm1_root` | +1 | +1 |
| w2-gfx-acid-shapes-aabb | `from_shumway/acid/acid-shapes` | +1 | +1 |
| 12 `ruffle_matched → pass` promotions (matrix3d number formatting) | `from_avmplus/ecma3/*` ×11, `asOper` | 0 | 0 (counted effective both sides) |

### 18.2 Ledger (pixels +14 predicted at grading, +19 after follow-up)

| agent | comparisons | predicted | measured |
|---|---|---:|---:|
| w2-gfx-cab-mask-stencil | `cab_mask_{alpha,transform,triangle}`, `oversize/swf_{9,10}_masks` | +5 | +5 (and −2 `too_big`, fixed) |
| w2-gfx-edittext-bg (follow-up) | `edittext_{background,border}_basic{,_scale2}`, `edittext_negative_bounds` | +5 | +5 (verification run) |
| w2-gfx-cab-pixelsnap | `cache_as_bitmap/avm1_color`, `opaque_background`, `cache_as_bitmap/text` | +3 | +3 |
| w2-gfx-smalls | `avm1/bitmap_data_copypixels`, `avm2/graphics_gradients_nulls` | +2 | +2 |
| w2-gfx-filters-cut2 | `displacement_map_{through_filters,scales_with_screen}` | +2 | +2 |
| w2-gfx-drawgraphicsdata | `graphics_bad_direct_commands` | +1 | +1 |
| w2-avm2-smalls | `displayobject_hittestpoint_boundary` | +1 | +1 |
| unpredicted | `avm2/mouse_pick_non_interactive_bitmap_mask`, `from_shumway/timeline/timeline_loop [output.12]` | 0 | +2 |

Bands: 14 improved / 0 worsened at the grading run (`graphics_bitmap_fill`
76 810 → 134, `cab_mask_filters` −88 %, `displacement_map` −83 %,
`shader_as_mask` −62 %, `acid-shapes` −47 %). Drift: `visual/edittext/
edittext_device_transform_basic` GONE upstream (was fail).

### 18.3 Incidents and method notes

- **Coordinator process restart mid-session.** The harness process exited
  while 3 follow-up agents + a `gh run watch` were live. Nothing was lost:
  worktrees held every patch; two agents had finished (no completion record
  arrives after a restart — read the delivered report), one was polling a
  canary capture that the restart had killed (s10 trap (b) again) and needed a
  SendMessage "your before-leg is dead, relaunch it". Probe = transcript
  timestamps + `pgrep` on the worktree hash + new files in the worktree.
- **`apt-get` with no timeout wedged two whole CI runs for 5 h** (Setup job,
  `Install system dependencies`). Cancel, don't wait. `ruffle-tests.yml` now
  bounds + retries those four steps; the composite `graphics-apt-deps` action
  still failed once on shard 16 (`gh run rerun --failed` recovered it in 10 min
  and the results branch was complete).
- **Grading-run regressions were all second-order effects of correct patches**:
  a stricter coercion (CallStatic) and a new render path (alpha mask) each
  lacked one Ruffle gate (c_class receivers; cache size rule). Post-run
  `corpus_status_diff` + `image_status_diff` caught all three in minutes;
  the `pass → ruffle_matched` one would have been invisible without the
  "ruffle_matched hides regression" rule — check OTHER STATUS MOVES every run.
- **Wave-1 refutation rate stayed the defining feature** (≥10 material):
  timeline-order "12 rows of one arc" = 8 mechanisms; `hittestpoint_boundary`
  "missing blank line" = harness normalisation; T5 pixelBounds mechanism was
  backwards (the +1 came from the half called risky); P6 bitmap-fill smooth
  was already implemented; EditText "never emitted" = emitted then painted
  over; the sound-load relay (`checkPolicyFile`) was refuted by the
  implementer — and the coordinator relay is still worth sending.
- **Serial merge cadence held at 17 patch sets with ONE textual conflict**
  (two agents appending registrations at the same spot in `avm2_events.c` —
  keep both) and one semantic dedupe (two agents registering
  `UncaughtErrorEvents`; `builtin_class_impl` is not idempotent — grep for
  duplicate class registrations when two agents touch class tables).
- **Recompiler patches need the main tree rebuilt before the headline re-check**
  (`cmake --build SWFRecomp/build`), and new upstream test dirs must be copied
  into the main tree from the agent's worktree (`rsync --exclude Recompiled*`)
  before the re-check can run.
- Tooling promoted: `ruffle-tests/recompiler_ab_sweep.sh` (exact affected-test
  list for any recompiler change; four agents had re-written it ad hoc),
  render canary +4 tier-1 members, ignore lists 106 → 86.

### 18.4 Left on the board (session 18)

**Trace.**
- `avm2/displayobject_getrect` (11/16) — needs `EdgeBounds` emitted into
  `Avm2CharInfo` by the recompiler (~10 lines on top of the acid-shapes patch).
- `avm2/stage_display_state` — `FullScreenEvent.FULL_SCREEN` real constant +
  a dispatching `Stage.displayState` setter (the class now exists; #1065 was
  never its blocker).
- `avm2/mouse_pick_loader_avm1` (27 lines) + leg F `selection_onsetfocus_mixed_avm`
  (+1, ~6-line pick extension + `Selection.onSetFocus` broadcast + AVM1
  `onSetFocus`/`onKillFocus`; completion mechanism in `w2-crossvm-legE-report.md` §6).
- `timeline/missing_frame_scripts` (S3+S4 HOLD; pin M4 — orphan clip loses a
  tick); action_order M5/M6 NO-GO with named mechanisms (`wave1-timeline-order.md`).
- `avm2/large_preload_from_bytes` (~16 lines) and `LoaderLoadBytesTest`: the
  loadee is an embedded `DefineBinaryData` never compiled — needs a
  bytes→SWF recompile path.
- `loader-events` instance-name counter (6 of 27 lines; perturbs the shared
  counter corpus-wide — A/B first).
- AVM1 `drawingUpdateBounds` ignores stroke half-width (`action.c:28708`, the
  AVM1 twin of acid-shapes; unpriced).
- Leads now visible inside ignore lists: `avm2/soundmixer_soundtransform`
  888/900, `avm1/load_vars` 29/35, `sandbox_type_remote` 1/3.
- `text/links_in_scrolled_text` held patch (s16) still awaits the maxscroll grade.

**Pixels.**
- `from_shumway/acid/acid-color-0` worsened 20 014 -> 44 817 at verification — the only band the EditText per-depth interleave moved the wrong way; attribute and fix first (probably a field created later than a sibling shape it must now sit under).
- `edittext_bounds_vs_position` 519: sprite-nested `DefineEditText` reaches
  neither pass — parent-scoped window in `render_display_list`'s sprite walk (+1).
- `graphics_bitmaps` 37 050 / `graphics_bitmap_fill` 134: the dynamic-bitmap
  **layer-period tiling seam** in `render_webgpu_draw_bitmap_tris` (in-tree
  comment names the fix) + round stroke joins (AS3 default `joints="round"`,
  tessellator is miter/bevel only) — the real lead under old P6.
- `cab_mask_filters` 612 (filters on a masker, cut 3(b)); `displacement_map`
  20 589 = `TestImage` sub-pixel placement, not displacement.
- `cache_as_bitmap/scroll_rect` 2 (one px short); `blur_scales_with_screen`
  30 810 (AVM1 sprite-tag filter route, needs a real offscreen cache pass).
- Device fonts have no outline source (`abc_devicefont.cpp` emits metrics only)
  — the real owner of `definefont4`, `device-font`, fonts near-passes; an arc.
- `blank_render` is 69 % Stage3D + codecs (parked); `acid-shapes` image needs
  `drawRoundRect` corner radii.
- Runtime gradient ramp has no passing canary representative — add
  `avm2/graphics_gradients_nulls` + `avm1/bitmap_data_copypixels` (tier 1 now).

## 19. Session 18 (2026-09-04/05) — dual-axis fan-out #10: trace +30 (4406/4501 eff), pixels +8 at the grading run (final run: see §19.2), 1 regression fixed post-run

Commits `e3474d611..8376eb700` on master (18 wave-2 merges + 1 post-run fix,
each carrying its agent's patch, report and brief under
`SWFRecomp-CC-history:SWFRecompDocs/plans/session18-fanout-reports/`). Baseline was trace **4373 ±1 / 4498** (results
`f00041501`, run `33902348100`) and pixels **364 / 572 (63.6 %)** (`659153865`,
run `33857494837`). Grading runs: graphics/full/images `33939123188` at
`cdafe1be9` (14 patches) — trace **4376 → 4406 / 4501 eff (+30 = 31 gains,
1 regression)**, pixels **364 → 372 / 572 (+8, 0 regressions, 26 bands
improved / 1 worsened)**; no-graphics/full `33943558051` at `7f7a6ba36`
(17 patches, after the fix) — **4377 → 4407 (+30 = 30 gains, 0 regressions)**.
The one regression, gnash `Number-v5` `ruffle_matched → output_mismatch`, was
the Function patch's builtin `valueOf` fallback reaching `Number.prototype`
at SWF5; fixed in `7f7a6ba36` (String.prototype receivers only — NOT a
version gate, Flash pins both halves at SWF5). 8 wave-1 + 17 wave-2 agents
(15 board-derived + 1 probe + 1 fix), all on Opus.

Merge order: w2-gfx-blend-tie · w2-avm1-goto · w2-avm2-stage ·
w2-avm2-new-smalls · w2-matrix3d · w2-avm1-hitarea · w2-gfx-strokes ·
w2-avm2-loader · w2-avm2-timeline · w2-avm1-function · w2-gfx-fill-smalls ·
w2-soundtransform · w2-gfx-avm2-blend · w2-avmplus-numerics · w2-gfx-glyph-twips ·
w2-gfx-text · w2-avm1-function-fix · w2-gfx-filter-chain. Zero textual merge
conflicts; every headline re-check on the stacked tree matched the agent's ledger.

### 19.1 Ledger (trace +30 predicted from the eight wave-1 reports, +30 measured in both modes)

| patch | flips | tests |
|---|---:|---|
| w2-avm2-new-smalls | +6 pass, +1 rm | copypixels_alpha_combine, applyfilter_identity, primitive_keys, xml_duplicate_attribute, movieclip_addframescript_error, flash_ui_mouse_cursor; alpha_merge → rm |
| w2-matrix3d | +5 | matrix3d_append_prepend_scale, _copy_from, _copy_to_matrix3d, _interpolate, vector3d_near_equals |
| w2-avm2-stage | +2 pass, +1 rm | stage_scale_factor (un-ignored), stage_display_state; event_handler_exception → rm |
| w2-avm1-hitarea | +3 | shumway avm1/hitarea, hitarea_remove_sibling, hitarea_lazy_getter (priced +2) |
| w2-avm1-function | +3 | gnash Function-v6/-v7/-v8 |
| w2-avm2-loader | +2 | loader_try_click_root, large_preload_from_bytes (loader_duplicate_class 3→32/48, no flip) |
| w2-avm2-timeline | +2 | timeline/frame_script_cleanup_goto2, orphan_removeobject |
| w2-soundtransform | +2 (+1 eff) | simplebutton_soundtransform, soundmixer_soundtransform (un-ignored) |
| w2-avmplus-numerics | +2 pass, +1 rm | as3/Array/insertremove, e4x/Expressions/e11_1_4; number_convert_errors → rm |
| w2-avm1-goto | +1 rm (graphics only) | misc-swfc.all/gotoFrameFromInterval2 — the last mode-parity gap, closed |

Pixels at the grading run (+8): displayobject_blendmode (blend arm),
bitmapdata_draw_self_via_graphic + edittext_always_show_selection (fill-smalls),
graphics_bitmap_fill + mouse_pick_dobj_mask ×2 (strokes), scroll_rect
(drawLineJoin), displayobject_scrollrect (unpriced rider of drawLineJoin).
Landed AFTER that run and priced from local Dawn A/Bs (CI-identical on every
row measured this session): glyph-twips +2 (duplicate_font, acid-text-x),
gfx-text +4 (edittext_bounds_vs_position, edittext_underline,
edittext_underline_scale2, device_font_kerning), filter-chain 0 flips
(blur_size_grows 86 708 → 6 383, acid-filter-2 16 764 → 2 986, avm2_button
4 432 → 6).

### 19.2 Final verification run

Graphics/full/images `33945288707` at `8376eb700` (all 18 patches), results
merge `12517e2f4`: trace **4407 / 4501 effective** (vs the grading run: +1 =
`Number-v5` back to `ruffle_matched`, 0 regressions, histogram
93 mismatch / 4168 pass / 239 rm / 1 runtime_error); pixels **381 / 577
(66.0 %)** — +6 more flips (`device_font_kerning`, `acid-text-x`,
`edittext_bounds_vs_position`, `edittext_underline`,
`edittext_underline_scale2`, `duplicate_font`), 0 regressions, 10 bands
improved / 0 worsened (incl. `acid-color-0` 44 800 → 17 383, the s17
regression band, and `avm2_button` 4 432 → 6). Session totals against the
baseline runs: **trace +30 in both modes (4376 → 4406/4407 on the 4501
intersection), pixels +17 (364/572 → 381/577)**, zero net regressions.
No-graphics/full at `8376eb700`: see the results branch (`Update Ruffle test
results`, dispatched at closeout).

### 19.3 Method notes (deltas vs s17)

- **The usage limit killed all 7 live wave-2 agents at once (17:20, 5-hour
  session cap at 62 % + 12 concurrent agents).** Zero loss: every worktree kept
  its patch and draft report; after the 18:20 reset ONE agent was resumed as a
  probe, then the other six, each with "your background jobs are dead, check
  disk, rerun only what is missing". All seven delivered within ~40 min. The
  user asked for throttling before the cap hit — cap concurrent wave-2 agents
  at ~8 and never spawn the whole held queue at once.
- **Wave-1 refutation yield stayed the headline.** Of the coordinator's own
  drift list, 12 "new" dirs were stale local residue (non-`--clean` syncs
  never delete) and `external_interface` was NOT removed (the drift script
  assumed `test.toml`); 39 stale `output.ruffle.txt` oracles were pruned, one
  of them a live `ruffle_matched` trap on `from_shumway/avm1/hitarea`.
  Wave-2 refuted its own briefs' mechanisms on: L1 (walk-skip mark → it was
  `node_quiescent` re-cleaning), A4 (alpha accumulation → missing `is_bitmap`
  walk arm), F1/F3 (DontEnum → permanent-hide bit; `__proto__` → `valueOf`
  on unboxed receivers), G6 (`avm2_e4x.c` → the EscXElem opcode), the
  blend-tie "world-matrix" premise, the glyph "quantise to twips" premise
  (Ruffle doesn't; the real owner was an undocumented SECOND glyph pipeline
  flattening to 8 fixed chords), and the filters family (math byte-exact;
  silhouette drift). Every one of those still delivered its flips.
- **Two graded runs, not one:** an early graphics grading run over the first
  14 patches while the last agents finished caught the Number-v5 regression
  while its author still had context; the no-graphics run doubled as the
  regression re-verification. CI runs cost no tokens — use them early.
- **Serial merge under budget pressure:** `git apply --cached <patch>` lets two
  patches that touch the same file (loader + timeline, both `avm2_display.c`)
  become separate commits after ONE stacked headline re-check.
- **Probe agents pay:** both "measured prototype" briefs (blend-tie,
  glyph-twips) refuted their premise and shipped a different real fix
  (+1 and +2 pixels) — brief every probe to attack its own premise first.
- **Recompiler non-determinism:** the filter-chain agent's whole-corpus
  recompiler A/B found 7 SWFs that recompile differently from the same
  binary (uninitialised words in `draws.c`) and that `recompiler_ab_sweep.sh`
  is broken three ways (`--old` archive misses `SWFModernRuntime/include`,
  build-type mismatch, device font resolved via `/proc/self/exe`). Both are
  open leads.
- **Inventory tool flaw:** the wave-0 inventory flagged only the global
  `ignored_tests.txt`; suite-local lists (`avm2/ignored_tests.txt`) were not
  scanned, so `stage_scale_factor` / `displayobject_scrollrect` showed
  unflagged. Two of those entries turned out to be WRONG and were pruned
  (stage_scale_factor, soundmixer_soundtransform) — an ignore-list entry is a
  claim to re-test, not a disposition.

### 19.4 Left on the board (session 19)

**Trace.**
- `hitarea_sweep` / `hitarea_remove_owner_drag` — shape-based (not AABB) picking + a single topmost pick (every AABB-containing button-mode clip fires today, in creation order). Second arc, `w2-avm1-hitarea-report.md`.
- ~~`loader_duplicate_class` 32/48~~ **LANDED 2026-09-11 (48/48, both modes), with the diagnosis CORRECTED:** the lookup was not main-movie-only. `class_for_char` already fell through to the child's `symbol_classes` and found the row. It resolved the NAME in the ROOT domain, and the child had loaded into a fresh one. Fix: the placing movie INSTANCE's domain rides on each display object (`Avm2DisplayObjectExt.movie_scope`). Closeout: `SWFRecomp-CC-history:SWFRecompDocs/status/avm2-child-symbolclass-binding.md`; anchored by `regression/avm2_parent_child_symbolclass_domain`. CI graphics `34614830360` / no-graphics `34621152628`: +1 on the code, but the headline effective reads -1 / -2 because three upstream test changes landed after the baselines (`avm2/geom_transform` needs `DisplayObject.z`, `ecma3/JSON/adhoc`'s `output.ruffle.txt` moved, `avm1/bitmapdata_custom_rectangle` grew 34->42 lines). Those are drift and fresh targets, not regressions (closeout §7).
- `number_convert_errors` → pass needs the static-type int/uint outer frame = recompiler early binding (`abc_emit.cpp` has TK_INT/TK_UINT); 0 headline movement.
- `matrix3d_append_rotation` rm → pass in ~10 LOC (Flash's NaN pivot path is a real 4×4 product); `matrix3d_recompose_edge_cases` #2004 predicate undiagnosed.
- `missing_frame_scripts` S3/S4 = main-timeline advance/removal, NOT orphan-phase (relabelled); `links_in_scrolled_text` s16 patch still 0 flips; leg-F focus family; LoaderInfo `unload`; instance-name counter (A/B first).
- `gotoFrameFromInterval` (workflow-excluded on purpose): 0.0001 ms setIntervals with no minimum-interval floor in `timer.c` — a 10 ms floor is plausibly `ruffle_matched`, but re-times every setInterval in the corpus (full-corpus both-modes A/B).
- `embed_name_lookup` (fonts) NO-GO: four failure families, needs Flash's font-name registration precedence.
- KF/NO-GO of record: `number_tostring` (31 corrupt lines, ACCEPTED), `bug_483783` (OOM, needs mid-method GC), `pcre_find_fixedlength` (255-capture ceiling), audio trio (real FFT), `avm1_loads_avm2` (harness), `globals_monkeypatch` (arc), gnash `array-v*`/`MovieClip-v*` (multi-phase plans).

**Pixels.** See playbook §17.

## 20. Session 19 (2026-09-11/12) — dual-axis fan-out #11: trace +25 (4436/4520 eff), pixels +22 (392/580, 67.6 %), 2 regressions found and fixed

Commits `bd5027f69..fe79e0c79` on master (23 code commits + doc/disposition
commits, each carrying its agent's patch, report and brief under
`SWFRecomp-CC-history:SWFRecompDocs/plans/session19-fanout-reports/`). Baseline was trace **4412 effective / 4518
intersection** (results `627830f2a`, run `34648878013` at `254145a5b`) and
pixels **381 / 580** (images run `34645805030`). 8 wave-1 + 11 wave-2 agents,
all on Opus, coordinator included.

**Grading runs.** `34657699925` at `f48c532bf` (first six patches): trace +8, 0
regressions. `34662909136` at `521a53782`: trace **+24, 0 pass→fail**; pixels
**381 → 392**. `34666689502` at `d8da5a18c` (adds hitArea + the SWF4 gate):
trace **+24 = 25 gains − 1 regression**, pixels **392/580 (+22 flips, 16 band
moves improved / 0 worsened)**. No-graphics/full `34668484717` at the same code:
**4411 → 4431 (+20 on its own 4516 intersection), same single regression** —
mode parity holds. Both regressions were found by CI, fixed by their authors,
and re-verified in `34670617554` at `fe79e0c79`, the run of record: **4411 →
4436 effective (+25), ZERO regressions**, histogram 83 mismatch / 4195 pass /
241 ruffle_matched / 1 runtime_error, with both remaining status moves
(`swf4_vars`, `matrix3d_append_rotation`) being `ruffle_matched → pass` quality
gains. The two regressions were `swf4opcode` (a `pass → ruffle_matched` drift
onto Ruffle's SWF4 coercion rule, fixed in `abb3faee3`) and
`mouse_pick_avm1_root` (fixed in `fe79e0c79`: `_levelN` roots had never been
marked visible, latent until AVM1 picking grew a visibility gate).

Merge order: w2-avm2-json · w2-avm2-smalls · w2-loaders ×3 · w2-gfx-geometry ×2 ·
w2-avm1-events ×2 · w2-setprops · w2-avm2-z · w2-avm1-sort · w2-gfx-text ×3 ·
w2-avm2-rest · w2-stage3d-a · w2-bitmapdata · w2-hitarea. Zero textual merge
conflicts in source; `render_canary_tests.txt` conflicted three ways (every
agent appends at EOF) and was resolved by `git apply --3way`, keeping all blocks.

### 20.1 Ledger (trace)

| patch | flips | tests |
|---|---:|---|
| w2-bitmapdata | +4 | bitmapdata_copypixels_blend, _self (avm1 + avm2), _alpha_merge |
| w2-avm2-smalls | +3 | bytearray_bad_symbol_class, _other_movie, bitmap_filter_abstract (+ matrix3d_append_rotation rm→pass, recompose 57→8 lines) |
| w2-setprops | +3 | set_property_values/swf5, /swf6, /swf7 |
| w2-avm2-rest | +3 | displayobject_getrect, id3_info, edittext_scroll_event |
| w2-avm2-json | +2 | json_parse_errors (pass), json_parse_numbers (rm) |
| w2-avm1-events | +2 | PrototypeEventListeners (rm), edittext_onscroller (rm) |
| w2-avm2-z | +2 | displayobject_z, geom_transform |
| w2-avm1-sort | +2 | new_class_prototype_getter, loadvariables_method (un-ignored) |
| w2-loaders | +1 | loader_events_2 (rm) |
| w2-hitarea | +1 | hitarea_sweep |
| (side effect) | +1 | from_avmplus/ecma3/JSON/adhoc (rm) — the JSON patch; w1-drift priced it, counted ONCE |

### 20.2 Ledger (pixels)

| patch | flips | comparisons |
|---|---:|---|
| w2-stage3d-a | +13 | stage3d_triangle ×5 variants, multistage_triangle, agal_cross_product, stage_scale_factor, program_constants_bytearray_be/_le, rotating_cube, stage3d/scissor_rectangle{,_invalid} |
| w2-gfx-text | +5 | edittext_get_char/line_index_at_point, define_font_glyph_table_order, text/auto_size/{height,return} |
| w2-gfx-geometry | +2 | displayobject_getbounds_shape, blend_across_masks_issue_24549 |
| w2-bitmapdata | +1 | from_shumway/acid/acid-bitmapData-copyPixels |
| (band moves) | 0 | graphics_simple_shapes 230→154, graphics_gradients 469→349, graphics_bitmaps 1057→959, acid-shapes-testing 44565→41339 |

### 20.3 Zero-flip work that still landed

Four items paid in correctness rather than score, each anchored by a new
`regression/` fixture whose expected output is a Ruffle-exporter oracle:
`avm2_child_simplebutton` (a loaded child's SimpleButton had no states),
`avm1_mcl_load_tick` (onLoadInit fired before the root's first enterFrame),
`ctor_before_first_call_locals` (a local set in a constructor running before
the first call was silently dropped), and the AVM2 `mouseWheelEnabled` default
(the wheel was dead for EVERY AVM2 TextField, found while chasing
`edittext_scroll_event`).

### 20.4 Method notes (deltas vs s18)

- **Wave-1 refutation yield was again the headline, and twice it killed
  expensive work before it started.** The device-font arc was priced by BUILDING
  it (+110 LOC in a throwaway worktree): it flips nothing, because
  `leading_device_font` goes 12 978 → 18 against a `max_outliers` of 0. And
  s18's named completion mechanism for the `blend_modes` family (integer-twip
  truncation in `addCurvedEdgeLevien`) is refuted — with float vertices, add
  goes 5 → 6 and multiply 16 → 13 while the failing pixels MOVE to a new set of
  the same size. Neither the recompiler A/B sweep nor its broken tooling had to
  be funded. Archived, unlanded: `UNLANDED-devicefont-prototype.patch`.
- **Two "blocked" verdicts of record were wrong, and both were cheap.**
  `set_property_values` had no disposition entry anywhere (the inventory's ACC
  flag was a substring false positive) and its "float storage blocker" was a
  category error: `_x`/`_y` are S32 twips, so saturating the read quantizer
  flips all three variants. `avm1/loadvariables_method` was an ignore-list entry
  whose own rationale said "prune on pass"; it now passes.
- **A pixel "regression" that was upstream tolerance drift.** 11
  `edittext_caret_empty` comparisons went pass → fail in the first grading run.
  Ruffle `0fa6a04af` tightened that test's tolerance 128 → 64 with zero
  `expected.png` changes. The cheap tell: `max_diff` was 95 on BOTH sides while
  only the outlier count moved, and our PNG md5 is identical at the session base
  and at HEAD. **A render regression moves `max_diff`.** The misc categories'
  image baseline was 6 days older than the re-synced test tree, which is exactly
  when this happens.
- **Same-function collisions are cheaper to reassign than to merge.** Two agents
  independently found bugs in `bd_copy_pixels`; the function's owner took the
  sibling's find as a fourth patch with its own ledger, and measured at three
  tree states to keep the two ledgers separable (clean FAIL 53 760, blend-only
  FAIL 53 760 bit-identical, rect-only PASS 0).
- **Canary blind spots keep being found by the agents that need them.** The
  standing set had NO member reaching `blend_over`, none emitting
  `actionSetProperty`/`actionGetProperty` (corpus-wide exactly one image test
  does), and none exercising Stage3D. All three gaps were closed by the patches
  that exposed them; the file now has 107 members and conflicts three ways per
  session, so expect to `--3way` it.
- **An agent's own cost guard nearly shipped a timeout**: the Stage3D budget
  guard turned `away3d` from a 10.5 s pass into a 30 s timeout. It was caught
  only because the agent ran an out-of-scope row it had been told to skip.

### 20.5 Left on the board (session 20)

**Trace.**
- `hitarea_remove_owner_drag` re-prices to ONE mechanism: the single topmost
  pick (the droptarget snapshot landed its `dt: /btnRm` line, and deleting one
  spurious `rollover Z` leaves it byte-identical to `output.txt`). Blast radius
  is still the largest on the board — it rewrites roll events for every
  overlapping-button title and must reconcile `tag.c`'s second hover machine.
- `masks_test` is CLOSED at `ruffle_matched` (s20 w2-masks-hittest). The "34 of 50
  diff lines" framing was right about the slice and wrong about the price: the row
  is `known_failure` with a bare `output.ruffle.txt`, so the grading target was
  `ruffle_matched`, and our residual 16 lines were Ruffle's own diff set verbatim
  ({141,146,153,154,155,159,161,162,163,164,165,170,171,172,173,174} — 14
  shape-arity assertions Ruffle also fails, plus the two `#passed:`/`#failed:`
  counters). The row was ONE mechanism from flipping, not fifty lines. The 34 were
  also under-specified: every one is the BOUNDING-BOX arity `hitTest(x, y, false)`
  on a clip that setMask had made a masker, and every shape-arity line we failed
  was one Ruffle fails too. Cause: `action.c`'s `hitTest` had an unconditional
  `if (mc->is_mask) { push false; return; }` ahead of the shapeFlag branch, citing
  Ruffle's `AVM_HIT_TEST`/`SKIP_MASK`; Ruffle only takes that path for
  shapeFlag=true (`core/src/avm1/globals/movie_clip.rs:246-251` routes false to
  `hit_test_bounds`, which has no mask logic at all). Gating the skip on
  `shape_flag` took 124/175 -> `ruffle_matched`. Standing lesson: on a
  `known_failure` row, measure the ours-only set AND check positional alignment
  before pricing; here all 175 lines were aligned, so the subset was a real closed
  defect set.
- gnash `array-v7`/`-v8` gained exactly the 26 comparator lines and need 3 more
  mechanisms; `MovieClip-v6/-v7` gained their whole onData/onUnload tail and are
  held by a 2-line mechanism (a descendant `onUnload` of a clip swapped to depth
  −32849 shifts the tail two indices). `MovieClip-v8` is out (SWF8 filters).
- `avm1/bitmapdata_custom_rectangle` → `ruffle_matched` (+1) is still unclaimed:
  built-in `getColorBoundsRect` must construct via the dynamically-resolved
  `flash.geom.Rectangle`.
- `propertyCoerceToNumber` (the SetMember path) still rejects `±Infinity` and
  still uses `roundf` for `_alpha`, unlike the opcode path just fixed — wrong vs
  Ruffle, and it is every game's hot path.
- Unchanged NO-GO of record: `external_interface` (102 lines are one AVM2 test
  harness), the audio trio (blocked on `computeSpectrum`, FLV audio decode and a
  mixer tap — note s18's "needs a real FFT" reason was wrong, it is a hand-rolled
  DFT), `embed_name_lookup`, `bug_483783`, `pcre_find_fixedlength`,
  `number_tostring`, `avm1_loads_avm2` (harness gate), `GradientFillTest`
  (structurally unpromotable), `getpixel-from-embedded` (a disposition, not a fix).

**Pixels.** See playbook §18.

## 21. Session 20 (2026-09-18/19) — dual-axis fan-out #12: trace +10 (4449/4527 eff), pixels +20 (413/587, 70.4 %), ZERO regressions in either axis or either mode

Commits `574207007..0ba87d056` on master (11 code commits + doc/disposition commits,
each carrying its agent's patch, report and brief under `SWFRecomp-CC-history:SWFRecompDocs/plans/session20-fanout-reports/`).
Baseline read fresh off `origin/ruffle-test-results`: trace **4439 effective / 4527**
(graphics results `6c1329197`, run `35163868554`; no-graphics `6bf7f3c30`, run
`35166754380`), pixels **393 / 587** (images run `34666689502` at `d8da5a18c`, six days
stale by construction). 5 wave-1 + 10 wave-2 agent-slots, all Opus, coordinator included.

**Grading runs.** `35421084855` at `8040b8f63` (first ten commits, `categories=full`,
`images=false`): trace **+8, 0 regressions, 0 other status moves**. `35423176371` at
`d6bcfa56c` (`categories=full`, `images=true`, the combined run): trace **4439 → 4449
(+10)**, pixels **393 → 413 (+20)**, **0 regressions on either axis**, band moves 4
improved / 1 worsened. No-graphics `35442545248` at `53a188c38`: **+10, identical
per-suite**, and a per-test comparison of the two modes' result files shows **0
differences across all 4 529 rows** (4451/4529 effective in both). Mode parity is total.

**Denominator note.** The corpus went 4527 → 4529 and effective 4439 → 4451. Only **+10
is ours**: `+1` is our own new fixture (`regression/avm1_display_prop_coercion`) and `+1`
is upstream drift (`avm1/goto_rewind_movieclip_replace`, which arrived `ruffle_matched`).
The wave-1 drift audit's "empty name-set delta" was correct when made on 09-17; that test
merged upstream before the grading run re-downloaded the corpus on 09-19. Never book
either as yield.

### 21.1 Ledger (trace +10)

| patch | flips | tests |
|---|---:|---|
| w2-goto-framescript | +4 | `goto_framescript_queued_same_frame`, `/swf9`, `/swf10` → pass; `/swf13` → rm |
| w2-avm2-smalls | +2 | `textblock_recreateline`, `number_to_string` (both → rm) |
| w2-smalls-2 | +2 | `bitmapdata_custom_rectangle` (rm), `tab_ordering_properties` (pass) |
| w2-masks-hittest | +1 | `from_gnash/misc-ming.all/masks_test` (rm) |
| w2-avm1-nearflips | +1 | `avm1/xml_getbytes` (pass) |

### 21.2 Ledger (pixels +20)

| patch | flips | comparisons |
|---|---:|---|
| w2-stage3d | +8 | `stage3d_stencil`, `_blend`, `_sampler`, `_sampler_partial_upload`, `_ignore_sampler_override`, `stage3d/sampler_odd_size`, `/unbound_texture`, `/unbound_texture_multiple` |
| w2-gfx-text-smalls | +11 | `visual/edittext/edittext_caret_empty` ×11, all at 0 outliers / max diff 31 vs tolerance 64 |
| (uncredited collateral) | +1 | `avm1/edittext_stylesheet` — flipped by the border-corner fix; predicted +19, measured +20 |
| (band moves) | 0 | `graphics_simple_shapes` 154 → 2 (−99 %), three `stage3d_texture_bytearray*` rows −37 % to −75 %; **`stage3d_bitmap` +59 % worse, and that is phase B working** — its residual is sprite *placement* (RNG draw order + clock phase), so correct art in wrong positions is more outliers, not fewer |

### 21.3 Zero-flip work that still landed

- **The AVM2 even-odd fill across `lineStyle()`** (`78030002d`): `graphics_simple_shapes`
  154 → 2 channels and **still fails** (tolerance 1, `max_outliers` 0, the 2 residual
  channels are one pixel at max diff 255). s19's note had the arithmetic right and the
  pricing missing — nobody had checked whether closing 152 channels got under budget. Its
  named mechanism was also **half a fix**: 32 of the 152 are fill/stroke *z-order*, and a
  bare split inverts them, because Ruffle's deferral of closed strokes into a pending list
  *is* the z-order rule.
- **The array ladder's M1 + M4** (`6b7486783`): zero flips, strictly monotone, and the
  ladder is now **one mechanism (M3) from +3** instead of three, with `array-v5` promoting
  alongside it.
- **The four-path display-property coercion gate** (`3a8870200`, `d5278b4e9`): new
  `regression/avm1_display_prop_coercion` fixture goes 18-of-36-lines-wrong → PASS,
  byte-identical to a Ruffle-exporter oracle.
- **The device-face bold/italic ladder** (`6cf74920c`): 0 flips and 0 band at HEAD, landed
  as a correctness prerequisite — and it **re-prices s19's unlanded A1 arc** (see §21.5).

### 21.4 Method notes (deltas vs s19)

- **The documentation of record was wrong more often than the code was.** Seven standing
  verdicts fell, and none fell to reading — each fell to compiling the thing and running
  it: `textblock_recreateline`'s "adjudicated unflippable" (s12/s15/s16), s18's
  "`number_to_string` buys 12 lines and 0 flips on its own" (those 12 lines *were* the
  flip), a "session-sized cross-VM machinery" estimate for `avm1_root` that was one line,
  two ignore entries that were **hidden wins**, a `BACKLOG.md` entry naming the wrong owner
  file, and a plan whose stated blocker file was sitting on disk the whole time.
- **A disposition doc ages into an instruction, and nothing re-tests it.**
  `SWFRecomp-CC-history:ruffle-tests/tests/swfs/from_gnash/_investigation/incomplete/REMAINING_TAIL_TRIAGE.md:668` told future sessions `masks_test` "needs synthetic
  keypress mechanism… this is verifier scope" — a standing instruction to spend a slot
  inside `verify_output.py`, which was never the blocker. **Entries that say what KIND of
  work a row needs are the expensive kind to leave stale: they misdirect a whole slot, not
  a line.** Every ignore entry should now carry a prune criterion (added to `array-v5`).
- **THE CHEAP SCREEN SCREENS; THE PROPERTY THAT ACTUALLY DECIDES IS NARROWER.** Three
  instances, and it cut in *both* directions, which is what makes it a rule rather than a
  bias toward pessimism:
  | cheap screen | what decides | effect |
  |---|---|---|
  | grep for a class name | what the type system lets a script express | 134 → 12-test canary |
  | ours-only diff count | positional alignment | killed 2 false cheap rows; **saved** `bitmapdata_custom_rectangle`, whose small count was a real 6-line shortfall |
  | substituting expected text | the actual-output diff | exposed an `avm1_root` "+1" that was a **quality regression on its own row** |
- **Absence from the board can mean STRUCK, not unpriced.** The coordinator funded the
  `from_gnash/.../action_order` cluster on "largest cluster the board doesn't name ⇒ cheap
  unclaimed yield". Inverted: s17 struck it (`polish-sweep-arc.md:2277`) after six
  sessions adjudicated it, and s19 re-verified 9 of its 11 rows byte-identical one session
  earlier. **Grep the arc doc for a STRIKE before funding an omitted cluster.**
- **Resuming a completed wave-1 agent as its own wave-2 implementer was the cheapest
  pattern of the session.** It keeps every located line number, measurement and refutation
  at zero re-derivation cost; used four times (arraysort, avm2-smalls, stage3d, masks).
  The agent creates its own worktree; the coordinator reaps it.
- **A funded arc can be refuted without loss.** The user chose the Flash-exact quicksort
  over a compatibility waiver specifically to avoid trading `array.as:317`. The agent
  transcribed avmplus's `ArraySort::qsort` verbatim, measured it losing 317 *and* failing
  to win 324/325, and stopped at the agreed hour-one checkpoint. Root cause: `adobe/avmplus`
  is **Tamarin — AVM2** — with no AS1 Array, while these are SWF 5-8. That phrase had
  propagated through four documents and into the funding decision. All six dispositions
  corrected in `0ba87d056`.
- **Sweeps scoped by ARGUMENT, not volume.** Under a loaded box the masks agent cut 24
  tests to 7, arguing each drop from the test's own expected output (`is_mask` is written
  in one place, so a test must contain both constructs to observe the change; 11 candidates
  corpus-wide, 7 disqualified because their only references are `typeof x.foo == 'function'`
  existence checks, and one apparent hit was a *different builtin*). Recorded as deliberate,
  not truncated. **Corrected trick:** editing a running `while read … done < file` loop's
  worklist in place does **not** retarget it — the editor replaces the inode and the loop
  keeps reading the old one. Trim by stopping and relaunching the runner (TaskStop, never
  `pkill -f`).
- **An agent volunteered a correction against its own credit**, twice: the worklist trick
  above (after the coordinator asked for it to be written into the playbook), and
  `w2-avm2-smalls` refuting its own `avm1_root` finding at the cost of a third of its
  delivered yield.

### 21.5 Left on the board (session 21)

**Trace.**
- **M3, the array sort-UB split** — the only reachable yield in the gnash array family:
  `array-v5` + `array-v6` promote on M3 alone (+2, one an ignore-list prune), `-v7`/`-v8`
  need M3 **plus** `array.as:253` for +2 more. **Hard gate: reproduce BOTH legs in
  `search.c` before touching `action.c`.** Strongest lead is an in-place bubble family over
  a **non-clearing `pop()`**; every quicksort variant is a measured dead end. Full brief:
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session20-fanout-reports/w2-arraysort-report.md` §6.5.
- ~~**`geturl` is one platform constant from +1**~~ — **CLOSED 2026-09-22 (`19ba53372`),
  +1 effective, graded in run `35780999591` with zero regressions.** Recorded here because
  the framing this board inherited was wrong, not merely stale: "a project-identity
  decision — adopt Ruffle's Linux or keep our Windows" is **a false choice between two
  fixed lies**. Real Flash Player reports the **host OS**; we hardcoded Windows, Ruffle
  hardcodes Linux on every host (`SystemProperties::new()`, no web/desktop override), so
  neither value was Flash-correct and there was nothing to decide. The runtime now reports
  the real host and **tests pin it via `MOCK_PLATFORM`**, exactly as `MOCK_DATE_TIME` pins
  the clock — without the pin this row would pass on Linux CI and fail on a Windows dev
  box. The pin defaults to Linux because every `output.txt` is a Ruffle-derived oracle;
  the *default* matches Flash and the *pin* matches the oracle, which are different
  questions that the old framing conflated. It covered **six** sites, not the four named
  (the AVM2 `serverString` also embeds `V=`/`M=`/`OS=`), and fixed a latent off-by-one:
  the version literal's `str_size` was 13 for a 12-unit string, emitting the stray
  trailing unit recorded as `"WIN 32,0,0,0 "` in the May divergence findings.
  **Still open:** the Emscripten build cannot see the browser's OS from C and defaults to
  Linux until it reads `navigator.platform`; and `$version=` should now come **out** of
  the divergence harness's `NOISE_PATTERNS`, since both sides agree under the pin.
- `swf13`'s last 3 lines: NO-GO with a measured mechanism — a deferred stop must halt the
  playhead without clearing the `isPlaying` observable, which needs `ext->playing` split
  into advance-vs-reported across every reader. **(A) without (B) is a net loss.**
- Unclaimed and still open: `simplebutton_childevents_multichild`,
  `textline_atom_index_at_char_index`, `sound_load_multiple`; `avm1_root`'s
  `_level0` is now a **measured** NO-GO, do not re-price it.
- Unchanged NO-GOs of record: `external_interface`, the audio trio, `embed_name_lookup`,
  `bug_483783`, `pcre_find_fixedlength`, `number_tostring`, `avm1_loads_avm2`,
  `GradientFillTest`, `getpixel-from-embedded`, and the whole `action_order` family
  (STRUCK s17 — do not re-fund).

**Pixels.** See playbook §19.

## 22. Session 21 (2026-09-28/29) — dual-axis fan-out #13: trace +21 (4476/4539 eff), pixels +25 flips / −5 grading correction (433/587, 73.8 %), ZERO regressions in either axis or either mode

Commits `263427d08..02df69d28` on master (20 code commits + doc commits; every agent's patch and
report under `SWFRecomp-CC-history:SWFRecompDocs/plans/session21-fanout-reports/`). Baseline read fresh: trace **4452 effective** (graphics
run `35780999591`, results `5c3bf1d80`; no-graphics weekly `36305576918`, results `1d9975c60`),
pixels **413/587** (images run `35423176371`). Upstream synced at session start: `~/CC/ruffle`
`f2aaf0703 → 0dacba55f` (local exporter edits re-applied cleanly, exporter rebuilt), corpus
re-downloaded (9 new tests, 5 modified). 7 wave-1 + 22 wave-2 agent-slots (10 of them RESUMED
completed agents), all Opus, **plus the project's first cloud worker** (§22.4).

**Grading runs.** `36479505052` (graphics/full, first 3 commits): **+4, 0 regressions**.
`36493242924` (graphics/full): **+12, 0 regressions, 0 other moves**. `36509518802`
(no-graphics/full): **+20 over the weekly baseline** (+21 counting `gradient_values_readback`,
absent from that baseline), **0 regressions**. `36515003936` (graphics/full/images=true, final):
**+5, 0 regressions**. Against the session baseline the shared rows show **+18**; with the three
new upstream tests we flipped the session is **+21 ours**. The raw effective count moved
4452 → 4476 (+24): the other +3 are one upstream arrival that came in passing
(`avm2/date_set_time_out_of_range`) and our two new regression fixtures — never book either.

### 22.1 Ledger (trace +21)

| patch | flips | tests |
|---|---:|---|
| w2-drift-smalls | +5 | `avm2/casi32`, `textjustifier_locale`, `textline_has_tabs`; `avm1/bitmap_data_draw_return_value`, `_string_target` (both new upstream) |
| w2-arraysort-m3 | +4 | gnash `array-v5..v8` → rm (the M3 write-back rule; array-v5 ignore entry pruned) |
| w2-tt-a | +2 | `simplebutton_childevents_multichild` (rm), `timeline/missing_frame_scripts` (pass) |
| w2-tt-b | +2 | `sound_load_multiple` (pass, ignore pruned), `textline_atom_index_at_char_index` (rm) |
| w2-mixed | +2 | `text/links_in_scrolled_text`, `from_shumway/as3-loader/LoaderLoadBytesTest` |
| w2-tt-d | +2 | gnash `MovieClip-v6`, `-v7` (rm) |
| w2-tt-c | +1 | `avm1/hitarea_remove_owner_drag` |
| w2-tt-e | +1 | gnash `NetStream-SquareTest` (rm) |
| w2-removed-scope | +1 | `avm1/removed_clip_function_scope` (new upstream; port of Ruffle `4b7edd6ad` + a swapDepths ghost-clip bug) |
| w2-gradient-readback | +1 | `avm2/gradient_values_readback` (rm; new upstream) |

Zero-flip trace work that landed: `onClipEvent(enterFrame)` on `attachMovie` clips (both native
modes; new fixture `regression/avm1_attach_clipevent_enterframe`), recompiler determinism
(three SWF bit-stream parser bugs wrote uninitialised heap into `draws.c` for 6 SWFs), and
fixture `regression/avm2_sound_bytes_and_group_format`.

### 22.2 Standing verdicts that fell (again, all to building the thing)

- **"The array ladder needs an in-place bubble sort over a non-clearing pop()"** — the quicksort
  was right all along; Flash sorts a SNAPSHOT and writes back only positions that moved. The same
  rule is `array.as:253`'s "separate, unidentified" mechanism.
- **`LoaderLoadBytesTest` "needs a recompiler arc"** — the runtime already matched loadBytes
  payloads by size; the passing loadBytes tests passed because an on-disk copy happened to exist.
  A harness change.
- **`missing_frame_scripts` "worth its own solo session"** — orphans must run frame scripts before
  the stage, plus the End-tag rule: two small hunks.
- **`simplebutton_childevents_multichild` "medium"** — one line (an empty button state still
  builds a Sprite that consumes an `instanceN`).
- **`set_property_values/swf4` "173 lines short"** — measured with the wrong instrument; 23
  ours-only lines under the promotion rule, 21 of them one policy trade (see §22.5).
- **Our image comparator since s14 passed a comparison if ANY check passed**; Ruffle requires ALL
  (found by the wave-1 drift agent reading `image_test.rs`). Fixed in `c61f6ebe5`; −5 passes, all
  render-unchanged. Every earlier pixel total used the looser rule.
- Pixel-side refutations are in `graphics-fanout-playbook.md` §20.

### 22.3 Method notes (deltas vs s20)

- **A wave-1 drift audit is worth a slot every session.** It priced 9 new/5 modified upstream
  tests into +7, rebuilt the exporter, and found the grading bug above.
- **Resuming a completed agent as its next slot's implementer was the default, not the exception**
  (10 of 22 wave-2 slots). Zero re-derivation, and every resumed agent delivered.
- **Interim grading runs graded exactly and cost nothing**: +4, +12, +20 (no-graphics), +5 — every
  number equal to the ledger, zero regressions in four runs.
- **Mis-staged split commit.** `git apply --cached p.patch | tail -2 && git commit` — the pipe
  swallowed the apply's failure, the commit chain continued, and one commit carried only a patch
  file while the next carried both patches' `tag.c` hunks (fixed forward in `e3ba02834`; no CI
  run graded the gap). **Never pipe `git apply`; after staging a split, prove each patch present
  with `git apply --check -R --exclude=<canary list> <patch>` before committing.**
- **`git apply --3way` is atomic per patch**: a conflict in `render_canary_tests.txt` from the
  PREVIOUS patch's unresolved markers makes the NEXT patch fail entirely ("does not exist in
  index"). Resolve the canary list after every patch, and verify with `--check -R`.
- **Browser-only `#ifdef` gates hid CI-graded behaviour twice** (nested script transforms;
  EditText hscroll/selection), both justified by "nothing is focused/moved offscreen". The
  w2-px-a report carries an audit of all 25 gates in `tag.c`.
- Per-event background monitors in agents still waste turns (the gradient agent woke once per
  canary test until told to block once).

### 22.4 The first cloud worker

`w2-edittext-filters` was moved mid-canary from a local agent to a Claude Code cloud session
(user request; the local 100-test render A/B needed ~3 h at load 7-8). Procedure now in
`graphics-fanout-playbook.md` §5a with launcher `scripts/fanout_cloud_worker.sh`. The WIP patch +
measurements were archived to master first (the cloud sees only pushed commits); the worker
delivered on branch `fanout/edittext-filters` in **47 minutes**, converted the WIP's one worsened
band (`edittext_scroll`) into a flip by finding the missing vertical-scroll render, and reported
+6 flips that local Dawn reproduced to the digit and CI confirmed. Lesson: the cloud is best for
slots with long verification that have not started, or whose WIP can be archived — a restart
from the brief re-pays build and diagnosis.

### 22.5 Left on the board (session 22)

**Trace** (62 output_mismatch + 1 runtime_error remain):
- **`MovieClip-v8`**: 27 ours-only lines after s21 (was 41), the 14 shared with v6/v7 are closed;
  the SWF-8-specific residue is unpriced (`w2-tt-d-report.md`).
- **`set_property_values/swf4` — RULED 2026-09-29 (user): match Flash.** The store-0 trade
  (+1 rm for `swf4opcode` pass → rm) is DECLINED; do not re-price it. The row stays failing until a
  Flash-exact SWF4 `setProperty` arc lands: `"10x"` abandons the set (not prefix-parse), SWF4
  `_xscale` quantisation (2 → `1.9989013671875`), the `Object is not a function` debugger lines
  (74 of 295 blocks differ, `w1-trace-tail-report.md` §9). **The "SWF4 `setProperty(_name,
  true)` must print `1`/`0`" rider is REFUTED (2026-09-29):** Flash's own block
  (`output.txt:1112-1114`) prints `true`/`true`, exactly as we do; only Ruffle prints `1`. It
  looked ours-only because the index-subset check compared misaligned lines (Flash's index 1214
  holds a `_highquality` block's `1`). Doing it would match Ruffle against Flash — do not.
  General lesson: an "ours-only line" on a misaligned row must be checked by CONTENT against the
  same block in Flash's file before it is called a bug.
- **Cross-VM focus/pick arc** (`selection_onsetfocus_mixed_avm` = 4 mechanisms,
  `focus_events_mixed_avm_edittext`, `mouse_pick_loader_avm1`): the loaded AVM1 movie's wrapper
  answers clicks with its whole stage rect (`avm2_display.c:14961-14975`); plus AVM1 button
  onRelease under AVM2. The RVF flags on the latter two are misapplied — Ruffle passes both.
- **Cross-VM load-tick reordering** (`avm2_loads_avm1_events`, `loader-events` + its instance-name
  counter and missing `httpStatus`).
- Unchanged: `globals_monkeypatch` (`_global` indirection), `movieclip_destruction_test3/4`
  (deferred removeMovieClip), and the NO-GOs of record in §21.5.
- Unpriced correctness leads (no corpus row): press/release single-pick (same helper as
  hitarea), script-assigned `onEnterFrame` on children of attached clips, removed-scope's five
  leads (undeclared-var assignment → `_global`, `with(removedClip)`, …), `sortOn` / index-sort
  write-back rule, `array.as:1394/:444/:1628-1636`.
- ~~Doc fix owed: `RUFFLE_VS_FLASH_DIFFERENCES.md:604-606`~~ — corrected 2026-09-29.

**Pixels.** See `graphics-fanout-playbook.md` §20.

## 23. Session 22 (2026-10-16/17) — dual-axis fan-out #14, CLOUD-FIRST: trace +26 (4502/4562 eff), pixels +57 (490/587, 83.5 %), ZERO code regressions in either axis or either mode

Commits `be8f4b621..` on master (21 code commits + docs; every report and patch under
`SWFRecomp-CC-history:SWFRecompDocs/plans/session22-fanout-reports/`). **First cloud-first session** (user directive 2026-10-16: every step that can
run in the cloud does): all 8 wave-1 diagnosis slots and all 21 wave-2 implementation slots ran as Claude Code
cloud sessions (env "SWFRecomp fan-out", Opus), delivering on `fanout/<slug>` branches. Local CPU was spent only
on the upstream sync, merges (`git apply --3way`, `--check -R` proof) and three incremental recompiler builds /
`gcc -fsyntax-only` checks on stacked TUs. Baseline read fresh: graphics/full run on `4c450f076` (results
`846adcc6b`): **4476 eff / 4551**; pixels **433/587** (images run `36515003936`). Upstream synced
`0dacba55f → 45366370e` (110 commits; 98 added / 84 modified / 25 deleted test files).

**Grading runs.** `38982271584` (graphics/full, 2 patches): ledger exact. `38989007619` (graphics/full/images,
13 patches) + `38989015179` (no-graphics/full): **4494/4562 both modes**, pixels **468/587**. Final
`38995363802` (graphics/full/images, all 21) + `38995369372` (no-graphics/full): **4502/4562 both modes,
per-test identical**; pixels **490/587**. Every gain in every run was on a patch ledger; the only losses were
pre-labelled upstream drift (fixed by later patches) and one decided Flash-over-Ruffle trade (pixel, below).

**Denominator honesty.** Intersection gains 18 (one, `html_text_img_parsing_swf6`, is upstream drift arriving
passing — not ours) + 9 new upstream rows we flipped (`as_setup_error`, `context_menu_swf6`,
`html_text_img_parsing_swf8`, `collator_*` ×3, `mouse_pick_scroll_rect*` ×3) + our new fixture
`regression/avm2_strbuf_stale_prefix` − 2 deleted passes (`as_broadcaster_initialize/_undef`). **Hidden
yield not visible in that number:** upstream rewrote/expanded 17 rows we passed (`point`, `rectangle`, `matrix`,
`context_menu(_item)`, `as_broadcaster`, `array_constructor` → SEGFAULT, gnash `AsBroadcaster-v6..8`,
`Matrix-v6..8`, `array-v6..8`, `Rectangle-v8`); all 17 are back to pass/ruffle_matched.

### 23.1 Ledger (trace)

| patch | flips | tests |
|---|---:|---|
| w2-geom-port | +7 | `avm1/point`, `rectangle`, `matrix`, gnash `Rectangle-v8`, `Matrix-v6..v8` (flash.geom ported to AS semantics) |
| w2-as-core | +8 | `as_setup_error`, `context_menu`, `context_menu_item`, `context_menu_swf6`, gnash `AsBroadcaster-v6..v8`, `as_broadcaster` (with array-global) |
| w2-goto-collator | +6 | `goto_queued_invalid/swf9..11`, `collator_flags`, `collator_locale_ids_windows`, `collator_compare_basic` |
| w2-crossvm | +5 | `mouse_pick_scroll_rect(+_loader,_button)`, `mouse_pick_loader_avm1`, `avm2_loads_avm1_events` (rm) |
| w2-htmltext | +5 | `html_text_img_parsing_swf5/_swf7/_swf8`, `html_text_img_numeric_attributes`, `avm2/html_text_img_parsing` (rm) |
| w2-array-global | +4 | `array_constructor` (segfault), gnash `array-v6..v8` (rm) |
| w2-queue-regex | +2 | `action_execution_order_test6` (rm), `pcre_find_fixedlength` |
| w2-strbuf | +1 | `from_avmplus/regress/bug_483783` (the corpus's only runtime_error) |
| w2-ei-provider | +1 | `avm2/external_interface` |
| w2-font-registry | +1 | `fonts/embed_name_lookup` |

Harness: `filter_results.py` scoped the root (AVM1) ignore list to avm1 (`avm2/date` reappears in the filtered
view). Build: optional JPEG-XR dependency (`libjxr-dev`, user-approved) wired into CI, the cloud env and CMake.

### 23.2 Standing verdicts that fell

- **`bug_483783` "needs dependent strings + a GC single-block-free change"** — needs neither: O(n²) `+=`
  copying; append-in-place buffers fix it with no collection (395 MB RSS).
- **`pcre_find_fixedlength` "documented ceiling: libregexp stores capture indices as bytes"** — an operand
  width, widened to u16. Also found a latent stack overflow in `re_find`'s capture array.
- **`mouse_pick_loader_avm1` NO-GO, "the wrapper answers clicks with its whole stage rect"** — removing that OR
  was byte-identical; the cause was the AVM1 side's AABB pick. Four mechanisms, one slot, pass.
- **"M5 = two sites"** — closure captured scope was missing on six invocation arms, each pinned by a line.
- **The RVF flags on `focus_events_mixed_avm_edittext` / `mouse_pick_loader_avm1`** were misapplied.
- **`text-bind` ACCEPTED_DIFFS ("per-test fontconfig is high effort")** — retired; it passes.
- Pixel-side refutations: `graphics-fanout-playbook.md` §21.

### 23.3 Method notes (deltas vs s21)

- **Cloud-first worked end to end with zero lost slots.** 29 cloud sessions, ≤ 8 live, every one delivered on
  its branch; cloud lavapipe proved byte-identical to CI's actual PNGs on every row any worker checked, so cloud
  workers graded pixels absolutely, not just A/B. The cost of losing the local exporter oracle was nil this
  session (4 optional requests, none blocking; see `AGENT_LAUNCH_ORDER.md`).
- **Replace the per-patch local headline re-check with `--3way` + `--check -R` + interim CI.** Three interim/
  final grading pairs graded every ledger exactly; the only semantic-merge risk (several patches stacking on
  `action.c` / `swf.cpp` / `abc_devicefont.cpp`) was covered by `gcc -fsyntax-only` and incremental recompiler
  builds (~1 min each).
- **Merge-time build-safety review pays.** `w2-jpegxr` made libjxr REQUIRED by default for native CMake and left
  OFF builds unable to link; fixed at merge (always compile the stub TU, optional pkg-config).
- **Drift pre-labelling.** The wave-1 drift slot found 8 drift drops no CI run had shown yet; pre-labelling them
  in `AGENT_LAUNCH_ORDER.md` made the interim CI read instant.
- **Wave-1 reports that ship a measured prototype keep winning**: 7 of 8 did; wave 2 then productionized
  (float-verts reproduced its prototype's 22 flips row for row).

### 23.4 Left on the board (session 23)

**Trace** (60 failing graphics rows):
- `avm1/edittext_html_duplicate_attributes` 241/247: AVM1 `getTextFormat` ignores styleSheet CSS (w2-htmltext §6).
- Cross-VM **leg F** (`focus_events_mixed_avm_edittext` 31/49 after s22, `selection_onsetfocus_mixed_avm`):
  F-bcast + F-slot + F-tab (+ F-scope), +2, session-sized (w1-crossvm §3).
- `movieclip_destruction_test3/4`: probe the attached-chain frame-8 timing first (w1-trace-tail §7).
- `audio/aac`, `audio/g711`: `SoundMixer.computeSpectrum` + NetStream audio tap (+2, M/L).
- `avm2/textline_metrics` (new): DefineFont4 typo metrics (GO-maybe); `fonts/device_font_name_case` (new): AVM1
  device-font slot; `avm2/dictionary_qname_keys` (new upstream after the sync, unpriced).
- `loader-events` root `httpStatus` is Ruffle-only (Flash prints progress) — NO-GO by ruling.
- Unchanged NO-GOs: `MovieClip-v8` (7 mechanisms), action_order family, `globals_monkeypatch`, `GradientFillTest`.
- Correctness leads with no corpus row: `CF_RESET_SCOPE` on method arms; `ActionGetVariable("Error")` fast path
  ignores a replaced `_global.Error`; `Array !== _global.Array` (two ctor objects); array-literal cost ~60 %
  removable (`props` alloc + `__proto__` insert per literal); goto-sweep cancels `CLIP_INIT`/`REGISTER_CTOR`
  (test6 evidence says Flash fires them); AVM1 click-focus scan by AABB; `actionMCMouseInsidePick` AABB everywhere.

**Pixels.** See `graphics-fanout-playbook.md` §21.

## 24. Session 23 (2026-11-21) — dual-axis fan-out #15, CLOUD-FIRST: trace +65 (4580/4642 intersection eff; 4584/4645 overall), pixels +27 ours (532/612, 86.9 %), ZERO code regressions in either axis or either mode

Commits `08709f658..` on master (24 code commits + docs; every report and patch under
`SWFRecomp-CC-history:SWFRecompDocs/plans/session23-fanout-reports/`). Cloud-first again (user directive 2026-10-16, re-confirmed 2026-11-21): 8 wave-1 + 18
wave-2 cloud sessions (env "SWFRecomp fan-out", Opus), ≤ 8 live, all delivered on `fanout/<slug>` branches, 0 lost.
Local CPU: git/merges, two incremental recompiler builds, `gcc -fsyntax-only` on shared TUs, `py_compile`, one
exporter run (the attached-clip probe).

**Session-start infra fix.** `ubuntu-latest` had moved to 26.04 (resolute): no `swfmill`, so every weekly canary since
2026-10-25 failed its WASM link-smoke, and a newer mesa would have moved the lavapipe rasterizer under the pixel
baseline and away from the 24.04 cloud env. `08709f658` pins every workflow to `ubuntu-24.04`; the fresh baseline
proved no pixel row moved without a test change.

**Baseline read fresh** (graphics/full/images `44922638965` + no-graphics/full `44922646202` at `08709f658`, upstream
`0ddd12b6a`, 297 commits past s22's sync): trace **4515 eff / 4642** (79 new upstream rows, 0 removed; an early
"4625/4752" was a nested-row double count, corrected by w1-drift-avm2), pixels **489 / 594**. vs s22 final: −8 trace /
−3 pixel, **every move upstream drift** (named commits), 0 code regressions.

**Grading runs.**

| run | code | trace (graphics, intersection 4642) | pixels | no-graphics |
|---|---|---|---|---|
| `44930669727` | 4 patches | 4515 → 4517 (+2), ledger exact | 489 → 523/610 (+18 ours, +16 new vp6 rows) | shard 12 lost to an apt mirror flake (`build-essential` no candidate) — infra |
| `44935781892` / `…788709` | 12 patches | → 4548 (+31 by name) | → 529/610 (+6) | +32 (= graphics − `audio/aac`, graphics-only by design) |
| `44944147057` / `44944153416` | all 24 | → **4580** (+32 by name) | → **532/612** (+1, instrument +2/+2) | **4579 (+64)**; only mode difference `audio/aac` (predicted) |

Every gain in every run was on a patch ledger, by name; 0 pass→fail; 0 other status moves.

### 24.1 Ledger (trace, +65 intersection + 3 newly graded)

| patch | flips | tests |
|---|---:|---|
| `ca9c46595` w1-drift-avm2 prototype | +14 (+1 new row) | drift re-flips `event_handler_exception` (rm), `filereference_browse_select`, `Error1092XmlUnterminatedXmlDecl`, `bug_564468` (rm), `misc_errors` (rm), `bug_478501`; new rows `xml_unescaping_nul_char_ref`, `xml_many_namespace_declarations`, `edittext_event_link_case_insensitive`, `bitmapdata_encode_png_visual`, `bitmapdata_encode_png_roundtrip`, `bitmapdata_encode_jpeg_visual`, `textfield_default_text_format_null`, `perspective_projection_center`; harness H1 newly grades `allow_networking` (+ avm1 `allow_networking_import_assets(2)`), all pass |
| `cfc56d74b` w1-drift-avm1 prototype | +8 | `netconnection_serialize_arrays` (drift), `array_truncation_non_canonical_keys`, `sparse_…`, `amf_array_indices`, `localconnection_serialize_function_array_elements`, `xml_stringify_utf16`, `amf0_utf8_probe`, `shared_object_secure` |
| `64e1aa60a` w2-avm2-small-errors | +6 | `shared_object_get_local_error`, `loaderinfo_root_progress(_goto)`, `amf_xmllist`, `hit_test_scroll_rect`, shumway `loader-events` (rm) |
| `fcd7e1335` w2-xml-status | +6 | `xml_status_mismatched_tags`, `file_reference_listeners_per_instance`, `localconnection_serialize_inherited_array_indices`, `localconnection_reference_identity`, `shared_object_members_swf5`, `edittext_asfunction_case_insensitive` |
| `be53cbeaf` w2-array-vector-args | +5 | `array_join_reentrant`, `vector_join_reentrant`, `array_sort_arguments`, `vector_sort_arguments`, `avm2/array_constructor` (avmplus source as oracle) |
| `228a5ff0c` w2-tf-css | +4 | `edittext_html_duplicate_attributes`, `textfield_get/set_text_format_args`, `…_text_change` (AVM1) |
| `6f65d2115` w2-tf-css-avm2 | +4 | AVM2 `textfield_get/set_text_format_args`, `edittext_set_text_same`, `…_after_edits` (rm) |
| `995782154` w2-context3d-readback | +3 | `context3d_draw_to_bitmap_data`, `stage3d_missing_vertex_stream`, `draw_to_bitmap_data_unconfigured` |
| `00077a281` w2-doc-removal-events | +3 | `displayobjectcontainer_remove_reentrant`, `_remove_reparent`, `_removechildren_events` |
| `d35a55154` w2-crossvm-legf | +2 | `focus_events_mixed_avm_edittext`, `selection_onsetfocus_mixed_avm` (s21/s22 leg F; F-scope REFUTED) |
| `3cdde8be0` w2-attached-timeline | +2 | `movieclip_destruction_test3`, `_test4` (Flash-exact) |
| `9ba5e552c` w2-netstream-audio | +2 | `audio/aac` (graphics only), `audio/g711` |
| `9cf79e2fd` w2-stack-trace-names | +2 | `error_stack_trace_class_names`, `error_stack_trace_limit` |
| `a0b18bc93` w2-video-props | +2 | `NetStream-SquareTest` (rm, last drift re-flip), `video_width_height` |
| `0798e815a` w2-qname-dict | +1 | `dictionary_qname_keys` |
| `f5613a76c` w2-avm1-devicefont | +1 | `fonts/device_font_name_case` |

**Mode parity:** per-test identical except `audio/aac`, which passes only where libavcodec is linked (graphics);
no-graphics builds carry no libavcodec by design. One known, predicted row.

### 24.2 Standing verdicts that fell

- **"F-scope" (s21/s22 leg F, `selection_onsetfocus_mixed_avm`)** — the branch polarity was misread; `txt` must resolve.
- **"movieclip_destruction_test3/4: chain frame-8 scripts land after the root check" (s22 §7)** — the chain never ran
  another frame at all: attached clips' timelines were FROZEN after frame 1 in CI modes (a counter-only pump). Corpus-wide,
  game-visible; fixed, with Ruffle-exporter oracle agreement on every tick ≥ 2.
- **"audio: exact decode always passes"** — not for mono AAC: the window must land where Ruffle's mixer clock puts it.
- **"textline/stage3d text: AVM2 does not round device advances"** — it already did; the font DATA (baked DefineFont3
  quantised advances) was wrong.
- **AVM2 getTextFormat "clamping"** — AVM2 validates strictly (#2006), the reverse of AVM1.
- **"#2094 is a dispatch depth limit"** — it is a per-object being-removed flag.
- **"part 3 of qname-dict would cost from_avmplus #1069/#1081 pins"** — 311-row sweep, 0 moves.
- **"device-font names are trimmed"** — upstream `b8793d8a6` (inside the drift window) stopped trimming single names.

### 24.3 Method notes (deltas vs s22)

- **Land measured wave-1 prototypes directly** (5 of 8: glyph-precision, FAAN, both drift prototypes, plus the
  pixel-misc FAAN hunk). Each was CI-grade (fidelity-proven) and argued-sweep clean; skipping the wave-2 slot cost
  nothing and every one graded exactly.
- **Launch non-drift wave 1 before the baseline lands**; launch drift slots after. Saved ~1.5 h; workers re-verify
  their own rows live.
- **Watch for the REPORT file, not the branch** — workers push interim WIP; `scripts`: a background loop that fetches
  each `fanout/<slug>` and tests `git cat-file -e <ref>:<report>`.
- **render_canary_tests.txt conflicts are append-only** — 6 of them; resolve by keeping both sides, prove the rest of the
  patch with `git apply --check -R --exclude=ruffle-tests/render_canary_tests.txt`.
- **Grading-instrument changes graded in their own window** (w2-harness-subtests landed after two interim images runs;
  its predicted report delta was exact) — and `image_status_diff.py` now pairs subtest renames and lists ignored moves.
- **A `fanout/*` branch delete was denied by the auto-mode classifier**; branches are left for the user to prune.

### 24.4 Left on the board (session 24)

**Trace** (62 failing graphics rows on the intersection):
- ~~AVM1 runtime `mc.filters = [...]` never rendered~~ **DONE post-s23** (`77545c5ac`, one-task cloud session
  `avm1-runtime-filters`; `regression/avm1_runtime_filters` has a Ruffle golden). Leftover leads (report §6 / "New
  unclaimed leads"):
  - **L1** the AVM1 `filters` GETTER for SWF-authored (PlaceObject3) filters only resolves ROOT-depth entries
    (`ng_objRootDepth`): a filtered clip nested in a sprite reads back `[]`. Trace-only, no corpus row measured — probe first.
  - ColorMatrix / Convolution / DisplacementMap runtime filters are lowered to nothing (no corpus row). Mechanism: compose
    CM into the entry's `cx_*` (placed) or the group blit (dynamic).
  - A dynamic filter root's `attachBitmap` bitmaps, text fields and attached timeline children are not in the filter layer
    (Drawing-API paths only). Mechanism: run `actionIterateAttachedBitmaps` + the text walk under the same root filter in
    `dyn_filter_root_draw`. Game-visible; no corpus row.
  - Dynamic-clip colour transform not applied to filter output (dynclip R3, pre-existing).
- ~~Browser-WASM attached-clip timelines~~ **DONE post-s23** (`161ecf124`, local one-task session; 4
  `regression/avm1_attached_clip_*` fixtures).
- Attach-tick frame-1 order. **Refined in s24 (oracle-checked):** Ruffle runs an attached clip's frame-1 actions in
  TAG order — a child's frame 1 runs at its PlaceObject, so child-first only when the PlaceObject precedes the clip's
  own DoAction; with DoAction first, Ruffle prints the parent first. Both our paths (CI attach-init drain, browser live
  queue) always run the clip's own DoAction first. Fix needs the child instantiated at its PlaceObject inside the attach
  replay (not cheap); `regression/avm1_attached_clip_natural_timeline*` deliberately use DoAction-first so they don't
  depend on it. Probe: `w2-attached-timeline-probe/`; report `browser-attached-timeline-report.md` §5.
- Native builtin methods expose a `prototype` (`global_proto_decls`, `global_instance_decls`) — cross-cutting; price as its
  own wave-1 slot before touching `setupNativeFuncOwnProps`.
- AVM1 `edittext_set_text_same(_after_edits)` (plain-text per-character format model, L), `amf0_array_matrix` (instanceof on
  an LC-received ECMA array), `localconnection_serialize_sparse_array_getters` (array addProperty enumerability),
  `localconnection_xml_unavailable`, `video_prototype_lazy(_swf6_child)` (20/21, 4/8).
- AVM2: `bitmapdata_encode` + `jpeg_visual` pixel (JPEG encoder, ~400 lines), `primitive_bound_methods` /
  `weird_number_bound_methods` (bound-method cache), `worker_terminate`, `textline_metrics` (recompiler DefineFont4),
  e4x residuals (`bug_564468` caseless CDATA → pass; `misc_errors` #1095).
- Harness: `G-d` tick emulation (`num_ticks` with runtime `stage.frameRate` ≠ header) — HOLD until a row proves a gain.
- Unchanged NO-GOs: `MovieClip-v8` (runtime filters gave +10 checks → 1034/43 failing; the `filters` block is clean
  except the 1194 `ch.toString()` Array-ctor-override check — price the other 42 separately before any slot), action_order family, `globals_monkeypatch` (rewritten upstream), `GradientFillTest`,
  `external_interface_monkeypatch`.

**Pixels.** See `graphics-fanout-playbook.md` §22.

## 25. Session 24 (2026-11-21/22) — dual-axis fan-out #16, CLOUD-FIRST: trace +19 (4608/4655 intersection eff) + 5 new fixtures, pixels +5 (539/613), ZERO regressions in either axis or either mode

Commits `c2f9e695b..9561027db` on master (8 code commits + docs; every report, patch and probe under
`SWFRecomp-CC-history:SWFRecompDocs/plans/session24-fanout-reports/`). Cloud-first (user directive 2026-10-16, re-confirmed 2026-11-21): 6 wave-1 + 6 wave-2
cloud sessions (env "SWFRecomp fan-out", Opus), all delivered on `fanout/<slug>` branches, 0 lost. Wave 1 was sized at
6, not 8, because s23 took the cheap wins ("expect diminishing returns" in `BRIEFS_COMMON.md`); 2 of the 6 wave-1
prototypes were measured and landed directly. One parallel LOCAL one-task session (`n-perf-ab`, real-GPU N frame-rate
A/B). Local CPU: git/merges, single-row spot-checks of every landing, 3 Ruffle-exporter oracle runs.

**Baseline** = the post-s23 grade run `44965247383` (graphics/full/images at `ff2e2e9d6`, results `67fb47bc2`,
upstream `bcac30c19`): trace **4588 eff / 4653**, pixels **534 / 613**. It doubled as the s23-leftover grade (no
separate wave-0 run).

**Grading runs.**

| run | code | trace (graphics) | pixels | no-graphics |
|---|---|---|---|---|
| `44972916356` | `336749f14` native-proto | 4589 → 4591 (+2), ledger exact | — | — |
| `44976721092` | `292d0121f` (+avm1-tail, textformat-ctor) | → 4597 (+6) by name | — | — |
| `44979572176` | `3f803679d` (+netstream-sound, text-pitch, bitmap-encode-shader, small-natives, n-perf `10b5dff69`) | → 4609/4657 (+10) by name | 534 → **539** (+5) by name, 2 bands improved | — |
| `44986836161` / `44986843489` | `9561027db` (all, + attach-order `c9c020850`) | **+1** (`MovieClip-v8` → rm), 3 new fixtures pass | +0, 0 moves | **+1**, 3 fixtures pass |

Session-wide (`67fb47bc2 → 08fdbcad6`, 4655-row graphics intersection): **4589 → 4608 eff (+19)**, every gain on a
patch ledger by name, 0 pass→fail, 0 other status moves; plus 5 new `regression/` fixtures, all passing in both modes.
**Mode parity:** per-test identical except `audio/aac` and `avm2/audio_computespectrum`, both graphics-only by design
(no libavcodec / mixer tap in no-graphics) and both predicted on their ledgers. Pages redeployed `44987905814`.

### 25.1 Ledger (trace, +19 intersection + 5 new fixtures)

| patch | flips | tests |
|---|---:|---|
| `ee02076de` w1-avm1-tail prototype | +5 | `amf0_array_matrix`, `localconnection_serialize_sparse_array_getters`, `localconnection_xml_unavailable`, `load_vars`, `stylesheet_load` (last two were ignored rows; entries pruned) |
| `ba7cb4d63` w2-avm2-netstream-sound | +5 (NG +4) | `netstream_play_flv`, `netstream_play_stop_replay`, `netstream_seek_flv`, `soundchannel_position_after_end`, `audio_computespectrum` (graphics only) |
| `09ed83dc9` w2-avm2-small-natives | +4 | `weird_number_bound_methods`, `textline_metrics`, `worker_terminate`, `primitive_bound_methods` (rm) |
| `336749f14` w1-native-proto prototype | +2 | `lazy_prototype_shared` (new upstream row), `video_prototype_lazy` |
| `6b2054090` w2-textformat-ctor | +1 (+2 fixtures) | `text_format_get_text_extent_own`; new `regression/avm1_xml_first_action_proto`, `avm1_xmlnode_first_action_proto` |
| `e51883660` w2-bitmap-encode-shader | +1 | `avm2/bitmapdata_encode` (vendored `stb_image_write`, both modes) |
| `c9c020850` w2-attach-order-v8 | +1 (+3 fixtures) | `from_gnash/MovieClip-v8` (known_failure: mismatch → ruffle_matched, a gain); new `regression/avm1_attached_clip_tagorder{,_nonroot}`, `avm1_array_native_own_method` (Ruffle exporter `0ddd12b6a` oracles) |
| `fdfec3aaf` w2-text-pitch | 0 trace | pixel-only (playbook §23) |
| `10b5dff69` n-perf-ab | 0 | perf: attached-clip pump root sort was O(n²) (N back to pre-`161ecf124` frame rate); per-test parity |

### 25.2 Standing verdicts that fell

- **"Native builtin methods expose a `prototype`" is one fixable mechanism (s24 board)** — refuted: in the decls tests the
  mismatch runs both ways (339 missing, 180 extra), and every row showing it is known_failure + ignored with thousands
  of other missing lines. Nobody should touch `setupNativeFuncOwnProps` for score.
- **`globals_swf5` disposition rationale** — refuted (w1-native-proto §3); the row stays NO-GO for a different reason
  (flipping it costs 3 gnash passes).
- **"Attach-tick frame-1 order: child instantiated at its PlaceObject is not cheap" (s24 board)** — it was a helper
  (`ng_script_only_place`) on the existing script-only return; and `tagPlaceObject2Ratio` had NO script-only guard at all
  (re-placed children in every Phase-2 replay, losing their instance names).
- **"MovieClip-v8: price the other 42 checks separately before any slot" (s24 NO-GO)** — five small mechanisms (SWF8
  half-thickness stroke bounds, blendMode u8 wrap, Transform enum order, `transform` undefined without
  `flash.geom.Transform`, `pixelBounds` via `getBounds`) took it to ruffle_matched.
- **`NetStream.resume()`/`togglePause()` should dispatch `Unpause.Notify`** — Ruffle dispatches nothing
  (`streams.rs:639-651`); the flip-only natives are a faithful port. Flash's documented event needs a Flash capture.
- **`text_format_get_text_extent_own` "lost dispatch"** — an unlinked prototype (`initTextFormatPrototype` linked
  `__proto__` only when `g_object_prototype` already existed).

### 25.3 Method notes (deltas vs s23)

- **Size wave 1 to the board, not to the template.** 6 slots after a +65 session yielded +19/+5 with every slot
  delivering; nothing was left unfunded that had a measured ledger.
- **A new per-frame feature needs a real-GPU A/B.** `161ecf124` (browser attached-clip pump) was trace-perfect and
  still cost N +1.5 ms/frame (O(n²) insertion sort over ~900 attached roots, visible only as `runSWF` SELF time because
  binaryen inlines the pump). Found by the parallel `n-perf-ab` session, fixed at parity. Record:
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session23-fanout-reports/browser-attached-timeline-report.md` §6.
- **The local main checkout is a `blob:none` partial clone**: `git gc` "bad tree object" was missing local trees, not
  corruption (fix in memory `git-partial-clone-gc-bad-tree`).
- **Local oracle turnaround works mid-wave**: the coordinator ran the attach-order exporter probes (root, non-root,
  array own-method) between waves, so wave 2 shipped Ruffle-golden fixtures.

### 25.4 Left on the board (session 25)

**Trace** (47 failing graphics rows on the intersection):
- **N "play game" does nothing in every one of our builds** (Ruffle opens episode select; predates the attach pump;
  `n-perf-ab`). Game-visible — top lead; divergence-harness first.
- Loaded-movie root `gotoAndStop`/`gotoAndPlay` is not routed to the child's `frame_funcs` (only stop/play are;
  `action.c` ~25143). Sole cause of `avm1/video_prototype_lazy_swf6_child` (4/8); probably other loadMovie seeks. M.
- TextFormat accessor model (w1-native-proto §2.3(1), L) — with (2)(3) unlocks `text_format_prototype_lazy` (now 23 LCS lines).
- Attach leftovers: **L4** a Ratio-flagged child of an attached clip prints its frame-1 trace twice on each wrap
  (natural-timeline wrap path, no corpus row); **L5** `builtin_array_method` generic receivers (Function / String object /
  MovieClip) return undefined even through `.call` (needs Flash/Ruffle oracle #3 in the w2 report); **L2** `getBounds`
  engine folds only a dynamic child's own drawing, not grandchildren (sweep first).
- Recompiler DefineSprite PlaceObject3 filters keep only the first simple filter (`swf.cpp` ≈6085/6552; render + getter;
  0 corpus rows; oracle probe `w1-avm1-tail-probe/l1_nested_filters`). Plus the s24.4 runtime-filters leftovers, still open
  (filters getter ROOT-depth only; CM/Convolution/DisplacementMap runtime filters; dynamic filter root's bitmaps/text).
- `set_property_values/swf4` has no disposition entry (add RUFFLE_COMPAT/ACCEPTED naming the three SWF4 semantics);
  `ACCEPTED_DIFFS` Cat 8 (`movieclip_hittest_shapeflag`) records 9 lines, now 6 (doc only).
- shumway `esc` (AVM2 #1009 in `Util::Hashtable/makeTable`); `LoadVars.sendAndLoad` with an XML target (no row).
- AVM2: `primitive_bound_methods` Flash line 2 (`("ab"+"c")` twice shares one closure; avmplus `MethodEnv` read);
  no-graphics `audio_computespectrum` (needs an NG mixer, same recipe as `audio/aac`); `NS_MAX_VIDEO_STREAMS` slots never
  freed; Flash `NetStream.Unpause.Notify` (Flash capture first).
- Perf (optional): an attached-playable registry would make the pump O(active) (~0.2 ms left on N).
- Unchanged NO-GOs (re-confirmed s24): action_order family (6 rows, shapes identical since 2026-09-11, no attachMovie in
  any of them), `global_proto_decls(_delete)`, `global_instance_decls`, `native_objects_swf6`, `globals_monkeypatch`,
  `GradientFillTest`, `external_interface_monkeypatch`, the avm2 ACCEPTED/RvF set in w1-avm2-tail §0.3.

**Pixels.** See `graphics-fanout-playbook.md` §23.

## 26. Session 25 (2026-11-22) — dual-axis fan-out #17, CLOUD-FIRST, full size: trace +9 (4622/4662 intersection eff), pixels +22 (561/613; 572/624 with 11 new fixture comparisons), ZERO regressions in either axis or either mode; N playable in the browser

Commits `ca14fe02f..3bc8372fb` on master (19 code commits + docs; every report, patch, probe and oracle under
`SWFRecomp-CC-history:SWFRecompDocs/plans/session25-fanout-reports/`). Cloud-first (user directive 2026-10-16, re-confirmed 2026-11-22), **full size by user
direction** (fan-outs also use expiring credits; memory `fanout-credits-diminishing-returns-ok`): 8 wave-1 + 14 wave-2
cloud sessions (env "SWFRecomp fan-out", Opus), all delivered, 0 lost; 5 wave-1 prototypes landed directly. In parallel,
a ladder of LOCAL one-task sessions on N: `n-play-game` → `n-gold-residue` → `n-tile-color-hud` → `n-level-complete`
(running at closeout). Local CPU: merges, single-row spot-checks of every landing, two hand 3-way merges, ~12
Ruffle-exporter oracle runs.

**Baselines read fresh.** Trace = the SharedObject-hook CI run `45043930556` at `746c39489` (results `7f945eb41`: 4613
eff, 49 failing). Pixels = the s24 final images run `44986836161` (`08fdbcad6`: 539/613); the only code between was the
browser-only SharedObject hook, so no wave-0 images run. Upstream drift `bcac30c19..3ac8dcb07` (9 commits, 3 new AVM2 rows).

**Grading runs.**

| run | code | trace (graphics) | pixels | no-graphics |
|---|---|---|---|---|
| `45060637552` | drift-avm2, blend-mask, pixel-text | +2 by name | +6 by name | — |
| `45065076248` | + proto-timeline, pixel-drawing, acid-morph, layer-groups, `n-play-game` | +1 | +3; 6 layer-group fixtures pass | — |
| `45069424445` | + netstream-flv-screen, kerning, dynclip-cxform, avm1-filters, cm-copyfrom, span-model | +2 | +4; 3 fixtures pass | — |
| `45078991452` / `45079002150` (FINAL) | + with-scope, textfield-vn, nearpass-land, `n-gold-residue`, `n-tile-color-hud` | **+4** (all → ruffle_matched) | **+9**; `bevel` band 732 → 3 | **+7** on the s24 NG intersection, 0 regressions |

Every gain in every run was on a patch ledger, by name; 0 pass→fail; 0 other status moves. Mode parity exact apart from
the two predicted graphics-only rows (`audio/aac`, `audio_computespectrum`). Pages: real deploy `45081434401` at
`5a1d7b4e0` (the upload + deploy steps ran — see §26.3).

### 26.1 Ledger (trace +9 intersection; pixels +22)

| patch | trace | pixels | notes |
|---|---:|---:|---|
| `1a10f176e` w1-drift-avm2 | +2 | | `pixelbender_shaderjob_output_channels`, `textblock_recreate_text_line_width` (KF, real pass; Ruffle still fails line 4); LC `allow_networking` row is drift already passing |
| `5b50cd4a0` w1-avm1-proto-timeline | +1 | | `text_format_prototype_lazy` (s24 "L" refuted); attach L4 + L5 fixed; 3 fixtures |
| `600d15597` w2-edittext-span-model | +2 | | `edittext_set_text_same` + `_after_edits` (KF, **Flash-exact pass**); `TextField.replaceText` was unimplemented |
| `23e2af881` w2-avm1-with-scope | +1 | | `DrawingApiTest` → rm; **gcc -O2 strict-aliasing miscompile** dropped bare clip-method arg counts |
| `4dd9d2865` w2-textfield-vn | +3 | | gnash `TextField-v6/v7/v8` → rm (P0–P21) |
| `ee9ea8738` w1-pixel-blend-mask | | +3 | `layer_alpha`, `layer_erase` (s21 NO-GO refuted), `bitmapdata_colortransform` |
| `20cd63b32` w1-pixel-text | | +3 | `edittext_device_transform_basic/_negative`, `edittext_gutter` |
| `0f35012bd` w1-pixel-drawing | | +2 | `drawing_order`, `cache_as_bitmap/drawing_api`; DrawingApiTest 12 → 5+2 lines |
| `78f15f639` w2-acid-morph-gradient | | +1 | `acid-morph`: recompiler morph ramp over-emitted rows (not morph lerp) |
| `a6ce01d5b` w2-netstream-flv-screen | | +1 | `netstream_play_flv_screen`: `setInterval(clip, "m")` type-2 `this` was undefined (RVF entry refuted, removed) |
| `7d1d2bd6e` w2-acid-text-kerning | | +1 | `acid-text`: DefineFont2/3 kerning |
| `c4ccaf2be` w2-avm2-cm-copyfrom | | +2 | `bitmapdata_draw_filters`, `graphics_direct_commands` |
| `697669e5f` w2-nearpass-land | | +9 | `bitmapdata_draw_rotation`, `gradient_focal_point`, `acid-gradient`, `acid-gc`, `doubleAndRegister`, `acid-scale`, `acid-gradient-2`, `movieclip_begin_gradient_fill`, `movieclip_line_gradient_style` (lyon stroke joins, focal shader clamp, Matrix*Matrix rounding) |
| `a281b60d4` w2-avm2-layer-groups | | 0 | exact nested child layer + AVM2 port; 6 fixtures |
| `d83fbab22` w2-dynclip-cxform, `f2325de53` w2-avm1-filters | | 0 | game-visible: Drawing-API clip `Color`, runtime CM, nested PO3 filter lists; 3 fixtures |
| `8615da904`, `2afd3e36d`, `be31edbfd` (N one-task sessions) | | 0 | browser root-context closures; hidden-clip capture; attached-sprite `Color` + depth-ordered attached pass + growable char registries; 3 fixtures |

**New `regression/` fixtures (15)**, every golden from an oracle outside SWFRecomp (Ruffle exporter `0ddd12b6a`, mostly
coordinator-run, or an upstream golden proven equivalent): `avm1_attached_clip_tagorder_ratio/_po3`,
`avm1_array_generic_receivers`, 6 `*layer_group*`, `avm1_dynclip_color_transform`, `avm1_nested_po3_filters`,
`avm1_runtime_filters_cm_bitmap`, `avm1_closure_base_clip_root_frame`, `avm1_attached_clip_hidden_capture`,
`avm1_attached_clip_color`. All pass in CI.

### 26.2 Standing verdicts that fell

- **"layer_alpha/erase: zero flips" (s21)**: its premise (no-layer twins fail) fell with s22 float-verts; +2.
- **"text_format_prototype_lazy needs the L accessor model" (s24)**: the read half sufficed (S–M).
- **"edittext_set_text_same_after_edits lands as ruffle_matched only"**: Flash-exact pass via two Flash rules Ruffle lacks.
- **DrawingApiTest plan of record** (3 hitTest phases): wrong phases, wrong winding rule (Ruffle: EvenOdd), and 4 of 12
  lines were AVM1 scope; the rest a compiler miscompile.
- **TextField-vN plan Phase 2** (props per instance): Flash defines them on the PROTOTYPE at first instantiation; a hidden
  P0 (SWF5-imported fields) blocked it.
- **RVF "netstream_play_flv_screen asset stamp"**: the golden is a correct render; our timer `this` bug blanked it.
- **"acid-morph = morph gradient interpolation"**: nothing on screen at tick 30 is a morph; a recompiler ramp emitter bug.
- **"N play game is a click bug"**: browser root-frame closures captured `base_clip = NULL`.
- **"N coin streaks are residue / a 161ecf124 regression"**: authored collect morphs, Ruffle shows them too.
- **"N dark tiles = browser parity gap"**: CI was wrong too (NULL parent cxform for attached sprites).

### 26.3 Method notes (deltas vs s24)

- **Full-size fan-out on a thin board still paid** (+9/+22 with 0 regressions), because the slate funded larger arcs (L
  phases of plans of record) and the pixel tail, and wave 2 grew to 14 slots as reports landed.
- **Coordinator-run oracles mid-wave** (~12 exporter runs) turned "analytic" or "predicted" goldens into confirmed ones,
  and caught a probe bug (my `make_l1.py` used 0x53 NewMethod for NewObject).
- **Exporter oracle limits** (memory `ruffle-exporter-oracle-limits`): it never fires timers; it renders HIGH quality only
  (compare twin-vs-original, not exporter-vs-quality-low golden); it rejects a negative-width RECT.
- **Two-patch interactions are real**: avm1-filters × dynclip-cxform broke a fixture through a factored helper that
  missed new struct fields (stack garbage). Proved by a pre-dynclip worktree, then fixed. Partial clone blocks
  `git apply --3way`; `git merge-file` against the branch's merge-base works.
- **A shared working tree with local one-task sessions** needs `git apply --cached` + worktree apply when files
  overlap, and committing from the index; verify the peer's residual diff is byte-identical afterwards.
- **A green Pages `dry_run` deploys nothing** (memory `pages-dry-run-is-not-a-deploy`): check that the Deploy step ran.

### 26.4 Left on the board (session 26)

**Trace** (40 failing graphics rows on the intersection):
- **N**: `n-level-complete` (`5c0a4dcdb`, `SWFRecomp-CC-history:SWFRecompDocs/plans/n-level-complete-report.md`) found **no runtime divergence**: level 0
  completes, level 1 loads and plays, and death/retry works. All 1528 game ticks are byte-identical across the Ruffle
  exporter, Ruffle web, native and browser WASM. Next N line: the frame-locked native-vs-exporter pixel pass (report §4; it
  was stopped by a low-memory kill); pin the browser-only injected-clip enterFrame off-by-one (frame 27 vs 28) with a
  `wasm_probe`; then drive episode 0 levels 1–4. Candidate fixture: Ruffle ignores `Key.isDown = f` unless
  `ASSetPropFlags` clears the flags first (report §5.2; unverified for us).
- `avm1/video_prototype_lazy_swf6_child`: routing a loaded root's goto is cheap, but the child's placements then collide
  with the parent's depths in the shared display list. Needs per-movie display lists (L; `child-timeline-advance.md` §2.2).
- **Runtime robustness sweep:** `ng_shared.c` still has fixed `MAX_*` caps that silently drop (buttons 64, fonts 32,
  videos 32, sounds 128, exports 1024; s25 made text fields/shapes/morphs growable). Plus the one remaining
  float-through-u64 store (`action.c` ~10605); consider an `-fno-strict-aliasing` audit.
- AVM1 leftovers from s25 reports: sibling bare-call arms that ignore `with` (`createTextField` hard-codes root, …);
  type-2 dispatch arms missing the MC-receiver flag pair (w2-netstream L2) and the function-form timer arm (L3); hairline
  (`lineStyle(0)`) Drawing-API hitTest; CallMethod `createTextField` depth/numeric-name residual; keyboard/IME edit paths
  drop HTML run tables; `setNewTextFormat` writes `textColor`; `replace_at_depth` for createTextField/createEmptyMovieClip;
  device-text x-scale for DefineEditText device fields; the SWF≤7 wrap give-up rule in other wrap loops.
- Button-bound EditText (`visual/text/String_path_variable_button`, pixel; held during `n-play-game`, now free).
- **Browser/native gaps (from the N sessions):** native/OFFSCREEN never dispatches button events inside attachMovie'd
  clips (`ng_update_button_states_attached` is browser-only; a CI-visible change); browser `getBounds(_root)` returns
  6710886 on N's menu children; `Color.getRGB/getTransform` return undefined in non-OFFSCREEN builds; the live in-browser
  recompiler's DYNAMIC_HOST repeats a 1-frame root's frame-1 trace every tick; `build_test.sh` doesn't re-run the
  recompiler when test.swf changes; `inject_tracer.py` default `--min-version 8` breaks SWF6 games.
- Unchanged NO-GOs: action_order family, `global_proto_decls(_delete)`, `global_instance_decls`, `native_objects_swf6`,
  `globals_monkeypatch` (+5 lines s25, still KF), `GradientFillTest`, `external_interface_monkeypatch`, the avm2
  ACCEPTED/RvF set.

**Pixels.** See `graphics-fanout-playbook.md` §24.


## 27. Session 26 (2026-11-23) — dual-axis fan-out #18, CLOUD-FIRST, full size: trace +4 by name, pixels +11 by name (593/636, 2 priced and dispositioned losses), 0 code regressions after the final-run fixes; N levels 2–4 routes byte-identical

Commits `c380aecd5..005bea42a` on master: 22 cloud-slot code commits, 8 local N-ladder commits and 2 coordinator fixes, plus docs. Every report, patch, probe and oracle is under `SWFRecomp-CC-history:SWFRecompDocs/plans/session26-fanout-reports/`. The fan-out was cloud-first and full size: 9 wave-1 slots plus 13 wave-2 slots (env "SWFRecomp fan-out", Opus). All 22 delivered and none were lost; 7 wave-1 prototypes landed directly. In parallel, the local N one-task ladder ran: `n-pixel-pass` → `n-collector-uaf` → `n-exec-order` → `n-levels` → `n-gold-streaks`, then `n-browser-pfx` (`005bea42a`: an obsolete name-gated browser `pfx` one-shot hack removed; RNG hasher signed-overflow UB fixed so emcc and gcc draw the same sequence; level 1 route exporter = native = browser). Its successor `n-trap-stroke` was launched at closeout. Each slice's REPORT BACK was checked against disk before the next slice launched.

**Baselines read fresh.** Trace: the s25 FINAL `45078991452` (results `9277f3799`): 4636 eff / 4677 rows, 41 failing. No-graphics: `45079002150` (`dffc41cf2`). Pixels: 572/624 (561/613 on the s24 comparison set). Upstream drift `3ac8dcb07..3e98d9ba6` (5 commits).

**Grading runs.**

| run | code | trace (graphics) | pixels | no-graphics |
|---|---|---|---|---|
| `45094460914` | drift, trace-tail-audit, pixel-nearpass | +2 by name | +2 by name | — |
| `45096347136` | + attached-button (a)+(b) (tag.c NO_GRAPHICS arm) | — | — | +2 by name, exact |
| `45104409805` | + layer-colour, per-movie DL phase 1, acid-clip, applyfilter-kernels, blendshader, dispatch-scope, n-pixel-pass | +1 | +4 cmp acid-clip family, +1 blendshader; 3 fixtures | — |
| `45114820633` | + cm-chain, tail-bitmap-draw, text-cx-jpeg3, robustness, loaded-shell, timers, n-collector-uaf | +1 (gnash `BitmapDataDraw`); `gotoFrameFromInterval` newly graded (CI exclude lifted) | +2; `bitmapbuttons` −100 %, `acid-color-0` −98 % | — |
| `45240685954` / `45240699289` (FINAL) at `1396f1e10` | + applyfilter-edge-growth, avm1-text-resolve, attached-holder-render, edittext-border-cx, n-exec-order, n-levels | +4 cumulative; **2 regressions** (`hitarea_remove_owner_drag`, `hitarea_sweep`) | **593/636** (+11 by name, 2 priced losses) | **2 regressions** (`hitarea_remove_owner_drag`, gnash `callFunction_test` SEGFAULT) |
| `45273227748` / `45273247110` (CONFIRM) at `7e14f54dd` | + regression fixes, n-gold-streaks `c948d0e61` | **exact**: 4639 → 4642 eff on the 4680-row intersection (+3 by name: `file_reference_upload_request`, `video_prototype_lazy_swf6_child`, gnash `sound`; gnash `BitmapDataDraw` rm → pass), **0 regressions**; 42 new rows all effective (41 fixtures + `gotoFrameFromInterval` rm). Overall 4684 / 4722 eff, 38 failing. Results `7ed7ecef6` | 592 / 637: + `avm1_morph_instances_ratio`; − `avm2/pixelbender_dithering` = **upstream drift** (Ruffle `5128d3943`, 2026-11-23 20:33Z, swapped in a Flash Player golden, limit 32500; we are 34301) | 4637 → 4639 on the intersection (+3 by name, same rows); 1 move = the documented load-flake `from_shumway/as3-loader/bug1157243/empty` (passes 3/3 locally; passes again at `005bea42a` — load-flake confirmed, not a regression). Overall 4681 / 4722. Mode parity: only `audio/aac`, `audio_computespectrum` (predicted) + that flake. Results `d82bbd5d7` |
| `45284922078` / `45284938521` at `005bea42a` | + n-browser-pfx (browser pfx, RNG hasher UB) | **identical to the confirm**: 4684 / 4722, 0 moves (shard 8 apt-get failure rerun with `--failed`). Results `df7729df2` | 592 / 637, 0 moves (upstream `d87764213` JPEG re-render moved none of our rows) | 4682 / 4722, 0 regressions; the flake row passes again. Results `81d32b9b2` |

**The final-run regressions** were named, bisected and fixed in `7e14f54dd`. The confirming pair is the final record.
- `hitarea_remove_owner_drag` and `hitarea_sweep` came from n-exec-order's root-last order (`4e66127cc`), found by reverting single commits in a worktree. The deferred `_root.onEnterFrame` fired after the per-frame `_droptarget` refresh, so it read the next pick. The fix defers the refresh along with the root arm (`g_root_ef_pending` bit 4). Turning root-last off instead would have regressed n-levels' `avm1_attach_from_stopped_root_enterframe`.
- The no-graphics `callFunction_test` SEGFAULT came from dispatch-scope's generic stub arm (`a18a9cc61`), found by `git bisect run` plus ASan. `"_root:mc1:gotoAndStop"` was re-routed through the generic arm. The timeline-navigation stubs now keep their own arms (`cfIsTimelineNavName`).

### 27.1 Ledger

| patch | trace | pixels | notes |
|---|---:|---:|---|
| `c380aecd5` w1-drift | +1 | | `file_reference_upload_request` (both modes); pixelbender_conditional and vp6 drift are no-ops |
| `f9a36d8fc` w1-trace-tail-audit | +1 | | gnash `sound`: SWF≤6 case-insensitive `gotoandPlay`. The "no audio" disposition fell; ignore entry pruned. pixelDissolve +16 lines, matrix_accuracy_test1 +2 |
| `a6a696bf2` w1-per-movie-displaylist ph1 | +1 | | `video_prototype_lazy_swf6_child` (both modes). Priced at M, not L |
| `1aef9cc7b` w2-tail-bitmap-draw | +1 | +2 | gnash `BitmapDataDraw` rm → pass; `static_text_offstage`, `pixelbender_dithering`; `bitmapbuttons` 618042 → 52 |
| `509768d1d` w1-pixel-nearpass | | +2 | `morph_test1` frame1 (sprite-nested EditText z-order), `filters/bevel` (stb midpoint truncation; 0 headroom) |
| `5f4db0e60` w2-acid-clip-fill-region | | +4 cmp | `acid-clip`, `3_joystick`, `acid-text-6` output + frame5: cross-layer stroke order; glyph translation rounded to whole twips |
| `0cb6a9512` w1-attached-button-dispatch (b) | | +1 | `String_path_variable_button` |
| `b66bfdfc8` w2-blendshader-cpu-pbj | | +1 | `blend_shader_luma_lighten`; `shader_as_mask` 2100 → 366 |
| `6a6699c55` w2-applyfilter-edge-growth | | +1 / −2 | `bitmapdata_applyfilter_destpoint_edges`. Priced losses with dispositions: `bitmapdata_applyfilter_blur` (Ruffle-generated golden; ACCEPTED Cat 2 + RVF) and `filters/blur_quality` (golden inconsistent with `blur_fractional`) |
| `84e4fefc0`, `5f5304072` text-cx-jpeg3, edittext-border-cx | | 0 | `acid-color-0` 17315 → 308. Border corners come from the oracle's Dx12 line-rect path, not from our runtime |
| `18a58261a` applyfilter-kernels, `ed35fe421` layer-colour, `3a8e02dcd` cm-chain | | 0 | applyFilter Glow/DropShadow/Bevel/Convolution; N1 filtered child in a layer group; live PO3 CM passes. Fixtures exporter-confirmed |
| `876e66704`, `f0fa5cfb7` attached-button (a), attached-holder-render | 0 | 0 | CI-mode attached-clip buttons, one topmost-button pick, holder render. Game-visible |
| `a18a9cc61` dispatch-scope, `cca557e15` text-resolve | 0 | | 7 + 4 AVM1 fixes (bare-call `with`, type-2 flags, function-form timer, hairline hitTest, `__resolve`, wrap give-up, HTML-run edits). Game-visible |
| `7f191285d` robustness, `da9b49b17` timers, `9fa68316e` loaded-shell | 0 | | Growable registries, `-fno-strict-aliasing`, func2 register OOB; Ruffle timer clock; loaded-shell bare goto (it was being DROPPED) |
| N ladder: `8301fd233`, `495dbde90`, `440ecf35b`, `63d13990e`, `4e66127cc`, `1396f1e10`, `c948d0e61` | 0 | 0 | attached-pump UAF and hijack; retry-collector UAF; browser attached EditText wrap; root-last order; stopped-root attach-init; per-instance morph ratio |

**New `regression/` fixtures (41)**, each golden from an oracle outside SWFRecomp: Ruffle exporter `0ddd12b6a`, Ruffle's test runner (timers and children), or analytic where marked. They are `avm1_bare_mc_method_scope`, `avm1_create_text_field_depth`, `avm1_device_edittext_xscale`, `avm1_hittest_hairline`, `avm1_set_new_text_format_color`, `avm1_timer_function_form_activation`, `avm1_type2_mc_receiver_dispatch`, `avm1_attached_clip_button_click`, `layer_group_filtered_child`, `avm2_layer_group_filtered_child`, `avm1_placed_drawing_color`, `avm1_attached_clip_samename_child`, `avm1_key_isdown_protected`, `avm1_removed_clip_dprops_gc`, `avm1_po3_color_matrix_live{,_nested,_clear}`, `avm1_edittext_placed_cxform{,_script}`, `avm1_jpeg3_alpha_bitmap`, `avm1_many_defs_registry`, `avm1_pixelbounds_dynamic_child`, `avm1_cxform_override_overflow`, `avm1_filter_list_overflow`, `avm1_long_text_layout`, `avm1_many_functions_registry`, `avm1_func2_param_register_oob`, `avm1_remove_same_name_other_parent`, `avm1_timer_clock_model`, `avm1_mc_resolve`, `avm1_wrap_giveup_mixed_runs`, `avm1_edittext_html_delete_runs`, `avm1_set_new_text_format_render`, `ei_mc_this_receiver` (analytic), `avm1_exec_order_attached_selfremove`, `avm1_textfield_x_bounds_offset`, `avm1_attached_clip_holder_render`, `avm1_button_pick_order`, `avm1_button_textfield_path_binding`, `avm1_attach_from_stopped_root_enterframe`, `avm1_morph_instances_ratio`.

### 27.2 Standing verdicts that fell

- **"A bare goto in a loaded movie routes to ROOT"**: the goto was silently DROPPED (`ng_gotoFrameByMC` dynamic arm). Fixed in `9fa68316e` (w2-loaded-shell-phase2).
- **"Per-movie display lists = L"** (s25): phase 1 was M and gave +1. Phase 3 is not S: measured −2 on the `swf{5_to_6,6_to_5}_cross_call` pair.
- **"Native attached-clip button dispatch is CI-visible"** (§26.4): no `input.json` row reaches it; 0 flips. Browser `getRGB`/`getBounds` are not CI-visible either.
- **gnash `sound` "no audio simulation"** (ACCEPTED): it was SWF6 case-insensitive nav. The `pixelDissolve` ACCEPTED mechanism was wrong too, and `matrix_accuracy_test1`'s oracle is Flash 10 (docs corrected in `dc205324e`).
- **`bitmapbuttons` NO-GO "feature slice"**: 618042 → 52. **"`pixelbender_dithering` needs the CPU bitmap-fill arm"**: needed but not enough, because `resolve_shape_geom` dropped bitmap-fill shapes.
- **"stage3d fractal/raytrace: find the failing Context3D call"**: no call fails. It is the CPU shading-budget latch.
- **"AVM1 off-diagonal ColorMatrix needs the GPU pass"**: false for RGB (the fold is a full 4×5 affine). The "alpha bias fills the filter bounds" HOLD is not Ruffle behaviour, since Ruffle divides by `src.a`.
- **acid-clip "char 6 fill-region order", priced ≤50 %**: the cause was cross-layer stroke-over-fill order, and it flipped with headroom. `3_joystick` had the same bug, and `acid-text-6` needed no lyon f32 model.
- **"Land `glow_kernels` with Ruffle's trace"**: retired, because `bitmapdata_applyfilter_blur`'s golden is Ruffle-generated. **"EditText border corners under a cx"**: no runtime bug; the cause is the oracle machine's Dx12 `emulate_line_rect`.
- **"The whole `gotoFrameFromInterval` residual is timers"**: the rest is a goto-skipped DoInitAction. **"`action.c:10605` is a live miscompile"**: it is latent UB, fixed as prevention.
- **"Native renderer wraps per character"** (7b): it has no soft wrap at all. The EI clip receiver ("wrong `this`") was a segfault.
- **N**:
  - The browser EditText "−2,−2" offset was really a field that was not drawn until AS touched it.
  - The "last `h=` diff = root-ef order" (two briefs in a row) was two stopped-root attach bugs.
  - The "levels 1–4 player-exact" result was really four runs of level 0 (`START_LEVEL` renamed level 0).
  - The "gold streaks = nested morph timeline" was every morph instance drawing the last-composed ratio.

### 27.3 Method notes (deltas vs s25)

- **The final grading caught two regressions that no interim run could have.** Both came from commits landed after the last interim run: N-ladder `4e66127cc`, and a no-graphics-only crash from `a18a9cc61` (the NG leg runs only on the final). Recovery took about 1 h: revert single commits in a worktree; `git bisect run` with `SWFRecomp/build` symlinked; ASan for the crash. **Rule for s27:** schedule one interim run after the last local-ladder landing, and run the no-graphics leg on any interim that lands `actionCallFunction`/CallMethod dispatch changes.
- **A "default OFF" quick fix can regress a fixture that a later commit relies on.** Before flipping an env-gated default, grep the regression suite for fixtures that landed after the gate. Here n-levels' fixture needed root-last ON, and the real fix was the ordering of a side effect (`_droptarget`) inside the deferred arm.
- **Shared working tree:** stage a landing with `git apply --cached <patch>`, never with `git add <runtime file>`. I swept peer hunks twice this way (benign, but avoidable).
- **Ruffle's own test runner** (`~/CC/ruffle/target/debug/deps/tests-*`, Feb-2026 build) is the oracle for fixtures with timers or loaded children, which the exporter can't serve. It consumes one input step per frame, so set `num_frames` ≥ the number of input steps. Treat its disagreements as "hold and re-derive" (3 loaded-shell fixtures are held).
- **The exporter may run on Dx12**, which inks line-rect corners at 3/4. Pass `WGPU_BACKEND=vulkan` for border goldens.
- **The report watcher missed two deliveries.** Check `git ls-remote origin 'refs/heads/fanout/*'` before declaring a wave incomplete. Interim placeholder reports need a `! grep PLACEHOLDER` gate.
- **The Pages dry run caught a link-only break** (graphics host lacked the draws.c table pointers); fixed in `1357d1f45`. Keep dry runs on every recompiler/runtime landing.

### 27.4 Left on the board (session 27)

**Trace**
- **N** (local ladder):
  - `n-browser-pfx` landed `005bea42a` (record `SWFRecomp-CC-history:SWFRecompDocs/plans/n-browser-pfx-report.md`): browser pfx clips exact, L1 route exporter = native = browser.
  - `n-trap-stroke` was launched at closeout (L1 trap-switch 1-px stroke coverage under a ×0.06 parent, then the exit-door panel offset). Then levels 5+.
- **Held fixtures (oracle-gated)**:
  - Loaded-shell `avm1_loaded_bare_goto`, `_unload_shell`, `_shell_consumers`: the Feb-2026 runner disagrees on load/unload tick timing. Needs a current Ruffle runner or a re-derivation.
  - `avm1_edittext_html_typed_runs`: Ruffle's `c0=0` is a `replace_text` index-0 artifact. Needs a Flash capture, then an RvF entry.
- **Per-movie DL phase 3 NO-GO** (−2 on `cross_call`): synchronous cross-movie name lookup runs while the holder list is swapped in. Fix: a `ng_rootDisplayList()` accessor (M); build a fixture first. Loaded-shell remainder:
  - buttons/hit-test over shells; text-field depth windows.
  - label GotoFrame2 still resolves through the root label table.
  - a parent-issued `holder.gotoAndStop` suppresses the target frame's DoAction.
  - `_x`/`_y` getters keyed by name.
- **Timer goto-skipped DoInitAction**: `_root.gotoAndPlay(9)` from a frame-7 timer never runs frame 8's DoInitActions (`gotoFrameFromInterval`, now graded `ruffle_matched`). Small timer gaps: method-form detection needs `num_args>=3`; `clearInterval` coercion.
- **Exec order**:
  - The per-clip sibling exec-list interleave is a NO-GO until the exec list becomes flat and instantiation-ordered. Root-last moved `ActionOrderTest3/4/5` closer, but none flip.
  - Unverified: `swf.c` marks dynamic MCs eligible before the stopped-root SCRIPT drain, while `swf_core.c` marks them after promote.
- **Browser AVM1 gaps**:
  - `createTextField` and `getInstanceAtDepth` are no-ops in the browser `#else` arms, and `gate_inventory.py` can't see no-op arms.
  - `getRGB` returns undefined (S); `getBounds` returns 6710886 (M).
- **AVM1 leftovers**:
  - Merge AS-handler MC mouse dispatch into the DefineButton pick (M).
  - Path-variable scope for non-button EditTexts.
  - `__resolve` through dotted GetVariable paths.
  - `setNewTextFormat` size/font.
  - Cut/Copy act on the whole text, not the selection.
  - Grep the other SWF≤6 case-sensitive builtin arms.
- **Robustness tail**:
  - func2 register reads past RegisterCount (XS).
  - Remaining fixed caps: `MAX_SCROLL_CROPS`, `MAX_TEXT_CULLED`, `LAZY_PROTOS`, `WATCH`, `EI_CALLBACKS`, `CLONE_DEPTH`, `TIMERS`.
  - Dead `tagSetFilter*`.
- **Upstream drift since the final run** (Ruffle `5128d3943`, `d87764213`): wave-1 drift slot. The corpus mirror has not been re-synced since `3e98d9ba6`.
- **FileReference**: `download()` doesn't log under `log_fetch`; no `postData` accessor. No graded row.
- **Unchanged NO-GOs**:
  - the action_order family, `global_proto_decls(_delete)`, `global_instance_decls`, `native_objects_swf6`, `globals_monkeypatch`, `GradientFillTest`, `external_interface_monkeypatch`;
  - shumway `esc` (AOT ceiling);
  - the avm2 ACCEPTED/RvF set.

**Pixels.** See `graphics-fanout-playbook.md` §25.

## 28. Session 27 (2026-11-24) — dual-axis fan-out #19, CLOUD-FIRST, full size, FLASH-ORACLE FIRST: trace 4684 → 4781 eff (4722 → 4819 rows; 97 new rows, all pass), pixels 592 → 626 pass (+2 corpus by name, 35 new fixture comparisons), 1 trace regression vs Flash 32 (gnash test12; booked Flash-ward at closeout, corrected by a Flash 32 capture) and 1 priced Flash-over-Ruffle loss

Commits `d70f2c0aa..8f4f6e395` on master: 16 coordinator landings (32 cloud slots), 12 local one-task-session commits (N ladder and browser ladder), 2 golden-provenance rounds, plus docs. Every report, patch, probe and oracle capture is under `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/`. The 32 `fanout/*` branches were pruned at closeout, after their report and patch blobs were checked identical on master. Cloud slots: 10 wave-1 diagnosis, 13 wave-2, 7 wave-2b, 2 wave-3 (env "SWFRecomp fan-out", Opus). All 32 delivered and none were lost. Their work landed in those 16 commits, except `w1-browser-avm1-gaps`, which went to the local `browser-arms-land`.

**What changed the method: a real Flash Player 32 oracle** (`tools/flash-oracle/`, Linux + Windows projectors, local only). The s26-coordinator's `flash-oracle` session built it at the maintainer's request. From wave 2 on, every fixture golden and every held verdict was taken from Flash, with the Ruffle exporter as a fallback. Several standing verdicts fell to it (§28.2). The maintainer also asked for a golden-provenance sweep of every Ruffle image golden against Flash: `golden-provenance` and `golden-provenance-2` (summary in playbook §26).

**Local ladders running in parallel**, each launched one task at a time, with the REPORT BACK verified on disk before the successor launched:
- N: `n-trap-stroke` (wave 0) → `n-ragdoll-strokes` → `n-l2l4-pixel-pass` → `n-levels-5plus`.
- Browser: `browser-arms-land` → `browser-eager-init` → `browser-advance-order` → `browser-parked-frame`.

**Baselines read fresh:** the s26 record pair at `005bea42a`, graphics `45284922078` (results `df7729df2`) and no-graphics `45284938521` (`81d32b9b2`). Trace 4684 eff / 4722 rows; pixels 592 pass / 41 fail.

**Grading runs** (detail: `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/AGENT_LAUNCH_ORDER.md` §"Grading runs"):

| run | code | trace | pixels | no-graphics |
|---|---|---|---|---|
| `45300086369` (wave 0) | `d70f2c0aa` n-trap-stroke | exact, +2 fixture rows | 0 moves | — |
| `45312833576` (interim #1) | `b8d3b736a` drift, glyph-fidelity, applyfilter-tail, render-bitmap-leads | exact, +5 fixture rows | **+3** `pixelbender_dithering`, `acid-color-0`, `shader_as_mask` | — |
| `45339607994` / `45339610962` (interim #2) | `cceb5133a` + allow-networking, layer-alpha, text-layout, holder-full, avm2-text-tail, timers, filter-kernels, applyfilter-cm, n-ragdoll, browser-arms | +1 `InitActionTest2` (rm → pass); 34 new rows pass → 4725 / 4763 | 0 flips; priced band `bitmapdata_applyfilter_blur` 39351 → 47515 | exact, 4723 / 4763 |
| `45434403230` / `45434410378` (interim #3) | `78fee9e13` + leftovers, draw-cx, loaded-shell, exec-order, 4× w2b, n-l2l4, browser-eager | **3 regressions** (below); 6 new upstream drift rows failing | 15 fixture images pass | same 3 |
| **`45536913308` / `45536916402` (FINAL)** at `8f4f6e395` | + JPEG `31d3e3237`, avm1-text-edit, w3-interim3-regressions, w3-drift-2, draw-text-tint, browser-advance-order, browser-parked-frame, n-levels-5plus, swapDepths `8350ca120` | **4781 / 4819 eff**: 4522 pass + 259 ruffle_matched, 38 failing. vs interim #3: +9 by name, 0 regressions. vs baseline intersection: +1 −1 (below); 97 new rows, all pass. Results `cb14cd063` | **626 pass / 39 fail** (+6 ignored, 3 skip). vs baseline: +2 by name, 0 regressions, 35 new comparisons pass, 2 worsened bands (both priced) | **4779 / 4819**, same moves. Mode diffs only the predicted `audio/aac` + `audio_computespectrum`. Results `2e286cf2f` |

**Interim #3's three regressions** were fixed by `w3-interim3-regressions` (`8f4f6e395`), and the final run confirms every fix:
- `avm1/globals_monkeypatch` output_mismatch → SEGFAULT: `tfCallGlobalCtorOnField` used `INV_SUPER_CTX` with a MovieClip `this`. It is back to its documented output_mismatch.
- Fixture image `avm1_attached_clip_selfgoto_child_parent` FAIL: `ng_apply_pending_sprite_self_gotos` minted `_root`-parented orphans. It passes, 0 outliers.
- gnash `action_execution_order_test12` ruffle_matched → output_mismatch: It came from w2b-timers-tail's goto-queued init flush at the call return, and it was predicted. Our output is now byte-identical to Flash's `output.fp9.txt`, and the graded golden is the fp10 one. At closeout this was booked as "Flash-ward". **Corrected after closeout, 2026-11-24:** real Flash 32 (direct, pinned) prints `output.fp10.txt` byte for byte. Capture: `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/flash-oracle-captures/action_execution_order_test12/flash32.lnx.direct.txt`. So the graded golden IS modern Flash, and this row is a real 1-line gap. Line 19 (`asOrder`) now matches Flash 32 (the init flush fixed it). Line 17 (`enterFrameOrder`) does not: FP10+ runs enterFrame once on clips 4 and 5, and we, Ruffle and FP9 don't. It is the only row that falls vs the baseline. The code lead is on the s28 board.

**Final vs baseline, by name.**
- Trace on the 4722-row intersection:
  - Effective: +1 (`from_shumway/bitmapdata/getpixel-from-embedded`, from the Flash-modelled IJG JPEG decoder) and −1 (`test12`: a real gap vs Flash 32, see above), so eff is flat at 4684.
  - Two ruffle_matched rows were promoted to pass: gnash `InitActionTest2` (timers) and `avm2/goto_framescript_queued/swf13` (w3-drift-2).
- New rows, all passing in both modes (97):
  - 83 regression fixtures.
  - 8 allow_networking subtest variants (`w2-allow-networking-subtests`).
  - 6 upstream rows: 3 `avm1/malformed_actions/*`, plus `avm2/goto_isplaying`, `goto_scene_isplaying` and `goto_framescript_queued_next_prev` (w3-drift-2).

### 28.1 Ledger

| patch | trace | pixels | notes |
|---|---:|---:|---|
| `d3b6d71b8` w1-drift | | +1 | `avm2/pixelbender_dithering` 34301 → 9413, against upstream's new FLASH golden (bmp_sample ties round up). `bitmapdata-clone` has 0 headroom |
| `202340a12` w1-render-bitmap-leads | | +2 / (−1 later) | `shader_as_mask`, `acid-color-0`. acid-color-0 later went back to failing under the Flash JPEG decoder (below) |
| `0494cd927`, `456fef1bf` glyph-fidelity, applyfilter-tail | 0 | 0 | DefineText T·G in the recompiler, AVM2 box cx + BORDER background; exact GPU blur taps for a pure BlurFilter |
| `d37ca69b5` w2-allow-networking-subtests | +8 new | | subtest variants of 4 allow_networking rows, all passing |
| `cceb5133a` w2-timers-land, w2-flash-filter-kernels, w2-applyfilter-cm | rm→pass `InitActionTest2` | priced band | Ruffle timer clock, goto-skipped DoInitAction. Flash glow/draw_filtered kernels: `bitmapdata_applyfilter_blur` 39351 → 47515 against a Ruffle-made golden (ACCEPTED Cat 2 + RvF, s26). AVM1 applyFilter bridge |
| `fb6fe4ba4`, `78fee9e13` layer-alpha-group, w2b-group-alpha-triggers | 0 | 0 (12 fixtures) | Flash groups layer alpha for filters, blends and alpha offset, but not for cacheAsBitmap. Ruffle is per-child, so an exporter golden would have been wrong |
| `c2f237a94` text-layout, holder-drawing-full, avm2-text-tail | 0 | 0 | holder Drawing API under its children; avm2_definetext_matrix == Flash; DefineFont4 CFF data |
| `85cca4df6` w2-avm1-leftovers-land, w2-draw-cx-text | 0 | 0 | 8 Flash direct-mode fixtures: MC + button unified pick, path-variable scope, dotted `__resolve`, setNewTextFormat size, cut/copy selection, SWF6/7 builtin case |
| `78fee9e13` loaded-shell, exec-order, w2b timers-tail / applyfilter-flash / kernels-residual | 0 | 0 | per-movie DL phase 3 delivery tick (hand-merged with timers' growable direct-load queue). Flash confirms 3 of the 5 re-goldened loaded-shell fixtures exactly, and the other 2 moved toward Flash. Nested frames run before Phase 1; init flush at call return; gradient kernels; the held glow/draw_filtered fixtures landed green |
| `31d3e3237` w2-jpeg-flash-decode + w2b-jpeg-refine | **+1** `getpixel-from-embedded` | −1 priced | IJG v7+ model: `bitmapdata-clone` is bit-exact vs Flash. `acid-color-0` pass → fail (1135 over) against a Ruffle golden: Flash over Ruffle, RvF + image-axis marker |
| `c72303e75` w2b-avm1-text-edit | 0 | 0 | setNewTextFormat per instance, maxChars clips insertion, the v7 bare depth-method gate |
| `8f4f6e395` w3-interim3-regressions, w3-drift-2, w2b-draw-text-tint | +9 vs interim #3 | +1 fixture image | the 3 regressions above; malformed-action pools and push overspill; avm2 `isPlaying` after goto; embedded-field `draw()` tint |
| N ladder: `d70f2c0aa`, `438121c22`, `f5565dcf9`, `58a51a781` | 0 | 0 | strokes in line-style-id order; attachMovie'd clip timeline children parented to the clip (not `_root`); attached self-goto; AVM1 tab stops; `_xscale` as double; levels 5+ (ep0 has only L0–4) |
| (interim #3 → final, one of `31d3e3237` / `c72303e75` / `8f4f6e395`) | | band | `bitmapbuttons` 52 → 39 (still a_epsilon) |
| Browser ladder: `91418ebbe`, `fe6eb5f9d`, `eaa3e70f7`, `088d60351`, `c8ed0e679`, `8350ca120`, `96952c641` | 0 CI (+1 CI bug) | | ungated browser AVM1 arms; eager init; per-tick advance order; a parked root doesn't re-run its frame; wasm-ld `--fatal-warnings` on every browser link. The browser fixture found the CI swapDepths display-list rebase bug (`8350ca120`) |

**New `regression/` fixtures (83).** Most goldens come from real Flash 32: direct mode for AVM1, `--screen` for non-LAYER blends, pinned 1:1. The exceptions are named in their slot reports: the wordwrap render fixture keeps an interim Ruffle PNG because of ~590 channels of glyph-AA difference. The full list is the 83 `regression/` rows new at `cb14cd063` vs `df7729df2`. The families:
- applyFilter: `avm1_applyfilter_*` ×6, `avm2_applyfilter_*` ×2.
- group alpha: ×12 (AVM1 + AVM2).
- PO3 CM: ×3.
- edittext/text: ×14.
- timers and goto-skipped init: ×11.
- loaded shell: ×5.
- browser gates: ×6 (graded natively).
- `draw()` text and colour: ×6.
- robustness: clone depth, watch overflow ×4.
- N: stroke order, attached timeline/selfgoto parent, `_xscale`.

### 28.2 Standing verdicts that fell

- **"Per-movie DL phase 3 is NO-GO (−2 on `cross_call`)"** (§27.4): w1-per-movie-dl-phase3 found it GO, with a 268 + 112 gate identical. It landed as w2-loaded-shell-land. Flash delivers one tick later than the Feb-2026 Ruffle runner, so the 3 "held, runner disagrees" loaded-shell fixtures were re-goldened from Flash.
- **"The native soft-wrap gap may be a large family (M–L)"**: the corpus family is AVM1-only and empty (0 rows). The s26 wordwrap fixture was **Flash-invalid**: Flash drew no glyphs because the font's code table wasn't ascending.
- **"`acid-color-0` step 3 is NO-GO; the floor is ~110, so it never flips"**: it flipped in interim #1 (render-bitmap-leads). It then became a priced Flash-over-Ruffle loss to the IJG decoder, because its golden is Ruffle-made.
- **"Flash 32 decodes JPEG flat like stb (BitmapDataDraw = 82944)"**: that value is Flash `draw()` mipmapping, not the decoder. The IJG model stands.
- **"`pixelbender_dithering` needs a re-sync first; 1801 over"**: it passes (9413 under the new Flash golden).
- **"N3 layer-group alpha: Ruffle is per-child like us"**: Flash groups for filters, blends and alpha offset, but cacheAsBitmap does not.
- **"`avm1_edittext_html_typed_runs` needs a Flash capture"**: captured. Ruffle's `c0=0` is an artifact; the fixture landed with an RvF entry.
- **"glow_kernels / draw_filtered fixtures held for a Flash capture"**: captured, and they landed green.
- **The w1-avm1-leftovers "Flash refutes 5 analytic goldens" verdict was half MY tool error.** `--wrapped` loads AVM1 as an AS3 child, so `_root` and depths differ. w2-avm1-leftovers-land caught it, and direct mode is now the AVM1 default.
- **Both hitTest RvF candidates** (golden-provenance round 1): an unpinned show-all scale race. Pinned at 1:1 they match their goldens 4/4.
- **"Browser gaps are action.c arms"** (gate inventory): the eager-init, advance-order and parked-frame gaps lived in `tag.c`/`swf.c`. And `78fee9e13` silently broke every browser build: an implicit-int `ng_rootDLLeave` became a wasm-ld signature-mismatch trap.
- **N "ragdoll thin strokes"**: an attachMovie'd clip's timeline children were parented to `_root`, so a double compose dropped the d=0 bones. The edge dots are Ruffle's curve tolerance. **N "levels 5+"**: episode 0 has only L0–4.

### 28.3 Method notes (deltas vs s26)

- **Flash first, Ruffle exporter second.** Put "A REAL FLASH ORACLE EXISTS" in every brief (BRIEFS_COMMON.md). Cloud workers cannot run it: the binaries never leave the machine. So the coordinator ran each captured request locally and archived the PNG + trace under `w*-local-oracles/` and `SWFRecomp-CC-history:SWFRecompDocs/plans/flash-oracle-captures/`, and the next wave was briefed from the verdicts. AVM1 runs in DIRECT mode (pinned), and non-LAYER blends need `--screen`. A Ruffle golden that Flash disagrees with is a priced loss, never a target.
- **The s26 rule paid off.** Interim #3 was scheduled after the local-ladder landings and ran the NG leg (timers and exec-order touched NG code). It caught all 3 regressions while 3 more slots were in flight, and a wave-3 cloud slot fixed them before the final.
- **Browser links fail loudly now** (`-Wl,--fatal-warnings` in child_probe, `build_test.sh`, bundle, `build_wasm_avm2.sh`). The Pages dry run on every landing caught a missing `avm1_filter_kernels.c` in the bundle snapshot (`1994a761f`).
- **Hand merges of overlapping slots** used `git merge-file` against the merge-base (the partial clone blocks `--3way`), with commits made from the index. Two were needed: `setNewTextFormat` (leftovers vs browser ungating) and loaded-shell's delivery tick vs timers' growable queue.
- **Ruled-out landings get a successor slot, not a revert:** w2-jpeg HELD → w2b-jpeg-refine. A Flash contradiction stays a lead until the next oracle explains it.
- **The local CPU lock starved local checks** while two ladders were building. The leftovers/draw-cx landing relied on CI (12/21 checked locally).

### 28.4 Left on the board (session 28)

**Trace**
- **`test12` (code, S–M; the only trace row that fell in s27):** implement Flash 10+'s enterFrame on clips 4 and 5 (line 17, `0+1+2+3+1+2+4+3+1+2+5+3+…`). Flash 32 == `output.fp10.txt` (capture archived in `SWFRecomp-CC-history:SWFRecompDocs/plans/flash-oracle-captures/`), so no disposition is needed. Ruffle also misses it: record an RvF entry when it lands (our line 19 already beats Ruffle's).
- **N ladder (parked; head = thin-stroke Flash pixel snapping)**: the hairline fixture is parked at `SWFRecomp-CC-history:SWFRecompDocs/plans/n-levels-5plus-hairline-fixture/`. Episodes 1–2 native = exporter.
- **Browser ladder (parked; head = port OFFSCREEN's inline root-goto catch-up)** (`ng_executeGotoCatchUp` / `ng_runPendingRootGoto` from timer and event callbacks; M). Its oracle is `avm1_timer_root_goto_stopped_{gs,nf}` and `avm1_goto_backward_enterframe_once` in child_probe. Then:
  - `ng_apply_pending_sprite_self_gotos` in the browser (S).
  - Route `advance_attached_clip_frames` through the CI goto path (M; re-check Doodle Jump's `attachBlocks`).
  - Delete the dead `pending_remove` code (S).
  - Browser clone INIT/CONSTRUCT events (`graphics_stubs.c` Group 1, unmeasured).
- **Loaded-shell residuals:** `child_timeline_loop`, `mcl_holder_totalframes`, `mcl_load_tick`. **Child frame-1 order** (`e1 d1 c1`).
- **avm1-text-edit oracle requests:** Restrict/onChanged, leading/margin. Small leftovers: the `MAX_DEFERRED_*` queues; FileReference `download()`/`postData`.
- **Unchanged NO-GOs:**
  - the action_order family, `global_proto_decls(_delete)`, `global_instance_decls`, `native_objects_swf6`, `globals_monkeypatch`, `GradientFillTest`, `external_interface_monkeypatch`;
  - shumway `esc`;
  - the avm2 ACCEPTED/RvF set.
- `movieclip_hittest_shapeflag` lead: pinned Flash gives `false` on 3 lines where the golden says `true`. Check whether those are our ACCEPTED lines (then it's an RvF).

**Pixels.** See `graphics-fanout-playbook.md` §26.

## 29. Session 28 (2026-11-25 → 26) — dual-axis fan-out #20, CLOUD-FIRST, full size, FLASH OVER RUFFLE: trace 4781 → 4827 eff (4819 → 4864 rows; +75 by name, −1 upstream drift; 45 new rows, all pass), pixels 629 → 528 on the baseline intersection (0 gains, 101 priced Flash-over-Ruffle losses vs Ruffle-made goldens) + 19 new comparisons pass, 0 unexplained regressions in either mode

Commits `7c3cfdcb7..bfa47037b` on master: 87 non-results commits. There are 31 cloud slots: 10 wave-1, 3 wave-1b (ruffle_matched provenance), 13 wave-2/2b and 4 wave-3, plus `w2-lowq-sample-point`'s partial landing. Env "SWFRecomp fan-out", Opus. All 31 delivered, none were lost. 10 local one-task sessions ran too:
- `trace-provenance` → `flash-oracle-harness`;
- the browser ladder `browser-root-goto` → `browser-attached-goto`;
- the N ladder `n-stroke-snap` → `n-drawapi-stroke-snap` → `n-join-disc`;
- `snap-pixel-audit`;
- the lowq arc `lowq-recapture` → `lowq-corner-rule`.

Every report, patch, probe and local Flash capture is under `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/`. The slot table and every grading run are in its `AGENT_LAUNCH_ORDER.md`. The 31 `fanout/*` branches were pruned at closeout after a blob check against master. Three branches had final reports or patches newer than the interim copies on master, and one had 2 logs missing from master. All of them were archived to master first.

Pages REAL deploy: `45898148485` (Deploy step ran). Two earlier attempts built and uploaded the artifact, but `deploy-pages@v4` failed to list it ("No artifacts named github-pages"; GitHub showed no incident). Re-running the failed job in the same run then found 2 artifacts. A FRESH dispatch is the retry, not `gh run rerun`.

**What changed the method: the maintainer's Flash-over-Ruffle ruling (2026-11-24).** "The goal is still to match Flash, not to match Ruffle." Every confirmed Ruffle≠Flash difference gets an RvF entry. A golden that FP32 proves bad is swapped through the sha-pinned `ruffle-tests/flash_fixes/` package, which `download_tests.sh` re-applies after every upstream refresh. A Flash-correct pass is never traded for a Ruffle golden. This session is where the ruling bit:
- On the trace axis, `trace-provenance` found that 212 of the 259 `ruffle_matched` rows have FLASH goldens. That makes them real gaps, not passes. Wave 1b turned 73 of them into passes.
- On the pixel axis, three Flash models landed knowing they would lose Ruffle-made goldens: the stroke snap, the drawing-API snap and the LOW sample-point model. Each loss was priced by name before landing.

**Baselines read fresh** (2026-11-25):
- graphics `45547012629` at `7c3cfdcb7` (results `e1425f417`): trace 4781 eff / 4819 rows (4522 pass + 259 rm, 38 failing); pixels 629 pass / 39 fail by status sum;
- no-graphics `2e286cf2f`: 4779 eff.

**Grading runs** (detail: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/AGENT_LAUNCH_ORDER.md` §"Grading runs"):

| run | code | trace | pixels | no-graphics |
|---|---|---|---|---|
| `45687311987` interim #1 | `13b40eabb` culling + trace flash_fixes | exact: +1 rm→pass flash fix, gnash `test4` rm→fail (drift), +1 new row | 0 flips; `draw_triangles` 1812 → 996 | — |
| `45694673542` / `45694689945` interim #2 | `10a5b515a` n-stroke-snap, glyph snap, 3× w1b, test12, hittest, root-onload | **+51 rm→pass**, test12 → pass; **6 regressions** → JSON fixed (`d8b91ff94`), the rest → `w3-interim2-regressions` | **51 pass→fail** (stroke snap era) → local `snap-pixel-audit`: all Ruffle/exporter goldens, priced | same moves |
| `45707261082` / `45707277497` interim #3 | `16033a154` leads, filter residuals, loaded shell, text edit, d2a, occupied depth | exact +13; **1 unexpected regression** `avm2/mouse_pick_avm1_root` → `w3-mouse-pick-avm1-root` | −2 priced (`edittext_scroll` .01/.02) | same; mode diffs only aac/computespectrum |
| `45718037295` / `45718049426` interim #4 | `b030ed745` stroke width, gnash holds, w3 regressions | **exact, 0 regressions**: 4627 pass + 185 rm | 0 flips; acid-stroke-0 36466 → 10262 | 4625 pass |
| `45750698566` interim #5 | `4a25debc9` mouse pick, browser-root-goto, drawapi snap, enterframe goto | exact; 4 NEW upstream timer rows fail (Flash goldens) → `w3-new-timer-rows` | +8 predicted; −3 Flash-ward (`cursor`, `fills_and_lines`, `stage3d_texture` RvF) | — |
| `45867407140` interim #6 | `ed63ce7c4` timers, lowq model + 37 swaps | exact: 4 timer rows → pass; 4639 pass | **= lowq §6 ledger by name**: +1 / −54; unlisted bands graded vs FP32 (`w1-local-oracles/interim6-low/`) | — |
| **`45878805896` / `45878818309` FINAL** at `bfa47037b` | + n-join-disc `03527a3f8`, browser-attached-goto `a9fb68b42` | **4827 eff / 4864**: 4642 pass + 185 rm, 37 failing. vs interim #6: exactly the 3 new fixtures pass, 0 regressions. Results `014124ed5` | **545 pass / 140 fail** (+6 ignored, 3 skip); vs interim #6: 0 flips, acid-stroke-0 7965 → 7173 (= ledger) | **4825 eff**: 4640 pass + 185 rm, 39 failing; mode diffs only `audio/aac` + `audio_computespectrum`. Results `336b83183` |

**Final vs baseline, by name.**
- Trace on the 4819-row intersection:
  - +73 `ruffle_matched → pass`, real Flash gains that hid behind Ruffle-matched goldens;
  - +2 fail → pass: `avm2/number_tostring` (d2a) and gnash `action_execution_order_test12`, the s27 gap closed by `w2-test12-land`;
  - −1: gnash `action_execution_order_test4` rm → output_mismatch. This is upstream drift: upstream deleted its `output.ruffle.txt`, so the Flash golden now grades it. The §27.4 interleave is still NO-GO.
- New rows (45), all passing in both modes: 38 `regression/` fixtures (Flash 32 goldens) and 7 upstream rows (`root_onload_loaded_level`, 4 timer rows, `enter_frame_non_display_dispatcher`, `pixelbender_ordered_dither`).
- Pixels: 0 gains and 101 pass → fail. Every loss is against a Ruffle-made or exporter golden and was priced by name in its interim ledger (playbook §27). 19 new comparisons pass. The "−101" is the ruling at work, not a regression: the matching Flash-ward evidence is in the snap-pixel-audit, lowq-corner-rule §6 and interim6-low tables.

### 29.1 Ledger

| patch | trace | pixels | notes |
|---|---:|---:|---|
| `958313b73` w1-avm2-vector-flash | 0 | band | drawTriangles honours culling (1812 → 996) |
| `9bb3276d7` trace-provenance | +1 (flash fix) | | 4 trace flash_fixes (`goto_rewind_movieclip_replace` rm → pass); 212/259 rm rows have Flash goldens |
| `0d164c60b` flash-oracle-harness | | | clean PinStub. The old stub never applied quality=low, so every pinned AVM1 "low" capture before 2026-11-25 was HIGH. Re-captured |
| `34177d8fe` w2-root-onload-proto | +2 new | | root onLoad through the prototype (Flash goldens, `--no-pin`) |
| `09b2c9130` n-stroke-snap | 0 | −43 net priced | Flash thin-stroke snap: axis-aligned, u ≤ 4/8/12, ¼-px width/position, fills never. N console 1313 → 45 px. button3 3480 → 3 |
| `b4b96919a` w2-glyph-quarter-snap | 0 | 0 corpus | glyph ¼-px snap (embedded + AA only); border pen 1 + tan/2; 2 goldens → Flash |
| `bc3e02caf`, `ace9d2f88`, `558c5a8cf` w1b-rm-{avm1-misc,gnash,avm2} | **+48 rm→pass** | | the ruffle_matched gaps by mechanism: ASnative major table, BitmapData kernels, MCL/form edges, gnash builtins, AVM2 prototypes |
| `f456cedfe` w2-test12-land | +1 fail→pass | | FP10 keeps a queued enterFrame of a clip removed later that tick. Flash refuted the SWF ≤ 7 gate |
| `2c639b2a0` w2-hittest-shape-stale | +2 rm→pass | | a same-frame shape hitTest uses the stale last-render bounds |
| `d8b91ff94` w2b-avm2-d2a | +9 | | avmplus number → string (ACCEPTED Cat 14 resolved); fixed interim #2's JSON/AS3Types |
| `0f2caed84`, `e7afd5ad2` + `5d186720f`, `227392553`, `bc585e9f2`, `613c0f100` w2 avm1-leads, loaded-shell, text-edit, filter-residuals, occupied-depth | +3 rm→pass, +1 fail→pass, ~13 new | −2 priced | 4 deferred queues + onUnload scope; newest-load-first; next-tick goto scripts and loadClip; unloadMovie cancels a load; restrict/SNF defer; fractional shadow offset; glow amount quantisation; bevel fit; SWF5 keep-both occupied depth (the warning is KEPT: Flash prints it under ErrorReporting) |
| `a7c72d830` w2b-stroke-width-merge | 0 | bands | Flash isotropic stroke width (timeline half): acid-stroke-0 36466 → 10262, strokes/scale 19362 → 12576 |
| `239829d99` w2b-gnash-holds | +10 rm→pass | | Selection ×3, ops ×4, Object-v5, Number-v5, Global-v6 |
| `f22b30382`, `912ecbdf7` w3-interim2-regressions, w3-mouse-pick-avm1-root | interim regressions fixed | | boxed_primitives, ASnative ×4, SWF5 getDepth; the C′ next-tick bucket is not promoted under an AVM2 root |
| `e81d27317` n-drawapi-stroke-snap | +2 fixtures | +8 / −3 Flash-ward | drawing-API strokes take the Flash rule (AVM1 trunc / AVM2 round). acid-shapes-testing 41339 → 15079. Browser cost +0.11 ms/frame |
| `dc6c75a64`, `a9fb68b42` browser-root-goto, browser-attached-goto | +2 fixtures | | root and attached gotos take the CI arms. `advance_attached_clip_frames` deleted; fixed CI late attached self-goto (both modes) and the browser double DoAction |
| `4a25debc9` w3-enterframe-root-goto | +1 fixture | | a root GotoFrame opcode inside onEnterFrame moves the playhead (the `g_inside_enterframe_dispatch` early return is gone) |
| `8be319e93` w3-new-timer-rows | +4 new upstream | | AVM1 type-1 closure scope in timer callbacks; overdue timers once each, in creation order, after busy code; AVM2 getTimer advances 1 ms per call past 20 per tick, an overdue pass after enterFrame, seq-keyed Timer entries |
| `24c179dc6`, `ed63ce7c4` (+ `20ddedf5d` lowq-fixes) w2-lowq-sample-point, lowq-recapture, lowq-corner-rule | +2 fixtures | **+1 / −54 priced** | Flash LOW model: sample point, reflect/repeat = translation × 255/256, radial round(256t), opaqueBackground floor..ceil. vs FP32 LOW 3.30M → 1.81M channels; 0 Flash-golden losses; 37 golden swaps |
| `03527a3f8` n-join-disc | +2 fixtures | bands | a closed seam is CAPPED, not joined; HIGH snapped-stroke cap/corner rule from 960 FP32 cells; signed noScale width. Kill switches `SWF_STROKE_JOIN_RULE`, `SWF_STROKE_NOSCALE_SIGNED` |

### 29.2 Standing verdicts that fell

- **"`ruffle_matched` ≈ pass"**: 212 of 259 have FLASH goldens (`trace-provenance`). They are real gaps, and 73 are closed.
- **"gnash `place_object_test` / `shape_test` goldens are not Flash; deferred swap" (s27)**: VOID. The old PinStub never applied quality=low, so those "low" captures were HIGH. At LOW the goldens ARE Flash, and our miss is a real Flash gap.
- **"The LOW corner paint rule is wrong"** (lowq-recapture's defect 1): the corner rule is right. The defect was reflect/repeat spread (`lowq-corner-rule`). Also, s27's lowq captures were already LOW, which overturns that session's premise.
- **"A closed stroke seam is a join"** (`n-join-disc` brief): Flash CAPS it.
- **"The drawing-API snap costs ~0.7 ms/frame"**: it measured +0.11 with an in-wasm timer. Frame-rate A/Bs are noise at this size.
- **"test12 needs an SWF ≤ 7 gate"**: Flash v7 == v8. The rule is FP10's queued enterFrame on a removed clip.
- **"shapeflag hitTest needs a shape-flag fix"** (w1-leads): refuted. The rule is the stale last-render bounds.
- **"acid-shapes' 88 are translucent self-intersecting fills" (s25/s26 HOLD)**: refuted (0 interior mismatches; it is edge AA).
- **"Date TZ rows are gaps"** (w1b-rm-avm2): refuted, they are harness timezone. **"`toString_valueOf-v5` is a regression"**: refuted, it went to B6.
- **"The occupied-depth warning is a Ruffle artifact"**: Flash prints it under ErrorReporting. It is kept, with 3 gnash `test.toml` flash_fixes.
- **"Our 4 own stroke fixtures have Flash goldens"** (snap-pixel-audit): none did. They had exporter or Ruffle goldens, and 2 were re-goldened to FP32.
- **"The Tetris wasm break is attached-goto code"**: it was stale RecompiledScripts. `build_test.sh` now stamps them.

### 29.3 Method notes (deltas vs s27)

- **Flash fixes are a package, not a hand swap.** `ruffle-tests/flash_fixes/fixes.json` holds sha-pinned entries (62 at closeout: 48 image, 11 trace, 3 toml). `apply_flash_fixes.py --check` reports `ALREADY` / `APPLIED` / `STALE` / `UPSTREAMED`. A worktree without downloaded upstream tests reads MISSING: check in the main tree. The closeout check gave ALREADY 5, APPLIED 57, 0 STALE, 0 UPSTREAMED.
- **Price losses by name before landing, then grade the interim against that list.** Interim #6 matched lowq §6 name for name. The worsened bands it did NOT list were graded against fresh FP32 LOW captures (`w1-local-oracles/interim6-low/`). All moved toward Flash except the 3 class-c rows lowq had already priced.
- **The old-stub quality trap:** any pinned AVM1 capture made before 2026-11-25 with quality=low is HIGH. Re-capture before trusting it. Flash timers are wall-clock nondeterministic in tie/catch-up cases (`avm1_timer_clock_model`: cnt 10–12 over 3 runs), so grade those with a bound check, not one capture.
- **Run ≤ 4 Linux Flash captures in parallel**; at 8 the pin never releases. `--log-warnings` is needed wherever Flash's ErrorReporting text is in the golden.
- **Watching runs:** another session's `gh run watch` makes the hook block new watchers. Poll `gh run view --json status` in a background loop instead; never kill a peer's watcher.
- **Interim cadence:** six interims for 31 slots plus 10 local sessions. Each landing batch was graded before the next one, so every regression has an owner. Interim #2 caught 6 trace regressions and interim #3 caught 1, all fixed by wave-3 slots before the final.
- **Closeout blob check found real drift:** 3 of 31 branches carried final reports newer than the interim copies landed on master. Diff ALL report/patch/log blobs, not just the names, before pruning.

### 29.4 Left on the board (session 29)

**Trace**
- **Timers:** `avm1_timer_clock_model`: Flash is nondeterministic, so refit it or turn it into a bound check. An AVM1 timer check after enterFrame needs an FP32 fixture. `gotoFrameFromInterval{,2}` are still rm against Flash goldens.
- **Gotos and the browser ladder:**
  - Self-goto port §5a, the timeline-sprite self-goto port (M; it breaks nested gotos on the new HEAD).
  - A gotoAndStop(current) Flash fixture. The browser-only `stop` guard vs the CI same-frame branch.
  - `actionNextFrame`'s `g_inside_enterframe_dispatch` arm may be stale, like the GotoFrame one `4a25debc9` removed.
  - The DJ browser busy-loop after PLAY (pre-existing).
- **ruffle_matched with Flash goldens:** the remaining w1b NO-GO buckets (`w1b-rm-*-report.md`). The AVM2 text-layout bucket. A Date TZ harness override (harness, not runtime). The 32-bit sort split (platform; declined).
- **Held:** LocalConnection queue growth (w2-avm1-leads-land). gnash `test4` (the §27.4 interleave NO-GO, now graded vs Flash).
- `movieclip_hittest_shapeflag`: stays mismatch after its flash_fix. Check the 3 Flash-`false` lines against our ACCEPTED lines.
- **Unchanged NO-GOs:** the action_order family, `global_proto_decls(_delete)`, `global_instance_decls`, `native_objects_swf6`, `globals_monkeypatch`, `GradientFillTest`, `external_interface_monkeypatch`, shumway `esc`, and the avm2 ACCEPTED/RvF set.

**Pixels.** See `graphics-fanout-playbook.md` §27 (lowq next slice, n-join-disc next slice, text AA, the swap candidates).

## 30. Session 29 (2026-11-26 → 27) — dual-axis fan-out #21, CLOUD-FIRST, FLASH OVER RUFFLE: trace 4827 → 4860 eff (4864 → 4893 rows; +34 by name, 0 regressions; 29 new rows, 28 pass + 1 booked expected-fail), pixels 548 → 552 pass (+1 / −1 priced on the baseline intersection, 6 new comparisons pass), flash_fixes 62 → 93, 0 unexplained regressions in either mode

Commits `ee14c39f9..535412159` on master: 65 non-results commits. 20 cloud slots, Opus, env "SWFRecomp fan-out": 9 wave-1
(diagnosis), 10 wave-2/2b (implementation), 1 wave-3 (`w3-interim3-residuals`). All 20 delivered, none lost. 4 local
one-task sessions ran too: the N ladder `n-seam-caps`, and the browser ladder `browser-gotoandstop-current` →
`browser-dj-freeze` → `browser-attach-order`. Every report, patch and local Flash capture is under
`SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/` (captures in `w1-local-oracles/<slot>/`); the slot table and every grading run are in its
`AGENT_LAUNCH_ORDER.md`. The 20 `fanout/*` branches were pruned at closeout after a full blob check against master
(no report/patch/log differed; 2 w1-drift fixture sources were missing and were archived first, `7c190b744`).

**Baselines read fresh** (2026-11-26): graphics `45878805896` at `bfa47037b` (results `014124ed5`): 4827 eff / 4864
(4642 pass + 185 rm, 37 failing); pixels 548 pass / 140 fail / 6 ignored / 3 skip by status sum. No-graphics `336b83183`: 4825 eff.

**Grading runs** (detail: `SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/AGENT_LAUNCH_ORDER.md` §"Grading runs"):

| run | code | trace | pixels | no-graphics |
|---|---|---|---|---|
| `45907020469` interim #1 | `4989a9dfb` 2 flash_fixes + fresh upstream | exact: 2 new paletteMap rows | `invalidClipDepth` fail→pass; `acid-filter` 432 → 104 | — |
| `45914277386` interim #2 | `574824001` palettemap, text coverage | exact: paletteMap mm→pass, +3 new | 0 flips; `rotated_paragraph` new pass | — |
| `45920452660` / `45920462741` interim #3 | `6ee6eded7` n-seam-caps, goto(current), disposition, pixel gaps, rm-avm2 | exact: +4 mm→pass, +19 rm→pass, +7 new; 1 booked expected-fail | 17 bands Flash-ward; **`text_field_mask` open_failed = an empty flash_fix PNG from my binary merge (fixed `92908280c`)**; **`movieclip_line_gradient_style` 614 → 773 unledgered → w3** | same moves |
| `45928279588` / `45928290530` interim #4 | `dbc43c157` TSNAP + 4 swaps, tabIndex, timers-goto, DJ freeze, rm-avm1-gnash | exact: +10 rm→pass, +14 new | = TSNAP ledger; 4 swapped acid rows pass; `acid-large` priced pass→fail; tie probe 12 ch over (explained) | same moves |
| **`45938113471` / `45938116102` FINAL** at `2d40d3799` | + LOW stroke raster, drawing_order/cursor swaps, attach-order, w3 | **exact**: `swz` mm→pass + 3 new pass. **4860 eff / 4893**: 4704 pass + 156 rm, 33 failing. Results `51ab63688` | **552 pass / 140 fail** (+6 ignored, 3 skip; 701). vs interim #4: tie probe → pass, `lowq_stroke_probe` new pass, 0 regressions, bands = w2b-lowq-stroke §5 + w3 | **4858 eff** (mode diffs only `audio/aac`, `audio_computespectrum`). Results `63bcc2dd8` |

Both FINAL runs lost one shard each to an apt "Install system dependencies" failure; `gh run rerun --failed` recovered
them (partial results were published first and then replaced). Pages: dry run `45938119068` green, REAL deploy
`46033409898` (Deploy step ran; the first attempt `46032563406` uploaded its artifact but deploy-pages found 0 artifacts,
the s28 failure again, so a FRESH dispatch was the retry).

**Final vs baseline, by name** (both modes identical):
- Trace: **+29 rm → pass**, **+5 fail → pass** (`globals_swf5`, `native_objects_swf6`, `dependent_strings`,
  `loader_applicationDomain`, `swz`), **0 regressions**. 29 new rows: 28 pass (FP32-golden regression fixtures plus 2
  upstream paletteMap rows) and 1 booked expected-fail (`regression/avm1_nested_child_swapdepths_remove`, a real Flash gap, M).
- Pixels on the 696-row intersection: +1 (`invalidClipDepth`, FP32 swap) / −1 (`acid-large`, priced: our LOW render
  moved toward its FP32 capture, golden is Ruffle-made). 46 bands improved, 21 worsened, every one on a landing ledger.
  6 new comparisons, all pass (2 rotated-text, 2 seam-cap, 2 LOW probes).

### 30.1 Ledger

| patch | trace | pixels | notes |
|---|---:|---:|---|
| `4989a9dfb` coordinator swap check | | +1 | `invalidClipDepth`, `acid-filter` WIN == LNX → flash_fixes; `gradient`, `acid-gradient(-0)` WIN ≠ LNX → kept |
| `ab49742e5` w2-palettemap-land | +1 upstream, +1 new | | AVM2 `paletteMap` implemented; FP32 reads arr[i] (Ruffle arr[i−1], RvF) |
| `9c9be05ef`, `574824001` w2-text-coverage-land | +3 new | bands | Flash HIGH text coverage: 4 sub-scanlines × exact x, 1/16, `floor((dst(16−n)+cn)/16)`; CPU coverage for skewed text |
| `faeaaba4b` n-seam-caps | +2 fixtures | bands | a seam is capped only when snapping separates its ends; hinted ends snap along-axis |
| `c91637b7a` (+`bbb0fc120`) browser-gotoandstop-current | +2 fixtures, +1 booked fail | | goto(current) = stop/play only in every build (CI was wrong) |
| `883d02f35` w2-disposition-land | **+4 mm→pass** | | `native_objects_swf6`, `globals_swf5`, `loader_applicationDomain` (#2046 path), `dependent_strings` (swap); L5 DONT_ENUM |
| `5c0f4f56f` (+`92908280c`) w2-pixel-gaps-land | | bands | LOW glyph pen → whole px (place_object_test 5073 → 2604); acid-shapes 243 → 88; cab snaps LOW only (avm1_color 1200 → 230); 2 swaps |
| `73d80aea1` w2-rm-avm2-land | **+19 rm→pass** | | per-timestamp DST + `mock_timezone` (15 avmplus Date rows), debug line info, verifier smalls, scrollV; 18 flash_fixes |
| `1fcf2b1c1` (+`7a3d9213c` swaps) w2-lowq-tsnap | +1 fixture | 14 blend_modes Flash-ward; −1 priced | LOW translation snap per display-list level, ties-to-even (not in cached/filtered subtrees or text) |
| `ab56ff360` w2b-tabindex | +1 rm→pass, +4 fixtures | | root's native tabIndex accessor materialises on the first root lookup miss (17/17 FP32 captures) |
| `1574ea5a0` w2-timers-goto-land | +2 rm→pass, +6 fixtures | | goto target runs children's frame-1 scripts in TAG order; clock model → bound check; late-timer `_currentframe` |
| `3fd694def` browser-dj-freeze | +1 fixture | | same-frame self-goto requeue loop (DJ PLAY freeze) fixed in every build |
| `a9d92d3cf` w2-rm-avm1-gnash-land | **+7 rm→pass** | | 9 small rules (MC super context, rotation matrix 16.16, export-not-yet-run, unloadClip cancel, MovieClip-v5..v8) |
| `6a27fc2e0` (+`fec84dcea`) w2b-lowq-stroke | +1 fixture | probe → pass; acid-stroke-0 7426 → 3413 | LOW stroke raster: width on the ¼ grid, thin pen n = min(W,4) below 5.5 px, axis-band rule, 1-px noScale hairline at the unsnapped translation |
| `758475172` drawing_order + cursor swaps | | bands | FP32 LOW (WIN == LNX); cursor 2 outliers vs FP32 |
| `078350610` browser-attach-order | +1 fixture | | natural-advance frame scripts = ONE exec list, newest place_seq first, `_root` last (action_order SCRIPT half) |
| `2d40d3799` w3-interim3-residuals | +1 mm→pass (`swz`), +1 fixture | line_gradient 773 → 614 | wide seams build a join; URLLoader ctor stack; tabIndex = null unsets |

### 30.2 Standing verdicts that fell

- **"Flash HIGH = 4×4 SSAA"** (s28 w1-avm2-vector-flash): it is 4 sub-scanlines at y + j/4 × exact x coverage, quantised
  to 1/16 (w1-text-pixels). And the Flash-exact AA is still **NO-GO**, now MEASURED: 0 flips, −11 passes (w1-aa-sizing).
- **"The LOW stroke y rule"** (s28 board): refuted. The rows were TSNAP plus the LOW stroke raster, both landed.
- **"goto(current frame) re-runs the frame"** (CI arm): Flash is stop/play only, = Ruffle `no_op_goto`.
- **"gotoFrameFromInterval needs an AVM1 timer check after enterFrame"**: refuted by FP32; the rule is TAG-order frame-1 scripts.
- **"Attach-tick order = TAG order" vs exec list**: both hold; TAG order is a clip's FIRST script, later ticks are one exec list.
- **All 12 s28 NO_GO §4 UNSURE items** were resolved except `movieclip_hittest_shapeflag` (register §4). Among them:
  `swz`/`loader_applicationDomain` "AOT ceiling" (both pass), `native_objects_swf6` "we match Flash" (it was a 1-line gap,
  pass), `globals_swf5` "costs 3 gnash passes" (void; pass), `dependent_strings` RvF (pass), the tabIndex edge case
  ACCEPTED (pass), `avm1_color` no-snap NO-GO (cab snaps LOW only), the s24 zero-headroom rows (obsolete).
- **"`avm2/bom` is a real Flash gap"** (TP): FP32 AVM2 for-in order is hash-scattered AND differs between runs → NO-GO
  as Flash-nondeterministic.
- **"from_avmplus Date TZ rows are harness-only"**: `mock_timezone` + per-timestamp DST made all 15 pass, including the
  "Windows-only" ones.
- **"The s26 wordwrap golden is not Flash"**: it is FP32 already.
- **"A world-space LOW translation snap"** (w1-lowq-next first cut): fails the Flash LOW gate; Flash snaps per level.

### 30.3 Method notes (deltas vs s28)

- **Shared-tree commits sweep peers' work, two ways.** A bare `git commit` took a ladder's STAGED hunks
  (`c91637b7a`); `git commit -- <paths>` took a ladder's UNSTAGED `tag.c` lines (`6a27fc2e0`, HEAD would not build;
  fixed `fec84dcea`). Recipe: stage exact content (`git apply --cached` / `hash-object` + `update-index --cacheinfo`
  for peer-dirty files), check `git diff --cached --name-only`, plain `git commit` (memory `shared-index-commit-sweeps-peer-hunks`).
- **Binary files never go through `git merge-file`.** It emptied a flash_fix PNG (`text_field_mask`, open_failed at
  interim #3). `coord-tools/land_branch.sh` now copies binaries (`grep -qI`) and unions `fixes.json` as JSON.
- **Interim #3 caught an unledgered LOW band** (`movieclip_line_gradient_style`) and the w3 slot's kill-switch sweep
  found its owner in one pass (n-seam-caps' builder arm). Ledger-first grading is what made it visible.
- **CI outlier counts can be below a worker's local prediction** (stage3d_texture, acid-blend, acid-scale; one report
  typo `displacement_map` 91822 vs 11285). Same direction, same names: grade direction + name, not the exact count.
- **Two FINAL shards lost to apt.** Partial results publish first; grade only after the rerun republishes (the partial
  diff shows hundreds of `pass → None` rows, which are missing shards, not regressions).
- **Coordinator FP32 runs were the cheapest slots.** 13 tabIndex captures, the for-in nondeterminism, 10 timer
  captures and the LOW recaptures each settled a wave-2 brief before it was written.

### 30.4 Left on the board (session 30)

**Trace**
- **ruffle_matched with Flash goldens (156 rm left):** the w1b "priced, not worked" buckets (register §1a). The
  native-object table generated from the FP32 golden (L; owns `global_*_decls` ×3, `argstest-v6/7/8`, the
  ExternalInterface-v8 rest).
- **Exec order:** the action_order family's remaining halves (enterFrame-before-own-script, clip-event merge) now that
  the script half is one list (`078350610`). `action_execution_order_test11` moved Flash-ward, the cheapest probe.
- **Browser ladder:** `browser-attach-child-early` (S): the browser-only force-nested-build advance in
  `ng_attachMovie` (`tag_stubs.c`) runs an already-built child one frame ahead; grade with
  `avm1_attach_timeline_frame_order` in child_probe + Minesweeper radio bounds. Also the spurious "Failed to place
  object at depth 1" on same-char loop-back re-place.
- **`regression/avm1_nested_child_swapdepths_remove`** (booked fail, M): a timeline child's swapDepths + remove survives.
- **TextField `tabIndex = null`** needs an FP32 capture (clips/buttons landed).
- `movieclip_hittest_shapeflag`: one Flash run of the 3 FP32-`false` lines (the last UNSURE item).
- L2 unhandled ErrorEvent #2044 path for `html_text_img_parsing`.
- **Unchanged NO-GOs:** register §1a.

**Pixels.** See `graphics-fanout-playbook.md` §28.

## 31. Session 30 (2026-11-27) — dual-axis fan-out #22, CLOUD-FIRST, FLASH OVER RUFFLE: trace 4860 → 4891 eff (4893 → 4921 rows; +26 rm→pass, +4 mm→eff by name, 0 real regressions, 1 known intermittent; 28 new rows, all pass), pixels 553 → 556 on the s29 intersection (+3 / 0, 8 new comparisons pass → 564 / 137), flash_fixes 93 → 100, 0 unexplained regressions in either mode

Commits `2d40d3799..HEAD` on master: 34 non-results commits. 18 cloud slots, Opus, env "SWFRecomp fan-out": 7 wave-1
(diagnosis; `w1-exec-order` was an implementation slot), 8 wave-2, 3 wave-2b. All delivered, none lost. 5 local one-task
sessions on the browser ladder: `browser-attach-child-early` → `browser-nested-swapdepths-remove` →
`browser-timeline-self-goto` → `browser-clip-event-order` → `browser-pending-finalize`. The N ladder stayed PARKED
and the N procgen arc CANCELLED (no slot touched either). Every report, patch and local Flash capture is under
`SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/` (captures in `w1-local-oracles/<slot>/`, `pre-launch-oracles/`); slot table, grading runs and
per-interim ledgers (`interim{2,3,4}-expected-ledger.md`) are in `AGENT_LAUNCH_ORDER.md`.

**Baselines read fresh**: graphics = s29 FINAL `45938113471` at `2d40d3799` (results `51ab63688`): 4860 eff / 4893
(4704 pass + 156 rm, 33 failing); pixels 553 pass / 140 fail / 6 ignored / 3 skip on the comparison set. No-graphics
`63bcc2dd8`: 4858 eff. Upstream Ruffle `b7ff32d93..66f9073de`: one new row (`avm2/xmldocument_tostring`).

**Grading runs** (detail: `SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/AGENT_LAUNCH_ORDER.md` §"Grading runs"):

| run | code | trace | pixels | no-graphics |
|---|---|---|---|---|
| `46040854188` interim #1 | `f4edebdce` acid-large swap, layer_group `--screen` re-golden | exact: 1 new upstream row mm | 0 moves (both rows re-graded vs FP32) | — |
| `46061659732` / `46069337749` interim #2 | `a18a0e033` exec-order + batch 2 (6 slots) + ladder #2 | **exact −1**: 15/15 → pass, `global_proto_decls` mm→rm (predicted from the combined local run), 20 new pass; **`ButtonEventsTest` rm→mm unpredicted** (native-table unlisted-member order) | +3 (acid-shapes, gradients, morph_test1 f1), 0 regressions; `heavy_tesselation` unpriced → FP32 swap | move-for-move identical |
| `46078812768` interim #3 | `715a5300c` batch 3 (5 patches + order fix) | exact: ExternalInterface-v8 rm→pass, ButtonEventsTest restored, 5 new pass | exact: 0 moves; heavy_tesselation now vs FP32 | — |
| `46085491256` interim #4 | `9498e80c1` ladder #3 (sprite GotoFrame opcode inline, all builds) | exact: 1 new pass, 0 other moves | 0 moves | — |
| **`46090531443` / `46095073993` FINAL** | `6441e7d5d` (+ browser-only `b8671fd2f` in NG) batch 4 + ladders #3–#5 | **exact**: +13 rm→pass, 2 new pass; `bug1157243/empty` pass→mm = the documented ±1 load intermittent (3/3 local pass at the same code). **4891 eff / 4921**: 4760 pass + 131 rm + 30 mm | **exact**: 0 moves. 564 pass / 137 fail | see §31.0 |

Pages: dry runs `46061672559`, `46078822038` green; REAL deploy at closeout (§31.0).

**Final vs baseline, by name** (both modes identical apart from the pre-s30 NG audio rows):
- Trace: **+26 rm → pass** (gnash setProperty ×4, Object ×3, LoadVars ×3, Sound-v5, EmbeddedFontTest,
  zeroframe_definesprite, ExternalInterface-v8, html_text_img_parsing; AVM2 swf_9 goto ×3, MaskTest-3, avmplus
  bug_558863/bug_479786/e15_1_2_2, textblock_releaselines, textline_atom_index, clipDepth, pixelBounds),
  **+4 mm → effective** (gnash `action_execution_order_test11`, `_test4`, `avm1/global_proto_decls` → rm,
  `regression/avm1_nested_child_swapdepths_remove` → pass). 28 new rows, all pass (27 FP32-golden regression fixtures
  + upstream `xmldocument_tostring`, mm → pass). **0 real regressions** (1 known intermittent).
- Pixels on the 701-row intersection: **+3 / 0** (`acid-shapes` HIGH flatten; `gradients` + `morph_test1` frame1 LOW
  symmetric vertex tie). 32 bands improved, 31 worsened, every one on a landing ledger or FP32-graded (§31.2). 8 new
  comparisons, all pass.

### 31.0 Closeout facts

- FINAL no-graphics `46095073993` at `b8671fd2f` (= FINAL graphics code + browser-only ladder #5; results `4fb87dedb`): **= ledger**. 4759 pass + 131 rm = **4890 eff**; mode diffs = `audio/aac`, `avm2/audio_computespectrum` (pre-s30 NG) and `bug1157243/empty` (PASSES in NG: the intermittent).
- Branch prune: all 18 `fanout/*` blob-checked against master: every report, patch, log and fixture identical; the only differing blobs are shared code/docs that landed merged with other slots (and `w2b-lowq-text`'s `tag.c` with the y half defaulted off). Nothing archived; all pruned.
- Pages: dry runs green; REAL deploy `46098662667` at `71a763f42` (the "Deploy to GitHub Pages" step ran, success, first try).
- Browser ladder #5 `browser-pending-finalize` DONE after closeout: `b8671fd2f` (browser-only; test11 32/32, test4 26/26 = FP32 in child_probe) + report `6492fb769`. Its one CI fix is HELD on local branch `local/s30-rmc-clipaction-unload` @ `29565880b` (every-build removeMovieClip + slot onClipEvent(unload) bug; FP32 fixture `avm1_swapdepths_remove_clipevent_unload`): s31 lands and grades it.

### 31.1 Ledger

| patch | trace | pixels | notes |
|---|---:|---:|---|
| `3208fd86e` batch 0 | | 0 | acid-large FP32 LOW swap (WIN == LNX); layer_group alpha/erase re-goldened to FP32 `--screen` LOW (draw() is invalid for non-LAYER blends) |
| `3944257a4` browser-attach-child-early | | | browser-only: attach build pass under `g_build_only`; loopback "Failed to place" warning gone |
| `17bc522de` w1-exec-order | **+2 mm→pass** + 1 fixture | | per-clip onEnterFrame immediately before ITS own frame script, clips newest-first, `_root` last (`actionAQRunExecNewer`, `SWF_EXEC_ORDER_EF=0`) |
| `92f7d5e8a` browser-nested-swapdepths-remove | +1 booked fail → pass | | nested swapDepths/removeMovieClip act on the PARENT sprite's list, not the global one (all builds; also fixed a latent same-name root clobber) |
| `a18a0e033` w2-drift-smalls-land | +1 mm→pass, +1 rm→pass, +5 fixtures | | tabIndex −1/delete on every target (FP32); `<img>` with nothing after it starts no load; XMLNode vars as slot traits; hitTest layer marker + scale-aware min stroke (hittest_shapeflag 6 → 4 lines) |
| `a18a0e033` w2-array-forin-proto | +3 fixtures | | ARRAY for..in walks `__proto__` (inherited first, deepest level first) + untracked literal indices; FP32 fixture byte-identical |
| `a18a0e033` w2-native-table-land | (with forin: `global_proto_decls` mm→rm) | | generated AVM1 native-object table from the FP32 golden (`scripts/gen_avm1_native_table.py`, `SWF_NATIVE_TABLE=0`), Array/String ctor identity, singleton own toString removed |
| `a18a0e033` w2-stroke-geometry-land | +6 image fixtures | **acid-shapes fail→pass** | AVM2 + AVM1 drawing-API curves flattened at 0.01 px at HIGH (LOW keeps 0.1 px) |
| `a18a0e033` w2-rm-avm2-land | **+11 rm→pass**, +2 fixtures | | SWF ≤ 9 goto cleanup/construct rules, RemoveObject breaks a mask pair, BA `in`, avmplus pow2 parse, RE multiline `^`, FTE atoms, off-list pixelBounds ×5, clip layers never in getObjectsUnderPoint; 2 flash_fixes |
| `a18a0e033` w2-lowq-land | +2 image fixtures | **gradients, morph_test1 f1 fail→pass**; priced: acid-scale +160, style_changes_in_html +904 vs FP32 | LOW symmetric vertex tie (+1/256 px both axes, 3 exemptions), TSNAP on the local offset, field-local pen; acid-scale + overlaps swapped to FP32 LOW |
| `715a5300c` w2-native-instance | **+1 rm→pass** | | XML/XMLNode instance layout, aliased native ctors run their initialisers, hidden instance slots on native-backed classes only |
| `715a5300c` w2b-native-residues | +5 fixtures | | ASnative proto-less SWF6+, SWF5 hides SWF6+ Object.prototype methods on fn/array/clip receivers, Object ctor identity bug, BitmapData string-arg nondeterminism (string pointer read as float), per-instant DST in `date.c` |
| `715a5300c` native-table order fix | ButtonEventsTest restored | | members the SWF15 table does not list keep the NEWEST slots (enumerate first, FP32) |
| `715a5300c` w2b-lowq-text | | BeginBitmapFill 794 → 293; df2 probe budget 52 527 → 12 891 | LOW DefineFont2 whole-px advance at SWF ≥ 7 only (FP32 v5–v8 probe; SmallText irrelevant to the render); its em-1024 y gate REFUTED by FP32 → landed OFF |
| `715a5300c` w2b-stroke-timeline | | 47 toward / 3 away (priced) | timeline-shape HIGH 0.01 px flatten (`SWFRECOMP_CURVE_TOL_TWIPS` from `verify_output.py`; LOW, fonts, morphs and browser builds keep 2 tw) |
| `715a5300c` flash_fixes | | | heavy_tesselation FP32 LOW swap; global_instance_decls `mock_timezone` CEST |
| `171b302e4`, `dd2f979a5` browser-timeline-self-goto | +1 fixture | | browser timeline-sprite self-goto pass; a timeline sprite's own GotoFrame opcode applies INLINE in every build (corpus-neutral at interim #4); dead pending_remove code deleted |
| `9dc3e514a` w2-rm-avm1-gnash-land | **+13 rm→pass**, +2 fixtures | | ASnative 900/901 (fresh object per call at SWF6+), SWF5 receiver base clip, `removeMovieClip("")`, addProperty fires a watcher, borrowed XML.load/LoadVars, zero-frame header counters, SWF5 SetMember clears the native hide flag, Sound bound by path, SmallText per-glyph ceil `textWidth` |
| `cd519d658` browser-clip-event-order | | | browser-only (CI preprocess md5-identical): clip-event enterFrame exec order = CI; later-frame child init ungated |
| `b8671fd2f` browser-pending-finalize | | | browser-only: pending-finalize queue + slot unload events ported |

### 31.2 Standing verdicts that fell

- **"The layer_group LOW gap is ~80 k channels of compositing"** (s29 UNSURE): the draw() captures were invalid for
  ALPHA/ERASE; against FP32 `--screen` ours is 4 268 / 2 143 (golden 13 763 / 11 979).
- **"B20b setProperty in tellTarget (M)"**: the rows died on `ASnative(901,0)` making no clip (S). "Device-font AVM1
  family": 2 of 4 rows are AVM2. "EmbeddedFontTest = DefineFont3 advance scale": DefineFont2 SmallText per-glyph ceil.
- **"Hide `__proto__`/`__constructor__` on every instance"**: native-backed classes only. "Filter defaults are wrong":
  the aliased-construction path skipped the initialisers.
- **"`global_instance_decls` nondeterminism is an uninitialised read"**: a string pointer reinterpreted as a float.
- **"html_text_img_parsing is blocked by a platform line"**: the load count rule (nothing after the image → no load).
- **"The +2 px glyph-probe offset is a raster offset"**: EditText layout (field-local pen). **"The DF2 advance ceil is
  gated by an EditText flag"**: it is the SWF version (≥ 7). **"The pen y is per font kind"**: refuted by FP32.
- **"The residual convex stroke excess is a quad-offset model"**: Flash is WIDER than exact (half-width plateau); NO-GO.
- **"The timeline twin moves an FP32 row away"**: count only; L1 to the FP32 golden fell.
- **"`manufacturer` position is run-to-run"**: host difference (3/3 LNX agree), ACCEPTED Category 15.
- **"Unlisted members go first"** (w1-native-table order rule): Flash lists them first in for..in → stored newest.

### 31.3 Method notes (deltas vs s29)

- **A combined-batch status move no slot saw** (`global_proto_decls` mm→rm needs native-table + forin): run the headline
  rows on the STACKED tree before writing the interim ledger.
- **One unpredicted interim loss came from a sweep blind spot**: w2-native-table-land's 143-row guard did not include
  gnash `ButtonEventsTest` (a button for..in). A kill-switch A/B in a clean worktree found the owner in one pass.
- **Grade peer-dirty trees in a clean worktree**: every landing of s30 was smoke-built in `git worktree` at HEAD+patch
  (or at the local commit) with its own recompiler, so ladder edits never contaminated a verdict.
- **Peer-dirty landings**: `git apply --cached P` + `git apply P`, then diff the staged hunk of the shared file against
  the patch's hunk (exact) before committing. 0 sweeps this session.
- **Hold a code landing while a no-graphics leg is pending**: `workflow_dispatch` cannot pin a SHA.
- **Coordinator FP32 runs settled 12 slot requests the same hour** (ASnative identity, SmallText, the DF2 version edge,
  the y-pen probe, 3 native identity/residue probes, forin, native instance, 7 LOW screen captures, adv flags).
- **Known CI intermittent**: `from_shumway/as3-loader/bug1157243/empty` (±1, load-sensitive; BACKLOG). Check its CI
  history before chasing it.

### 31.4 Left on the board (session 31)

**Trace**
- 131 rm rows (priced buckets, register §1a). Cheapest named: `Function-v5` (SWF5 `new` sets no `__constructor__`, S,
  + B6 visibility M); array-v5..v8 B20a; Inheritance B17 (M–L); displaylist_depths ranges; button duplication;
  ASnative id table beyond 900/901 (generator, L).
- `for (k in Object)` lists `__proto__,constructor` (FP32: nothing; DONT_ENUM on `_global.Object`'s own slots, S).
- FP32 version value-gating (members present but `undefined` below their SWF version, M–L).
- L1′ AVM2 loader timing (HELD: needs a gradeable FP32 capture).
**Pixels**
- `style_changes_in_html` field 5 world-y (+904 vs FP32): the switch is not font kind / HTML / zones.
- LOW glyph chord rule (recompiler, M), the morph_test1 xtrace glyph residue after the 3rd glyph.
- `acid-scale` (+160 vs FP32), `scroll_rect_scaled`, `acid-small` (timeline flatten, priced).
**Browser ladder**: the held branch LANDED 2026-11-28 as `3dfab1277` (graded = ledger: G `46111106971`, NG `46119474607`; +1 new regression pass, 0 other moves). Next: the browser PlaceObject2/Ratio REPLACE-preservation and SetInstanceName name-change ports (fixture first).

### 31.5 Where session 31+ reports go (repo cleanup S1, 2026-11-28)

Decision D3 (`repo-cleanup-plan.md`): fan-out reports, briefs, ledgers and oracle captures go to the public history
repo `PeerInfinity/SWFRecomp-CC-history` (checkout `~/CC/SWFRecomp-CC-history`), at
`SWFRecompDocs/plans/sessionN-fanout-reports/`. Every s7–s30 session dir already lives there at the same path;
citations read `SWFRecomp-CC-history:<path>`. The main repo keeps this arc, the playbook, `PROJECT_STATE.md` and
`NO_GO_REGISTER.md`. Coordinator tools live at `tools/coord/` (do not copy them into the session dir); start the
coordinator brief from `tools/coord/COORDINATOR_BRIEF_TEMPLATE.md` and the worker headers from `tools/coord/templates/`.
Workers still deliver on `fanout/<slug>` in the main repo (the only repo a cloud session pushes); the coordinator lands
code with `land_branch.sh` and archives the report with `archive_branch.sh` (playbook §5a).

## 32. Session 31 (2026-12-23 → 24) — dual-axis fan-out #23, CLOUD-FIRST, FLASH OVER RUFFLE: trace passes 4,802 → 5,064 (rows 5,200 → 5,294; not passing 398 → 230), pixels 578 → 621 pass (150 → 129 failing), flash_fixes 98 → 104, one priced trace loss (a Flash Player 9 row)

Commits `48f6ca597..4ac92a155` on master. 13 wave-1 slots (4 of them diagnosis), 8 wave-2, and 10 wave-3 tasks run in 4 cloud sessions (a finished session got its next
slice by message). All cloud, Opus. Five local one-task sessions on the browser ladder. The N ladder stayed PARKED and the N procgen arc CANCELLED.
Every report, patch, ledger and Flash capture is under `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/`; the slot table and the grading runs are in its
`AGENT_LAUNCH_ORDER.md`, the per-run ledgers in `interim{1..9}-expected-ledger.md`. Four coordinators ran it in turn (handoff after 2 compactions).

**Baseline read fresh:** graphics `51429328803` at `48f6ca597` (results `3bd8d56c4`), after moving `~/CC/ruffle` by 446 commits (155 new test directories, 35 changed). That drift
is why the session started from 188 failing rows and not from the 30 of s30: 117 rows were new to master, 74 of them failing.

**Grading runs:** every run matched its ledger by name (interim 3 after a correction written before the run finished).

| run | code | trace pass / rm / failing | pixels pass / fail |
|---|---|---|---|
| `51429328803` baseline | `48f6ca597` | 4,802 / 210 / 188 | 578 / 150 |
| `51449751016` interim 1 | `12953aa24` | 4,846 / 195 / 169 | 578 / 150 |
| `51462133614`, NG `51462153452` interim 2 | `0d4c9e000` | 4,908 / 188 / 115 | 583 / 145 |
| `51467922548`, NG `51467926570` interim 3 | `a6c2271e3` | 4,946 / 175 / 93 | not run |
| `51485879085`, NG `51485882638` interim 4 | `662097b28` | 4,985 / 152 / 84 | 583 / 145 |
| `51508563979` interim 5 | `28748fbfa` | 5,004 / 147 / 84 | 585 / 144 |
| `51522882586` interim 6 | `4335a51eb` | 5,031 / 147 / 84 | 587 / 144 |
| `51544458697` interim 7 | `da3470847` | 5,057 / 147 / 83 | 601 / 143 |
| `51555239207`, NG `51555266484` interim 8 | `d1d5ee7ae` | 5,059 / 147 / 83 | 616 / 130 |
| `51580925053`, NG `51580929727` **interim 9 = FINAL** | `4ac92a155` | **5,064 / 147 / 83** | **621 / 129** |

Of the 230 rows that do not pass, 136 are `__fpN` and similar variant rows (they record older players; the runtime has no player-version knob, `variant-grading.md`). Among
the bare rows 18 fail and 76 are `ruffle_matched`.

### 32.0 Closeout facts

- **FINAL = interim 9**, code `4ac92a155`: graphics `51580925053` (results `a8e8fc22b`), no-graphics `51580929727` (results `5dbd369de`: 5,062 pass / 147 rm / 85 failing). Both match the
  ledger by name: 5 new fixtures pass, no existing row moves. The two modes differ only in `audio/aac` and `avm2/audio_computespectrum`. Images: `avm2/displayobject_mask` to pass, 4 new images
  pass, 0 lost; 29 failing images closer, 3 farther by 3 to 8 colour channels (as priced).
- **Pages:** the real deploy `51580933666` from `4ac92a155`; its Deploy step ran.
- **Browser smokes** on `363f5cc96` (the later LOW curve change is compiled out of browser builds): N prints its 984 lines unchanged; Doodle Jump and Snake play and restart; the rewind,
  stroke, bitmap and MovieClipLoader fixtures match their goldens. The pause after PLAY in Doodle Jump is an effect of software rendering: on a real GPU the longest gap is about 70 ms, as in the November build.
- **flash_fixes:** 104 entries, all applied. **Branches:** the 25 `fanout/*` branches were archived in the history repo before they were pruned.

### 32.1 Ledger

| commit (slot) | what moved |
|---|---|
| `f5e4b8a4d` | three flash_fixes retired: Ruffle now ships FP32 HIGH goldens for those rows |
| `605273830` w1-shared-objects, `7c112fedd` w1-net-fileref | `[shared_objects]` in `test.toml` (23 tests), named subtests, `allow_networking` for AVM1, FileReference downloads: 19 rows |
| `12953aa24` w1-rm-avm1-gnash | 12 rm rows: SWF 5 visibility, array rules, super depth, buttons, frame paths |
| `fe43a6f76` w1-avm2-transform | 16.16 display transforms: 6 rows, `matrix_accuracy_test1` among them |
| `11a722ade` w1-fonts-embed | embedded fonts matched by FontInfo style: 2 rows |
| `99162544a` w1-exec-order | removed clips free their depth at once; onLoad, onUnload and goto replays in Flash's order: 13 rows. Priced loss: `action_execution_order_test__fp9` |
| `da30de592` w1-bitmap-filters | filter rects, merge, compare, paletteMap, solid fill: 13 rows, 2 images |
| `3c688e8a5` w1-lowq-pixels | transparent colour matrices, far translations, stroke corners, LOW text: 3 images |
| `0d4c9e000` w1-avm1-amf0 | one AMF0 codec for LocalConnection, NetConnection and SharedObject: 28 rows |
| `da5017eeb` w1-avm2-lifecycle | SWF 9 gotos, loaded images, signed `.swz`: 16 rows |
| `dcdf7534c` w1-avm2-classes | enum strings, Date parsing, RegExp anchors, XMLList put: 13 rows (and 5 lost for one interim, repaired by `716d0d201`) |
| `a6c2271e3` w1-avm1-lazy-proto | native members join a prototype when its class is first used: 10 rows |
| `c912f2536` w2-avm1-rows | jumps out of a DoAction body, levels, masks, transforms, stroke hits: 11 rows |
| `716d0d201` w2-avm2-core, `37c72eed3` w2-avm1-text, `98b040a6f` w2-avm2-text | 9, 3 and 4 rows |
| `d9e2d5856` w2-init-action-order | init actions at their tag's place in the queue: 5 rows |
| `662097b28` w2-high-sample-bias | HIGH vertices on Flash's quarter-pixel grid: 108 comparisons move, 87 closer; an open fill keeps its line styles |
| `095d1db62` w2-avm2-display | perlin noise, triangle bounds, thick-stroke hits, rotationZ: 5 rows |
| `28748fbfa` w2-version-gating-land, `301c80c61` | AVM1 native members hidden below their SWF version: 12 fixtures |
| `6c04945a8`, `06a6f0c45`, `da3470847` (3 display slices) | pen rounding, holes in thick outlines, `pixelDissolve` order, 3D perspective, and queries on turned objects |
| `014ae219a` w3-oracle-followups | SWF 5 strings as bytes, AVM2 text edits, inherited onConstruct, rewinds: 21 fixtures |
| `250ef9a68` w3-minified-bitmaps, `19bf231ed` w3-bitmap-objects | one Flash bitmap sampler for fills and AVM2 Bitmap objects: `acid-large`, `BeginBitmapFill` |
| `132f9da2a` coordinator | empty `restrict`, `delete` on a text field's built-in members |
| `25c40b654` w3-low-residues | LOW shapes rasterised from their paths, row by row: 12 images |
| browser ladder: `9c67478dc`, `a9b5c1748`, `f4720425d`, `95b8dc072`, `c837f7c86`; native halves `878a06fc1`, `c98bbca66`, `6f5746cb6` | REPLACE keeps the clip, renames, onLoad and nested onUnload, root loop wrap, text-field methods, event callbacks. The gate inventory was triaged (`c91f7a433`) |
| `95cf7c04b` w3-attach-bitmap | AVM1 `attachBitmap` uses the same sampler and snaps to Flash's pixel grid (whole px at LOW, 1/4 px at HIGH); its edges are not antialiased at HIGH: 2 fixtures |
| `963ffaea2` browser-loaded-movies | loaded movies, MovieClipLoader events and `call()` in the browser (browser only) |
| `363f5cc96` browser-loaded-movies | `onEnterFrame` on every tick for attached clips whose playhead does not move, all builds: 1 fixture |
| `4ac92a155` w3-low-curves | LOW curves walked row by row, round joins as curves: `displayobject_mask`, 2 fixtures |

### 32.2 Standing verdicts that fell

The list is in `NO_GO_REGISTER.md` §2 "Overturned in s31". The ones worth remembering as a pattern:

- **A golden can be Flash and still be the wrong reference.** `acid-bitmap-fill` is a LOW recording graded at HIGH, so a sampler fitted to it was wrong at HIGH; the patch was held and
  redone. Four gnash goldens are recordings cut at a fixed time: the movie was right and the tick count was not.
- **Two slot claims fitted to one capture were refuted by the next capture** ("pen coordinates do not round", "HIGH has a 1/16 px bias").

### 32.3 Method notes (deltas vs s30)

- **Following up in the same cloud session** worked: ten wave-3 tasks went to four sessions by message. The later slices started with the build, the corpus and the model already in place.
  A follow-up has no delivery receipt: watch the branch for the second report (`watch_second.sh` in the session directory).
- **Capture before fitting.** The oracle requests of waves 1 and 2 were answered between waves and written down as question / Flash / ours / action (`w2-local-oracles/VERDICTS.md`).
  Wave 3 was then mostly briefed from that table.
- **Price a loss against a Flash capture, not against the golden.** For the LOW rasteriser, 30 failing rows moved away from their expected image. The eight without a Flash picture were
  captured, and only two rows really move away from Flash (`acid-filter`, `filters/color_matrix`); the next slice won `color_matrix` back (27 px to 1).
- **The render canary list has blind spots:** `describeType` output (5 rows lost for one interim) was in neither the slot's gate nor the coordinator's headline rows.
- `gcc -E` with a missing include path hashes an almost empty file: read its stderr before you trust a "preprocessed output is identical" proof.
- `land_branch.sh` now lands every file a branch changed (`2ee94059c`); it used to know three directories.

### 32.4 Left on the board (session 32)

**Trace**
- The 15 gnash `TextField-v6..v8` rows (all `ruffle_matched`, 9 to 13 lines each, about 6 causes; table in `w3-local-oracles/textfield-delete/README.md`). Best value on the axis.
- Six of 17 `turned_container` lines (3D containers); text on turned fields; `cubic_split` and `curve_split` pictures are captured but not analysed.
- AVM1 pen rounding and whole-pixel rounding in `hitTest`; buttons in a rewind. FP32 has to be asked first.
- Not funded: the secondary `_global` stubs, functions as `__proto__`, `simplebutton_childevents_script_order` (register §1a).
**Pixels**
- LOW: round caps on legs that are not at a multiple of 45 degrees (needs one capture: a cap every 7.5 degrees); flat curve starts 3 to 8 px high (the rule for rows 1 to 3 is fitted); curves that turn back in y
  (rounding chosen on one held-out row); thin strokes still use the old chord counts. Three oracle requests in `w3-low-curves-report.md`.
- Bitmaps: the outline of turned `attachBitmap` clips at HIGH, the first column and row of shrunk smoothed bitmaps, and the black edge pixels Flash paints when an unsmoothed edge falls on a pixel centre.
  Not captured yet: a `loadMovie` image at 40 % and 150 %, a 1:1 `attachBitmap` at x.4, a turned AVM2 `Bitmap`. A bitmap shrunk 2x or more rebuilds its mips on every draw (about 0.5 ms per 512 x 512 draw on a real GPU, playbook §30): cache them until the `BitmapData` changes.
- flash_fixes candidates: `acid-blend` and `acid-color-0` (their goldens are not Flash at LOW). FP32 LOW captures of eight such rows are in `w3-local-oracles/low-residues/`.
**Fixtures: DONE 2026-12-24.** 64 `regression/` SWFs in 54 tests packed their stage RECT wrongly (it decoded to -38.4 x 400) and drew nothing in the browser. They are now 200 x 200, the size
  the generators' comments gave; no trace moved except the child's byte count in `avm1_mcl_holder_totalframes` (Flash 32 capture). Generators must use `stage_rect` (`regression/README.md`).
**Browser ladder:** `string_paths_other` (resolver gates in `resolveSlashPathToMCImpl`, `actionGetVariableImpl`, `actionSetVariable`); children dropped by a looping sprite get no unload
  (`action_execution_order_test12`); `unload_movie_removed_clip_targets` (cause unknown). Inventory: 371 sites, 20 `OPEN`, 18 unprobed.
**Open oracle requests:** listed in `w2-local-oracles/VERDICTS.md`, and per report. Mouse-driven ones cannot run here.

## 33. Session 32 (2026-12-24) — dual-axis fan-out #24, CLOUD-FIRST, FLASH OVER RUFFLE: trace passes 5,064 → 5,237 (rows 5,294 → 5,397; not passing 230 → 160), pixels 621 → 711 pass (129 → 71 failing), flash_fixes 104 → 188

Commits `ac7398fb4..d69e2afb5` on master. Four waves of cloud slots, all Opus, and local browser-ladder sessions. The N ladder stayed PARKED and the N procgen arc CANCELLED.
Every report, patch, capture and per-run row list is under `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/`; the expected and measured moves per landing are in its `INTERIM_1_LEDGER.md`.
Five coordinators ran it in turn (handoff after 2 compactions).

| run | code | trace pass / rm / failing | pixels pass / fail |
|---|---|---|---|
| `51635935908` baseline | s31 final code | 5,064 / 147 / 83 | 621 / 129 (`51580925053`) |
| `51656490938` interim 1 | `6d130077c` | incomplete: two shards ran out of time | not graded |
| `51676468519`, NG `51676479877` interim 2 | `b2dad8083` | 5,148 / 97 / 81 | 640 / 110 |
| `51687788704`, NG `51687791066` interim 3 | `ac363c83e` | 5,173 / 93 / 79 | 649 / 106 |
| `51704416806`, NG `51704419591` interim 4 | `2ef4a2be8` | 5,199 / 89 / 76 | 672 / 88 |
| `51723905727`, NG `51723920972` interim 5 | `c7f739174` | 5,233 / 86 / 77 | 707 / 75 |
| `51735087421`, NG `51735102746` **FINAL** | `d69e2afb5` | **5,237 / 86 / 74** | **711 / 71** |

### 33.0 Closeout facts

- **FINAL**, code `d69e2afb5`: graphics `51735087421` (results `533cd79d3`), no-graphics `51735102746` (results `9b505799c`: 5,235 pass / 86 rm / 76 failing; it differs only in `audio/aac` and `avm2/audio_computespectrum`). The trace axis matches the ledger by name; no row that passed at the end of s31 fails except the
  priced `PrototypeEventListeners__fp10` (it records Flash 10). Pictures: 711, one fewer than predicted, because `regression/avm2_turned_vary_low` had a second budget (511 channels against 510, raised after the run). Lost against s31: one channel of `acid-blend-2` `output.10`.
- **Not passing:** 160 rows. 133 are per-version variants; 27 are bare rows (9 fail, 18 `ruffle_matched`).
- **Pages:** real deploy `51735118335` from `d69e2afb5`; its Deploy step and the bundle smoke ran. The deploy before it failed: the in-browser build did not link (`ee96c43f1`).
- **flash_fixes:** 188 entries, all applied. **Branches:** 35 `fanout/*`, archived in the history repo (0 NEW, 0 CHANGED for each) and pruned.

### 33.1 Ledger

One line per landing. The expected and measured row moves are in the history repo's ledger.

| commits | what changed |
|---|---|
| `9a7b3b751`, `ff5d1ff5c`, `b91f8341e` | device text and embedded text laid out in whole pixels, imported fonts, AVM1 text fields: the 15 gnash `TextField` rows of the s31 board were six causes, six rows pass |
| `b2dad8083`, `345a831b3` | both `_global` objects and natively made instances have Flash's members, order and flags: `global_proto_decls`, `global_instance_decls` |
| `a3b285c0c`, `0f231fa4c`, `069b39ee3`, `f38c3df54`, `5af53178a` | target paths, SWF 4 scales, string targets, method scope, the primitive warning |
| `a52a823fe`, `e2d395c6f`, `966510082` | key and mouse handler order, picking by shape, button hit records, dragging |
| `7cc335fb4`, `3b6a705a8`, `e3150f545`, `003ff26fd` | loader events on Flash's schedule, AVM1 movies inside AVM2 movies |
| `e25750134`, `f3d6f56b4`, `7377bf3f3` | Date casts and summer time, repeated loads, NetStream seeks and stream events |
| `f774a5165`, `995cf1ef5` | typed nulls, string identity, weak dictionaries, 64-bit sorting |
| `8779dea5e`, `78f2c0adc`, `ac363c83e`, `82cd3e5ae`, `9b2d778ed`, `f6640a96d`, `33967d549` | LOW: caps, joins, curves, hairlines, text, tied edges, layer blends, `BitmapData.draw` |
| `b1cb496b7`, `3385d5134`, `15206ab56` | turned (3D) objects through a flat bitmap, with filters, masks and blends |
| `2e76e750f`, `cb009077e` | bitmap edges and loaded images; Flash's gradient ramp, corner sample and rounding |
| `37efbe90c`, `9f8562f4c`, `db0d40d2e`, `d69e2afb5` | display filters in Flash's integer arithmetic, limited to the filtered object |
| `ed3b45eab` | HIGH: fills and strokes with 16 samples on a 4 x 4 grid; cached objects cut as in their own surface |
| `66ee80c7f`, `9dd1e8446`, `6815e5e9d` | runtime files compiled once instead of per test; a mouse move linear in the clip count |
| `4881b9bb2`, `e59feaf2a` | browser: paths and variables, unload of looped children, dragging, clicks in one-frame movies |
| `62e00abbc`, `6d130077c`, `65b1b15ef`, `7201a51d1`, `c7f739174` | goldens and test settings from FP32 captures, some by the maintainer's ruling |

### 33.2 Standing verdicts that fell

The list is in `NO_GO_REGISTER.md` §2 "Overturned in s32". The pattern: **a cost verdict prices a model, and the model can be wrong.**
Flash-exact HIGH antialiasing was measured NO-GO in s29 with 16 samples, but with exact crossings in x; on Flash's own grid (4 x 4, cut to a whole level) the same rows are exact.
`avm1_color` was NO-GO on cost ("needs a surface per cached clip"); cutting the alpha at the draw does it. Before you cite one, check which model it priced.

### 33.3 Method notes (deltas vs s31)

- **A define that differs per test ruins the compile cache.** `SWF_ONDISK_SIZE` in `action.c` made two shards time out. Defines go only to the files that name them now (`6815e5e9d`).
- **Two correct slots can break each other without a text conflict:** a struct that grew and was read elsewhere as `int[4]`, and an early return in one patch that skipped the measuring another had added. Run each slot's headline rows on the merged tree.
- **A row whose golden is our own old output reports a gain as a loss** (`avm2_timeline_gradients`, `avm2_graphics_runtime`). Capture Flash before calling it a regression.
- **A slot can deliver twice.** `w2-filters` pushed a second patch (two more passes) after its first had landed, and the watcher reports each slot once. The prune check found it.
  Before the final grading, run `archive_branch.sh -n` on every branch, and read the first lines of each report that prints CHANGED.
- **Fit a rounding rule on a probe, not on the rows that fail.** Two pixels suggested 16 bits for the gradient walk, an older fit 18; a probe with 1,612 ties gave 19 with another start rule, at once.
- **Deploy Pages before the last day of a session.** The in-browser build had stopped linking (`ee96c43f1`), and no CI job that runs per change builds that host.
- **The oracle replays the mouse** (`35b262efc`, Linux) and answers file dialogs with Escape.
- **`run_image.py` does not bring child movies along;** `direct_shot.py` plays a movie in place.
- A result checker that reads a table by row name must stop at the first table: the README check broke on the first day our own suite had a failing row (`2058e7b81`).

### 33.4 Left on the board (session 33)

**Trace**
- The gnash `argstest`, `Stage` and variant rows, and the other `ruffle_matched` rows with Flash goldens: register §1a.
- `gotoAndStop(1)` from `_root.onEnterFrame` in a main movie: Flash stays on frame 1, ours goes to frame 2 (capture `child_goto_alone`).

**Pixels**
- HIGH: text on the 4 x 4 grid (moved rows away from Flash, cause unknown); the edges of masks (`acid-mask`); **fills of loaded movies are not scanned** (`regression/avm2_parent_child_render`, about 900 channels); thick round curves.
- A filter on the mask of a turned object (`regression/avm2_turned_vary_*`, cell 35).
- `visual/filters/color_matrix`: one green of 7.58 is 7 in Flash and 8 in ours.
- AVM1 clips on the root are never cropped by `scrollRect` (`lowq_scrollrect_crop`: 496 px in 12 turned cells).
- Exact ties of **turned** linear gradients: AVM1 (`bd1_gradient_flush`, 18 bits) and AVM2 (`grad_linear_t`, 19 bits) use different rules, and only the first passes `GradientFillTest`. Needs a probe with turned boxes.
- `BitmapData.draw` of translucent gradients, up to 3 levels off. The rule for a translucent `Bitmap` (`w4-filter-rows-report.md` §7).

**Speed**
- The HIGH scan costs 14 to 26 ms of CPU per frame for 300 moving shapes, so real-time builds do not have it. Fewer vertices per shape is the lead.
- The frame loop is still quadratic in the clip count (`w3-speed-report.md`). The mip levels of a shrunk bitmap have not been timed on a real GPU.

**Browser ladder:** clicks in loaded movies, and the gates `dlr_rebase_queue_cb` / `dlr_scrub_queue_cb` in `tag.c`.
**Captures not used yet:** `low_turned_bitmap`, `low_wide_joins`, `shape_test_v6`. **Undecided:** whether to ask Ruffle about `avm1_hitarea_claim`; the local branch `local/s32-drag-pick-up-again`.

## 34. Session 33 (2026-12-24 → 26) — dual-axis fan-out #25, CLOUD-FIRST, FLASH OVER RUFFLE, pictures and speed: trace passes 5,237 → 5,421 (rows 5,397 → 5,577; not passing 160 → 156), pixels 711 → 870 pass (71 → 41 failing), flash_fixes 188 → 213

Commits `22ac52ed8..ecd4d7731` on master. Seven waves of cloud slots, all Opus. The N ladder stayed PARKED and the N procgen arc CANCELLED.
Every report, patch, capture and per-run row list is under `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/`; the expected and measured moves per landing are in its `LEDGER.md`.
Six coordinators ran it in turn.

| run | code | trace pass / rm / failing | pixels pass / fail |
|---|---|---|---|
| `51735087421`, NG `51735102746` baseline | `d69e2afb5` | 5,237 / 86 / 74 | 711 / 71 |
| `51757031786` to `51799063774` interims 1 to 6 | `e30d52b7d` to `97eb01fd0` | 5,273 / 85 / 76 at #6 | see the ledger |
| `51812075615`, NG `51812078560` interim 7 | `fb8712707` | 5,304 / 85 / 80 | 758 / 55 |
| `51822222287`, NG `51822225276` interim 8 | `3974aed13` | 5,318 / 81 / 79 | 786 / 44 |
| `51829416395`, NG `51829419096` interim 9 | `8db0a63b1` | 5,341 / 81 / 75 | 815 / 44 |
| `51842389556`, NG `51842392029` interim 10 | `7273812f6` | 5,356 / 82 / 78 | 832 / 41 |
| `51851584261`, NG `51851593952` interim 11 | `0d31a7b94` | 5,377 / 81 / 77 | 844 / 41 |
| `51858307825`, NG `51858310602` interim 12 | `e9ecbed1f` | 5,391 / 81 / 76 | 854 / 41 |
| `51867332619`, NG `51867335084` interim 13 | `a9af2899b` | 5,413 / 81 / 75 | 865 / 41 |
| `51879825415`, NG `51879827536` **FINAL** | `ecd4d7731` | **5,421 / 81 / 75** | **870 / 41** |

### 34.0 Closeout facts

- **Trace against s32's final run:** 184 more passes on 180 more rows; no-graphics 5,419 / 81 / 77. No row of s32's final run went from pass to anything else. The 23 bare rows that do not pass are in register §1a or `ruffle-tests/policy/`.
- **Pictures:** 159 more pass and 30 fewer fail, of 920 (9 ignored). None that passed in s32's final run fails now.
- **Final tree:** the runs graded `ecd4d7731`. `00c980ae7` came after them; it changes only the in-browser recompiler's page (`DYNAMIC_HOST`), which no graded build compiles.
- **Two faults on the public page, found while checking the last landing and both repaired:** a button's methods ran twice in every browser build (`3f9465ffd`), and on the recompiler page no button or clip reacted to the mouse at all (`00c980ae7`, since May).
- 43 `fanout/*` branches archived and deleted (tips: `deleted-branches.txt` in the session's directory of the history repo).

### 34.1 Ledger

One line per group of landings; the history repo's ledger has a row for each of them.

| commits | what changed |
|---|---|
| `60b0a690e`, `ce8346f2b`, `71ee370c3`, `0dfb5f230`, `40b8be441` | HIGH: shapes of loaded movies, morphs and their bitmap lines are scanned as the parent's shapes are |
| `3a8fbcfd0`, `e89027e44`, `abcd77ed4`, `127386131` | thick curves, round joins and caps, turned strokes, strokes in a scaled window, field borders |
| `a921213d9`, `851fc30fc`, `6cd9c8de8`, `8db0a63b1` | mask edges by their 16 sub-pixels, a pixel summed once for the scene, cff text with its contrast curves |
| `53fc8a94a`, `86167da26`, `5a43aa968`, `113df143b`, `fb8712707` | linear, radial and focal gradients walked as Flash walks them; a matrix for every gradient |
| `b016b71bd`, `7bd84834b`, `3bb72c77c`, `fb8712707` | translucent paint, blends and translucent bitmaps in Flash's whole levels |
| `a02a2584e`, `cfe44c85a`, `3646b3cf2`, `39b361707`, `2e1562aea`, `3592fb1c4` | text at HIGH on Flash's grid, text into a `BitmapData`, "advanced" text with its alignment zones, text as a mask |
| `62f86f0c2`, `c373b97fa` | device text with FreeType where a test asks for it; DefineFont4 |
| `62c45e3ef`, `046472452` | Stage3D on the GPU: AGAL to WGSL, mip levels, disposal |
| `3f66c6930`, `2d8a37495` | edges by the SWF version of the ROOT movie: fixed point up to 12, float from 13 |
| `2ed752dc9`, `d10ed48d9`, `3d0c42eaa`, `e6654c691` | `scrollRect` on the root and in `draw`, cached clips as bitmaps of their own, background, blend mode, mask and filters of clips made by scripts |
| `b45faa5e3`, `7fc871139`, `905936003`, `d9da8209b`, `6167daff9`, `d9f4da8b2`, `43ac468ba`, `874af0674` | AVM1 gotos, target paths and the timeline of loaded movies |
| `234836988`, `b21b3133c`, `bed2a2e4e`, `3f9465ffd` | AVM1 loads, mouse events and hit tests in Flash's order; text fields bound to variables |
| `5c11161ae`, `3b98f0ce9` | E4X names, namespaces and enumeration |
| `acd6e697e`, `4568598b5`, `df075de6c`, `d0f9ae27c`, `e56e29afd` | the frame loop, clip tables and property deletion linear in the clip count; display lists freed |
| `241729ad5`, `dc42ae19b`, `d0c6c6be5`, `b0b826f6c` | GPU uploads of changed blocks only, cheaper AVM2 operations, the HIGH scan in the fragment shader, in bands |
| `d457425b5`, `95c0fdc5b` | browser builds hold both ways of drawing edges, "Fast / Accurate" on the page, accurate by default (⚖ the maintainer 2026-12-25); the vertex buffer grows |
| `20a9d325c`, `2596f6627` | goldens and test settings from FP32 captures, some by the maintainer's rulings |

### 34.2 Standing verdicts that fell

- **"Real-time builds cannot have Flash's edges"** (s32: 14 to 26 ms per frame). With the scan in the fragment shader (300 moving shapes: 9.3 to 2.2 ms of CPU, the slot's measurement), N, Snake and Doodle Jump lose no frames on a real GPU, and accurate is the browser's default.
- **"Text at HIGH on the 4 x 4 grid moves rows away from Flash, cause unknown"**: glyphs, their pens and the text origin round to a quarter pixel, and paint is cut to a whole level over the stage colour. Plain text over the stage colour is exact (`a02a2584e`).
- **"The edge rule is one rule"**: it depends on the version of the root movie. A golden taken through a wrapper movie has the wrapper's version (`ruffle-tests/wrapper_goldens.txt`).
- **`from_shumway/acid/acid-text-4`** needs "advanced" text with alignment zones: 34,959 to 1,605 wrong channels.

### 34.3 Method notes (deltas vs s32)

- **Ask Flash at every version, not at two.** A slot put the change of edges at version 12 from two probes; one movie recorded as root at versions 5 to 15 showed 13.
- **"Pass" is not "exact".** A picture test passes inside its budget. Read the count before calling a build exact; a coordinator sent a slot after 120 px that the graded build had too.
- **Capture the slot's open questions before the landing goes public.** `b21b3133c` left some fields empty; the capture that showed it came minutes after the landing was prepared, and the fault was on the Pages site for half an hour.
- **The harness draws a frame again for its picture.** Whatever happens only the first time (a buffer that grows) is not in the graded picture; force it on every frame (`-DDYN_VTX_REGROW`).
- **A browser arm needs a browser.** `swf.c`'s live input path compiles in no graded build. `replay_probe.py` (history repo, `coord-scripts/`) plays a test's `input.json` in Chrome with real mouse events and compares the trace with `output.txt`: it found a button's methods running twice, live on the public page.
- **Launch cloud slots one after another:** three at once raced on `git fetch`.
- **Play the public page like a visitor.** Every check of it so far compared traces of movies that run by themselves; the first one that moved the mouse found dead buttons.
- **A quiet window for real-GPU timing** is agreed with the box's scheduler: ask, wait for START, send END.

### 34.4 Left on the board (session 34)

**Trace**
- The rows of register §1a; `avm2_gradient_focal_steps` (1 of 81,920 pixels, ours).
- `SetVariable` with the name `this.v` or `:v` sets nothing in Flash; in SWF 6 a clip called `number` or `object` is hidden by the global class (`w7-field-variables-report.md`).
- Mouse, not captured: two overlapping buttons that both have methods; `enabled = false` on a clip with clip events or `trackAsMenu`.

**Pixels**
- "Advanced" text: near ties in "pixel" fields (one picture per glyph pair at 1/20 px pen steps would settle it); the ramp of `duplicate_font` (try the font renamed); fonts with the same outlines share zones in Flash.
- Curve steps of circles: 20 px per circle one sub-pixel too wide (`avm1_mask_edges_high`); 768 roundings tried.
- `hqs_cxform_alpha`; a nested clip with a blend mode loses its crop; blur alone; root pictures for the 11 rows of `wrapper_goldens.txt`.
- An object at x.45 px at LOW rounds up in a direct capture and down through `draw`.
- Fields without "use outlines" when `embedFonts` is false: Flash uses the machine's font (NO-GO, priced; reopen when a graded picture has one).

**Browser**
- "Accurate" leaves out `HIGH_SCENE` and `EXACT_BLEND`: 69 of 437 pictures have more pixels off than the graded build.
- A button's actions run when the frame is drawn, not at the mouse event as in graded builds (`tagShowFrame`, `swf.c`), so `rollOut` of a button comes after `rollOver` of a clip. Moving them to the event is the clean fix; it changes when actions run in every game, so test the games with it.
- The mouse is off by the width of the canvas's border (1 px on the recompiler page): `compute_canvas_mouse_pos` in `render_webgpu.c` should take off `clientLeft` and `clientTop`.
- The recompiler page has no switch on it (`?edges=` works); it would have to keep the dropped SWF over the reload.

## 35. Session 34 (2026-12-25 → 26) — dual-axis fan-out #26, CLOUD-FIRST, FLASH OVER RUFFLE, small: trace passes 5,421 → 5,525 (rows 5,577 → 5,681; not passing 156 → 156), pixels 870 → 955 pass (41 → 40 failing), flash_fixes 213 → 216

Commits `0a73f053a..a5ba2aa05` on master. Three waves, 16 of at most 20 cloud slots, all Opus (⚖ the maintainer 2026-12-26: "smaller"). The N ladder stayed PARKED and the N procgen arc CANCELLED.
Every report, patch, capture and per-run row list is under `SWFRecomp-CC-history:SWFRecompDocs/plans/session34-fanout-reports/`; the expected and measured moves per landing are in its `LEDGER.md`.
Three coordinators ran it in turn.

| run | code | trace pass / rm / failing | pixels pass / fail |
|---|---|---|---|
| `51879825415`, NG `51879827536` baseline (s33's final) | `ecd4d7731` | 5,421 / 81 / 75 | 870 / 41 |
| `51911466002` interim 1 | `6b6307ab5` | 5,474 / 81 / 75 | 904 / 40 |
| `51924604213` interim 2 | `38475b7f0` | 5,498 / 81 / 75 | 928 / 40 |
| `51937965572` NG, landings 13 to 16 | `519b70dc5` | 5,523 / 81 / 77 | - |
| **`51947942400` FINAL** | `a5ba2aa05` | **5,525 / 81 / 75** | **955 / 40** |
| **`51947957017` FINAL, NG** | `a5ba2aa05` | **5,523 / 81 / 77** | - |

(The graphics run of landings 13 to 16, `51937963465`, lost a runner and was cancelled; the final run grades them.)

### 35.0 Closeout facts

- Trace, by name against s33's final: **104 new rows, all pass; no other row moves**, in either mode. All of s34's trace gains are fixtures of behaviour that had no row (names with a path, the mouse on buttons, taken ids).
- Pixels, by name: `acid-text` 18,954 wrong channels → 0 and passes; 84 new pictures pass; none goes from pass to fail. Of the pictures that were there before, 35 are closer and 4 further: `away3d_advanced_shallow_water_demo` (3,612 → 3,682) and `acid-text-6` frame 5 (276 → 360), both failing before; `avm1_turned_widths_high` (255 → 258) and `lowq_static_text` (2,271 → 2,277), inside their limits.
- flash_fixes 213 → 216. No tolerance was raised; the limit of `avm1_child_places_low` went down to its count.
- The browser changes have no graded row. Five games (N, Snake, Doodle Jump, Tetris, Seedling) were played on a real GPU after landings 13 to 16, N again after the last one, and N was timed (`gpu-timing-2026-12-25/README.md`, three windows). Live since Pages deploy `51948041380`.

### 35.1 Ledger

| commits | what changed |
|---|---|
| `0a73f053a`, `70ac28bc0` | five fixtures graded against a picture with the movie as the root; three `acid` pictures replaced by Flash's |
| `w1-curve-steps` | curves up to root version 12 stepped by Flash's fixed-point differences: circles and masks exact |
| `w1-mouse-rest` | AVM1 buttons that overlap, `enabled = false`, menus switched off |
| `w1-font-ramp`, `w1-text-ties` | "advanced" text: 43 font names have ramps of their own; where a glyph goes to the next pixel; fonts with equal outlines share zones |
| `w1-avm1-names` | AVM1 names with a path (`this.v`, `:v`), clips named like a global class |
| `w1-pixel-small`, `w2-group-alpha` | nested clips with a blend mode keep their crop; a filter starts a new sum; ALPHA and ERASE children as one group |
| `9255b79e7` | static text and fields take the colours their transforms give them; a DefineText with several colours |
| `63a572fcf` | clips made by scripts painted inside their holder's group; blend mode and filters of button records |
| `519b70dc5` | text cut where Flash cuts it; the first definition of an id counts |
| `8bffd1d6b`, `38475b7f0`, `02e6539d7`, `e2cfdb219` | browser input: the canvas's border, the wheel, a release outside the canvas, touch, handler look-up without a walk, and a button's actions at the mouse event (⚖ the maintainer 2026-12-26: replay is the default) |
| `6b6307ab5`, `a5ba2aa05` | `HIGH_SCENE` and `EXACT_BLEND` in browser builds, off by default |

### 35.2 Standing verdicts that fell

- **"Curve steps of circles: NO-GO for another rounding"** (s33, 768 combinations): the form was right, the precision wrong. Points in 16.16 and steps in 8.24, each cut down; 1,341 px to 0 (register §1b).
- **"In a movie of version 12 or less text stands half a pixel off"** (s33): version 8 has the half pixel, versions 8 and 9 the other tie. A rule from two versions again.
- **"A text field cuts its letters at its box"** (every build since the start, Ruffle too): Flash cuts in four cases only.
- **"Blur alone"** (s33's board): every filter starts a new sum, not only blur.
- **"There is a copy of the target per translucent object in browser builds"** (this session's brief): that code exists only at one sample.

### 35.3 Method notes (deltas vs s33)

- **Build both browser modes of every landing**, with and without graphics. GCC only warns about a call to a function that a mode does not have; the browser compiler refuses it. Two landings broke the mode without graphics this way, one was found only by CI's `WASM link-smoke`.
- **Time a game, not only bench movies.** One look at what is under the mouse took 18 ms in N, ten times what the slot's movies showed; that decided the order of two landings.
- **Commit several finished slots locally and check them as one tree** when they merge cleanly; push after the check. It saves a build of every row per landing.
- **A README row that two branches touch** comes out twice from "keep both sides": compare against HEAD for removed lines.
- **A golden recorded in a small repaint region** misses letters outside it (`text_cxform_child`). Put a box as large as the stage under everything in a probe.

### 35.4 Left on the board (session 35)

**Trace**
- **Ready to do, capture in hand:** an AVM2 movie whose frame rectangle does not start at 0,0 gets the mouse without that start in graded builds; browser builds add it (`live_mouse_origin`, `avm2_display.c`), as Flash does (`wave-2-captures/w2-browser-input/`). Move it to the file queue as well and make the probe a fixture.
- The rows of register §1a; `avm2_gradient_focal_steps` (1 of 81,920 pixels, ours). Nothing cheap is left.
- Fields placed by the timeline with a path as their variable; `super` on clips (`w1-avm1-names-report.md`). Need captures.

**Pixels**
- `acid-text-x` and large "pixel" text; `acid-text-6` frame 5; single levels in "advanced" text (`w1-text-ties`, `w1-font-ramp`).
- "Advanced" letters that overlap are too light at their edges in AVM2 at LOW (4,641 channels of `avm2_field_cuts_low`, the largest leftover of the new fixtures).
- In a SWF 8 movie `hscroll` moves a line only to the start of a letter; a filter on an AVM1 sprite leaves out the text field in it; a bitmap character placed by an AVM2 timeline shows nothing in Flash and is drawn by us (`w3-text-edges`, leads 2, 3, 5).
- How far an input field's room goes with the font size: two probe movies are described in `w3-text-edges-report.md` (oracle requests).
- OVERLAY of a cached child at half alpha (the rule is known: the bitmap's clear part is blended too); `BitmapData.draw` at HIGH in a LAYER at half alpha (`w3-script-clips`, "What is left").
- The box of a device-font field with an alpha in AVM2 is off by one level (not started).

**Browser**
- An AVM1 movie loaded by an AVM2 one: a button without methods hides nothing (`w1-mouse-rest`, "Not finished").
- `HIGH_SCENE` and `EXACT_BLEND` stay off: N falls from 93 to 63 frames a second with both. A still scene costs nothing more since `a5ba2aa05`; what is left is scenes in which most things move (3 to 9 times the CPU work). Next steps: hand over only the changed rows of the picture; see whether the limit of 16 exact layers still saves anything.
- Clips made by a script in a cached holder have wrong edges with both on (117 px, `avm1_script_clips_groups_high`).
- Keys stay down after `blur`; `Event.MOUSE_LEAVE` never comes; no hand over a link in a text field; keys and mouse lose their order against each other within one frame (`w2-browser-input`, `w1-button-events`).
- `touch-action: none` on the game pages gives a finger drag to the movie instead of the page: done 2026-12-26 in the three game page templates (⚖ the maintainer); pages that hold a movie among other things stay as they are.
- The look at what is under the mouse makes its boxes twice an event (`w3-mouse-speed`, leads 1 and 2): N still loses 10 of 93 frames a second while the mouse moves.
