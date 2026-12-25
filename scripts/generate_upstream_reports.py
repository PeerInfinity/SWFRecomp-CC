#!/usr/bin/env python3
"""Generate ruffle-tests/upstream-reports/: one report per Ruffle test whose golden a
Flash Player 32 capture disproves (or, for two rows, shows to be non-reproducible).

    python3 scripts/generate_upstream_reports.py [--out DIR]

`--out DIR` writes the tree somewhere else (links inside it are still computed for the
committed location, so `diff -r DIR ruffle-tests/upstream-reports` shows only real
drift); the weekly full CI run does this and reports the diff in its job summary.
Besides the reports and README.md it writes `manifest.json` (every report: test,
source, kind), which `ruffle-tests/apply_flash_fixes.py --check` reads to enforce
coverage without the mirrors downloaded. Re-run after editing `fixes.json`.

Inputs (repo-cleanup slice U1, input list = ruffle-tests/policy/B1_RVF_AUDIT.md
§"Capture-backed 'Ruffle golden is wrong': input for slice U1"):
  1. ruffle-tests/flash_fixes/fixes.json: every entry (the FP32 file is the stored fix,
     Ruffle's golden is the downloaded `<file>.upstream`).
  2. ruffle-tests/policy/captures/b1/u1-images/ (18 rows) plus
     ruffle-tests/policy/captures/b1/visual_video_colorconversion_h263.fp32.png:
     image rows whose golden FP32 disproves but which have no flash_fixes swap.
  3. avm2/loader_load and avm2/bom: "not reproducible" (FP32 for-in order is
     nondeterministic); text below in NONDET.

Needs the upstream mirrors downloaded with the fixes applied (so every `.upstream`
file exists): `ruffle-tests/download_tests.sh <categories>` runs
`apply_flash_fixes.py` itself. Image metrics are recomputed here from the PNGs with
Ruffle's metric (outliers counted per RGBA channel above the test's tolerance).
The output is deterministic; re-running on an unchanged tree changes nothing.
Nothing here files anything upstream.
"""
import argparse
import difflib
import hashlib
import json
import os
import sys
import tomllib
from collections import defaultdict

import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RT = os.path.join(ROOT, "ruffle-tests")
SWFS = os.path.join(RT, "tests", "swfs")
FIXES = os.path.join(RT, "flash_fixes")
OUT = os.path.join(RT, "upstream-reports")  # committed location: every link is computed relative to it
WRITE_DIR = OUT                             # where files are written (--out)
CAPS = os.path.join(RT, "policy", "captures", "b1")
# Evidence captures cited from the history repo, copied here (or byte-identical to a flash_fixes swap source).
# Rows whose golden Ruffle has since replaced with Flash Player output: the capture stays as a record, the report is dropped.
UPSTREAM_CORRECTED = {
    "visual/cache_as_bitmap/avm2_button",  # Ruffle 1c6f7fef2 (2026-12-07); FP32 capture of 2026-12-23 equals it exactly
}

HISTORY_MAP_PATH = os.path.join(RT, "policy", "captures", "reports", "history_map.json")
with open(HISTORY_MAP_PATH) as _f:
    HISTORY_MAP = json.load(_f)["map"]
UPSTREAM_TREE = "https://github.com/ruffle-rs/ruffle/tree/master/tests/tests/swfs/"
UPSTREAM_BLOB = "https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/"
HISTORY = "https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/"
PLAYER = "Flash Player 32 debug projector, version 32,0,0,465 (Linux `flashplayerdebugger`; Windows `flashplayer_32_sa_debug.exe` where a Windows run is named)"
MAX_DIFF_LINES = 300

NO_SWAP_FINDINGS = {
    "visual/video/colorconversion/h263": "FP32 Linux draw() == Linux screen == Windows draw(); all three differ from the golden",
}

NONDET = {
    "avm2/bom": {
        "golden_lines": "3 of 9",
        "finding": "The three `dataFormat=variables` lines trace `URLVariables.toString()`, which joins in `for (p in this)` order. "
                   "The fixture body is `lastName=Jones&firstName=Tom` (on-disk order, also round-tripped by the test's own "
                   "`dataFormat=text` line); the golden prints `firstName=Tom&lastName=Jones`.",
        "capture": "avm2_bom.txt",
        "capture_note": "The 2026-11-28 oracle-audit run happened to print the golden's order.",
    },
    "avm2/loader_load": {
        "golden_lines": "2 of 128",
        "finding": "Line 81 (`trace(request.data)`) and the matching navigator `Body:` line print `URLVariables.toString()` for "
                   "a bag built by `vars.aaa = ...; vars.cccc = ...`; the golden has `cccc=true&aaa=bbb`. "
                   "Separately, the golden's `Navigator::fetch:` blocks are output of Ruffle's test harness navigator; "
                   "FP32 prints `Error #2044: Unhandled IOErrorEvent:. text=Error #2035: URL Not Found.` in their place, "
                   "so those blocks cannot be checked against Flash at all.",
        "capture": "avm2_loader_load.txt",
        "capture_note": "Captured without a server at `http://localhost:8000`, so the request lines end in Error #2035.",
    },
}
FORIN_EVIDENCE = "SWFRecompDocs/plans/session29-fanout-reports/w1-local-oracles/w1-disposition-audit/forin_order/"


# Strength triage for the index (D15, 2026-11-28; re-tiered 2026-11-29 after the Ruffle issue search,
# SWFRecompDocs/upstream-comparison/2026-11-ruffle-issue-search.md, Ruffle checked at `ebaaae867`), kept here so it
# survives regeneration.
#   strong   = a clear FP32 disproof of a deterministic golden that has no upstream home yet: file these first;
#   known    = a clear FP32 disproof that Ruffle already has (an open issue or PR with the same finding): don't file;
#   design   = a clear FP32 disproof of behaviour Ruffle keeps on purpose: held, not filed as a bug;
#   weak     = host-dependent or trivial (capture-host time zone, host I/O, debug-player-only text, a test-harness
#              convention, a trailing space, a Ruffle-only hook);
#   image    = every image row (pixel goldens; judged separately).
# A trace/config/nondeterministic row must be listed in STRONG, KNOWN, DESIGN or WEAK, or the generator exits.
STRENGTH_LABEL = {"strong": "strong", "known": "known upstream", "design": "Ruffle design choice",
                  "weak": "host-dependent or trivial", "image": "image"}
STRONG = {
    "avm1/movieclip_hittest_shapeflag": "three `hitTest(x, y, true)` calls are false in FP32 and true in the golden; "
                                        "Linux (pinned twice, unpinned) and Windows agree",
    "from_shumway/acid/acid-bitmap-fill": "the golden is a quality=low recording but the test runs at high: FP32 LOW is 3 "
                                          "channels from it, FP32 HIGH 298,085; Windows HIGH is within 4 channels of Linux",
    "from_shumway/flash_net_SharedObject": "FP32 prints 50 for the size of the stored AMF0 data on Linux and on Windows; "
                                           "the golden says 24 and Ruffle prints 42",
}
KNOWN = {
    "avm1/goto_rewind_movieclip_replace": "FP32 does not re-run `Child A frame 1` after the frame-3 `gotoAndStop(1)` "
                                          "rewind; Linux and Windows agree, and FP32 equals Ruffle's own output",
    "mixed_avm/avm2_loads_avm1": "FP32 prints `Load complete!` before the loaded movie's first script runs; Linux and Windows "
                                 "agree, and the test's own `test.toml` says so",
}
# Empty since 2026-11-29: its two rows (avm2/swz, avm2/loader_applicationDomain) were retired from flash_fixes.
# FP32's #2046 was the signed .swz's expired Adobe certificate, not Flash behaviour
# (SWFRecompDocs/upstream-comparison/2026-11-swz-signature.md).
DESIGN = {}
# Upstream status (hand-kept, from the 2026-11-29 issue search): test -> (status, [(label, url)], note).
# Printed in each affected report and in the index. "Possibly related" links are unverified leads.
_RI = "https://github.com/ruffle-rs/ruffle/issues/"
_RP = "https://github.com/ruffle-rs/ruffle/pull/"
UPSTREAM = {
    "avm1/goto_rewind_movieclip_replace": (
        "known upstream", [("PR #25344", _RP + "25344")],
        "PR #25344 (open) swaps in a Flash-recorded golden with the same finding, tried in 12 Flash versions. Don't "
        "file; our `flash_fixes` entry becomes redundant when it merges"),
    "avm1/movieclip_hittest_shapeflag": (
        "none found; possibly related", [("#3244", _RI + "3244")],
        "nothing upstream names this test. #3244 (open) says FP32's `shapeFlag` hitTest needs a hit in both the "
        "current and the previous frame, which could explain the three false results; unverified"),
    "mixed_avm/avm2_loads_avm1": (
        "known upstream", [("its test.toml", "https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/mixed_avm/avm2_loads_avm1/test.toml")],
        "a comment in the test's `test.toml` names the Flash order and blames Ruffle's chunked loading"),
    "from_shumway/flash_net_SharedObject": (
        "none found; possibly related", [("PR #12081", _RP + "12081")],
        "searched 2026-12-24. PR #12081 (merged) added `SharedObject.size`; the test is marked `known_failure`"),
    "from_shumway/timeline/nav/clipDepth": (
        "already tracked", [("#12142", _RI + "12142")],
        "its upstream `test.toml` cites #12142 (open, \"Test failure: shumway's timeline/nav/clip_depth\"); nothing "
        "to file"),
}


def upstream_text(test):
    status, links, note = UPSTREAM[test]
    return f"{status} ({', '.join(f'[{l}]({u})' for l, u in links)}): {note}"


_MCL = "host I/O: Windows fires `onLoadProgress` twice, Linux once more per 4096-byte read"
_TZ = "capture-host time zone (US Pacific); the fix is a `test.toml` `mock_timezone`, not a Flash difference"
_LOGW = "harness convention: this gnash golden was recorded with ErrorReporting off (`log_warnings = false`)"
_HOST = ("both files are real Flash Player 32 output, from different machines; Ruffle's golden is not wrong. We grade "
         "against the Linux recording because that is the machine we imitate")
WEAK = {
    **{f"from_gnash/actionscript.all/{t}": _HOST for t in (
        "Camera-v6", "Camera-v7", "Camera-v8", "Microphone-v6", "Microphone-v7", "Microphone-v8", "Math-v5", "Math-v6",
        "Math-v7", "Math-v8", "ASnative-v5", "ASnative-v6", "ASnative-v7", "ASnative-v8", "argstest-v6", "argstest-v7")},
    "from_avmplus/as3/Types/Number/cos": _HOST,
    "avm2/error_1034_debug_string": "capture-host time zone in one `Date` line",
    "from_gnash/misc-ming.all/GradientFillTest": "the golden is a Flash 10 recording; Flash 32 gives one gradient pixel another value",
    "avm1/global_proto_decls_delete": "both files are real Flash output; on Linux one line stands three lines earlier than on Windows",
    "avm1/get_variable_in_scope": "the golden is an older recording; Flash 32 prints a debug line twice more",
    "from_gnash/misc-ming.all/loading/loadMovieTest": "trailing blanks on nine lines",
    "from_gnash/misc-ming.all/ButtonEventsTest": "trailing blanks on three lines",
    "avm1/asnative_instrument": "both files are real Flash output; the upstream host had a camera and a microphone",
    **{f"from_gnash/actionscript.all/getvariable-v{v}": "the golden is a Flash 10 recording; Flash 32 prints a debug line more"
       for v in (6, 7, 8)},
    **{f"from_gnash/actionscript.all/Stage-v{v}": "both recordings are real Flash; the upstream one holds another host's screen size and window manager"
       for v in (6, 7, 8)},
    "avm2/array_sort_swf10_32bit": "both files are real Flash output; this one comes from a 32-bit player, and our own config names it",
    **{f"from_gnash/actionscript.all/Date-v{v}": "host settings: the golden was recorded in Central European Time, after April 2007"
       for v in (5, 6, 7, 8)},
    "from_gnash/misc-ming.all/NetStream-SquareTest": "one trailing space, and `num_ticks` 100 ends inside the second playback",
    "avm2/soundchannel_soundcomplete": "the golden was recorded with a sound device and ran two ticks longer",
    "avm1/global_instance_decls": "capture-host time zone in one `Date` line",
    **{f"avm1/{t}": _MCL for t in ("mcl_loadclip", "mcl_mislabeled_target", "mcl_target_gif87a", "mcl_target_gif89a",
                                   "mcl_target_jpg", "mcl_target_png", "mcl_unloadclip")},
    "avm1/watch_recursion_swf6": "one trailing space",
    "avm1/watch_recursion_double_swf6": "trailing spaces on four lines",
    "avm1/form_loader_encoding_2": "the log was converted from windows-1252 to UTF-8 as a whole after recording",
    "avm2/dependent_strings": "the golden prints a Ruffle-only debug hook (`isDependent`), not a Flash API",
    "avm2/slot_holes_fail": "Ruffle's convention leaves the golden empty for uncaught errors",
    "avm2/slot_id_exceeds_trait_count": "Ruffle's convention leaves the golden empty for uncaught errors",
    "avm2/swf_9_goto_in_construct_frame": "the golden stops one line into a tick; the fix cuts at the tick boundary",
    "avm2/try_catch_typed": "debug-player-only `[file:line]` suffixes in stack traces",
    **{f"from_avmplus/ecma3/Date/{t}": _TZ for t in (
        "e15_9_5_10", "e15_9_5_10_1", "e15_9_5_10_10", "e15_9_5_10_11", "e15_9_5_11", "e15_9_5_12", "e15_9_5_12_1",
        "e15_9_5_13", "e15_9_5_15_1", "e15_9_5_17_1", "e15_9_5_22_1", "e15_9_5_28_1", "e15_9_5_29_1",
        "e15_9_5_35_1", "e15_9_5_4")},
    **{f"from_gnash/misc-ming.all/{t}": _LOGW for t in ("path_format_test", "place_object_test", "place_object_test2")},
    "from_shumway/timeline/nav/clipDepth": "harness config: `num_ticks` 3 cuts a 4-tick golden",
    **{f"from_gnash/misc-ming.all/{t}": "harness config: `num_ticks` does not match the length of a looping movie's recording"
       for t in ("action_order/ActionOrderTest3", "action_order/ActionOrderTest4", "action_order/PlaceAndRemove",
                 "register_class/RegisterClassTest4")},
    "avm2/bom": "FP32 `for-in` order is nondeterministic",
    "avm2/loader_load": "FP32 `for-in` order is nondeterministic",
    "avm1/file_reference_list_browse_cancel": "the golden comes from the test harness's own dialog, not from a recording",
    "avm1/file_reference_list_browse_select": "only line 1 is from a Flash recording; the other lines are upstream's and were not recorded",
    "avm2/sprite_dropTarget": "two debug-player error lines, recorded with one extra script in the SWF that prints `ready`",
    "from_shumway/flash_text_TextField": "device text: the picture is Flash's on a Linux host with free fonts, which `test.toml` names (SIL OFL 1.1); the trace golden is unchanged",
    **{f"from_shumway/{t}": "device text: Flash's picture on a Linux host with free fonts, which `test.toml` names" for t in (
        "MaskTest-2", "captions", "hardwrap", "stylesheet")},
    **{f"visual/fonts/{t}": "device text: Flash's picture on a Linux host with free fonts, which `test.toml` names" for t in (
        "device-font", "font_lookup_as3")},
    "from_gnash/misc-ming.all/KeyEventOrder": "test input: the first key of `input.json` comes before the movie listens; the golden is unchanged",
    "from_gnash/misc-ming.all/DefineTextTest": "test input: `input.json` holds five clicks more than the golden counts; the golden is unchanged",
}


def strength(test, kind):
    if kind == "image":
        return "image"
    for tier, table in (("strong", STRONG), ("known", KNOWN), ("design", DESIGN), ("weak", WEAK)):
        if test in table:
            return tier
    sys.exit(f"{test} ({kind}): add it to STRONG, KNOWN, DESIGN or WEAK in scripts/generate_upstream_reports.py")


def sha(p):
    with open(p, "rb") as f:
        return hashlib.sha256(f.read()).hexdigest()


def rel(frm_dir, path):
    return os.path.relpath(path, frm_dir).replace(os.sep, "/")


def _history_url(p):
    target = p.rsplit("/", 1)[0] + "/" if "{" in p or "*" in p else p
    return HISTORY + target.replace("/blob/", "/tree/")


def _local_link(d, path):
    return rel(d, os.path.join(RT, path))


def link_history(p, d):
    """Markdown for one cited history-repo capture path, seen from report dir `d`.

    Captures cited as evidence are copied into this repo (HISTORY_MAP); the link goes to the copy, with the
    original in the history repo kept as provenance. An unmapped path falls back to the history-repo link."""
    ent = HISTORY_MAP.get(p)
    orig = f"[original]({_history_url(p)})"
    if ent is None:
        print(f"warning: {p} has no copy in {os.path.relpath(HISTORY_MAP_PATH, ROOT)}; linking the history repo",
              file=sys.stderr)
        return f"[`{p}`]({_history_url(p)})"
    if "file" in ent:
        return f"[`{ent['file']}`]({_local_link(d, ent['file'])}) ({orig})"
    name = p.rstrip("/").rsplit("/", 1)[-1]
    # Byte-identical captures (D3 deduplicated them onto one file) share one link, their names joined by " = ",
    # so a reader never clicks five links to one file believing they are five files.
    groups = {}
    for k, v in ent["files"].items():
        groups.setdefault(sha(os.path.join(RT, v)), []).append((k, v))
    parts = " · ".join(f"[{' = '.join(k for k, _ in g)}]({_local_link(d, g[0][1])})" for g in groups.values())
    if len(groups) == 1 and len(ent["files"]) > 1:
        note = f"all {len(ent['files'])} captures byte-identical"
    elif len(groups) < len(ent["files"]):
        note = "`=` joins byte-identical captures"
    else:
        note = ""
    return f"`{name}`: {parts} ({note + '; ' if note else ''}{orig})"


def link_evidence(text, d):
    """Turn `SWFRecomp-CC-history:PATH` into a markdown link (to the in-repo copy, see link_history)."""
    out = []
    for tok in text.split(" "):
        stripped = tok.rstrip(".,;)")
        tail = tok[len(stripped):]
        lead = ""
        if stripped.startswith("("):
            lead, stripped = "(", stripped[1:]
        if stripped.startswith("SWFRecomp-CC-history:"):
            p = stripped.split(":", 1)[1].strip("`")
            if p.endswith(":"):
                p, tail = p[:-1], ":" + tail
            out.append(f"{lead}{link_history(p, d)}{tail}")
        else:
            out.append(tok)
    return " ".join(out)


def load_toml(test):
    d = os.path.join(SWFS, test)
    p = os.path.join(d, "test.toml.upstream")
    if not os.path.exists(p):
        p = os.path.join(d, "test.toml")
    with open(p, "rb") as f:
        try:
            return tomllib.load(f)
        except tomllib.TOMLDecodeError:
            return {}


def known_failure(toml):
    kf = toml.get("known_failure", False)
    if kf is True or isinstance(kf, dict):
        return "yes (`known_failure` in upstream `test.toml`)"
    return "no"


def image_tolerance(toml, file):
    name = file[: -len(".expected.png")]
    comps = toml.get("image_comparisons", {})
    comp = comps.get(name) or (next(iter(comps.values())) if len(comps) == 1 else {})
    checks = comp.get("checks") or [comp]
    return checks[0].get("tolerance", 0), checks[0].get("max_outliers", 0)


def compare(a_path, b_path, tol):
    a = np.asarray(Image.open(a_path).convert("RGBA"), dtype=np.int16)
    b = np.asarray(Image.open(b_path).convert("RGBA"), dtype=np.int16)
    if a.shape != b.shape:
        return {"size_mismatch": f"{a.shape[1]}x{a.shape[0]} vs {b.shape[1]}x{b.shape[0]}"}
    d = np.abs(a - b)
    over = d > tol
    return {"outliers": int(over.sum()), "outlier_pixels": int(over.any(axis=2).sum()),
            "max_difference": int(d.max()), "size": f"{a.shape[1]}x{a.shape[0]}"}


def text_diff(a_path, b_path, a_name, b_name):
    with open(a_path, encoding="utf-8", errors="replace") as f:
        a = f.read().splitlines()
    with open(b_path, encoding="utf-8", errors="replace") as f:
        b = f.read().splitlines()
    lines = list(difflib.unified_diff(a, b, a_name, b_name, lineterm=""))
    plus = sum(1 for l in lines[2:] if l[:1] == "+")
    minus = sum(1 for l in lines[2:] if l[:1] == "-")
    changed = f"+{plus} / −{minus}"
    if len(lines) > MAX_DIFF_LINES:
        lines = lines[:MAX_DIFF_LINES] + [f"... ({len(lines) - MAX_DIFF_LINES} more diff lines; diff the two files linked above)"]
    return lines, changed, len(a), len(b)


def fence(lines, lang="diff"):
    body = "\n".join(lines).replace("```", "` ` `")
    return f"```{lang}\n{body}\n```"


def method_text(kind, evidence):
    ev = evidence.lower()
    if kind == "image":
        how = ("`tools/flash-oracle/validate_images.py` / `run_image.py`: the SWF is loaded in an AS3 wrapper and the stage "
               "is captured with `BitmapData.draw()` at the tick and quality named in `test.toml`")
        if "low" in ev:
            how += " (here quality `low`, as the test runs)"
        if "screen" in ev:
            how += "; non-LAYER blend rows were taken from the Xvfb window screenshot (`--screen`) instead, because `draw()` " \
                   "renders those blends differently from the screen"
        return how + ". Linux runs under Xvfb, `LC_ALL=C`; the projector window is pinned to the stage size."
    if kind == "trace":
        return ("`tools/flash-oracle/run_trace.py <test_dir>`: direct mode (the SWF itself is the projector's movie, window "
                "pinned to the stage size), `flashlog.txt` taken as written, `mm.cfg` as in Ruffle's "
                "`tests/src/flashplayer/` (`TraceOutputFileEnable=1`; `ErrorReportingEnable=1` only for `log_warnings` "
                "tests), `LC_ALL=C`.")
    if kind == "input":
        return ("The correction is to `input.json`, not to the golden: the recording got other mouse or key events than the "
                "file holds. The finding above names the events; `tools/flash-oracle/run_trace.py --mouse` replays the "
                "mouse events of a file (Linux, direct mode, pinned window).")
    return ("The correction is to `test.toml` (the test's host or harness assumptions), not to the golden. The golden was "
            "checked with `tools/flash-oracle/run_trace.py` (direct mode, pinned window); the host property the golden "
            "depends on (time zone, capture instant, or ErrorReportingEnable) is named in the finding above.")


def report_header(test, kind, toml):
    return [
        f"# `{test}`",
        "",
        f"- **Upstream test:** [`tests/tests/swfs/{test}`]({UPSTREAM_TREE}{test}) in `ruffle-rs/ruffle`",
        f"- **Kind:** {kind}",
        f"- **Marked known_failure by Ruffle:** {known_failure(toml)}",
        f"- **Player:** {PLAYER}",
        *([f"- **Upstream status (checked 2026-11-29):** {upstream_text(test)}."] if test in UPSTREAM else []),
    ]


def fix_report(test, entries, finding_out):
    d = os.path.join(OUT, os.path.dirname(test))
    toml = load_toml(test)
    kinds = sorted({e["kind"] for e in entries})
    kind = {"toml": "config"}.get(kinds[0], kinds[0]) if len(kinds) == 1 else "/".join(kinds)
    L = report_header(test, kind, toml)
    L += [f"- **Date added:** {', '.join(sorted({e['added'] for e in entries}))}",
          f"- **SWFRecomp-CC handling:** the FP32 file is stored in `ruffle-tests/flash_fixes/` and replaces the downloaded "
          f"golden on every run ([`fixes.json`]({rel(d, os.path.join(FIXES, 'fixes.json'))})).", ""]
    L += ["## Finding", ""]
    findings = []
    for e in entries:
        up = os.path.join(SWFS, test, e["file"] + ".upstream")
        fix = os.path.join(FIXES, e["fix"])
        if sha(up) != e["upstream_sha256"]:
            sys.exit(f"STALE upstream for {test}/{e['file']}: re-run apply_flash_fixes.py --check")
        L += [f"### `{e['file']}`", ""]
        cfg = {"toml": "test config", "input": "test input"}.get(e["kind"])
        L += [f"- **Ruffle's {cfg or 'golden'}:** [`{e['file']}`]({UPSTREAM_BLOB}{test}/{e['file']}) (sha256 `{e['upstream_sha256'][:16]}…`)",
              f"- **{f'Corrected {cfg}' if cfg else 'FP32 capture'}:** [`flash_fixes/{e['fix']}`]({rel(d, fix)})"]
        if e["kind"] == "image":
            tol, maxo = image_tolerance(toml, e["file"])
            m = compare(up, fix, tol)
            if "size_mismatch" in m:
                L.append(f"- **Diff:** size mismatch ({m['size_mismatch']}).")
                findings.append("image size differs from FP32")
            else:
                L.append(f"- **Diff (golden vs FP32, Ruffle's metric):** {m['outliers']:,} channel outliers "
                         f"({m['outlier_pixels']:,} pixels) over tolerance {tol} (test's `max_outliers` {maxo}); "
                         f"max channel delta {m['max_difference']}; image {m['size']}.")
                findings.append(f"{m['outliers']:,} ch over tol {tol} (max Δ {m['max_difference']})")
        else:
            an, bn = ("Ruffle", "corrected") if cfg else ("Ruffle golden", "FP32")
            lines, changed, na, nb = text_diff(up, fix, f"a/{e['file']} ({an})", f"b/{e['file']} ({bn})")
            L.append(f"- **Diff:** {changed} lines ({an} {na} lines, {bn} {nb} lines).")
            L += ["", fence(lines)]
            findings.append(({"toml": "test.toml ", "input": "input.json "}.get(e["kind"], "")) + f"{changed} lines")
        L += ["", "**Capture evidence:** " + link_evidence(e["evidence"], d), "",
              "**Why the golden is not FP32:** " + e["reason"], ""]
        if e.get("rvf"):
            L += [f"**Cross-reference:** `ruffle-tests/policy/{e['rvf'].split(':')[0]}`"
                  f"{(' §' + e['rvf'].split(':', 1)[1].strip()) if ':' in e['rvf'] else ''}.", ""]
    L += ["## Capture method", "", method_text(entries[0]["kind"], " ".join(e["evidence"] for e in entries)), "",
          "## Reproduce", "",
          "1. Download the test from `ruffle-rs/ruffle` (`ruffle-tests/download_tests.sh <suite>`).",
          "2. Run it in Flash Player 32 with the method above (`tools/flash-oracle/README.md` has the setup; the projectors are "
          "Adobe's own downloads and are not redistributed).",
          "3. Compare the output with the upstream golden and with the FP32 file linked above.", "",
          "_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._", ""]
    finding_out.append("; ".join(findings) if len(findings) <= 2 else f"{len(entries)} files: " + "; ".join(findings[:2]) + "; …")
    return L, kind


def noswap_report(test, m, png):
    d = os.path.join(OUT, os.path.dirname(test))
    toml = load_toml(test)
    golden = os.path.join(SWFS, test, "output.expected.png")
    tol, maxo = image_tolerance(toml, "output.expected.png")
    got = compare(golden, png, tol)
    if m is not None:
        for k in ("outliers", "max_difference"):
            if got.get(k) != m.get(k):
                sys.exit(f"{test}: recomputed {k}={got.get(k)} != B1 metrics.json {m.get(k)}")
    L = report_header(test, "image", toml)
    L += ["- **Date:** 2026-11-28 (Flash Player 32 audit of the policy docs)",
          "- **SWFRecomp-CC handling:** no `flash_fixes` swap; the row keeps grading against the upstream golden.", "",
          "## Finding", "",
          f"- **Ruffle's golden:** [`output.expected.png`]({UPSTREAM_BLOB}{test}/output.expected.png)",
          f"- **FP32 capture:** [`{os.path.basename(png)}`]({rel(d, png)})",
          f"- **Diff (golden vs FP32, Ruffle's metric):** {got['outliers']:,} channel outliers ({got['outlier_pixels']:,} pixels) "
          f"over tolerance {tol} (test's `max_outliers` {maxo}); max channel delta {got['max_difference']}; image {got['size']}.",
          ]
    if test in NO_SWAP_FINDINGS:
        L.append(f"- **Cross-check:** {NO_SWAP_FINDINGS[test]}.")
    docs = policy_docs_naming(test)
    L += ["", "**Cross-reference:** `ruffle-tests/policy/B1_RVF_AUDIT.md` §\"Capture-backed 'Ruffle golden is wrong'\""
          + (" and §\"Follow-up\"" if test in NO_SWAP_FINDINGS else "")
          + ("; also discussed in " + ", ".join(f"`ruffle-tests/policy/{x}`" for x in docs) if docs else "") + ".", "",
          "## Capture method", "",
          "`python3 tools/flash-oracle/validate_images.py <test_dir> --json out.json --save-dir DIR`: the AS3 wrapper's "
          "`BitmapData.draw()` at the tick and quality from `test.toml` (quality `low` for this row), Linux under Xvfb, "
          "`LC_ALL=C`. Not a non-LAYER blend row, so `draw()` equals the screen."
          + (" Also captured with `--screen` on Linux and with `--windows`; all three agree." if test in NO_SWAP_FINDINGS else
             " Linux only (no Windows run)."),
          "", "## Reproduce", "",
          "Download the test, run the command above, and compare with the upstream golden.", "",
          "_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._", ""]
    return L, f"{got['outliers']:,} ch over tol {tol} (max Δ {got['max_difference']}); no swap"


def nondet_report(test, info):
    d = os.path.join(OUT, os.path.dirname(test))
    toml = load_toml(test)
    cap = os.path.join(CAPS, info["capture"])
    golden = os.path.join(SWFS, test, "output.txt")
    lines, changed, na, nb = text_diff(golden, cap, "a/output.txt (Ruffle golden)", f"b/{info['capture']} (FP32, one run)")
    L = report_header(test, "nondeterministic (not reproducible)", toml)
    L += ["- **Date:** 2026-11-26 (for-in fixture), re-run 2026-11-28 (Flash Player 32 audit of the policy docs)",
          "- **SWFRecomp-CC handling:** accepted diff (`ruffle-tests/policy/ACCEPTED_DIFFS.md` Category 12); listed in "
          "`ruffle-tests/tests/swfs/avm2/ignored_tests.txt`.", "",
          "## Finding", "",
          f"The golden is **not reproducible in Flash** (affected lines: {info['golden_lines']}). "
          + info["finding"], "",
          "FP32's `for-in` order over dynamic properties is hash-scattered and changes between runs of the same SWF. "
          "An AS3 fixture enumerating Object, URLVariables and decoded URLVariables over 7 key sets, run twice in FP32, "
          "reordered 4 of the 7 key sets between the runs (`aaa,cccc` came out `cccc,aaa` in run 1 and `aaa,cccc` in run 2): "
          f"{link_history(FORIN_EVIDENCE, d)}. "
          "So the golden records one order (Ruffle's own `DynamicMap` bucket order, since Ruffle passes this test), and no "
          "deterministic player matches FP32 in general. Ruffle's `avm2/url_vars` test already sorts the joined string for "
          "this reason; doing the same here would make the test portable.", "",
          f"- **Ruffle's golden:** [`output.txt`]({UPSTREAM_BLOB}{test}/output.txt)",
          f"- **FP32 capture (one run):** [`{info['capture']}`]({rel(d, cap)}). {info['capture_note']}",
          (f"- **Diff:** {changed} lines (golden {na} lines, FP32 {nb} lines)." if lines else
           f"- **Diff:** none in this run (golden {na} lines, FP32 {nb} lines); other runs reorder the lines named above."), "",
          *([fence(lines), ""] if lines else []),
          "## Capture method", "", method_text("trace", ""), "",
          "_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._", ""]
    return L, "FP32 for-in order is nondeterministic; golden = one order"


POLICY_DOCS = ("RUFFLE_VS_FLASH_DIFFERENCES.md", "ACCEPTED_DIFFS.md", "RUFFLE_COMPAT_TWEAKS.md", "FLASH_BUGS_REPLICATED.md")


def policy_docs_naming(test):
    out = []
    for doc in POLICY_DOCS:
        with open(os.path.join(RT, "policy", doc), encoding="utf-8") as f:
            if test in f.read():
                out.append(doc)
    return out


def write(test, lines):
    p = os.path.join(WRITE_DIR, test + ".md")
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w") as f:
        f.write("\n".join(lines))
    return test + ".md"


def main():
    global WRITE_DIR
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", help="write the tree here instead of ruffle-tests/upstream-reports/")
    a = ap.parse_args()
    if a.out:
        WRITE_DIR = os.path.abspath(a.out)
    with open(os.path.join(FIXES, "fixes.json")) as f:
        fixes = json.load(f)
    by_test = defaultdict(list)
    for e in fixes:
        by_test[e["test"]].append(e)
    rows = []  # (test, kind, finding, path, n_entries, source)
    for test in sorted(by_test):
        fo = []
        lines, kind = fix_report(test, by_test[test], fo)
        rows.append((test, kind, fo[0], write(test, lines), len(by_test[test]), "flash_fixes"))
    with open(os.path.join(CAPS, "u1-images", "metrics.json")) as f:
        metrics = json.load(f)
    noswap = {t: (m, os.path.join(CAPS, "u1-images", m["file"])) for t, m in metrics.items()
              if t not in UPSTREAM_CORRECTED and t not in by_test}  # a later flash_fixes swap supersedes the no-swap row
    noswap["visual/video/colorconversion/h263"] = (None, os.path.join(CAPS, "visual_video_colorconversion_h263.fp32.png"))
    for test in sorted(noswap):
        if test in by_test:
            sys.exit(f"{test} is both a flash_fixes entry and a no-swap row")
        lines, finding = noswap_report(test, *noswap[test])
        rows.append((test, "image", finding, write(test, lines), 0, "no swap"))
    for test in sorted(NONDET):
        lines, finding = nondet_report(test, NONDET[test])
        rows.append((test, "nondeterministic", finding, write(test, lines), 0, "not reproducible"))

    n_fix_tests = sum(1 for r in rows if r[5] == "flash_fixes")
    kinds = defaultdict(int)
    n_str = defaultdict(int)
    for r in rows:
        kinds[r[1]] += 1
        n_str[strength(r[0], r[1])] += 1
    tiers = [*STRONG, *KNOWN, *DESIGN, *WEAK]
    if len(tiers) != len(set(tiers)):
        sys.exit("a test is in more than one of STRONG/KNOWN/DESIGN/WEAK")
    for t in tiers + list(UPSTREAM):
        if t not in {r[0] for r in rows}:
            sys.exit(f"{t} is triaged or has an upstream status but has no report")
    # Lead with what a Ruffle developer would act on (D5 ruling 7, 2026-12-02): the strong and known-upstream
    # findings first, the rest described by kind, and the raw report count after that.
    n_rest = len(rows) - n_str['strong'] - n_str['known'] - n_str['design']
    I = ["# Upstream reports: Ruffle goldens checked against Flash Player 32",
         "",
         "Where a real Flash Player 32 capture disagrees with one of Ruffle's test goldens, this directory holds a "
         "report on it: the upstream test in `ruffle-rs/ruffle`, Ruffle's golden, the FP32 capture, the diff, and how "
         "the capture was made. **Nothing has been filed upstream yet.** The reports are held for the maintainer to "
         "file in person, rather than having an automated session open issues on `ruffle-rs/ruffle`.",
         "",
         f"**For a Ruffle developer, the short version:** {n_str['strong']} clear finding with nothing found upstream, "
         f"and {n_str['known']} that Ruffle already knows about. The other {n_rest} are not worth filing one by one: "
         f"{n_str['weak']} come from the capture host or are trivial (time zone, file I/O, the debug player, trailing "
         f"spaces, a Ruffle-only debug hook), and {n_str['image']} are pixel goldens, judged separately.",
         "",
         "## The findings",
         "",
         "**Worth filing** (trace, strong: a clear FP32 disproof of a deterministic golden, nothing found upstream):",
         *[f"- [`{t}`]({t}.md): {why}." + (f" Upstream: {upstream_text(t)}." if t in UPSTREAM else "")
           for t, why in STRONG.items()],
         "",
         "**Known upstream** (the same finding is in an open Ruffle issue or PR; don't file):",
         *[f"- [`{t}`]({t}.md): {why}. Upstream: {upstream_text(t)}." for t, why in KNOWN.items()],
         "",
         "**Ruffle design choice** (a clear FP32 disproof of behaviour Ruffle keeps on purpose; held, not a bug):",
         *([f"- [`{t}`]({t}.md): {why}." for t, why in DESIGN.items()]
           or ["- None. The two `.swz` rows that were here were retired on 2026-11-29: FP32's Error #2046 came from "
               "the file's expired Adobe certificate, and inside its validity FP32 prints Ruffle's goldens "
               "([`2026-11-swz-signature.md`](../../SWFRecompDocs/upstream-comparison/2026-11-swz-signature.md))."]),
         "",
         "Upstream status comes from a keyword search of Ruffle's issues and PRs and a scan of its open PRs on 2026-11-29 "
         "(Ruffle `ebaaae867`; [`SWFRecompDocs/upstream-comparison/2026-11-ruffle-issue-search.md`]"
         "(../../SWFRecompDocs/upstream-comparison/2026-11-ruffle-issue-search.md)). \"None found\" means none of the "
         "searched phrasings hit, not that no discussion exists.",
         "",
         "## The rest, by kind",
         "",
         f"- **Host-dependent or trivial** ({n_str['weak']}): the difference comes from the capture host (time zone, "
         "file I/O, the debug player), a test-harness convention, or is one character. Each row in the table below "
         "says which.",
         f"- **Image** ({n_str['image']}): pixel goldens that FP32 renders differently. They are judged separately from "
         "trace output.",
         "",
         "## What is counted",
         "",
         f"**{len(rows)} reports:**",
         f"- {n_fix_tests} tests with a `flash_fixes` correction ({len(fixes)} `fixes.json` entries; a test with several "
         f"corrected files has one report), see [`../flash_fixes/README.md`](../flash_fixes/README.md);",
         f"- {sum(1 for r in rows if r[5] == 'no swap')} image rows whose golden FP32 disproves but which have no swap "
         "(our output is not FP32 either);",
         f"- {sum(1 for r in rows if r[5] == 'not reproducible')} rows reported as not reproducible (FP32 for-in order is "
         "nondeterministic).",
         "",
         "By kind: " + ", ".join(f"{k} {v}" for k, v in sorted(kinds.items())) + ". `config` means the correction is to "
         "`test.toml` (time zone, capture instant, or warnings), not to the golden."
         + (" `input` means it is to `input.json`: the recording got other events." if any("input" in k for k in kinds) else ""),
         "",
         "Excluded: entries that the Flash Player 32 audit of the policy docs found Ruffle's golden to be right about "
         "([`../policy/B1_RVF_AUDIT.md`](../policy/B1_RVF_AUDIT.md)).",
         "",
         "**Regenerate:** `python3 scripts/generate_upstream_reports.py` (needs the upstream mirrors downloaded, which also "
         "applies the fixes). Image metrics use Ruffle's metric: outliers counted per RGBA channel above the test's tolerance. "
         "**Re-run it after every `fixes.json` edit:** `python3 ruffle-tests/apply_flash_fixes.py --check` fails while a "
         "`fixes.json` test has no report, a report outlives its entry, or this index disagrees with the report files "
         "(it reads `manifest.json`, so it needs no download); the weekly full CI run diffs a fresh generation against "
         "this tree in its job summary.",
         "",
         "## All reports",
         "",
         "| test | kind | strength | source | finding (golden vs FP32) | upstream | report |",
         "|---|---|---|---|---|---|---|"]
    for test, kind, finding, path, n, src in rows:
        src_txt = f"flash_fixes ×{n}" if src == "flash_fixes" else src
        st = strength(test, kind)
        why = WEAK.get(test) if st == "weak" else None
        st_txt = STRENGTH_LABEL[st] + (f" ({why})" if why else "")
        up = UPSTREAM.get(test)
        up_txt = f"{up[0]}: " + ", ".join(f"[{l}]({u})" for l, u in up[1]) if up else ""
        I.append(f"| `{test}` | {kind} | {st_txt} | {src_txt} | {finding.replace('|', '/')} | {up_txt} | [report]({path}) |")
    I += ["", "## Every `flash_fixes` entry", "",
          f"All {len(fixes)} [`fixes.json`](../flash_fixes/fixes.json) entries, in manifest order, with their report.", "",
          "| # | test | file | kind | added | report |", "|---:|---|---|---|---|---|"]
    for i, e in enumerate(fixes, 1):
        I.append(f"| {i} | `{e['test']}` | `{e['file']}` | {e['kind']} | {e['added']} | [report]({e['test']}.md) |")
    I.append("")
    with open(os.path.join(WRITE_DIR, "README.md"), "w") as f:
        f.write("\n".join(I))
    manifest = {"_doc": "Written by scripts/generate_upstream_reports.py; read by ruffle-tests/apply_flash_fixes.py --check. "
                        "source: flash_fixes (a fixes.json test), no swap (FP32-disproved image golden without a swap), "
                        "not reproducible (FP32 nondeterministic).",
                "fixes_entries": len(fixes),
                "reports": [{"test": t, "source": src, "kind": k, "strength": STRENGTH_LABEL[strength(t, k)],
                             "report": path, "fixes_entries": n}
                            for t, k, _f, path, n, src in rows]}
    with open(os.path.join(WRITE_DIR, "manifest.json"), "w") as f:
        json.dump(manifest, f, indent=1)
        f.write("\n")
    print(f"wrote {len(rows)} reports + README.md ({n_fix_tests} flash_fixes tests / {len(fixes)} entries)")


if __name__ == "__main__":
    main()
