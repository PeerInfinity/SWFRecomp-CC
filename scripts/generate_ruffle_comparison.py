#!/usr/bin/env python3
"""Generate ruffle-tests/results/RUFFLE_COMPARISON.md.

SWFRecomp vs Ruffle vs Flash Player 32, per test, for every suite. CI writes it
on every publishing ruffle-tests.yml run (scripts/ci/publish_results.sh), from
the merged results branch. **Never regenerate it locally and commit it**: a
local tree carries untracked nested `_results` dirs, stale mirrors and stale
ruffle_state.json files, all of which would leak into the numbers.

Inputs, per suite (`ruffle-tests/tests/swfs/<suite>/_results/`):
  * results_graphics.json — our verdict (graphics mode, the per-change CI mode).
  * ruffle_state.json     — Ruffle's own test.toml flags, snapshotted by
    scripts/ci/snapshot_ruffle_state.py on the run that last downloaded the
    suite.
Plus ruffle-tests/flash_fixes/fixes.json and fp32_trace_provenance.json for
the FP32 column.

Columns:
  Ours    pass | rm (ruffle_matched: fails its golden, but our diff lines are a
          subset of Ruffle's own known-failure diff) | fail (any other status)
  Ruffle  passes | known_failure (test.toml flags the graded output, including
          `.panic`) | not run (`ignore = true`, or no test.toml, which Ruffle's
          runner needs to discover a test) | unknown (no snapshot yet)
  FP32    golden fixed (flash_fixes replaced the graded golden with a Flash
          Player 32 capture on that run) | = FP32 / = FP32 (Win) (the s28 trace
          sweep printed the golden on real FP32) | ≠ FP32 | untestable |
          FP10 variant | blank (never checked)

Totals sum top-level leaf suites only: a results dir nested inside another
suite (from_shumway/avm1, ...) is already counted by its parent — the
`nested_in` rule of generate_results_index.py. `regression` is this project's
own suite and is reported apart from the upstream corpus.

Replaces the hand-run 2026-05-09 AVM1-only generator (repo-cleanup slice C1,
2026-11-28; the old script is in git history at 68340372a).
"""

import json
import os
import sys
from collections import Counter, defaultdict
from datetime import datetime, timezone
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent.parent
RUFFLE_DIR = BASE_DIR / "ruffle-tests"
SWF_DIR = RUFFLE_DIR / "tests" / "swfs"
RESULTS_DIR = RUFFLE_DIR / "results"
OUT_MD = RESULTS_DIR / "RUFFLE_COMPARISON.md"
FIXES = RUFFLE_DIR / "flash_fixes" / "fixes.json"
PROVENANCE = RUFFLE_DIR / "flash_fixes" / "fp32_trace_provenance.json"
STEM = "results_graphics"
OWN_SUITES = {"regression"}

# Buckets, in display order: (key, header, description)
BUCKETS = [
    ("both_pass", "Both pass", "we pass; Ruffle has no known_failure"),
    ("we_pass_ruffle_kf", "We pass, Ruffle KF", "we pass a test Ruffle marks known_failure"),
    ("rm", "rm", "both fail; our diff ⊆ Ruffle's (ruffle_matched)"),
    ("both_fail", "Both fail", "we fail (not ⊆ Ruffle's diff); Ruffle known_failure"),
    ("ruffle_pass_we_fail", "Ruffle passes, we fail", "our targets"),
    ("not_run_pass", "Ruffle doesn't run, we pass", "`ignore = true` or no test.toml"),
    ("not_run_fail", "Ruffle doesn't run, we fail", ""),
    ("unknown", "Ruffle state unknown", "no ruffle_state.json entry"),
]
BUCKET_KEYS = [b[0] for b in BUCKETS]

FP32_LABEL = {
    "fixed": "golden fixed to FP32",
    "flash": "= FP32",
    "flash_windows": "= FP32 (Win)",
    "not_flash": "≠ FP32",
    "not_flash_we_match": "≠ FP32 (we = FP32)",
    "fp10_variant": "FP10 variant",
    "untestable": "untestable",
}


def load_json(path):
    try:
        with open(path, encoding="utf-8") as f:
            return json.load(f)
    except (FileNotFoundError, json.JSONDecodeError):
        return None


def our_verdict(status):
    if status == "pass":
        return "pass"
    if status == "ruffle_matched":
        return "rm"
    return "fail"


def graded_subtest(entry):
    """The subtest verify_output.resolve_expected_filename grades: none when
    output.txt exists; otherwise the highest player version (ties: first)."""
    subs = entry.get("subtests") or {}
    if not subs or entry.get("output_txt"):
        return None
    best, best_v = None, -2
    for name, s in subs.items():
        if not s.get("output_path"):
            continue
        v = s.get("version") if s.get("version") is not None else -1
        if v > best_v:
            best, best_v = name, v
    return best


def ruffle_state(state_tests, test_name):
    """Return (state, note) for one results row."""
    if state_tests is None:
        return "unknown", ""
    entry = state_tests.get(test_name)
    sub_name = None
    if entry is None and "__" in test_name:
        # `<test>__<variant>` rows (allow_networking subtests) grade one variant.
        base, sub_name = test_name.rsplit("__", 1)
        entry = state_tests.get(base)
        if entry is not None and sub_name not in (entry.get("subtests") or {}):
            entry, sub_name = None, None
    if entry is None:
        return "unknown", ""
    if not entry.get("toml"):
        return "not_run", "no test.toml"
    if entry.get("ignore"):
        return "not_run", "ignore = true"
    notes = []
    kf = entry.get("known_failure")
    subs = entry.get("subtests") or {}
    if kf is None and subs:
        name = sub_name or graded_subtest(entry)
        if name and subs.get(name, {}).get("known_failure"):
            kf = subs[name]["known_failure"]
            notes.append(f"subtest {name}")
    if kf == "panic":
        notes.append("Ruffle panics")
    if entry.get("required_features"):
        notes.append("needs " + ",".join(entry["required_features"]))
    if entry.get("image_known_failure"):
        notes.append("image KF")
    return ("known_failure" if kf else "passes"), "; ".join(notes)


def multi_variant(state_tests, test_name, row_names):
    """(N, graded) for a test with >= 2 [subtests] whose row grades one variant.

    Ruffle runs every subtest and its top-level known_failure covers them all;
    our trace side grades ONE golden (resolve_expected_filename: output.txt if
    present, else the highest player_options.version). Such a row is not the
    same measurement as Ruffle's flag. `<test>__<variant>` rows grade their own
    variant, so a test whose other variants have their own rows (the
    allow_networking tests) is fully graded and not flagged."""
    entry = (state_tests or {}).get(test_name)
    if not entry:
        return None
    subs = entry.get("subtests") or {}
    if len(subs) < 2:
        return None
    if any(f"{test_name}__{v}" in row_names for v in subs):
        return None
    graded = "output.txt" if entry.get("output_txt") else (graded_subtest(entry) or "?")
    return len(subs), graded


def bucket_for(ours, ruffle):
    if ruffle == "unknown":
        return "unknown"
    if ruffle == "not_run":
        return "not_run_pass" if ours == "pass" else "not_run_fail"
    if ruffle == "passes":
        return "both_pass" if ours == "pass" else "ruffle_pass_we_fail"
    # known_failure
    return {"pass": "we_pass_ruffle_kf", "rm": "rm", "fail": "both_fail"}[ours]


def trace_fix_files(fixes):
    """test -> set of fixed files that are trace-axis (not images)."""
    out = defaultdict(set)
    for f in fixes or []:
        if f.get("kind") != "image":
            out[f["test"]].add(f["file"])
    return out


def load_suites():
    rows = []
    for p in sorted(SWF_DIR.glob(f"**/_results/{STEM}.json")):
        cat = str(p.parent.parent.relative_to(SWF_DIR))
        data = load_json(p)
        if not data:
            continue
        rows.append({"cat": cat, "data": data,
                     "state": load_json(p.parent / "ruffle_state.json"),
                     "results_rel": os.path.relpath(p.parent, RESULTS_DIR)})
    names = {r["cat"] for r in rows}
    for r in rows:
        parts = r["cat"].split("/")
        r["nested_in"] = next(("/".join(parts[:i]) for i in range(len(parts) - 1, 0, -1)
                               if "/".join(parts[:i]) in names), None)
    return rows


def classify(rows):
    fixes = load_json(FIXES) or []
    trace_fixes = trace_fix_files(fixes)
    prov = (load_json(PROVENANCE) or {}).get("tests", {})
    out = []
    for r in rows:
        if r["nested_in"]:
            continue
        own = r["cat"] in OWN_SUITES
        st = r["state"]
        state_tests = None if own or not st else st.get("tests", {})
        names = {t["test"] for t in r["data"].get("tests", [])}
        variant_bases = {t["test"].rsplit("__", 1)[0]
                         for t in r["data"].get("tests", []) if t.get("subtest")}
        for t in r["data"].get("tests", []):
            full = f"{r['cat']}/{t['test']}"
            ours = our_verdict(t.get("status"))
            row = {"suite": r["cat"], "test": t["test"], "status": t.get("status"),
                   "ours": ours}
            if own:
                out.append(row)
                continue
            ruffle, note = ruffle_state(state_tests, t["test"])
            row["ruffle"] = ruffle
            row["bucket"] = bucket_for(ours, ruffle)
            if note:
                row["ruffle_note"] = note
            if t["test"] in variant_bases:
                row["variant_base"] = True  # bare row aliasing its canonical variant
            mv = multi_variant(state_tests, t["test"], names)
            if mv:
                row["variants"], row["graded_variant"] = mv
            fp = None
            entry = (state_tests or {}).get(t["test"]) or {}
            fix_key, fix_files = full, trace_fixes.get(full)
            if t.get("subtest") and not entry:
                # A `<test>__<variant>` row: a fix on the bare test applies
                # when it corrects this variant's golden (or test.toml).
                base = t["test"].rsplit("__", 1)[0]
                entry = (state_tests or {}).get(base) or {}
                golden = ((entry.get("subtests") or {}).get(t["subtest"]) or {}).get("output_path")
                fix_key = f"{r['cat']}/{base}"
                fix_files = {f for f in trace_fixes.get(fix_key, set())
                             if f in (golden, "test.toml")}
                row["variant_row"] = True
            applied = set(entry.get("flash_fixed") or [])
            if fix_files and (applied & fix_files or not state_tests):
                fp = "fixed"
            elif full in prov:
                fp = prov[full]["verdict"]
            if fp:
                row["fp32"] = fp
            out.append(row)
    return out


def pct(n, d):
    return "—" if not d else f"{100 * n / d:.1f}%"


def md_table_counts(per_suite, suites, label_total):
    head = ["Suite", "Tests"] + [b[1] for b in BUCKETS]
    lines = ["| " + " | ".join(head) + " |", "|" + "---|" * len(head)]
    tot = Counter()
    for s in suites:
        c = per_suite[s]
        n = sum(c.values())
        tot.update(c)
        lines.append(f"| {s} | {n:,} | " + " | ".join(f"{c[k]:,}" if c[k] else "·" for k in BUCKET_KEYS) + " |")
    n = sum(tot.values())
    lines.append(f"| **{label_total}** | **{n:,}** | " +
                 " | ".join(f"**{tot[k]:,}**" for k in BUCKET_KEYS) + " |")
    return lines, tot


def generate(rows, classified, run_url):
    now = datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
    up = [c for c in classified if c["suite"] not in OWN_SUITES]
    own = [c for c in classified if c["suite"] in OWN_SUITES]
    per_suite = defaultdict(Counter)
    for c in up:
        per_suite[c["suite"]][c["bucket"]] += 1
    suites = sorted(per_suite)
    nested = [r for r in rows if r["nested_in"]]
    meta = {r["cat"]: r for r in rows}

    L = []
    L.append("# SWFRecomp vs Ruffle vs Flash Player 32")
    L.append("")
    L.append(f"**Generated:** {now} by CI (`scripts/generate_ruffle_comparison.py`, called from "
             "`scripts/ci/publish_results.sh`). Don't edit by hand, and don't regenerate it locally.")
    if run_url:
        L.append("")
        L.append(f"**Last publishing run:** {run_url}")
    L.append("")
    L.append("Per test, for every upstream suite (AVM1 and AVM2): **our verdict** (trace output, "
             "`mode=graphics`), **Ruffle's own state** (the `known_failure` / `ignore` flags in the upstream "
             "`test.toml`), and **the golden's FP32 status** where a real Flash Player 32 capture exists. The "
             "project targets Flash Player 32, not Ruffle, so the FP32 column outranks the Ruffle one. Image "
             "comparisons are a separate track and are not graded here.")
    L.append("")
    L.append("**This is not a head-to-head run.** Two things to keep in mind:")
    L.append("")
    L.append("- **Ruffle's figure counts flags, not a run.** Its column reads the `known_failure` / `ignore` flags in "
             "each upstream `test.toml`. Those flags are Ruffle's own list of open bugs, kept by Ruffle's developers; "
             "Ruffle was not run here, and a test it would pass today may still carry a stale flag. Our column is a CI "
             "run, graded against Ruffle's goldens with the `flash_fixes` FP32 corrections applied.")
    L.append("- **This corpus is this project's development target, not a held-out benchmark.** Much of the runtime "
             "work was aimed at the failing rows of exactly these tests, so a high pass rate here says less about "
             "Flash content outside the corpus.")
    L.append("")
    L.append("## How to read it")
    L.append("")
    L.append("- **Ours:** `pass`; `rm` (`ruffle_matched`: fails its golden, but every line we get wrong Ruffle "
             "also gets wrong in its own `output.ruffle.txt`); `fail` (any other status).")
    L.append("- **Ruffle:** *passes* (no `known_failure` on the graded output); *known_failure* (KF, including "
             "`.panic`); *doesn't run* (`ignore = true`, or no `test.toml`, which Ruffle's runner needs to find a "
             "test).")
    L.append("- **FP32:** *golden fixed* (`ruffle-tests/flash_fixes/` replaced the graded golden with an FP32 "
             "capture on that run); *= FP32* (the 2026-11-25 FP32 trace sweep printed the golden on real FP32, "
             "Linux, or Windows for *(Win)*); *≠ FP32*; *untestable* (network, host dialogs, wall clock, ...); "
             "blank = never checked. Source: `ruffle-tests/flash_fixes/fp32_trace_provenance.json`.")
    L.append("- **`rm` is not a pass against Flash.** Where the golden is FP32, an `rm` row is a real Flash gap "
             "that happens to be a Ruffle gap too.")
    L.append("- Totals sum top-level suites only. "
             + (("Nested results dirs already inside their parent are left out: "
                 + ", ".join(f"`{r['cat']}` (in `{r['nested_in']}`)" for r in nested) + ". ") if nested else "")
             + "`regression` (this project's own fixtures) is reported apart.")
    L.append("")

    L.append("## Summary by suite (upstream corpus)")
    L.append("")
    t_lines, tot = md_table_counts(per_suite, suites, "Upstream corpus")
    L += t_lines
    L.append("")
    n_up = sum(tot.values())
    ours_pass = sum(1 for c in up if c["ours"] == "pass")
    ruffle_pass = sum(1 for c in up if c["ruffle"] == "passes")
    kf_fixed = sum(1 for c in up if c["bucket"] == "we_pass_ruffle_kf" and c.get("fp32") == "fixed")
    L.append(f"- **We pass {ours_pass:,} of {n_up:,} ({pct(ours_pass, n_up)})** in CI, against the goldens as "
             "graded (Ruffle's, with the `flash_fixes` FP32 corrections applied).")
    # No Ruffle percentage here (D5 ruling 3, 2026-12-02): a flag count set beside our pass rate reads as a
    # scoreboard, and it is not one. Keep the count and say what it is.
    L.append(f"- **Ruffle's flags: {ruffle_pass:,} rows** carry no `known_failure` or `ignore` in their "
             "`test.toml`. This is not a run of Ruffle and not a pass rate to compare with ours (see the note at "
             "the top); the per-test cross-tab below is the useful part.")
    L.append(f"- We pass **{tot['we_pass_ruffle_kf']:,}** tests that Ruffle marks known_failure, and fail "
             f"**{tot['ruffle_pass_we_fail']:,}** that Ruffle passes. **{kf_fixed:,}** of those "
             f"{tot['we_pass_ruffle_kf']:,} are graded against a `flash_fixes` golden (Ruffle's trace golden "
             "or `test.toml` corrected from an FP32 capture); the rest pass Ruffle's own golden.")
    vr = [c for c in up if c.get("variant_row")]
    if vr:
        vrb = Counter(c["bucket"] for c in vr)
        L.append(f"- **{len(vr):,} rows are per-variant rows** `<test>__<variant>`: every further variant of a "
                 "test whose `[subtests]` differ only by `player_options.version` or `allow_networking` is graded "
                 "against its own golden, and the bare `<test>` row is the canonical variant (highest version; "
                 "`SWFRecompDocs/plans/variant-grading.md`). Ruffle's test-level `known_failure` covers every "
                 "variant row (a subtest's own flag applies to its row). The runtime has no player-version knob "
                 "yet, so lower-version rows measure real gaps. "
                 f"{sum(1 for c in vr if c['ours'] == 'pass'):,} pass; {vrb['we_pass_ruffle_kf']:,} are in "
                 f"\"We pass, Ruffle KF\", {vrb['both_fail']:,} both fail, {vrb['rm']:,} `rm`, "
                 f"{vrb['ruffle_pass_we_fail']:,} Ruffle passes and we fail.")
    mv = [c for c in up if c.get("variants")]
    if mv:
        sv = [c for c in up if not (c.get("variants") or c.get("variant_row")
                                    or c.get("variant_base"))]
        mvb = Counter(c["bucket"] for c in mv)
        svb = Counter(c["bucket"] for c in sv)
        sv_ours = sum(1 for c in sv if c["ours"] == "pass")
        sv_ruffle = sum(1 for c in sv if c["ruffle"] == "passes")
        L.append(f"- **{len(mv):,} rows are graded on one variant of several.** These tests have two or more "
                 "`[subtests]` that are not player-version or allow_networking sets (device-font renderer, "
                 "platform filter or shared-object splits). Ruffle runs every variant, and its "
                 "test-level `known_failure` covers all of them; our trace side grades only one golden "
                 "(`output.txt` if present, else the first variant: `verify_output.py` "
                 "`resolve_expected_filename`). So for these rows our verdict and Ruffle's flag are not the same "
                 "measurement. They are marked *graded on one variant of N* in the rows below. "
                 f"{mvb['we_pass_ruffle_kf']:,} of them are in \"We pass, Ruffle KF\", "
                 f"{mvb['both_pass']:,} both pass, {mvb['rm']:,} `rm`, {mvb['both_fail']:,} both fail, "
                 f"{mvb['ruffle_pass_we_fail']:,} Ruffle passes and we fail.")
        L.append(f"- **Single-variant tests only ({len(sv):,} rows; no `[subtests]` set, or one subtest):** we pass {sv_ours:,} "
                 f"({pct(sv_ours, len(sv))}); {sv_ruffle:,} carry no Ruffle `known_failure` flag; we "
                 f"pass **{svb['we_pass_ruffle_kf']:,}** that Ruffle marks known_failure and fail "
                 f"**{svb['ruffle_pass_we_fail']:,}** that Ruffle passes.")
    if tot["unknown"]:
        L.append(f"- **{tot['unknown']:,}** rows have no Ruffle state yet (their suite has not been re-run since "
                 "the snapshot was added; the next run that downloads it fills them in).")
    L.append("")
    L.append("| Suite | Ruffle commit | Snapshot |")
    L.append("|---|---|---|")
    for s in suites:
        st = (meta[s]["state"] or {}).get("metadata", {})
        com = st.get("ruffle_commit")
        com_md = f"[`{com[:10]}`](https://github.com/ruffle-rs/ruffle/tree/{com})" if com else "?"
        L.append(f"| {s} | {com_md} | {st.get('generated', 'none')[:10]} |")
    L.append("")

    # FP32 cross-tab
    L.append("## FP32 status of the graded golden × our verdict (upstream corpus)")
    L.append("")
    fp_keys = ["fixed", "flash", "flash_windows", "not_flash", "not_flash_we_match", "fp10_variant",
               "untestable", None]
    xt = defaultdict(Counter)
    for c in up:
        xt[c.get("fp32")][c["ours"]] += 1
    L.append("| FP32 | pass | rm | fail | Total |")
    L.append("|---|---|---|---|---|")
    for k in fp_keys:
        c = xt.get(k, Counter())
        n = sum(c.values())
        if not n:
            continue
        L.append(f"| {FP32_LABEL.get(k, 'not checked')} | {c['pass']:,} | {c['rm']:,} | {c['fail']:,} | {n:,} |")
    L.append("")
    flash_rm = sum(1 for c in up if c["ours"] == "rm" and c.get("fp32") in ("flash", "flash_windows", "fixed"))
    L.append(f"{flash_rm:,} `rm` rows are graded against a golden FP32 is known to print, so they fail against "
             "Flash. The sweep checked only the non-passing rows of 2026-11-25 plus a sample of passes, so a "
             "blank FP32 cell is \"not checked\", not \"not Flash\".")
    L.append("")

    # regression
    L.append("## This project's own suite")
    L.append("")
    oc = Counter(c["ours"] for c in own)
    L.append(f"`regression`: {oc['pass']:,} of {len(own):,} pass"
             + (f", {oc['rm']:,} rm" if oc["rm"] else "") + (f", {oc['fail']:,} fail" if oc["fail"] else "")
             + ". These fixtures are not in Ruffle's corpus, so they have no Ruffle column.")
    if oc["fail"] or oc["rm"]:
        for c in own:
            if c["ours"] != "pass":
                L.append(f"- `{c['test']}`: {c['status']}")
    L.append("")

    # per-suite rows
    L.append("## Rows")
    L.append("")
    L.append("Every row except the plain \"both pass\" ones (we pass, Ruffle has no flag, FP32 never checked, one "
             "variant), which are counted above and are every other test in the suite's results file.")
    L.append("")
    for s in suites:
        sel = [c for c in up if c["suite"] == s
               and (c["bucket"] != "both_pass" or c.get("fp32") or c.get("variants"))]
        if not sel:
            continue
        order = {k: i for i, k in enumerate(BUCKET_KEYS)}
        sel.sort(key=lambda c: (order[c["bucket"]], c["test"]))
        L.append(f"<details><summary><b>{s}</b>: {len(sel):,} rows "
                 f"(<a href=\"{meta[s]['results_rel']}/{STEM}.md\">our results</a>)</summary>")
        L.append("")
        L.append("| Test | Ours | Ruffle | FP32 | Bucket |")
        L.append("|---|---|---|---|---|")
        for c in sel:
            ours = c["ours"] if c["ours"] != "fail" else f"fail ({c['status']})"
            if c.get("variants"):
                ours += f"; graded on one variant of {c['variants']} (`{c['graded_variant']}`)"
            rf = {"passes": "passes", "known_failure": "KF", "not_run": "doesn't run",
                  "unknown": "?"}[c["ruffle"]]
            if c.get("ruffle_note"):
                rf += f" ({c['ruffle_note']})"
            fp = FP32_LABEL.get(c.get("fp32"), "")
            head = dict((b[0], b[1]) for b in BUCKETS)[c["bucket"]]
            L.append(f"| `{c['test']}` | {ours} | {rf} | {fp} | {head} |")
        L.append("")
        L.append("</details>")
        L.append("")
    return "\n".join(L) + "\n", {"upstream_total": n_up, "buckets": dict(tot), "ours_pass": ours_pass}


def main():
    rows = load_suites()
    if not rows:
        print(f"No {STEM}.json files found.", file=sys.stderr)
        return 1
    classified = classify(rows)
    md, summary = generate(rows, classified, os.environ.get("RUN_URL", ""))
    RESULTS_DIR.mkdir(parents=True, exist_ok=True)
    OUT_MD.write_text(md, encoding="utf-8")
    print(f"Wrote {OUT_MD}: {summary}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
