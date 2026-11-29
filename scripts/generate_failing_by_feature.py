#!/usr/bin/env python3
"""
Generate FAILING_TESTS_BY_FEATURE.md and its filtered variant from a suite's
results.json, either using a hand-written feature_categories.json or by
auto-categorizing tests by `ClassName-vN` prefix.

Usage:
  python3 scripts/generate_failing_by_feature.py                      # default: avm1
  python3 scripts/generate_failing_by_feature.py --suite=avm1
  python3 scripts/generate_failing_by_feature.py --suite=gnash/actionscript.all
  python3 scripts/generate_failing_by_feature.py --suite=from_avmplus

Auto-categorization modes (`auto_categorize` in the suite config):
  False      hand-written feature_categories.json
  "prefix"   (Gnash) strip the `-v<N>` SWF-version suffix and group by the
             remaining prefix — one category per class.
  "path2"    (from_avmplus) group by the first two path components of the
             nested test name, e.g. `ecma3/String`, `e4x/XMLList`,
             `as3/Types`. Tests with a single component (`mops/li8`) group
             under that component alone.
"""

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

BASE_DIR = Path(__file__).parent.parent
RUFFLE_DIR = BASE_DIR / "ruffle-tests"

NEAR_PASSING_THRESHOLD = 60.0  # percent

# Per-suite configuration. Paths are relative to RUFFLE_DIR.
# `rel_prefix` is the markdown-relative path used when emitting investigation
# doc links — it should be the repo-relative path to the investigation dir.
SUITES: dict[str, dict] = {
    "avm1": {
        "investigation_rel": "tests/swfs/avm1/_investigation",
        "results_rel": "tests/swfs/avm1/_results/results.json",
        "results_filtered_rel": "tests/swfs/avm1/_results/results_filtered.json",
        "ignored_rel": "ignored_tests.txt",
        "rel_prefix": "ruffle-tests/tests/swfs/avm1/_investigation",
        "auto_categorize": False,
    },
    "gnash/actionscript.all": {
        "investigation_rel": "tests/swfs/from_gnash/_investigation",
        "results_rel": "tests/swfs/from_gnash/actionscript.all/_results/results.json",
        "results_filtered_rel": "tests/swfs/from_gnash/actionscript.all/_results/results_filtered.json",
        "ignored_rel": "tests/swfs/from_gnash/actionscript.all/ignored_tests.txt",
        "rel_prefix": "ruffle-tests/tests/swfs/from_gnash/_investigation",
        "auto_categorize": "prefix",
    },
    # Adobe Tamarin/avmplus acceptance suite: nested paths, AVM2-only, and
    # the corpus's language/builtin coverage instrument. Graded against the
    # graphics-mode baseline (the per-change CI mode).
    "from_avmplus": {
        "investigation_rel": "tests/swfs/from_avmplus/_investigation",
        "results_rel": "tests/swfs/from_avmplus/_results/results_graphics.json",
        "results_filtered_rel": "tests/swfs/from_avmplus/_results/results_graphics_filtered.json",
        "ignored_rel": "tests/swfs/from_avmplus/ignored_tests.txt",
        "rel_prefix": "ruffle-tests/tests/swfs/from_avmplus/_investigation",
        "auto_categorize": "path2",
        "tests_dir_rel": "tests/swfs/from_avmplus",
    },
}

# Statuses that count as "we are doing as well as required". `ruffle_matched`
# is a test Ruffle itself marks known_failure where our diff is a subset of
# Ruffle's — it is not a gap to close, so it must not inflate the failing
# counts this document ranks features by.
EFFECTIVE_PASS_STATUSES = {"pass", "ruffle_matched"}

# Module-level paths — set by main() from the chosen suite config.
SUITE_NAME: str = ""
INVESTIGATION_DIR: Path = Path()
CATEGORIES_PATH: Path = Path()
RESULTS_PATH: Path = Path()
RESULTS_FILTERED_PATH: Path = Path()
IGNORED_TESTS_PATH: Path = Path()
INVESTIGATION_REL_PREFIX: str = ""
AUTO_CATEGORIZE: str | bool = False
TESTS_DIR: Path | None = None


# ---------------------------------------------------------------------------
# Data loading
# ---------------------------------------------------------------------------

def load_categories() -> dict:
    with open(CATEGORIES_PATH) as f:
        return json.load(f)


def load_results(path: Path) -> dict:
    with open(path) as f:
        return json.load(f)


def load_ignored_tests() -> set[str]:
    # IgnoreSet: a bare-test entry also covers its `<test>__<variant>` rows.
    sys.path.insert(0, str(RUFFLE_DIR))
    from filter_results import IgnoreSet
    if not IGNORED_TESTS_PATH.exists():
        return IgnoreSet()
    ignored = IgnoreSet()
    with open(IGNORED_TESTS_PATH) as f:
        for line in f:
            line = line.strip()
            if line and not line.startswith("#"):
                ignored.add(line)
    return ignored


def build_test_lookup(data: dict) -> dict[str, dict]:
    """Map test name -> test result dict."""
    return {t["test"]: t for t in data["tests"]}


_EXCLUDED_DOCS = {
    "CURRENT_STATUS.md",
    "FAILING_TESTS_BY_FEATURE_FILTERED.md",
    "FAILING_TESTS_BY_FEATURE.md",
    "SESSION_START_GUIDE.md",
}
_TESTS_RE = re.compile(r'<!--\s*TESTS:\s*(.+?)\s*-->')


def build_investigation_index() -> dict[str, list[tuple[str, str]]]:
    """Scan investigation docs for <!-- TESTS: ... --> comments.

    Returns a mapping: test_name -> list of (doc_display_name, relative_path).
    """
    test_to_docs: dict[str, list[tuple[str, str]]] = {}

    if not INVESTIGATION_DIR.is_dir():
        return test_to_docs

    candidates: list[tuple[str, str, Path]] = []

    for p in INVESTIGATION_DIR.glob("*.md"):
        if p.name in _EXCLUDED_DOCS:
            continue
        rel = f"{INVESTIGATION_REL_PREFIX}/{p.name}"
        candidates.append((p.name, rel, p))

    for sub in ("complete", "incomplete", "blocked", "stale"):
        sub_dir = INVESTIGATION_DIR / sub
        if sub_dir.is_dir():
            for p in sub_dir.glob("*.md"):
                rel = f"{INVESTIGATION_REL_PREFIX}/{sub}/{p.name}"
                candidates.append((p.name, rel, p))

    for display_name, rel_path, abs_path in candidates:
        with open(abs_path) as f:
            content = f.read()
        m = _TESTS_RE.search(content)
        if not m:
            continue
        test_names = [t.strip() for t in m.group(1).split(",") if t.strip()]
        for test_name in test_names:
            if test_name not in test_to_docs:
                test_to_docs[test_name] = []
            test_to_docs[test_name].append((display_name, rel_path))

    return test_to_docs


_VERSION_SUFFIX_RE = re.compile(r"^(.*)-v(\d+)$")


def auto_categorize_by_prefix(results: dict) -> dict:
    """Synthesize a feature_categories dict by stripping `-v<N>` suffixes.

    Each resulting category is one class (e.g., Number, delete, with),
    containing all of its versioned tests. Categories are sorted by failing
    count descending, then alphabetically.
    """
    groups: dict[str, list[str]] = {}
    status_by_name: dict[str, str] = {}
    for t in results["tests"]:
        name = t["test"]
        status_by_name[name] = t["status"]
        m = _VERSION_SUFFIX_RE.match(name)
        prefix = m.group(1) if m else name
        groups.setdefault(prefix, []).append(name)

    def failing_count(tests: list[str]) -> int:
        return sum(1 for n in tests
                   if status_by_name.get(n) not in EFFECTIVE_PASS_STATUSES)

    items = sorted(
        groups.items(),
        key=lambda kv: (-failing_count(kv[1]), kv[0].lower()),
    )

    categories = []
    for prefix, tests in items:
        categories.append({
            "name": prefix,
            "tests": sorted(tests),
            "description": f"Tests named `{prefix}-v<N>` — one per SWF version.",
        })
    return {
        "categories": categories,
        "near_passing_notes": {},
        "crash_notes": {},
    }


def auto_categorize_by_path(results: dict) -> dict:
    """Synthesize feature categories from the first two path components.

    from_avmplus test names are nested paths (`ecma3/String/substr`,
    `e4x/XMLList/e13_5_4_2`, `mops/li8`). The first two components are
    already the feature axis Tamarin organized the suite along — area plus
    builtin/class — so no hand-written mapping is needed.
    """
    groups: dict[str, list[str]] = {}
    status_by_name: dict[str, str] = {}
    for t in results["tests"]:
        name = t["test"]
        status_by_name[name] = t["status"]
        parts = name.split("/")
        key = "/".join(parts[:2]) if len(parts) > 1 else parts[0]
        groups.setdefault(key, []).append(name)

    def failing_count(tests: list[str]) -> int:
        return sum(
            1 for n in tests
            if status_by_name.get(n) not in EFFECTIVE_PASS_STATUSES
        )

    items = sorted(
        groups.items(),
        key=lambda kv: (-failing_count(kv[1]), kv[0].lower()),
    )

    categories = []
    for prefix, tests in items:
        categories.append({
            "name": prefix,
            "tests": sorted(tests),
            "description": f"Tamarin acceptance tests under `{prefix}/`.",
        })
    return {
        "categories": categories,
        "near_passing_notes": {},
        "crash_notes": {},
    }


def load_known_failures() -> set[str]:
    """Test names whose test.toml sets `known_failure = true`.

    These are tests Ruffle itself fails; they cap what a feature arc can
    realistically unlock, so the docs annotate them rather than silently
    counting them as our gaps.
    """
    if TESTS_DIR is None or not TESTS_DIR.is_dir():
        return set()
    try:
        import tomllib
    except ImportError:  # pragma: no cover - py<3.11
        return set()
    kf = set()
    for toml_path in TESTS_DIR.rglob("test.toml"):
        try:
            with open(toml_path, "rb") as f:
                data = tomllib.load(f)
        except Exception:
            continue
        if data.get("known_failure"):
            kf.add(str(toml_path.parent.relative_to(TESTS_DIR)))
    return kf


def get_git_sha() -> str:
    try:
        return subprocess.check_output(
            ["git", "rev-parse", "HEAD"], cwd=BASE_DIR, text=True
        ).strip()[:10]
    except Exception:
        return "unknown"


# ---------------------------------------------------------------------------
# Helpers
# ---------------------------------------------------------------------------

def match_rate(test: dict) -> float | None:
    """Calculate line match rate for a test. Returns None if no line data."""
    lines = test.get("lines")
    if not lines:
        return None
    total = max(lines["actual_lines"], lines["expected_lines"])
    if total == 0:
        return 100.0
    return lines["matching_lines"] / total * 100


def match_rate_str(test: dict) -> str:
    """Format match rate as 'matching/total (pct%)'."""
    lines = test.get("lines")
    if not lines:
        return "N/A"
    matching = lines["matching_lines"]
    total = max(lines["actual_lines"], lines["expected_lines"])
    if total == 0:
        return "0/0"
    pct = matching / total * 100
    return f"{matching}/{total} ({pct:.0f}%)"


def is_effective_pass(test: dict | None) -> bool:
    return bool(test) and test.get("status") in EFFECTIVE_PASS_STATUSES


KNOWN_FAILURES: set[str] = set()


def test_annotation(test_name: str, lookup: dict[str, dict]) -> str:
    """Return inline annotation like (PASS), (SEGFAULT), (TIMEOUT), or empty."""
    t = lookup.get(test_name)
    if not t:
        return " (NOT IN RESULTS)"
    kf = " (KNOWN_FAILURE)" if test_name in KNOWN_FAILURES else ""
    status = t["status"]
    if status == "pass":
        return " (PASS)" + kf
    elif status == "ruffle_matched":
        return " (RUFFLE_MATCHED)"
    elif status in ("segfault", "runtime_segfault"):
        return " (SEGFAULT)" + kf
    elif status == "timeout":
        return " (TIMEOUT)" + kf
    return kf


def format_test_list(tests: list[str], lookup: dict[str, dict]) -> str:
    """Format a test list with inline annotations."""
    parts = []
    for t in sorted(tests):
        ann = test_annotation(t, lookup)
        parts.append(f"{t}{ann}")
    return ", ".join(parts)


def count_by_status(tests: list[str], lookup: dict[str, dict]) -> tuple[int, int, int]:
    """Return (passing, failing, total) counts."""
    passing = sum(1 for t in tests if is_effective_pass(lookup.get(t)))
    total = len(tests)
    return passing, total - passing, total


# ---------------------------------------------------------------------------
# Section generators
# ---------------------------------------------------------------------------

def generate_header(data: dict, filtered: bool, ignored_count: int) -> str:
    md = []
    if filtered:
        md.append("# Failing Ruffle Tests by Feature Category (Filtered)")
    else:
        md.append("# Failing Ruffle Tests by Feature Category")
    md.append("")
    md.append("<!-- Auto-generated by scripts/generate_failing_by_feature.py -->")
    if AUTO_CATEGORIZE:
        md.append(f"<!-- Do not edit manually — regenerate with `scripts/generate_failing_by_feature.py --suite={SUITE_NAME}` -->")
    else:
        md.append("<!-- Do not edit manually — edit feature_categories.json instead -->")
    md.append("")

    meta = data.get("metadata", {})
    sha = meta.get("git_sha", get_git_sha())
    if sha:
        sha = sha[:10]

    total = data["total"]
    # Prefer the effective figures (pass + ruffle_matched) when the results
    # file carries them — that is the number the gap ranking is based on.
    passing = data.get("effective_pass", data["pass"])
    failing = total - passing
    rate = data.get("effective_pass_rate", data["pass_rate"])
    breakdown = data.get("breakdown", {})
    rm = data.get("ruffle_matched", 0)

    md.append(f"- **Total tests**: {total}")
    if rm:
        md.append(f"- **Passing (effective)**: {passing} ({rate}%) "
                  f"— {data['pass']} pass + {rm} ruffle_matched")
    else:
        md.append(f"- **Passing**: {passing} ({rate}%)")

    # Build breakdown string
    bd_parts = []
    for cat in sorted(breakdown.keys()):
        count = breakdown[cat]
        label = cat.replace("_", " ")
        bd_parts.append(f"{count} {label}")
    bd_str = ", ".join(bd_parts) if bd_parts else str(failing)
    md.append(f"- **Failing**: {failing} ({bd_str})")

    if sha:
        md.append(f"- **Based on**: CI run at commit `{sha}`")
    md.append("")

    if filtered:
        md.append(f"This is a filtered version with {ignored_count} ignored tests removed. "
                   f"See the suite's `ignored_tests.txt` and ACCEPTED_DIFFS / "
                   f"RUFFLE_VS_FLASH_DIFFERENCES docs for the rationale.")
        md.append("")

    md.append("Tests are sorted by category (ordered by priority). "
              "Within each category, tests are listed alphabetically.")
    md.append("")
    return "\n".join(md)


def generate_category_section(
    cat: dict,
    priority: int,
    lookup: dict[str, dict],
    ignored: set[str],
    filtered: bool,
    test_to_docs: dict[str, list[tuple[str, str]]],
) -> str | None:
    """Generate one ## Feature: section. Returns None if category has no failing tests."""
    tests = cat["tests"]
    if filtered:
        tests = [t for t in tests if t not in ignored]
    if not tests:
        return None

    # Only include failing tests
    failing_tests = [t for t in tests if not is_effective_pass(lookup.get(t))]
    if not failing_tests:
        return None

    passing, failing, total = count_by_status(tests, lookup)

    md = []
    md.append(f"## {priority}. {cat['name']} ({failing} failing / {total} total)")
    md.append("")
    md.append(f"Failing tests: {format_test_list(failing_tests, lookup)}")
    md.append("")

    if cat.get("description"):
        md.append(f"Description: {cat['description']}")
        md.append("")

    sub_cats = cat.get("sub_categories", [])
    if sub_cats:
        has_subcats = False
        subcat_lines = []
        for sc in sub_cats:
            sc_tests = sc.get("tests", [])
            if filtered:
                sc_tests = [t for t in sc_tests if t not in ignored]

            if sc.get("remainder"):
                # Remainder = all tests not in other sub-categories
                explicit_tests = set()
                for other_sc in sub_cats:
                    if not other_sc.get("remainder"):
                        for t in other_sc.get("tests", []):
                            explicit_tests.add(t)
                sc_tests = [t for t in tests if t not in explicit_tests]

            # Only include failing tests in sub-category counts
            sc_failing = [t for t in sc_tests if not is_effective_pass(lookup.get(t))]
            if not sc_failing:
                continue

            has_subcats = True
            sc_count = len(sc_failing)
            note = f" -- {sc['note']}" if sc.get("note") else ""
            subcat_lines.append(f"- **{sc['name']}**: {sc_count} failing{note}")

        if has_subcats:
            md.append("Sub-categories:")
            md.extend(subcat_lines)
            md.append("")

    # Collect related investigation docs for failing tests in this category
    seen_docs: dict[str, str] = {}  # rel_path -> display_name (dedup)
    for t in failing_tests:
        for doc_name, doc_path in test_to_docs.get(t, []):
            if doc_path not in seen_docs:
                seen_docs[doc_path] = doc_name
    if seen_docs:
        links = [f"[{name}]({path})" for path, name in sorted(seen_docs.items(), key=lambda x: x[1].lower())]
        md.append(f"Investigation docs: {', '.join(links)}")
        md.append("")

    md.append("---")
    md.append("")
    return "\n".join(md)


def generate_near_passing(
    lookup: dict[str, dict],
    notes: dict[str, str],
    ignored: set[str],
    filtered: bool,
) -> str:
    """Generate 'Likely Fixable' section for tests >THRESHOLD match rate."""
    md = []
    md.append("## Likely Fixable with Bug Fixes to Existing Features")
    md.append("")
    md.append(f"These tests are >{NEAR_PASSING_THRESHOLD:.0f}% passing and likely need "
              f"bug fixes rather than new features:")
    md.append("")

    candidates = []
    for name, t in lookup.items():
        if filtered and name in ignored:
            continue
        if t["status"] != "output_mismatch":
            continue
        rate = match_rate(t)
        if rate is not None and rate >= NEAR_PASSING_THRESHOLD:
            note = notes.get(name, "")
            candidates.append((name, t, rate, note))

    candidates.sort(key=lambda x: -x[2])

    if not candidates:
        md.append("No tests above threshold.")
        md.append("")
        return "\n".join(md)

    md.append("| Test | Match Rate | Likely Issue |")
    md.append("|------|-----------|-------------|")

    for name, t, rate, note in candidates:
        rate_str = match_rate_str(t)
        md.append(f"| {name} | {rate_str} | {note} |")

    md.append("")
    return "\n".join(md)


def generate_error_signatures(
    lookup: dict[str, dict],
    ignored: set[str],
    filtered: bool,
) -> str:
    """Group failing tests by the uncaught VM error that truncated them.

    `error_signature` is recorded by verify_output.py from the runtime's
    stderr. For the avmplus driver a single uncaught error at script-init
    time (it builds its whole testcase array eagerly) suppresses ALL trace
    output, so one missing builtin can blank hundreds of tests. Grouping by
    the message turns that into a ranked list of missing builtins.

    Returns "" when no result carries a signature (baselines predating the
    instrumentation).
    """
    groups: dict[str, list[str]] = {}
    for name, t in lookup.items():
        if filtered and name in ignored:
            continue
        if is_effective_pass(t):
            continue
        sig = t.get("error_signature")
        if not sig:
            continue
        groups.setdefault(sig, []).append(name)

    if not groups:
        return ""

    md = []
    total = sum(len(v) for v in groups.values())
    md.append(f"## Failing Tests by Uncaught Error ({total} tests, "
              f"{len(groups)} distinct errors)")
    md.append("")
    md.append("An uncaught error aborts the whole script, so these tests lose "
              "*all* remaining output — the error is the root cause, not the "
              "symptom. Ranked by how many tests one fix would unblock.")
    md.append("")
    md.append("| Tests | Uncaught error | Example |")
    md.append("|-------|----------------|---------|")
    for sig, tests in sorted(groups.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        example = sorted(tests)[0]
        md.append(f"| {len(tests)} | `{sig}` | {example} |")
    md.append("")
    return "\n".join(md)


def generate_crashes_timeouts(
    lookup: dict[str, dict],
    notes: dict[str, str],
    ignored: set[str],
    filtered: bool,
) -> str:
    """Generate 'Crashes and Timeouts' section."""
    md = []

    crash_tests = []
    for name, t in sorted(lookup.items()):
        if filtered and name in ignored:
            continue
        status = t["status"]
        if status in ("segfault", "runtime_segfault"):
            note = notes.get(name, "")
            crash_tests.append((name, "segfault", note))
        elif status == "timeout":
            note = notes.get(name, "")
            crash_tests.append((name, "timeout", note))

    md.append(f"## Crashes and Timeouts ({len(crash_tests)} tests)")
    md.append("")

    if not crash_tests:
        md.append("None.")
        md.append("")
        return "\n".join(md)

    md.append("| Test | Status | Likely Cause |")
    md.append("|------|--------|-------------|")

    for name, status, note in crash_tests:
        md.append(f"| {name} | {status} | {note} |")

    md.append("")
    return "\n".join(md)


def generate_uncategorized(
    categories: list[dict],
    lookup: dict[str, dict],
    ignored: set[str],
    filtered: bool,
) -> str:
    """Safety net: show tests not in any category."""
    categorized = set()
    for cat in categories:
        for t in cat["tests"]:
            categorized.add(t)

    uncategorized = []
    for name in sorted(lookup.keys()):
        if name in categorized:
            continue
        if filtered and name in ignored:
            continue
        uncategorized.append(name)

    if not uncategorized:
        return ""

    # Only show failing tests
    failing = [t for t in uncategorized if not is_effective_pass(lookup[t])]

    if not failing:
        return ""

    md = []
    md.append(f"## Uncategorized Tests ({len(failing)} failing)")
    md.append("")
    md.append("Failing tests not assigned to any feature category above.")
    md.append("")

    md.append(f"{format_test_list(failing, lookup)}")
    md.append("")

    md.append("---")
    md.append("")
    return "\n".join(md)


def generate_summary_table(
    categories: list[dict],
    lookup: dict[str, dict],
    ignored: set[str],
    filtered: bool,
) -> str:
    """Generate summary table with computed counts."""
    md = []
    md.append("## Summary by Feature Priority")
    md.append("")
    md.append("| Priority | Feature | Failing | Total | Notes |")
    md.append("|----------|---------|---------|-------|-------|")

    total_failing_all = 0
    total_tests_all = 0

    for i, cat in enumerate(categories, 1):
        tests = cat["tests"]
        if filtered:
            tests = [t for t in tests if t not in ignored]
        if not tests:
            continue

        passing, failing, total = count_by_status(tests, lookup)
        total_failing_all += failing
        total_tests_all += total

        # Compute average match rate for failing tests
        rates = []
        for t_name in tests:
            t = lookup.get(t_name)
            if t and t["status"] == "output_mismatch":
                r = match_rate(t)
                if r is not None:
                    rates.append(r)

        notes = ""
        if rates:
            avg = sum(rates) / len(rates)
            notes = f"avg {avg:.0f}% match"

        md.append(f"| {i} | {cat['name']} | {failing} | {total} | {notes} |")

    # Uncategorized
    categorized = set()
    for cat in categories:
        for t in cat["tests"]:
            categorized.add(t)

    uncat_tests = [n for n in lookup if n not in categorized and (not filtered or n not in ignored)]
    if uncat_tests:
        u_passing, u_failing, u_total = count_by_status(uncat_tests, lookup)
        total_failing_all += u_failing
        total_tests_all += u_total
        md.append(f"| -- | *(Uncategorized)* | {u_failing} | {u_total} | |")

    md.append(f"| | **Total** | **{total_failing_all}** | **{total_tests_all}** | |")
    md.append("")
    return "\n".join(md)


# ---------------------------------------------------------------------------
# Orchestration
# ---------------------------------------------------------------------------

def generate_document(data: dict, categories_data: dict, ignored: set[str], filtered: bool) -> str:
    categories = categories_data["categories"]
    near_notes = categories_data.get("near_passing_notes", {})
    crash_notes = categories_data.get("crash_notes", {})
    lookup = build_test_lookup(data)
    test_to_docs = build_investigation_index()

    ignored_count = len(ignored) if filtered else 0

    sections = []

    # Header
    sections.append(generate_header(data, filtered, ignored_count))

    # Separator
    sections.append("---\n")

    # Category sections
    for i, cat in enumerate(categories, 1):
        section = generate_category_section(cat, i, lookup, ignored, filtered, test_to_docs)
        if section:
            sections.append(section)

    # Uncategorized
    uncat = generate_uncategorized(categories, lookup, ignored, filtered)
    if uncat:
        sections.append(uncat)

    # Root-cause grouping (only when the baseline carries error signatures)
    sig_section = generate_error_signatures(lookup, ignored, filtered)
    if sig_section:
        sections.append(sig_section)

    # Near-passing
    sections.append(generate_near_passing(lookup, near_notes, ignored, filtered))

    # Crashes and timeouts
    sections.append(generate_crashes_timeouts(lookup, crash_notes, ignored, filtered))

    # Summary
    sections.append("---\n")
    sections.append(generate_summary_table(categories, lookup, ignored, filtered))

    return "\n".join(s for s in sections if s)


def configure_suite(suite_name: str) -> None:
    """Populate module-level path globals from a suite config entry."""
    global SUITE_NAME, INVESTIGATION_DIR, CATEGORIES_PATH
    global RESULTS_PATH, RESULTS_FILTERED_PATH, IGNORED_TESTS_PATH
    global INVESTIGATION_REL_PREFIX, AUTO_CATEGORIZE, TESTS_DIR

    if suite_name not in SUITES:
        print(
            f"Error: unknown suite '{suite_name}'. Known suites: "
            f"{', '.join(sorted(SUITES))}",
            file=sys.stderr,
        )
        sys.exit(2)

    cfg = SUITES[suite_name]
    SUITE_NAME = suite_name
    INVESTIGATION_DIR = RUFFLE_DIR / cfg["investigation_rel"]
    CATEGORIES_PATH = INVESTIGATION_DIR / "feature_categories.json"
    RESULTS_PATH = RUFFLE_DIR / cfg["results_rel"]
    RESULTS_FILTERED_PATH = RUFFLE_DIR / cfg["results_filtered_rel"]
    IGNORED_TESTS_PATH = RUFFLE_DIR / cfg["ignored_rel"]
    INVESTIGATION_REL_PREFIX = cfg["rel_prefix"]
    AUTO_CATEGORIZE = cfg["auto_categorize"]
    TESTS_DIR = (RUFFLE_DIR / cfg["tests_dir_rel"]) if cfg.get("tests_dir_rel") else None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--suite",
        default="avm1",
        help=f"Suite to generate docs for. One of: {', '.join(sorted(SUITES))}",
    )
    args = parser.parse_args()
    configure_suite(args.suite)

    global KNOWN_FAILURES
    KNOWN_FAILURES = load_known_failures()

    if not RESULTS_PATH.exists():
        print(f"Error: {RESULTS_PATH} not found", file=sys.stderr)
        sys.exit(1)

    ignored = load_ignored_tests()

    if AUTO_CATEGORIZE == "path2":
        categories_data = auto_categorize_by_path(load_results(RESULTS_PATH))
    elif AUTO_CATEGORIZE:
        # Build categories from test name prefixes (strip -v<N>).
        categories_data = auto_categorize_by_prefix(load_results(RESULTS_PATH))
    else:
        if not CATEGORIES_PATH.exists():
            print(f"Error: {CATEGORIES_PATH} not found", file=sys.stderr)
            sys.exit(1)
        categories_data = load_categories()

    # --- Unfiltered ---
    print("Generating unfiltered document...")
    results = load_results(RESULTS_PATH)
    doc = generate_document(results, categories_data, set(), filtered=False)
    out_path = INVESTIGATION_DIR / "FAILING_TESTS_BY_FEATURE.md"
    with open(out_path, "w") as f:
        f.write(doc)
    print(f"  Written to {out_path}")

    # --- Filtered ---
    print("Generating filtered document...")
    if RESULTS_FILTERED_PATH.exists():
        results_filtered = load_results(RESULTS_FILTERED_PATH)
    else:
        # Filter results.json by ignored_tests.txt
        results_filtered = dict(results)
        results_filtered["tests"] = [
            t for t in results["tests"] if t["test"] not in ignored
        ]
        results_filtered["total"] = len(results_filtered["tests"])
        results_filtered["pass"] = sum(
            1 for t in results_filtered["tests"] if t["status"] == "pass"
        )
        results_filtered["ruffle_matched"] = sum(
            1 for t in results_filtered["tests"]
            if t["status"] == "ruffle_matched"
        )
        results_filtered["effective_pass"] = (
            results_filtered["pass"] + results_filtered["ruffle_matched"]
        )
        results_filtered["fail"] = results_filtered["total"] - results_filtered["pass"]
        if results_filtered["total"] > 0:
            results_filtered["pass_rate"] = round(
                results_filtered["pass"] / results_filtered["total"] * 100, 1
            )
            results_filtered["effective_pass_rate"] = round(
                results_filtered["effective_pass"]
                / results_filtered["total"] * 100, 1
            )
        else:
            results_filtered["pass_rate"] = 0.0
            results_filtered["effective_pass_rate"] = 0.0
        breakdown = {}
        for t in results_filtered["tests"]:
            if t["status"] not in EFFECTIVE_PASS_STATUSES:
                status = t["status"]
                breakdown[status] = breakdown.get(status, 0) + 1
        results_filtered["breakdown"] = breakdown

    doc_filtered = generate_document(
        results_filtered, categories_data, ignored, filtered=True
    )
    out_path_filtered = INVESTIGATION_DIR / "FAILING_TESTS_BY_FEATURE_FILTERED.md"
    with open(out_path_filtered, "w") as f:
        f.write(doc_filtered)
    print(f"  Written to {out_path_filtered}")

    print("\nDone.")


if __name__ == "__main__":
    main()
