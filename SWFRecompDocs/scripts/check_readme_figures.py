#!/usr/bin/env python3
"""Check the README's headline figures against the CI results table.

Usage: python3 SWFRecompDocs/scripts/check_readme_figures.py [README.md] [RUFFLE_RESULTS_GRAPHICS.md]

The README's "Headline results" section copies a few figures from
ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md, which CI rewrites on every run. This script fails (exit 1) when they
no longer agree:
  - row counts must match exactly: "**N graded trace rows**" (upstream), "adds **N** rows" (regression),
    "totals **N** rows" (all), "Upstream corpus (N rows)" (table header), "P of its N rows pass" (regression);
  - the shares in the table ("about N%") must be within one percentage point of the upstream Pass / ruffle_matched /
    Fail rates.
Run it after a CI publish and before committing an edit to that README section. Added for the D5 docs slice
(2026-12-02) after the headline table drifted 2.5 points from the results table.
"""
import re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
readme = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "README.md"
table = Path(sys.argv[2]) if len(sys.argv) > 2 else ROOT / "ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md"

def num(s):
    return int(s.replace(",", "").replace("*", ""))

# --- the results table: the bold "Upstream corpus" and "regression" rows -------------------------------------
live = {}
for line in table.read_text().splitlines():
    cells = [c.strip() for c in line.strip().strip("|").split("|")]
    if len(cells) < 5:
        continue
    if cells[0].startswith("**Upstream corpus**"):
        live["up_pass"], live["up_rm"], live["up_fail"], live["up_total"] = (num(c) for c in cells[1:5])
    elif cells[0] == "regression" and "reg_total" not in live:  # later tables list the suite too
        live["reg_pass"], _, _, live["reg_total"] = (num(c) for c in cells[1:5])
missing = {"up_total", "reg_total"} - live.keys()
if missing:
    sys.exit(f"could not read {sorted(missing)} from {table}")
live["all_total"] = live["up_total"] + live["reg_total"]
meta = re.search(r"\*\*Commit:\*\* `(\w+)`.*?\*\*Date:\*\* ([^\n]+)", table.read_text(), re.S)
print(f"results table: {table.relative_to(ROOT) if table.is_relative_to(ROOT) else table}"
      + (f" (commit {meta.group(1)}, {meta.group(2).strip()})" if meta else ""))

# --- the README ------------------------------------------------------------------------------------------------
text = readme.read_text()
checks = [  # (label, regex, live value)
    ("upstream rows", r"\*\*([\d,]+) graded trace\s+rows\*\*", live["up_total"]),
    ("regression rows", r"adds\s+\*\*([\d,]+)\*\*\s+rows", live["reg_total"]),
    ("all rows", r"totals\s+\*\*([\d,]+)\*\*\s+rows", live["all_total"]),
    ("table header rows", r"\| Upstream corpus \(([\d,]+) rows\)", live["up_total"]),
    ("regression passing", r"([\d,]+) of its [\d,]+ rows pass", live["reg_pass"]),
    ("regression total (sentence)", r"[\d,]+ of its ([\d,]+) rows pass", live["reg_total"]),
]
shares = [  # (label, regex on the table row, live percentage)
    ("Pass share", r"\|\s*Pass:[^|]*\|\s*about (\d+(?:\.\d+)?)%", 100 * live["up_pass"] / live["up_total"]),
    ("ruffle_matched share", r"\|\s*`ruffle_matched`[^|]*\|\s*about (\d+(?:\.\d+)?)%",
     100 * live["up_rm"] / live["up_total"]),
    ("Failing share", r"\|\s*Failing\s*\|\s*about (\d+(?:\.\d+)?)%", 100 * live["up_fail"] / live["up_total"]),
]
bad = 0
for label, rx, want in checks:
    m = re.search(rx, text)
    if not m:
        print(f"BAD {label}: phrase not found in {readme.name} (pattern {rx!r})"); bad += 1; continue
    got = num(m.group(1))
    ok = got == want
    bad += not ok
    print(f"{'OK ' if ok else 'BAD'} {label}: README {got:,}, table {want:,}")
for label, rx, want in shares:
    m = re.search(rx, text)
    if not m:
        print(f"BAD {label}: phrase not found in {readme.name} (pattern {rx!r})"); bad += 1; continue
    got = float(m.group(1))
    ok = abs(got - want) <= 1.0
    bad += not ok
    print(f"{'OK ' if ok else 'BAD'} {label}: README about {got:g}%, table {want:.1f}%")
print(f"--- {len(checks) + len(shares)} figures checked, {bad} disagree")
sys.exit(1 if bad else 0)
