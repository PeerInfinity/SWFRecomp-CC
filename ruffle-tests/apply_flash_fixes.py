#!/usr/bin/env python3
"""Re-apply the stored Flash fixes to a freshly downloaded Ruffle test corpus.

Some Ruffle goldens are not what real Flash Player produces: Ruffle rendered them, or they come from a host we
can't reproduce. The project's target is Flash, not Ruffle (user ruling, 2026-09-29 / 2026-11-24). So where a
real Flash Player 32 capture proves a golden wrong, the fix lives in `ruffle-tests/flash_fixes/` (git-tracked)
and is copied over the downloaded file after every `download_tests.sh`. The downloaded original is kept next to
it as `<file>.upstream`.

Manifest: `flash_fixes/fixes.json`, a list of entries:
  test             suite-relative test dir, e.g. "avm2/blend_scroll"
  file             file inside the test dir to replace, e.g. "output.expected.png" or "output.txt"
  upstream_sha256  sha256 of the upstream file the fix was made against
  fix              path of the replacement, relative to flash_fixes/
  kind             "trace", "image", "toml" (the test's settings) or "input" (its input.json, where the recording got
                   other events than the file holds). An "input" fix must be a list of Ruffle input events
  evidence, reason, rvf, added   provenance (Flash capture path, why, RUFFLE_VS_FLASH_DIFFERENCES anchor, date)

Per entry, depending on the file currently on disk:
  APPLIED     it was the recorded upstream file -> replaced by the fix
  ALREADY     it is already the fix (re-run without a re-download)
  UPSTREAMED  upstream now ships the fix byte for byte -> retire the entry
  STALE       upstream changed the file since the fix was made -> NOT applied; re-check against Flash
  MISSING     the test or file is absent (category not downloaded, or removed upstream)
  INVALID     an "input" fix that is not a list of input events -> NOT applied, and the run fails
A STALE or UPSTREAMED entry never fails the run. It is printed so the next session re-derives it.

Usage: apply_flash_fixes.py [--check] [--categories avm1 avm2 ...]
  --check  report only; change nothing. Also runs the upstream-report coverage check (repo-cleanup U2), which needs
           no download: it reads `upstream-reports/manifest.json` (written by scripts/generate_upstream_reports.py)
           and exits 1 when a fixes.json test has no report, a flash_fixes report outlives its entry, a report file and
           the manifest disagree, or the index README's counts or tables disagree with them. The per-entry statuses
           above never change the exit code. Re-run the generator after editing fixes.json.
"""
import argparse, hashlib, json, os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
FIXES = os.path.join(HERE, "flash_fixes")
SWFS = os.path.join(HERE, "tests", "swfs")
REPORTS = os.path.join(HERE, "upstream-reports")

# tests/input-format/src/format.rs in the Ruffle repository: every event type and the fields it needs.
INPUT_EVENTS = {
    "Wait": (), "MouseMove": ("pos",), "MouseDown": ("pos", "btn"), "MouseUp": ("pos", "btn"),
    "MouseWheel": (), "KeyDown": ("key",), "KeyUp": ("key",), "TextInput": ("codepoint",),
    "TextControl": ("code",), "SetClipboardText": ("text",), "FocusGained": (), "FocusLost": (),
    "ImePreedit": ("text",), "ImeCommit": ("text",),
}


def input_problem(path):
    """Why `path` is not a usable input.json, or None. A bad file would silently grade the row without input."""
    try:
        with open(path, encoding="utf-8") as f:
            events = json.load(f)
    except (OSError, ValueError) as ex:
        return f"not JSON ({ex})"
    if not isinstance(events, list) or not events:
        return "not a list of events"
    for i, e in enumerate(events):
        t = e.get("type") if isinstance(e, dict) else None
        if t not in INPUT_EVENTS:
            return f"event {i} has no known type"
        lost = [k for k in INPUT_EVENTS[t] if k not in e]
        if lost:
            return f"event {i} ({t}) lacks {', '.join(lost)}"
    return None


def sha(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 16), b""):
            h.update(chunk)
    return h.hexdigest()


def check_reports(entries):
    """Coverage of upstream-reports/ against fixes.json. Returns a list of problems (empty = clean)."""
    probs = []
    try:
        man = json.load(open(os.path.join(REPORTS, "manifest.json")))
    except (OSError, ValueError) as ex:
        return [f"upstream-reports/manifest.json unreadable ({ex}); run scripts/generate_upstream_reports.py"]
    rows = man["reports"]
    fix_tests = {}
    for e in entries:
        fix_tests[e["test"]] = fix_tests.get(e["test"], 0) + 1
    by_src = {}
    for r in rows:
        by_src.setdefault(r["source"], {})[r["test"]] = r
    unknown = set(by_src) - {"flash_fixes", "no swap", "not reproducible"}
    if unknown:
        probs.append(f"manifest has unknown sources {sorted(unknown)}")
    ff = by_src.get("flash_fixes", {})
    for t in sorted(set(fix_tests) - set(ff)):
        probs.append(f"fixes.json test {t} has no upstream report")
    for t in sorted(set(ff) - set(fix_tests)):
        probs.append(f"report {t} is for a fixes.json test that no longer exists")
    for t in sorted(set(ff) & set(fix_tests)):
        if ff[t]["fixes_entries"] != fix_tests[t]:
            probs.append(f"report {t} covers {ff[t]['fixes_entries']} fixes.json entries, fixes.json has {fix_tests[t]}")
    for src in ("no swap", "not reproducible"):
        for t in sorted(set(by_src.get(src, {})) & set(fix_tests)):
            probs.append(f"{t} is a '{src}' report but now has a fixes.json entry")
    tests = [r["test"] for r in rows]
    if len(tests) != len(set(tests)):
        probs.append("manifest lists a test twice")
    if man["fixes_entries"] != len(entries):
        probs.append(f"manifest was generated from {man['fixes_entries']} fixes.json entries, fixes.json has {len(entries)}")
    on_disk = set()
    for dp, _dn, fns in os.walk(REPORTS):
        for fn in fns:
            if fn.endswith(".md"):
                on_disk.add(os.path.relpath(os.path.join(dp, fn), REPORTS).replace(os.sep, "/"))
    on_disk.discard("README.md")
    listed = {r["report"] for r in rows}
    for p in sorted(listed - on_disk):
        probs.append(f"report file {p} is missing")
    for p in sorted(on_disk - listed):
        probs.append(f"report file {p} is not in the manifest (orphan)")
    # The index page.
    try:
        idx = open(os.path.join(REPORTS, "README.md"), encoding="utf-8").read()
    except OSError:
        return probs + ["upstream-reports/README.md is missing"]
    want = {r"\*\*(\d+) reports:\*\*": len(rows),
            r"- (\d+) tests with a `flash_fixes` correction": len(ff),
            r"\((\d+) `fixes.json` entries": len(entries),
            r"- (\d+) image rows whose golden FP32 disproves but which have no swap": len(by_src.get("no swap", {})),
            r"- (\d+) rows reported as not reproducible": len(by_src.get("not reproducible", {})),
            r"All (\d+) \[`fixes.json`\]": len(entries)}
    for pat, n in want.items():
        m = re.search(pat, idx)
        if not m:
            probs.append(f"index README: no count matching /{pat}/")
        elif int(m.group(1)) != n:
            probs.append(f"index README says {m.group(1)} for /{pat}/, actual {n}")
    main_links = re.findall(r"^\| `([^`]+)` \|.*\[report\]\(([^)]+)\) \|$", idx, re.M)
    if sorted(l for _t, l in main_links) != sorted(listed):
        probs.append(f"index README report table has {len(main_links)} rows / links that differ from the {len(listed)} "
                     "manifest reports")
    entry_rows = re.findall(r"^\| (\d+) \| `([^`]+)` \| `([^`]+)` \|", idx, re.M)
    if [(t, f) for _i, t, f in entry_rows] != [(e["test"], e["file"]) for e in entries]:
        probs.append(f"index README 'Every flash_fixes entry' table ({len(entry_rows)} rows) differs from fixes.json "
                     f"({len(entries)} entries)")
    return probs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--categories", nargs="*")
    a = ap.parse_args()
    with open(os.path.join(FIXES, "fixes.json")) as f:
        entries = json.load(f)
    counts = {}
    for e in entries:
        cat = e["test"].split("/", 1)[0]
        if a.categories and cat not in a.categories:
            continue
        fix = os.path.join(FIXES, e["fix"])
        dest = os.path.join(SWFS, e["test"], e["file"])
        fix_sha = sha(fix)
        why = None
        if (e.get("kind") == "input") != (os.path.basename(e["file"]) == "input.json"):
            why = 'kind "input" and the file input.json go together'
        elif e.get("kind") == "input":
            why = input_problem(fix)
        if why:
            st = "INVALID"
        elif not os.path.exists(dest):
            st = "MISSING"
        else:
            cur = sha(dest)
            if cur == fix_sha:
                up = dest + ".upstream"
                st = "ALREADY" if os.path.exists(up) and sha(up) == e["upstream_sha256"] else "UPSTREAMED"
            elif cur == e["upstream_sha256"]:
                st = "APPLIED"
                if not a.check:
                    shutil.copyfile(dest, dest + ".upstream")
                    shutil.copyfile(fix, dest)
            else:
                st = "STALE"
        counts[st] = counts.get(st, 0) + 1
        loud = st in ("STALE", "UPSTREAMED")
        print(f"flash-fix {st:10s} {e['test']}/{e['file']}" + ("   <-- re-check against Flash" if loud else f"   <-- {why}" if why else ""))
    print("flash-fixes: " + ", ".join(f"{k} {v}" for k, v in sorted(counts.items())) + (" (check only)" if a.check else ""))
    if a.check:
        probs = check_reports(entries)
        for p in probs:
            print(f"upstream-reports FAIL  {p}")
        print("upstream-reports: " + (f"{len(probs)} problem(s); re-run scripts/generate_upstream_reports.py"
                                      if probs else "coverage OK"))
        return 1 if probs or counts.get("INVALID") else 0
    return 1 if counts.get("INVALID") else 0


if __name__ == "__main__":
    sys.exit(main())
