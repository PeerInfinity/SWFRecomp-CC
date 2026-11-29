#!/usr/bin/env python3
"""Filter a ruffle test results JSON file by removing ignored tests.

Reads ignored_tests.txt and produces a filtered copy of the input
with ignored tests removed and stats recalculated.

Usage:
    python3 filter_results.py results.json [results_filtered.json]
    python3 filter_results.py results_graphics.json   # → results_graphics_filtered.json

If output path is omitted, the output filename is derived from the input
stem: <stem>.json → <stem>_filtered.json. This keeps per-mode results
(results.json / results_graphics.json) separate
in their corresponding _filtered counterparts.
"""

import json
import sys
from pathlib import Path


class IgnoreSet(set):
    """A set of ignore-list names whose membership test also covers variant
    rows: an entry naming a bare test applies to all its `<test>__<variant>`
    rows (variant grading, SWFRecompDocs/plans/variant-grading.md); an entry
    naming `<test>__<variant>` applies to that row only."""

    def __contains__(self, name):
        if set.__contains__(self, name):
            return True
        if isinstance(name, str) and "__" in name:
            base = name.rsplit("__", 1)[0]
            return bool(base) and set.__contains__(self, base)
        return False

    def __or__(self, other):
        return IgnoreSet(set.__or__(self, other))

    def __ior__(self, other):
        self.update(other)
        return self


def load_ignored_tests(path):
    """Load test names from ignored_tests.txt (# comments, blank lines skipped)."""
    ignored = IgnoreSet()
    if not path.exists():
        return ignored
    for line in path.read_text().splitlines():
        line = line.strip()
        if line and not line.startswith("#"):
            ignored.add(line)
    return ignored


def filter_results(results, ignored):
    """Return a new results dict with ignored tests removed and stats recalculated.

    `ruffle_matched` tests (those where our diffs against Flash's output.txt
    are a subset of Ruffle's diffs against the same file) count as pass in
    the filtered `effective_pass` / `effective_pass_rate` totals. The raw
    `pass` / `pass_rate` only count exact Flash matches, so the two views
    are both visible.
    """
    filtered_tests = [t for t in results.get("tests", []) if t["test"] not in ignored]

    pass_count = sum(1 for t in filtered_tests if t["status"] == "pass")
    ruffle_matched_count = sum(1 for t in filtered_tests if t["status"] == "ruffle_matched")
    total = len(filtered_tests)
    effective_pass = pass_count + ruffle_matched_count

    # Recalculate breakdown (pass and ruffle_matched both count as "not a failure")
    breakdown = {}
    for t in filtered_tests:
        s = t["status"]
        if s not in ("pass", "ruffle_matched"):
            breakdown[s] = breakdown.get(s, 0) + 1
    if ruffle_matched_count:
        breakdown["ruffle_matched"] = ruffle_matched_count

    # Count how many tests were actually ignored (present in both the ignore list and results)
    ignored_count = sum(1 for t in results.get("tests", []) if t["test"] in ignored)

    filtered = {
        "metadata": {
            **results.get("metadata", {}),
            "ignored_count": ignored_count,
            "filtered": True,
        },
        "total": total,
        "pass": pass_count,
        "ruffle_matched": ruffle_matched_count,
        "fail": total - effective_pass,
        "pass_rate": round(100 * pass_count / total, 1) if total else 0,
        "effective_pass": effective_pass,
        "effective_pass_rate": round(100 * effective_pass / total, 1) if total else 0,
        "breakdown": {k: v for k, v in breakdown.items() if v},
        "tests": filtered_tests,
    }
    return filtered


def main():
    if len(sys.argv) < 2:
        print(f"Usage: {sys.argv[0]} results.json [results_filtered.json]")
        sys.exit(1)

    input_path = Path(sys.argv[1])
    if len(sys.argv) >= 3:
        output_path = Path(sys.argv[2])
    else:
        # Derive output from input stem so each mode's results filter to
        # a matching _filtered.json. e.g.
        #   results.json          → results_filtered.json
        #   results_graphics.json → results_graphics_filtered.json
        output_path = input_path.parent / f"{input_path.stem}_filtered.json"

    # Load global ignore list (ruffle-tests/ignored_tests.txt)
    global_ignore_path = Path(__file__).parent / "ignored_tests.txt"

    # Also load per-suite ignore list if it exists.
    # Results live at e.g. .../from_gnash/actionscript.all/_results/results.json
    # Suite ignore list lives at .../from_gnash/actionscript.all/ignored_tests.txt
    # (i.e., the parent of the _results/ directory)
    suite_ignore_path = input_path.parent.parent / "ignored_tests.txt"

    with open(input_path) as f:
        results = json.load(f)

    # The root list is AVM1-authored (its dispositions cite avm1 test dirs),
    # and entries are bare names, so applying it to every suite silently
    # ignored same-named rows elsewhere (avm2/date, a pass, was hidden by the
    # AVM1 `date` entry). Other suites use their own per-suite list.
    ignored = IgnoreSet()
    if input_path.parent.parent.name == "avm1":
        ignored = load_ignored_tests(global_ignore_path)
    ignored |= load_ignored_tests(suite_ignore_path)

    filtered = filter_results(results, ignored)

    with open(output_path, "w") as f:
        json.dump(filtered, f, indent=2)

    orig_total = results["total"]
    orig_pass = results["pass"]
    orig_ruffle = results.get("ruffle_matched", 0)
    print(f"Original:  {orig_pass}/{orig_total} ({results['pass_rate']}%)"
          + (f" [+{orig_ruffle} ruffle_matched]" if orig_ruffle else ""))
    print(f"Ignored:   {filtered['metadata']['ignored_count']} tests removed")
    if filtered.get("ruffle_matched"):
        print(f"Filtered:  {filtered['pass']}/{filtered['total']}"
              f" ({filtered['pass_rate']}%) raw,"
              f" {filtered['effective_pass']}/{filtered['total']}"
              f" ({filtered['effective_pass_rate']}%) effective")
    else:
        print(f"Filtered:  {filtered['pass']}/{filtered['total']} ({filtered['pass_rate']}%)")
    print(f"Written to {output_path}")


if __name__ == "__main__":
    main()
