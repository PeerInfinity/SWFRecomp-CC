# Accepted Permanent Diffs

Tests where some output lines will never match, and we have decided not to fix them.
Each entry explains *why* the diff is permanent and documents the decision.

This is distinct from `RUFFLE_VS_FLASH_DIFFERENCES.md`, which covers Ruffle-vs-Flash Player 32
differences, each checked against an FP32 capture. The cases
here are impossible to fix for more fundamental reasons.

> **Evidence status (B1, 2026-11-28):** every entry that cited no Flash Player 32 capture was re-run through the
> FP32 oracle. The result is in its `B1 follow-up` line: CAPTURE-BACKED, OBSOLETE, REFUTED (a real gap) or
> "golden is NOT Flash". Policy docs live in `ruffle-tests/policy/` (moved from `avm1/_investigation/`).

---

## Category 1: Platform/UB-Dependent Expected Output

The expected output was generated on a specific machine and depends on C undefined behavior
(integer overflow, out-of-range float-to-int conversion, floating-point rounding) that
produces different results on different compilers, platforms, or optimization levels. We
cannot portably replicate the specific UB values without introducing our own UB.

### `date` — NaN/Infinity year in multi-arg constructor (~9 diff pairs)

> **B1 follow-up, 2026-11-28: REFUTED: these lines are deterministic Flash output, not UB.** Run with the test's timezone (`TZ=NPT-5:45`), FP32 reproduces the golden on every line except the 5 that print the current time (the oracle has no mocked clock). All 46 of our differing lines, this entry's included, are lines FP32 prints exactly as the golden does (e.g. `FullYear = -2147481678` where we print `NaN`). This is a real gap, so `date` is removed from `ignored_tests.txt`. Capture: `ruffle-tests/policy/captures/b1/``avm1_date.tz.txt`.

**Example diff:**
```
- FullYear = -2147481748, ...
+ FullYear = ..., ...
```

When `new Date(NaN, 0)` or `new Date(Infinity, 0)` is called, the year argument is cast
via `(int32_t)year`. For NaN/Infinity this is C undefined behavior — the x86 `cvttsd2si`
instruction produces INT_MIN (−2147483648), but this is not guaranteed. The expected output
reflects the values produced by the specific Ruffle test machine. Our CI (Ubuntu x86_64)
may produce the same INT_MIN, or the compiler may generate different code. No portable fix
is possible without hardcoding UB-specific magic values.

### `date` — TimezoneOffset precision for extreme dates (~1 diff pair)

> **B1 follow-up, 2026-11-28: REFUTED.** See the first `date` entry: FP32 reproduces this line exactly. A real gap.

**Example diff:**
```
- TimezoneOffset = -345
+ TimezoneOffset = -345.002666667
```

For dates near the maximum representable timestamp (~8.64e15 ms), the UTC offset
calculation accumulates floating-point rounding error, producing a fractional offset
instead of the exact integer −345. This is a precision artefact with no clean fix short
of special-casing the offset calculation for extreme values.

### `native_subclasses` — Date toString timezone (1 diff line)

> **B1 follow-up, 2026-11-28: OBSOLETE.** With the test's timezone, FP32 == golden byte for byte, and the row passes. Capture: `ruffle-tests/policy/captures/b1/``avm1_native_subclasses.tz.txt`.

**Example diff:**
```
- super(123456): Thu Jan 1 05:47:03 GMT+0545 1970
+ super(123456): Wed Dec 31 16:02:03 GMT-0800 1969
```

The expected output was generated on a machine in the `GMT+0545` timezone (Nepal). Our CI
and dev machines produce a different timezone offset (e.g. `GMT-0800` for US Pacific).
Date.toString() is inherently timezone-dependent and no portable fix is possible.

---

## Category 2: Internally Inconsistent Expected Output

The expected output is mathematically self-contradictory — no correct implementation
could produce all of the expected values simultaneously. This is a bug in how the Ruffle
test expected output was generated.

### `date` — UTCHours at boundary −8.64e15 (~18 diff pairs)

> **B1 follow-up, 2026-11-28: REFUTED: the golden is not internally inconsistent.** FP32 reproduces these lines exactly (see the first `date` entry). A real gap.

**Example diff:**
```
- UTCHours = 0, UTCDate = 1
+ UTCHours = 23, UTCDate = 1
```

For timestamps near −8.64e15 ms (the minimum representable Flash date), the expected
output sometimes shows UTCHours=0 in a context where the local date fields (e.g.,
LocalDate=20 at UTC+5:45) require UTCHours=23 or 0+previous-day. The expected values
are internally inconsistent: given the UTC offset and the local fields, the UTCHours
value shown is wrong. Our UTCHours=23 is mathematically correct. This appears to be a
Ruffle test-generation bug affecting only the extreme negative boundary.

### `avm2/verify_method_info_duplicate` — trailing `#1065` contradicts a PASSING sibling (1 diff line of 2)

<!-- image-axis: none -->

Two `avm2` tests patch one byte of the same ASC-built SWF to corrupt its
`method_info` table, and both are `known_failure = true` upstream. Both errors are
raised from the *same loop* in our ABC parser, ten lines apart
(`SWFRecomp/src/abc/abc_parser.cpp`, `readMethodBody`): `#1027` for an
out-of-range method index, `#1121` for a duplicate method body. In both cases the
whole ABC is rejected at load, so the root `SymbolClass 0 → Test` binding cannot
resolve. Their captured Flash expectations disagree about what that prints:

| test | `output.txt` (graded) | `output.ruffle.txt` | our actual | status |
|---|---|---|---|---|
| `avm2/verify_method_info_oob` | `#1027` **alone** | `#1027` + `#1065` | `#1027` alone | **pass** |
| `avm2/verify_method_info_duplicate` | `#1121` + `ReferenceError #1065: Variable Test is not defined.` | (same 2 lines) | `#1121` alone | `output_mismatch` (1/2) |

```
  VerifyError: Error #1121: Method Test/hello() has a duplicate method body.
- ReferenceError: Error #1065: Variable Test is not defined.
+ <end of actual>
```

Emitting the trailing `#1065` after a file-level VerifyError — a ~5-line change
in `avm2_display_build_stage`'s `bound == NULL` arm — flips `_duplicate` to
**pass** and simultaneously demotes `_oob` from `pass` (Flash-correct) to
`ruffle_matched` (Ruffle-correct-only). Because `ruffle_matched` still counts in
`effective_pass`, the headline would read "+1, zero regressions" while a
Flash-matching test had silently been made Flash-wrong — the
`ruffle-matched-hides-regression` trap, diagnosed twice (session 10
`wave1-trace-leads.md` §"VERDICT: SKIP the blind version", session 11
`w2-triage-batch-report.md` §B2).

The only way to take the +1 is to key the `#1065` on load-error code `== 1121`,
i.e. to hard-code the inconsistency between two Flash captures into the runtime.
There is no parse-stage property that distinguishes the two SWFs (they differ by
one patched byte, and both errors come out of the same loop), so no principled
discriminator exists.

**Decision:** accept the 1-line diff; keep `_oob` Flash-correct. Listed in
`ruffle-tests/tests/swfs/avm2/ignored_tests.txt` (suite-local — the test has no
`[[image_comparisons]]` block, so a global entry would wrongly disposition a
pixel-axis row). **`verify_method_info_oob` is NOT ignore-listed: it passes**, and
listing a passing test hides a win (the 2026-08-01 prune criterion). Session 13's
board audit recommended ignore-listing both; the second half of that
recommendation is refuted by the results file. **Re-verified 2026-08-12 (session
14 hygiene) at baseline `fb36ba110` / run `31130292354`: `verify_method_info_oob`
is `status = pass` and `verify_method_info_duplicate` `output_mismatch` (1/2),
unchanged.** The recommendation to list `_oob` has now been raised in three
sessions and refuted in all three — it must not be listed while it passes;
the standing note lives in `avm2/ignored_tests.txt` beside the `_duplicate`
entry.

---

### `visual/filters/blur_quality` (image) — golden contradicts `visual/filters/blur_fractional` on identical filters (s26)

<!-- image-axis: visual/filters/blur_quality output -->

**Diff:** pass → fail after `w2-applyfilter-edge-growth` (205 332 outliers, max diff 9 vs tolerance 6), all of it in
12 cells: quality ≥ 7 with an even blur size.

**Why it can't be fixed:** both tests blur the same `Image` symbol (md5-identical PNG) with the same
`applyFilter(image, rect(0,0,80,80), Point(0,0), filter)`, at the same SWF version, by the same author in the same
week. Yet `blur_quality`'s golden is +1 level per pass relative to `blur_fractional`'s golden on identical
`BlurFilter(n,1,1)` cells (+1 on ~18 k of 19 200 channels for n = 2, 3, 4, 6, 7, 8; identical for 5 and 9). That bias
compounds with quality. No single model passes both goldens. Ours is the integer Flash model fitted offline, and it
reproduces `blur_fractional`, `avm2/bitmapdata_applyfilter_destpoint_edges` and `avm2/bitmapdata_filter_sourcerect`
exactly (max diff 0–1). The old pass was Ruffle's quantised weight accidentally reproducing the even-size bias, inside
the upstream tolerance of 6. Evidence:
`SWFRecomp-CC-history:SWFRecompDocs/plans/session26-fanout-reports/w2-applyfilter-edge-growth-report.md` §3.

**Decision:** keep the Flash-consistent model. The trace row still passes and is NOT ignored. **Prune criterion:** a
fresh Flash capture of either test re-decides which golden is wrong.

**s27: prune criterion MET (golden-provenance sweep).** Flash Player 32 LNX captures of both SWFs:
- `blur_fractional`'s golden is Flash-exact.
- `blur_quality`'s golden is 342 229 px off Flash (max 9).
- Our CI render of `blur_quality` equals the Flash capture at 0 px.

The golden is therefore not "internally inconsistent"; it is simply not Flash. The disposition now lives in
`RUFFLE_VS_FLASH_DIFFERENCES.md` §"`visual/filters/blur_quality` (image): the golden is not Flash". This entry is kept
for the s26 mechanism analysis only. Evidence: `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/golden-provenance.md`.

## Category 3: Flash Implementation Quirks We Do Not Replicate

Undocumented or locale-specific behaviors of Flash Player's built-in functions that
produce outputs we cannot portably reproduce without hardcoding platform-specific magic.

### `array_sort` — Non-ASCII `CASEINSENSITIVE` ordering (1 diff pair, line 50)

> **B1 follow-up, 2026-11-28: OBSOLETE.** FP32 == golden byte for byte, and the row passes. Capture: `ruffle-tests/policy/captures/b1/``avm1_array_sort.txt`.

**Diff:**
```
- hëllo,HËLLO,TeSt,test
+ HËLLO,hëllo,TeSt,test
```

`["hëllo", "HËLLO", "TeSt", "test"].sort(Array.CASEINSENSITIVE)`.

Flash's `CASEINSENSITIVE` comparison uses a locale-aware or Unicode-aware case fold where
`ë` (U+00EB) and `Ë` (U+00CB) are treated as equal (as they are in proper Unicode case
folding). With the two strings equal, a stable insertion sort preserves their input order
(`hëllo` before `HËLLO`).

Our implementation uses ASCII-only case folding (only `A–Z → a–z`), leaving `ë` and `Ë`
unmodified. This makes `Ë` (203) < `ë` (235), so `hËllo` < `hëllo`, and `HËLLO` sorts
before `hëllo`.

Switching to Unicode-aware case folding (e.g., via `towlower`) would fix this diff but
could introduce regressions for other tests that expect ASCII-only behavior. Additionally,
the second test case (`["TeSt", "hëllo", "HËLLO", "test"]` → `HËLLO,hëllo,TeSt,test`)
produces `HËLLO` before `hëllo` despite `hëllo` appearing earlier in the input — which
contradicts stable sort — suggesting Flash's behavior for non-ASCII chars is in fact
locale-specific and not consistently reproducible.

**Decision:** Accept 1 diff pair. Non-ASCII case-insensitive ordering is platform/locale-
dependent in Flash and not reliably reproducible.

### `array_sort` — `sortOn` multi-key `DESCENDING` flag quirk (2 diff pairs, lines 129, 132)

> **B1 follow-up, 2026-11-28: OBSOLETE.** FP32 == golden byte for byte, and the row passes (see the previous entry).

**Diff:**
```
- {n: BAR, b: 22},{n: bar, b: 3},{n: foo, b: 1},{n: foo, b: 2}
+ {n: foo, b: 1},{n: foo, b: 2},{n: bar, b: 3},{n: BAR, b: 22}
```

`sortOn(["n", "b"], [Array.DESCENDING])` — one flag in the array for two sort keys.
Same diff appears for `sortOn(["n", "b"], [Array.DESCENDING, Array.0, 0])` (line 132).

The expected output shows ascending order by `"n"` (BAR < bar < foo), even though
`Array.DESCENDING` is specified. This contradicts the documented semantics (apply the
last flag to all remaining keys), which would give descending order by `"n"` — exactly
what we produce.

The behavior suggests Flash Player's internal flag-to-key mapping for `sortOn` has an
undocumented off-by-one or other quirk when the flags array is shorter than the keys
array, causing the `DESCENDING` flag to be silently dropped or applied to a non-existent
position. Replicating this would require reverse-engineering undocumented Flash internals.

**Decision:** Accept 2 diff pairs. Flash's multi-key `sortOn` DESCENDING flag handling
is undocumented and cannot be replicated without guessing at implementation internals.

---

## Category 4: Flash UB Behavior We Intentionally Do Not Replicate

Flash Player produced specific outputs that depend on undefined or implementation-defined
behavior in its own runtime. Replicating these values would require us to introduce the
same UB, which conflicts with producing a correct and portable implementation. We accept
the diff and prefer the spec-correct behavior.

### `date` — Infinity getter values (~14 diff pairs)

> **B1 follow-up, 2026-11-28: REFUTED: Flash's output here is deterministic.** FP32 reproduces these lines exactly (see the first `date` entry). A real gap.

**Example diff:**
```
- FullYear = -2147481678, Month = 11, Date = -2130706433, ...
+ FullYear = NaN, Month = NaN, Date = NaN, ...
```

When `new Date(Infinity)` is constructed, the internal Time value is Infinity. Flash
Player passes this Infinity through integer conversion in its getter implementations
(equivalent to `(int32_t)Infinity`), which is C UB and produces specific garbage
values (-2147481678, -2130706433, etc.) via x86 `cvttsd2si` saturation or wraparound.

Our implementation correctly returns NaN for all getters when Time is non-finite, which
matches ECMAScript 3 §15.9.5. Matching Flash's UB values would require hardcoding
magic constants or deliberately invoking UB.

**Decision:** Return NaN for non-finite Time. Accept ~14 diff pairs in the `date` test.

### `movieclip_getbounds` — Morph shape getBounds matrix precision (2 diff pairs, lines 63, 159)

> **B1 follow-up, 2026-11-28: OBSOLETE.** FP32 == golden byte for byte, and the row passes. Capture: `ruffle-tests/policy/captures/b1/``avm1_movieclip_getbounds.txt`.

**Diff:**
```
- -99.9
+ -99.9511255968007
```

`clip.getBounds('clip:clip')` with a morph shape at a specific ratio produces a yMin
value that differs by 0.0511 pixels. The test has `epsilon = 0.051`, so our result
exceeds the tolerance by only 0.0001 pixels. The difference arises from accumulated
floating-point rounding during the matrix inversion and composition required for
cross-coordinate-space bounds transformation. All other values on the same line match
perfectly.

**Decision:** Accept 2 diff pairs. Floating-point precision in matrix calculations;
our error is 0.0001 pixels beyond the test's epsilon tolerance.

---

## Category 5: Test Harness Limitations

Expected output depends on Ruffle's test runner infrastructure (viewport geometry,
default mouse position, etc.) that our native test harness does not replicate.

### `movieclip_library_state_values` — Default mouse position (1 diff line)

> **B1 follow-up, 2026-11-28: CAPTURE-BACKED (host-dependent).** FP32 on Xvfb, with no pointer moved, prints `_xmouse = 0`, as we do. The golden's 21 is the recording host's pointer position. Capture: `ruffle-tests/policy/captures/b1/``avm1_movieclip_library_state_values.txt`.

**Example diff:**
```
- _xmouse = 21
+ _xmouse = 0
```

Ruffle's test runner positions the virtual mouse at a non-zero coordinate derived from
the viewport/stage geometry mapping. Our native test harness initializes the mouse at
(0, 0). The test has no `viewport_dimensions` in test.toml and no mouse input events —
the value 21 is purely a Ruffle test infrastructure artifact, not a test assertion about
mouse behavior.

**Decision:** Accept 1 diff line. Low priority; would need to reverse-engineer Ruffle's
default mouse position formula (viewport center → stage coordinates → _xmouse).

### `movieclip_library_state_values` — VFS URL path format (1 diff line)

> **B1 follow-up, 2026-11-28: CAPTURE-BACKED (path-dependent).** FP32 prints `_url = movieclip_library_state_values/test.swf`, the same as the golden: the test prints the last two path components, and Flash's URL includes the test's directory. Ours is `/test.swf` because our harness serves the SWF at the root. That is a harness limit, not a Flash quirk.

**Example diff:**
```
- _url = movieclip_library_state_values/test.swf
+ _url = /test.swf
```

Ruffle's test runner uses `file:///test.swf` as the movie URL (VfsPath root is the
test directory, so `as_str()` returns `/test.swf`). Most tests with `_url` output expect
`/test.swf`, consistent with this. However, `movieclip_library_state_values`'s expected
output uniquely expects `movieclip_library_state_values/test.swf`, suggesting this test's
expected output was generated with a different VFS root (parent of test directory rather
than test directory itself). Using `file:///{test_name}/test.swf` to match this one test
would break `movieclip_default_state` and other tests.

**Decision:** Accept 1 diff line. Use `file:///test.swf` (matches majority of tests).
The anomalous expected output is likely a Ruffle test-generation artifact.

---

## Category 6: Missing Feature (Image Loading)

> **B1 follow-up, 2026-11-28: MOOT.** The category is empty.

**(Empty)** — `movieclip_state_values` was previously here but now passes (114/114) thanks
to image loading support via loadMovie (synthetic MovieEntry with swf_version=0, image
dimensions stored on MovieClip). Removed 2026-04-06.

---

## Category 7: Ruffle Known Failures

Tests that Ruffle itself marks as `known_failure = true` in their `test.toml`. These tests
don't pass in Ruffle either, so matching their expected output is not meaningful.

### ~~`string_paths_reference_launder` — Ruffle known failure (stack_push issue)~~ — RESOLVED 2026-08-01

**Now PASS** (`avm1/_results/results_graphics.json` at `feb8882b0`). Removed
from `ruffle-tests/ignored_tests.txt` in the same change.

**Ruffle test.toml (still):**
```toml
known_failure = true # See the comment in `stack_push` in avm1/activiation.rs for details
```

The entry recorded that we produced `0` / `undefined` where the test expects `100` / `50`,
and concluded that because Ruffle also fails the test "there is no correct reference to
match against". That second step was the error: the test is graded against Flash's
`output.txt`, which IS a valid reference — `known_failure = true` says only that *Ruffle*
fails it, not that the expectation is unreliable: an upstream `known_failure` marks a test
where Ruffle is not the oracle, not one where the golden is in doubt. Our path-resolution work has since made us
match `output.txt` in full, so this is a case where we match Flash and Ruffle does not.

**Decision:** Closed. Kept here as a worked example of the "Ruffle known failure ⇒
unfixable" inference being wrong; a `known_failure` upstream test is a *candidate*, not a
disposition.

### `tab_ordering_properties_tab_index_edge_case` — Conflicting test expectations (tabIndex coercion)

**Ruffle test.toml:**
```toml
known_failure = true
```

**Example diff:**
```
- asdf
+ undefined
- asdf2
+ undefined
```

Flash stores string values in `tabIndex` as-is (no coercion). Ruffle coerces `tabIndex` to
signed 32-bit integer on buttons/MovieClips, with NaN values (non-numeric strings, objects)
preserving the previous numeric value. The `tab_ordering_properties` test (293 lines, not a
known failure) expects Ruffle's coercion behavior. This edge case test expects Flash's raw
storage behavior. The two tests have irreconcilable expectations — implementing coercion for
the 293-line test causes this 4-line known-failure test to fail.

**Decision:** Accept; Ruffle known failure, contradicts `tab_ordering_properties` expectations.

> **RESOLVED s29 (2026-11-27, `w2b-tabindex`).** The 13 FP32 fixtures + 3 MTASC captures fit one rule: the
> timeline root has no native tabIndex accessor until a name lookup on the root misses its own properties (a
> read of `tabIndex`, an unresolved scope name such as MTASC's `GetVariable "Test"`, a prototype method call);
> a set before that is a plain, sticky own property (raw). Script-created clips coerce from the start; a
> non-numeric value coerces to INT_MIN (not "keep previous"). Landed in `action.c` `tabRootNoteLookup` +
> `actionSetMember`'s tabIndex block; `tab_ordering_properties` stays 293/293 (it reads first). Pruned from
> `ignored_tests.txt`. The HOLD note below is kept for history.

> **s29 HOLD (2026-11-26, `w2-disposition-land`).** The "irreconcilable" premise is wrong in a new
> way: FP32 reproduces THIS golden byte-exact (pinned and `--no-pin`; `SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/
> w1-local-oracles/w1-disposition-audit/tab_edge_corpus.*.flash.txt`), yet the MTASC SWF6/7/8
> fixtures `L3b_tabindex{,_v7,_v8}` (`var r:Object = _root; r.tabIndex = "s"`, first set) all
> COERCE to `-2147483648` in FP32. So neither the w1 "first string set is sticky raw" rule nor our
> current "NaN keeps the previous value" rule (we print `undefined, undefined, 5, 5`) is Flash's.
> The discriminator is open: 13 single-variable fixtures (`SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/
> w2-disposition-land-oracle/tabindex/`) await an FP32 run. Stays ignored until a rule predicts
> both the corpus row and the L3b captures.

### `bitmap_data_thorough/pixelDissolve` — Flash's dissolve permutation is not Ruffle's Feistel (Ruffle panics)

> **Axis note (2026-08-01, session 9 pixel triage).** This entry is **trace-axis
> only** — the diffs (~38 then, 20 since s26) are output *lines*. The test has no `[image_comparisons]`
> block at all, so it disposes of nothing on the pixel side; earlier triage
> prototypes wrongly carried it as an image disposition.

<!-- image-axis: none -->


**Ruffle test.toml:**
```toml
num_frames = 1
known_failure.panic = "attempt to add with overflow"
```

**Status:** 1351 / 1371 (98.5%) match (was 1333, then 1335; +16 in s26
`w1-trace-tail-audit`). The remaining 20 diff lines are the `pixelDissolve`
return value and the dest pixel positions chosen by the permutation.

**Mechanism (corrected s26, `SWFRecomp-CC-history:SWFRecompDocs/plans/session26-fanout-reports/w1-trace-tail-audit-report.md` §2):**
Flash's dissolve permutation is not Ruffle's guessed Feistel: plain integer
seeds diverge too, and Flash returns indices our permutation cannot reach.
(The earlier text blamed coercion of non-integer seeds — `null`, `undefined`,
`valueOf` — which was wrong.) On the 2×2 transparent block, seeds 0 / 2 / −1 / −2
give Flash 2 / 1 / 2 / 1 vs ours 1 / 3 / 0 / 3, and Flash's `2` is unreachable
from any start index under Ruffle's 1-round Feistel (`operations.rs:1748`,
ported in `action.c`). Seeds 2 and 10 also differ, so Flash keys on more than
`seed mod 4`; a 60-variant brute force matched at most 7/11 data points.

**Fixed by s26 P2 (the +16):** `numPixels == 0` (`null`/`undefined`/`{}`/`0`)
now returns `randomSeed` unchanged and still writes pixel (0,0); `numPixels < 0`
is clamped to the full sequence length (Flash writes every pixel). The two
return values on the negative-count blocks stay wrong (permutation lines).

Ruffle panics with `attempt to add with overflow` while running this test, so
no `output.ruffle.txt` exists for `ruffle_subset_match` to promote us. The
expected `output.txt` was produced by Flash Player itself and IS the oracle;
the Ruffle exporter cannot help because Ruffle's permutation is the guess
being refuted.

**Decision:** Accept; Ruffle known-failure (panic) prevents `ruffle_matched`
promotion, and the remaining 20 lines need Flash's real permutation (L,
unknowable without many more Flash captures). All sentinel return codes for
missing/invalid args match.

---

## Category 8: Shape Hit Test Accuracy Limits

Tests where shape-accurate `hitTest(x, y, true)` results differ due to inherent
differences in font glyph outlines, morph boundary precision, and Drawing API
stroke tessellation accuracy. 334/338 lines pass (s30 w2-drift-smalls-land fixed lines 71 and 296); the remaining **4**
(171–177 Noto glyph boundaries) are ACCEPTED. Before s30: **6** (71 'layers' shape
geometry, 171–177 Noto glyph boundaries, 296 morph boundary; was 9 — corrected s26 `w1-trace-tail-audit` §5, first flagged s24
`w1-avm1-tail` lead 3) are at exact geometric boundaries where our implementation
disagrees with Ruffle's golden AND with real Flash: the s28 FP32 capture
(`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/w1-local-oracles/w1-leads/movieclip_hittest_shapeflag.pinned.txt`)
prints the golden's value on all 6 lines, so they are our own inaccuracy, not a
Ruffle-vs-Flash question. (FP32 differs from the Ruffle golden only on lines
35/37/39, the same-frame stale-bounds quirk; see the s28 `w2-hittest-shape-stale`
RvF entry and flash_fixes.)

### `movieclip_hittest_shapeflag` — Noto Sans vs Flash device font glyph outlines (4 diff lines: 171, 173, 175, 177)

**Example diff (text glyph boundary):**
```
// _level0.clip.hitTest(262, 320, true)
- true
+ false
```

Hit testing against text glyphs uses Noto Sans TTF outlines (our device font substitute).
Flash Player uses its own proprietary built-in device fonts with different glyph outlines.
At coordinates near glyph curve boundaries (originally lines 71, 163, 165, 167, 171, 175, 177;
as of s26 only line 71 and the 171–177 run still differ; s29 `w1-disposition-audit`: line 71 is in the
`// layers` section, `hitTest(300, 400, true)`, FP32 true vs ours false: a shape-geometry miss, not a
glyph, and an open lead), the
Noto Sans outline includes or excludes the test point differently than Flash's font.

Not fixable without Flash's actual glyph outlines, which are proprietary.

**Decision:** Accept; font metric incompatibility between Noto Sans and Flash device fonts.

### `movieclip_hittest_shapeflag` — FIXED s30: stroke minimum width ignored scale (line 296) + lost shape layers (line 71) (0 diff lines; was 2)

**Was (line 296, morph complex shape, `_level0.clip.hitTest(400, 300, true)`):** FP32 `false`, ours `true`.
The old title ("Morph fill boundary precision": float quadratic winding vs Ruffle's `lerp_twips` + i64 cross product)
named the wrong mechanism, and the pre-s30 FP32 run refuted "both are correct". s30 `w1-drift-smalls` §E measured it:
char 41 at **ratio 0** (the lerp is the identity), clip scale ×7.85, fill windings sum to 0 (outside); the `true` came
from the STROKE test, which clamped a hairline to a flat 20 LOCAL twips (7.85 px on screen here). Flash/Ruffle
(`stroke_minimum_width`) use 20 × the max column scale of the global→local matrix. A measured `lerp_twips` port changed
nothing. Fix (s30 `w2-drift-smalls-land`): `shape_hit_test.c` `ht_set_min_stroke` (set by `ng_hitTestShapeChar`), used
by `ng_hitTestPathStroke` and `ng_hitTestMorphPath` in place of the flat 20.0.

**Was (line 71, `// layers`, `hitTest(300, 400, true)`):** FP32 `true`, ours `false`. Our recompiler emitted no layer
marker into `path_data`, so `ng_hitTestPathFill` summed layer 2's fill 1 into layer 1's fill 1 and two overlapping
layers cancelled under even-odd. Ruffle's `shape_hit_test` tests and resets the winding at every StyleChange with
new styles. Fix: `SWF::interpretShape` (`swf.cpp`) emits `{6, 0, 0}` on StateNewStyles; `ng_hitTestPathFill` flushes
(tests, then zeroes the windings) on cmd 6. Needs a recompile (CI recompiles every run).

The row stays `output_mismatch` on the 4 ACCEPTED device-font lines (171, 173, 175, 177) above.

**Decision:** fixed; nothing left ACCEPTED under this heading.

### `movieclip_hittest_shapeflag` — Drawing API stroke tessellation (0 diff lines as of s26; was 1)

> **B1 follow-up, 2026-11-28: OBSOLETE.** FP32 == the (flash_fixes) golden byte for byte. This entry has 0 diff lines.

**Example diff (scribble curve boundary):**
```
// _level0.clip.hitTest(672, 670, true)
- false
+ true
```

(s26: line 137 is no longer in the diff set — the audit lists only 71, 171–177, 296.)

Line 137: A stroke-only Drawing API shape ("scribble") is hit-tested near a curve boundary.
Our stroke hit testing uses quad expansion (perpendicular rectangles around flattened curve
segments), while Ruffle uses true distance-to-curve testing. At this specific boundary point,
the quad expansion incorrectly includes the test point. Path-based stroke distance was
investigated but fixing this point introduced 2 regressions at other scribble boundary points.

**Decision:** Accept; tessellation accuracy at curve boundaries, not worth trading regressions.

---

## Category 9: Video Decoder Implementation Differences

Image-comparison tests that render decoded FLV frames against a Ruffle-captured
golden. Ruffle decodes Sorenson Spark (FLV codec 2) with the pure-Rust `h263-rs`
crate and VP6 (codecs 4/5) with `nihav`; we use libavcodec (`flv1`, `vp6f`,
`vp6a`). See `SWFRecompDocs/plans/video-codec-support-plan.md`.

> **Mechanism correction (2026-08-06, session 13).** This category previously
> blamed "different fixed-point arithmetic internally" in the *decoders*
> (h263-rs-yuv 16.16 vs "swscale's own routine"), and put the drift at 1–3 levels
> in solid regions. That framing was wrong, and it made the whole video family
> look permanently inherent. The dominant term was never the decoder — it was
> **`sws_scale`'s YUV→RGB conversion** in `video_codec.c::decode_via_libavcodec`,
> which interpolates chroma and rounds differently from Ruffle. Measured by
> reconstructing both paths offline against the goldens
> (`SWFRecomp-CC-history:SWFRecompDocs/plans/session13-fanout-reports/wave1-gfx-charid0.md` §5):
>
> | test | via `sws_scale` (old) | via Ruffle's exact BT.601 integer conversion |
> |---|---:|---:|
> | `vp6` / `vp6_dispsize` | 449 774 outliers, max 3 | **0, byte-exact** |
> | `vp6_alphaoffset` | — | **0, byte-exact** |
> | `vp6a` | — | 118 outliers, max 1 (`tolerance = 1` ⇒ passes) |
> | `h263` | 392 707 outliers, max 4 | 10 808 outliers, max 2 |
>
> So **libavcodec's VP6F/VP6A decode is bit-identical to Ruffle's** — the VP6
> family is exact once the conversion is right, and is no longer an accepted
> diff. Ruffle's rule (`h263-rs-yuv::bt601::yuv420_to_rgba`) is 16.16 fixed point
> with **nearest-neighbour chroma** — its own comment says *"This is not the most
> correct, or nicest, but it's what Flash Player does."* — and the session-13
> video patch ports it verbatim in place of `sws_scale`.
>
> What survives the correction is genuinely decoder-level, and only for Spark:
> libavcodec's H.263 IDCT differs from `h263-rs`'s f32 basis-table IDCT
> (`h263/src/decoder/cpu/idct.rs`). See the `h263` entry below.

### `visual/video/colorconversion/h263` — Spark IDCT precision (3 outlier channels, max 1; FAAN)

> **B1 follow-up, 2026-11-28: the golden is NOT Flash.** FP32 differs from `output.expected.png` on 563 018 channels (max 8): Linux `draw()` == Linux direct screen == Windows `draw()`, all byte for byte. So the 3-channel residual below is measured against a non-Flash render, and the target for this row is the FP32 capture. This is a U1 candidate. Capture: `ruffle-tests/policy/captures/b1/``visual_video_colorconversion_h263.fp32.png`.

<!-- image-axis: visual/video/colorconversion/h263 output -->

**s29 restatement:** the FAAN IDCT (`7b6a69124`) landed; the residue is the single pixel
(447,289) the FAAN arm predicted, 3 channels at max 1 vs tolerance 0 / max_outliers 0
(baseline `image_results_graphics.json` at `014124ed5`). The sweep below is the pre-FAAN history.

640×480, `tolerance = 0`, `max_outliers = 0`, `quality = "low"`. The trace side
passes; only the image comparison fails.

After the exact BT.601 conversion above, the residual is **spatially uniform over
the whole frame at max ±2** — the signature of IDCT precision, not of colour.
Sweeping every libavcodec `idct_algo` (0…30 + 128, with and without
`AV_CODEC_FLAG_BITEXACT`) moves the count but never to zero:

```
FF_IDCT_FAAN (20)    3 outliers, max 1     <- a single pixel, (447,289)
FF_IDCT_XVID (14)    4 671
FF_IDCT_INT  (1)     8 450
everything else     10 808
```

Even the best arm fails `max_outliers = 0`. FAAN gets closest precisely because
it, like `h263-rs`, is a **float** IDCT — and shipping a float IDCT is a
determinism hazard across CI shards with different CPU feature sets (two runs at
the same SHA must be byte-identical; see `verify_output.py`'s `MOCK_DATE_TIME`
determinism contract). Matching exactly would mean replacing libavcodec's H.263
decoder wholesale with a port of `h263-rs`, not configuring it.

**Decision:** accept the image comparison permanently. Not added to any ignore
list: the **trace test passes**, and a global `ruffle-tests/ignored_tests.txt`
entry is the only kind that carries an image-axis disposition — which this entry
already supplies to `scripts/image_triage.py` via the scope marker above.

> **s29 prune (`w2-disposition-land`):** the `visual/video/deblocking`, `avm1/netstream_play_flv` and
> `avm2/netstream_play_flv` entries that stood here are deleted: since the FAAN IDCT (`7b6a69124`) all
> three pass the image comparison at 0 outliers (and both `netstream_play_flv` traces pass), so they
> are no longer accepted diffs, and with the avm1 entry gone the avm2 basename-resolver stub has
> nothing to collide with. History: `git log -S'netstream_play_flv' -- ACCEPTED_DIFFS.md`.

### ~~`from_shumway/bitmapdata/getpixel-from-embedded` — JPEG decoder parity (1 diff line of 2; trace axis)~~ — **RESOLVED 2026-11-24 (s27 `w2-jpeg-flash-decode`)**

> **RESOLUTION.** The premise "no standard decoder configuration reproduces Flash" is refuted. Flash decodes
> like IJG libjpeg **v7+** (ISLOW IDCT, chroma upsampled by DCT scaling: a 16x16 IDCT of the 8x8 chroma
> block, not libjpeg-turbo's triangle filter) followed by a **truncating** per-term YCbCr->RGB. That
> pipeline returns `200d04` here exactly, is bit-exact on the Flash golden of `bitmapdata-clone`, and takes
> `pixelbender_dithering` from 9413 to 27 outliers. It landed as `SWFRecomp/src/jpeg_flash.cpp`. Ignore
> entry pruned (its own prune criterion). Report: `SWFRecomp-CC-history:SWFRecompDocs/plans/session27-fanout-reports/w2-jpeg-flash-decode-report.md`.

<!-- image-axis: none -->

Added s26 (`SWFRecomp-CC-history:SWFRecompDocs/plans/session26-fanout-reports/w1-trace-tail-audit-report.md`
§6; recommended by s24 `w1-avm1-tail` and s22 `w1-trace-tail` §10, standing NO-GO
"a disposition, not a fix" since s19/s20). Same family as the video rows above — a
still-image decoder this time, not a video codec.

```diff
  908a8c
- 200d04
+ 220a06
```

`getPixel(100, 100)` on an embedded DefineBits/JPEG2 (140×140, 4:2:0, gd-jpeg/IJG
q90). Pillow (libjpeg-turbo, ISLOW, fancy upsampling) gives `220a06` — exactly ours;
ffmpeg planes with replicate upsampling give `200b06`; Flash is `200d04`. No
standard decoder configuration reproduces Flash's decoder. Upstream marks the row
`known_failure.ruffle_check = false` because Ruffle's own JPEG output is
platform-variable too, and there is no `output.ruffle.txt`.

**Decision:** Accept; matching would mean reverse-engineering Flash's JPEG
decoder (IDCT + chroma upsampling) for one pixel. (Ignored in `from_shumway/ignored_tests.txt` as `bitmapdata/getpixel-from-embedded`, s26.)

---

## Category 10: Watch Handler Deep Re-entrancy (SWF7 Recursion Depth) — **RESOLVED 2026-08-12**

> **RESOLUTION (2026-08-12, session 14 wave-2 `w2-watch-family`).** This category
> is no longer an accepted diff. All four SWF7 variants
> (`watch_recursion_swf7`, `watch_recursion_double_swf7` and their lingering
> old-name duplicates `watch_special_recursion_swf7`,
> `watch_special_recursion_double_swf7`) now **pass byte-exactly** —
> 1042/1042 and 3118/3118 lines against the Flash oracle — and both SWF7 entries
> were removed from `ignored_tests.txt`.
>
> The "separate deep semantic gap" diagnosis below was wrong. There was **one**
> mechanism, in two parts:
>
> 1. **Flash runs a single re-entry counter per property, shared by the `watch`
>    handler and the `addProperty` getter/setter.** We ran two independent ones
>    (`watch_firing_depth` for the watcher, `countActiveAccessorEntry` for the
>    accessors), each capped at `accessorReentryLimit()`. Flash increments **one**
>    counter for all three and, once it reaches the limit (1 at SWF6, 65 at
>    SWF7+), bypasses getter, setter **and** watcher alike, bottoming out at the
>    property's underlying stored value. This is why the innermost (65th) handler
>    in `watch_recursion_swf7` reads `o2.prop` as `undefined`, assigns `"c"`
>    without the setter firing, and reads it back as `"c"`: at watch nesting 65
>    the accessors are *already* blocked even though no accessor is on the stack.
>    The counts pin the model with no slack — 129 getter + 65 setter fires
>    against 65 watch fires in the single case, and in the double case
>    257 `prop1`-getter / 259 `prop2`-getter fires, whose −4/−2 asymmetry is
>    exactly the two frames where each property's own watch depth reaches 65.
> 2. **The `MAX_SPECIAL_DEPTH` (66) total-nesting cap was stale.** It was added
>    when 130-deep interpreter recursion overflowed the 8MB main stack; the
>    2026-07-02 `RLIMIT_STACK` constructor removed that constraint (the
>    `virtual_property_recursion` family already recurses 130 deep through the
>    same frames), but the watch guard kept the 66 cap and truncated
>    `watch_recursion_double_swf7` at 1596 of its 3118 lines. It is now
>    `MAX_WATCH_NESTING` (200), above the legal 130.
>
> Implementation: `action.c` `virtualAccessorBlocked()` (adds the watch half via
> `watch_firing_depth_recv`) and the new `watchReentryBlocked()` used by all
> three watch dispatch sites (object `SetMember`, timeline `SetVariable`,
> MovieClip `SetMember`).
>
> **The SWF6 variants remain `ruffle_matched`, and their residual is now
> trailing-whitespace only.** After the fix their line counts are exact
> (18/18 and 46/46) and the sole mismatching lines are `  o2.prop: ` vs the
> expected `  o2.prop:` — SWF6 stringifies `undefined` as `""`, so the trace
> literal's own trailing space survives in our output but was stripped from the
> checked-in `output.txt`. That is an expected-file artifact (see Category 1),
> not a behavioural gap; the model reproduces SWF6 exactly.

> **Rename note (2026-07-02):** upstream renamed this family
> `watch_special_recursion_*` → `watch_recursion_*` (and the sibling
> `virtual_property_special_recursion_*` → `virtual_property_recursion_*`);
> `test.swf` is byte-identical, statuses carry over. `ignored_tests.txt` was
> updated to the new swf7 names. Old-name directories may linger locally
> because `download_tests.sh` doesn't `--clean`. Names below are the
> original ones.

New upstream tests (`watch_special_recursion_*`, `known_failure = true`). When a
watched property is set from *inside* its own `watch` handler, Flash re-fires the
handler a version-specific number of times before bottoming out: **SWF6 fires it
once** (then commits the value without re-firing); **SWF7+ recurses 65 levels**
(single property) or **130 levels** (two mutually-recursive properties). Ruffle
recurses unboundedly here (hence the tests are `known_failure`); our previous
behavior was an unbounded C-stack recursion → **SEGFAULT**.

We now bound this with a per-`(object, property)` firing stack capped at
`accessorReentryLimit()` (1 for SWF6, 65 for SWF7+ — the same depth Flash uses
for `addProperty` getter/setter re-entry), plus a combined `MAX_SPECIAL_DEPTH`
total-nesting safety cap so the mutually-recursive "double" case cannot overflow
the C stack (`action.c`, `g_watch_firing` / `watch_firing_depth`).

| Test | Result | Why not full match |
|------|--------|--------------------|
| `watch_special_recursion_swf6` | **ruffle_matched** | ~~o1 matches Flash exactly; o2 residual ⊆ Ruffle's diff~~ → since 2026-08-12 the residual is 1 trailing-space line |
| `watch_special_recursion_double_swf6` | **ruffle_matched** | same (4 trailing-space lines) |
| `watch_special_recursion_swf7` | ~~accepted diff~~ **PASS** (2026-08-12) | ~~ships no `output.ruffle.txt`; the o2 `addProperty`+`watch` interplay is a separate deep semantic gap~~ — refuted, see the resolution note above |
| `watch_special_recursion_double_swf7` | ~~accepted diff~~ **PASS** (2026-08-12) | ~~~63 RM-blocker lines in the o2 section, and Flash's 130-deep mutual recursion would overflow our C stack~~ — refuted; the stack limit was already lifted in 2026-07 |

### `watch_special_recursion_swf7` / `watch_special_recursion_double_swf7` — deep recursion + o2 interplay

The single-property `o1` section now matches Flash's bounded recursion exactly
(65 `o1.prop changed` lines). The unmatched lines are entirely in the `o2`
section, where a property has **both** an `addProperty` getter/setter **and** a
`watch`: the exact ordering of getter/setter/handler invocations and the
`undefined,undefined` argument values diverge. Matching it would require
replicating Flash's combined accessor+watch dispatch ordering and a non-recursive
130-deep evaluation; not worth it for two `known_failure` SWF7 variants.

**Decision (2026-07-02, SUPERSEDED):** Accept; segfault eliminated (the real
bug). swf6 variants pass (ruffle_matched); swf7 variants added to
`ignored_tests.txt`.

**Decision (2026-08-12, current):** Not an accepted diff. All four SWF7 dirs
pass byte-exactly; both entries removed from `ignored_tests.txt`. See the
resolution note at the top of this category. Kept here for the mechanism and as
a record of a wrong "unmatchable" ruling that survived two sessions — the
paragraph above reads as a semantics gap but was two counters that Flash keeps
as one, plus an obsolete stack-safety cap.

---

## Category 11: Graphics — MSAA-vs-Flash Rasterizer Differences (image comparisons)

These are **image** diffs (`output.actual.png` vs `output.expected.png`). Key
references for interpreting them (see `SWFRecomp-CC-history:ruffle-tests/tests/swfs/avm1/_investigation/IMAGE_COMPARISON_TESTS.md` and
`RUFFLE_VS_FLASH_DIFFERENCES.md`):

- **`output.expected.png` = the real Flash Player render** (the Flash oracle). This
  is the authoritative target.
- **`output.ruffle.png` = Ruffle's *own* render**, checked in only for
  `known_failure` image tests, frequently at `quality="low"` (1× MSAA, no AA). It
  is **not** a fidelity oracle — never treat it as ground truth (a 4× render of
  ours vs a 1× `ruffle.png` shows spurious 1px edge "shifts" that are not bugs).
- Triage with `ruffle-tests/triage_image_tests.py <test>`: it renders Ruffle at 4×
  (apples-to-apples) and classifies each diff as **fixable** (we differ from
  Ruffle, Ruffle ≈ Flash) vs **inherent** (we == Ruffle, both differ from Flash).

The cases below are **inherent**: we are byte-identical to a 4× Ruffle render and
both differ from Flash. This is the MSAA-vs-Flash-analytic-rasterizer gap — Flash's
coverage rasterizer + thin-stroke pixel-hinting produces crisp edges/seams that a
4× MSAA renderer (ours and Ruffle's alike) antialiases into a sub-pixel blend.

### `display_object_properties` — MSAA edge/stroke antialiasing (~192 image px) — **STALE: now PASSES**

> **Status note (2026-08-01, session 9 pixel triage).** As of the image baseline at
> `375373786` this comparison **passes** — it is not in the failing set at all.
> The entry is kept for the mechanism it documents (and because a tolerance-budget
> change could resurface it), but it is stale as a live accepted diff. Do not
> count it when tallying dispositioned pixel work; `scripts/image_triage.py`
> reports it under "DISPOSITIONED BUT NOT FAILING" rather than silently dropping it.
>
> **Re-confirmed 2026-08-06 (session 13 hygiene)** against the then-current
> baseline `1f8396f57` / CI run `31090651530`: `avm1/display_object_properties
> [output]` is `status = pass`, `excess_outliers = 0`. Still stale, still kept
> for the mechanism only.
>
> **Re-confirmed again 2026-08-12 (session 14 hygiene)** at baseline
> `fb36ba110` / CI run `31130292354`: `status = pass`, `outliers = 0`
> (`max_diff = 79`, `diff_channels = 724` — all inside tolerance). Session 14's
> wave-1 board audit §5 listed this entry and `from_gnash …/simple_loop_test`
> as "stale and still unapplied"; that half is **refuted** — both were applied
> by session 13's hygiene pass and only needed the baseline citation moved
> forward. `image_triage.py` will keep listing them under "DISPOSITIONED BUT
> NOT FAILING"; that is the tool working as designed, not an outstanding edit.

`us-vs-Flash = 192`, `us-vs-Ruffle = 0`, `Ruffle-vs-Flash = 192`. Thin 1px diff
lines along shape edges where our (and Ruffle's) MSAA antialiasing differs from
Flash's analytic coverage. Same class as `from_gnash …/simple_loop_test` (hairline
pixel-snapping; see that file's Category 5 for the detailed mechanism).
**Decision:** Accept; we match Ruffle, no fix without reimplementing Flash hinting.

**FIXED (not accepted), for the record:** `movieclip_setmask` was in this bucket at
3594 px, but its residual turned out to be *missing* drawing-API stroke geometry,
not the MSAA gap. Three fixes took it to **0 px (pixel-perfect, beats Ruffle's
16px)**: close the stroke on filled open paths, mask stencils use fill-only, and
per-vertex miter joins (`fix(runtime)…`, `fix(graphics)…`, `feat(graphics): miter
joins…`). Rule of thumb: if Ruffle ≈ Flash but we don't, it's a *fixable* geometry
gap; if we == Ruffle, it's inherent.

**Known *fixable* gap (NOT accepted — tracked for follow-up):** the gradient-draw
tests `movieclip_begin_gradient_fill` (1266 px) and `movieclip_line_gradient_style`
(1052 px) still fail, but **Ruffle ≈ Flash there (180/151 px) while we are far off**
→ a real SWFRecomp **gradient color-ramp/banding** gap (the diagonal-stripe/arc
banding in the diff), a distinct next target. Do not file these as accepted.

### `visual/simple_shapes/masks` + `visual/simple_shapes/masks_equal_clipdepth` — 1-sample rasteriser tie (1686 outlier channels each)

> **B1 follow-up, 2026-11-28: the golden is NOT Flash.** FP32 LOW `draw()` differs from the golden on 4 119 channels for both rows (the RvF "s28 stroke snap at quality LOW" entry found the same). The "1-sample tie" residual below is therefore vs a Ruffle render.

<!-- image-axis: none -->

**RESOLVED 2026-10-16 (s22, `w2-float-verts`).** Not a rasteriser tie: the residual
was integer-twip quantization of computed vertices in the recompiler (Levien
curve points truncated, libtess2 fill output `lround`ed). Keeping the sub-twip
remainder (`Vertex::fx_frac/fy_frac`, `SWFRecomp/src/swf.cpp`
`addCurvedEdgeLevien` / `tessellateContours(keep_float)`) renders both
comparisons at **0 outliers**. Diagnosis: `SWFRecomp-CC-history:SWFRecompDocs/plans/session22-fanout-reports/w1-stroke-staircase-report.md`.
The image-axis exclusion is withdrawn; the history below is kept for reference.

**This is NOT mask work. Do not book it in a mask session.** The two comparisons
are identical (550×400, `tolerance = 0`, `max_outliers = 0`, excess 1686, mean
diff 0.4727, ink IoU 1.00 — 0.19% of channels). `scripts/image_triage.py`
clusters them as `same_geometry_wrong_fill`, which is also the board's
highest-yield head, so before this entry existed every board regeneration
re-surfaced them at the top of the top cluster and every mask session re-costed
them.

Session 12's mask agent rendered `masks` at HEAD and diffed it pixel-by-pixel
(`SWFRecomp-CC-history:SWFRecompDocs/plans/session12-fanout-reports/w2-gfx-masks-report.md` §4):

```
1686 outlier channels = 776 mismatching pixels
bbox (17,8)-(544,388)            <- the WHOLE stage, not a mask region
dominant pairs:  422 px  actual (255,0,0)    expected (255,255,255)
                 177 px  actual (0,0,0)      expected (255,255,255)
                  43 px  actual (0,0,0)      expected (0,153,255)
```

Every differing pixel is a swap between two **saturated** palette colours with no
intermediate values anywhere — the signature of `quality = "low"` →
`MSAA_SAMPLES = 1`, where a sample either lands inside an edge or outside it.
These are one-pixel slivers along curve boundaries spread over the entire image:
our tessellator and Flash's rasteriser disagree about which side of a sample
point an edge falls on. It is the `hairline_edge_drift` A-INHERENT family,
mis-clustered only because the erosion test needs a thickness the 1-sample
render never produces.

The mask machinery in these two tests is *correct*: `visual/simple_shapes/masks`
has **no `DoABC` tag** (so the AVM2 display walk cannot reach it) and uses
neither `setMask` nor `scrollRect`, so none of the open mask defects (B: AVM1
`setMask` vs display-list content, C: AVM2 `scrollRect`) can touch it. Their
excess went 248261 → 1686 in s11 when the real mask defect (clipDepth clobber)
was fixed; the 1686 is what was underneath.

**Decision:** Accept, capped with the fonts/blend AA family. Reaching 0 would
mean matching Flash's exact sample positions at 1× — the same architectural gap
as `from_gnash …/loop/simple_loop_test`. Not added to any ignore list: the trace
side of both tests passes, and this entry is what dispositions the pixel axis
(the `image-axis` marker above is what `image_triage.py` reads). **Standing
invariant:** the marker is scoped to the `output` comparison of these two tests
only — if a *new* comparison or a materially larger excess appears here, it is
not covered and must be re-triaged.

**Amendment, session 14 (`gfx-stencil`, Equal/IncrementClamp stencil nesting):**
part of the residual was NOT a rasteriser tie. The stencil model change drops
both twins from 2624 to 1738 outlier channels (1095 → 652 mismatching pixels,
local Dawn, md5-verified against the CI actual for the s13 baseline), and every
one of the 443 changed pixels went from WRONG to matching the golden — 413 of
the "422 px actual (255,0,0) expected (255,255,255)" class and 30 of the blue
one. Those were mask content escaping the clip (over-paint just outside the mask
silhouette), which the flat Always/Replace stencil could not contain; the model
that pops a mask's stencil instead of abandoning it removes them. **What remains
(482 px black-vs-white plus the saturated-colour swaps) IS the 1-sample
rasteriser tie and the decision above stands unchanged** — both comparisons
still fail at `tolerance = 0`. Re-baseline the counts in this entry and in the
summary table from the first `images=true` CI run that carries the s14 stencil
patch.

**Amendment, session 16 (`w1-gfx-shapes-morph` diagnosis, `w2-gfx-shapes-morph`
fix) — the majority of this entry is REFUTED and the disposition is NARROWED.**
The s14 amendment above attributed the remaining "482 px black-vs-white plus the
saturated-colour swaps" to the 1-sample rasteriser tie. Measured at `cd04f80b9`
(local Dawn, which reproduces CI's 1738 exactly): the 652 mismatching pixels
split into **496 px / 1474 channels on the mask boundary and 156 px / 264
channels in the interior**. The boundary half is **not** a tie — a least-squares
ellipse fit of both renders gives centres equal to 0.02 px and `ΔA = +0.512`,
`ΔB = +0.533` px, i.e. a *uniform outward dilation* of half a pixel (a scale
would give unequal deltas), and char 1 — the masker — carries a 20-twip stroke
whose geometry extends exactly 10 twips = 0.5 px outside its fill. We rasterised
the masker's stroke into the stencil; **Ruffle omits strokes from a mask
stencil** (`render/src/tessellator.rs:149-160`,
`render/wgpu/src/surface/commands.rs:281-288`), and we already implemented that
rule for drawing-API maskers only (`tag.c render_drawing_mc_paths_fill_only`).
*That half IS mask work*, and session 16 fixed it in
`render_webgpu.c::mask_stencil_vert_count`. The "do not book it in a mask
session" line above therefore no longer applies to the boundary half; it still
applies to the interior residual, which is the curve-flattening / AA family
(flattening leg C moved this pair by −241 channels).
**Measured after the fix** (`w2-gfx-shapes-morph`, local Dawn, both twins still
byte-identical to each other): **1738 → 359 outlier channels, 652 → 188
mismatching pixels, mean diff 0.4927 → 0.0940**. The residual is scattered
(never more than 4 pixels in any row), and the colour transitions are now
*balanced* saturated-palette swaps in both directions (44 px blue→black vs
28 px black→blue; 27 px red→black vs 26 px black→red) — the 1-sample
rasteriser-tie signature this entry describes. The one-sided
"expected WHITE → ours BLACK" class, which was the dilation, collapsed from
482 px to 24 px.
**Scope of this disposition is hereby reduced to those 359 interior channels.**
Re-baseline the counts here and in the summary table from the first
`images=true` run that carries the mask-stroke fix; if the residual is
materially above ~359 channels, this entry does not cover it.

### `avm2/bitmapdata_applyfilter_blur` — residual is the default-font text, not the blur (30 844 outlier channels, mean 1.21)

> **B1 follow-up, 2026-11-28: PARTLY VERIFIED.** The golden is Ruffle's own blur (RvF entry; FP32 `draw()` is 73 140 channels off it). The claim that the residual is the default-font text cannot be checked against Flash, because Flash draws host fonts.

<!-- image-axis: none -->

**SUPERSEDED s26:** since `w2-applyfilter-edge-growth`, this row fails again for a different reason: its golden is Ruffle-generated and crops at the sourceRect, while Flash grows the output. See `RUFFLE_VS_FLASH_DIFFERENCES.md` §`bitmapdata_applyfilter_blur`. **RESOLVED 2026-09-28 (s21, `w2-noto-d1`).** The recompiler now emits NotoSans
outlines for `with_default_font` tests and device fields use Noto's real
ascent/descent there; this comparison renders at 0 outliers / max diff 2 locally.
The image-axis exclusion is withdrawn; the history below is kept for reference.

`Test.as`'s `createSource()` draws a `TextField` into the source bitmap with
`with_default_font = true`, and the fixture itself carries the upstream note
*"TODO Fix this test. It shouldn't depend on the default font."*:

```toml
[image_comparisons.output]
tolerance = 12
[player_options]
with_renderer = { quality = "low" }
# TODO Fix this test. It shouldn't depend on the default font.
with_default_font = true
```

The graded image is six copies of that source (one unfiltered + five
`BlurFilter` variants), so the device-font glyph raster appears six times.
After session 15 rewrote `bd_apply_filter`'s box kernel (821 415 → 30 844
outliers, mean 30.3 → 1.21, run `31748059158`), the whole residual is the glyph
band: in the **unfiltered** cell — which no filter touches — all 534 residual
outliers lie in `y ∈ [96, 104]`, the text band, and nowhere else
(`SWFRecomp-CC-history:SWFRecompDocs/plans/session15-fanout-reports/w2-gfx-blur-report.md` §1.5). Re-measured
independently in session 16 (`w1-gfx-shapes-morph`, local `--mode=graphics
--images`, reproducing CI's 30 844 / max 246 exactly): the 10 853 mismatching
pixels of the 550×700 image occupy **four narrow horizontal bands and nothing
else** —

```
rows  89-104   2438 px   x[3, 424]
rows 309-327   4396 px   x[5, 424]
rows 415-424     78 px   x[225, 236]
rows 526-543   3941 px   x[5, 424]
```

three full-width 16-19-row bands ~217 rows apart (one per row of cells, each
spanning every cell's x-range) plus one 12×10 glyph patch, and **zero outliers
anywhere in the large blurred areas**. Matching it would mean reproducing
Ruffle's bundled default font's rasterisation — the same architectural gap as
the other device-font entries.

**Decision:** Accept the text-owned residual. Scope: the `output` comparison
only. **Standing invariant:** the blur half is *not* dispositioned — if the
outlier count rises materially above ~31 k, or the excess moves outside the six
glyph bands, this entry does not cover it and the blur path must be re-triaged.
Not added to any ignore list: the trace side of the test passes and the
`image-axis` marker above is what `image_triage.py` reads.

---

---

## Category 12: Implementation-Defined `for...in` Enumeration Order

ECMA-262 (all editions through ES5, which is what AS3/avmplus tracks) leaves the
order in which `for...in` visits an object's own properties **implementation-
defined**. Where a test's expected output was captured by simply *printing in
enumeration order*, that expectation records one engine's hash-table layout, not
a behavioural requirement. Matching it would mean reproducing avmplus's internal
hashtable — including its capacity, hash function and collision order — which is
neither specified nor stable, and would still not match Ruffle.

Diagnostic that identifies this class: **every line on both sides is a `PASSED!`**
(or otherwise identical in content) and only the *sequence* differs. If any
assertion actually fails, it is a real bug and does not belong here.

### `avm2/bom` (3 diff lines of 9), `avm2/loader_load` (2 diff lines of 128) — FP32 order is nondeterministic

<!-- image-axis: none -->

Both print `URLVariables.toString()`, which joins in `for (p in this)` order (`bom`:
`firstName=Tom&lastName=Jones` decoded from `lastName=Jones&firstName=Tom`; `loader_load:81`:
`cccc=true&aaa=bbb`). The s29 coordinator ran an AS3 for-in fixture (Object, URLVariables and
decoded URLVariables over 7 key sets) twice in FP32
(`SWFRecomp-CC-history:SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w1-disposition-audit/forin_order/flash.r{1,2}.txt`):
the order is hash-scattered, insertion order is irrelevant (`a,b` and `b,a` both give `b,a` in r1),
and **4 of the 7 key sets reorder between the two runs** (`aaa,cccc` gives `cccc,aaa` in r1 and
`aaa,cccc` in r2). Both goldens are therefore ONE FP32 run's order; no deterministic implementation
matches it in general. We print insertion order.

**Decision: accept (Flash-nondeterministic, like `eforin_*`).** Kept in
`ruffle-tests/tests/swfs/avm2/ignored_tests.txt`. Ceilings: `bom` 6/9, `loader_load` 126/128.

### `from_avmplus/ecma3/Statements/eforin_001` (4 diff lines of 16)

Source (`Test.as:19-24`) enumerates the literal
`{ length:4, company:"netscape", year:2000, 0:"zero" }`. Three engines, three
different orders. None is *source* order, but ours is AVM2 `newobject`
insertion order (corrected s26 `w1-trace-tail-audit` §6 — see below):

| engine | order |
|---|---|
| avmplus (`output.txt`, the graded oracle) | `0, company, year, length` |
| Ruffle (`output.ruffle.txt`) | `year, company, length, 0` |
| ours | `0, year, company, length` |
| (source order, for reference) | `length, company, year, 0` |

```diff
  object[0] PASSED!
- object[company] PASSED!
- object[year] PASSED!
+ object[year] PASSED!
+ object[company] PASSED!
  object[length] PASSED!
```

All 16 assertions PASS on both sides; the test is checking `object[prop]` values
and `properties.length`, and every one of those checks succeeds. Our leading `0`
is our documented integer-keys-first dynamic-property rule, which also matches
modern ECMAScript (ES2015 `OrdinaryOwnPropertyKeys`: integer-like keys ascending,
then string keys in insertion order). Our string-key order `year, company,
length` is that insertion order: AVM2 `newobject` pops the pushed name/value
pairs last pair first, so the object literal's properties are *inserted* in
reverse source order — not source order.

### `from_avmplus/ecma3/Statements/eforin_002` (10 diff lines of 10)

> **B1 follow-up, 2026-11-28: CAPTURE-BACKED.** FP32's order again differs from the golden's (8 diff lines this run), which is consistent with Category 12's nondeterministic Flash for-in order.

Same mechanism, on an object built by successive assignments
(`Test.as:22-26`: `value`, `valueOf`, `toString`, `toNumber`, `toBoolean`):

| engine | order |
|---|---|
| avmplus (`output.txt`) | `toString, value, toNumber, toBoolean, valueOf` |
| Ruffle (`output.ruffle.txt`) | `toBoolean, value, toString, valueOf, toNumber` |
| ours | `value, valueOf, toString, toNumber, toBoolean` — **exactly insertion order** |

```diff
- for...in loop in a with loop.  (true)[toString] == toString PASSED!
  for...in loop in a with loop.  (true)[value] == value PASSED!
+ for...in loop in a with loop.  (true)[valueOf] == valueOf PASSED!
+ for...in loop in a with loop.  (true)[toString] == toString PASSED!
```

Again every line is `PASSED!` on both sides. Here our order is the *most*
defensible of the three: plain insertion order, which is what ES2015+ mandates
for string keys and what every modern engine produces.

**Why `ruffle_matched` cannot rescue these:** promotion requires our diff set to
be a subset of Ruffle's diffs against `output.txt`. Ruffle's order differs from
both avmplus's *and* ours, so different lines differ and the subset test fails.
There is no reachable non-failing status.

**Decision:** Accept, both tests. The expected output pins one engine's hash
order for an explicitly implementation-defined operation; our order is
spec-defensible and is the one modern ECMAScript specifies. Changing our
enumeration order to chase avmplus would be a pure curve-fit that would also
regress the many corpus tests which depend on insertion-order enumeration —
and would still leave Ruffle unmatched. Added to
`ruffle-tests/tests/swfs/from_avmplus/ignored_tests.txt` (2026-08-01).

---

## Category 13: Signed-RSL `.swz` loads (`URLRequest.digest`): **2026-11-29: the goldens are Flash; both rows fail on a missing feature**

**Current (2026-11-29).** Ruffle's goldens for `avm2/swz` and `avm2/loader_applicationDomain` are FP32 output. FP32
checks the `.swz`'s signature against the wall clock, and the file's Adobe Flex leaf certificate expired on
2026-02-25. With the projector's clock inside the validity, FP32 loads the file and prints both goldens byte for byte
([`SWFRecompDocs/upstream-comparison/2026-11-swz-signature.md`](../../SWFRecompDocs/upstream-comparison/2026-11-swz-signature.md)).
The s29 `flash_fixes` swaps to the #2046 capture are retired (`RUFFLE_VS_FLASH_RETIRED.md`), and the runtime no
longer raises #2046: a `URLRequest.digest` is ignored and the file loads, as in Ruffle (#8069).

Both rows now fail, and our output is empty. The `URLLoader` delivers the `.swz` bytes, but `Loader.loadBytes` of a
DER PKCS#7 / CMS wrapper does nothing. Ruffle unwraps it (`swf::read::extract_swz`, called from
`movie_loader_data` when the content type sniffs as unknown) and runs the inner 322 640-byte Flex framework SWF.
For us that SWF would also have to be recompiled ahead of time as a child movie. This is a missing feature, not a
ceiling.

**Decision: won't-do for now.** Both are listed in `ruffle-tests/tests/swfs/avm2/ignored_tests.txt` (suite-local,
TRACE axis only; neither test has image comparisons). Prune criterion: SWZ unwrap plus child-movie recompilation of
the inner SWF lands, or a session prices it as worth doing.

(History: until s29 both rows were filed here as a permanent AOT ceiling. In s28–s29 the FP32 #2046 capture was taken
as Flash behaviour: `flash_fixes` swaps plus a runtime #2046 path made both rows pass from s29 FINAL (CI run
45938113471) until 2026-11-29, when the capture turned out to be an expired certificate. The resolved
`avm2/swz` "[file:line] stack suffixes" subsection that stood here is superseded and removed.)

---

## Category 14: Corrupt Upstream Oracle (Flash Player Capture Artifacts) — **s28: its one row, `avm2/number_tostring`, is RESOLVED (the capture was faithful Flash output; see the summary table)**

An `output.txt` is a capture of what real Flash Player printed. Normally that is
the strongest oracle we have — but a capture can be *wrong*, and upstream Ruffle
records the fact by setting `ignore = true` in `test.toml` (which means Ruffle
never runs the test at all, as distinct from `known_failure = true`, which means
Ruffle runs it and fails). When the captured bytes are physically impossible for
the program that produced them, the test can never reach `pass` and there is no
Ruffle oracle to fall back to either, so `ruffle_matched` is unreachable as well.

### `avm2/number_tostring` — 31 impossible digits in the captured base-N strings (168 diff lines of 1050)

<!-- image-axis: none -->

`test.toml` is two lines, and the second is upstream's own verdict:

```toml
num_frames = 1
ignore = true # Ignored because Flash Player adds extra x, W, and/or ° symbols randomly
```

`Test.as` traces `val.toString(radix)` for every radix 2–36 over a list of
doubles, each block introduced by a `///(radix = N)` marker. Every line in such
a block must therefore consist only of the first N characters of
`0123456789abcdefghijklmnopqrstuvwxyz` (plus `-` / `.`). **31 lines violate
their own radix** — the marker says the digit cannot exist, and it is there
anyway:

```
line  307  ///(radix = 3)   1000100102201110210101222112100222000<0x97>000
line  313  ///(radix = 6)   2333214230550124231308000            <- digit 8 in base 6
line  382  ///(radix = 3)   101010111100012201221001211022200200000W000
line  412  ///(radix = 18)  104a2a847555h,000
line  848  ///(radix = 11)  2240393243114a32 00                  <- an ASCII space
line  925  ///(radix = 12)  47618bb90b85629(00W
line  998  ///(radix = 11)  191571a527a231970°000
line 1046  ///(radix = 35)  aeg6eqbbyy0×00
```

The injected bytes are exactly the ones upstream names — `x`/`×`, `W`, `°` —
plus `(`, `,`, a space, `\x10` and `\x97`, and two decimal digits (`8`) in
sub-octal radices. They are scattered with no pattern across radices 3–35 and
always near the tail of the digit string, i.e. Flash's own base-N printer
corrupting its output buffer, not a semantic difference we could implement. The
scan is reproducible: parse the `///(radix = N)` markers and flag any line
containing a character outside base N (37 hits, of which 6 are the legitimate
radix-10 scientific-notation lines `1.2315e-8` &c.).

**Ceiling: 1019 of 1050 lines.** The remaining 137 of the 168 diff lines are one
real mechanism — avmplus's radix conversion loses precision from the top down and
pads the tail with zeros, e.g. expected
`1000100102201110210101222112100222000000` against our exact
`10001001022011102101012221121002220002210` — but chasing it buys nothing,
because the 31 corrupt lines pin the status at `output_mismatch` forever.

**Decision: accept permanently.** Already listed in
`ruffle-tests/tests/swfs/avm2/ignored_tests.txt` under
"upstream `ignore = true` in test.toml" (added 2026-07-11, kept by the
2026-08-01 prune) — this entry supplies the rationale that listing lacked.
Deliberately NOT added to the global `ruffle-tests/ignored_tests.txt`: the test
has no `[[image_comparisons]]`, and a global entry is also an image-axis
disposition (see that file's header, traps 1–2), so a global entry would buy
nothing and mislabel the pixel board.

**Not the same bug as `avm2/number_to_string`.** That test is base-10
`avm2_format_number`; this one is `print_with_radix`'s 2–36 loop. Disjoint code,
disjoint defects — `number_to_string`'s residual (subnormal shortest-round-trip
digits) is a live HOLD, not an accepted diff. **As of s20 `number_to_string` is
`ruffle_matched`** (`476b45fdc`: it was choosing notation with `floor(log10(d))`
instead of ECMA's shortest-round-trip exponent rule, `n < -5 || n > 21`); the
subnormal arm is what still keeps it off `pass`. `number_tostring` itself — the
Category 14 NO-GO documented here — is untouched and unaffected.

---

## Category 15: Host-Dependent FP32 Member Order (`System.capabilities` host strings)

### `global_proto_decls_delete`, gnash `argstest-v6` / `argstest-v7` — `System.capabilities.manufacturer` position (2 diff lines each)

<!-- image-axis: none -->

```diff
 Testing _global.System.capabilities.language
+Testing _global.System.capabilities.manufacturer
 ...
 Testing _global.System.capabilities.os
-Testing _global.System.capabilities.manufacturer
```

The golden (an older FP32 capture) puts `Testing _global.System.capabilities.manufacturer` after `os`
(line 582). Every fresh FP32 32,0,0,465 **LNX** capture puts it after `language` (line 579): the s30
pre-launch capture plus two more runs, `SWFRecomp-CC-history:SWFRecompDocs/plans/session30-fanout-reports/w1-local-oracles/w1-native-table/
global_proto_decls_delete.v15.lnx.r{2,3}.txt`, 3/3 byte-identical. So it is not run-to-run noise on one
host: it is the host. `manufacturer` is a host string ("Adobe Linux" / "Adobe Windows"), the WIN and LNX
players disagree on this row, and the `global_proto_decls` capabilities section (both captures) agrees
with the LNX order. Since s30 W2-a (the generated native-object table) our order IS the LNX order
(`avm1NativeTableApply`, generated from `global_proto_decls`), deterministically.

**Decision: accept (host-dependent FP32 order); keep the golden, no flash_fixes swap** (the flash_fixes
rule keeps a Flash golden whose host is unknown). These 2 lines per row are the ceiling once every
other mechanism of these rows is fixed. The rows stay in `ruffle-tests/ignored_tests.txt` /
`from_gnash/actionscript.all/ignored_tests.txt` for their other (real) gaps.

## Summary Table

| Test | Category | Diff pairs | Decision |
|------|----------|-----------|----------|
| ~~`display_object_properties`~~ | ~~Graphics: MSAA edge AA vs Flash analytic/hairline~~ | ~~192 img px~~ | **STALE — image comparison now PASSES** (re-confirmed at baseline `1f8396f57`, run `31090651530`); kept for the mechanism only |
| ~~`date`~~ | ~~Platform UB (NaN/Infinity year cast)~~ | ~9 | **REFUTED (B1 follow-up): FP32 reproduces it; real gap, un-ignored** |
| ~~`date`~~ | ~~Float precision (TimezoneOffset extreme dates)~~ | ~1 | **REFUTED (B1 follow-up)** |
| ~~`date`~~ | ~~Inconsistent expected output (UTCHours at −8.64e15)~~ | ~18 | **REFUTED (B1 follow-up): FP32 prints these lines** |
| ~~`date`~~ | ~~Flash UB (Infinity getter values)~~ | ~14 | **REFUTED (B1 follow-up): Flash is deterministic here** |
| ~~`array_sort`~~ | ~~Flash quirk (non-ASCII CASEINSENSITIVE ordering)~~ | 0 | **OBSOLETE: passes; FP32 == golden** |
| ~~`array_sort`~~ | ~~Flash quirk (sortOn multi-key DESCENDING flag)~~ | 0 | **OBSOLETE: passes; FP32 == golden** |
| ~~`movieclip_getbounds`~~ | ~~Float precision (morph getBounds matrix)~~ | 0 | **OBSOLETE: passes; FP32 == golden** |
| `movieclip_library_state_values` | Test harness limitation (default mouse position) | 1 | Accept; host pointer position (FP32 headless prints 0, as we do) |
| `movieclip_library_state_values` | Test harness limitation (URL path) | 1 | Accept; FP32 == golden: our harness serves the SWF at the root |
| ~~`native_subclasses`~~ | ~~Platform UB (Date timezone)~~ | 0 | **OBSOLETE: passes; FP32 (test TZ) == golden** |
| `mcl_replace_root_swf7_to_swf5` | Ruffle vs Flash (SWF7 undefined concatenation) | 1 | **RESOLVED s28** (w1b-rm-avm1-misc B1): FP32 prints the golden (`rest=`); the function version follows the base clip's current movie. Passes |
| `mcl_replace_root_swf7_to_swf6` | Ruffle vs Flash (SWF7 undefined concatenation) | 1 | **RESOLVED s28** (same) |
| ~~`movieclip_state_values`~~ | ~~Missing feature~~ | ~~75~~ | **REMOVED** — now PASS (114/114) via image loading support |
| ~~`string_paths_reference_launder`~~ | ~~Ruffle known failure (stack_push)~~ | ~~2~~ | **RESOLVED 2026-08-01** — now PASS; we match Flash where Ruffle does not. De-listed from `ruffle-tests/ignored_tests.txt` |
| ~~`tab_ordering_properties_tab_index_edge_case`~~ | ~~FP32 raw-vs-coerce discriminator unknown (Category 7; s29 HOLD)~~ | ~~3 of 4~~ | **RESOLVED s29** (`w2b-tabindex`): now PASS 4/4 (root raw-property rule, see the entry) — | Accept pending the FP32 fixture run (`w2-disposition-land-oracle/tabindex/`); corpus golden == FP32, MTASC L3b fixtures coerce in FP32 |
| `movieclip_hittest_shapeflag` | Hit test accuracy (Noto Sans glyph outlines) | 4 (171–177; was 7; s29 recount) | Accept; proprietary Flash font metrics |
| `movieclip_hittest_shapeflag` | Hit test accuracy ('layers' shape geometry, line 71: FP32 true) | 0 (was 1) | **FIXED s30** w2-drift-smalls-land (recompiler layer marker) |
| `movieclip_hittest_shapeflag` | Hit test accuracy (line 296: stroke minimum width ignored scale; FP32 false) | 0 (was 1) | **FIXED s30** w2-drift-smalls-land (scale-aware min stroke) |
| `movieclip_hittest_shapeflag` | Hit test accuracy (Drawing API stroke tessellation) | 0 (was 1; line 137 no longer differs, s26) | Accept; tessellation boundary |
| `bitmap_data_thorough/pixelDissolve` | Ruffle known failure (panic) + Flash's dissolve permutation is not Ruffle's Feistel (corrected s26) | 20 (trace lines; **no image comparison exists**; was ~38) | Accept; 98.5% match, no Ruffle oracle for `ruffle_matched` |
| `visual/video/colorconversion/h263` (**golden is NOT Flash**: B1 follow-up) | Spark IDCT precision, FAAN IDCT landed (Category 9) | 3 image outlier channels, max 1 | Accept (image axis only; trace passes). The single pixel (447,289) the FAAN arm predicted; tolerance 0 / max_outliers 0 upstream |
| ~~`from_shumway/bitmapdata/getpixel-from-embedded`~~ | ~~JPEG decoder parity (Category 9)~~ | **0** | **RESOLVED 2026-11-24 (s27 `w2-jpeg-flash-decode`): IJG v7+ DCT-scaled chroma + truncating YCbCr reproduce Flash `200d04`; ignore entry pruned** |
| ~~`visual/simple_shapes/masks`~~ | ~~Graphics: 1-sample rasteriser tie (Category 11)~~ | **0** | **RESOLVED 2026-10-16 (s22 `w2-float-verts`) — vertex quantization, not a tie; image-axis exclusion withdrawn** |
| ~~`visual/simple_shapes/masks_equal_clipdepth`~~ | ~~Graphics: 1-sample rasteriser tie (Category 11)~~ | **0** | **RESOLVED 2026-10-16 (s22 `w2-float-verts`) — vertex quantization, not a tie; image-axis exclusion withdrawn** |
| `avm2/verify_method_info_duplicate` | Cross-test inconsistent Flash captures (Category 2) — the trailing `#1065` contradicts the PASSING `verify_method_info_oob` | 1 of 2 | Accept; the +1 is only reachable by keying the error on `1121`, which would demote `_oob` to `ruffle_matched`. Suite-local ignore only |
| ~~`watch_special_recursion_swf7`~~ (= `watch_recursion_swf7`) | ~~Deep watch re-entrancy (SWF7) + o2 addProperty/watch interplay~~ | **0** | **RESOLVED 2026-08-12 — passes 1042/1042. De-listed from `ignored_tests.txt`; see Category 10** |
| ~~`watch_special_recursion_double_swf7`~~ (= `watch_recursion_double_swf7`) | ~~Deep mutual watch re-entrancy (130-deep, overflows C stack) + o2 interplay~~ | **0** | **RESOLVED 2026-08-12 — passes 3118/3118. De-listed; see Category 10** |
| `avm2/bom` | FP32 for-in order nondeterministic between runs (Category 12) | 3 of 9 | Accept; the golden is one FP32 run's hash order |
| `avm2/loader_load` | FP32 for-in order nondeterministic between runs (Category 12) | 2 of 128 | Accept; same mechanism as `bom` |
| `from_avmplus/ecma3/Statements/eforin_001` | Implementation-defined `for...in` order (Category 12) | 4 of 16 | Accept; every line is `PASSED!` on both sides, only the sequence differs; avmplus, Ruffle and we produce three different orders; ours is `newobject` insertion order (last pair first), not source order |
| `from_avmplus/ecma3/Statements/eforin_002` | Implementation-defined `for...in` order (Category 12) | 10 of 10 | Accept; ours IS insertion order (the ES2015+ rule); `ruffle_matched` unreachable because Ruffle's order differs from ours too |
| `avm2/swz`, `avm2/loader_applicationDomain` | Signed `.swz` loadBytes: CMS unwrap + inner Flex SWF as a recompiled child movie not implemented (Category 13) | 2 of 2; 4 of 4 | Accept for now (missing feature, not a ceiling). The s29 #2046 swaps were retired 2026-11-29 (expired certificate) |
| `avm2/number_tostring` | Corrupt upstream oracle: 31 impossible base-N digits in the Flash capture; upstream `ignore = true` (Category 14) | 168 of 1050 | **RESOLVED s28** (w2b-avm2-d2a): the "impossible digits" ARE Flash's base-N printer, and the exact avmplus D2A port reproduces them: passes (168 → 0). Ignore entry pruned |
| `global_proto_decls_delete`, gnash `argstest-v6/v7` | Host-dependent FP32 member order: `System.capabilities.manufacturer` (Category 15) | 2 each | Accept; WIN golden ≠ LNX (3/3 fresh LNX captures agree with ours); no swap |
