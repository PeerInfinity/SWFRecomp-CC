#!/usr/bin/env python3
"""Snapshot Ruffle's own per-test state from the downloaded corpus.

For every upstream suite this CI run downloaded (download_tests.sh stamped its
category dir with ruffle_commit.txt), write `<suite>/_results/ruffle_state.json` under OUT_ROOT
recording, per test directory, what Ruffle's own `test.toml` says:

  * `toml`           — the dir has a test.toml. Ruffle's runner discovers tests
                       by test.toml (tests/tests/regression_tests.rs), so a
                       dir without one is not run by Ruffle at all.
  * `known_failure`  — the top-level flag, as Ruffle's KnownFailure enum reads
                       it: "trace" (`= true`), "no_ruffle_check"
                       (`.ruffle_check = false`), "panic" (`.panic = "..."`),
                       or null.
  * `ignore`         — `ignore = true` (Ruffle skips the test).
  * `image_known_failure` — names of `[image_comparisons.X]` tables with
                       `known_failure = true`.
  * `subtests`       — {name: {"output_path", "version", "known_failure"}}.
  * `required_features` — e.g. ["lzma"].
  * `output_txt`     — output.txt exists, so verify_output grades it rather
                       than the highest-version subtest's output_path.
  * `flash_fixed`    — files whose golden `ruffle-tests/apply_flash_fixes.py`
                       replaced with an FP32 capture on this run (a
                       `<file>.upstream` sits next to it).
  * `parse_error`    — tomllib could not read the file (Ruffle's toml crate
                       accepts TOML 1.1 multi-line inline tables; Python 3.12's
                       tomllib does not). The flags above then come from a
                       line scan.

Called by scripts/ci/publish_results.sh BEFORE the branch switch, with
OUT_ROOT = the /tmp backup root, so each file rides onto the results branch
with this run's JSONs. A suite this run did not download gets NO file, and the
branch keeps the snapshot from the run that last tested it — the same
conditional rule as image_results_graphics.json. That is the point of writing
the snapshot here instead of from whatever stale copy the master checkout holds.

`regression` (this project's own suite) and nested results dirs (already
covered by their parent, see generate_results_index.py's `nested_in`) are
skipped.

Usage: snapshot_ruffle_state.py OUT_ROOT [--swfs ruffle-tests/tests/swfs]
"""

import argparse
import json
import os
import re
import sys
import tomllib
from datetime import datetime, timezone
from pathlib import Path

OWN_SUITES = {"regression"}


def kf_kind(value):
    if value is True:
        return "trace"
    if isinstance(value, dict):
        if "panic" in value:
            return "panic"
        if value.get("ruffle_check") is False:
            return "no_ruffle_check"
        return "trace"
    return None


SECTION_RE = re.compile(r"^\s*\[+\s*([^\]]+?)\s*\]+")
KF_RE = re.compile(r"^\s*known_failure\s*=\s*(.+)$")


def line_scan(text):
    """Fallback for TOML tomllib rejects: track [section] headers and read
    known_failure / ignore lines. Only the flags we report are recovered."""
    data = {"image_comparisons": {}, "subtests": {}}
    section = ""
    for raw in text.splitlines():
        line = raw.split("#", 1)[0].rstrip()
        m = SECTION_RE.match(line)
        if m:
            section = m.group(1).strip()
            continue
        m = KF_RE.match(line)
        if m:
            v = m.group(1).strip()
            val = True if v == "true" else ({"panic": v} if "panic" in v else
                                            ({"ruffle_check": False} if "ruffle_check" in v else
                                             (False if v == "false" else True)))
            if section == "":
                data["known_failure"] = val
            elif section.startswith("image_comparisons."):
                data["image_comparisons"].setdefault(section.split(".", 1)[1], {})["known_failure"] = val
            elif section.startswith("subtests."):
                data["subtests"].setdefault(section.split(".", 1)[1], {})["known_failure"] = val
        elif section == "" and re.match(r"^\s*ignore\s*=\s*true", line):
            data["ignore"] = True
    return data


def subtest_version(sub):
    po = sub.get("player_options")
    v = po.get("version") if isinstance(po, dict) else None
    if v is None:
        v = sub.get("player_options.version")
    return int(v) if isinstance(v, (int, float)) else None


def test_entry(test_dir):
    entry = {}
    toml_path = test_dir / "test.toml"
    if toml_path.is_file():
        entry["toml"] = True
        text = toml_path.read_text(encoding="utf-8", errors="replace")
        try:
            data = tomllib.loads(text)
        except Exception:
            data = line_scan(text)
            entry["parse_error"] = True
        entry["known_failure"] = kf_kind(data.get("known_failure"))
        if data.get("ignore") is True:
            entry["ignore"] = True
        imgs = [k for k, v in (data.get("image_comparisons") or {}).items()
                if isinstance(v, dict) and v.get("known_failure")]
        if imgs:
            entry["image_known_failure"] = sorted(imgs)
        subs = {}
        for name, sub in (data.get("subtests") or {}).items():
            if isinstance(sub, dict):
                subs[name] = {"output_path": sub.get("output_path"),
                              "version": subtest_version(sub),
                              "known_failure": kf_kind(sub.get("known_failure"))}
        if subs:
            entry["subtests"] = subs
        rf = data.get("required_features")
        if rf:
            entry["required_features"] = sorted(rf) if isinstance(rf, list) else sorted(rf.keys()) \
                if isinstance(rf, dict) else [str(rf)]
    else:
        entry["toml"] = False
    if (test_dir / "output.txt").is_file():
        entry["output_txt"] = True  # graded instead of any subtest output
    fixed = sorted(p.name[: -len(".upstream")] for p in test_dir.glob("*.upstream"))
    if fixed:
        entry["flash_fixed"] = fixed
    return entry


def find_suites(swfs):
    # A suite is a dir whose _results/ holds a results JSON (the same set
    # generate_results_index.py tabulates). A bare _results/ dir (the swfs
    # root, from_gnash/) is not a suite and must not swallow its children.
    dirs = sorted({str(p.parent.parent.relative_to(swfs))
                   for stem in ("results_graphics.json", "results.json")
                   for p in swfs.glob(f"**/_results/{stem}")})
    names = set(dirs)
    out = []
    for d in dirs:
        parts = d.split("/")
        if d == "." or parts[0].startswith("_") or parts[0] in OWN_SUITES:
            continue
        if any("/".join(parts[:i]) in names for i in range(1, len(parts))):
            continue  # nested: its tests are in the parent's results file
        out.append(d)
    return out


def snapshot_suite(swfs, suite):
    root = swfs / suite
    tests = {}
    for marker in root.rglob("*"):
        if marker.name not in ("test.toml", "test.swf") or not marker.is_file():
            continue
        tdir = marker.parent
        rel = tdir.relative_to(root)
        if any(part.startswith("_") or part.startswith("Recompiled") for part in rel.parts):
            continue
        key = str(rel)
        if key not in tests:
            tests[key] = test_entry(tdir)
    return tests


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out_root")
    ap.add_argument("--swfs", default="ruffle-tests/tests/swfs")
    ap.add_argument("--allow-unstamped", action="store_true",
                    help="snapshot suites with no ruffle_commit.txt (local testing only)")
    args = ap.parse_args()
    swfs = Path(args.swfs)
    stamp = datetime.now(timezone.utc).isoformat()
    for suite in find_suites(swfs):
        # "Downloaded this run" = download_tests.sh stamped the CATEGORY
        # (from_gnash, not from_gnash/actionscript.all) with ruffle_commit.txt.
        # The stamp is gitignored, so the master checkout never has one. Test
        # files are no proof: avm1/external_interface/test.toml is git-tracked,
        # and would make an un-downloaded avm1 look present on a
        # categories=avm2 run, overwriting the branch's full snapshot with one row.
        commit, stamped = None, False
        parts = suite.split("/")
        for i in range(len(parts), 0, -1):
            cfile = swfs.joinpath(*parts[:i]) / "ruffle_commit.txt"
            if cfile.is_file():
                commit, stamped = cfile.read_text().strip() or None, True
                break
        if not stamped and not args.allow_unstamped:
            print(f"  {suite}: not downloaded this run (no ruffle_commit.txt), no snapshot")
            continue
        tests = snapshot_suite(swfs, suite)
        out_dir = Path(args.out_root) / swfs / suite / "_results"
        out_dir.mkdir(parents=True, exist_ok=True)
        doc = {"metadata": {"generated": stamp, "suite": suite, "ruffle_commit": commit,
                            "tests": len(tests)},
               "tests": dict(sorted(tests.items()))}
        (out_dir / "ruffle_state.json").write_text(json.dumps(doc, indent=0, sort_keys=False) + "\n")
        kf = sum(1 for e in tests.values() if e.get("known_failure"))
        print(f"  {suite}: {len(tests)} test dirs, {kf} known_failure, ruffle {commit or '?'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
