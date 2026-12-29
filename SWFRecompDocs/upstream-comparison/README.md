# Upstream Comparison Analyses

Analyses comparing SWFRecomp-CC ("downstream") with the upstream SWFRecomp org
repositories, now that the two projects have settled into a permanent-friendly-fork
relationship (see [`../merge/upstream-relationship-2026-07.md`](../merge/upstream-relationship-2026-07.md);
its §7 and §8 are the September and December 2026 status checks: what was delivered,
what upstream did since, and the corrected repository map).

**Status at a glance (December 29, 2026):** upstream master moved again. In November
and December LittleCube finished DefineFont2, added DefineText2, started text fields
and `TextFormat`, put `_root` in the scope chain, and merged the engine half of the
`mavlink` branch. The review is
[`2026-12-upstream-review.md`](2026-12-upstream-review.md); the matching Flash rules
are §13 and §14 of the warnings document. SWFRecomp-CC has a full AVM2 runtime and
runs the whole upstream test corpus (counts: root `README.md`).

This directory answers questions of the form *"what would X buy us?"*, *"what does
upstream do better?"*, *"what do we do better?"* — analysis, not merge planning.
Merge planning history lives in [`../merge/`](../merge/); commit-level upstream
tracking lives in `upstream/MERGE-ANALYSIS.md` (local-only, gitignored).

## Conventions

- **Dated files** (`2026-07-*.md`) are point-in-time Q&A analyses. They snapshot
  measurements (line counts, pass rates) as of their date and are not maintained
  afterward.
- **Undated files** are living reference documents, updated as either codebase evolves.

## Documents

### Point-in-time analyses

- [`2026-07-thread-safety-benefits.md`](2026-07-thread-safety-benefits.md) — If we
  implemented upstream's thread-safety features (app_context, locks, concurrent GC)
  in this repo, what would we practically gain? (Answer: much less than it sounds —
  the term bundles three separable things, and the valuable outcomes are mostly
  already obtained via process/WASM-module isolation.)

- [`2026-11-ruffle-issue-search.md`](2026-11-ruffle-issue-search.md) — Which of our
  `ruffle-tests/upstream-reports/` are already known at `ruffle-rs/ruffle`? (Of the four
  "strong" reports, `goto_rewind_movieclip_replace` is already fixed in open PR #25344, the two
  SWZ reports conflict with a deliberate Ruffle design choice, and only `movieclip_hittest_shapeflag`
  is left to file. The SWZ verdict is superseded: drop, the goldens are Flash; see the next entry.)

- [`2026-11-swz-signature.md`](2026-11-swz-signature.md) — Why does FP32 reject the signed `.swz` load
  (Error #2046) in `avm2/swz` and `avm2/loader_applicationDomain`? (The capture date. The Adobe leaf certificate
  expired on 2026-02-25. Under a per-process faketime inside its validity, FP32 loads the file and matches Ruffle's
  goldens byte for byte, so the two `flash_fixes` entries record certificate expiry, not Flash behaviour. Landed 2026-11-29: both entries
  retired, the runtime's #2046 path removed.)

- [`2026-11-hittest-shapeflag.md`](2026-11-hittest-shapeflag.md) — What does FP32 do in the frame a clip moved,
  and what goes in the Ruffle report for `movieclip_hittest_shapeflag`? (#3244 confirmed, made precise: the shape arity
  rejects against the clip's current bounds, then tests the shape with its previous matrix. That supersedes our s28
  "stale bounds" model. New FP32-golden test `regression/avm1_hittest_shapeflag_stale_matrix`, which we fail;
  issue draft §5.)

- [`2026-12-upstream-review.md`](2026-12-upstream-review.md) — What did upstream do between July and December 2026,
  and what is wrong in the new code? (Text fields, fonts, scope. Nine groups of defects, the main ones reproduced: `var x; x = 5`
  leaks to the timeline, computed property names get lost, a slow frame sleeps for 49 days. Both September issue candidates are
  settled: one was our misreading, the other changed shape. Nothing has been sent upstream.)

- [`2026-12-textfield-text-position.md`](2026-12-textfield-text-position.md) — Where does Flash draw the text of an AVM1 text field?
  (Asked by LittleCube. The baseline is 2 px plus the font's ascent below the field's top; line spacing, alignment and `autoSize` too. Measured in Flash Player 32.)

### Living references

- [`upstream-architecture-advantages.md`](upstream-architecture-advantages.md) —
  What upstream's architecture does better, including problems we demonstrably still
  carry that their design solves. (This absorbs the category "issues in downstream
  that upstream has already fixed" — each such issue *is* an upstream advantage, so
  a separate document would duplicate this one.)
- [`downstream-architecture-advantages.md`](downstream-architecture-advantages.md) —
  What this fork's architecture and process do better.
- [`warnings-for-upstream.md`](warnings-for-upstream.md) — AVM1 traps upstream is
  likely to hit as its coverage grows, with what we learned the hard way, plus a
  short AVM2 section (§12) for whenever upstream gets there, and text, fonts and
  scope (§13, §14), which upstream entered in November 2026. Kept as a
  **separate document** (rather than folded into the advantages docs) because its
  audience is different: it is written to be shared with LittleCube (delivered
  July 4, 2026, acknowledged), and it grows over time — from upstream tracking
  (`upstream/MERGE-ANALYSIS.md`) when upstream enters territory we have maps of,
  and from our own arcs otherwise (the September 2026 revision). The December 2026
  additions have not been sent yet.
