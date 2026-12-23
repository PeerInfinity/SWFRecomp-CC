# Ruffle vs Flash: retired entries

Entries moved out of [`RUFFLE_VS_FLASH_DIFFERENCES.md`](RUFFLE_VS_FLASH_DIFFERENCES.md) because they are not, or are
no longer, differences between Ruffle and Flash Player 32. They are kept for traceability: each one starts with the
audit line that retired it, followed by the original text.

- **CORRECTED:** the claim was wrong, and Flash agrees with Ruffle's golden.
- **REMOVED:** obsolete. The row passes, or the claim is moot (including entries resolved upstream).

Ten were retired by the B1 audit (2026-11-28; per-entry results in [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md)). The `.swz`
entry at the end was retired on 2026-11-29.

## ~~For-In Enumeration Order~~ (CORRECTED, B1)

> **B1 audit, 2026-11-28: CORRECTED: the claim was wrong.** FP32's `xml_attributes_read` trace is byte-identical to Ruffle's `output.txt`: Flash enumerates these attributes in forward order (`attrx` before `attry`), not in reverse. The row has passed byte-exact for some time, so no runtime change was needed. Capture: `ruffle-tests/policy/captures/b1/avm1_xml_attributes_read.txt`. The text below is the original pre-oracle claim, kept for traceability.

**Test:** `xml_attributes_read`

Flash Player enumerates object properties in **reverse insertion order** (last-inserted property iterated first). This is because for-in pushes properties onto the stack in forward order and the LIFO stack reverses them.

Ruffle's expected output for XML attribute enumeration shows **forward insertion order** (first attribute iterated first: `attrx` before `attry`). Our implementation correctly produces reverse insertion order matching Flash, but this doesn't match the Ruffle test expectation.

Reversing attribute storage order to match Ruffle's expectation breaks `xml_namespaces` (203/203 → 197/203) because namespace resolution walks attributes and depends on storage order.

**Decision:** Keep Flash-correct reverse insertion order. Accept `xml_attributes_read` as a known Ruffle difference.

## ~~Sprite Frame 0 Child Visibility~~ (REMOVED, B1)

> **B1 audit, 2026-11-28: REMOVED (obsolete; not a Ruffle≠Flash claim).** FP32 == Ruffle's golden, and `stage_object_enumerate` passes byte-exact (the recompiler limitation below was fixed later). Capture: `ruffle-tests/policy/captures/b1/avm1_stage_object_enumerate.txt`.

**Test:** `stage_object_enumerate`

In Flash Player, when a sprite is placed via PlaceObject2, its frame 0 **placement tags** (PlaceObject2, SetInstanceName) execute immediately, but frame 0 **scripts** (DoAction) are deferred to ShowFrame. This means child display objects exist and can be enumerated by parent scripts, but child scripts don't run until ShowFrame.

Our recompiler emits sprite frame functions as single C functions mixing both placement tags and scripts. There's no `if (!catch_up_mode)` guard on sprite-level scripts (only root frame scripts have the guard), so we can't selectively execute placement-only. Eager execution breaks `execution_order1`, `execution_order2`, `variable_args`, and `define_function2_preload_order`.

**Decision:** Keep deferred sprite init (correct execution order for 4+ tests). Accept `stage_object_enumerate` as needing a recompiler-side fix to add `catch_up_mode` guards to sprite frame scripts.

**Note:** This is not strictly a Ruffle difference — it's a limitation of our recompiler's code generation that prevents us from matching Flash's split placement/script behavior.

## ~~SWF6 `new TextField()` Returns Object, Not Undefined~~ (CORRECTED, B1)

> **B1 audit, 2026-11-28: CORRECTED: the claim was wrong.** Ruffle's `output.txt` (the Flash recording) and FP32 both print `new TextField(): non-object: undefined`. SWF ≤ 6 names are case-insensitive, so the test's earlier `createTextField("textField", …)` instance shadows the `TextField` class. The runtime was fixed in s29 (`actionNewObject`; regression fixtures `avm1_textfield_ctor_shadow_swf6/7`, FP32 goldens; see the s29 disposition entry near EOF), and the row passes 115/115. FP32 == golden: `ruffle-tests/policy/captures/b1/avm1_native_objects_swf6.txt`. The evidence cited below (our own passing `textfield_props_swf6`) was never valid evidence. The original text is kept for traceability.

**Test:** `native_objects_swf6`

In Flash Player, `new TextField()` returns a valid object in SWF6 (and all other versions). Our fully-passing `textfield_props_swf6` test (all lines match) confirms this — it creates `new TextField()` and exercises its properties as an object.

Ruffle's `native_objects_swf6` test expects `new TextField(): non-object: undefined`, suggesting Ruffle's SWF6 implementation returns `undefined` for `new TextField()`. The test is also marked `known_failure = true` in its own `test.toml`, confirming Ruffle knows this expectation is questionable.

```diff
- new TextField(): non-object: undefined
+ new TextField(): native
```

**Decision:** Keep Flash-correct behavior (`new TextField()` returns an object in SWF6). Accept the 1-line diff as a Ruffle implementation difference.

## ~~SetTarget Debug Trace on Removed Base Clip~~ (RESOLVED upstream 2026-06-11)

> **B1 audit, 2026-11-28: REMOVED (resolved; now FP32-confirmed).** FP32 prints the golden exactly (`GOOD!`, with no `Target not found` line). Capture: `ruffle-tests/policy/captures/b1/avm1_removed_base_clip_tell_target.txt`.

**Test:** `removed_base_clip_tell_target` — **now passing; removed from ignored_tests.txt.**

This entry predicted correctly: the expected `Target not found: Target="_root" Base="?"` line was Ruffle's speculative emulation (their source carried a `// TODO: Emulate AVM1 trace error message.` comment), and Flash Player actually prints nothing. Upstream Ruffle removed the trace in `71864d539` (2026-06-10, "avm1: Remove 'Target not found' trace" — "Flash Player does not trace anything in this case") and regenerated the expected outputs. We removed our matching emission the same week.

With the trace gone from the expectation, the test exposed a real bug on our side (we printed `BAD`, not `GOOD!`): `actionSetTarget` did not fail named-target resolution (including `"_root"`) when the **base clip was removed** (Ruffle: `filter(|_| !self.base_clip.avm1_removed())` — "All properties invalid if base clip is removed"), and `actionPlay`/`actionStop`'s in-sprite arm ignored `g_settarget_explicit_root`, playing/stopping the executing sprite instead of the root. Both fixed 2026-06-11.

---

*See also: `FLASH_BUGS_REPLICATED.md` for documented Flash bugs we deliberately replicate (where Flash and Ruffle agree on the buggy behavior).*

## ~~MCL Callback Unset Parameter Concatenation in SWF7~~ (CORRECTED, B1)

> **B1 audit, 2026-11-28: CORRECTED: the claim was wrong.** FP32 prints `rest=` (empty), exactly as Ruffle's golden does. It differs from the golden only on the host-path `_url` lines. `rest=undefined` is not Flash. Both rows pass against the golden; nothing to change. Captures: `ruffle-tests/policy/captures/b1/avm1_mcl_replace_root_swf7_to_swf{5,6}.txt`. The original text is kept for traceability.

**Tests:** `mcl_replace_root_swf7_to_swf5`, `mcl_replace_root_swf7_to_swf6`

The test defines MCL callbacks with extra parameters beyond what broadcastMessage passes. For example, `onLoadStart = function(mc, rest) { trace("rest=" + rest); }` where `rest` is not passed by the MCL (only `mc` is). In SWF7, unset function parameters are `undefined`, and Flash's string concatenation rule is `"" + undefined` = `"undefined"`.

Our output correctly produces `rest=undefined` (SWF7 concatenation of undefined). Ruffle's expected output shows `rest=` (empty), suggesting either Ruffle treats unset parameters differently or Ruffle's string concatenation of undefined in this context produces an empty string.

```diff
  onLoadStart
    d=closure var
-   rest=
+   rest=undefined
    _target=/
```

This affects only the `onLoadStart` callback (1 line per test). All other callbacks fire after the SWF version switch to the child's version (SWF5/6), where undefined concatenates as `""` — those lines already match.

**Decision:** Accept 1-line diff per test. Our SWF7 `"" + undefined` = `"undefined"` behavior is correct per Flash spec.

## ~~String Relational Comparison Uses UTF-8 Bytes vs UTF-16 Code Units~~ — RESOLVED 2026-08-01

> **B1 audit, 2026-11-28: REMOVED (resolved; now FP32-confirmed).** FP32 == golden for both `avm1/` and `avm2/string_relational_compare`, and both pass. Captures: `ruffle-tests/policy/captures/b1/avm{1,2}_string_relational_compare.txt`.

**Test:** `string_relational_compare` — now **PASS (4/4)** in both `avm1` and `avm2`
(re-verified locally at `feb8882b0`). Removed from `ruffle-tests/ignored_tests.txt`
in the same change.

**This entry's premise was wrong.** It asserted that Flash Player compares strings
using UTF-16 code unit values (matching the ECMAScript spec), and defended our
code-unit comparison as the Flash-correct behaviour. In fact AVM1 stores strings as
UTF-8 and Flash's relational operators compare *those bytes*, which is **code-point**
order, not UTF-16 code-unit order — Ruffle does the same
(`core/src/avm1/value.rs:490`: `a.bytes().lt(b.bytes())`). Flash and Ruffle agree
here; our implementation was the odd one out, so this was never a Ruffle-vs-Flash
divergence. The runtime now compares by code point in `u16_cmp`
(`SWFModernRuntime/src/actionmodern/action.c:284-292`), whose comment records the
same reasoning. Equality callers are unaffected either way.

The original (incorrect) analysis is preserved below so the reversal is traceable.

This difference manifests when comparing BMP characters above U+D800 with supplementary characters encoded as surrogate pairs. For `"\uFF61" < "\uD800\uDC02"`:
- Flash (UTF-16 code units): first code units 0xFF61 vs 0xD800 → 0xFF61 > 0xD800 → `false`
- Ruffle (UTF-8 bytes / code points): U+FF61 (65377) vs U+10002 (65538) → `true`

```diff
     "\uFF61" < "\uD800\uDC02"
-    true
+    false
```

**Original decision (SUPERSEDED — see the RESOLVED note at the top of this section):**
Accept 1-line diff. Our UTF-16 code unit comparison matches Flash Player and ECMAScript spec. Add to ignored_tests.txt.

**Current decision:** compare by code point; the test passes; entry closed.

## ~~Filter Angle Property Precision~~ (CORRECTED, B1)

> **B1 audit, 2026-11-28: CORRECTED: the claim was wrong, and the runtime is now fixed.** FP32 prints the default angle as `44.9999999772279`, exactly as Ruffle's golden does: Flash stores 0.785398163 rad and reads it back in degrees. Our `45` passed only through the test's `number_patterns` epsilon. The runtime now uses that constant (`action.c` `AVM1_FILTER_DEFAULT_ANGLE_DEG`), and `bitmap_filters` is byte-identical to FP32. Capture: `ruffle-tests/policy/captures/b1/avm1_bitmap_filters.txt`. The original text is kept for traceability.

**Test:** `bitmap_filters` — now PASS via verifier `number_patterns` support

Ruffle stores filter angles internally as f64 radians. The default angle (45°) goes through a deg→rad→deg round-trip that produces `44.9999999772279` instead of `45`. Our implementation stores angles directly as degrees (Flash-correct behavior), so `new BevelFilter().angle` returns exactly `45`.

The 4 differing lines are default constructor angles for BevelFilter, DropShadowFilter, GradientBevelFilter, and GradientGlowFilter. Angles set from SWF tag data (stored as FIXED 16.16 radians) produce Ruffle-matching precision values (e.g., `49.9991703850277` for 50°) because the precision loss comes from the fixed-point encoding in the SWF binary itself.

```diff
- distance=4, angle=44.9999999772279, highlightColor=16777215, ...
+ distance=4, angle=45, highlightColor=16777215, ...
```

**Decision:** Implemented `[approximations.number_patterns]` support in `verify_output.py` so the test's own `number_patterns = ["angle=([\\d.]+)"]` + `epsilon = 0.001` config matches Ruffle's framework behavior. Each capture group is compared as a float with epsilon tolerance, and the rest of the line must match exactly. The 4 angle-only diffs now pass within tolerance, while still catching any structural differences. Companion fix: filter object property order in the timeline-reconstruction path (`actionGetMember "filters"` → FilterListData) was reordered to match Flash's enumeration order (e.g., BevelFilter: `..., quality, strength, knockout, blurX, blurY, type` instead of `..., blurX, blurY, strength, quality, type, knockout`). Test now PASS at 548/548.

## ~~Object.prototype Methods ENUMERABLE by Default~~ (CORRECTED, B1)

> **B1 audit, 2026-11-28: CORRECTED: the claim was inverted.** In `global_proto_decls`, Ruffle's `output.txt` IS Flash: FP32 is byte-identical to it, and it lists the Object.prototype methods (the test unhides everything with `ASSetPropFlags(o, null, 0, 1)`). It is `output.ruffle.txt`, Ruffle's own run, that omits them. `_delete` differs from FP32 only by the host-dependent `System.capabilities.manufacturer` position (ACCEPTED_DIFFS Category 15), and `global_instance_decls` only by the host-TZ `Date` line. So these rows are a real Flash gap (NO_GO_REGISTER: "Real Flash gap, priced L"), not a Ruffle difference. The project-authored `output.flash.txt` files in the three test dirs were "generated from our runtime" (`SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/complete/GLOBALS_ALIGNMENT_PLAN.md`), not captured from Flash. B1 replaced them with the FP32 captures. Captures: `ruffle-tests/policy/captures/b1/avm1_global_{proto_decls,proto_decls_delete,instance_decls}.txt`. The original text is kept for traceability.

**Tests:** `global_proto_decls` (~3700 lines affected), `global_proto_decls_delete` (~3870 lines affected)

In Flash Player, Object.prototype methods (toLocaleString, isPropertyEnumerable, isPrototypeOf, hasOwnProperty, toString, valueOf, addProperty, unwatch, watch) are **DONT_ENUM** — they do not appear in for-in loops. Similarly, `constructor` and `__proto__` on built-in prototype objects are DONT_ENUM.

In Ruffle, these are all **ENUMERABLE** by default. The `global_proto_decls` test was generated by Ruffle and its expected output reflects this: every prototype object listing includes ~9 inherited Object.prototype methods without the DONT_ENUM label, plus `constructor` and `__proto__` as non-DONT_ENUM own properties.

Confirmed by cross-referencing with Flash-behavior tests: `context_menu`, `context_menu_item`, `printjob_props_swf5/6/7`, `sound_props_swf5/6` all do for-in on built-in prototypes and expect NO inherited Object.prototype methods to appear. These tests all pass with our Flash-compatible DONT_ENUM implementation.

Additionally, Ruffle sets `constructor` as an **own property** on all objects (e.g., `System.capabilities` has `constructor, own, type=[function]`). In Flash, `constructor` is inherited from the prototype chain, not stored as an own property on each instance.

```diff
  Testing _global.ContextMenu.prototype
-   toLocaleString, type=[function]
-   isPropertyEnumerable, type=[function]
-   ... (9 inherited Object.prototype methods)
    hideBuiltInItems, own, DONT_ENUM, type=[function]
    copy, own, DONT_ENUM, type=[function]
-   __proto__, own, type=[object]
-   constructor, own, type=[function]
+   __proto__, own, DONT_ENUM, type=[object]
+   constructor, own, DONT_ENUM, type=[function]
```

This pattern repeats for every prototype object in the test (~50+ prototypes × ~11 lines each = ~550+ lines), making it the single largest source of mismatch in `global_proto_decls`.

**Decision:** Keep Flash-correct DONT_ENUM behavior. Accept as permanent Ruffle difference. Not added to ignored_tests.txt because the tests have other fixable diffs alongside this systematic difference.

## ~~SWF5 Constructor Visibility: LocalConnection, NetConnection, Video (RESOLVED s29: see EOF)~~ (REMOVED, B1)

> **B1 audit, 2026-11-28: REMOVED (resolved s29; FP32 == golden, the row passes 304/304).** Capture: `ruffle-tests/policy/captures/b1/avm1_globals_swf5.txt`.

**Test:** `globals_swf5`

> **Correction (s24 `w1-native-proto-report.md` §3, re-confirmed s26 `w1-trace-tail-audit-report.md` §5).**
> The original rationale below ("Flash hides them") is refuted. `globals_swf5` is `known_failure = true`, and
> `output.ruffle.txt` differs from `output.txt` **only at line 136** — so `output.txt`, which is Flash's capture,
> shows LocalConnection/NetConnection/Video **visible** (`[type Function] / function / object`) in SWF5, and Ruffle
> matches Flash there. Gnash's `LocalConnection-v5`, `NetConnection-v5`, `Video-v5` (Flash-unverified here) assert
> hidden; all three are `known_failure` and `pass` for us. **We follow gnash because flipping costs 3 known_failure
> passes** (they would demote to `ruffle_matched`, a regression), and `globals_swf5` would still fail on line 136
> (`typeof TextField.prototype` at SWF5: Flash `undefined`, Ruffle and we `object`; the TextField-gate family —
> do not chase it). This entry is therefore a deliberate gnash-over-Flash choice, not a Ruffle-vs-Flash difference.

Original (refuted) text: In Flash Player, `LocalConnection`, `NetConnection`, and `Video` are not accessible in SWF5 — `typeof(LocalConnection)` returns `"undefined"`. This is confirmed by Gnash test suite tests (`LocalConnection-v5`, `NetConnection-v5`, `Video-v5`) which specifically assert these are undefined in SWF5.

Ruffle's `globals_swf5` test expects all three to be visible as `[type Function]` in SWF5. Our implementation uses `flash_flags=0x0080` (hidden by SWF5 version mask `0x7480`) to follow the gnash v5 tests.

```diff
- [type Function]    // LocalConnection (line 66)
- function
- object
+ undefined
+ undefined
+ undefined
```

Same pattern for NetConnection (lines 90-92) and Video (lines 146-148).

**Impact:** 10 diff lines: 9 (3 constructors × 3 lines each: value, typeof, own_props) plus line 136 (`typeof TextField.prototype`). The row is 294/304 (10 lines since at least s18; the old "295/304, 9 lines" was never the count).

**Decision:** Keep hiding them in SWF5 to keep the gnash `LocalConnection-v5`, `NetConnection-v5`, `Video-v5` passes (Flash's own capture shows them visible). Accept `globals_swf5` at 294/304; keep the ignore entry.

## ~~Image tests: reference semantics, and the inverse case (we match Ruffle, not Flash)~~ (CORRECTED, B1)

> **B1 audit, 2026-11-28: CORRECTED.** The first bullet below is wrong as a general rule. A Ruffle `output.expected.png` is often Ruffle's own render: the s27 golden-provenance sweep and the s28 lowq-recapture found dozens of them, and `ruffle-tests/flash_fixes/` replaces the ones FP32 disproves. Only a Flash Player 32 capture (`tools/flash-oracle/run_image.py`) shows what Flash renders. `output.ruffle.png` is Ruffle's render for a `known_failure` row, as stated.

This doc's usual pattern is "we match **Flash**, the test's expected (which reflects
**Ruffle**) differs." **Image** comparisons invert which file is which, so be
careful:

- **`output.expected.png` = the real Flash Player render** (the Flash oracle) — for
  image tests this IS the authoritative target, *not* a Ruffle artifact.
- **`output.ruffle.png` = Ruffle's *own* render**, present only for `known_failure`
  image tests, often at `quality="low"` (1× MSAA). Comparing our 4× render against a
  1× `ruffle.png` shows spurious 1px "row/column off-by-one" lines that are **pure
  sample-count mismatch, not real divergence** — always evaluate against
  `expected.png`, and render a fresh 4× Ruffle reference (via
  `ruffle-tests/triage_image_tests.py`) if you want an apples-to-apples Ruffle compare.

**The inverse-of-this-doc category exists for rendering:** a class of image tests
where **we match Ruffle's renderer but neither matches Flash's** — Flash's analytic
coverage rasterizer + thin-stroke pixel-hinting yields crisp edges/seams that any 4×
MSAA renderer (ours and Ruffle's) antialiases into a sub-pixel blend. Because we ==
Ruffle here, these are inherent, not Ruffle-design-choice diffs, so they live in
`ACCEPTED_DIFFS.md` (avm1 Category 11; `from_gnash` Category 5 —
`simple_loop_test`, `display_object_properties`), **not** here.

Conversely, when Ruffle ≈ Flash on an image test but **we** don't, that's a real
SWFRecomp rendering bug (not a Ruffle-vs-Flash spec difference): e.g.
`movieclip_setmask` (now fixed: drawing-API stroke closing + mask-fill-only + miter
joins → 0px, beating Ruffle), and the still-open **gradient color-ramp/banding** gap
on `movieclip_begin_gradient_fill` / `movieclip_line_gradient_style`.

## ~~`avm2/swz`, `avm2/loader_applicationDomain`: FP32 refuses the signed `.swz` (#2046)~~ (CORRECTED, 2026-11-29)

> **2026-11-29: CORRECTED: the claim was an artefact of the capture date.** The signed `framework_4.5.0.20967.swz`'s
> Adobe Flex leaf certificate expired on 2026-02-25 20:42:57 UTC, and FP32 checks it against the wall clock. With
> only the projector's clock faked (libfaketime) to any time inside the validity, FP32 loads the file, and both tests
> print Ruffle's golden byte for byte. After the expiry, or at the corpus `MOCK_DATE_TIME` (2001), it refuses with
> #2046 exactly as the s28 capture shows. Ruffle's goldens are FP32 output for the whole of Flash's supported life.
> The two `flash_fixes` entries are retired, and the runtime's `URLRequest.digest` → #2046 path was removed (the
> digest is ignored, as in Ruffle #8069). Evidence:
> [`SWFRecompDocs/upstream-comparison/2026-11-swz-signature.md`](../../SWFRecompDocs/upstream-comparison/2026-11-swz-signature.md).
> Both rows now fail against Ruffle's (Flash) goldens: passing them needs the SWZ's inner Flex framework SWF loaded as a
> child movie (ACCEPTED_DIFFS Category 13). The two original texts follow.

From §"s28 trace-provenance: Ruffle trace goldens checked against Flash Player 32 (2026-11-25)", "Golden ≠ Flash,
documented and not fixed":

- `avm2/swz`, `avm2/loader_applicationDomain`: FP32 refuses an unsigned `.swz` with `Error #2044: Unhandled
  securityError:. text=Error #2046: The loaded file did not have a valid signature.` plus a stack trace. The golden
  instead lists the classes loaded from it (Ruffle loads unsigned SWZ). Our output is empty.

From §"s29 w1-disposition-audit / w2-disposition-land: corrections and new Ruffle≠Flash entries (2026-11-26)":

- **avm2/swz, avm2/loader_applicationDomain:** FP32 refuses a URLLoader fetch whose `URLRequest.digest` is set:
  `Error #2044: Unhandled securityError:. text=Error #2046: The loaded file did not have a valid signature.` + stack
  (Linux == Windows; `trace-provenance/avm2__{swz,loader_applicationDomain}.r1.txt`). Ruffle loads the SWZ and lists
  its classes. flash_fixes swap for both. With the s29 patch (`URLRequest.digest` stored; `ul_start_load` /
  `ul_deliver` dispatch `SecurityErrorEvent` #2046 and print the #2044 report when unhandled)
  `loader_applicationDomain` passes 3/3; `swz` matches line 1 and misses FP's `[file:line]` stack suffixes (1/3).

## 2026-12-23: three LOW golden swaps retired because upstream now ships Flash goldens

**Tests:** `visual/cache_as_bitmap/drawing_api`, `from_shumway/acid/acid-gc`, `from_shumway/acid/acid-scale`.

> Retired. The three entries said Ruffle's quality=low goldens were not Flash's LOW output, and our `flash_fixes` swapped in
> FP32 LOW captures. Ruffle has since replaced each golden with Flash Player output at HIGH and changed the test's quality to
> match (`c59c9f96f`, `8d49031f6`, `15385df78`). A Linux FP32 capture at HIGH on 2026-12-23 equals the new goldens for
> `drawing_api` and `acid-gc` in every pixel, and `acid-scale` within the test's tolerance (35 px, max 32 of 130). The LOW
> captures stay valid evidence for the LOW models and are kept in the history repo. The original texts remain in
> `RUFFLE_VS_FLASH_DIFFERENCES.md` as part of their batch entries (s28 lowq-recapture, s29 LOW TSNAP, s30 w2-lowq-land).
> Evidence: `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/pre-launch-oracles/upstream-images-fp32/`.

`visual/cache_as_bitmap/avm2_button` had an upstream report but no swap (826 channels between Ruffle's golden and FP32). Ruffle
replaced that golden too (`1c6f7fef2`), and the 2026-12-23 capture equals the new one in every pixel, so its report is dropped.
