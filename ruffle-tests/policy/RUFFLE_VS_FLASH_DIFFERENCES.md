# Ruffle vs Flash Spec Differences

Differences between Ruffle and Flash Player 32 found while running Ruffle's test corpus. Each one is either a Ruffle
golden that is not what Flash produces, or a Ruffle behaviour that differs from Flash.

**How to read Ruffle's test files:** `output.txt` is normally the Flash Player recording. `output.ruffle.txt`, where it
exists, is Ruffle's own output for a `known_failure` row. An `output.expected.png` may be either a Flash render or a
Ruffle render. **The only evidence that a golden is wrong is a Flash Player 32 capture** (`tools/flash-oracle/`).
Neither our own output nor reasoning alone counts. Goldens that FP32 disproves are replaced via
[`ruffle-tests/flash_fixes/`](../flash_fixes/README.md).

**Evidence status (B1 audit, 2026-11-28).** Every entry carries a `B1 audit` line:
- **CAPTURE-BACKED:** an FP32 capture agrees with the claim.
- **CORRECTED:** the claim was wrong, and Flash agrees with Ruffle's golden.
- **REMOVED:** obsolete. The row passes, or the claim is moot.

CORRECTED and REMOVED entries are not differences, so they live in
[`RUFFLE_VS_FLASH_RETIRED.md`](RUFFLE_VS_FLASH_RETIRED.md), kept for traceability. This file lists only live
differences. When an entry here is corrected or removed, move it there.
- **UNVERIFIED:** the oracle could not run the test; the claim is unproven. None remain after the B1 follow-up.

The audit re-ran every named test through FP32. Per-entry and per-test results:
[`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md). Captures for the pre-oracle entries: [`captures/b1/`](captures/b1/).

## PlaceObject Before DefineSprite (Place-Before-Define)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 run on all 30 `from_shumway/fuzz/*` SWFs: 30/30 byte-identical to the goldens, and we pass all 30. The "16 still fail" count below is stale; `from_shumway/ignored_tests.txt` already dropped that bucket. The goldens are Flash here, so Ruffle's pre-scan (place-before-define succeeds) is a Ruffle *implementation* difference, not a wrong golden.

**Tests:** `from_shumway/fuzz/*` (cluster of fuzz-generated SWFs)

A SWF tag stream may contain a `PlaceObject{,2,3}` that references a character ID whose `DefineSprite` only appears later in the tag stream. The three runtimes diverge on how to handle this:

- **Flash Player**: builds the character dictionary sequentially as tags are processed. A `PlaceObject` referencing a not-yet-defined character is a failed placement — nothing is added to the display list, no sprite frame scripts run.
- **Ruffle**: pre-scans the tag stream for `Define*` tags so the character dictionary is fully populated before timeline execution. The early `PlaceObject` succeeds and the sprite plays from frame 0.
- **Our previous behavior**: matched Ruffle (the recompiler emitted all `tagDefineSprite` calls in `tagInit`, which runs before any frame).

We now match Flash. The recompiler tracks the set of `Define*`-registered character IDs in tag-stream order during compile time. When emitting a *root-timeline* `tagPlaceObject{,2,3}` that references a `char_id` not yet in that set, the call's `char_id` is forced to 0, which the runtime treats as a "modify" — a benign no-op when the depth has no prior placement (the typical case for these fuzz SWFs).

The change is in `SWFRecomp/src/swf.cpp` (root `PLACE_OBJECT{,_2,_3}` cases only) and `SWFRecomp/include/swf.hpp` (the new `defined_chars` set member).

**Scope: root-timeline only.** The check is *not* applied to sprite-internal `PlaceObject` tags inside `DefineSprite`'s sub-tag handler. Those placements run at runtime when the sprite is instantiated, by which point the full root-level character dictionary has been built — so a sprite that internally places a sibling defined later in the root tag stream succeeds, matching Flash. Applying the check inline regressed AVM1 `placeobject_occupied_depth`, `textsnapshot_available_text` (both have `DefineSprite N` placing a sibling defined after `N` in the root stream), and the entire Gnash actionscript.all suite (Dejagnu's exported sprite places its child characters internally; the test SWFs import them via `ImportAssets` at root level, so `DefineSprite N` referencing imported chars `M`, `O` only works because the inner check is disabled).

**ImportAssets registers char_ids.** The `IMPORT_ASSETS` / `IMPORT_ASSETS_2` handler now inserts each imported `char_id` into `defined_chars`. A subsequent root `PlaceObject{,2,3}` referencing one of those ids isn't degraded.

**Tracked types.** `DefineSprite`, `DefineShape{,2,3,4}`, `DefineMorphShape{,2}`, `DefineFont{,2,3}`, `DefineButton{,2}`, `DefineText{,2}`, `DefineEditText`, `DefineBits` family, `DefineSound`, `DefineVideoStream`, plus `ImportAssets` imports.

**Tests affected:** Of the 20 originally failing `from_shumway/fuzz/*` tests, 4 now PASS, 2 promoted from `MISMATCH` to `RUFFLE_MATCHED` (`4949de46…`, `887c02ab…`), 2 previously `RUFFLE_MATCHED` upgraded to PASS (`1276557624…`, `a86fee6d…`). The remaining 16 still fail — most because of unrelated fuzzer-generated state divergences. Those are listed in `from_shumway/ignored_tests.txt` with this rationale.

**Decision:** Match Flash's sequential-dictionary semantics for root-timeline placement. Sprite-internal placement intentionally diverges from a literal "tag-stream-order dictionary" reading because Flash, Ruffle, and us all instantiate sprites at runtime — by which point the dictionary is complete.

## Drawing-API `getBounds` Stroke Expansion: Full Thickness vs Geometric Half

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 == gnash golden for `DrawingApiTest` and `matrix_test` (`PASSED: bnd == "80,80 220,220"`). Ruffle's `output.ruffle.txt` shows the half-thickness `90,90 210,210`. Captures: `ruffle-tests/policy/captures/b1/from_gnash_misc-ming.all_{DrawingApiTest,matrix_test}.txt` (the second is 80 KB; it equals the golden apart from trailing whitespace).

**Tests:** `from_gnash/misc-ming.all/DrawingApiTest`, `from_gnash/misc-ming.all/matrix_test`

For `mc.lineStyle(thickness, ...)` followed by `mc.lineTo(...)` / `mc.curveTo(...)`, Flash's `getBounds()` expands the rendered shape's bounding box by the **full** stroke `thickness` on each side, not the geometrically correct half-thickness. A line from `(100,100)` to `(200,200)` with `lineStyle(20)` reports bounds `(80,80) (220,220)` (±20 expansion), not `(90,90) (210,210)` (±10).

The DrawingApiTest source comment for line 89 — `check_equals(bnd, "80,80 220,220"); // line is 20 pixels thick..` — directly asserts this, treating the thickness as if it were the diameter rather than the geometric width.

**Ruffle uses geometric half-thickness.** `core/src/drawing.rs::stretch_bounds` computes `radius = stroke_width / 2` and encompasses `(point ± radius)`, which gives `(90,90) (210,210)` for the same input. Ruffle's `output.ruffle.txt` for DrawingApiTest line 89 shows `obtained: 90,90 210,210` — Ruffle is geometrically correct but doesn't match Flash's overestimate.

**Decision:** Match Flash. Our `actionCallFunction` (WITH-scope) and `actionCallMethod` (method-dispatch) `lineTo`/`curveTo` paths fold both endpoints with `h = ds->line_w` (full thickness) when `ds->has_line` is true. The same logic applies to every new segment — the start point is re-expanded with the *current* segment's thickness even when it was already in bounds from a prior segment with a different thickness, matching Flash's accumulating overestimate.

**Side-effect on `moveTo`:** Flash also doesn't fold the pen position into bounds when only `moveTo` has been called — `getBounds()` returns the empty-bounds sentinel `134217727/20 = 6710886.35` until a `lineTo`/`curveTo` actually draws something. Our impl previously folded `moveTo` into bounds (returning `(x,y,x,y)` for a single `moveTo`); now both endpoints fold-in moves to `lineTo`/`curveTo` instead.

**Impact:** DrawingApiTest goes from 66/93 → 80/93 line match (closes all bounds-related diffs). Test stays `output_mismatch` because the residual 13 diffs are all hitTest precision failures (zshape.hitTest undefined, inv4/inv8 boolean drift) which Ruffle gets right and we now don't — our diffs are entirely disjoint from Ruffle's diff set, so no `ruffle_matched` promotion. matrix_test (already `ruffle_matched 1081/1086`) is unaffected.

## `gotoFrameFromInterval`: Ruffle's Expected Output Is an Unbounded Runaway

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 == the golden (`output.txt`, a clean stop after 3 tests). `output.ruffle.txt` is Ruffle's runaway. The row passes. Note that the heading's "Expected Output" means Ruffle's own output (`output.ruffle.txt`), not the golden. Capture: `ruffle-tests/policy/captures/b1/from_gnash_misc-swfc.all_gotoFrameFromInterval.txt`.

**Test:** `from_gnash/misc-swfc.all/gotoFrameFromInterval` (`known_failure = true`)

A `setInterval`/`onEnterFrame`-driven `gotoAndPlay` test. Flash Player
(`output.txt`) cleanly terminates: 3 tests run, `#passed: 3`, ending with a
single `frame7` trace and `__END_OF_TEST__`.

Ruffle's `output.ruffle.txt` does **not** match Flash — it is a runaway:
`_root.asOrder` grows without bound (`x0xx1xx2…x89…`, far past Flash's
`x0xx1x234`), it reports **10** tests instead of 3, and the trace output
continues *past* `__END_OF_TEST__` (the file's last line is another growing
`asOrder` FAILED at ~90 iterations). The test is marked `known_failure = true`
in its own `test.toml`, confirming Ruffle knows its expectation is wrong.

```diff
- frame7
- PASSED: _root.asOrder == x0xx1x234   (Flash: clean stop, 3 tests)
+ FAILED: _root.asOrder: ... obtained: "x0xx1xx2xx3...x89..."  (Ruffle: runaway, 10 tests, never cleanly ends)
```

**Caveat (updated s29 w2-timers-goto-land).** The old caveat here ("our runtime
... currently **times out**") is stale: we have terminated cleanly since the s27
timer work, and printed Flash's output except for one check (`asOrder`, see the
"goto target frame runs its children in TAG order" entry at EOF). With that
landed (s29), the row passes against Flash's `output.txt` in both modes.

**Decision:** Do not pursue `ruffle_matched` — matching Ruffle's buggy,
non-terminating output is not a worthwhile target (working rule: reach
`ruffle_matched` *unless Ruffle is doing something wrong*, and here it is). Leave
as `known_failure`. The runtime timeout (making us terminate the runaway like a
frame-capped player instead of hanging) is a separate, lower-priority follow-up
that would not change the pass rate (the test fails against Flash regardless).
See `SWFRecomp-CC-history:ruffle-tests/tests/swfs/_investigation/NEW_UPSTREAM_TESTS_TRIAGE.md` for the discovery context and
the sibling `gotoFrameFromInterval2` fix (timer-callback `gotoAndPlay` over-advance
→ `ruffle_matched`).

## AVM2 dynamic-property enumeration order: `URLVariables.toString`

> **B1 audit, 2026-11-28: CAPTURE-BACKED, as corrected in s29** (FP32 for-in order is nondeterministic; see the s29 disposition entry near EOF and ACCEPTED_DIFFS Category 12). B1's own FP32 run of `bom` happened to equal the golden. `loader_load`'s `Navigator::fetch` lines are Ruffle-harness output that FP32 cannot produce (FP32 prints `Error #2044 … #2035: URL Not Found`), so they are **unverified** by the oracle.

**Tests:** `avm2/loader_load` (126/128 — both remaining lines),
`avm2/bom` (3 of its 9 lines)

`URLVariables.toString` (Ruffle `globals/flash/net/URLVariables.as`) joins the
bag's properties with `&` **in `for (p in this)` order**. That order is not
specified anywhere; each player just exposes its own property store:

- **Ruffle** stores AVM2 dynamic properties in a `DynamicMap`, an FNV-hashed
  `hashbrown` table (`core/src/avm2/dynamic_map.rs`), and enumerates in *bucket*
  order. `loader_load` sets `vars.aaa` then `vars.cccc` and expects
  `cccc=true&aaa=bbb` — pure hash artifact.
- **We** enumerate in insertion order, so we emit
  `aaa=bbb&cccc=true`, on both the `trace(request.data)` line and the
  `Body:` line of the navigator log.

> **Reason corrected 2026-08-12 (session 14 wave-1 board audit §3.2).** This
> bullet used to read "**We** (and Flash) enumerate in insertion order". The
> parenthesis is factually wrong and has been struck: the Flash VM does **not**
> enumerate dynamic properties in insertion order. `from_avmplus` *is* Adobe
> Tamarin's own acceptance suite, so its checked-in `output.txt` files record
> real Flash-VM order — and `from_avmplus/ecma3/Statements/eforin_002`, whose
> object is built by the successive assignments
> `value, valueOf, toString, toNumber, toBoolean`, expects
> `toString, value, toNumber, toBoolean, valueOf`. That is Tamarin's
> `InlineHashtable` slot/bucket layout, not insertion order. Three engines,
> three orders — see `ACCEPTED_DIFFS.md` Category 12 for the full table.
> (s26 `w1-trace-tail-audit` §6: avmplus order is pointer-hashed — keyed on
> interned-string addresses — so it is not reproducible either. Neither
> `loader_load` nor `bom` is `known_failure`: Ruffle passes both, so their
> `output.txt` is Ruffle's own hashbrown order, not a Flash capture.)
>
> **The decisions in this section are unchanged**: Ruffle's expectations for
> `loader_load` and `bom` are still its own `hashbrown` bucket order and still
> unreproducible, and we still keep insertion order. What changes is the
> *reason* — insertion order is defensible because it is the ES2015+ rule for
> string keys and because no player's hash layout is reproducible, **not**
> because it is what Flash does. Do not defend it as "Flash-matching" again.

Ruffle's own `avm2/url_vars` test documents the problem in a source comment —
*"Ruffle's property iteration order is not consistent with Flash's (yet)"* — and
works around it by calling `.toString().split("&").sort()` before tracing.
`loader_load` does not, so its expectation is unreproducible without emulating
FNV-1a plus hashbrown's SIMD bucket layout, which would break the moment either
crate changes.

**Decision:** keep insertion order. `loader_load` cannot pass on any amount of
Loader work. Added to `ruffle-tests/tests/swfs/avm2/ignored_tests.txt`
(suite-local) 2026-08-06 — see "Ignore-list scope" below.

### Same mechanism, second test: `avm2/bom`

`avm2/bom` loads one `lastName=Jones&firstName=Tom` fixture three times (UTF-8,
UTF-16LE, UTF-16BE) through `URLLoader` in each of the three `dataFormat`
modes. Its three `dataFormat=variables` lines trace a `URLVariables` built from
that body, so they are the same `for (p in this)` join as above. The fixture's
on-disk order is `lastName` then `firstName` — verified with `xxd`, and
independently by the test's own `dataFormat=text` line, which round-trips the
body verbatim and matches — yet the expected output is `firstName` first:

```
-  URLLoader dataFormat=variables utf8: firstName=Tom&lastName=Jones
+  URLLoader dataFormat=variables utf8: lastName=Jones&firstName=Tom
```

Nothing in the test re-orders the pairs, so the expectation is purely Ruffle's
`hashbrown` bucket order. Unlike `loader_load`, which merely happens to be
unreproducible, `bom` has no route to `ruffle_matched` either: that status needs
both `known_failure = true` in `test.toml` and a sibling `output.ruffle.txt`
(`verify_output.py`), and `bom` has neither — Ruffle *passes* it, so `output.txt`
**is** Ruffle's own output.

**Decision:** `avm2/bom` stays `output_mismatch` permanently, ceiling 6/9. Its
other two failing lines *were* real bugs on our side (UTF-16LE/BE bodies were
handed to the string constructor as raw bytes instead of being BOM-decoded) and
are fixed — `ul_set_data` now shares `avm2_strip_bom` with `ByteArray.toString`.

### Ignore-list scope for `loader_load` / `bom` (corrected 2026-08-06, session 13)

<!-- image-axis: none -->

This section previously ended "it is **not** added to `ignored_tests.txt`",
reasoning that a `RUFFLE_VS_FLASH_DIFFERENCES.md` entry does not carry
CLAUDE.md's ACCEPTED_DIFFS → ignore-list obligation. That is right about the
**global** list and wrong about the suite-local one, and the cost was measurable:
with both tests unlisted, `loader_load` (gap 2) and `bom` (gap 3) were the two
cheapest-looking rows in the entire 4400-test corpus and headed *every* near-pass
regeneration. The session-13 board audit re-costed them from scratch before
noticing they were already ruled unwinnable here
(`SWFRecomp-CC-history:SWFRecompDocs/plans/session13-fanout-reports/wave1-board-audit.md` §4.3(c)).

- **Suite-local** (`ruffle-tests/tests/swfs/avm2/ignored_tests.txt`): **added**
  2026-08-06, following the s11 precedent for `loader_applicationDomain` / `swz`
  at that file's tail. A suite-local entry is TRACE-axis triage only.
- **Global** (`ruffle-tests/ignored_tests.txt`): **deliberately not added.** Per
  that file's header (traps 1–2), a global entry is *also* an image-axis
  disposition — `scripts/image_triage.py` returns `image_axis=True` for it. Both
  `test.toml`s were checked: neither test has an `[[image_comparisons]]` block,
  so a global entry would buy nothing and mislabel the pixel board.

The same split applies to `url_vars`, which passes and needs no entry at all.

## Ruffle-internal rope-string introspection: `ruffle::isDependent()`

> **B1 audit, 2026-11-28: CAPTURE-BACKED** (flash_fixes swap). FP32 == our swapped golden, and the row passes. Capture: `ruffle-tests/policy/captures/b1/avm2_dependent_strings.txt`.

**Test:** `avm2/dependent_strings` (84 expected / 83 actual / 46 matching —
38 differing lines)

<!-- image-axis: none -->

The test's own `test.toml` says it outright: `# NOTE: this is a Ruffle-only
test.` `Test.as` opens with

```actionscript
namespace ruffle = "__ruffle__";

function print(text) {
    trace(text);
    try {
        trace(text.ruffle::isDependent());
    } catch(e) {
        trace();
    }
}
```

and then prints ~40 strings built by `substr`, `+=` concatenation (narrow and
wide/UTF-16), and substring-of-concat, asking each one whether it is
"dependent". `isDependent()` is **not a Flash API**. It is a debug hook Ruffle
exposes in a private `__ruffle__` namespace onto its own *rope string*
representation (`core/src/string`): a Ruffle `AvmString` may be either an owned
buffer or a dependent slice/rope that borrows another string's storage, and this
method reports which. The expected `true`/`false` sequence is therefore a
transcript of Ruffle's internal allocation heuristics — when its concatenation
path decides to build a rope versus copy, and at which lengths and widths.

Our strings are ordinary owned UTF-8/UTF-16 buffers, so the method does not
exist, the call throws, the test's own `catch` runs, and `trace()` with no
argument prints a blank line. Every string line matches; every boolean line is
blank on our side:

```diff
  abcd
- true
+
  bcd
- true
+
```

**Flash Player would produce exactly what we produce** — an undefined method in
an unknown namespace throws there too, and the test would print the same blank
lines. So the graded `output.txt` is not a Flash oracle at all; it is Ruffle
describing its own string internals.

**Decision:** never fix. Matching would mean re-implementing Ruffle's rope-string
model *and* its allocation thresholds, purely to report them back. Added to
`ruffle-tests/tests/swfs/avm2/ignored_tests.txt` (suite-local) 2026-08-06;
**not** added to the global `ruffle-tests/ignored_tests.txt` — the test has no
`[[image_comparisons]]` block, so a global entry would wrongly disposition a
pixel-axis row (same reasoning as `loader_load` / `bom` above).

## The name of an AVM1 root loaded by an AVM2 `Loader`: `_root` vs `_level-61440`

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 == `output.txt` (Flash). `output.ruffle.txt` shows the `_level-61440` naming. The row is still `output_mismatch` (cross-VM path resolution is open work). Capture: `ruffle-tests/policy/captures/b1/avm2_avm1_root.txt`.

**Test:** `avm2/avm1_root` (58 expected / 46 differing lines at HEAD;
`known_failure = true` in its own `test.toml`)

> **s20 measurement (w2-avm2-smalls §3) — the decision and the ceiling both stand,
> now with a mechanism instead of an estimate.** The row is exactly **one ours-only
> index** from `ruffle_matched`, and taking that index **costs three Flash-exact
> lines** (`matching_lines` 12 → 10). The reason is that Flash's own `output.txt`
> contains *both* answers: `_level0: undefined` in the child's frame 1, and
> `_level0: _level0` ten lines later — resolving to the AVM2 root, `#1056 … on
> Test` — in a second AVM1 movie loaded afterwards. **So the rule is temporal
> (attachment state), not static**, and no single gate can express it.
> Two narrowing gates were built and measured as failures; do not build them a
> third time. (a) `g_child_swf_init` — also covers MCL child init, so it fires for
> both movies. (b) A dedicated first-frame flag — fails because our MCL drain runs
> *nested inside* the child's frame-0 pass, which is the cross-VM ordering this
> entry's original NO-GO already named. Reverted and re-verified at baseline.
> This also re-confirms the s15/s16/s17 verdict that had been re-priced as cheap
> twice: a `+1 effective` here is a **quality regression on the same row**.

<!-- image-axis: none -->

This test's directory ships **two** oracles: `output.txt` (Flash) and
`output.ruffle.txt` (Ruffle's own trace, recorded because upstream marks the row
a known failure). They disagree on roughly thirty of the fifty-eight lines, and
the disagreement has a single root cause.

Ruffle inserts an AVM1 movie loaded by an AVM2 `Loader` at a synthetic depth,
`LOADER_INSERTED_AVM1_DEPTH = -0xF000` (`core/src/loader.rs:61`), and then
*names* the resulting root after that depth. Flash does not: it calls the loaded
root `_root`, gives it an empty target path, and resolves AVM1 target paths
**through** the AVM2 containers above it.

```diff
  === avm1_child
- this: _root                                (Flash)
+ this: _level-61440                         (Ruffle)
- _root: _root
+ _root: _level-61440
- _level-61440: undefined
+ _level-61440: _level-61440
- child_via_mcl._target: /child_via_mcl
+ child_via_mcl._target: _level-61440/child_via_mcl
```

and, nine lines later, the same divergence in the other direction — Flash
resolves `_level0.as3Loader.defined_avm1_name._x: 10` *through* the AVM2 Loader,
while Ruffle answers `undefined` for every one of those lookups because its AVM1
child sits on a level of its own with no path back to `_level0`.

Note that the depth constant itself is not in dispute, and we **do** adopt it:
`actionBootAvm1ChildUnderAvm2` stamps the child `-0xF000 - 16384 = -77824`,
which is what AVM1's `getDepth` (`AVM_DEPTH_BIAS = 16384`,
`core/src/avm1/globals.rs:864`) reports, and `mixed_avm/avm2_loads_avm1` grades
exactly that number in its `Root depth: -77824` line. What we decline is
Ruffle's *naming* of the root after the internal depth.

Two consequences worth recording:

* **The ceiling on this row is `ruffle_matched`, never `pass`** — `output.txt`
  requires Flash's full cross-VM target-path resolution (an AVM1 path walking
  down through an AVM2 `Loader` into a nested AVM1 clip), which is the same
  session-sized machinery `avm2/mouse_pick_loader_avm1` and
  `avm2/focus_events_mixed_avm_edittext` need.
* **Moving toward `ruffle_matched` would move us away from Flash.** Adopting
  `_level{internal_depth}` naming is a two-line change, but it would break
  `mixed_avm/avm2_loads_avm1`'s `_root == _level0: false` line and put us on
  record following Ruffle's implementation against a Flash oracle that sits in
  the same directory.

**Decision:** leave the row alone; keep the depth constant, decline the naming.
Not added to `ignored_tests.txt` — this is a `RUFFLE_VS_FLASH` entry, not an
`ACCEPTED_DIFFS` one, and the row's remaining diff is genuinely fixable work
(cross-VM target-path resolution) rather than a permanent divergence.

## AVM2 `JSON.parse` number grammar: Flash's leading zeros vs serde's strict ECMA-404

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 == golden, and the row passes. Capture: `ruffle-tests/policy/captures/b1/avm2_json_parse_numbers.txt`.

**Tests:** `avm2/json_parse_numbers` (`known_failure = true`),
`from_avmplus/ecma3/JSON/adhoc`.
**Added:** 2026-09-11 (session 19, `w2-avm2-json`).

ECMA-404 forbids a leading zero in a JSON number, and Ruffle inherits that
rule verbatim from `serde_json`. Flash Player does not: `JSON$/parseCore()`
scans the integer part as a plain digit run, so the three rows

```
{"t": 01}  -> 1
{"t": 007} -> 7
{"t": 010} -> 10        (decimal ten — FP does not read this as octal)
```

come back as numbers in Flash's own `output.txt`, while Ruffle throws
`SyntaxError: Error #1132` on all three (`output.ruffle.txt`). Every other
non-grammatical form in the same test — `+5`, `.5`, `5.`, `0x1F`, `0b101`,
`1_000_000`, a full-width `５` — throws in Flash as well as in Ruffle, so the
relaxation is precisely and only "a digit run may start with `0`".

**Decision: follow Flash.** `jp_value`'s integer-part scan
(`SWFModernRuntime/src/avm2/avm2_json.c`) accepts a leading zero; nothing else
in the grammar moved. Two reasons beyond the oracle:

* It is strictly more permissive, so no SWF that worked in Flash can start
  failing on it — the opposite direction (adopting serde's reject) would make
  real content throw where Flash returned a number.
* It is also what keeps `json_parse_numbers` line-index aligned with
  `output.txt`. Throwing on those three rows inserts nine trace lines and
  shifts every later line, which is what kept the row out of `ruffle_matched`
  even after the frame and integer-wrap fixes landed: Ruffle's own output is
  shifted by a *different* amount (it additionally rejects the out-of-f64-range
  literal `1.7976931348623159e308`, which Flash and we both return as
  `Infinity`), so the two shifts do not cancel.

The row is `ruffle_matched` with four residual diff lines, all of them in
already-dispositioned families: Flash printing `Infinity` for `DBL_MAX`
itself, and the 17-significant-digit subnormal/denormal spellings
(`5e-324` → `4.9406564584124654e-324`, `1.1754944e-38` →
`1.1754943999999998e-38`) that `number_to_string` already owns, plus Flash's
lower-precision `strtod` on a 270-digit literal. Not added to
`ignored_tests.txt`: the row counts as an effective pass.

---

## SWF4 `setProperty` with an unparseable string: Flash abandons the set, Ruffle stores 0

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 == the gnash golden for `swf4opcode`, and the row passes. Capture: `ruffle-tests/policy/captures/b1/from_gnash_misc-swfc.all_swf4opcode.txt`.

**Test**: `from_gnash/misc-swfc.all/swf4opcode` (2026-09-11, session 19)

**Our behaviour matches Flash.** In SWF4, `setProperty(_x, "not a number")` leaves
the property untouched. Ruffle instead runs `parse_float_impl` in its non-strict
SWF<5 mode and folds the resulting NaN to `0.0` (`core/src/avm1/value.rs:970`),
storing 0 — which is why this test ships as `known_failure` with an
`output.ruffle.txt`.

**Example diff** (`swf4opcode.sc:239`, ours vs Ruffle's expectation):

```
ours/Flash: PASSED: /mc1.x == 100
Ruffle:     FAILED: expected: 100 obtained: 0
```

**How this nearly went wrong**: session 19's twips-quantizer fix routed ALL
strings through the strict SWF5+ parse that `set_property_values/swf5-7` needs,
which silently imported Ruffle's SWF4 rule too and moved this test from `pass` to
`ruffle_matched`. That is a REGRESSION even though the effective count does not
change. The fix gates the strict parse to SWF5+, so SWF4 keeps prefix-parsing
(`"10x"` is 10 there) and only SWF5+ yields NaN. The two goals were never in
conflict.

**Correction (s21, 2026-09-29).** The "`\"10x\"` is 10 there" clause above describes what
OUR SWF4 path does, not Flash: Flash's own oracle in `avm1/set_property_values/swf4` shows
`setProperty(_x, "10x")` ABANDONS the set (the property keeps its value), exactly like the
fully-unparseable case. Prefix-parsing may still be right for SWF4 arithmetic, but not for
`setProperty`. Tracked as part of the SWF4 `setProperty` arc (`polish-sweep-arc.md` §22.5).

**User ruling (2026-09-29): match Flash.** Adopting Ruffle's store-0 rule would promote
`avm1/set_property_values/swf4` to `ruffle_matched` (+1) only by moving `swf4opcode`
pass → `ruffle_matched`; that trade is declined. `set_property_values/swf4` stays failing until
a Flash-exact SWF4 `setProperty` arc lands.

**Landed (s32, w1-avm1-target-paths).** SWF4 `setProperty` now matches Flash and both rows pass; see the s32 entry on
target paths and SWF 4 `setProperty` at the end of this file.

**Decision**: keep Flash's behaviour. The version gate is the mechanism; a sweep
for a change to a version-gated coercion helper must be selected by SWF VERSION,
not by feature name (the original sweep covered `actionscript.all` and
`misc-ming.all` but not `misc-swfc.all`).

## AVM2 goto past the last frame: SWF ≤ 9 still runs the landing frame's script (Flash), Ruffle never does

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 == the golden over its full length (plus 3 overrun `enterFrame` lines past the cut), and the row passes. Capture: `ruffle-tests/policy/captures/b1/avm2_goto_queued_invalid_swf9.txt`.

**Test**: `avm2/goto_queued_invalid/swf9` (`known_failure = true` upstream; ships `output.ruffle.txt`).
Siblings `goto_queued_invalid/swf10` and `/swf11` are where Flash and Ruffle agree.

**Ruffle** (`display_object/movie_clip.rs` `run_goto`): *"gotoAndStop(9999) displays the final frame, but
actions don't run!"* `run_frame_internal`, the only writer of the queued frame script, is skipped when the
goto did not hit its target frame. That holds for every SWF version.

**Flash**: the same rule from SWF 10 on (swf10: `gotoAndPlay(999)` lands on frame 6, its script does not
run, the next tick wraps to frame 1). In SWF 9, Flash DOES run the landing frame's script:

```
Flash (output.txt):          Ruffle (output.ruffle.txt):
// gotoAndPlay(999)          // gotoAndPlay(999)
Entered frame 6              (no line: frame 6's script skipped)
// stop()                    enterFrame : currentFrame=1 ...
```

**Ours** (`avm2_display.c` `run_goto`, session 22 `w2-goto-collator`): re-arm `queued_script_frame` only when
`clamped == frame || ctx->swf_version <= 9`. Applying Ruffle's rule unconditionally moved swf9 to
`ruffle_matched`, a regression under rule 3 (KF test), so the SWF ≤ 9 arm was kept.

**Decision**: match Flash. swf9, swf10 and swf11 all pass.

## AVM2 `BitmapData.draw()` at stage quality LOW: Flash anti-aliases, Ruffle does not (pixel axis)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** "No Flash render" below is stale. FP32 LOW `draw()` of `bitmapdata_opaque` and `blend_scroll` equals their `flash_fixes` goldens with 0 outliers (vs the Ruffle originals: 2 and 87 px).

**Tests (pixel axis, Ruffle-rendered goldens)**: `avm2/bitmapdata_opaque` (`quality = "low"`, tol 0: 4 channels,
the four round-join corner pixels of a 2-px stroked rect, ours red 128 vs golden 255) and `avm2/blend_scroll`
(`quality = "low"`, tol 0: 296 channels on the rims of two `drawCircle` fills drawn into an opaque BitmapData).
Both were passes before session 22 and are fails after it, by decision.

**Ruffle** draws `draw()` with the stage quality's sample count (LOW = 1, `render/src/quality.rs`), so its
LOW goldens are aliased.

**Flash** anti-aliases `draw()` at any stage quality. Evidence: the Shumway acid pair
`from_shumway/acid/acid-bitmap-draw_quality_high` / `_quality_low` have **md5-identical, visibly AA'd Flash
goldens**, and Ruffle marks `_low` `known_failure` with `FIXME Even on low quality, Flash uses antialiasing here`.
There is no Flash render of the two tests above themselves, so the evidence for them is by mechanism, not by
golden (an optional Flash capture of `bitmapdata_opaque` pixel (9,9) would settle it first-hand).

**Ours** (session 22 `w2-draw-bigcap-aa`, CPU `draw()` 4x-sample AA): always anti-aliases, as Flash. The
alternative (`SWFRecomp-CC-history:SWFRecompDocs/plans/session22-fanout-reports/w2-draw-bigcap-aa-qualitygate.patch`, AA off at LOW) would keep both
rows passing and leave `_quality_low` failing — i.e. match Ruffle against Flash's own golden.

**Decision**: match Flash (user ruling 2026-09-29). Net pixel effect: +3 (`acid-bitmap-draw_quality_high`,
`_quality_low`, `acid-bitmapData-draw`) / −2 (the two rows above). The two rows stay visible fails; they are not
added to an ignore list (a disposition, not an accepted diff).

## AVM2 `applyFilter` ConvolutionFilter: Flash convolves, Ruffle copies (pixel axis)

> **B1 audit, 2026-11-28: CAPTURE-BACKED (follow-up).** `run_image.py` cannot run this SWF: `Test()` throws #1009 under the wrapper. A direct-mode FP32 screenshot (`tools/flash-oracle/direct_shot.py`) equals `output.expected.png` exactly (0 channels), and cell 7 is 5 035 channels off `output.ruffle.png`, the number this entry gives. Capture: `ruffle-tests/policy/captures/b1/avm2_bitmapdata_applyfilter_destpoint_edges.fp32.png`.

**Tests**: `avm2/bitmapdata_applyfilter_destpoint_edges` cell 7 (count 7, x 100..199 / y 100..199:
`ConvolutionFilter(3, 3, [0,-1,0,-1,5,-1,0,-1,0])` at destPoint (-10,-10)). The row is `known_failure` and does not
flip on this alone (other cells keep Flash-only blur edge semantics).

**Ruffle** has no convolution pass: `render/wgpu/src/filters.rs` lists `ConvolutionFilter` as unsupported, so
`core/src/bitmap/operations.rs::apply_filter` falls back to `copy_on_cpu(merge_alpha = false)`. `output.ruffle.png`
shows the unfiltered source in cell 7 (5035 channels off Flash).

**Flash** convolves. Model fitted to its golden (session 26 `w2-avm2-applyfilter-kernels`): taps read the
PREMULTIPLIED integer form; `channel = round(sum / divisor + bias)`; alpha is the centre tap's when `preserveAlpha`;
colour clamped to `[0, alpha]`; taps outside the source rect clamp to its edge (`clamp = true`) or read
`color`/`alpha` (`clamp = false`); and the output GROWS by the kernel reach (the golden fills the column and row just
past the source's right and bottom edges). This model gives 0 channels over tolerance 1 on cell 7.

**Ours** (`avm2_bitmap.c` `bd_convolve_source_region` / `bd_apply_convolution`): the Flash model. `clamp = false`,
`preserveAlpha = false`, a non-unit divisor and even-sized kernels follow the same formula. No Flash golden covers
them yet.

**Decision**: match Flash (rule 3). Cell 7 goes from 5035 channels to 0; Ruffle's copy is not replicated.

### `avm2/bitmapdata_applyfilter_blur` (image) — golden is Ruffle's own blur, cropped at the sourceRect (s26)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 3/3 byte-identical to the graded golden; images: 3 captured, 2 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

<!-- image-axis: avm2/bitmapdata_applyfilter_blur output -->

**Diff:** pass → fail after `w2-applyfilter-edge-growth` (39 351 outliers, max diff 238). The residual is the grown
ring at each cell's sourceRect edge.

**Why we match Flash and not Ruffle:** `git log --follow` on the golden shows 9 rewrites, each bundled with a Ruffle
blur change (`e73389aa7`, `b140029e9`, `c0e932422`, `7e96a2fda`, `4ac13de2f`, `1aa2ac28c`, `0076d6586`, `e14b92ae3`,
`2e721fdcb`), so the image is Ruffle's output. Ruffle crops `applyFilter` at the sourceRect. Flash grows the output
by the filter reach and reads the real source pixels beyond the rect: `avm2/bitmapdata_filter_sourcerect`'s Flash
golden, with the same sub-rect geometry, now matches at max diff 0, and `bitmapdata_applyfilter_destpoint_edges` flips
to pass.

**Decision:** match Flash (user ruling 2026-09-29, Flash over Ruffle). **Prune criterion:** a Flash capture of this
SWF (s26 local oracle request) re-grades it.

**s27 Flash capture** (`SWFRecomp-CC-history:SWFRecompDocs/plans/flash-oracle-captures/bitmapdata_applyfilter_blur/flash.png`, Flash Player
32 LNX, `--screen`, quality low; screen == draw()): it confirms the grown-output blur model. The trace is
byte-identical to `output.txt`. The capture cannot replace the golden as is, because its "Ruffle" text band renders in
Flash's device serif, where the golden has Ruffle's default font (with_default_font has no Flash equivalent). **Updated
prune criterion:** a golden built from the Flash capture with the text band masked out, or a fixture twin without that
field.

**s27 w2 re-measure (`cceb5133a` PASS_SCALES growth, `w2b-filter-kernels-residual`; lavapipe, CI-identical before
leg):** against the Ruffle golden the row moved 39 351 → **47 515** outliers (max diff 238 unchanged) because Flash's
grown band is now reproduced (each side grows `ceil(PASS_SCALES[q-1] * blur / 2)`, so `(3,3,4)` grows 5, `(5,5,3)` 7,
`(10,1,15)` 4 in y). Against the Flash capture, ours has **0 px over diff 1 outside the three text bands** (rows
87–104, 305–323, 523–545, one per cell row); all 17 231 px over 1 sit inside them (Flash's device serif vs the
golden's Ruffle default font). The Ruffle golden is 65 735 px over 1 off the same Flash capture. **Scope of this
image-axis disposition:** `avm2/bitmapdata_applyfilter_blur output` at up to ~47.5 k outliers vs the Ruffle golden,
max 238. A count materially above that, or any ours-vs-`flash.png` difference over 1 outside the three text bands,
is NOT covered: re-triage the blur path.


## AVM1 typing into an HTML TextField at index 0: Flash keeps the run's format, Ruffle drops it (`c0=0`)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/1 byte-identical to the graded golden (`regression/avm1_edittext_html_typed_runs` with `--type CD --type-after "before:"`, 2/2 runs; capture `ruffle-tests/policy/captures/b1/regression_avm1_edittext_html_typed_runs.typed.txt`). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Test:** `regression/avm1_edittext_html_typed_runs` (s26 fixture, held until a Flash capture existed; landed s27).
`input.json` types "C" at the end of an HTML field holding red runs, then "D" at index 0.

**Diff (Ruffle test runner vs Flash):**
```
- changed: text=DABC c0=16711680 c1=16711680 c2=16711680 n=4
+ changed: text=DABC c0=0 ...
```

**Flash** (Flash Player 32 debug projector, LNX 32,0,0,465, XTest typing; 3/3 identical runs;
`SWFRecomp-CC-history:SWFRecompDocs/plans/flash-oracle-captures/avm1_edittext_html_typed_runs/output.flash.txt`) is byte-identical to the
fixture's analytic `output.txt`: a character inserted at index 0 takes the format of the run it is inserted into.
Ruffle's `replace_text` at index 0 gives the new character the default format (`c0=0`).

**Ours** matches Flash (the s26 `a18a9cc61` insert path).

**Decision:** match Flash (user ruling: Flash over Ruffle). The fixture's golden is Flash's output. **Prune
criterion:** Ruffle's `replace_text` inherits the run format at index 0.

## AVM1 `BitmapData.applyFilter` onto an OPAQUE target, and live PlaceObject3 ColorMatrix caches (s27 w2b-avm1-applyfilter-flash)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: the traces of `regression/avm1_applyfilter_{blur,glow,bevel,convolution}` are 4/4 byte-identical to their FP32 goldens. The image halves were not re-run; the entry cites its own captures. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests** (all `regression/`, Flash Player 32 goldens captured by the coordinator, archived under
`SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/w2-local-oracles/w2-applyfilter-cm/`):
`avm1_applyfilter_{blur,glow,bevel,convolution}` (trace + image), `avm1_po3_color_matrix_live{,_nested}` (image).

**Flash** (what we now implement; Ruffle at `1e604fa87` does none of it):
1. `applyFilter` of a DropShadow / Glow / Bevel / GradientGlow / GradientBevel onto an **opaque** BitmapData returns
   **-6** and leaves the target untouched (`opaque ret -6`, every probe `-1`). Ruffle applies the filter and returns 0.
   (The AVM2 analogue is Error #2077, already implemented in `avm2_bitmap.c`.)
2. A **Blur** into an opaque target stores the premultiplied word *with* its alpha: `getPixel32` reads `0x6B640005`
   where the transparent twin reads `0x6BEE000C`, and `0` on the empty grown rim; the display ignores that alpha (the
   rim draws black). Ruffle forces alpha 0xFF (`dop 20,20 -16777216`).
3. A live (unfoldable) PlaceObject3 ColorMatrix-only entry is **not pixel-snapped** (quadrant 4: a rect at x 110.5
   covers 110..169, its half-covered rim at the full `(255,127,127)`; Ruffle snaps to 111..169), and an **alpha
   bias tints empty texels** inside the cache rect `floor(xmin)..floor(xmax)` (quadrant 2: the 20 px gap between two
   bars, plus column 170 / row 50, read `(127,127,255)`; Ruffle leaves them white).

**Decision:** match Flash (user ruling). The two `avm1_po3_color_matrix_live*` goldens were Ruffle-exporter PNGs and are
replaced by the Flash capture. Example (before → after the change, vs Flash): `avm1_po3_color_matrix_live` 1000 px /
max 128 → 0.

## `visual/filters/blur_quality` (image): the golden is not Flash, and ours is pixel-identical to Flash (s27 golden-provenance)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 3/3 byte-identical to the graded golden; images: 3 captured, 2 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Test:** `visual/filters/blur_quality`

<!-- image-axis: visual/filters/blur_quality output -->

**Diff (ours vs the upstream golden, CI `dc5d2936a`):** 205 332 outlier channels at tolerance 6, max diff 9. Every
one is in the quality ≥ 7, even-size cells (ACCEPTED_DIFFS Category 2 has the s26 analysis).

**Flash:** the s27 golden-provenance sweep captured this SWF in Flash Player 32 LNX (wrapper `draw()`, tick 1, quality
from `test.toml`). Our CI render (`origin/ruffle-image-results` `3c450b5c0`) equals that capture **exactly**: 0
channels over tolerance 6, max diff 0. The upstream golden is 342 229 px off Flash (max 9). The sibling
`visual/filters/blur_fractional` golden is Flash-exact. That settles s26's "the two goldens contradict each other": the
`blur_quality` golden is the wrong one. Its upstream history begins at `5f840bf103` "tests: Add a visual test for blur
filter quality" (2023-07-24) and has no Flash-reference commit. Evidence:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/golden-provenance.md` (table row plus the re-priced board), Flash PNG
`golden-provenance/visual__filters__blur_quality__output.png`.

**Decision:** match Flash (Flash over Ruffle). Since 2026-12-23 the row is graded against Flash (`flash_fixes`): the
Windows and Linux FP32 captures are identical and ours equals both, so the image passes. Captures:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w3-local-oracles/pixel-provenance/`.

**Scope of this image-axis disposition:** `visual/filters/blur_quality output` at up to ~205 k outliers / max diff 9
against the golden. Any ours-vs-Flash-PNG difference over tolerance 6 is NOT covered: re-triage the blur path.

**Prune criterion:** upstream replaces the golden with a Flash reference (then the row passes outright), or our render
drifts off the Flash PNG.

## JPEG chroma upsampling: Flash's IJG-v7+ DCT-scaled decode vs Ruffle's triangle filter (pixel axis)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 2/2 byte-identical to the graded golden; images: 2 captured, 1 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

<!-- image-axis: from_shumway/acid/acid-color-0 output -->

**Test (pixel axis, Ruffle-rendered golden):** `from_shumway/acid/acid-color-0` (`quality = "low"`, tolerance 3,
max_outliers 3). It passes at 3/3 with the old stb_image decode and fails at **1138 / 3** with the s27 Flash-faithful
decoder (`SWFRecomp/src/jpeg_flash.cpp`, s27 `w2-jpeg-flash-decode` + `w2b-jpeg-refine`). Every new outlier lies in the
DefineBitsJPEG3 footprint (x 8–249, y 388–498: a 500×500 4:2:0 JPEG with alpha, drawn minified and unsmoothed at
quality low).

**Ruffle** decodes with the `jpeg-decoder` crate: libjpeg-6b-style "fancy" triangle chroma upsampling and rounded
YCbCr→RGB, i.e. stb-like. That is why stb sat on the golden.

**Flash** (Flash Player 32 LNX 32,0,0,465 capture of this SWF, quality low; draw() wrapper,
`SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/w2-local-oracles/w2-jpeg-flash-decode/acid-color-0/flash.png`) decodes
the way IJG v7+ does: chroma upsampled by a 16×16 IDCT, truncating colour (bit-exact on the Flash golden of
`bitmapdata-clone`). On the 15 836 footprint pixels where the two decoders differ (same box, lavapipe, s27
`w2b-jpeg-refine`):

| | closer to Flash | exact = Flash | sum \|RGB − Flash\| | > 3 vs Flash |
|---|---|---|---|---|
| stb decode (= the Ruffle golden; 1 px > 3 apart) | 3 300 px | 992 | 89 326 | 2 647 |
| **Flash decode (ours)** | **5 441 px** | **1 978** | **85 251** | **2 567** |

(7 095 ties.) Whole footprint vs Flash: golden 2 963 px > 3, ours 2 887. The rest of the footprint gap is texel
choice in Flash's quality-low minification (max 186, same in both legs), not decode.

**Decision:** match Flash (user ruling, Flash over Ruffle). The row stays a visible pixel fail; it is not added to
an ignore list. **Prune criterion:** a Flash-made golden for this row (the capture above, once its whole frame is
checked against our render), or Ruffle adopting a DCT-scaled decoder.

## s27 golden swaps: five Ruffle image goldens replaced by Flash Player 32 captures (`ruffle-tests/flash_fixes/`)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 7/7 byte-identical to the graded golden; images: 7 captured, 7 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

<!-- image-axis: visual/simple_shapes/strokes/scale output -->
<!-- image-axis: avm2/graphics_draw_path output -->
<!-- image-axis: avm2/bitmapdata_opaque output -->
<!-- image-axis: avm2/blend_scroll output -->
<!-- image-axis: visual/definefont4 output -->

**Tests (pixel axis):** the five rows below. Their upstream `output.expected.png` is not Flash Player 32 output on
either OS. The s27 golden-provenance sweep (round 2, goal 4; `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/golden-provenance.md`)
captured each one with the real FP32 debug projector. The Linux and Windows captures are pixel-identical, and for
`strokes/scale` the root capture also equals the wrapper capture.

| test | golden vs Flash (px over tol) | ours vs Flash | note |
|---|---:|---:|---|
| `visual/simple_shapes/strokes/scale` | 3 589 | 7 797 | stroke scaling |
| `avm2/graphics_draw_path` | 28 | 387 | AVM2 quality=low: wrapper capture |
| `avm2/bitmapdata_opaque` | 2 | 4 (tol 0) | the swapped golden is confirmed in the harness: 4 channels, max 128 |
| `avm2/blend_scroll` | 87 | 195 | |
| `visual/definefont4` | 6 331 | 5 325 | embedded DefineFont4; we are closer to Flash than the golden |

Px values are round-1 numbers, from the goal-4 table.

**Decision (user, 2026-11-24):** "If we notice problems with the Ruffle tests, then one idea is to store a set of fixes,
and apply the fixes after redownloading the latest Ruffle tests. The goal is still to match Flash, not to match Ruffle."
The Flash captures are stored in `ruffle-tests/flash_fixes/` and copied over the downloaded goldens by
`apply_flash_fixes.py`, which runs at the end of `download_tests.sh`. None of the five flips to pass. Each now fails
against what Flash actually draws, which is the honest residual.

**Prune criterion:** an entry prints `UPSTREAMED` when upstream ships a Flash golden equal to ours. It prints `STALE`
when upstream changes the golden; then re-capture with Flash.

**Not swapped, and why:**
- `place_object_test` and `shape_test`: the wrapper and root Flash captures disagree by ~600 px. Swap to the root
  capture once our miss is under ~1k px.
- `bitmapdata_draw`: Linux ≠ Windows (device-font spacing).
- `MaskTest-2`, `captions`, `hardwrap`, `stylesheet`, `acid-text-5`: device text from an unreproducible host. The
  2026-11-24 ClearType-off Windows FP32 pass does not reproduce them either (golden-provenance.md §Round 3).
- `gradientTransform` and `acid-color` frame1: already Flash at quality HIGH.

## s28 trace-provenance: Ruffle trace goldens checked against Flash Player 32 (2026-11-25)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 6/8 byte-identical to the graded golden (the rest: `avm2/verify_method_info_duplicate`: blank lines only; `from_avmplus/as3/Types/Number/cos`: host libm). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

The s28 trace-provenance sweep (`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance.md`) ran the real FP32 debug
projector (`tools/flash-oracle/run_trace.py`, pinned direct mode, cross-checked `--no-pin`, a 20 s cap and the Windows
projector) over every non-passing and `ruffle_matched` trace row at results `e1425f417`. The Ruffle≠Flash trace
differences it confirmed are below. FP32 captures are in `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/`.

**Golden ≠ Flash, fixed through `ruffle-tests/flash_fixes/`** (Linux pinned ×2 == `--no-pin` == Windows):

| test | golden vs FP32 | ours vs FP32 | note |
|---|---|---|---|
| `avm1/goto_rewind_movieclip_replace` | golden has 1 extra last line, `Child A frame 1` | **0** (byte-identical) | After the frame-3 `gotoAndStop(1)` rewind re-places Child A at the same depth, FP32 does not run Child A's frame-1 script again. FP32 == `output.ruffle.txt`, so Ruffle is right and the golden is wrong. Expected move: `ruffle_matched` → pass. |
| `avm1/movieclip_hittest_shapeflag` | 3 lines: `hitTest(400,500,true)`, `(500,400,true)`, `(400,300,true)` are `false` in FP32, `true` in the golden | 9 lines (difflib) | The stage is 800 px and the points are on-stage. The same-frame stale shape-hitTest matrix behind it is implemented (s28 `w2-hittest-shape-stale`, refined 2026-11-29: see the §s28 entry). The row stays `output_mismatch` on its accepted Cat 8 lines, graded against Flash. |

**Golden ≠ Flash, documented and not fixed.** These depend on the uncaught-error log convention, which is a harness
decision for the coordinator:
- `avm2/slot_holes_fail`, `avm2/slot_id_exceeds_trait_count`: the golden is empty, because Ruffle's test framework does
  not compare uncaught errors (see the test.toml notes). FP32 logs `VerifyError: Error #1107: The ABC data is corrupt…`.
  `slot_id_exceeds_trait_count` also logs `ReferenceError: Error #1065: Variable SlotTest is not defined.` Each error
  is followed by a blank line.
- `avm2/swz`, `avm2/loader_applicationDomain`: retired 2026-11-29 (the #2046 was an expired certificate); see [`RUFFLE_VS_FLASH_RETIRED.md`](RUFFLE_VS_FLASH_RETIRED.md).
- `avm2/verify_method_info_duplicate`: equal except for the blank line Flash logs after each uncaught error.

**Platform splits (the golden is Windows FP32; Linux FP32 differs).** No fix: the golden is a Flash target. (Since 2026-12-24 `cos`,
`Math`, `ASnative`, `Camera` and `Microphone` are graded against Linux FP32: s32 entry at the end of this file.)
- `from_avmplus/as3/Types/Number/cos`: `cos(Number.MAX_VALUE)` follows the host libm. Linux == `output.ruffle.txt`.
- avmplus `e15_9_5_10_10`, `e15_9_5_10_11`, `e15_9_5_35_1`: for pre-2007 dates, Windows FP32 applies current US DST
  rules and Linux applies historical tz rules.
- gnash `Math-v5..8`: Linux == Ruffle's output.
- gnash `ASnative-v5..8`, `MovieClip-v8` (blendMode `darken` vs `normal`), `TextFormat-v8`,
  `argstest-v6`, and `Microphone-v6..8` / `Sound-v6..8` / `soundchannel_soundcomplete` (no
  audio or mic device on the Xvfb host).
- `html_text_img_parsing` (#2124 vs #2035), `loader-events` (Linux adds 4096/8192
  progress chunks), `flash_text_TextField2`, `asnative_instrument`.
- Not platform splits after all (s32 w1-platform-rows): gnash `MovieClipLoader-v7/8` and `uncaught_errors_stringified`. Both
  were gaps in our runtime.

**Recording host:** gnash `Date-v5..8` grade `output.fp10.txt`. FP32 (Linux == Windows) printed
`-6.77681005679424e+19` where the golden has `…748e+19`, on 3 lines. This is the host's time zone (US Pacific against
Central European), not a player version: see the s32 entry at the end of this file.

**Harness artifacts, not Flash differences.** Recorded so they are not booked as RvF:
- The pinned stub leaks `_global._quality` / `_global.PinStub` into `_global`-enumerating tests.
- A replaced `_level0` drops the frame-1 `_root.onLoad` (s28-coordinator finding).
- `_url` shows temp-dir paths.
- Single-frame dumps get cut at num_frames/fps + 2 s.
- Goldens made with `ErrorReportingEnable=1` need `--log-warnings` (`set_property_values/swf4`, `global_proto_decls*`),
  although their test.toml has no `log_warnings`.

**Prune criterion:** a fix entry prints `UPSTREAMED`/`STALE` from `apply_flash_fixes.py`. Drop a platform-split row if
upstream re-bakes the golden on Linux.

## s28 w2-glyph-quarter-snap: embedded glyph outlines snap to 1/4 px; slanted text-box borders are heavier and unshifted

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 3/3 byte-identical to the graded golden; images: 3 captured, 2 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests (pixel axis):** FLASH goldens `regression/avm1_edittext_{wordwrap_render, long_text_layout, tab_render,
tabstops_metric, border_subpixel, rotated_borders, rotated_glyphs}`, `text/br_at_start`. No corpus Ruffle-golden row
changes status (s28 w2-glyph-quarter-snap report: 330-comparison A/B, 9 moved, 0 pass -> fail outside the two
regression goldens swapped to Flash).

1. **Glyph outline snap (tag.c `tf_glyph_quarter_snap`).** Flash Player 32 snaps the scaled embedded-font glyph
   outline, glyph-local, to a 1/4-px (5-twip) grid and places it at the pen rounded to the same grid. A 117.19-twip
   square glyph draws 115 twips tall at 10 px (235 at 20 px). Ruffle draws the exact outline. Example (px > 2 vs the
   Flash capture): `avm1_edittext_wordwrap_render` 199 (Ruffle model) -> 23; `avm1_long_text_layout` 30 -> 16.
   Scope we implement: HIGH quality (MSAA > 1), embedded fonts, identity-matrix fields. Unpinned: quality LOW (the
   draw()-wrapper captures fit no single rule), scaled/rotated fields, AVM2 and DefineText (FLASH requests F2-F4).
2. **Slanted border hairline (tag.c `tf_border_line_segment`).** Ruffle draws a rotated/sheared text-box border edge
   as a 1-px minor-axis quad shifted by HALF_PX. Flash's ink across the edge is 1 + tan(theta)/2 px along the minor
   axis (15 deg 1.137, shear 26.6 deg 1.255, 30 deg 1.293; exactly 1.0 at 45 deg) and is centred on the line.
   `avm1_edittext_rotated_borders` L1 vs Flash 166744 -> 69309. Ruffle's own goldens agree better with this too:
   `visual/edittext/edittext_border_transform` .04/.06 outliers 16/15 -> 0/0 (tolerance 128).

**Decision:** match Flash (user ruling). Both differences are Flash-only fits; the AVM2 twin
(`avm2_display.c avm2_draw_border_line`) keeps Ruffle's model until a Flash capture of the AVM2 fixture lands.

### s28 w1b-rm-avm1-misc B8: watch_recursion goldens lost FP32's trailing spaces (2026-11-25)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 2/2 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

| test | Flash vs golden | ours vs FP32 | decision |
|---|---|---|---|
| `avm1/watch_recursion_swf6` | FP32 prints `  o2.prop: ` with a trailing space (1 line); the golden's trailing whitespace was stripped | **0** (byte-identical) | flash_fixes entry (golden = FP32 capture `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/avm1__watch_recursion_swf6.r1.txt`); expected `ruffle_matched` → pass |
| `avm1/watch_recursion_double_swf6` | same, 4 lines | **0** | same; expected `ruffle_matched` → pass |

## gnash action_execution_order_test12 (fp10): onEnterFrame of a clip removed later in the same tick

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 0/1 byte-identical to the graded golden (the rest: `from_gnash/misc-swfc.all/action_execution_order_test12`: equals `output.fp10.txt`). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Test:** `from_gnash/misc-swfc.all/action_execution_order_test12` (graded `output.fp10.txt`; Ruffle runs it as
`known_failure`). Flash 32 prints `output.fp10.txt` (trace-provenance: golden = Flash). Ruffle prints `output.fp9.txt`
line 17:

    FAILED: _root.enterFrameOrder: expected: "0+1+2+3+1+2+3+1+2+1+2+" , obtained: "0+1+2+3+1+2+4+3+1+2+5+3+1+2+1+2+"

Flash 10+ keeps the onEnterFrame queued for a clip at the start of a frame when that frame's timeline advance then
removes the clip (a parent's loop-back or a RemoveObject2), PROVIDED the clip has an onUnload function and no
PlaceObject clip actions. mc2.mc21 / mc1.mc12 / mc1.mc11 (removed by their parent's loop-back) and mc1 / mc2 (removed by
the root's RemoveObject2) all carry onUnload and fire. Discriminators, all FP32: regression/avm1_enterframe_removed_same_tick{,_swf7}
(b/s/k fire; n/t without onUnload and c with clip actions do not; SWF 7 == SWF 8), gnash action_execution_order_extend_test
fp10 (mc_blu fires; mc_red, onUnload + onClipEvent(load), does not), avm1/clip_events and avm1/movieclip_in_removed_button
(goldens = FP32: clip actions / no onUnload, no fire). Ruffle (`core/src/player.rs` `run_actions`) skips every queued
non-unload action whose clip is `avm1_removed()` or `avm1_pending_removal()`, which is Flash 9's behaviour.
Flash also runs a clip's onClipEvent(enterFrame) in the same exec-list walk as the onEnterFrame methods (the fixture's
`t EF, n EF, c clipEvent(enterFrame), s EF`).
**Decision:** match Flash 32 (s28 w2-test12-land: action.c `ef_removal_keeps_enterframe` + tag.c clip-event interleave).

## s28: `hitTest(x, y, true)` uses the clip's last-RENDERED bounds in the frame its transform changes

> **Refined 2026-11-29 (FP32 capture):** the stale part is the clip's MATRIX for the shape test, not the bounds. Flash rejects against the CURRENT bounds, then tests the shape with the pre-change matrix. A two-square probe separates the two models: the point in the new gap that was inside the old right square is `true`. The two models agree on every single-square line below. Tests and probes: `regression/avm1_hittest_shapeflag_stale_matrix` (FP32 golden), `SWFRecompDocs/upstream-comparison/2026-11-hittest-shapeflag.md`. **Implemented 2026-11-29** (doc §7): `action.c` `htPrevWorldMatrix` / `actionRefreshHitTestSnapshots` replace `actionHitTestStaleBounds`. The bounds gate is now the current one. The shape test uses the world matrix from the last tick boundary (the render) for a clip that was drawn, or the one at its first shape query this frame for a clip that was not. The Flash paragraph below describes the s28 model and is kept for the record.

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 2/2 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `avm1/movieclip_hittest_shapeflag` (lines 35/37/39), `regression/avm1_hittest_shape_stale_matrix`;
corroborated by gnash `actionscript.all/HitTest-v6/v7/v8` (`HitTest.as:66/67/73/140/141/142`, Flash-derived
expectations Ruffle fails).
**Evidence:** FP32 LNX debug projector, direct, pinned (== no-pin for the 640x520 probe):
`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/w1-local-oracles/w1-leads/`.

**Flash:** in the frame where `_root._x`, `_root._xscale` or the clip's own `_x` changes, `clip.hitTest(x, y, true)`
first rejects the (root-local → global, live `_root` matrix) point against the clip's world bounds as of the last
render, then runs the exact shape test with the live matrix. `hitTest(x, y, false)` and `localToGlobal` use the live
matrix. The next frame is consistent again. Probe phase B (`_root._x = 100`, square at root (100,100)-(200,200)):
`hit(150,150) shape=false bounds=true`.

**Ruffle:** `movie_clip.rs` `hit_test` maps the point through `_root`'s live matrix and calls `hit_test_shape` with
the live world matrix and live bounds: `shape=true` in phase B, `true` on the golden's lines 35/37/39.

**Decision:** match Flash (s28 w2-hittest-shape-stale `actionHitTestStaleBounds`; since 2026-11-29 the stale-matrix
model, `action.c` `htPrevWorldMatrix`). The golden is replaced
by the FP32 capture via `flash_fixes`. The row keeps its 6 ACCEPTED Cat 8 lines (our glyph/morph precision, = FP32 ≠
ours).

## Shape `hitTest(x, y, true)` on an exact edge: Flash counts the right and top edges in (2026-11-29)

**Tests:** `avm1/movieclip_hittest_shapeflag` line 41 (`(300, 400)` after the `_root` transform maps onto the old
donut's rightmost outer point; FP32 `true`). Probe: `SWFRecompDocs/upstream-comparison/2026-11-hittest-shapeflag-probes/p4/`
(`fp32.txt` = FP32 LNX debug projector, pinned direct; `ruffle.txt` = local exporter `0ddd12b6a`).
**Flash:** a point exactly on a Drawing-API fill's edge is inside on the right and top edges and outside on the left and
bottom ones, for straight edges (a square) and curved ones (an 8-curve circle) alike. x is half-open as `(x0, x1]`,
y as `[y0, y1)`.
**Ruffle:** the same on the square. On the circle it counts the left point in and the right and top points out.
**Ours:** static shapes (`shape_hit_test.c` `winding_number_line` / `_curve`) followed Ruffle's port with x mirrored
(`[x0, x1)`). Since `a3f7afda8` they use Flash's exact-edge rule.

**Follow-up probes p5–p8 (2026-11-29, same projector; `2026-11-hittest-shapeflag-probes/p5`–`p8`):** the exact-edge
rule is the visible part of a stage-space pixel model for Drawing-API fills:

1. The point is floored to stage twips and rounded to a whole stage pixel: half-to-even at SWF 8 (`100.54` tests as
   100, `100.55` as 101, `20.5` as 20, `131.5` as 132), half-up at SWF 6 and 7 (`p7v6`, `p7v7`: every switch at `.5`).
   gnash `HitTest-v6` line 75 (stage x 20.5, FP32 `true`) and `HitTest-v8` (the same point `false`) are this rule.
2. The fill's vertices are quantized to 1/4 stage pixel: an edge at 20.1 px (2 twips) acts as 20, one at 20.15 does
   not, and 20.9 acts as 21. That is why a circle's top point is inside: its apex becomes a short horizontal edge.
3. A point exactly on an edge takes the answer at the point nudged down and then left. Top and right edges are in,
   bottom and left out, and that holds in STAGE space: a clip rotated 90° is in on its world right and top edges.
   A slanted left edge running down-left is in.
4. Not modelled: on a 45° left edge FP32 misses the on-edge point on rows `floor(12.5k)` px below the edge's top,
   the apex included (p8 `u`, p5 `(500,70)`, p6 `u`); this looks like edge-stepping rounding.

**Ours (Drawing API, since this entry's follow-up):** `action.c` `htSnapStagePx` / `drawingTriHitStage` /
`drawingCmdWindingHitTestStage` implement rules 1–3 for committed and pending fills. p4 and p7 match FP32
byte-for-byte; p5, p6 and p8 differ only on rule 4's rows. Strokes still use the raw point and Ruffle's distance
test (FP32 differs: `regression/avm1_hittest_hairline` line 23, a point on a hairline over a fill's left edge, is
`false`). Static shapes have rule 3 only; whether they snap the point (rules 1–2) is unprobed. Ruffle was not run on
p5–p8.
**Decision:** match Flash.

## Display DropShadow at a fractional offset: Flash interpolates, Ruffle snaps to the nearest pixel (s28 w2-filter-residuals-land)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 5/5 byte-identical to the graded golden; images: 5 captured, 3 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Ruffle:** `render/wgpu/src/filters/{drop_shadow,glow}.rs` read the blurred layer through
`get_sampler(false, false)` (NEAREST) at the shadow offset, so a DropShadow at
`distance · (cos, sin)` lands on whole pixels (`floor(-off + 0.5)`).
**Flash Player 32:** reads the blurred layer at the FRACTIONAL offset, bilinearly.

**Evidence (FP32 LNX captures, coordinator-run):**
- `w2b_shadow_shape_a50` (s27 w2-local-oracles/w2b-group-alpha-triggers; now
  `regression/group_alpha_shadow_shape_a50` + AVM2 twin): DropShadow blur 4, 45°,
  distance 12 (offset 8.485 px). Nearest offset 8 reproduces our old render; bilinear at
  8.485 reproduces Flash at 0 px > 1. Row 50, x 105..111: ours (nearest)
  128/144/176/208/240/255/255, Flash 128/136/160/192/224/248/255. Old render 768 px (max
  20) off, now 0.
- `regression/avm1_runtime_filters` case D (8 px at 45°, bbox (43,173)–(168,253)): 1006 px
  (max 18) off, now 0 (max 1). `regression/avm1_nested_po3_filters`: 2872 channels (max 9)
  off, now exact at tolerance 2. Both are re-goldened from the Ruffle exporter to FP32.

**Implementation:** `tag.c filter_shadow_offset_px` / `render_filtered_core` /
`compose_chain_entry_to_layer`, `avm2_display.c avm2_render_filtered` and its chain
composer. The whole pixels are folded into the blur's pre-shift (floor), and the sub-texel
remainder goes through the composite's LINEAR sampler.

**Priced losses (Ruffle goldens; graded on the pixels the change moves, vs the archived
FP32 captures in SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/w1-local-oracles):**

| row | moved px | vs FP32 direct capture: Σ\|err\| before → after | px closer after / before |
|---|---|---|---|
| `visual/filters/drop_shadow` (`output`) | 13260 | 354061 → 280819 | 8769 / 4141 |
| `visual/cache_as_bitmap/edittext_scroll` `output.01` | 92 | 15200 → 11932 | 62 / 29 |
| `visual/cache_as_bitmap/edittext_scroll` `output.02` | 91 | 14959 → 11603 | 62 / 29 |

All three move Flash-ward. Both goldens are Ruffle renders that also depend on the
default font, so they stay far from FP32 in text either way.
**Decision:** match Flash. These rows are priced losses under this entry.

## gnash `simple_loop_test` (image): Flash pixel-snaps the 1-px outline; the Ruffle golden AA-straddles it (s28 n-stroke-snap)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 2/2 byte-identical to the graded golden; images: 2 captured, 1 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Test:** `from_gnash/misc-ming.all/loop/simple_loop_test`

<!-- image-axis: frames 1 2 3 5 6 7 only -->

**Diff (ours vs the upstream goldens, local graphics, `09b2c9130`):**
- frame1, 5: 242 outlier channels; frame2, 6: 482; frame3, 7: 722 (tolerance 1).
- Before the stroke snap these frames passed at 0.
- frame4 passes, as before.

**Flash:** ours now equals the s27 golden-provenance Flash Player 32 captures **exactly** on all six frames (0 px over
max diff 1; `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/golden-provenance/from_gnash__misc-ming.all__loop__simple_loop_test__frameN.png`).
Those six goldens were already graded "not Flash" (121/241/361 px off Flash, max 255). frame4's golden is Flash-exact
and still passes. The cause is Flash's thin-stroke rule:
- axis-aligned strokes of ≤ 1 px, 2 px or 3 px device width are drawn solid on whole pixels;
- Ruffle centres them on the edge with AA.

Rule and captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/n-stroke-snap-report.md` §1.

**Decision:** match Flash (user ruling: Flash over Ruffle). These image comparisons fail against the Ruffle goldens.
The trace row passes and is NOT ignored.

**Scope:** frames 1, 2, 3, 5, 6, 7 at up to ~722 outlier channels. Any difference from the Flash PNGs is NOT covered:
re-triage the stroke snap.

**Prune criterion:** upstream replaces these goldens with Flash references, or our render drifts off the Flash PNGs.

**Update (s28 snap-pixel-audit, 2026-11-25):** the six goldens are now swapped for the Flash Player 32 captures through
`ruffle-tests/flash_fixes/` (re-captured: draw() wrapper at quality low, Linux == Windows at 0 px,
`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/snap-pixel-audit/flash/png/`). Master (`00b35fa5e`) still equals them
exactly, so the six rows return to pass. This entry stays as the record of why the goldens differ.

## s28 stroke snap at quality LOW: 31 image comparisons lose a Ruffle golden while moving toward Flash (s28 snap-pixel-audit)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 36/37 byte-identical to the graded golden (the rest: `avm1/mouse_events_visible_enabled`: mouse input not injected); images: 37 captured, 23 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `avm2/symbol_class_conflict`, `from_shumway/acid/acid-chars`, `from_shumway/acid/acid-scale`, `from_shumway/acid/acid-text`, `regression/avm2_layer_group_alpha`, `regression/avm2_layer_group_erase`, `visual/blend_modes/add`, `visual/blend_modes/alpha_no_layer`, `visual/blend_modes/darken`, `visual/blend_modes/difference`, `visual/blend_modes/erase_no_layer`, `visual/blend_modes/hardlight`, `visual/blend_modes/invert`, `visual/blend_modes/layer_alpha`, `visual/blend_modes/layer_erase`, `visual/blend_modes/lighten`, `visual/blend_modes/multiply`, `visual/blend_modes/overlay`, `visual/blend_modes/screen`, `visual/blend_modes/subtract`, `visual/drawing_api/drawing_order`, `visual/filters/blur_size_grows`, `visual/filters/color_matrix`, `visual/filters/displacement_map`, `visual/filters/drop_shadow_angles`, `visual/opaque_background`, `visual/simple_shapes/gradients/focal_radial`, `visual/simple_shapes/gradients/gradients`, `visual/simple_shapes/layers`, `visual/simple_shapes/masks`, `visual/simple_shapes/masks_equal_clipdepth`

<!-- image-axis: output only; ours closer to (or level with) the Flash 32 capture than the golden-matching render was; any move away from the Flash PNGs is NOT covered -->

**Cause:** n-stroke-snap `09b2c9130` re-stages every timeline stroke in device space (¼-px width and centre, and
axis-aligned snap of 1/2/3-px strokes). Interim #2 (`947443a23`, built at `10a5b515a`) shows 51 pass → fail image
comparisons and 0 gains. Graded locally with `SWF_STROKE_SNAP=0` on and off: the stroke snap owns all 51 (off gives 0
vs the golden on every row except `drop_shadow`, whose default-font text differs by host).

**Goldens:** when this was written, none of these rows had a Flash-made golden. They are all "not Flash" in the s27 golden-provenance sweep, or
(for the two `regression/` twins) upstream Ruffle's `layer_alpha` / `layer_erase` goldens.

**Flash:** re-captured with Flash Player 32 at each test's quality (draw() wrapper; `--screen` for the 14 blend_modes and
the 2 layer_group rows). On the pixels the snap changed, ours now lands within 2 of Flash far more often than before.
Examples:
- `blend_modes/darken`: 593 vs 0 of 611 changed px
- `opaque_background`: 1388 vs 1 of 1390
- `focal_radial`: 3616 vs 0 of 3667
- `acid-text`: 833 vs 6 of 866

Whole-image outlier channels vs Flash, before → after: `add` 6344 → 5718, `darken` 8678 → 6966, `layer_alpha` 14103 →
12322, `opaque_background` 6248 → 3474, `focal_radial` 10366 → 3, `gradients` 6959 → 5874.

Neutral rows: `drawing_order` (1492 vs 1501 changed px within 2), `masks` ×2 (2/2), `displacement_map` (387/397) and
`layers` (1 px). `drawing_order`'s remaining gap is a separate geometry one: Flash's 3-px rect stroke is 2 px narrower
on each axis. Full table: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/snap-pixel-audit-report.md`.

**Not covered here:**
- the default-font `visual/filters/*` rows (`bevel` ×4, `drop_shadow`, `glow` ×3): host fonts make them ungradable;
- `avm1/mouse_events_visible_enabled`: input.json, no valid capture;
- `visual/filters/blur_scales_with_screen`: stage size;
- `from_shumway/acid/acid-gradient-2` and `from_shumway/doubleAndRegister`: these two move AWAY from Flash. They are a
  defect (the report's D1), not a priced loss.

**Decision:** match Flash (user ruling: Flash over Ruffle). These rows fail against the Ruffle goldens and are NOT
ignored. No flash_fixes swap: ours is not equal to Flash on any of them, and the two layer_group captures exist only
for Linux (the Windows harness has no screen mode).

**Prune criterion:** a row returns to pass, gets a Flash golden, or its render moves away from the Flash PNG (then
re-triage the stroke code).

## Unfiltered cacheAsBitmap: no pixel snap at quality HIGH (s28 w2-lowq-sample-point)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 3/3 byte-identical to the graded golden; images: 3 captured, 2 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Capture:** Flash Player 32 LNX, `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/w1-local-oracles/w1-avm2-vector-flash/lowq_sample_point.high.png`
(AS3 probe `w1-avm2-vector-flash-fixtures/lowq_sample_point/Test.as`, cell x 0-40 / y 120-160): a 25x25 shape with
`cacheAsBitmap = true`, no filters, at (7.5, 127.5).
- **HIGH:** columns 7 and 32 and rows 127 and 152 are half coverage (`(128, 213, 255)` over white): the cached bitmap is
  NOT moved to the pixel grid. Ruffle blits every cached bitmap with `PixelSnapping::Always` (rounded origin, so the
  shape covers 8..32 solid), and so do we (`tag.c cab_snap_delta`).
- **LOW:** pixels 8..32 solid. Both "snapped" and "not snapped, centre rule with the AS3 .5 tie excluded" fit, so LOW
  does not decide it.
**Consequence:** `visual/cache_as_bitmap/avm1_color` (HIGH, golden = Flash, failing 1200) is the no-snap rule (s26:
1200 → 230 max 1 with the snap dropped for unfiltered entries). The three rows that blocked it in s26/s28
(`cache_as_bitmap/scroll_rect`, `drawing_api`, `avm2_button`) are all quality LOW, so a HIGH-only no-snap does not touch
them. **Decision:** not changed in this slot (open lead: drop the unfiltered snap at `MSAA_SAMPLES != 1`, then re-grade
avm1_color and the HIGH cacheAsBitmap rows).

## s28 w2-loaded-shell-land: MovieClipLoader fires `onLoadProgress` twice per load (2026-11-25)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 2/5 byte-identical to the graded golden (the rest: `avm1/mcl_loadclip`: one trailing blank line; `avm1/mcl_mislabeled_target`: one extra onLoadProgress (load timing); `avm1/mcl_target_png`: one extra onLoadProgress (load timing)); images: 1 captured, 0 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Flash:** Windows FP32 fires `onLoadProgress` **twice** per MovieClipLoader load, `bytesLoaded == bytesTotal`
both times, whatever the target (SWF, text, JPEG). Linux FP32 adds one more event per 4096-byte read (I/O
chunking; the same Linux-only artifact as shumway `loader-events` in the s28 trace-provenance table).
**Ruffle:** fires it once for a clip/level target and twice only for a root replacement (`loader.rs`
`on_success_root_movie`, "For some reason, progress event is dispatched twice here").

| evidence | count |
|---|---|
| gnash `actionscript.all/MovieClipLoader-v7/v8`, **Windows** FP32 (`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/*.win1.txt`) | `Number of onLoadProgress runs: 4` over 2 loads (vars.txt, 4387-byte green.jpg); Linux r1: 5 |
| `avm1/mcl_replace_root_swf7_to_swf5/6` golden (Flash per trace-provenance) | 2 × `loaded=97 total=97` |
| `avm1/mcl_unloadclip`, Linux FP32 (`w1-local-oracles/w1-loaded-shell-residuals/mcl_unloadclip.flash32.txt`; 118-byte target, below one chunk, so Linux == Windows) | 2 (golden: 1) |
| `avm1/mcl_target_png`, Linux FP32 (4534-byte target) | 3 (golden: 1); Windows predicted 2 |
| `regression/avm1_mcl_load_tick`, Linux FP32 (child < 100 bytes) | 2 |

**Ours (since s28 w2-loaded-shell-land):** 2 for every load (`actionFirePendingLoadInits` Phase 1). This
matches Windows FP32 and every Linux capture below 4096 bytes. **Golden ≠ Flash, flash_fixes candidates** (our
output, = golden + one more `onLoadProgress` per load, is archived as the predicted golden in
`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/w2-loaded-shell-land-predicted-goldens/`): `avm1/mcl_unloadclip` (Flash capture ==
ours, byte-exact), `avm1/mcl_loadclip` (68-byte target, 5 loads), `avm1/mcl_target_png`, `_jpg`, `_gif87a`,
`_gif89a` and `avm1/mcl_mislabeled_target` (> 4096 bytes: need a WINDOWS capture). Until fixed these 7 rows grade
pass → `output_mismatch` against the Ruffle golden.



## AVM2 TextField selection background is tinted by the field's colour transform (Ruffle draws it untinted)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/1 byte-identical to the graded golden; images: 1 captured, 1 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

<!-- image-axis: regression/avm2_edittext_selection_cxform output -->

**Test:** `regression/avm2_edittext_selection_cxform` (hand-assembled ABC; 5 rows of "ababa", setSelection(1,4),
alwaysShowSelection: control / field cx red / field cx +blue / parent-Sprite cx magenta / focused field cx green).

**Flash Player 32** (LNX 32,0,0,465, direct, tick 2; `draw()` and the `--screen` grab are identical): the selection
rect is drawn under the field's full concatenated colour transform — the gap pixels read 0xFF0000 / 0x5555FF /
0xFF00FF / 0x00C800 on rows 1-4 (0x555555 on the control row).

**Ruffle** (`core/src/display_object/edit_text.rs` `render_selection_background_for_line` at `c2f7d24b7`):
`context.commands.draw_rect(color, selection_box)`; `CommandList::draw_rect` (`render/src/commands.rs`) takes no
colour transform, so the rect stays 0x555555 (unfocused) / 0x000000 (focused) under any tint.

**Ours:** `avm2_display.c avm2_render_text` draws the rects with the field's concatenated cx (`cxid`) = Flash. Our
render vs the Flash golden: 230 channels > 48 (glyph raster only); Ruffle's untinted analytic render: 5884 > 48.

**Decision:** match Flash (keep the tint). The fixture's `output.expected.png` is the Flash capture (tolerance 48,
max_outliers 500), so a regression to Ruffle's untinted rect fails by ~12x the budget.


## s28: PlaceObject onto an occupied depth — SWF 5 keeps both; and the "Failed to place" warning is Flash (ErrorReporting)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/1 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

- **SWF ≤ 5:** Flash 32 keeps BOTH objects placed at one depth, the newcomer BEHIND the occupant (gnash
  `place_object_test` xtrace `#passed: 7`; the same SWF with its version byte patched to 6/7/8/10 refuses, `#passed: 3`).
  Ruffle refuses at every version. We now match Flash (`tag.c` ng_under chain, s28 `w2-occupied-depth`).
- **The warning line:** `Warning: Failed to place object at depth N.` is printed by Flash's DEBUG player when
  `ErrorReportingEnable=1` (FP32 `--log-warnings` == `avm1/placeobject_occupied_depth`'s golden byte for byte; it prints
  it even on the SWF-5 keep-both path). Ruffle-authored goldens are captured that way (`log_warnings` defaults true);
  gnash goldens were captured WITHOUT ErrorReporting (they also lack Flash's other warnings). We keep printing it, and
  the 3 gnash rows get `log_warnings = false` via `flash_fixes` (test.toml) so it is stripped there.
- Evidence: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/w1-local-oracles/w2-occupied-depth/` and
  `…/w1-render-flash-headroom/` (2026-11-25). An earlier s28 note ("Flash never prints it") was a harness artifact
  (captures without ErrorReporting).

### s28 w2b-gnash-holds: gnash hidden-gap HOLDs answered by FP32 (2026-11-25)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/1 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

Oracle: FP32 LNX direct traces of `regression/avm1_gnash_flash_probes{,_v6,_v5}` (SWF 8/6/5; captures in
`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/w1-local-oracles/w1b-rm-gnash/`), plus the FP32 gnash goldens. Ruffle
fails every gnash row below (`known_failure`, `output.ruffle.txt` = Ruffle's own lines); we now match Flash.

| mechanism | Flash (FP32) | Ruffle | rows |
|---|---|---|---|
| B10 `Selection.setSelection` arg count | programmatic `setFocus(tf)` selects all: begin 0, end = caret = len. 3+ args: no-op. 1 arg: no-op while a selection exists; from "no selection" (begin -1) it applies `(a, end of text)` (avm1/selection, Flash golden) | 1 arg = `(a, INT_MAX)` always, extra args ignored | `Selection-v6..v8` |
| B11 NaN `==` | two NaNs are equal only if they are the same number atom (one variable read twice; the `NaN` global and `Number.NaN`); `0/0`, `"abc"*0`, `Number(new Number(NaN))`, `--"a"`, a pushed NaN literal, ... are all distinct | every NaN != every NaN | `ops-v5..v8` |
| B11b `Less2` with `""` | `"" < X` false and `X < ""` true for every non-empty X (`"" < "0"`, `"" < " "` false) | lexicographic | `ops-v5..v8` (ops.as:177) |
| P6 `String.prototype.valueOf()` | the STRING `"[type Object]"` | returns the prototype object | probe only |
| B2 `with` cap | 13 levels at frame level (all versions); 12 inside a SWF6+ function; 13 inside a SWF5 function; after a frame-level overflow a SWF6+ DefineFunction (type 1) called later in the script enters none (FITTED, lifetime unpinned) | no cap | `with-v5..v8` (frame part, landed `ace9d2f88`) |
| B6 SWF5 function `__proto__` | a function's creation-time `__proto__` is SWF6-flagged: SWF5 GetMember sees no `__proto__`, `valueOf`, `toString` on it (`constructor` stays visible), a function compares `== undefined` / `== null` and `isNaN(fn)` is false | visible | `Object-v5`, `Number-v5` |
| B19 SWF6 inherited setter | `a.m = v` calls an inherited addProperty setter hidden by flag 256 or 1024 (not 4096); writing an own property keeps flag 1024 (256/4096 cleared) | visible setters only; write clears all | `Global-v6` |

**Decision:** match Flash (user ruling). Unpinned parts are listed in `w2b-gnash-holds-report.md` §LOCAL ORACLE REQUESTS.
## Drawing-API strokes: Flash's device-space stroke rule (s28 n-drawapi-stroke-snap)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 3/3 byte-identical to the graded golden; images: 3 captured, 1 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `visual/drawing_api/cursor`, `visual/drawing_api/fills_and_lines` (image; quality LOW; Ruffle-made goldens)

Flash rasterises Drawing-API strokes like timeline strokes (n-stroke-snap rule): width in device quarter pixels,
exactly axis-aligned 1/2/3 px segments snapped to whole pixels, AVM1 thickness truncated to whole pixels, AVM2
rounded. Ruffle's goldens tessellate the nominal width and AA-straddle pixel edges. With the rule, `cursor` moves
from 399 to 200 px off the archived Flash PNG (`golden-provenance/visual__drawing_api__cursor__output.png`) but now
differs from its golden by 200 px; `fills_and_lines` stays as far from the Flash screen capture as before
(20166 → 20239 px of a mostly-different LOW frame) and differs from its golden by 394.

**Decision:** keep the Flash rule (Flash over Ruffle). Both rows are LOW quality, where w2-lowq-sample-point owns
the sample-point rule; re-grade them against Flash when that lands. Prune when either golden is replaced by a Flash
reference or our render matches the golden again.

**Also `avm2/stage3d_texture`** (image, LOW, Ruffle-made golden: "Driver: Dummy Ruffle driver"; graded in s28 interim
#5 `45750698566`): pass → fail, 2219 outliers (limit 117), all on the 5 buttons' `lineStyle(1)` + `drawRect` borders.
The AVM2 rounding rule moves the left border from x=4 to x=5 and the bottom border from y=393 to y=394. A Flash 32
capture (`run_image.py --screen`, Linux, LOW) draws those two edges at **x=5 and y=394**, the same as ours. Both depend
only on `PAD` and the stage size, not on font metrics. Flash does not render the Stage3D content and uses a different
`_sans` font, so the whole frame can't be compared. Same decision. Prune with the rows above.

### s28 lowq-recapture: quality=LOW image goldens that are not FP32 at LOW (2026-11-25)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 20/22 byte-identical to the graded golden (the rest: `avm2/loader_loadbytes_events`: host-path `loaderURL` lines only; `avm2/mouse_pick_dobj_mask`: mouse input not injected); images: 22 captured, 20 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

Oracle: Flash Player 32 at `--quality low`, using the wrapper's `draw()`, or `--screen` for the non-LAYER blends
`alpha_no_layer`, `erase_no_layer`, `layer_alpha` and `layer_erase`. Linux captures were byte-identical over 2 runs.
Windows `draw()` == Linux within each row's tolerance.
Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/lowq-recapture/png/`. Report: `…/lowq-recapture-report.md`.

The Ruffle goldens below are Ruffle renders at quality low: GPU pixel-centre sampling and the hardware-lerp
gradient ramp. FP32 LOW samples slanted fill edges at the scanline TOP. Its horizontal and vertical edges follow
the pixel-centre rule, and radial and axis-aligned linear gradients are painted at the pixel corner. The
w2-lowq-sample-point model reproduces this.

| test | cmp | golden vs FP32-LOW (channels > tol) |
|---|---|---:|
| `avm2/displayobject_mask` | output | 56 |
| `avm2/displayobject_scrollrect` | output | 428 |
| `avm2/graphics_bad_direct_commands` | output | 588 |
| `avm2/loader_loadbytes_events` | output | 188 |
| `avm2/mouse_pick_dobj_mask` / `mouse_pick_non_interactive_dobj_mask` | output | 177 / 168 |
| `from_gnash/misc-ming.all/morph_test1` | frame1–6 | 393 / 1563 ×4 / 760 |
| `visual/blend_modes/*` (14) | output | 5 465 – 13 763 |
| `visual/cache_as_bitmap/drawing_api` / `nested_rotation` | output | 1 798 / 387 |
| `visual/drawing_api/gradient_focal_point` | output | 28 805 |
| `visual/filters/color_matrix` | output | 16 717 |
| `visual/fonts/glyph` | output | 1 656 |
| `visual/simple_shapes/gradients/focal_radial` | output | 10 366 (ours with the model: 0) |
| `visual/simple_shapes/layers` | output | 1 759 |
| `visual/simple_shapes/gradients/gradients` (s28 lowq-corner-rule) | output | 6 959 (ours with the model: 3) |
| `visual/simple_shapes/gradients/reflect` / `repeat` (s28 lowq-corner-rule) | output | 644 343 / 649 083 (ours: 5 628 each) |
| `visual/opaque_background` (s28 lowq-corner-rule) | output | 6 248 (ours: 1 956) |

**Decision:** match Flash. The FP32 captures are stored as `flash_fixes` entries on branch `lowq-fixes`, to land
with the model. Rows not swapped (FP32 platform-dependent, device font, or load timing) are listed in the report, §6.

Also measured: three corpus goldens that an earlier audit counted as Flash at LOW are FP32 at **HIGH**.
- `from_shumway/gradientTransform`: direct pinned at LOW, 9 channels over tol 3.
- `from_shumway/acid/acid-color` frame1 and `acid/acid-bitmap-draw_quality_low`: the wrapper at HIGH PASSES; at
  LOW it does not.

We keep these rows' goldens (test.toml says low; see the report, §5).

## Flash quality=LOW gradient paint: corner sample, spread translation 255/256, snapped placement (s28 lowq-corner-rule)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 5/5 byte-identical to the graded golden; images: 5 captured, 4 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `visual/simple_shapes/gradients/{gradients,reflect,repeat,radial,focal_radial}`, `avm2/graphics_gradients`,
`visual/drawing_api/{fills_and_lines,gradient_focal_point}`, `visual/opaque_background`; fixture
`regression/lowq_gradient_orient_probe` (Flash 32 LOW golden, 71 cells).

**Flash 32 at quality LOW** (probe fits, pixel-exact except fixed-point ties; report
`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/lowq-corner-rule-report.md`):
- gradient paint is evaluated at the pixel's TOP-LEFT corner, for every linear orientation, mirror, skew and
  placement, and for radials;
- linear ramps read entry floor(256 t); radial and focal ramps read round(256 t);
- reflect / repeat spreads use the gradient matrix translation scaled by 255/256 (shape-local). On
  `gradients/gradients`' big reflect field that is a constant +1.52 ramp entries. Pad fills have no such term;
- in the main pass the object's device-pixel translation is rounded half-down for the paint (x.5 -> x, x.75 -> x+1);
  inside blend / filter layers it is not;
- an `opaqueBackground` rect fills device pixels floor(min) .. ceil(max) inclusive (applied to unsnapped entries;
  a cacheAsBitmap entry keeps its snapped rect, `visual/cache_as_bitmap/avm2_button`).

Ruffle's goldens at quality low use GPU pixel-centre sampling and the hardware-lerp ramp, so its reflect / repeat
goldens sit 640k+ channels away from FP32 (ours with the rules: 5 628).

**Decision:** match Flash (Flash over Ruffle). The affected goldens are swapped to the FP32 LOW captures on branch
`lowq-fixes`. Prune criterion: when a row's golden is a Flash reference, or Ruffle's LOW renderer adopts these rules.

## s29 LOW swap candidates: Windows FP32 check (s29 coordinator, 2026-11-26)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 5/5 byte-identical to the graded golden; images: 5 captured, 2 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `from_shumway/invalidClipDepth`, `from_shumway/acid/acid-filter` (swapped); `from_shumway/gradient`,
`from_shumway/acid/acid-gradient`, `from_shumway/acid/acid-gradient-0` (not swapped).

s28 lowq-corner-rule named five quality=low rows whose Ruffle goldens differ from the Linux FP32 LOW capture while our
LOW model is close to it (invalidClipDepth 0, gradient 16, acid-gradient-0 61, acid-gradient 1 686, acid-filter 104).
The Windows FP32 projector (`run_image.py --windows --quality low`, wrapper draw()) decides which are platform-stable.
Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/swapcheck-win/`.

| test | WIN vs LNX FP32 (tol 0) | golden vs WIN / LNX (tol 3) | decision |
|---|---|---|---|
| `invalidClipDepth` | byte-identical | 0 / 0 px, max 1 (tol-0 row) | **flash_fix** (ours == FP32) |
| `acid/acid-filter` | 0 outliers | 268 / 268 px, max 255 | **flash_fix** |
| `gradient` | 15 871 ch, max 8 | 15 873 / 15 897 px | keep golden: host-dependent (WIN ≠ LNX) |
| `acid/acid-gradient-0` | 49 151 ch, max 3 | 18 325 / 18 274 px | keep golden: host-dependent |
| `acid/acid-gradient` | 71 241 ch, max 8 | 4 378 / 3 916 px | keep golden: host-dependent |

The three gradient goldens are neither Windows nor Linux Flash, but Flash itself is not platform-stable on these
ramps (the s27/s28 WIN ≠ LNX radial/focal finding), so README rule 4 applies: no swap. They stay priced losses of the
s28 LOW model. Prune criterion: a platform-stable Flash reference for the gradient rows, or a decision to target one
FP32 host.

## AVM2 `BitmapData.paletteMap` reads `arr[i]`; Ruffle reads `arr[i-1]` (s29 w2-palettemap-land, 2026-11-26)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 2/2 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `regression/avm2_bitmapdata_palettemap_index` (our fixture, FP32 golden). The corpus row
`avm2/bitmapdata_palettemap_opaque` cannot see it (all 256 entries per array are equal and index 0 is never sampled).

Ruffle's AVM2 `paletteMap` builds each channel LUT with `arg.get_enumerant_value(i)`. For an `ArrayObject` that is the
enumerant `i-1` (`core/src/avm2/object/array_object.rs`, `get_enumerant_value`: `index.checked_sub(1)`), so Ruffle's
`lut[i] = arr[i-1]` and `lut[0]` reads undefined → 0. Real Flash Player 32 (LNX 32,0,0,465, coordinator capture
`SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w1-drift/palettemap_avm2_index.fp32.txt`) reads `arr[i]`:

```
identity arrays opaque: 0xFF102030            (Ruffle's arr[i-1] predicts 0xFF0F1F2F)
index zero transparent: 0xFFAA0000            (Ruffle predicts 0xFE000000)
identity arrays transparent half: 0x80102030
null red, identity rest opaque: 0xFF102030    (Ruffle predicts 0xFF101F2F)
Done
```

**Decision:** match Flash. `avm2_bitmap.c::bd_palette_map` reads `avm2_array_get(arr, i)`; the off-by-one is not
replicated. Our AVM1 arm (`action.c::bitmapDataPaletteMap`) and Ruffle's AVM1 arm both already read `arr[i]`. Prune
criterion: Ruffle's AVM2 `palette_map` switches to `arr[i]`.

## s29 skewed text box: Flash does not size-snap a sheared/rotated EditText box; HIGH coverage is 4 sub-scanlines x exact x (s29 w2-text-coverage-land, 2026-11-26)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 4/4 byte-identical to the graded golden; images: 4 captured, 3 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `regression/avm1_edittext_rotated_glyphs`, `regression/avm1_edittext_rotated_borders`,
`regression/avm1_edittext_rotated_color` (FP32 goldens); `visual/edittext/edittext_border_transform` .04 / .06 (Ruffle
goldens).

Ruffle's `EditTextPixelSnapping::apply` (edit_text.rs ~3614, quality != Low) rounds a skewed text box's size along its
snapped axis with `rint(s - 0.35)`: the `rotated_glyphs` shear field's C = 27.5 px becomes 27, so its slanted edge has
slope 27/55. Flash Player 32 (FP32 capture of `rotated_glyphs`) keeps the box unsnapped: the shear edge's per-row ink
repeats every 2 rows exactly (7+13 / 15+5 sixteenths), slope 0.5. Flash rounds the skewed box's corners to 1/4 device
px and composes glyph translations unrounded (rot30 glyph bottom 69.75 px; Ruffle's per-push whole-twip rounding,
`render/src/matrix.rs` `Mul`, gives 70.0). Flash's HIGH quality coverage is 4 sub-scanlines per row at y + j/4 with
exact horizontal coverage, n = round(16 cov), written as floor((dst (16 - n) + c n) / 16) with the exact colour byte;
Ruffle (and our old path) uses the GPU's MSAA. Evidence and fits:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-text-pixels-report.md` §2,
`w2-text-coverage-land-report.md`.

Example (`edittext_border_transform` .04, vs Ruffle golden): px > 2 181 -> 86, still pass (limit 20 outliers at its
tolerance). Our skewed AVM1 text now takes Flash's rule (`tag.c` `tf_cpu_cov_fill`), which happens to move the two
Ruffle-golden rows toward Ruffle too.

Also measured on W1 (not changed here): Ruffle colours embedded glyphs with `Fixed8::from_f32(c / 255)` (`font_like.rs`),
so 0xCC draws 203; FP32 draws 204 (W1 glyph interior 204,51,0). Our non-skewed paths keep the Ruffle multiply
(`TF_FIXED8_MULT`, s24 w2-text-pitch); the skewed coverage path uses the exact byte.

**Decision:** match Flash for skewed AVM1 text (landed). Prune criterion: Ruffle drops the size snap for skewed boxes and
adopts an exact-coverage rasteriser, or a Flash capture contradicts the rule.
## s29 w1-disposition-audit / w2-disposition-land: corrections and new Ruffle≠Flash entries (2026-11-26)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 3/3 byte-identical to the graded golden; images: 1 captured, 1 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

- **avm2/dependent_strings:** FP32 has no `ruffle::isDependent()`; each call traces `""` (capture
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/avm2__dependent_strings.r1.txt`). We match FP32
  exactly. flash_fixes swap → pass 83/83 (was mm 46/84 vs the Ruffle golden).
- `avm2/swz`, `avm2/loader_applicationDomain`: retired 2026-11-29 (the #2046 was an expired certificate); see [`RUFFLE_VS_FLASH_RETIRED.md`](RUFFLE_VS_FLASH_RETIRED.md).
- **avm2/bom, avm2/loader_load:** CORRECTION to "AVM2 dynamic-property enumeration order": FP32 order is
  nondeterministic; the golden is one run. The s29 coordinator's AS3 for-in fixture (`SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/
  w1-local-oracles/w1-disposition-audit/forin_order/flash.r{1,2}.txt`) shows a hash-scattered order that changes
  between two FP32 runs of the same SWF (4 of 7 key sets reorder) and ignores insertion order. Neither Ruffle's
  hashbrown order nor our insertion order is "Flash's order"; the rows are re-dispositioned as Flash-nondeterministic
  (ACCEPTED_DIFFS Category 12, kept ignored).
- **SWF5 Constructor Visibility (globals_swf5):** CORRECTION: FP32 shows LocalConnection/NetConnection/Video visible
  in SWF5 AND passes gnash `X == undefined` (the SWF5 Equals2 function rule). We now show them (s29 patch:
  `ensureGlobalInit` no longer sets `flash_flags = 0x0080` on them); `globals_swf5` pass 304/304, gnash
  `LocalConnection-v5` / `NetConnection-v5` / `Video-v5` stay pass 7/7. This was never a Ruffle-vs-Flash difference.
  The old entry is RESOLVED.
- **avm1/native_objects_swf6 line 56:** not a Ruffle≠Flash case either. FP32 prints `new TextField(): non-object:
  undefined` because SWF ≤ 6 names are case-insensitive and the test's earlier `createTextField("textField", …)`
  instance shadows the class. Fixed in `actionNewObject`; regression fixtures `avm1_textfield_ctor_shadow_swf6/7`
  (FP32 goldens).
## Two image goldens swapped to FP32 LOW: `text_field_mask`, `gradientTransform` (s29 w2-pixel-gaps-land, 2026-11-26)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 4/4 byte-identical to the graded golden; images: 4 captured, 2 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `visual/simple_shapes/text_field_mask`, `from_shumway/gradientTransform` (both `quality = "low"`).
**Evidence:** coordinator FP32 captures, new stub, Linux LNX 32,0,0,465 and Windows, byte-identical across hosts:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w1-pixel-flash-gaps/{text_field_mask,gradientTransform}{,.win}.low.png`
and `gradientTransform.high.png` (README in the same directory).

| test | golden → FP32 LOW | ours → FP32 LOW, master | ours → FP32 LOW, w2-pixel-gaps-land |
|---|---|---:|---:|
| `text_field_mask` (tol 0) | Ruffle render: 1 189 px / 2 378 ch, max 255 (the big embedded "W" glyphs) | 2 404 ch | **1 336 ch** (prototype A) |
| `gradientTransform` (tol 3) | Flash **HIGH** exactly (0 px vs FP32 HIGH); vs FP32 LOW 3 px / 9 ch over, max 15 | 3 ch over (max 21) | 3 ch over (unchanged) |

- `text_field_mask`: Ruffle draws this plain (non-FlashType) embedded-font field at LOW with sub-pixel pen positions;
  Flash LOW rounds the glyph pen to a whole device px (the same rule fits the FP32 LOW gnash goldens
  `place_object_test` / `shape_test` / `morph_test1`). Against the Ruffle golden the rule is a priced loss
  (630 → 1 738 ch); against Flash it is a gain (2 404 → 1 336).
- `gradientTransform`: the upstream golden was made at HIGH but the row runs at LOW; FP32 LOW differs from FP32 HIGH on
  3 ramp pixels. Our LOW render vs the HIGH golden was 6 ch over, vs Flash LOW 3 ch over.

**Decision:** both `output.expected.png` goldens are replaced by the FP32 LOW capture via `ruffle-tests/flash_fixes/`
(platform-stable, README rule 1). Both rows still fail; the residuals above are the honest Flash gap. Prune criterion:
upstream ships a Flash LOW golden (the entry then prints `UPSTREAMED`).
## AVM2 rm pool landed: Date capture host, debug `[file:line]`, freestanding `super`, interface aliases, `scrollV` (s29 w2-rm-avm2-land, 2026-11-26)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 6/6 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

Diagnosis: `SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-rm-avm2-report.md`. Landing report:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w2-rm-avm2-land-report.md`.

1. **Date capture host (15 avmplus `ecma3/Date` rows).** The goldens are FP32 output on a US-Pacific Windows host
   (current US DST rule applied to every year, e.g. `Fri Apr 3 17:00:00 GMT-0700 1970`), captured 2025-07-23 ~22:00 PDT.
   Ruffle's runner pins a fixed +5:45 with no DST for every test (`DeterministicLocaleBackend`). Coordinator FP32
   (`w1-local-oracles/w1-rm-avm2/e15_9_5_35_1.pst8pdt.fp32.txt`): Linux FP32 under host
   `TZ=PST8PDT,M3.2.0,M11.1.0` is byte-identical to the `e15_9_5_35_1` golden. **Decision:** emulate the capture host
   per test with the project-only `test.toml` keys `mock_timezone` (+ `mock_date_time` = the instant the golden prints),
   delivered as flash_fixes `kind: "toml"` entries; AVM2 `Date` applies DST per timestamp (`avm2_date.c`).
2. **FP debug-player `[file:line]` stack suffixes** (`avm2/try_catch_typed`, `event_handler_exception`,
   `coerce_property`, and `swz`'s securityError report). FP32 (`w1-local-oracles/w1-rm-avm2/try_catch_typed.fp32.txt`)
   prints `\tat Test()[Z:\tests\tests\swfs\avm2\try_catch_typed\Test.as:33]` and
   `\tat test_fla::MainTimeline/frame1()[test_fla.MainTimeline::frame1:1]`; Ruffle prints no suffix. The DebugFile
   string `root;pkg;file` is joined per avmplus `StackTrace::dumpFilename` (`\` if the string holds any backslash, else
   `/`; a `;` after a separator is dropped). **Decision:** match Flash; `try_catch_typed` gets a flash_fixes
   `output.txt` swap to the FP32 capture (pass → stays pass).
3. **`super` in a freestanding function** (`avm2/freestanding_superclass`): FP resolves against Object and prints the
   function; Ruffle raises VerifyError #1035. Match Flash.
4. **Interface aliases survive a shadowing slot** (`avm2/weird_superinterface_properties`): `c.f` is undefined but
   `(c as I).I::f` is still the base method in FP (Ruffle's own FIXME in `vtable.rs` `copy_interface_properties`). Match Flash.
5. **`scrollV` survives a TextField `height =`** (clamped to maxScrollV) (`avm2/edittext_getcharboundaries_culling`):
   the golden's scroll-4 block starts at line 3 for every height; Ruffle's `relayout` resets it. Match Flash.
6. **Slot-id VerifyError #1107** (`avm2/slot_holes_fail`, `avm2/slot_id_exceeds_trait_count`): upstream goldens are
   EMPTY by Ruffle convention (uncaught errors not compared). FP32 (`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/avm2__slot_*.r1.txt`)
   rejects the ABC (avmplus `Traits::buildBindings`: raw slot id > the trait block's `nameCount`) and logs
   `VerifyError: Error #1107…` (+ `ReferenceError: Error #1065: Variable SlotTest is not defined.`). flash_fixes
   `output.txt` swaps to the captures; we do not implement the check yet (lead O3), so both stay failing vs Flash.

Prune criterion: Ruffle adopts the FP behaviour (per item), or upstream re-captures the goldens.

## s29 LOW TSNAP golden swaps (s29 coordinator, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 5/5 byte-identical to the graded golden; images: 5 captured, 4 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `from_shumway/acid/acid-color` (output, frame1), `from_shumway/acid/acid-gc`, `from_shumway/acid/acid-gradient-1`.

Flash Player 32 at quality LOW snaps each placed object's device translation to a whole pixel per display-list level,
ties to even (s29 `w2-lowq-tsnap`, `1fcf2b1c1`; fixture `regression/lowq_tsnap_tie_probe`, FP32 golden). With it our
LOW render of these four comparisons equals the FP32 LOW capture at 0 channels. The Ruffle goldens (GPU pixel-centre
LOW, no translation snap) are 2 to 3 792 outliers away. Fresh FP32 LOW captures (LNX == WIN, 0 px; identical to the
s27 golden-provenance captures) in `SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w2-lowq-tsnap/`.

**Decision:** match Flash; goldens swapped through `flash_fixes` (4 entries). Prune criterion: Ruffle's LOW renderer
adopts the translation snap, or upstream re-bakes these goldens from Flash.

## s29 w2b-tabindex: `_root.tabIndex` raw-property mode (2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/1 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

- **avm1/tab_ordering_properties_tab_index_edge_case** (`known_failure`): FP32 prints `asdf asdf2 5 asdf3` (raw; capture
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w1-disposition-audit/tab_edge_corpus.flash.txt`); Ruffle
  prints `-2147483648 -2147483648 5 -2147483648` (`output.ruffle.txt`, its i32 setter always runs). Rule fitted on 13
  single-variable FP32 fixtures + 3 MTASC captures (`w1-local-oracles/w2-disposition-land/`, `L3b_tabindex*`): the
  timeline root has no native tabIndex accessor until a name lookup on the root misses its own properties (a read
  of `tabIndex`, an unresolved scope name, a prototype method call); a set before that makes a plain, sticky own
  property. Script-created clips coerce from the start, and a non-numeric value coerces to INT_MIN (Ruffle agrees
  on INT_MIN for strings/objects). We match FP32 (`action.c` `tabRootNoteLookup`, `actionSetMember` tabIndex block):
  rm → pass. Regression rows `avm1_tabindex_{fn2_root_raw,fresh_child_coerce,read_first_coerce,mtasc_class_main}`.
## goto target frame runs its children in TAG order (Ruffle runs the frame's DoActions first)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/1 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `from_gnash/misc-swfc.all/gotoFrameFromInterval`, `gotoFrameFromInterval2`
(both `known_failure = true` upstream; FLASH `output.txt`); regression fixtures
`avm1_goto_target_child_order_{normal,gotoscript,interval}` (FP32 goldens, s29
coordinator capture `SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w1-timers-goto/goto_*.r1.txt`).

A root goto (from a frame script or from a setInterval callback) whose target
frame is `DoAction A / PlaceObject2 c1, c2 (sprites with frame-1 scripts) /
DoAction B` runs, in Flash, `A, c1, c2, B` — the same tag order as a natural
advance into that frame. Ruffle (`movie_clip.rs` `run_goto`: "Finally, run
frames for children that are placed on this frame") runs `A, B, c1, c2`.

```diff
  (gnash, sc:67)
- PASSED: asOrder == 0+1+2+3+4+1+2+3+4+1+2+3+4+     (Flash: after the 15 clip lines)
+ FAILED: asOrder: expected ..., obtained "0+"      (Ruffle / us before s29: before them)
```

**Decision:** match Flash. `ng_executeGotoCatchUp` (swf.c / swf_core.c) marks its
inline target replay and the PlaceObject2 skip arms in `tag.c` run each
target-frame child's deferred init at its own tag position
(`ng_goto_inline_place_hook`). s29 w2-timers-goto-land.

## s29 MovieClip method rules: super() on a clip `this`, `meth` hook, `_width` sign, form BOM, blendMode 0/15, 16.16 rotation matrix (s29 w2-rm-avm1-gnash-land, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 3/3 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `from_gnash/actionscript.all/MovieClip-v5..v8`, `from_gnash/misc-ming.all/matrix_test` (FP32 goldens, all
`ruffle_matched` before: Ruffle's `output.ruffle.txt` carries the same wrong lines); `regression/avm1_mc_super_native_probe`
and `regression/avm1_rotation_matrix_fixed` (FP32 captures,
`SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w1-rm-avm1-gnash/`).

FP32 differs from Ruffle on six MovieClip rules (evidence: `w1-rm-avm1-gnash-report.md`, `w2-rm-avm1-gnash-land-report.md`):
1. `super(v)` from a plain function called on a clip calls `this.__proto__.__constructor__` with the clip as `this`
   (`U(7)` sets `u = 7`); with `Boolean`/`Number` the clip answers `Boolean.prototype.toString/valueOf` (resp. Number's)
   with the value; the wrong-type native and `String.prototype.toString` answer `undefined`; `String.prototype.valueOf`
   gives the clip path.
2. `MovieClip.prototype.loadVariables/getURL/loadMovie` call a user-replaced `this.meth(method)` once per call.
3. A `_width`/`_height` write resets BOTH negative scales to positive (`_xscale -50, _yscale -50, _height = 10` →
   `50, 50`); Ruffle keeps the signs.
4. The SWF6+ form loader drops a leading UTF-8 BOM (Ruffle keeps it in the first variable name).
5. `blendMode = 0` is ignored (keeps the previous mode); `= 15` is stored and reads back `""`.
6. A matrix rebuilt from `_rotation`/`_xscale`/`_yscale` reads back 16.16 fixed point (`cos 30° = 0.86602783203125`,
   90° multiples exact); Ruffle prints double trig (`0.866025403784439`, `8.74e-8`-class residues in `matrix_test`).

Example (`MovieClip-v6` `output.fp23.txt` vs our old output): `PASSED: mcm == 1 [./MovieClip.as:2257]` vs
`FAILED: expected: 1 obtained: 0` (×12), `PASSED: draw._yscale == 50 [./MovieClip.as:1520]` vs `obtained: -50`,
`PASSED: mc.toString() == "false" [./MovieClip.as:2596]` vs `obtained: ` (undefined).

**Decision:** match Flash (landed, `action.c`; rule 6 is read-back only, the renderer keeps its float matrix). Prune
criterion: Ruffle adopts the rule, or a Flash capture contradicts it.

## s29 LOW stroke raster golden swaps (s29 coordinator, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 3/3 byte-identical to the graded golden; images: 3 captured, 3 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `visual/drawing_api/drawing_order`, `visual/drawing_api/cursor`.

Flash Player 32 at quality LOW strokes with its own raster (s29 `w2b-lowq-stroke`, `6a27fc2e0`; fixture
`regression/lowq_stroke_probe`, FP32 golden): width rounded on the ¼-px grid, a thin minor-axis pen of
n = min(W, 4) px below 5.5 px, polygon above, the axis-band rule (n = 3 depends on travel direction), plus TSNAP
translation snapping. Ruffle's LOW goldens use its GPU stroker. Ours with the rule vs the FP32 LOW captures
(LNX == WIN, 0 px): `drawing_order` 12 784 → 3 016 channels; `cursor` 400 → 2 (golden 399 px off Flash).

**Decision:** match Flash; both goldens swapped through `flash_fixes`. Prune criterion: Ruffle's LOW stroker adopts
these rules, or upstream re-bakes the goldens from Flash.

## s30 acid-large FP32 LOW swap (s30 coordinator, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/1 byte-identical to the graded golden; images: 1 captured, 1 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Test:** `from_shumway/acid/acid-large` (quality LOW, 500 ticks, tolerance 11).

FP32 LOW (wrapper `draw()`, LAYER-only content) on Linux and Windows is byte-identical
(`SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/pre-launch-oracles/from_shumway__acid__acid-large.{lnx,win}.low.png`). The upstream golden is
Ruffle-made and is 178 720 channels over tolerance from Flash; ours at `2d40d3799` (TSNAP + LOW stroke raster) is
138 478. The row went pass → fail in s29 when TSNAP moved us toward Flash (priced).

**Decision:** match Flash; golden swapped through `flash_fixes`. The row passes since s31 `w3-minified-bitmaps` (LOW minified bitmap
fills): ours is byte-identical to FP32 LOW. Prune criterion: upstream re-bakes the golden from Flash.

## s30 AVM2 layer-group fixtures: Ruffle golden → FP32 `--screen` (s30 coordinator, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 2/2 byte-identical to the graded golden; images: 2 captured, 2 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `regression/avm2_layer_group_alpha`, `regression/avm2_layer_group_erase` (our fixtures; re-goldened in place).

Ruffle's exporter render (the old golden) is 13 763 / 11 979 channels (tol 2) from FP32 LOW `--screen`; ours is 4 268 /
2 143. The pre-launch `draw()` captures of these rows are invalid (ALPHA/ERASE are non-LAYER blends; draw vs screen =
82 531 channels), so the "~80 k layer-group compositing gap at LOW" read off them was an artifact.

**Decision:** match Flash. Prune criterion: none (our own fixtures).

## s30 w2-rm-avm2-land: eight AVM2 rules from `w1-rm-avm2`, plus pixelBounds, clip layers, two golden fixes (2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 12/13 byte-identical to the graded golden (the rest: `avm2/swf_9_goto_in_construct_frame`: equals the swapped golden over its 19 lines; the rest is overrun past the cut); images: 1 captured, 1 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

All goldens below are FP32 (s28 trace-provenance or the s30 coordinator captures in
`SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/w1-local-oracles/w1-rm-avm2/`). Every row is `known_failure` upstream: Ruffle
prints `output.ruffle.txt`, we now print Flash. Decision for each: **match Flash** (landed, s30
`w2-rm-avm2-land`). Prune criterion for each: Ruffle adopts the rule, or a Flash capture contradicts it.

1. **SWF ≤ 9 goto during the frame-script phase** (`timeline/swf_9_frame_script_dynamic_goto`). FP runs the target
   frame's script at the tail of the SAME frame-script cleanup drain (`LeafChild 2 frame2` right after `LeafChild 3
   frame1`); Ruffle's `run_inner_goto_frame` returns early for SWF ≤ 9, so it runs next tick after `Main frame2`.
   Ours: `avm2_display.c` `swf9_goto_cleanup_push` from `run_goto`.
2. **SWF ≤ 9 goto-placed children are constructed in the frame-script walk, before the parent's script**
   (`timeline/swf_9_event_goto_frame_script`, `avm2/swf_9_goto_in_construct_frame`). `MyChild Constructor` precedes
   `Main frame3`; `Calling/Called MyChild super` come after `Stopping Test at frame 2` and before `MyContainer
   framescript 1`, and `MyChild framescript 0` runs twice. Ruffle constructs them at the next Construct phase. Ours:
   `swf9_construct_goto_children` from `run_local_frame_scripts`.
3. **A timeline RemoveObject of an AS3 mask nulls the maskee's `mask`** (`from_shumway/MaskTest-3`); Ruffle keeps it.
   Scope (FP32 fixture `regression/avm2_mask_removal_script`): a SCRIPT `removeChild` of the mask, directly or via its
   ancestor, does NOT null it, and hiding / re-adding keeps it (Ruffle agrees there). Goto-driven removal: no capture.
   Ours: `run_remove_op`, timeline arm only.
4. **avmplus bugzilla 558863: SWF ≤ 10 `name in byteArray` throws ReferenceError #1069 for a non-index name it lacks**
   (`from_avmplus/regress/bug_558863_swf10`); Ruffle answers false (Ruffle issue 21224). Ours: `avm2_ops.c` `avm2_op_in`.
5. **PCRE multiline `^` never matches after a newline that ends the subject** (`from_avmplus/regress/bug_479786`,
   `"foo\n     bar\n\n    baz\n".replace(/^ */gm, " * ")` has no trailing ` * `). Ruffle's regex follows ECMAScript.
   Ours: `third_party/quickjs-libregexp/libregexp.c` `lre_exec_backtrack` (`REOP_line_start_m`).
6. **avmplus `MathUtils::parseInt` power-of-two re-read past 2^53, bug for bug** (`from_avmplus/as3/Math/e15_1_2_2`:
   `parseInt("1234567890123", 32)` = `38390726480134180`, the true value / 32). Ours: `avm2_value.c`
   `pow2_digit` / `avmplus_pow2_parse` from `avm2_string_to_int`.
7. **FTE: `createTextLine(prev)` on a line that already has a successor invalidates and unlinks the old tail**
   (`avm2/textblock_releaselines`: `line5` reads `invalid`, prev/next null). Ours: `avm2_text.c` `tb_do_create_text_line`.
8. **FTE: a surrogate pair is one atom; a GraphicElement is one U+FDEF char of a TextLine's raw text**
   (`avm2/textline_atom_index_at_char_index`). `GroupElement.text` still omits it. Ours: `avm2_text.c`
   `line_text_of` / `tl_atom_index_of` (+ `ce_text_of`, `tb_do_create_text_line`, `tb_recreate_text_line`,
   `tl_get_has_tabs`, `tl_get_atom_index_at_char_index`).
9. **Off-stage `transform.pixelBounds` = the transformed bounds × 5 on every component**
   (`from_shumway/avm2/flash/geom/transform/pixelBounds` line 2 `(x=0, y=0, w=500, h=500)`; FP32 fixture
   `regression/avm2_pixelbounds_offlist`: rect (0,0,100,100) at x=5,y=7 → `(x=25, y=35, w=500, h=500)`, scaleX 2 →
   w 1000, on stage the normal `(x=5, y=7, w=100, h=100)`, after `removeChild` the ×5 form again, empty → 0). Ruffle
   prints the plain bounds. Untested: an object inside an off-stage parent (we apply ×5 to the full concat). Ours:
   `avm2_display.c` `transform_get_pixel_bounds`.
10. **`getObjectsUnderPoint` never reports a timeline clip layer or anything it masks**
    (`from_shumway/timeline/nav/clipDepth`, FP32 6-frame capture == golden): `Masked: true` (empty result) both with
    the point outside the clip shape (frame 1) AND inside it (frame 2); after the clip layer is replaced by one that
    no longer covers the bar's depth, the bar is reported (frame 3, and frame 4's goto back to frame 1, which keeps
    the depth-1 clip with clipDepth 2). Ruffle reports the masked shape. Ours: `goup_clip_layer_hidden` from
    `doc_get_objects_under_point`. The golden covers 4 ticks (frame 4's script prints the last 2 lines), so a
    `flash_fixes` `kind: "toml"` entry raises `num_ticks` 3 → 4.
11. **`avm2/swf_9_goto_in_construct_frame` golden ends mid-tick.** FP32 (2 captures) prints the 20-line golden as an
    exact prefix, then a 6-line steady-state cycle that starts at `MyContainer enterFrame`; the golden's line 20 is the
    first line of a third tick (FP's next line is `MyOtherChild onEnterFrame`). `flash_fixes` `output.txt` = the FP32
    capture cut at the clean tick boundary after line 19, which `num_ticks = 3` covers (Ruffle's own file also stops
    before that `enterFrame`).

## s30 `avm2/array_sort_swf10_32bit` / `_64bit`: both goldens are Flash; the split is the HOST projector's bitness (2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/2 byte-identical to the graded golden (the rest: `avm2/array_sort_swf10_32bit`: the host-bitness split this entry describes). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `avm2/array_sort_swf10_32bit` (pass), `avm2/array_sort_swf10_64bit` (`ruffle_matched`). The two `test.swf`
are byte-identical (md5 `92e259984ee6…`).

FP32 (`SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/w1-local-oracles/w1-rm-avm2/avm2_array_sort_swf10_32bit.r1.{lnx,win}.txt`): the Linux
x86_64 projector prints the `_64bit` golden, the Windows projector prints the `_32bit` golden. The numeric sort compare
of a SWF10 Array depends on avmplus's atom width, so the result is a property of the player build, not a Ruffle≠Flash
difference. Ruffle fakes the 32-bit form and marks `_64bit` known_failure.

**Decision:** no golden swap (flash_fixes rule 1: LNX ≠ WIN; rule 4: host-dependent). We keep the 32-bit behaviour
(`_32bit` pass, `_64bit` rm). The +1/0 option, if ever wanted: a project-only toml host-emulation key on `_32bit`
(e.g. `mock_avm2_atom_bits = 32`) with 64-bit compare as the default (s28 `w1b-rm-avm2-sort64.patch`). Prune
criterion: none (a genuine Flash host split).

## s30 w2-lowq-land FP32 LOW grading (coordinator, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 5/5 byte-identical to the graded golden; images: 5 captured, 2 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

The LOW vertex-tie bias + field-local pen rule (`w2-lowq-land`) move six already-failing rows away from their
Ruffle goldens. Graded against FP32 LOW captures (`SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/w1-local-oracles/
w2-lowq-land/README.md` §2):
- `visual/filters/bevel`, `glow`, `drop_shadow_angles`: our render moves TOWARD Flash (LNX). Flash's own filter
  output is host-dependent (WIN ≠ LNX by 176–46 243 channels), so the goldens are kept (no swap).
- `visual/simple_shapes/overlaps`, `from_shumway/acid/acid-scale`: WIN == LNX; the Ruffle goldens are 1 795 /
  11 240 channels from Flash. Swapped to the FP32 LOW captures (`flash_fixes`). Both stay failing.
- `text/style_changes_in_html`: moves AWAY from Flash too (+904 channels at t16). A real priced loss of the pen rule;
  golden kept.
Decision: match Flash; land the rule (net Flash-ward), price acid-scale (+160) and style_changes_in_html by name.

## s30 ALPHA blend: a PAINTED alpha-0 child pixel erases the layer (w1-lowq-residues → w2-lowq-land, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 2/2 byte-identical to the graded golden; images: 2 captured, 2 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `visual/blend_modes/layer_alpha` (flash_fixes FP32 LOW `--screen`), `regression/avm2_layer_group_alpha` (twin).

The ALPHA child (shape 19: linear gradient alpha 0 → 1, padded, at world x 116..363) paints alpha 0 over world
x 116..124. FP32 multiplies the LAYER group by that 0 and erases the first "r" of all three logo rows. Ruffle's
`shaders/blend/alpha.wgsl` discards src.a == 0 (it cannot tell painted-0 from unpainted in its child surface), so the
upstream golden keeps the glyph; ours copies that (`render_webgpu.c` `fs_alpha_erase` / `fs_alpha_layer`). 2186 of
layer_alpha's 4268 channels vs FP32 at s30 launch (3772 after w2-lowq-land A + C; the 2186 is untouched). ERASE is
unaffected (a = 0 is a no-op there).

**Decision:** match Flash. Done in s32 (`render_webgpu.c` `fs_alpha_mark`: painted pixels leave a mark in the child layer), at LOW and
at HIGH (`regression/avm2_layer_group_alpha`, `_high`). Prune criterion: Ruffle's alpha blend
stops discarding painted alpha-0 texels.

## s30 LOW DefineFont2 advances round UP to a whole px, SWF 7+ only (w2-lowq-land → w2b-lowq-text, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 3/3 byte-identical to the graded golden; images: 3 captured, 1 equal to the graded golden. The rest differ from a Ruffle golden, as the entry states, or are harness-limited (see the table). Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `from_gnash/misc-ming.all/BeginBitmapFill` (golden = Flash, s27 provenance), `regression/lowq_glyph_probe_df2`
(FP32 LOW); counter-case `from_gnash/misc-ming.all/morph_test1` frames 2–6 (flash_fixes FP32 LOW).

At quality LOW, FP32 advances each glyph of an embedded DefineFont2 (em 1024) EditText by ceil(advance px)
(df2 probe at 12 px: steps 8,7,8,8,7,8,8,12,… = ceil(7.35, 6.60, 7.38, …); all 8 EditText-flag variants of
`w2-lowq-land-fixtures/lowq_adv_flags_probe` too). `morph_test1` (SWF 6) keeps the fractional advance although its
xtrace DefineEditText and DefineFont2 are byte-identical to `BeginBitmapFill`'s (SWF 8, ceils), so the switch is the
SWF version; `EmbeddedFontTest` (SWF 7) `textWidth` = the per-glyph ceil sum (w1-rm-avm1-gnash FP32 request 2) puts
the edge at 7. Ruffle never ceils (font_like.rs whole-twip truncation), so its LOW goldens of SWF 7+ DF2 text drift
left along each line.

**Decision:** match Flash. `tag.c` `textfield_glyph_render_cb_impl`: on for `g_swf_version >= 7`, LOW, embedded
em-1024 fonts (`SWF_TF_LOW_ADV_CEIL=0` kills it, `SWF_TF_LOW_ADV_CEIL_MINVER` moves the edge). The 7-vs-8 edge and
the SmallText-only question are open (w2b-lowq-text LOCAL ORACLE REQUEST 1, `w2b-lowq-text-fixtures/
swfver_ceil_probe/`). Prune criterion: Ruffle lays out SWF 7+ DefineFont2 text with whole-px advances at LOW.
## s30 `XML.prototype.load` on a non-XML receiver (s30 w2-rm-avm1-gnash-land, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/1 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `from_gnash/actionscript.all/LoadVars-v6`, `-v7`, `-v8` (LoadVars.as:183, 195-197).

`x = new LoadVars(); x.load = XML.prototype.load; x.load("vars.txt")`. FP32 (the corpus golden is Flash, s28
trace-provenance) returns `true` and delivers the response through the RECEIVER's `onData` (LoadVars: decode, then
`onLoad`, which sees `x['var2'] == 'val2'`). Ruffle (`core/src/avm1/globals/xml.rs:414`, `if let NativeObject::Xml(_)
= this.native()`) returns `false` and loads nothing; `output.ruffle.txt` prints `FAILED: expected: true obtained:
false`.

**Decision:** match Flash (landed: `builtin_xml_load` accepts any receiver; the XML DOM reset and `status`/`loaded`
slots stay XML-only, `aq_dispatch_xml_load`). A plain-Object receiver (no `onData`) is unprobed: it returns true and
fires nothing. Prune criterion: Ruffle drops the native check.

## s30 SetMember on a version-hidden native MovieClip.prototype member (s30 w2-rm-avm1-gnash-land, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 2/2 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Tests:** `from_gnash/actionscript.all/Sound-v5` (Sound.as:240-269); `regression/avm1_asnative_mc_probe_swf5`
(section B).

SWF5: `MovieClip.prototype.createEmptyMovieClip = ASnative(901, 0); createEmptyMovieClip('c1', 1)`. FP32 creates
`_level0.c1` (`w1-local-oracles/w1-rm-avm1-gnash/avm1_asnative_mc_probe/swf5.lnx.txt` line B: `typeof a2=movieclip`):
a script SetMember of the SWF6-tagged member clears (or bypasses) its version-hide flag. Ruffle keeps the attributes
on `set_local` (`script_object.rs`), so the bare call stays undefined and every later Sound check binds to `_root`
(`obtained: 76`).

Same row, second rule: in SWF5 a `Sound` bound to a clip loses the association on `removeMovieClip()` even when the
clip has an `onUnload` handler (Sound.as:268-269 `typeof(s2.getVolume()) == 'undefined'` PASSED in FP32; gnash marks
it `xcheck`). Ruffle keeps the binding through the deferred-removal window in every version.

**Decision:** match Flash (landed: `actionSetMember` clears the hide bits when the member still holds its native
stub; `actionCallFunction`'s `createEmptyMovieClip` SWF5 gate defers to the now-visible member;
`resolveSoundOwner` drops a pending-removal owner at SWF<6). Prune criterion: Ruffle clears attributes on
SetMember, or a Flash capture contradicts either rule.

## s30 ASnative(900/901, n) identity: fresh object per call at SWF6+ (s30 w2-rm-avm1-gnash-land, 2026-11-27)

> **B1 audit, 2026-11-28: CAPTURE-BACKED.** FP32 re-run: traces 1/1 byte-identical to the graded golden. Per-test table: [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md).

**Test:** `regression/avm1_asnative_mc_probe_swf6` (section D; FP32 golden `swf6.lnx.txt`).

FP32 SWF6: `ASnative(901,0) == MovieClip.prototype.createEmptyMovieClip` is **false**, and two `ASnative(901,0)` calls
compared are **false**; SWF5 prints true/true. Ruffle's side was not checked (no corpus row grades it); this is an
ours≠Flash record more than a Ruffle≠Flash one. **Decision:** match Flash (landed: `actionMCNativeByASnativeId` returns a fresh wrapper
of the stub at SWF6+, mapped back by `actionMCNativeStubOf`). Prune criterion: none.

## s31 AVM2 `rotation = NaN` on a mirrored unit matrix (s31 w1-avm2-transform, 2026-12-23)

**Test:** `avm2/displayobject_rotation_nan_mirrored` (`output.txt` is the Flash recording; Ruffle's own output is
`output.ruffle.txt`).

```
Flash, ours:   -1,0,0,1 -> -65536 0 0 65536      (matrix left alone)
Ruffle:        -1,0,0,1 -> 65536 0 0 -65536      (rebuilt with rotation 0)
```

The other two lines agree. A probe over 19 matrices gives the rule: `rotation = NaN` rebuilds the matrix as rotation 0 does, and the
only matrix read as a mirrored x scale instead of a half turn is `(a, 0, 0, d)` with a < 0 and d exactly 1 (d = 0.5 or 2 takes the half
turn). **Capture:** `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w1-local-oracles/w1-avm2-transform/rotation_nan_probe.lnx.txt`.
**Decision:** match Flash (`avm2_display.c` `cache_scale_rotation`). Prune criterion: Ruffle passes the row.

## s31 `drawGraphicsData` carriers (s31 w1-avm2-transform, 2026-12-23)

**Test:** `avm2/graphics_draw_graphics_data` (`output.txt` is the Flash recording).

Flash, matched by ours and not by Ruffle:
- a `GraphicsStroke` with a null `fill` clears the line; with a user class or `GraphicsEndFill` as `fill` it leaves the
  previous line in force. Ruffle strokes black for all three.
- a stroke of thickness 0.5 adds nothing to the bounds (Ruffle: 0.25 px each side).
- a `GraphicsShaderFill` with a null shader throws #2007, and the #2007 traces show the inner `beginFillObject()` /
  `beginStrokeObject()` frames.

Flash, matched by neither: a stroke of 255 px around a 40 px square with no fill is **not** hit at the square's centre
(6 lines, `hit=false`). The rule behind it is not known. **Decision:** `ruffle_matched`; completion is the probe
`thick_stroke_hit_probe` in the same report. Prune criterion: Ruffle adopts the rules above.

## s31 Embedded fonts: SWF 8 and below match the exact style only (s31 w1-fonts-embed, 2026-12-23)

**Test:** `fonts/embed_name_font_info_brute_force` (upstream `known_failure`; its `output.ruffle.txt` differs on 264 of
801 lines).

An `embedFonts` field asks for a (name, bold, italic) face. In this SWF 8 movie FP32 finds only the face registered
under exactly that style: a name embedded as regular only (`d_r`) measures `textWidth` 40 for a regular request and 0
for bold, italic and bold italic. Ruffle (`core/src/library.rs` `FontMap::find`) falls back to another style in every
SWF version. In SWF 15 FP32 does fall back: `fonts/embed_name_lookup` (AVM1) gives 40 for a bold request on regular-only
names, and `fonts/embed_matching/fallback_preferences` (AVM2) pins the order.

**Capture:** FP32 reproduces `output.txt` exactly, 801 of 801 lines (`SWFRecomp-CC-history:SWFRecompDocs/plans/`
`session31-fanout-reports/pre-launch-oracles/new-rows-fp32/verdicts.txt`). The same SWF
relabelled 8 to 15 puts the edge at **9**: fallback in every version from 9 up. At SWF 8 a run in a missing style measures 0 on its own
(`<b>II</b>II` is 31, not 62), while the other runs keep their width (`w1-local-oracles/w1-fonts-embed/`).

**Decision:** match Flash. `ng_shared.c` `ng_embeddedFontStyleMissing` applies to `g_swf_version < 9`
(`NG_EMBED_STYLE_FALLBACK_MIN_SWF`). Not done yet: a field whose text is only partly in a missing style still uses the fallback. Prune
criterion: Ruffle gates `FontMap::find`'s fallback on the SWF version.

## s31 Gnash recordings cut at another tick (s31 w1-exec-order, 2026-12-23)

**Tests:** gnash `misc-ming.all` `ActionOrderTest3`, `ActionOrderTest4`, `RegisterClassTest4`, `PlaceAndRemove`.

These movies loop forever, and each golden is a finite Flash recording. Ruffle's `num_ticks` runs another number of loops than the
recording holds. FP32 (Linux and Windows) prints the golden as an exact prefix and then goes on. **Decision:** `flash_fixes` `test.toml`
entries set `num_ticks` to 10, 10, 8 and 192. **Capture:** `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w1-local-oracles/w1-exec-order/`.
Prune criterion: upstream changes `num_ticks`.

## s31 A function on a live clip runs on when its calling script's clip is gone (s31 w1-exec-order, 2026-12-23)

**Test:** gnash `misc-ming.all/action_order/action_execution_order_test` and its `__fp9` variant.

A frame script of a clip that is being removed calls `_root.note()`. FP32 runs the function (the canonical golden); Flash Player 9 stops
the script there (the fp9 golden). **Decision:** match FP32 for every row. The `__fp9` row is a priced loss: the runtime does not read the
player version (`SWFRecompDocs/plans/variant-grading.md` step 2 is deferred). Prune criterion: that step lands.

## s31 `BitmapData.merge` multipliers are not clamped, and an out-of-range `destPoint` merges nothing (s31 w1-bitmap-filters, 2026-12-23)

**Test:** `avm2/bitmapdata_merge` (`known_failure` upstream; FP32 == golden, 1235/1235 lines:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/pre-launch-oracles/new-rows-fp32/verdicts.txt`).

FP32 computes each straight channel as `(s * m + d * (256 - m)) >> 8` in wrapping 32-bit arithmetic and keeps the low
byte, for any `uint` multiplier (257, 513, `-1`, `0x80000000`). Ruffle (`core/src/bitmap/operations.rs` merge) clamps
the multiplier to 0..256. The rectangle's edges round half to even (NaN is 0, out of range saturates) and a negative
size swaps them, so `w=-2` merges 2 columns. A `destPoint` coordinate that is NaN, infinite or outside int32 merges
nothing.

**Decision:** match Flash (landed: `avm2_bitmap.c` `bd_merge`, `merge_channel`, `rect_edges`, `trunc_or_int_min`).
AVM1's `merge` still clamps like Ruffle; what FP32 does there is unverified. Prune criterion: Ruffle passes the test.

## s31 `generateFilterRect` offsets of drop shadows and bevels straight up or down (s31 w1-bitmap-filters, 2026-12-23)

**Test:** `avm2/bitmapdata_generatefilterrect_offset_up` (`known_failure` upstream; FP32 == golden, 11/11 lines, same
`verdicts.txt`).

At angle 90 the horizontal offset is exactly 0 in FP32: `x=9, w=27`. Ruffle keeps the angle as Fixed16 radians,
truncated, so `cos` of it is slightly off zero, and with a large negative distance the rounded offset is a small negative
number that `floor` takes to -1: `x=8`, one pixel too far left (and a bevel 2 px too wide).

**Decision:** match Flash (landed: `avm2_bitmap.c` `bd_filter_rect` takes the filter's own degrees). The rect is a
separate rule from how far the filter kernels pad. Prune criterion: Ruffle passes the test.

## s31 AVM1 `copyPixels` alphaPoint reads own data properties only (s31 w1-bitmap-filters, 2026-12-23)

**Test:** `avm1/bitmapdata_copypixels_alpha_point_properties` (`known_failure` upstream; FP32 == golden, 33/33 lines, same
`verdicts.txt`).

FP32 uses (0, 0) unless the point object has BOTH `x` and `y` as own properties; an inherited pair counts as missing. A
coordinate that is NaN, `null`, a non-numeric string or an accessor (which is not called) is out of range, so nothing is
copied. Ruffle reads through the prototype chain, calls accessors, takes each coordinate on its own and maps NaN to 0.

**Decision:** match Flash (landed: `action.c` `bitmapDataReadAlphaPoint`). Prune criterion: Ruffle passes the test.

## s31 Render rules measured at HIGH and LOW (s31 w1-lowq-pixels, 2026-12-23)

Ruffle's own render was not run for these; each rule is what FP32 draws. Captures are in
`SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/`, under `pre-launch-oracles/upstream-images-fp32/` and
`w1-local-oracles/w1-lowq-pixels/`.

- **ColorMatrix on transparent pixels** (`visual/filters/color_matrix_transparent`): Flash adds the green offset into red modulo 256 and
  leaves green 0, inside the clip's cache rect only.
- **Open fill with a line style** (`visual/drawing_api/lines_in_open_fill`): the implicit closing edge is drawn in the style current when
  the fill closes.
- **Cached opaqueBackground** (`visual/cache_as_bitmap/avm2_button`): the background covers whole device pixels.
- **Cached scrollRect** (`visual/cache_as_bitmap/scroll_rect_scaled`, probe `crop_snap_probe`): the crop of a cached clip is floored to whole
  device pixels (33.4 and 33.8 both cut at 33); an uncached crop is antialiased in place.
- **LOW text baseline** (probe `ypen_justify_probe`, relabelled SWF 6 to 15): a DefineFont3 baseline rounds in field-local space up to
  SWF 9 and in world space from SWF 10, whatever the alignment.

**Decision:** match Flash. Prune criterion: Ruffle passes the named rows.
## s31 AVM2 lifecycle, E4X, filter and text rules where Ruffle's own goldens differ from Ruffle (s31 w1-avm2-lifecycle, 2026-12-23)

Each row's `output.txt` is Ruffle's Flash recording and its `output.ruffle.txt` is what Ruffle prints. None was
re-captured on our FP32 projector in this session, so anything beyond the golden is marked unverified.
**Decision for all:** match Flash (landed). Prune criterion: Ruffle deletes the test's `output.ruffle.txt`.

- **SWF ≤ 9 goto during the Construct phase** (`avm2/swf_9_goto_in_{added_handler,added_handler_order,added_to_stage_handler,frame_constructed_handler}`).
  A goto in an `added`, `addedToStage` or `frameConstructed` handler does not construct its new children on the spot.
  Flash constructs them after the running Construct walk, in goto order, before `frameConstructed` is broadcast; Ruffle
  constructs them later or in tree order. Unverified: a goto inside a constructor, and two gotos on one clip (we keep
  its first place in the order).
- **Nested frames under a SimpleButton** (`avm2/simplebutton_childevents_multichild`, `timeline/frame_script_button_order`).
  Flash runs one nested construct/script/exit frame per MovieClip in the up state; Ruffle runs one in all. A clip made
  with `new` in a frame script, whose `super()` built such a button, has had its script pass by the time it calls
  `addFrameScript`: its frame 1 script never runs in Flash, and does in Ruffle.
- **`XML.setNotification`** (`from_avmplus/e4x/XML/setNotification`). Flash also notifies `nodeAdded`, `nodeChanged`,
  `nodeRemoved`, `textSet`, `attributeRemoved` and `namespaceSet`, and a non-Function argument is TypeError #1034.
  Unverified: the `value` and `detail` arguments of the node, text and namespace commands (the golden prints only
  their names).
- **An overridden `length` getter on an Array subclass** (`from_avmplus/as3/Array/bug_535446`). `join`, `toString`,
  `concat` and `splice` use the getter's value in Flash and the storage length in Ruffle.
- **`filters` readback of a script-set filter** (`avm2/gradient_values_readback`; also the exact `45`, `51.23` and
  `15.5` in `avm2/{drop_shadow,bevel}_filter`). `angle` comes back as the Number given. Only a filter placed by the
  SWF reads back fixed-point radians (`44.999253346524966`). A `strength` of 1e10 reads back 0. Ruffle rounds every
  filter through fixed point and saturates the strength.
- **`TextField.appendText` / `replaceText` / `replaceSelectedText`** (`avm2/edittext_set_text_same_after_edits`). Text
  added at the end takes the last character's format, not `defaultTextFormat`, and the format at the edit becomes
  `defaultTextFormat`, even for an empty string. For a field that is not on the stage, `replaceSelectedText` inserts at
  the start of the selection and removes nothing. Ruffle uses and keeps the default format, and replaces the
  selection. **Superseded** by the entry with the same title further down ("the full rule"), which covers every case.
- **Slot ids past the trait count** (`avm2/slot_holes_fail`, `avm2/slot_id_exceeds_trait_count`; FP32 captures in the
  s29 slot-id entry above). Now implemented: the ABC is rejected at load with VerifyError #1107. Classes with an
  ancestor outside the ABC other than `Object` are not checked (`avm2/slots_force_autoassigned`).

## s31 AVM2 BitmapData points, perlin noise, triangle bounds, thick strokes and 3D rotation (s31 w2-avm2-display, 2026-12-23)

Captures are FP32 LNX, under `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w1-local-oracles/`:
`w2-prep/avm2_misc/lnx.txt` ("misc") and `w1-avm2-transform/thick_stroke_hit_probe.lnx.txt` ("thick"). Rows that cite a
test instead rest on Ruffle's Flash recording (`output.txt`) against its `output.ruffle.txt`; we did not re-capture
those. Behaviour marked unverified goes beyond either. **Decision for all:** match Flash (landed).

- **A `destPoint` that is no int** (misc; `regression/avm2_bitmap_points`). NaN, an infinity or a value outside int32
  copies nothing in `copyPixels`, `copyChannel`, `paletteMap`, `threshold` and `merge`; a fractional one truncates.
  Unverified: `applyFilter`, `pixelDissolve`, `hitTest` and the `alphaPoint` of `copyPixels`, which follow the same rule.
- **Filter `strength`** (misc; same fixture). Capped at 255, reads 0 when negative or huge (1e10), and is kept in 1/256
  steps (1.234 reads 1.23046875), on the filter object itself, before `filters` is ever set.
- **`drawTriangles` bounds** (misc; `regression/avm2_draw_triangles_bounds`). Every vertex counts, including those no
  index uses and those of culled triangles, with or without a fill.
- **`hitTestPoint` on a thick closed outline** (thick; `regression/avm2_thick_stroke_hit`,
  `avm2/graphics_draw_graphics_data`). A 255 px line round a 40 px square is not hit at the centre. Flash behaves as if
  it filled the two offset curves nonzero, inner corners joined by a straight edge. Our sample point is moved by a
  fitted (-5, 8) twips. The hole is painted too, and AVM1 has it (s31 w3-avm2-3d-strokes entry).
- **`rotationZ`** (`avm2/displayobject_rotation_z`). Setting it makes `transform.matrix` null and `matrix3D` live, with
  float32 sine and cosine; on a 2D object it reads 0 whatever `rotation` is. Ruffle treats the two as one property.
- **`getObjectsUnderPoint`** (`from_shumway/getobjectsunderpoint`). The receiver is in the list when its own drawing is
  hit; nothing inside an invisible object, or inside a masked one whose mask is not hit, is.
  A SimpleButton is never reported: the shape of its up state is, with a null `parent`.
- **`transform.pixelBounds` on the stage** (`avm2/bounds_mode`). Whole pixels: -0.75..64.25 reads x=0, w=65. A
  timeline TextField reads an empty box at its origin. Unverified: negative edges below -1 (dropped fraction or a clip
  to the stage), and a TextField that has been drawn.
- **`curveTo` bounds** (`from_shumway/acid/acid-shapes-testing`). The curve's turning point goes to the nearest twip
  (28/3 px reads 9.35); Ruffle truncates it (9.3).

- **`TextField.appendText` / `replaceText` / `replaceSelectedText`, the full rule** (FP32 capture
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w1-local-oracles/w2-prep/avm2_misc/lnx.txt`, `off` /
  `on` lines, now `regression/avm2_textfield_script_edits`; goldens `avm2/edittext_set_text_same_after_edits`,
  `avm2/edittext_set_html_same`, `from_shumway/acid/acid-textfield`). Text that replaces something takes the format of
  the character after the replaced range (the blue "ef" in the `acid-textfield` picture). Text that is only inserted
  takes the format of the character before it; at the start of the text or right after a line break it takes
  `defaultTextFormat`. Then `defaultTextFormat` becomes the first character's format, or, for `replaceSelectedText`, the
  format the new text took; an empty string changes it too. Alignment is not taken over. `appendText` and `replaceText`
  leave a caret after the new text, `replaceSelectedText` leaves the selection. Ruffle inserts with and keeps
  `defaultTextFormat`. One golden differs on the selection: at SWF 10, off the stage, `setSelection(0, 1)` then
  `replaceSelectedText("X")` removes nothing, while the SWF 38 capture replaces 1..3. Unverified: which of the version
  and the start decides, the format when the replaced range ends the text, and whether margins, indents, leading, bullets and tab stops stay behind as alignment does.
- **Default tab stops** (`avm2/edittext_tab_stops`). Without `TextFormat.tabStops` the stops are multiples of
  `4 * floor((ascent + descent) / 2)` twips at the run's size, counted from the field's left edge. Ruffle uses
  `2.7 * size` from the text origin. When a line has a tab and no other place to break, the word after the tab is cut by
  character instead of moving to the next line.
- **The TextLine chain of a TextBlock** (`avm2/textblock_line_changes`, `avm2/textblock_recreateline`,
  `avm2/textblock_releaselines`). A line put after `previousLine` drops the old lines that end inside its range, where
  the old lines are laid end to end by length from `previousLine`; the dropped ones read `"invalid"` and stay linked to
  each other. `recreateTextLine` also resets the line as a display object (alpha, blend mode, matrix, listeners,
  children and so on) but keeps `parent`, `stage` and `name`. Ruffle does neither. Unverified: the reset of `filters`,
  `scrollRect` and the colour offsets, which no golden prints a non-default value for.
## s31 `XML.setNotification` arguments and `URLStream.endian` errors (s31 w2-avm2-core, 2026-12-24)

FP32 LNX capture `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w1-local-oracles/w2-prep/avm2_misc/lnx.txt`
(test: `regression/avm2_misc_rules`). The Ruffle side is read from its source, not run.
**Decision:** match Flash. Prune criterion: Ruffle passes the fixture.

- **`XML.setNotification`**, completing the entry above (its "unverified" arguments). `textSet`: the target is the new
  TEXT node, not its element. `nodeChanged`: value = new node, detail = old node, and `replace()` sends it too.
  `setChildren("zz")` sends `textSet`, then `nodeAdded` with the text node as value. `addNamespace` sends
  `namespaceAdded`; `removeNamespace` sends `namespaceRemoved` for every descendant element first, then for the node.
  `nameSet` after `setName(string)`: detail = the OLD local name (after `setName(QName)` it is the new one,
  `avm2/xml_notification_bubbling`). Ruffle sends only `nameSet` and the attribute commands.
- **`URLStream.endian`**. `null` is `TypeError #2007: Parameter String must be non-null.` and a bad value is
  `#2008: Parameter type must be one of the accepted values.` Ruffle throws #2008 naming `endian` for both.

## s31 AVM1 jumps, levels, transforms, hit tests and BitmapData (s31 w2-avm1-rows, 2026-12-23)

Each rule is what the row's `output.txt` (upstream's Flash recording) or the named FP32 capture shows; Ruffle prints the
row's `output.ruffle.txt`. Anything beyond that is marked unverified. **Decision for all:** match Flash (landed).
Prune criterion: Ruffle passes the named row.

- **Jump out of a DoAction body** (`avm1/jump_to_header`). Flash runs whatever bytes the branch lands on, here the SWF
  header, until an End action. Ruffle stops at the edge of the tag.
- **`swapDepths` on a level** (`from_gnash/misc-mtasc.all/levels`). `_level5.swapDepths(10)` moves the movie to
  `_level16394`; `_level5` is then undefined. `_target` follows the new number, the string form of the clip does not. A
  second `swapDepths` does nothing. Unverified: two moved levels that exchange depths.
- **ColorTransform multipliers** (`from_gnash/actionscript.all/Transform-v8`) wrap to the low 16 bits of an 8.8 number
  instead of clamping, and a multiplier outside int32 gives 0.
- **`_xscale`, `_yscale`, `_rotation` after `transform.matrix = m`** (same row) keep the value from before if script had
  already read or set one of them.
- **`BitmapData.loadBitmap`** (`from_gnash/misc-ming.all/loading/LoadBitmapTest`): a JPEG gives `transparent == false`, and
  a call whose `this` is a movie clip returns undefined. Unverified: DefineBitsLossless without alpha (we keep `true`).
- **`BitmapData.draw` of a clip with a `setMask` mask** (`from_gnash/actionscript.all/BitmapData-v8`): the matrix moves the
  source only, not the mask.
- **`hitTest(x, y, true)` and `setMask`** (`from_gnash/misc-ming.all/masks_test`): a mask is hit when it has a button event
  handler. When two clips mask each other only the newer `setMask` counts. A clip placed by the timeline that has been a
  mask stays unhittable without a handler; one made by script does not.
- **`hitTest(x, y, true)` on a Drawing API stroke** (`regression/avm1_hittest_hairline`, FP32 capture;
  `from_gnash/misc-ming.all/DrawingApiTest` line 261): the stroke is hit as if it lay half a stage pixel right and down of its
  centreline. Unverified: strokes on a stage that is not at scale 1.
- **`applyFilter` with a DisplacementMapFilter** whose map is undefined or disposed copies the source and returns 0, and a
  displaced sample truncates (`regression/avm1_flash_misc_capture`, FP32 capture). Ruffle was not run on this fixture.

## s31 AVM1 text: TextSnapshot selection, SWF 5 byte strings, embedded-font widths (s31 w2-avm1-text, 2026-12-23)

- **TextSnapshot selection and run info** (`from_gnash/misc-ming.all/TextSnapshotTest`; `output.fp10.txt` is the Flash recording). Ruffle
  stubs `setSelected`, `getSelected`, `getSelectedText`, `getTextRunInfo` and `hitTestTextNearPos`. In Flash the selection belongs to the
  static text: every snapshot over it shares it and taking a new snapshot clears it. `getTextRunInfo(start, end)` includes `end`, and its
  elements have no prototype. Unverified: `hitTestTextNearPos` hits, and the newlines of `getSelectedText(true)` for a selection with gaps.
- **SWF 5 strings are byte strings** (`from_gnash/actionscript.all/String-v5`, `XML-v5`; the goldens are Flash recordings). `trace` prints bytes
  that form valid UTF-8 as they are, `ord` / `charCodeAt` read a byte, `chr(865)` is `"a"`, and `XML.load` keeps a UTF-8 BOM as text. Ruffle
  decodes literals as windows-1252 and prints them re-encoded. `XML.load` and `loadVariables` keep a file's bytes (see the s31
  w3-oracle-followups entry). Unverified: how a text field shows such a string.
- **Function plus string in SWF 5** (`String-v5`, String.as:1095): `"" + fn` is `""`, because a function without its own `valueOf` or `toString`
  has no primitive value there. Ruffle gives `[type Function]`.
- **embedFonts text that mixes styles, SWF 8 and below** (`regression/avm1_embed_mixed_style_v8`, FP32 capture
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w1-local-oracles/w1-fonts-embed/mixed_v8.lnx.txt`). A run whose exact style
  is not embedded measures 0 by itself. Ruffle's own output was not run for it.
- **`textWidth` of an embedded-font field, SWF 6** (`regression/avm1_embed_smalltext_textwidth_v6`, capture `smalltext_on_v6.lnx.txt` in the same
  directory): includes the left margin and the indent, and SmallText advances are not rounded up; SWF 7 does the opposite on both. Ruffle's
  own output was not run for it.

**Decision for all:** match Flash. Prune criterion: Ruffle passes the named rows.

## s31 AVM2 display: pen coordinates, thick outlines, pixelBounds, rotationZ, pixelDissolve (s31 w3-avm2-display-followups, 2026-12-24)

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w2-local-oracles/w2-avm2-display/`
(FP32 LNX), graded by `regression/avm2_display_followups` and `regression/avm2_thick_stroke_paint`. Ruffle was read, not run, on them.

- **Pen coordinates** go to the nearest twip: `moveTo` and `drawRect` at 9.33 read 9.35 from `getBounds`. Ruffle truncates (`Twips::from_pixels`).
  The other drawing methods and half twips: s31 w3-avm2-3d-strokes entry.
- **A thick closed outline has a hole** where its inner edge turns inside out: a 120 px line round a 40 px square leaves a 40 px diamond of
  background. Ruffle fills it. AVM1 does the same (s31 w3-avm2-3d-strokes entry).
- **`Transform.pixelBounds`** truncates the origin toward zero and rounds the size up, separately.
- **`rotationZ`** drops a skew, reads 0 after NaN and 400 after 400; `rotation` then reads 400 too. Unverified: `scaleY`
  after a skew was dropped.
- **`BitmapData.pixelDissolve`** writes nothing, and returns the seed, when the area is one pixel wide or high, or `destPoint` is no int.
  Ruffle writes the first pixel. That one-pixel rule is also in the source of `avm2/bitmapdata_pixeldissolve`. Unverified: AVM1.

**Decision for all:** match Flash. Prune criterion: Ruffle passes both fixtures.

## s31 rules corrected by Flash Player 32 captures (s31 w3-oracle-followups, 2026-12-24)

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w2-local-oracles/`. Ruffle's own output was not run on these fixtures.

- **TextSnapshot run info and hits** (`regression/avm1_textsnapshot_runs`, `w2-avm1-text/textsnapshot.lnx.txt`). `color` is 0xAARRGGBB; `indexInRun`
  starts again at 0 in each static text; `hitTestTextNearPos` gives -1 for a point as far from the text as the distance. This settles the hits
  the s31 w2-avm1-text entry above calls unverified.
- **SWF 5 byte strings** (`regression/avm1_swf5_string_bytes`, `w2-avm1-text/swf5_bytes.lnx.raw.txt`). `XML.load` keeps the bytes of the file, a BOM
  included; it converts nothing. `fromCharCode(256)` is the bytes 1 and 0, of which the 0 is dropped. `toUpperCase` / `toLowerCase` map single
  Latin-1 bytes. `loadVariables` keeps the bytes as well. The golden of `avm1/form_loader_encoding_2` hid that: its log was converted from
  windows-1252 as a whole after recording (raw FP32 logs in `w3-local-oracles/oracle-followups/form_loader_encoding_2/`; flash_fixes entry).
- **`onConstruct` on clips the timeline places** (`regression/avm1_placed_onconstruct_inherited`, `w2-init-action-order/`). An inherited handler runs for
  each of them, in any frame, before the frame's script.
- **Instance numbers after a rewind** (`regression/avm1_rewind_instance_numbers_*`, same directory). An unnamed clip, text field or button that survives
  the rewind still uses up a number, and a button one more for its unnamed child.
- **`replaceSelectedText` without the focus** (`regression/avm2_textfield_replace_caret_v10`, `w2-avm2-text/sel_caret/`). Below SWF 11 the text is inserted
  at the field's old caret and nothing is removed.
- **`defaultTextFormat` after `appendText`, `replaceText` or `replaceSelectedText`** (`regression/avm2_textfield_replace_selection_v10`, `_v38`). It takes the paragraph
  properties of the text too, at every version. The next `htmlText` assignment goes back to the default that script last set; below SWF 11 the letter
  spacing stays (`regression/avm2_textfield_default_after_edit_v9`, `_v11`). Unverified: `textColor` set between the two.
- **Selection after `replaceSelectedText`** (`regression/avm2_textfield_edit_selection_v14`, `_v15`). Through SWF 14 a caret behind the new text; from
  SWF 15 the selection stays, cut to the text. The field type makes no difference.

**Decision for all:** match Flash, except where stated. Prune criterion: Ruffle passes the named rows.

## s31 acid-bitmap-fill FP32 HIGH swap (s31 w3-minified-bitmaps, 2026-12-24)

**Test:** `from_shumway/acid/acid-bitmap-fill` (quality HIGH in `test.toml`).

The upstream golden is a Flash recording made at quality LOW, but the test runs at HIGH. FP32 LOW differs from it in 3 channels and
FP32 HIGH in 298 085 (Linux; Windows HIGH is the same within 4 channels). Captures:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w3-local-oracles/minified-bitmap/acid-bitmap-fill.{high,low}.lnx.png`.
The two qualities draw a minified bitmap fill differently: both read a mip level, LOW takes the nearest texel and HIGH filters
bilinearly (`render_webgpu.c` `BITMAP_MIP_VS`; fixtures `regression/avm2_minified_bitmap_*`). Upstream's budgets are wide enough
(70 000 channels over tolerance 12) to pass a renderer that does neither. How Ruffle samples a minified fill is unverified.

**Decision:** match Flash; the golden and the budgets are swapped through `flash_fixes`. Ours is 54 channels over tolerance 2 from FP32 HIGH and none
over 12. Prune criterion: upstream records the golden at HIGH, or sets the test to LOW.

## s31 3D rotation, curve bounds, thick curved outlines and pixelDissolve (s31 w3-avm2-3d-strokes, 2026-12-24)

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w3-avm2-display-followups-oracle/*.lnx.txt` and `*.lnx.png` (FP32 LNX). Ruffle was read, not run, on them.
**Decision for all:** match Flash. Prune criterion: Ruffle passes the named fixtures.

- **`rotationX`, `rotationY`, `rotationZ`, `scaleZ`, `z`** (`regression/avm2_rotation3d`). The matrix is scale, then the X, Y and Z turns, then the
  position, in float32. The angles read back as written; an infinity stays, NaN reads 0. `width` and `height` are those of the corners in
  perspective (55 degrees over the stage, centred on it), to a quarter pixel and then outwards to whole pixels. Ruffle has stubs. It is
  drawn in that perspective too: s31 w3-3d-queries entry.
- **`curveTo` and `cubicCurveTo` bounds** (`regression/avm2_pen_rounding`) are those of the curve, not of its control points. All drawing methods
  round to the nearest twip; an exact half goes to the even one. Ruffle truncates the coordinates.
- **AVM1 thick closed outlines** have the hole as well, painted and in `hitTest(x, y, true)` (`regression/avm1_thick_stroke`). Ruffle fills it.
- **The hole of a thick curved outline has corners** (`regression/avm2_thick_curve_paint`). Flash offsets each quadratic as a quadratic and
  scales its control arm by the unsigned ratio of the chords, so an edge that has turned inside out bows the wrong way. A quadratic that turns by
  95 degrees or more is cut in two first, one of 90 is not (`regression/avm2_curve_split`). A cubic is made of fewer quadratics than ours; how many
  is unverified.
- **`BitmapData.pixelDissolve`** (`regression/avm2_pixel_dissolve_order`, AVM1 `bitmap_data_thorough/pixelDissolve`) visits the pixels in the
  order of a maximal-length shift register ("A Digital Dissolve Effect", Graphics Gems) and returns the register's state. Ruffle guesses a
  Feistel permutation. Confirmed on eleven sizes up to 64x48 (`regression/avm2_turned_query`).

## s31 Bounds, points, hits and paint of objects with a 3D property (s31 w3-3d-queries, 2026-12-24)

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w3-avm2-3d-strokes-oracle/{turned_query,hole_ties}.lnx.txt`, `turned_paint.lnx.png`
(FP32 LNX, HIGH). Ruffle was read, not run, on them; it treats such an object as flat in every query.
**Decision for all:** match Flash. Prune criterion: Ruffle passes the named fixtures.

- **`getBounds`, `getRect`, `width`, `height`** (`regression/avm2_turned_query`): the corners in perspective, to a quarter pixel, then the whole stage pixels
  they touch; for another space, the corners of that box go back through its matrix. A flat object inside a turned one has each corner rounded to a whole pixel.
- **`localToGlobal`** answers whole pixels for them, **`globalToLocal`** the nearest twip. **`pixelBounds`** takes the matrix of each such object as the identity.
- **`hitTestPoint`** finds no shape in an object whose parent (or a parent above) is turned, and no box either unless the object is turned itself. This looks
  like a Flash bug; we replicate it for the object asked. UNVERIFIED: asked of a turned container, its flat children are found at their drawn place (ours).
- **`hitTestPoint(x, y, true)`** tests a thick closed outline at a whole pixel, a half going to the even one, on flat objects as well
  (`regression/avm2_hole_ties`). A fill is tested at the exact point (Flash golden `avm2/displayobject_globaltolocal`). Other strokes: unverified.
- **Paint** (`regression/avm2_turned_paint`, `avm2/displayobject_z`): Flash paints the object flat into a bitmap and stretches that over the quad with a bilinear
  filter, half a pixel right and down, and half a pixel larger on each side. We place geometry the same way but draw it directly, so edges inside a shape stay
  sharper; a `Bitmap` is filtered as Flash does. Ruffle does none of it.
- UNVERIFIED: `mouseX` / `mouseY` in a turned object, filters, masks and `BitmapData.draw` of one (ours: flat), an object behind the eye.

## s32 AVM1 text fields: removed fields, borrowed `getBounds`, `replaceSel`, root `_parent`, input autoSize, broken words (s32 w1-gnash-textfield, 2026-12-24)

**Tests:** `from_gnash/actionscript.all/TextField-v6`, `-v7`, `-v8` (goldens `output.fp13-17.txt`, recorded from Flash).
Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__TextField-v{6,7,8}.r1.txt` (FP32 LNX). They
equal the goldens except on the lines that depend on the device font: there Times New Roman replaced the Noto Sans of the goldens.
Ruffle's output is the `output.fp13-17.ruffle.txt` next to each golden. Line numbers are those of gnash's `TextField.as`.

- **`typeof` of a variable that holds a removed field** (811, 816) is `movieclip`, until a field takes the name again. Ruffle: `object`.
- **`TextField.prototype.getBounds = MovieClip.prototype.getBounds`** (848, 853) works: it answers the field's box. Ruffle: undefined.
- **`replaceSel()`** without an argument (1128) does nothing; below SWF 8 **`replaceSel("")`** on a range (1115) does nothing either. Ruffle
  replaces the range: by nothing, or by `undefined` when a SWF 7+ call has no argument.
- **`_parent = x` on the root timeline** (1199, there through `with (field)`) makes a variable that `_root._parent` then reads. Ruffle drops it.
- **Width of an input field with `autoSize`** (1016, 1020): 2.5 px for the caret, as in Ruffle, but a device-font field gets a whole number of pixels, from the
  unrounded advances: 63 in Noto Sans, 56 in Times New Roman. Ruffle: 62.5. The rule is in the s32 `w2-embedded-text` entry: a quarter of the line height.
- **A word broken by characters, SWF 8 and up** (972) keeps its trailing space on its last line: `textWidth` 10, the width of `"o "`. Ruffle: 9.

**Decision for all:** match Flash. Prune criterion: Ruffle passes the three rows.

## s32 seven LOW goldens that are not Flash (s32 coordinator, 2026-12-24)

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/pre-launch-oracles/win-vs-lnx/` (FP32 at quality LOW, Linux and Windows; `RESULTS.txt`).

| row | golden against FP32 Linux, channels (over 0 / over 2 levels) | Windows against Linux |
|---|---|---|
| `from_shumway/doubleAndRegister` | 772 / 772 | 0 |
| `from_shumway/MaskTest` | 187 / 187 | 2 |
| `from_shumway/acid/acid-gradient-2` | 3,002 / 2,963 | 8 |
| `from_shumway/acid/acid-blend` | 649,674 / 59,457 (against `draw()`; the stored image is the screen, 4 px different) | 25, one level |
| `avm2/displayobject_opaque_background` | 484 / 484 | 8 |
| `visual/simple_shapes/masks`, `masks_equal_clipdepth` | 4,119 / 4,119 | 21 |

**Decision:** match Flash; `flash_fixes` replaces the seven images. Every row failed before and still fails. `from_shumway/acid/acid-color-0`, `acid-gradient-0` and `from_shumway/gradient` were captured too: Windows and Linux differ
there, so their goldens stay. **Prune criterion:** upstream ships an FP32 image for the row.

## s32 tests recorded on Windows or with a device, graded against Linux Flash (s32 w1-platform-rows, 2026-12-24)

Flash Player 32 itself answers differently on two machines. We imitate a Linux machine without a camera or a microphone.
**Decision** (⚖ the maintainer 2026-12-24): these 15 rows are graded against our FP32 Linux recordings through `flash_fixes`; the upstream recordings are
kept beside them as `output.recorded-on-another-host.txt`. A future camera or microphone object would have no graded row, and those files are where to start.

| rows | what the upstream recording shows |
|---|---|
| gnash `Camera-v6..8`, `Microphone-v6..8` | a device is present; Linux FP32 without one returns `null` from `get()` |
| gnash `Math-v5..8` | Windows: other last digits of `pow(2, .5)` and `pow(2, -.5)`, and another `pow(1, undefined)` |
| gnash `ASnative-v5..8` | Windows: another last digit of `asin(0.3)`, and a count that follows from it |
| `from_avmplus/as3/Types/Number/cos` | Windows: `cos(Number.MAX_VALUE)` = 0.9057811022070704 |

Settings only (same ruling): `avm2/error_1034_debug_string` gets the time zone of its recording, `avm2/soundchannel_soundcomplete` a sound device and two more ticks.
**Prune criterion:** upstream records these tests on Linux, or we start to imitate a Windows machine.

## s32 the size of an AMF0 SharedObject (2026-12-24)

`from_shumway/flash_net_SharedObject` stores one number with `defaultObjectEncoding = AMF0` and prints `SharedObject.size`. Flash Player 32 prints 50
on Linux and on Windows; the golden says 24 and Ruffle prints 42 (`output.ruffle.txt`).
Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_shumway__flash_net_SharedObject.r1.txt` (Linux),
`SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/SharedObject.win.txt` (Windows).
**Decision:** match Flash; `flash_fixes` replaces the golden. **Prune criterion:** upstream ships the 50.

## s32 Edges of `attachBitmap`, loaded images and turned bitmaps (s32 w1-bitmap-edges, 2026-12-24)

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/pre-launch-oracles/avm1_loaded_image.{high,low}.lnx.png`,
`avm2_turned_bitmap.{high,low}.lnx.png`, and `session31-fanout-reports/w3-bitmap-objects-probe/` (FP32 LNX). Ruffle was not run on them.
**Decision for all:** match Flash. Prune criterion: Ruffle passes the named fixtures.

- **`attachBitmap` at 1:1** is copied unchanged to a whole pixel, smoothed or not (`regression/avm1_loaded_image_*`, rows 4 and 5). At HIGH the
  position rounds to a quarter pixel first, so an offset of .4 already moves it by one; at LOW .6 does.
- **An unsmoothed `attachBitmap` has black pixels at HIGH** where Flash reads past the bitmap: every partly covered pixel of a turned one, and the
  left column and top row (or right and bottom) of a scaled one whose edge falls on a pixel centre (`regression/avm1_attach_bitmap_high`). This looks
  like a Flash bug; we replicate it for bitmaps without alpha. UNVERIFIED: a transparent `BitmapData`.
- **An image loaded with `loadMovie`** never reads a mip level, however much it is shrunk, and is never smoothed (`regression/avm1_loaded_image_*`).
- **Turned bitmaps at HIGH** are antialiased with 16 points per pixel (`regression/avm2_turned_bitmap_high`, `from_shumway/acid/acid-image`).
- **A shrunk smoothed bitmap** does not blend its first and last texels: `attachBitmap` takes one texel, an AVM2 `Bitmap` the mean over the pixel's
  area (`regression/avm1_attach_bitmap_high`, `avm2_bitmap_objects_high`). UNVERIFIED: a turned AVM2 `Bitmap`.

## s32 AVM1 target paths (SWF 5+) and SWF 4 `setProperty` (s32 w1-avm1-target-paths, 2026-12-24)

Captures: the goldens `avm1/target_paths/swf5`, `swf6` and `avm1/set_property_values/swf4`, all byte-identical to FP32
(`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance.md`; `set_property_values/swf4` with `--log-warnings`). Ruffle's own
output is each test's `output.ruffle.txt`. **Decision for all:** match Flash. Prune criterion: upstream drops `known_failure` from the three tests.

- **Dots after a level name** belong to the name: `_level0..`, `_flash0...:` and `_level0..:_flash0` are level 0, because the number is read leniently.
  Ruffle ends the name at the first dot and fails.
- **A `/` that ends the path after a `:`** is ignored: `_level0:_level0:/`, `a/_flash0:/`. Ruffle fails.
- **A primitive on the path** makes the debug player print `Parameters of primitive types are no longer coerced into the required type - Object.` for
  `getProperty` and `SetTarget`. Ruffle prints nothing. FP32 prints it for `eval` paths too (gnash `getvariable-v6..8`, `path_format_test`), but
  those goldens were taken without the line, so we do not print it there.
- **SWF 4 `setProperty`** keeps the property for a string that is not a whole number (`"10x"`, `""`) and for an object, which also prints
  `Warning: Object is not a function` (100 times, then `Warning: Reached warning limit of 100`). `_name` of an object is `""`. Ruffle stores 0 for the strings.
- **SWF 4 scales** are read from the 16.16 matrix: `_xscale = 2` reads 1.9989013671875, `-5` reads 4.998779296875. `_rotation` reads 90 while `_xscale` is 0.
- UNVERIFIED: SWF 4 `_rotation` of a clip with a non-zero scale (ours: the value set), and which SWF 4 strings with spaces, signs or exponents are numbers.

## s32 AVM1 strokes, bounds and buttons (s32 w1-avm1-captured-rules, 2026-12-24)

FP32 captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/pre-launch-oracles/`. Ruffle was not run on these movies.

- **`hitTest(x, y, true)` on Drawing API strokes** (`regression/avm1_hittest_strokes`): the point goes to a whole stage pixel, a
  half to the even one; a straight stroke of 1 to 3 px covers whole pixels, a wider one a rectangle on the quarter-pixel grid.
- **`getBounds` of drawn paths** (`regression/avm1_pen_rounding`, SWF 8): coordinates are cut toward zero to a twip, a line adds
  half of its width cut to whole px, and the extreme of a curve carries the rounding of 16.16 arithmetic (up to 1.5 twips).
  In an SWF 6 movie a curve counts by its control point (`from_gnash/misc-ming.all/DrawingApiTest` line 154).
- **Native members of a placed button** (`regression/avm1_button_members_swf{6,7,8,9}`): `tabIndex`, and from SWF 8 `blendMode`,
  `cacheAsBitmap`, `filters` and `scale9Grid`, never are own properties and `delete` returns false.
- **Instance numbers after a rewind over a button** (`regression/avm1_button_rewind_*`): one for an unnamed button and one for each
  unnamed child of its UP state, also when the button itself has a name.

## s32 Turned containers, turned text and the parts of a cubic (s32 w1-3d-objects, 2026-12-24)

Captures (FP32 LNX, HIGH): `SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w3-3d-queries-oracle/{turned_container.lnx.txt,cubic_split.lnx.png}`,
`SWFRecomp-CC-history:SWFRecompDocs/plans/session31-fanout-reports/w3-avm2-3d-strokes-oracle/{curve_split,turned_paint}.lnx.png`,
`SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/pre-launch-oracles/avm2_turned_text/`. Ruffle was read, not run, on them.
**Decision for all:** match Flash. Prune criterion: Ruffle passes the named fixtures.

- **`cubicCurveTo`** (`regression/avm2_cubic_split`, `avm2_curve_split`): Flash halves the cubic, each midpoint rounded to the nearest twip, until
  |p3 - 3 c2 + 3 c1 - p0| * sqrt(3) / 36 is at most half a pixel, and takes the quadratic with the control point (3 (c1 + c2) - p0 - p3) / 4 for each
  part. Captures bound that limit between 0.48 and 0.67 px. This closes the open point in the s31 entry on thick curves. A thick quadratic is cut
  when it turns by more than 90 degrees: one of 92 is, one of 90 is not.
- **`hitTestObject` with a flat object inside a turned one** (`regression/avm2_turned_container`): Flash uses an empty box at the stage's corner (0, 0) for
  that object. A box that covers the corner hits it, one over the drawn object does not. This looks like a Flash bug; we replicate it.
- **`width` / `height` of a flat object that holds a turned one**: its own box to the twip, then its scale and rotation, not rounded to pixels.
- **`localToGlobal` of a point behind the eye** answers the point mirrored through the eye, as the division gives it. Boxes ignore such points.
- **`width` / `height` of a turned `TextField`** (`regression/avm2_turned_text`) are those of its projection, like any turned object's, while it
  is on the stage. Off the stage they are the flat ones (`avm2/edittext_autosize_lazy_bounds_props`).
- **Paint** (`regression/avm2_turned_paint`, `avm2_turned_text`): ours now paints the flat bitmap as Flash does, text included, so the s31 remark that our inner
  edges are sharper holds only for an object with a turned, filtered or blended object in it, or a mask from outside it.
- UNVERIFIED: a turned object under a filter, a mask, `cacheAsBitmap`, a blend mode or in `BitmapData.draw`, a `perspectiveProjection` set by the script,
  the bitmap's texel size on a scaled stage, and its filter at LOW.

## s32 Recording hosts, stripped spaces, and NetStream events (s32 w1-gnash-core, 2026-12-24)

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/` (FP32 LNX),
`from_gnash__actionscript.all__Date-v{5,6,7,8}.r1.txt` and `from_gnash__misc-ming.all__NetStream-SquareTest.r1.txt`.
**Decision for all:** match Flash.

- **`new Date(NaN, 0)` and the infinities** (gnash `Date-v5..8`, `avm1/date`, `regression/avm1_date_casts_us_pacific`): the year goes through an
  int32 cast and the result is a local time, so the printed value moves with the host's zone. One build prints the golden with
  `mock_timezone = "CET-1CEST,M3.5.0,M10.5.0/3"` and the FP32 capture with `"PST8PDT,M3.2.0,M11.1.0"`, both exactly. Ruffle has the same casts.
- **Trailing spaces** were lost from two gnash goldens when they were edited: `loading/loadMovieTest` (9 lines) and `NetStream-SquareTest` (line 141; the
  capture has the space). Ruffle prints the spaces.
- **`XML.load` twice on one object** (gnash `XML-v5..8`): SWF 7 and below get an `onLoad` for each, SWF 8 one, the later. `LoadVars.load` is
  the same (`regression/avm1_two_loads_swf{6,7,8}`; `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/two_loads_swf{6,7,8}.lnx.txt`). Ruffle fires both.
- **`NetStream`** (gnash `NetStream-SquareTest`): `onMetaData` gets an Array with every key of the FLV's script tag; a paused stream sends no `Buffer.Full` until it is
  resumed (both in the capture). After a `seek()` on a stream that has ended, Flash sends `Buffer.Full` then `Seek.Complete` and no `Seek.Notify` (golden only: the
  capture has no key presses). Ruffle never sends `Seek.Complete` to AVM1 (read, not run).
- **`Video.prototype.smoothing` and `deblocking`** are defined with `width` and `height` when a Video is placed (capture). Ruffle has neither.
- **`Stage` resize events** (gnash `Stage-v6..8`): in `noScale`, Flash fires `onResize` for each change of `displayState`. The other resizes in the goldens come from the
  recording's window manager and are not a rule. Implemented since: see the last s32 entry, on `NetStream` and `Stage`.
## s32 Small AVM2 rules: blend alpha, weak keys, typed nulls, atom width, centred fields (s32 w1-avm2-small, 2026-12-24)

Each rule is what the row's FP32 golden needs; Ruffle's own output (`output.ruffle.txt`, or its image) differs there.
**Decision for all:** match Flash. Prune criterion: Ruffle passes the named row.

- **`BitmapData.draw` with a blend mode: the result alpha is truncated**, `sa + da * (255 - sa) / 255` (`avm2/blend_transform`). The trace and the
  FP32 picture (`SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/golden-provenance/avm2__blend_transform__output.png`) both need 243
  where the exact value is 243.67. Ruffle rounds, and the corpus picture is Ruffle's. Other alphas: unverified.
- **`new Dictionary(true)` loses unreachable keys** once enough has been allocated (`avm2/dictionary_weak_keys`). Ruffle keeps them. Ours go between
  ticks, never inside a method; when exactly Flash drops one is unverified.
- **A `toString` or `valueOf` that returns an object null is not a primitive**: the next method is tried, then #1050. A String null is a primitive
  (`avm2/coerce_to_primitive_side_effects_with_nulls`). We mark the `null` literal only; nulls from native properties count as primitives (unverified).
- **Numeric `Array.sort` below SWF 11** (`avm2/array_sort_swf10_32bit` / `_64bit`). This replaces the decision of the s30 entry on the two rows: the 64-bit
  player is now the default, and the `_32bit` row asks for the 32-bit one with the project-only toml key `mock_avm2_atom_bits = 32`.
- **A centred `TextField` with `autoSize`** gives an odd leftover twip to its left side (`from_shumway/acid/acid-text-x`: 3319.5 becomes 3320). One sample.

## s32 `NetStream` seeking and closing, and `Stage` in full screen (s32 w2-avm1-media, 2026-12-24)

Captures (FP32 LNX): `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/ns_seek.lnx.txt` and
`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__Stage-v{6,7,8}.r1.txt`.
Ruffle's side was read in `core/src/streams.rs`, not run. **Decision for all:** match Flash.

- **AVM1 `NetStream.seek()`** (`regression/avm1_netstream_seek`) goes to the first keyframe at or after its target. Without one Flash sends `Seek.InvalidTime`, then for
  a playing or paused stream `Buffer.Flush` and `Play.Stop`; `time` stays. Ruffle sends `Seek.Notify` for every target and never `Seek.InvalidTime`.
- **A seek that revives such a stopped stream** sends `Seek.Notify`, `Seek.Complete`, a second `onMetaData` (seen for `seek(0)` only), `Buffer.Full` and `Buffer.Flush`.
  Ruffle sends no `Seek.Complete` to AVM1.
- **`onMetaData` comes before the first `Buffer.Full`** (lines 1 to 3 of the capture). `avm1/netstream_seek_flv` has them the other way round: upstream commit `81740d09f`
  edited that golden to Ruffle's timing. We follow Flash for a file with sound and the golden for a file without; no FP32 capture of a silent file exists.
- **`Stage.displayState`** (gnash `Stage-v6..8`): with `noScale`, each change sends `onFullScreen` and then `onResize`, with the screen's size and then the
  stage's. The three bare rows are graded against our FP32 Linux recording with `mock_screen_size = "2048x2600"` (⚖ the maintainer 2026-12-24); the upstream
  recordings are kept as `output.recorded-on-another-host.txt`. Without that key our build knows no screen and sends no `onResize`.
- **Later captures (2026-12-24, `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/w2-avm1-media/`)** confirm the keyframe rule on a file with several keyframes, the `Stage` rule
  in all four scale modes (`onResize` in `noScale` only), that `close()` sends nothing and reads `time` 0, and `error` as the level of `Seek.InvalidTime`. They also show what we do not do yet: `Seek.Complete` one frame after
  every valid `Seek.Notify`, `Buffer.Full` after it, `bufferLength` 0.133 for a silent file. `avm1/netstream_seek_flv` in FP32 prints `onMetaData` before `Buffer.Full`, so its golden's order is Ruffle's, not Flash's.
- **The hour that clocks skip in spring** (`regression/avm1_date_clock_changes`, `avm2_date_clock_changes`): 2:30 on 9 March 2025 in US Pacific time is 1:30 in AVM1 and 3:30 in AVM2. Ruffle's side was not run.
## s32 AVM1: the rest of the target path rules, SWF 4 scales, and wrappers that call by name (s32 w2-avm1-paths, 2026-12-24)

Captures (FP32 LNX): `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/path_probe_swf6.lnx.txt` and `scale_probe_swf4.lnx.txt`;
`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/` for the corpus rows. Ruffle was not run on the two probes: what this entry says
about it there is read from its source. **Decision for all:** match Flash. This replaces the UNVERIFIED line of the s32 entry on target paths above.

- **`this` in a target path** (`regression/avm1_target_path_rules`): `getProperty`, `setProperty` and `SetTarget` take it as a plain name, so no clip is found. `eval` takes it as the
  keyword, at the start of the path only. Ruffle's `resolve_target_path` has a TODO on this.
- **`:/` at the end** names a clip only right after a level name (`_level0:/`, not `a:/`), for the same three actions.
- **`eval` reads a level name after any `/`** (`a/_level0`). In Ruffle only the first name can be a level.
- **`setProperty` finds the same clips as `getProperty`**, and prints the same debug line for a primitive on the path. Ruffle also shares one resolver, but prints nothing.
- **When the debug line is printed**: always, by a debug player with default settings. It does not depend on `ErrorReportingEnable`: captures without any `Warning:` line have it.
  `eval` prints it too (`regression/avm1_eval_path_primitive`). The goldens of gnash `getvariable-v6..8` (Flash 10) and `path_format_test` lacked the line; FP32 has it on
  Linux and Windows, so all four are `flash_fixes` entries.
- **SWF 4 `_xscale`, `_yscale`, `_rotation`** (`regression/avm1_swf4_scale`) are all worked out from the 16.16 matrix on each read, and a write keeps the other axis as the matrix
  has it. Our `_rotation` can be up to 8/65536 degree off at angles that are not a multiple of 45: Flash's arctangent is not known.
- **`ExternalInterface` is a script class in Flash** (`avm1/external_interface_monkeypatch`, passes): its functions call each other by name through `flash.external.ExternalInterface`, so a
  script that replaces one sees every step. Ruffle's class is native, and it fails the row.
- **About 20 player functions call `ASnative` when they run** (`avm1/asnative_instrument`): `NetStream.play`, `Camera.get`, `SharedObject.getLocal`, `System.Product` and others. Ruffle binds
  them once. The upstream golden is from Windows, where `Camera.get()` and `Microphone.get()` give an object; graded against the FP32 LNX capture (⚖ the maintainer 2026-12-24).

## s32 Gradients: one ramp entry per pixel, the ramp itself, focal ratios, and Linux against Windows (s32 w2-gradients, 2026-12-24)

Captures (FP32, Linux and Windows): `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/wave-2-prep/filters-gradients/`
and `.../pre-launch-oracles/win-vs-lnx/`, `SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/lowq-recapture/png/`, and the trace
`.../session28-fanout-reports/trace-provenance/from_gnash__misc-ming.all__GradientFillTest.r1.txt`. The goldens of `visual/gradient_same_ratios`,
`gradient_nonsequential_ratios` and `avm2/graphics_gradients_nulls` are FP32 too. **Decision for all:** match Flash on Linux in the picture;
`BitmapData.draw` readback follows Windows, because the trace golden is a Windows recording. Code: `gradient_ramp.h`, `render_webgpu.c`
(`GRADIENT_INDEX_FNS`), `action.c` (`bd1_gradient_flush`).

- **Lookup, LOW and HIGH alike:** Flash reads one of the 256 entries, at the pixel's top-left corner, and never interpolates between entries.
  Linear: `floor(256 t)`. Ruffle samples at the pixel centre with a bilinear filter.
- **Radials differ by platform.** Windows cuts the distance. Linux rounds it, and for a pad spread it takes `rcpps(rsqrtps(r^2))`, the 12-bit SSE
  approximations, and never goes below entry 8: the centre of gnash `GradientFillTest`'s radials reads `0x0808ff` on Linux and `0x0000ff` on Windows.
  The approximation tables are Intel's; another make of CPU may give other pixels (unverified).
- **Duplicate and decreasing ratios:** the walk starts BEFORE the first record, so with ratios `[50, 50]` entry 51 still has the first colour; a
  decreasing pair keeps its first colour for its one entry. Ruffle starts at the first record and gives a decreasing pair the second colour.
- **`linearRGB`:** endpoints are cut to 8-bit linear light, the mix is cut to 8 bits, and the way back to sRGB is cut again (full scale returns 254).
  Ruffle keeps the linear values in floating point and converts per pixel.
- **Focal ratio from a script:** `trunc(255 f) / 256`, at most 250/256 either way; NaN gives -250/256. Ruffle: `trunc(256 f) / 256`, clamped at 0.98.
- **Exact ties of a linear ramp** depend on Flash's fixed-point step along the scanline (step rounded down, start rounded up, 18 bits below one entry).
  Readback has the whole rule; the renderer has its effect after the first few pixels of a span.
- **UNVERIFIED:** a focal value above 250/256 stored in the SWF; `undefined` passed as the focal ratio; a focal ratio on an AVM2 linear gradient (ignored here).

## s32 Small AVM2 rules measured: string sums, typed nulls, blend rounding, atom width, weak keys (s32 w2-avm2-rules, 2026-12-24)

Captures (FP32 LNX unless named): `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/w1-avm2-small/`
(`ConcatIdentity`, `TypedNulls`, `BlendAlpha`, `AtomSort` LNX and WIN, `WeakKeys` x3, `text_l*_r*`). This replaces what the w1-avm2-small entry above
calls unverified. Ruffle was not run on them. **Decision for all:** match Flash. Prune criterion: Ruffle passes the named fixtures.

- **Two equal sums of string literals are one string object** within a method until the next branch target, nested sums and `try` blocks included
  (`regression/avm2_concat_identity`; it shows because a method read from a string, `s.AS3::toString`, is cached per string object). A label, another method, or a sum with a local ends it.
- **A null has a kind** (`regression/avm2_typed_nulls`): coercing null or undefined to String gives a String null, a primitive for `toString` / `valueOf`; every
  other null (the literal, `Object`, a class) is an object null, not a primitive.
- **`BitmapData.draw` with a blend mode** (`regression/avm2_blend_alpha`, 1,100 pixels, all equal): on premultiplied bytes each channel is
  `(s (255 - da) + d (255 - sa) + T) / 255`, truncated once; T is `s d` for multiply, max / min of `s da` and `d sa` for lighten / darken, their distance for
  difference, `(da - d) sa` with s = sa for invert, and for overlay / hardlight `2 s d` or `sa da - 2 (da - d)(sa - s) - 1`. Subtract adds the alphas.
  Alpha 0 and 1 on either side follow it too (`regression/avm2_blend_transparent_ends`); with a transparent source OVERLAY still takes one off a bright channel.
- **Integer atoms in the 64-bit player are the int range**, not 53 bits: 2^31 - 1 is one and 2^31 is a double. The 32-bit player's limit is 2^28
  (`regression/avm2_sort_int_atoms`, `_32bit`, the latter against the Windows capture). The int range includes -2^31 (FP32 LNX, `wave-1-captures/w2-avm2-rules/atom_min.lnx.txt`).
- **Weak `Dictionary` keys** (`regression/avm2_weak_dictionary_keys`): an unreachable `new Object()` is gone by the first `enterFrame` with nothing allocated; an
  unreachable `Sprite` stays for all 120 frames and 192,000 allocations. That fits reference counting plus a rare full collection, which is our reading and
  not a measurement. Ours drops plain keys at its next collection (every 512 KB), so later than Flash, and keeps display objects while the heap is below 8 MB.
- **A centred `TextField` with `autoSize`** rounds its left edge half up to the twip: seven widths, both parities (`regression/avm2_autosize_center_tie` is one).
- **A `Timer` listener's stack trace shows `Timer/_timerDispatch` and `Timer/tick`**, and a `timerComplete` listener's `dispatchEventFunction`, `dispatchEvent` and `Timer/tick`
  (`regression/avm2_timer_stack_trace`): Flash's `Timer` is AS3 code. Ruffle was not run on it.

## s32 Embedded text: imported fonts, SmallText advances, caret room, cut words, late layout (s32 w2-embedded-text, 2026-12-24)

Captures, FP32 Linux: `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/tf_v{6,7,8}.lnx.txt`, graded as `regression/avm1_textfield_layout_v{6,7,8}`.
**Decision for all:** match Flash. Prune criterion: Ruffle passes the named rows.

- **`TextFormat.getTextExtent` finds an imported font** (gnash `TextFormat-v7`, `-v8`: Bitstream Vera Sans from `Dejagnu.swf`). The width argument is a
  field's: the two gutters come off before the text wraps. Below SWF 8 every number of the answer is cut to a whole pixel. From SWF 8 a 26 px word is cut
  in 26 px of room; that last twip is known from one word and does not hold in fields (`avm2/edittext_wordwrap_word`).
- **A SmallText font measures and paints in whole pixels, SWF 7 and up**: each advance is cut to a twip and then rounded up (12 px Bitstream Vera Sans "H",
  9.02 px, is 9). It holds for `textWidth`, `autoSize` and `getTextExtent` (gnash `EmbeddedFontTest`; the captures). Ruffle uses the exact advance.
- **The caret's room in an input field with `autoSize`** is a quarter of the line height: 3.45 px for a 13.9 px line, 2.5 for 10
  (`avm2/edittext_autosize_height_input`), and in device text the nearest pixel, 4 for 14 and 3 for 12. Ruffle always adds 2.5.
  A `type` set after `autoSize` does not resize the field.
- **A centred `autoSize` field in AVM1** (SWF 6 to 8) spans the floor of half its width to each side, so an odd width loses a twip (captures: 40.4 for 40.45).
- **Words cut by characters**: from SWF 8 all trailing spaces stay on the word's last line, and a cut that uses up the text starts no further line. Below
  SWF 8 one trailing space may hang over the edge.
- **`width = x` on an AVM2 field lays it out later** (`from_shumway/flash_text_TextField2`, golden = FP32 Windows): `numLines`, `getLineText` and
  `getLineLength` answer for the old width until `textWidth` or `text =` (the same text too) runs, or the frame ends. Ruffle lays out at once. Which other members force the layout
  is unverified.
- **Right-aligned embedded text in AVM2** ends one twip short of the right gutter (`avm2/edittext_device_transform_layout`).
- **`getLineMetrics` gives the leading of the line's first span**, 2 for spans of 2 and 4 (`from_shumway/flash_text_TextField`). The hit tests use the largest
  (`avm2/edittext_get_line_index_at_point`), as Ruffle does for both.
- **`clip._parent = x`** stores a value that `clip._parent` then reads, as on a text field (captures, SWF 6 to 8). Ruffle drops it.
## s32 AVM1 children of an AVM2 movie: `complete` comes before the child's script (s32 w2-avm2-loaders, 2026-12-24)

Captures (FP32): `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/avm2_loads_avm1.*` (4 Linux and 3 Windows runs, all the same) and `order.lnx.txt`.
**Decision for all:** match Flash. Prune criterion: Ruffle prints `Load complete!` first in `mixed_avm/avm2_loads_avm1`.

- **The first script of a loaded AVM1 movie runs in the tick after `complete`**, after `enterFrame`. `mixed_avm/avm2_loads_avm1` has the child's
  `hello from avm1!` before `Load complete!`, which is Ruffle's order; upstream's `test.toml` says so too. The whole golden, its mouse
  click included, is a Flash capture now (`after-interim-3/avm2_loads_avm1.mouse.lnx.txt`).
- **One poll per tick** (`regression/avm2_load_order`): Flash delivers `Loader` and `URLLoader` loads together, in the order they were started, after
  `exitFrame`; a load of the movie's first tick, or one started by a handler of the poll, waits for the next one. Ruffle delivers them at once. An image becomes the Loader's child in the next tick, and `complete` follows its `exitFrame`.
- **`LocalConnection.send()` with no listener is an error**, also from a `complete` handler, and also when an AVM2 listener connects in the next tick
  (`regression/avm2_localconnection_no_listener`, `_from_complete`; Windows and Linux). An AVM1 child whose first script connects in the tick after `complete`
  still gets the message (`mixed_avm/avm2_loads_avm1_v9`, `_v10`; Windows and Linux). Why the two differ is not known.

## s32 Turned AVM2 objects: layers, projections and `BitmapData.draw` (s32 w2-3d-layers, 2026-12-24)

FP32 LNX captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/wave-2-prep/turned_layers.{high,low}.lnx.png` and
`turned_layers.lnx.txt`; the cells are numbered as in `w1-3d-objects-oracle/turned_layers/README.md` there. Fixtures: `regression/avm2_turned_layers_{high,low}`.
Ruffle paints no object turned out of the stage plane, so all of this differs. **Decision for all:** match Flash. Prune criterion: Ruffle draws `rotationY`.

- **One flat bitmap for each turned object**, with its filters (whose reach makes it larger), masks and children in it, stretched over the projected quad. The
  outline of the quad has its corners on whole pixels at LOW and on quarters at HIGH; the picture in it is read half a pixel off, bilinear at HIGH and by the nearest
  texel at LOW (cells 0, 1, 2, 6, 7, 18). The bitmap has one texel for each unit of the object's own space, whatever its scale (12, 13).
- **`opaqueBackground`** fills the whole bitmap, its transparent margin too (18). **`alpha`** goes to each shape, not to the group (5).
- **A turned child in a turned parent** has a bitmap of its own, and so have its flat siblings and the parent's own drawing (8).
- **A mask on a turned object** is painted into the flat bitmap unturned, as if the corner of the projected box were the bitmap's (3). **A turned mask**
  on a flat object masks nothing (11). **A turned object ignores its `scrollRect`** (9).
- **`transform.perspectiveProjection` set by a script** applies to the object and its children (see the next list): the angle spans the stage's width and the centre is a point of that object's space (16, 17).
  Until a frame was drawn, `getBounds` uses other numbers: the angle over 500 px, the centre at (250, 250) of the stage whatever `projectionCenter` says (trace lines 16, 17).
- **The size of a turned object that is off the stage** is its flat size (trace line 20).
- **`BitmapData.draw`** ignores the drawn object's own turn but still takes it through the flat bitmap, which softens it (14); a turned child is seen from the middle of
  the BitmapData, 55 degrees across its width (15).

More cells (s32 w4-turned-objects, 2026-12-25). FP32 LNX captures at HIGH and LOW: `turned_more` (27 cells, "m") and `turned_vary` (42, "v") in
`SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/wave-4-prep/`. Fixtures: `regression/avm2_turned_{more,vary}_{high,low}`.

- **A projection on the turned object itself** is used for it (m 6, v 0 to 5, 11). The centre is a point of the stage, taken through the 2D matrices of the object and of
  what it is in; an object with a 3D property has no 2D matrix, so its own place does not move the centre (m 6, 9, v 4, 5), while that of a flat parent does (m 7, 8).
- **`getBounds`, `width`, `localToGlobal`, `globalToLocal`** follow the picture once a frame was drawn (m, lines "c 11" to "c 14"). Before that they take 500 px and (250, 250).
  At LOW they also count that eye in quarter pixels: centre (1000, 1000), box edges on multiples of 4, `localToGlobal` a quarter of the place (m 6 to 9, v 0 to 11).
  This looks like a Flash bug; we replicate it. UNVERIFIED: whether a projection set again after a frame starts over (ours: yes).
- **At LOW the projected corners are rounded to whole pixels**, at HIGH to quarters, before the box is taken: 82 x 57 at LOW is 83 x 57 at HIGH (m, lines "c 0" to "c 28").
- **`width` and `height` of a turned object in a turned one** are its size without perspective, 64 x 41.15 for 64 x 64 at 50 degrees (m 9, v 6 to 9).
- **`scrollRect`** does not change the bounds of a turned object either (m, lines "c 26" to "c 28"). UNVERIFIED: hit tests (ours: ignored there too).
- **Masks.** A turned object whose mask is turned, or is in something turned, is not drawn at all, not even for `z = 0` (m 5, 24, v 20, 21, 23, 28). A turned object in a flat mask
  paints nothing into it, so the maskee is empty (v 22). A mask on a turned container that holds a turned object does nothing (m 16). A flat container that holds one is
  masked as usual (m 15, v 27).
- **A mask and a filter on the same turned object:** the mask moves right and down by the reach of the filter to the left and top (m 3, v 30 to 34). A filter on the mask itself
  blurs the mask (v 35); ours ignores it.
- **`BitmapData.draw(container, matrix)`** does not apply the matrix to a turned child (m 21, 26, v 12 to 16 equal v 17).
- **The flat bitmap of a container** has two transparent texels at the right and bottom, that of a `Shape` three. A point between two texels reads the lower one at LOW (v 17, 36).

## s32 `fileList`, blurs without room, and drags within one script (s32 w3-avm1-small, 2026-12-25)

FP32 LNX captures, all under `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/`: `after-interim-3/gi_probe_v{6,7,8,9,10,15}.lnx.txt`,
`w2-avm1-media/blur_zero.lnx.txt` and `w3-avm1-small/*.lnx.txt`. **Decision for all:** match Flash.

- **`new FileReferenceList().fileList`** is an empty array, so it converts to `""` (`regression/avm1_native_instances_v{6,8,15}`). Ruffle's own goldens,
  `avm1/file_reference_list_browse_cancel` and `_select`, print `undefined`; they run on the test harness's dialogs and were not recorded in Flash. After a
  cancelled dialog Flash's list is still empty (`after-wave-3/file_cancel_dialog.lnx.txt`). Prune criterion: Ruffle's `fileList` is an array from the start.
- **A `BlurFilter` whose rim fits on no side of the target** (`regression/avm1_blur_edges_q1`, `_q2`) stays inside the target: the source is placed there, every pass reads the
  outermost pixels again beyond the target's edges, and the blur is at most half as wide and high as the target. Ruffle always blurs against an empty outside. The same for
  every pair of opaque and transparent bitmaps (`regression/avm1_applyfilter_kernels` has the mixed one).
- **`applyFilter` with a plain object** instead of a filter returns -5 (`regression/avm1_applyfilter_convolution_not_cm`); Ruffle returns -1.
- **`startDrag` and `stopDrag` in one script** move nothing, even with `lockCenter` (`regression/avm1_string_targets_swf{6,8}`). How Ruffle behaves here is unverified.

## s32 Display filters: Flash works in whole levels, Ruffle in floats (s32 w2-filters, 2026-12-24)

Captures: Flash Player 32, Linux and Windows, at each test's own quality:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/wave-2-prep/filters-gradients/visual__filters__<test>.<quality>.{lnx,win}.png`.
**Decision for all:** match Flash. Prune criterion: Ruffle's picture of the named row equals the capture.

- **Blur** (`blur_pass_scaling`, `glow_pass_scaling`): each pass is `floor(sum / size)`, every X pass before the first Y pass, the size kept to 6
  significant bits. Ruffle samples linearly between texels. Its goldens are up to 2 levels (73,140 channels) and 100 levels (280 channels) off
  Flash, and Linux equals Windows on both rows.
- **Displacement** (`displacement_map_through_filters`, `displacement_map`): the source is read bilinearly at 1/256 px with each weight floored to
  8 bits, alpha included, so an opaque source comes out at alpha 253 to 255. Outside the map nothing moves (Ruffle moves by half a level). Mode
  `color` colours each tap outside the source, and paints a band around it as wide as the map's own longest displacement (values 100 to 156 at scale 50:
  5 px); mode `ignore` gives up one axis at a time, but only its whole pixels: the fraction stays (`regression/avm2_displacement_modes`). The first
  row's golden is 3,600 channels (up to 2 levels) off Flash; Linux equals Windows.
- **Glow, drop shadow and bevel** (`glow_with_alpha_strength`, `bevel*`): the colour is multiplied by its alpha, then by the amount, each rounded to a level;
  the outer composite floors. An inner glow blurs the inverted alpha. A bevel reads the blurred alpha at 1/256 px.
- **A filtered object at quality LOW** (`drop_shadow_angles`) is rasterised in its own bitmap, placed at its translation rounded to whole pixels, ties
  to even, and laid over the stage with `src + (dst * (256 - alpha) >> 8)` (`from_shumway/acid/acid-filter`).
  A span end that ties goes to the even column of that bitmap, whose left edge is an odd number of px from the object.
- **A group alpha on a filtered bitmap** is `c * floor(256 * alpha) >> 8` (`empty_child_filter_bounds`; its golden is Flash's).

## s32 Expected outputs replaced by a ruling (⚖ the maintainer 2026-12-24)

An expected output is replaced without asking only when Flash Player 32 gives the same result on Linux and on Windows. These do not meet that rule; the ruling
covers exactly the tests named here. The captures are named in `ruffle-tests/flash_fixes/fixes.json`.

- **`GradientFillTest`, `output.fp10.txt`**: a Flash 10 recording; Flash 32 on Windows gives `0xfefe00` where it has `0xfffe00` (lines 225 and 230). The old recording is kept beside it.
- **`avm1/global_proto_decls_delete`**: a Windows recording; on Linux one line comes three lines earlier. The Windows file is kept beside it.
- **`avm1/get_variable_in_scope`**: an older recording; Flash 32 prints the "Parameters of primitive types" line twice, the same on Linux and Windows. The old one is kept beside it.
- **gnash `loadMovieTest` and `ButtonEventsTest`**: Flash 32 on Linux, mouse input included, equals them but for trailing blanks. The mouse cannot be replayed on Windows.
- **Pictures, now the Linux captures:** six with gradients (`from_shumway/gradient`, `acid/acid-gradient`, `acid/acid-gradient-0`, `avm1/movieclip_line_gradient_style`,
  `avm1/movieclip_begin_gradient_fill`, `visual/simple_shapes/gradients/radial`); eleven of `visual/filters` (`bevel`, `bevel_full`, `bevel_inner`, `bevel_outer`, `glow`,
  `glow_with_alpha_strength`, `glow_without_composite_source`, `drop_shadow`, `drop_shadow_angles`, `displacement_map`, `blur_size_grows`); `avm2/bitmapdata_applyfilter_blur`.
  The platforms differ mostly in the font of the labels and in how a ramp entry is chosen.
- **`DefineTextTest` stayed as it was** until 2026-12-25; see "s33 Two Gnash input files".

A second ruling of the same day covers these:

- **Pictures, now the Linux captures:** `visual/simple_shapes/scroll_rect_mask`, `visual/avm2_button_scroll_rect`, `from_shumway/acid/acid-text-escape`. Windows differs from Linux in 4, 6 and 6 channels.
- **`avm1/file_reference_list_browse_cancel`**: Flash 32 on Linux, its file dialog cancelled. `fileList` is empty before the dialog and after it, where the upstream file, from Ruffle's test harness, has `undefined`.
- **`avm1/file_reference_list_browse_select`**: **only line 1 is from Flash** (`fileList` is empty). The other lines are Ruffle's and were not recorded: they need a real choice of three files.
- **`avm2/sprite_dropTarget`**: the two lines of `TypeError: Error #1009` (7 and 8) are added. They are from a Linux recording of the test's SWF with one extra script that prints `ready`; the other lines of that recording equal the upstream file.
- **`from_shumway/flash_text_TextField`, `test.toml`**: the output stays Flash's. The test asks for the device font Arial, which cannot be shipped, so the file now names Liberation Sans, which has Arial's
  metrics, cut to ASCII and renamed `SansMetricSubset`. The font and its licence (SIL Open Font License 1.1) are in `ruffle-tests/flash_fixes/from_shumway/flash_text_TextField/`.

## s32 `BitmapData.draw()` at LOW, `scrollRect` inside a mask, SWF 5 text at LOW (s32 w3-pixel-tail, 2026-12-25)

Captures are FP32; paths are in `SWFRecomp-CC-history:SWFRecompDocs/plans/`. **Decision for all:** match Flash.

- **`draw()` does not anti-alias at stage quality LOW.** This corrects "AVM2 `BitmapData.draw()` at stage quality LOW: Flash anti-aliases, Ruffle does not" above,
  whose evidence was the golden of `from_shumway/acid/acid-bitmap-draw_quality_low`. That golden is a HIGH recording: FP32 at HIGH equals it exactly, and FP32 at LOW, Linux
  and Windows alike, is 30,511 px away from it (`session28-fanout-reports/lowq-recapture/provenance-audit/png/from_shumway__acid__acid-bitmap-draw_quality_low__output.low.png`).
  At LOW, `draw()` uses the stage's LOW rules: whole-px path points, no coverage. The two rows named there, `avm2/bitmapdata_opaque` and `avm2/blend_scroll`, have FP32
  LOW goldens and agree. An explicit quality given to `drawWithQuality` is used as given. Prune criterion: the golden of `_quality_low` is replaced upstream.
- **A `scrollRect` on a clip inside a mask does nothing:** it neither moves nor crops that clip (`visual/simple_shapes/scroll_rect_mask`, FP32 LOW; Ruffle applies both).
  Whether that also holds for the mask clip's own `scrollRect`, or under a timeline mask, is not captured.
- **SWF 5 text at LOW rounds a half px up;** SWF 6 rounds it to the even px. gnash's `place_object_test` and `shape_test` (SWF 5) and `morph_test1` (SWF 6) draw the same line of
  text and Flash's pictures of it differ by 9 px (`session27-fanout-reports/golden-provenance/*newstub*`). SWF 7 and later at LOW follow SWF 6 in every golden we have.

## s32 AVM2 `NetStream` seeking, weak `Dictionary` keys and `callproplex` (s32 w3-avm2-media, 2026-12-25)

FP32 LNX captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/w3-avm2-media/` (`ns_*`, `weak_second_*`, `lex_call`) and
`w2-avm2-rules/weak_kinds.r{1,2}.lnx.txt` beside it. **Decision for all:** match Flash, except where a golden made with Ruffle's timing would be lost.

- **`NetStream.seek()` lands on the first keyframe at or after the target**, also when it seeks back (`ns_seek`). Ruffle takes the keyframe before the target.
- **Past the last keyframe**: `Seek.InvalidTime` (level `error`), `Play.Stop`, and `Buffer.Flush` a frame or more later. Ruffle has none of this.
- **`Play.Start` comes after `play()` has returned**, in the same frame. `play(null)` stops the stream and `time` stays; `close()` and `dispose()` set it to 0.
- **`resume()` and `togglePause()` send `Unpause.Notify`** inside the call, also on a stopped stream. Ruffle sends nothing.
- **`Buffer.Flush` comes when the file has been read to its end**, about 2.5 s before `Play.Stop`; `bufferLength` is 2.5 s and up to one more tag while the stream plays.
- **What we do not match**, because of `avm2/netstream_seek_flv` and `netstream_play_flv`, whose goldens upstream edited to Ruffle's timing (`81740d09f`): the first
  `Buffer.Full` comes two or three frames after `onMetaData`, not before it; one comes after a seek of a paused stream; one comes between `Play.Stop` and
  `Buffer.Empty`. Flash's own times and the place of `Buffer.Full` vary between runs of `netstream_seek_flv`, so its golden stays.
- **Weak `Dictionary` keys that refer back to themselves stay** (`regression/avm2_weak_key_kinds`, `avm2_weak_key_cycles`): an object in a cycle, a dispatcher that
  listens to itself, and a function (its `prototype` has it as `constructor`). A `BitmapData` goes at once, unless it was the last key made: then it stayed for
  29 frames (`weak_kinds`) or 400 and more (`weak_second_*`). We drop that one at the next collection; what decides in Flash is not known.
- **`callproplex`** calls a method with the object it was found on as `this`, as Ruffle does, and a function in a slot with none (`regression/avm2_callproplex_this`).

## s32 More pictures that were not Flash's (s32 coordinator, 2026-12-24)

Flash Player 32 on Linux and on Windows give the same picture for each of these, and the upstream golden is another one, so `ruffle-tests/flash_fixes/` replaces it. Captures:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/after-wave-3/`; for the first row see its entry in `fixes.json`.

- `from_shumway/acid/acid-bitmap-draw_quality_low`: the golden is Flash's picture at HIGH, but the test runs at LOW, where `BitmapData.draw()` has no antialiasing.
- `text/auto_size/{width,height,return}`, `from_shumway/acid/acid-text-6` (the last frame; `frame5` was not captured), `from_shumway/acid/acid-text-x`: Ruffle's pictures of text at LOW.

Prune criterion for each: the upstream golden equals the capture.

## s32 quality=HIGH: 16 samples on a 4 x 4 grid, not 4 (s32 w4-high-raster, 2026-12-24)

Flash's HIGH draws a shape with its LOW rasteriser on a grid 4 times finer in x and y, averages the colours of the 16 sub-pixels, and cuts the result to a whole level.
Edge levels are therefore sixteenths, cut: 15, 31, 47 and so on. Ruffle takes 4 samples: 64, 128, 191. **Decision:** match Flash for fills and strokes
(`hqs_*` in `render_webgpu.c`), in graded builds only. Real-time builds keep 4 samples, because the scan costs 14 to 26 ms of CPU per frame for 300 moving shapes.

- **Evidence:** the Flash golden of `avm2/graphics_draw_triangles` has 0 channels off with this rule, and 19 with exact crossings in x. The report,
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/w4-high-raster-report.md`, lists 87 pictures with a Flash golden: 78 get closer.
- **Two fills of one shape** share no pixel by blending: every sub-pixel belongs to the topmost one.
- **Mask edges and embedded text** are on the same grid since s33 (text: below).
- **Cached objects** (cacheAsBitmap) go through a transparent surface in Flash, which cuts coverage x colour to a whole level before the composite.
  We draw them straight to the stage and cut the alpha the same way: `visual/cache_as_bitmap/avm1_color` and `avm2/bitmapdata_draw_cab_quality` are exact.
- **`regression/avm2_parent_child_render`** had Ruffle's picture as its golden; it has Flash Player 32's now (Linux, `direct_shot.py`, HIGH;
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/after-wave-4/`).

## s32 `BitmapData.draw` of a linear gradient: exact ties (2026-12-24)

A pixel exactly between two entries of the ramp reads the upper or the lower one by the rounding of Flash's fixed-point walk: 19 bits below one entry, the position of the
span's first pixel rounded to the nearest, the step per pixel cut. This gives all 1,612 ties of `regression/avm2_gradient_ties` (FP32, Linux and Windows, HIGH and LOW). The spread wraps the entry number, not the position.
The golden of `regression/avm2_graphics_runtime` (`grad_mid`) was our own old value and is Flash's now. **Open:** AVM1's readback (`bd1_gradient_flush`) uses 18 bits with the start rounded up. That rule misses 17 of 806 ties of
the probe, but gnash `GradientFillTest` has a turned gradient that only it gets right; no probe has turned boxes yet.

## s33 AVM2 errors #1009 and #1010 do not name the member (2026-12-25)

Flash: `TypeError: Error #1009: Cannot access a property or method of a null object reference.` Ruffle adds ` (accessing field: name)` to both messages, and so did
we. **Decision:** match Flash (`avm2_error.c`, `avm2_throw_null_or_undefined`).

- **Evidence:** `avm2/sprite_dropTarget`, FP32 Linux:
  `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/after-wave-3/drop_target.lnx.txt`. No golden in the downloaded suites has the suffix.

## s33 AVM1 `nextFrame()` on the last frame and `prevFrame()` on the first one stop the clip (2026-12-25)

Flash Player 32 stops the clip where it stands, for the root and for sprites, as a method and as an opcode, in handlers and in frame scripts. Ruffle
(`MovieClip::next_frame`, `prev_frame`) does nothing there, so the clip plays on. **Decision:** match Flash (`action.c`, `mcStopInPlace`).

- **Evidence:** FP32 Linux, `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-1-captures/w1-trace-small/` (`edge/`, `sprite/`). Fixtures:
  `regression/avm1_root_nav_past_end`, `avm1_sprite_nav_past_end`, `avm1_sprite_nav_past_end_prev`.
## s33 Translucent paint: the paint below is cut, not rounded (s33 w1-translucent, 2026-12-25)

Flash draws a paint of alpha `a` over a pixel as `stored + ((below * (256 - a)) >> 8)`. `stored` is `(c * (a + 1)) >> 8` for an entry of a ramp and
`round(c * a / 255)` for solid paint and for bitmaps. Ruffle leaves the sum to the GPU, which rounds `below * (255 - a) / 255`: up to 2 levels off, mostly 1.
**Decision:** match Flash (`over_*` in `render_webgpu.c`), in graded builds only, because the shader needs a copy of the target.

- **Evidence:** `SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/wave-4-prep/draw_grad` (ramps, 360 of 360 values, readback and picture) and
  `.../wave-1-captures/after-wave-3/colormatrix.{lnx,win}.png` (a Bitmap with alpha at LOW, 125,316 of 125,316 channels on both systems; alpha 202 over 238 adds 50, not 49).
- **Golden of `avm2/bitmapdata_applyfilter_colormatrix`:** not Flash's. It differs from the Linux capture in 178,775 channels and from the Windows capture in 176,698, by at most 2; the test's tolerance hides it.
- **Not matched:** everything at quality HIGH, objects on turned or filtered layers, and the composite of a layer.

## s33 Linear gradients: one walk along the scanline, straight and turned (2026-12-25)

This replaces the 18-bit and 19-bit rules of the two s32 sections above and closes the open point about AVM1. Flash walks every linear ramp the same way in AVM1 and AVM2, on the
stage and in `BitmapData.draw`, at LOW and HIGH. In units of 1/32768 ramp entry: the inverse matrix is single precision; a span starts at `round(ia * x0 + ic * y) + round(it)`;
every next pixel adds `floor(ia)`; after 256 pixels a new span starts. Code: `gradient_ramp.h` `gradient_walk_init`, `gradient_walk_at`; the same in WGSL, `render_webgpu.c` `GRAD_WALK_VS`.

- **Evidence (FP32):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/pre-launch-oracles/turned_ties/` and `turned_ties_avm1/`: all 96,768 pixels
  (`regression/avm1_turned_gradient_ties`, `avm2_turned_gradient_ties`). `regression/avm2_gradient_ties` and gnash `GradientFillTest` agree too.
- **Reflect and repeat** scale the translation of the gradient matrix by 255/256 and cut it to 1/256 px. With the 256-pixel spans, the Flash goldens of
  `visual/simple_shapes/gradients/reflect` and `repeat` are exact and `gradients` has 1 pixel left. No script capture covers these two spreads yet.
- **Windows** differs from Linux in one of the 42 cells, a box turned by 53.13 degrees: 4 pixels in AVM2, 3 in AVM1. **Decision:** follow Linux.
- **Closed since:** 83 of the 85 pixels of `regression/lowq_gradient_orient_probe` that were one entry off (see "s33 Where a gradient sits on the target" below).
- Ruffle samples the ramp at the pixel's centre with a bilinear filter, so it has no such ties.

## s33 Device text: Flash on Linux draws FreeType's bitmaps (2026-12-25)

Captures below are Flash Player 32 on Linux; `golden-provenance/` is `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/golden-provenance/`,
`wave-1-captures/` is in `session32-fanout-reports/` there. A test asks for this with `device_font_renderer = "freetype"` and `[fonts.*]` tables; every other test keeps our outlines.

- **Glyphs:** FreeType's default hinted, antialiased bitmap, at every stage quality, not an outline and not aliased at LOW. `visual/fonts/device-font` (`wave-1-captures/device-font.low.lnx.png`),
  `from_shumway/flash_text_TextField` (`golden-provenance/from_shumway__flash_text_TextField__output.direct-pinned.png`) and `from_shumway/hardwrap` (`from_shumway__hardwrap__output.png`) have 0 channels off.
- **Pens** are whole pixels: 232.95 becomes 233 (`visual/text/String_path_variable_button`), 231.5 becomes 231 (`from_shumway/captions`). Advances are the hinted ones: "E" of DejaVu Sans Bold at 30 px is 21, not 20.49 (`visual/fonts/font_lookup_as3`).
- **No kerning** of device text (`from_shumway/stylesheet`, `golden-provenance/from_shumway__stylesheet__output.png`). Ruffle kerns it.
- **`embedFonts` and the movie has no such face:** nothing is drawn (`visual/fonts/font_lookup_as3`, the right column's first four lines). Ruffle falls back to a device face.
- **The empty line behind a paragraph under a style sheet** has the paragraph's own font: 15 px in `from_shumway/captions`, on Linux and on Windows. Ruffle uses the field's default format, 12 px, and puts the field 4 px too low.

**Decision:** match Flash. Seven rows are graded against the Linux captures since 2026-12-25, with free faces from `flash_fixes/fonts/` named in their `test.toml` (ruling of the maintainer, an exception to rule 4 of `flash_fixes/README.md`):
`visual/fonts/{device-font,font_lookup_as3}`, `from_shumway/{flash_text_TextField,hardwrap,MaskTest-2,stylesheet,captions}`. Prune criterion: Ruffle renders device text with FreeType, or changes the named rule.

## s33 Text is painted in its exact colour byte (2026-12-25)

`text/style_changes_in_html`, 0xFF99CC: FP32 paints 255,153,204, Ruffle 255,152,203 (`Fixed8::from_f32(c / 255)`). Capture:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/w1-local-oracles/w2-lowq-land/screen/text_style_changes_in_html.lnx.low.png` (Windows: 2 channels differ from it, in one pixel).
AVM1 text now takes the exact byte on every path, not only when skewed (the s29 entry above). The picture then has 0 channels off that capture; the golden, Ruffle's, has 24,446. **Decision:** match Flash.

## s33 TextLine: `width` breaks lines, and `getBaselinePosition` answers (2026-12-25)

`visual/definefont4` (`golden-provenance/visual__definefont4__output.png`, Linux and Windows alike): FP32 breaks the 657 px paragraph at the 406 px that TLF asks for, and TLF puts the first baseline one ascent
below the frame's top, which it computes from `getBaselinePosition("ascent")`. In Ruffle `createTextLine` breaks at separators only and `getBaselinePosition` is a stub that returns 0.
We do both for a DefineFont4 face of the movie. The `ideographic*` baselines still return 0 (unverified). **Decision:** match Flash.

## s33 A displacement map in a scaled window reaches one pixel further (2026-12-25)

`visual/filters/displacement_map_scales_with_screen`: when the window scales the stage by `s`, FP32 stretches a map `w` px wide over `w * s + 1` device px, Ruffle over `w * s`. Known at scale 2 only, on Linux only. Capture:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-1-captures/w1-pixel-tail/displacement_map_scales_with_screen.lnx.png` (window resized just before the grab, quality low).
Ours has 0 channels off it; the old golden, Ruffle's, had 2,615 above the test's tolerance. **Decision:** match Flash; the golden is the Linux capture since 2026-12-25 (ruling of the maintainer).

## s33 Embedded text at quality=HIGH (2026-12-25)

Flash puts embedded text on the 4 x 4 grid of its fills: the text object's origin, the pen from there and the outline from the pen each round to 1/4 px, ties to even. Ruffle draws glyphs with
4 samples at their exact place. **Decision:** match Flash (`hqs_glyph_run` in `render_webgpu.c`), in graded builds.

- **Evidence:** `regression/avm2_text_high`, a Flash Player 32 picture (the same on Linux and Windows; `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/pre-launch-oracles/high_text/`): plain text over the stage colour has no pixel off.
- **The outline's scale is single precision** and is applied first (font units to twips, then to 1/4 px): it decides the ties, and all 16 pixels that were left with exact ties.
- **The cut** to a whole level needs the ground. Ours assumes the stage colour, so paint over another colour can be one level off.
- **Letters that share a pixel** are one shape: their sub-pixels add up.
- **"Advanced" text** has the same pixels at HIGH as at LOW.
- **Not matched:** text drawn by `BitmapData.draw`, and the exact place of "advanced" glyphs.

## s33 Linear gradients: the translation and the two steps, exactly (2026-12-25)

This corrects the reflect and repeat bullet of "s33 Linear gradients: one walk along the scanline" above and closes its open point. Code: `gradient_ramp.h` `gradient_place`, `gradient_walk_init`; WGSL: `render_webgpu.c` `GRAD_WALK_VS`.

- **Translation:** cut to whole twips (a script's 274.875 px is 5,497 twips), times 255/256 with reflect and repeat, then to the NEAREST 1/256 px, ties to even. Pad ramps are rounded too. It was cut, and only with reflect and repeat.
- **Steps:** twips become px by a single-precision product with `0.05f`. After the inversion the two steps are rounded to 16.16 numbers in gradient twips; the translation is computed before that.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-1-captures/w1-turned-gradients/spread_ties.lnx.txt` and `wide_ties.lnx.txt`: every pixel
  (`regression/avm2_gradient_spread_ties`, `avm2_gradient_wide_ties`). The linear cells of `regression/lowq_gradient_orient_probe` and the turned reflect ramp of `visual/simple_shapes/gradients/gradients` agree too.
- **Captured since:** a negative translation is cut toward zero, as here. The rounding to 1/256 px comes AFTER the object's matrix; see the next entry.
- **Decision:** match Flash. Ruffle samples the ramp at the pixel's centre with a bilinear filter, so it has no such ties.

## s33 Where a gradient sits on the target: linear, radial and focal (2026-12-25)

One order for all three kinds. Code: `gradient_ramp.h` `gradient_place`; WGSL: `render_webgpu.c` `GRAD_WALK_VS`, `radial_pos`.

1. The gradient's own translation is a whole number of twips, times 255/256 with reflect and repeat. That holds for radial and focal ramps too; our AVM2 `draw` did not scale them.
2. Then the object's matrix.
3. The object's translation is snapped for the paint: `BitmapData.draw` at HIGH cuts it toward zero to 1/4 px (0.35 is 0.25, -0.65 is -0.5), either sign.
   At LOW the matrix of the `draw` is cut toward zero to a whole px (0.9 and -0.9 are 0, -3.35 is -3); a child's place below it is rounded to a whole px, x.5 down.
4. The sum is rounded to the nearest 1/256 px, ties to even.
5. Radial and focal ramps then use the inverse matrix in single precision, and are walked along the row (`gradient_radial_init`, `gradient_radial_seek`): with r = 1 / (1 - f^2) the entry is
   256 (f q r + sqrt(D)), D = q^2 r^2 + v^2 r. D is stepped by its two differences and f q r by one, in single precision, and both start afresh after 256 px. The sums drift by up to 0.38 of an entry, which no exact formula gives.

- **Focal ratio of a script:** AVM2 rounds 255 f to the nearest whole number of 1/256 (0.5 is 128); AVM1 cuts it (`drawing_api/gradient_focal_point`).
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-2-captures/radial_spread/output.fp32-lnx.txt` (`regression/avm2_gradient_radial_spread`): every pixel.
  `wave-2-captures/focal_steps/output.fp32-lnx.txt` there (`regression/avm2_gradient_focal_steps`): all but one of 81,920 pixels, HIGH and LOW. A child's place at LOW: `regression/lowq_gradient_orient_probe`.
- **Not matched:** one pixel of `avm2_gradient_focal_steps`, a radial value that is exactly x.5 in single precision (Flash 99, ours 100). The renderer (WGSL has no doubles) uses the exact formula of step 5 without the walk:
  2 pixels of the probe's focal cell are one entry off, and more would be far from the middle of a ramp. AVM1's `draw` keeps the exact formula too, its goldens are Windows recordings.
- **Unverified:** the snap on the stage at HIGH, and whether a `draw` at LOW also cuts the place of the SHAPE's edges (the captures show its gradient only; ours rounds the edges to the nearest px).
- **Decision:** match Flash.

## s33 A morph's colour is rounded, not cut (2026-12-25)

- **Flash:** a channel between the two ends is `(start * (65536 - ratio) + end * ratio) / 65536`, rounded to the nearest whole number. Red to blue at ratio 43691 is (85, 0, 170).
- **Ruffle:** cuts it (`lerp_color`, `as u8`): (84, 0, 170), which is its golden for `visual/cache_as_bitmap/morph`.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/golden-provenance/visual__cache_as_bitmap__morph__output.png`: ours is equal to it in every channel, Ruffle's golden is off by 1 in 2,832.
  `regression/avm2_morph` (3,600 channels off by 1 before, now 0) and `from_gnash/misc-ming.all/morph_test1` frames 2 to 5 (10,201 each before, now 0) have Flash goldens and agree.
- **Code:** `morph_lerp.h`.
- **Decision:** match Flash. `flash_fixes` carries the capture of `visual/cache_as_bitmap/morph` (Linux = Windows).
## s33 XML and XMLList: names in property queries, and the default XML namespace (2026-12-25)

Flash looks a name up on XML by two rules (avmplus `Toplevel::ToXMLName`, `CoerceE4XMultiname`). Code: `avm2_e4x.c` `avm2_e4x_name_from_mn`, `avm2_xml.c` `name_from_arg`, `attribute_name_from_arg`, `avm2_globals.c` `object_proto_set_property_is_enumerable`.
Ruffle's side is read from its source (`3901ab5e4`: `e4x.rs`, `object/xml_object.rs`, `globals/object.rs`), not run.

- **The default XML namespace is ADDED to a name; a static QName is left alone.** With `default xml namespace = "u"`, `xml.hasOwnProperty("d")` and `("e")` are both true for a plain `<d>` and a `<u::e>`.
  For names compiled as public QNames `xml.d.length()` is 1, `xml.e.length()` is 0, and `with (xml)` finds `d` and not `e`. Ruffle uses the default namespace alone for a property read, and never for `hasOwnProperty`.
- **`hasOwnProperty(QName)` uses the QName, plus the default namespace:** `new QName("u", "e")` finds `<u::e>`, `new QName("v", "d")` finds a plain `<d>`, `new QName("u", "*")` finds any child. Ruffle turns the QName into a string and finds nothing.
- **`hasOwnProperty(null)` and `(undefined)` throw #1010.** Ruffle looks for the names "null" and "undefined".
- **A processing instruction is not found by its name** (`"pi" in xml` is false for `<?pi x?>`). Ruffle finds it.
- **`setPropertyIsEnumerable` on an XML or XMLList throws #1056.** Ruffle does nothing.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-3-captures/xml/xml_property_queries.trace.txt` (`regression/avm2_xml_property_queries`, all 441 lines).
- **A static name with a namespace set**, which is what AS3 compilers write for `xml.d`, finds both `<d>` and `<u::d>` under the default namespace `u`. Ruffle finds the second only.
- **`child(QName)` and `descendants(QName)` add the default namespace too:** `xml.child(new QName("v", "d"))` finds a plain `<d>`. Ruffle keeps the QName's own namespace.
- **`attribute("b")` uses the default namespace alone:** under `u` it does not find a plain `b`, while `xml.@b` and `xml["@b"]` do. Ruffle finds it.
- **`toXMLString` never prints `xmlns=""`.** Ruffle prints it when the source text declares it.
- **Evidence for these four (FP32, Linux):** `wave-3-captures/xml/default_ns_names.trace.txt` there (`regression/avm2_xml_default_ns_names`, all 167 lines).
- **Decision:** match Flash.

## s33 Three pictures recorded on Linux only (2026-12-25)

`visual/filters/drop_shadow_scales_with_screen` (1,200 channels between Ruffle's golden and Flash), `avm2/loader_events` (188) and `visual/filters/displacement_map_scales_with_screen` (entry above) are graded against
Flash Player 32 on Linux; ours has 0 channels off all three. Windows is not captured, because that needs a picture of the whole desktop. Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-1-captures/w1-pixel-tail/`.
**Decision:** match Flash (ruling of the maintainer, 2026-12-25, for exactly these three).

`visual/filters/blur_scales_with_screen` followed by a ruling of the same day: 63,106 channels between Ruffle's golden and Flash, and ours is at most one level off Flash (1,060 channels, within the test's tolerance).
Outlines in a scaled window have whole-pixel widths, and a cached or blurred object is cut at its bounds: `session33-fanout-reports/w3-scaled-window-report.md` there.

## s33 argstest-v6 and -v7 on Linux (2026-12-25)

Gnash `actionscript.all/argstest-v6` and `-v7` list the members of `System.capabilities`; `manufacturer` comes after `language` on Linux and after `os` on Windows. Both files are Flash's.
The rows are graded against the Linux recordings `SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/pre-launch-oracles/native-table/from_gnash__actionscript.all__argstest-v{6,7}.lnx.txt`, and the Windows ones are kept beside them
(ruling of the maintainer, 2026-12-25). `argstest-v8` stays: its Linux capture is not complete.

## s33 Two Gnash input files (2026-12-25)

The goldens of gnash `misc-ming.all/KeyEventOrder` and `DefineTextTest` are Flash's, but Ruffle's `input.json` is not what was played for them. In `KeyEventOrder` the first key comes before the movie listens (one `Wait` added);
`DefineTextTest` has five clicks more than the golden counts (the last ten events removed). With such input Flash Player 32 on Linux prints both goldens exactly
(`SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-1-captures/w1-trace-small/`). **Decision:** corrected input files through `flash_fixes` (ruling of the maintainer, 2026-12-25, for exactly these two).

## s33 Where a morph's points and fills lie between the two ends (2026-12-25)

- **Points:** Flash takes both ends through the object's matrix, without its translation, and rounds them to whole device units (1 px at LOW, 1/4 px at HIGH, ties to even). It interpolates those units and rounds half up. Squares with left edges at 17 to 23 and 77 to 83 twips all lie at 3 px at the ratio 1/2 (LOW).
- **A line that is a curve at the other end** has the middle of its two rounded points, rounded down, as its control point.
- **Stroke widths, gradient stops, colours, focal point:** interpolated and rounded to whole numbers. **Matrices of gradients and bitmaps: not rounded**, except the place (tx, ty) of a bitmap, which goes to a whole twip. The ratio is always `ratio / 65536`, so 65535 is just short of the end; only a matrix shows that.
- **Mitres** are not cut at the limit of a DefineMorphShape2 line. Seen up to 3.8 with a limit of 3; longer ones were not tried.
- **Ruffle** rounds the interpolated point to whole twips and cuts the colour (`morph_shape.rs`).
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-3-captures/morph/`: `regression/avm1_morph_ties_*` exact; `avm1_morph_paints_low` 10 channels off, 2,587 with whole twips; `avm1_morph_shapes_low` 45 channels off by more than 2, 1,368 with whole twips.
- A crossing at exactly half a px goes up or to the even px by the version of the root movie: see "How an edge is drawn" below.

## s33 Bitmap levels above their alpha, and the colours of a PNG in a JPEG tag (2026-12-25)

Flash keeps a bitmap's colours multiplied by alpha. `DefineBitsLossless2` can hold a level above its alpha, and Flash does not correct it. What Ruffle does was not run, and is unknown but where it is named.

- **`getPixel32` of such a level:** `c * 255 / a`, rounded, is not limited; what does not fit in 8 bits is OR-ed into the channel above. Red 111, green 51 at alpha 51 reads `332bff00` (555 = 0x22B; 0x33 | 2 = 0x33).
- **On the stage** the level is added to what is left of the ground: red 60 at alpha 0 turns (20, 40, 160) into (80, 40, 160). At LOW the sum stops at 255.
- **`copyPixels` with `mergeAlpha`** stops at 255 in both VMs (`ffffd023`). Ruffle's `blend_over`, which `avm2_bitmap.c` copied until now, wraps (`ff03d023`).
- **A PNG in a DefineBitsJPEG2 tag** is multiplied as `c * a >> 8`, an opaque pixel left as it is: 200 at alpha 51 is stored as 39 and reads 195 (`c3`).
- **`perlinNoise`** in a transparent bitmap reads `ff` where a channel lies above the alpha and leaves the alpha alone (`regression/avm2_bitmap_points`). We take that as: the noise is limited to its alpha when it is stored.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-3-captures/fill_paints/`: `above_alpha_avm1.trace.txt`, `above_alpha_avm2.trace.txt`, `avm*_translucent_bitmap_*.trace.txt` and `.png`.
- **Not matched:** at HIGH a partly covered pixel of such a paint wraps past 255 in Flash; ours stops there.
- **Unverified:** a GIF in a JPEG tag, a PNG in DefineBitsJPEG3, and images loaded at run time (AVM1 cuts `c * a / 255`, from a golden; AVM2 as before).
- **Decision:** match Flash.

## s33 15-bit bitmaps, and which library bitmaps are transparent (2026-12-25)

- **Colours of 15-bit bitmaps** (format 4 of `DefineBitsLossless` and `DefineBitsLossless2`): Flash widens them by way of 5-6-5 bits with the free low bits set, 0 staying 0. `getPixel32` of the 5-bit levels 4, 8, 13, 17, 22, 26, 31 is `27 47 6f 8f b7 d7 ff` in red and blue and `23 43 6b 8f b7 d7 ff` in green. Ruffle computes `(c * 255 + 15) / 31` (`21 42 6b 8c b5 d6 ff`). The top bit has no effect in either tag.
- **`BitmapData.loadBitmap` in AVM1:** `transparent` is false for `DefineBitsLossless` and true for `DefineBitsLossless2`, even when every texel is opaque. Ruffle always says true. The same flag decides how `attachBitmap` draws the edges.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-4-captures/enlarged_bitmap/`: `avm1_lossless2_rgb15.lnx.txt`, `avm2_lossless2_rgb15.lnx.txt` and `.png`, `avm1_enlarged_bitmap_high.png`.
- **Unverified:** the levels 1 to 3 are not in the fixture. On the stage Flash shows some greens up to 3 levels lower than `getPixel32` reads them; ours shows what it reads.
- **Decision:** match Flash.

## s33 A cached clip under a colour transform, one level (2026-12-25)

`visual/cache_as_bitmap/color_transform`, quality LOW: in 364,500 channels Ruffle's golden is one level below Flash Player 32 (179 for 180, 217 for 218). Linux and Windows Flash give the same picture, and ours has 0 channels off it.
Who rendered the upstream golden is not known. How Flash computes these levels (the result of the transform is cut to a whole level, and the cached bitmap is laid over the stage once) is pinned by `regression/cached_groups_{low,high}`.
Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-4-captures/cached_low/`. Code: `CXFORM_OUT` in `render_webgpu.c`, graded builds only.
**Decision:** match Flash; the golden is replaced (`flash_fixes`).

## s33 How an edge is drawn depends on the SWF version of the root movie (2026-12-25)

Flash has two ways to walk an edge, and it picks one by the version of the movie that is the player's ROOT. The VM, the quality and who set it, and the version of a loaded movie do not matter.

| root | slopes and curve steps | a crossing at exactly half a unit | an object placed at x.5 px, LOW |
|---|---|---|---|
| 5 to 7 | 16.16 fixed point, cut | goes up | goes up |
| 8 to 12 | 16.16 fixed point, cut | goes up | goes to the even px |
| 13 to 15 | float | goes to the even one | goes to the even px |

- **Ruffle** has no such difference.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-5-captures/w5-version-edges/`: one scene as 14 movies. Ours is exact on both pictures taken without the window pin (`avm1_v08_script.nopin`, `avm2_v15_script.nopin`). Rows: `regression/avm1_root_edges_v05_low`, `avm1_root_edges_v08_low`, `avm2_root_edges_v15_low`; `visual/cache_as_bitmap/oversize/swf_9_masks` is an AVM2 movie of version 9.
- **What it does to captures:** the root of `tools/flash-oracle/run_image.py` is a movie of version 13, so a picture of a movie of version 12 or less taken through it is not what the player shows for that movie. Use `direct_shot.py`. The rows that still have such a golden are in `ruffle-tests/wrapper_goldens.txt` and are drawn as under that root.
- **Borders:** every root version from 5 to 15 was captured without the window pin (`SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-6-captures/w5-version-edges/`): 5 to 7 are equal, 8 to 12 are equal, 13 to 15 are equal, to the pixel.
- **Decision:** match Flash (`SWFModernRuntime/include/rendering/root_version.h`).
## s33 "Advanced" text, text as a mask, and `_alpha` of AVM1 fields (2026-12-25)

- **`antiAliasType = "advanced"`** (FlashType) is a second way to draw embedded text: each pixel takes a level from its distance to the outline. In AVM1, too, the property works when a script sets it, and so do `gridFitType`, `thickness` and `sharpness`. Setting `antiAliasType` in a later frame counts from then on. Ruffle was not run on any of this.
- **The ramp hangs on the size on the screen.** Without alignment zones: 0.79 px wide at 8 px, 0.65 at 12, 0.70 at 14, 0.94 at 24, 1.01 from 27 px on; its middle lies 0.09 to 0.13 px outside the outline. A font whose DefineFontAlignZones says medium or thick has its middle 0.08 px inside from 12 px on. `thickness` and `sharpness` move the two ends as the SWF specification says, in 1/10000 of the size, from -200 to 200 and from -400 to 400.
- **Place of upright text:** pens on 1/4 px, along the line on 1/8 px with `gridFitType` "pixel"; the baseline on a whole pixel with "pixel" and "subpixel", on 1/4 px with "none". AVM2 draws all of it half a pixel to the right; AVM1 one pixel to the right and half a pixel up. Static text without alignment zones stands as in AVM1; with zones half a pixel to the right, and one pixel with "pixel". Glyphs keep the fractions of a twip of their advances.
- **Turned text** is not rounded and stands where its matrix puts it, in AVM1 half a pixel further right and up.
- **Text as a mask** cuts in sixteenths, as text is drawn at HIGH. "Advanced" text masks as plain text does. In AVM1 a clip whose only content is a text field works as a mask.
- **`_alpha`** of an AVM1 field with an embedded font fades its text.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-5-captures/w5-text-runtime/` (five pictures), `.../wave-3-captures/draw_text/`, `.../pre-launch-oracles/high_text/`.
- **Not matched:** the alignment zones themselves (`acid-text-4` stands half a pixel further right in Flash); levels at corners and in curves, up to 25 of 255: Flash samples a stored distance field.
- **Unverified:** how the place of a text object is rounded at LOW between .40 and .45 px (from three rows); above which size "advanced" text is aliased (not up to 144 px); the medium and thick ramps in AVM1; `_alpha` of a clip around a field, and of the box of a field.
- **Decision:** match Flash.

## s33 Variables of AVM1 text fields (2026-12-25)

What a field bound to a variable shows, where Ruffle's source (`406411b25`) says something else. Ruffle itself was not run.

- **`addProperty` on the variable:** Flash Player 32 writes `undefined` to it, so the field reads "undefined" in SWF 8 and is empty in SWF 6; the getter is not asked for the field. Ruffle's `add_property` tells the field nothing, which leaves the old text. Pinned by `regression/avm1_field_variable_values_v6` and `_v8`, case `getter`.
- **A field whose clip comes after it, in the same frame or later:** Flash looks for the clip from the root, also for a relative path. A field in a clip with the variable `c.v` takes `_root.c`, not the clip `c` beside it, and `_parent.d.v` takes `_root.d` (`regression/avm1_field_variable_nested`, `_deep`, `_made`, `_late`, `avm1_edittext_path_variable_scope`). A field that was bound before finds its own clip again when that is put back. Ruffle looks from the clip the field stands in (`bind_variables`).
- **A field without "use outlines"** draws with the font of the machine as long as its `embedFonts` is false, and with the embedded glyphs once a script sets it, also when that comes later. Capture `avm1_field_outlines`; no fixture, because the picture depends on the installed fonts.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-7-captures/w7-field-variables/`.
- **Decision:** match Flash, except for the device font (see `NO_GO_REGISTER.md` on device fonts), where the embedded glyphs stand in.
## s33 Alignment zones, curves and levels of "advanced" text (2026-12-25)

This settles the "Not matched" line and three points of the entry on "advanced" text above. Ruffle was not run on any of this.

- **DefineFontAlignZones** holds four numbers per glyph, in em: the left edge, the base line (0), the width from there to the right zone, and the height. A mask byte says which axis counts. The numbers have no hidden bit: m / 1024 * 2^(e - 16).
- **With `gridFitType` "none"**, and in turned text, the zones do nothing.
- **"pixel" and "subpixel"** stretch and move the glyph. Its height becomes floor(h + .75) px. The width to its right zone goes to the nearest whole pixel ("pixel") or third of a pixel ("subpixel"), then its left edge does. In a text field with "pixel", what a glyph was moved by and grew by is handed on to the next one; in static text and with "subpixel" each glyph stands for itself.
- **The half pixel "further right and up"** hangs on the SWF version of the movie that holds the text (12 or less has it), not on the VM or the zones, nor on the version of the root, as edges do (`regression/lowq_static_text`: a movie of version 8 under a root of version 13).
- **Curves** are cut into the fewest chords that stay within .1 px of the curve: 1 up to a height of .1 px, 2 up to .4, 3 up to .9.
- **Levels** are floor(255 (d - lo) / (hi - lo)) of 256. There is no stored distance field: the chords explain the levels in curves, and 96 to 100 % of the edge pixels are exact.
- **Ends of the ramp**, straight between these sizes (pt = 3/4 of the px): thin 6 pt -.53 / .25, 9 pt -.44 / .20, 10 pt -.438 / .238, from 20 pt -.60 / .40; medium 6 pt -.44 / .436, 9 to 13 pt -.42 / .56, from 20 pt -.47 / .61; thick to 12 pt -.42 / .56, from 20 pt -.47 / .61.
- **Aliased** from 150 px on (140 px is not) in a text field; static text is still "advanced" at 190 px.
- **Two fonts with the same outlines** share their glyphs: the second one is drawn with the zones of the first. Not matched.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-7-captures/w7-align-zones/` (nine pictures). Rows: `regression/avm1_text_zones`, `avm2_text_zones` and those that begin with these names.
- **Not matched:** a few glyphs whose edge lies within .09 px of a tie; `visual/fonts/duplicate_font` has another ramp (-.29 / .78 at 12 px, thick), not explained.
- **Decision:** match Flash.
## s33 Order of loads, of mouse events, and `hitTest` in the frame of a move, AVM1 (2026-12-25)

What Flash Player 32 does. Ruffle was not run on these movies; where a line names it, that is from its source.

- **Loads.** All loads of a tick arrive in one slot after the frame scripts and `onEnterFrame`; those of the first frame a tick later. First the `onLoadInit`s of the last tick, newest first; then the events of the `loadClip`s, oldest first, `onLoadError` among them; then the frame 1s of all movies, newest first, whether `loadMovie` or `loadClip`, clip or level. Of two loads into one clip only the later runs, with one `onLoadInit`.
- **`hitTest(x, y, true)`** needs the point in the present box and on the shape where it was last drawn, at each nested clip. The forms with two arguments, with `false` and with a clip take the new place.
- **Mouse events.** Newest clip first, each its `onClipEvent` and then its method, `_root` last, `_root.onMouseMove` too; then the listeners; then what is released, all rollOut, all rollOver. The place of the rolls among the listener calls is a race: three runs of one movie differ there. We put the listeners first.
- **One target:** the topmost clip or button takes the mouse. A clip with any mouse clip event (one `onClipEvent(rollOut)` is enough) covers what is below it and what is in it, as one with a mouse method does. `onClipEvent(mouseMove)` and `(enterFrame)` cover nothing.
- **Button held down:** another clip gets nothing until it is let go; `onRollOver` then follows `releaseOutside` at once. `onClipEvent(release)` comes only on the clip itself, `releaseOutside` everywhere else.
- **Menus** (`TrackAsMenu` of the DefineButton2 tag, or `trackAsMenu` set by a script, which wins either way): when a menu or nothing was pressed, each menu that the held mouse comes on is entered (`onDragOver`, on(idle to down)) and left (`onDragOut`, on(down to idle), not `on(dragOut)`), and the one it is let go on gets the release. A menu that was left gets no `releaseOutside`. When something that is no menu was pressed, no menu is entered.
- **Resting mouse:** looked up each frame by the `hitTest` rule, once the mouse has moved.
- **Drag:** the clip and its `_droptarget` follow after the handlers of a move, and only on a mouse event. Ruffle's `Player::update_drag` also runs once a frame.
- **Bounds of an empty clip** seen from another: the point 0x7FFFFFF (twips) taken through each matrix up to the stage and back.

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session33-fanout-reports/wave-7-captures/w7-event-order/`. Rows: `regression/avm1_loads_*`, `avm1_hit_*`, `avm1_mouse_order`, `_resting`, `_drag`, `_cover`, `_let_go`, `_menu`, `avm1_empty_bounds_seen`.
**Not matched:** the empty bounds of turned clips nested in turned clips, up to 1.6 px in 20 million (`w7_empty_bounds`).
**Decision:** match Flash.

## s34 Buttons that overlap, and `enabled = false`, AVM1 (2026-12-26)

What Flash Player 32 does, the same at SWF 6, 7, 8 and 10. Ruffle was not run on these movies; where a line names it, that is from its source.

- **A button hides what is below it**, whether it has `on()` actions, methods or neither. The methods of a button follow this as its `on()` actions do.
- **Switched off, it still hides.** A clip or button with `enabled = false` hears no roll, press or release, and what is below it hears none either. A parent that is switched off and has no mouse handler of its own does not matter to its children.
- **`enabled` is read once for an event.** The method still follows the clip event or `on()` action that switched the clip off.
- **Switched off while pressed**, it gets no `release`, `releaseOutside` or `dragOut`, and it holds the mouse no longer: a menu is entered with the button still down. Switched on again after the release, it gets no rollOut.
- **Switched off and on under a mouse that stays on it with the button up:** no new rollOver, and rollOut when the mouse leaves. Entered while switched off: rollOver as soon as it is on again.
- **Menus:** one that is switched off is not entered. A press on something switched off counts as a press on nothing.
- Ruffle asks `enabled` in `filter_clip_event` (clips) and `event_dispatch` (buttons), separately for each event it derives.

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session34-fanout-reports/pre-launch-oracles/mouse/` and `SWFRecomp-CC-history:SWFRecompDocs/plans/session34-fanout-reports/wave-1-captures/w1-mouse-rest/`. Rows: `regression/avm1_mouse_buttons`, `_enabled`, `_menus_off`, `_switch`.
**Decision:** match Flash.

## s34 AVM1 names with a path, and clips named like a global class (2026-12-26)

What Flash Player 32 does in SWF 5, 6, 7, 8 and 10. Ruffle was not run; where a line names it, that is from its source (`406411b25`).

- **Reading `a.v`, `a/b:v`, `this.v`:** each scope (with-objects, function locals, target clip, `_global`) resolves the whole target from itself, and the first whose target has the variable gives it. Ruffle's `get_variable` does the same.
- **Writing** takes the first such target that has the variable itself, but not that of `_global`. If there is none, the variable is made on the target as the target clip sees it, or else as `_global` does, and in this step `this` is no keyword. So `this.v`, `this:v` and `this.a.v` change a variable that is there and never make one, and in `with (c)` a new `a.v` goes to `_root.a` although `c.a` exists. Ruffle's `set_variable` makes it on the first scope whose target resolves, `this` included.
- **An empty target** (`:v`, `.v`, `./v`) reads undefined and writes nothing. Ruffle's `set_variable` gives an empty target the innermost scope, so it writes `v` there.
- **`var` in a function** stores the name as it is, dots included, as a local variable. On a timeline it is a plain write.
- **The debug line about primitive types** comes once per scope whose walk meets one, and from SWF 7 once more for each when a read finds nothing.
- **A clip named like a global class, function or constant** hides it for code on the timeline that holds the clip, in every version, `NaN`, `Infinity`, `undefined` and `null` included. Calling it or `new` gives undefined. In SWF 5 and 6 case is ignored, so a clip `number` hides `Number`. Code of another clip still gets the class.
- **`delete number`** with a clip or text field `number` there deletes the class and leaves the clip.
- **The variable of a field made by `createTextField`:** `this` is a plain name, an object is looked for from the root only, `:v` and `.v` are the field's own clip. Ruffle's `resolve_variable_path` treats `this` as a keyword.

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session34-fanout-reports/wave-1-captures/w1-avm1-names/`. Rows: `regression/avm1_names_*`.
**Not matched:** `super` in a method called on a clip (Flash: an object; ours: the clip); a string written to the `length` of an array (Flash keeps it); `this` in a function called by a path under `tellTarget`; `delete flash` and SWF 5 `delete function` a second time; `this` after `delete undefined.x` in SWF 5; fields with the variable `::v`, `.:v`, `../v`, `this._parent.v`, `this/..:v`, `v.` or `v:` (Flash: the root's `v`).
**Decision:** match Flash.

## s34 "Advanced" text: levels by font name and by colour (2026-12-26)

Tests: `visual/fonts/duplicate_font` (golden), and any movie with `antiAliasType = "advanced"` or CSMTextSettings.
**Flash Player 32:**
- 43 font names have a table of their own for how dark the edge of a letter is (`SWFModernRuntime/include/rendering/font_ramps.h`). The name must match in every letter and blank; it is the one in DefineFont3. "Impact" is one: rename the two fonts of `duplicate_font` and 6,096 channels change.
- The other fonts follow the hint of DefineFontAlignZones. Light text (.3 r + .59 g + .11 b over 200, after the colour transform) has other tables than dark text.
- A level l of 0 to 255 is mixed as `ground + ((colour - ground) * l >> 8)`, where a ground of 255 counts as 254 in the bracket.

The golden of `duplicate_font` is not Flash Player 32's: it differs from the capture in both lines of text. What Ruffle itself draws was not looked at.

Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session34-fanout-reports/wave-1-captures/w1-font-ramp/` and `.../pre-launch-oracles/duplicate_font/` (`orig/flash.low.png` for the golden). Rows: `regression/avm*_text_ramps*`.
**Decision:** match Flash.

## s34 Where "advanced" text stands, and fonts that share zones (2026-12-26)

This corrects two points of the entry on alignment zones above ("12 or less"; the place at LOW) and settles its "Not matched" lines on ties and on fonts with the same outlines. Ruffle was not run on any of this.

- **"pixel" in a text field:** the pen, with what the glyphs before it handed on, goes to 1/8 px. The left edge of the glyph, stretched with it, goes from there to a whole pixel. That move and the growth of the advance are handed on to the next pen before it is rounded. "subpixel": 1/4 px, then 1/3 px, nothing handed on.
- **The base line** goes to a whole pixel of the stage, a half to the even one, wherever the field stands.
- **The place of the text object** goes to a whole pixel first. At HIGH a half goes up in a movie of version 10 or more and in AVM2, to the even pixel in versions 8 and 9. At LOW it goes to the even pixel, .45 px goes down.
- **Half a pixel further right and up** is version 8 (and presumably less), not "12 or less". Versions 10 to 13 and AVM2 give equal pictures.
- **Fonts with the same outlines** use the alignment zones of the one that is drawn first, whatever their names and the order of their definitions. The weight is each font's own. What else than equal outlines would do is open.
- **The field's lower edge:** "advanced" text is cut 3 px below it, not at it. All four edges are the same (`regression/avm1_field_edges_*`).
- **`avm2/sprite_with_frames`:** the golden shows HIGH edges and a text rounded as at HIGH, while the test asks for LOW. FP32 at LOW puts that text one pixel elsewhere.
- **Evidence (FP32, Linux; the movie played as the root):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session34-fanout-reports/pre-launch-oracles/text_ties/`; for LOW `session30-fanout-reports/pre-launch-oracles/sprite_with_frames/lnx.low.png` and `session27-fanout-reports/golden-provenance/` (`acid-text`, `acid-chars`). Rows: `regression/avm1_text_ties_v9`, `avm1_text_ties_v10`, `avm2_text_ties`, `avm1_text_same_fonts`, `avm2_text_same_fonts`, `avm2_text_clip`.
- **Not matched:** the first glyph of `from_shumway/acid/acid-text-x` (100 px, "pixel") stands on a third of a pixel, not on a whole one.
- **Decision:** match Flash.

## s34 Three pictures of text that were not Flash's (s34 coordinator, 2026-12-25)

`from_shumway/acid/acid-text` (18,522 channels off), `from_shumway/acid/acid-chars` (3,024) and `visual/fonts/duplicate_font` (8,070): Flash Player 32 on Linux and on Windows
give the same picture at LOW, and the upstream golden is another one, so `ruffle-tests/flash_fixes/` replaces it.
Captures: `SWFRecomp-CC-history:SWFRecompDocs/plans/session34-fanout-reports/wave-1-captures/goldens/`.

Prune criterion for each: the upstream golden equals the capture.
**Decision:** match Flash.

## s34 What a blended child does to the bitmap below it (s34 `w2-group-alpha`, 2026-12-26)

Flash Player 32's behaviour, from captures. Ruffle was not run on any of this; what it does here is unverified.

- **ALPHA and ERASE act on every bitmap the parent has of its own**, not only on a LAYER: a parent in any other blend mode, with a filter, or with `cacheAsBitmap` is cut as well. With no such parent the child is not drawn.
- **Such a child is one group.** Its shapes are painted over each other first; then its own alpha multiplies the whole (more than 1 counts). In ALPHA what the child does not cover is kept, and an edge pixel is cut in part. A clip at alpha 0 cuts everything it covers, a shape placed at alpha 0 cuts nothing.
- **SUBTRACT, INVERT and HARDLIGHT over the clear part of a LAYER** (or of a MULTIPLY group) give the child's own colour. Where two paints of the child overlap there, the mode's formula holds: SUBTRACT gives black, INVERT white, HARDLIGHT up to one level less. ADD, DIFFERENCE, SCREEN, LIGHTEN, DARKEN, MULTIPLY and OVERLAY give the child's own colour in either case.
- **In a cached clip that is in no blend mode** the formula holds over the clear part everywhere, and the child sees that bitmap alone, not the stage.
- **Open:** in a MULTIPLY group that is itself in a LAYER, a child in ALPHA or ERASE leaves its own colour where the group was clear.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session34-fanout-reports/wave-2-captures/w2-group-alpha/`. Rows: `regression/avm{1,2}_child_alpha_*`, `avm{1,2}_child_places_*`, `avm{1,2}_empty_layer_*`, `avm{1,2}_child_rest_*`.
- **Decision:** match Flash.

## s34 Where text is cut, and ids defined twice (s34 `w3-text-edges`, 2026-12-26)

Flash Player 32's behaviour, from captures. Ruffle was not run on any of this; what it does here is unverified.

- **A field does not cut its letters.** They run over the border and past it, on every side. Only a line wider than the field (left margin, indent and advances against the width less 4 px; never with word wrap or `autoSize`) is cut, 2 px inside the field on all four sides.
  Device text is cut there at any width (`visual/fonts/font_lookup_as3`, left side; the others are not measured).
- **"Advanced" text** is cut 3 px outside the field on all sides. Below SWF 8 the setting is ignored.
- **A field that is cached or filtered**, or in a clip that is, is cut on the screen at its box and 1 px.
- **A line that does not fit whole** is left out, but for the first one shown. A field under 4 px wide or high shows no letters.
- **At HIGH the cut may fall inside a pixel.** At LOW it goes to whole pixels, and so does the box of a field that cuts.
- **Static text is not cut by the bounds of its tag**, unless the text object itself is cached or filtered (at the bounds, in whole pixels) or "advanced" (3 px outside).
- **The first definition of an id counts**, for every pair of kinds and also when the second comes in a later frame.
- **Letters outside all bounds of what changed** may be missing in Flash, because it repaints only that part. Not modelled.
- **Evidence (FP32, Linux):** `SWFRecomp-CC-history:SWFRecompDocs/plans/session34-fanout-reports/wave-3-captures/w3-text-edges/`. Rows: `regression/avm{1,2}_field_edges_*`, `avm{1,2}_field_cuts_*`, `avm{1,2}_text_bounds_*`, `avm{1,2}_taken_ids`.
- **Decision:** match Flash.
