#!/usr/bin/env python3
"""Verify SWFRecomp runtime output against Ruffle AVM1 expected output.

Pipeline for each test:
1. Run SWFRecomp to generate C code (if not already done)
2. Compile generated C with SWFModernRuntime in NO_GRAPHICS mode
3. Run the native binary, capture stdout
4. Filter out runtime boilerplate, keep only trace output
5. Compare against output.txt
"""

import argparse
import atexit
import glob
import hashlib
import json
import os
import re
import resource
import shutil
import socket
import struct
import subprocess
import sys
import tarfile
import tempfile
import threading
import time
import tomllib
import zlib
from datetime import datetime, timezone
from pathlib import Path
from collections import Counter

# Optional PIL import for image comparisons
try:
    import PIL
    from PIL import Image
    HAS_PIL = True
    PIL_VERSION = getattr(PIL, "__version__", "unknown")
except ImportError:
    HAS_PIL = False
    PIL_VERSION = None

RUFFLE_KEY_TO_FLASH = {
    # Control keys
    "Backspace": 8, "Tab": 9, "Enter": 13, "Return": 13,
    "Command": 15,
    "Shift": 16, "LeftShift": 16, "RightShift": 16,
    "Control": 17, "LeftControl": 17, "RightControl": 17,
    "Alt": 18, "LeftAlt": 18, "RightAlt": 18,
    "Pause": 19, "CapsLock": 20, "Escape": 27,
    # Navigation
    "Space": 32, "PageUp": 33, "PageDown": 34,
    "End": 35, "Home": 36,
    "Left": 37, "ArrowLeft": 37,
    "Up": 38, "ArrowUp": 38,
    "Right": 39, "ArrowRight": 39,
    "Down": 40, "ArrowDown": 40,
    "Insert": 45, "Delete": 46,
    # Numpad navigation (NumLock off) — logical key determines Flash code
    "NumpadLeft": 37, "NumpadUp": 38, "NumpadRight": 39, "NumpadDown": 40,
    "NumpadPageUp": 33, "NumpadPageDown": 34,
    "NumpadEnd": 35, "NumpadHome": 36,
    "NumpadInsert": 45, "NumpadDelete": 46,
    # Function keys (Ruffle AutomatedKey only defines F1-F9)
    "F1": 112, "F2": 113, "F3": 114, "F4": 115, "F5": 116,
    "F6": 117, "F7": 118, "F8": 119, "F9": 120,
    # Lock keys
    "NumLock": 144, "ScrollLock": 145,
    # Punctuation / symbols
    "Semicolon": 186, "Equal": 187, "Comma": 188, "Minus": 189,
    "Period": 190, "Slash": 191, "Backquote": 192,
    "LeftBracket": 219, "Backslash": 220, "RightBracket": 221,
    "Quote": 222,
}


# Numpad digit/operator chars → Flash numpad key codes
# Ruffle serializes Numpad(ch) as {"Numpad": "ch"} in input.json
NUMPAD_CHAR_TO_FLASH = {
    '0': 96, '1': 97, '2': 98, '3': 99, '4': 100,
    '5': 101, '6': 102, '7': 103, '8': 104, '9': 105,
    '*': 106, '+': 107, '-': 109, '.': 110, '/': 111,
}

# Map shifted/punctuation Char values to their physical key codes.
# Flash Key.getCode() returns physical key codes (like JS keyCode),
# not ASCII values. E.g., '"' is typed via Shift+Quote, so keyCode=222.
CHAR_TO_KEYCODE = {
    "'": 222, '"': 222,   # Quote key
    ';': 186, ':': 186,   # Semicolon key
    '=': 187, '+': 187,   # Equal key (but numpad + is 107)
    ',': 188, '<': 188,   # Comma key
    '-': 189, '_': 189,   # Minus key (but numpad - is 109)
    '.': 190, '>': 190,   # Period key (but numpad . is 110)
    '/': 191, '?': 191,   # Slash key (but numpad / is 111)
    '`': 192, '~': 192,   # Backquote key
    '[': 219, '{': 219,   # Left bracket key
    '\\': 220, '|': 220,  # Backslash key
    ']': 221, '}': 221,   # Right bracket key
    '!': 49,  '@': 50, '#': 51, '$': 52, '%': 53,  # Shift+1-5
    '^': 54, '&': 55, '*': 56, '(': 57, ')': 48,   # Shift+6-0
}



def _swf_available_len(swf_path):
    """Bytes of the (decompressed) SWF actually present, header included.

    A truncated SWF whose header length overstates the file never finishes
    loading in Flash: FP32 reports getBytesLoaded() = the bytes it really
    decoded (swf/swf_length_too_long: 334 of 734; lzma_length_too_long: 413
    of 649) while getBytesTotal() keeps the header value. Returns None on
    any decode problem (callers then keep loaded == total).
    """
    import struct as _st, zlib as _zl, lzma as _lz
    try:
        b = open(swf_path, "rb").read()
        if b[:3] == b"FWS":
            return len(b)
        if b[:3] == b"CWS":
            return 8 + len(_zl.decompressobj().decompress(b[8:]))
        if b[:3] == b"ZWS":
            pr = b[12:17]; d = pr[0]; lc = d % 9; d //= 9; lp = d % 5; pb = d // 5
            ds = _st.unpack("<I", pr[1:5])[0]
            dec = _lz.LZMADecompressor(_lz.FORMAT_RAW, filters=[{"id": _lz.FILTER_LZMA1,
                  "dict_size": ds, "lc": lc, "lp": lp, "pb": pb}])
            return 8 + len(dec.decompress(b[17:]))
    except Exception:
        return None
    return None

def ruffle_key_to_flash_code(key):
    if isinstance(key, str):
        return RUFFLE_KEY_TO_FLASH.get(key, 0)
    elif isinstance(key, dict):
        if "Char" in key:
            c = key["Char"]
            if c in CHAR_TO_KEYCODE:
                return CHAR_TO_KEYCODE[c]
            return ord(c.upper()) if c.isalpha() else ord(c)
        if "Numpad" in key:
            return NUMPAD_CHAR_TO_FLASH.get(key["Numpad"], 0)
    return 0


# keyLocation for named keys (KeyLocation: STANDARD=0, LEFT=1, RIGHT=2, NUMPAD=3)
# Mirrors Ruffle tests/framework automation.rs key_location.
KEY_LOCATION = {
    "LeftShift": 1, "LeftControl": 1, "LeftAlt": 1,
    "RightShift": 2, "RightControl": 2, "RightAlt": 2,
    # NumLock is serialized as Numpad by automation, but Ruffle's
    # map_to_key_location reports Standard (0) for it (FP quirk).
    "NumLock": 0,
    "NumpadLeft": 3, "NumpadUp": 3, "NumpadRight": 3, "NumpadDown": 3,
    "NumpadPageUp": 3, "NumpadPageDown": 3, "NumpadEnd": 3, "NumpadHome": 3,
    "NumpadInsert": 3, "NumpadDelete": 3,
}

# charCode for named keys — Ruffle events.rs LogicalKey::character(): only a
# handful of control keys produce a character; the rest are 0.
NAMED_KEY_CHARCODE = {
    "Backspace": 8, "Tab": 9, "Enter": 13, "Return": 13,
    "Escape": 27, "Space": 32, "Delete": 127, "NumpadDelete": 127,
}


def ruffle_key_full(key):
    """Return (keyCode, charCode, keyLocation) for a KeyDown/KeyUp key, matching
    Ruffle's KeyboardEvent fields (keyCode=physical Flash code, charCode=logical
    key character or 0, keyLocation per KeyLocation enum)."""
    keycode = ruffle_key_to_flash_code(key)
    if isinstance(key, str):
        charcode = NAMED_KEY_CHARCODE.get(key, 0)
        location = KEY_LOCATION.get(key, 0)
        return (keycode, charcode, location)
    if isinstance(key, dict):
        if "Char" in key:
            return (keycode, ord(key["Char"]), 0)
        if "Numpad" in key:
            return (keycode, ord(key["Numpad"]), 3)
    return (keycode, 0, 0)


def get_scale_factor(test_dir):
    """Parse scale_factor from test.toml viewport_dimensions, default 1.0."""
    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return 1.0
    text = toml_path.read_text()
    m = re.search(r"scale_factor\s*=\s*([\d.]+)", text)
    return float(m.group(1)) if m else 1.0


def get_log_warnings(test_dir):
    """Parse `log_warnings` from test.toml, default True. Ruffle uses this to
    suppress avm_warning output when comparing the test's stdout to expected;
    we mirror that by stripping "Warning: ..." lines from our captured output
    before comparison."""
    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return True
    text = toml_path.read_text()
    m = re.search(r"^\s*log_warnings\s*=\s*(true|false)\s*$", text, re.MULTILINE)
    if not m:
        return True
    return m.group(1) == "true"


def filter_log_warnings(text):
    """Strip lines that look like Ruffle's avm_warning output. Called when
    `log_warnings = false` in test.toml. Matches "Warning: ..." prefix."""
    return "\n".join(
        line for line in text.split("\n") if not line.startswith("Warning:")
    )


def get_viewport_dimensions(test_dir):
    """Parse viewport width/height from test.toml, returns (width, height) or None."""
    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return None
    text = toml_path.read_text()
    wm = re.search(r"viewport_dimensions\s*=\s*\{[^}]*width\s*=\s*(\d+)", text)
    hm = re.search(r"viewport_dimensions\s*=\s*\{[^}]*height\s*=\s*(\d+)", text)
    if wm and hm:
        return (int(wm.group(1)), int(hm.group(1)))
    return None


def parse_image_comparisons(test_dir):
    """Parse [image_comparisons.NAME] sections from test.toml.

    Each comparison has:
      - tolerance (default 0): per-channel difference threshold
      - max_outliers (default 0): max channels allowed to exceed tolerance
      - trigger (default "last_frame"): when to capture ("last_frame", "fs_command", or int)
      - known_failure (default false): whether the comparison is expected to fail
      - checks: list of {tolerance, max_outliers[, filter]} dicts (advanced
        mode). EVERY applicable check must pass (Ruffle semantics); `filter`
        is a cfg-like platform gate, see `evaluate_check_filter`.

    If both simple (tolerance/max_outliers) and advanced (checks) are
    specified, Ruffle rejects the comparison. We keep the simple values as a
    single check and set `config_error`, which makes compare_images() fail it.

    Returns a dict of comparison_name -> {checks: [...], trigger: ..., known_failure: bool}
    or empty dict if no image comparisons are configured.
    """
    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return {}

    try:
        with open(toml_path, "rb") as f:
            data = tomllib.load(f)
    except tomllib.TOMLDecodeError:
        # Upstream Ruffle has started using TOML 1.1 multi-line inline tables
        # in some test.tomls (e.g. `optimizations = {` then newline). Python's
        # tomllib only supports TOML 1.0 and rejects these. Treat as "no
        # image_comparisons configured" so the test still runs.
        return {}

    # Grading instrument (s23 w2-harness-subtests, from the w1-pixel-misc
    # prototype). Mirrors which comparisons Ruffle's own suite grades:
    # (1) `ignore = true` at the top level: Ruffle never runs the test, so its
    #     comparisons are not part of Ruffle's suite. They are still rendered
    #     and compared (board visibility) but recorded as status "ignored",
    #     which build_image_report.py leaves out of the graded denominator.
    # (2) >=2 `[subtests.NAME]`: Ruffle runs each subtest separately with the
    #     top-level table deep-merged into it (tests/framework/src/options.rs
    #     merge_into_subtest) and grades ONLY the merged subtests'
    #     comparisons, keyed here `<subtest>__<cmp>` (expected PNG is still
    #     `<cmp>.expected.png`). A subtest whose device_font_renderer is
    #     "freetype" needs Ruffle's optional `freetype` feature
    #     (FontRendererKind::can_run); the default build skips it, so it is
    #     recorded as "ignored" too. The trace side is independent: it grades
    #     one canonical variant (resolve_expected_filename).
    ignored_upstream = bool(data.get("ignore"))
    subtests = data.get("subtests")
    if isinstance(subtests, dict) and len(subtests) >= 2:
        return _parse_subtest_image_comparisons(data, subtests, ignored_upstream)

    ic_section = data.get("image_comparisons")
    if not ic_section or not isinstance(ic_section, dict):
        return {}
    result = _parse_ic_section(ic_section)
    if ignored_upstream:
        for v in result.values():
            v["ignored_upstream"] = "ignore = true"
    return result


def _deep_merge(base, over):
    """Ruffle merge_into_subtest: tables merge recursively, else `over` wins."""
    if isinstance(base, dict) and isinstance(over, dict):
        out = dict(over)
        for k, v in base.items():
            out[k] = _deep_merge(v, over[k]) if k in over else v
        return out
    return over


def _quality_to_msaa(q):
    """Same mapping as get_msaa_samples(): low -> 1, anything else -> 4."""
    if not isinstance(q, str):
        return None
    return 1 if q.lower() == "low" else 4


def is_wrapper_golden(test_dir):
    """Was this row's golden photographed through run_image.py, whose root is a movie of version 13?
    wrapper_goldens.txt says so. Such a row is drawn as under that root (root_version.h)."""
    global _wrapper_goldens
    if _wrapper_goldens is None:
        lines = (Path(__file__).parent / "wrapper_goldens.txt").read_text().splitlines()
        _wrapper_goldens = {ln.split()[0] for ln in lines if ln.strip() and not ln.startswith("#")}
    return any("/".join(test_dir.parts[-n:]) in _wrapper_goldens for n in (2, 3, 4))


_wrapper_goldens = None


def _parse_subtest_image_comparisons(data, subtests, ignored_upstream):
    base = {k: v for k, v in data.items() if k != "subtests"}

    # Subtests that differ by player VERSION (e.g. gnash GradientFillTest
    # fp9/fp10) cannot be emulated: we build once, at no version override
    # (canonical-variant mode). Grade only the highest-version variant (ties:
    # first), the same one resolve_expected_filename() grades on the trace
    # side, and record the others as "ignored" so one render is not booked
    # twice. Version-less subtest sets (quality / font-renderer splits) all
    # tie at -1 and are all graded.
    def _version(sub):
        po = sub.get("player_options")
        v = po.get("version") if isinstance(po, dict) else None
        if v is None:
            v = sub.get("player_options.version")
        return int(v) if isinstance(v, (int, float)) else -1
    versions = {n: _version(s) for n, s in subtests.items() if isinstance(s, dict)}
    canonical = None
    if len(set(versions.values())) > 1:
        best = max(versions.values())
        canonical = next(n for n, v in versions.items() if v == best)
        # A `<test>__<variant>` row (variant grading) grades its own variant.
        if (SUBTEST_VARIANT is not None
                and SUBTEST_VARIANT.get("name") in versions):
            canonical = SUBTEST_VARIANT["name"]

    result = {}
    for sub_name, sub in subtests.items():
        if not isinstance(sub, dict):
            continue
        merged = _deep_merge(base, sub)
        ic = merged.get("image_comparisons")
        if not isinstance(ic, dict) or not ic:
            continue
        po = merged.get("player_options") or {}
        wr = po.get("with_renderer") if isinstance(po, dict) else None
        msaa = _quality_to_msaa(wr.get("quality")) if isinstance(wr, dict) else None
        renderer = po.get("device_font_renderer") if isinstance(po, dict) else None
        for cmp_name, cfg in _parse_ic_section(ic).items():
            key = f"{sub_name}__{cmp_name}"
            cfg["png_name"] = cmp_name
            cfg["subtest"] = sub_name
            cfg["msaa"] = msaa if msaa is not None else 4
            if isinstance(po, dict) and po.get("runtime") == "AIR":
                cfg["air"] = True
            # A subtest's OWN known_failure marks its comparisons (as a
            # per-comparison known_failure does). A top-level known_failure is
            # not propagated: for a non-subtest test it never marks the image
            # comparisons either (it is the trace's flag), so propagating it
            # here would flag images on subtest tests only.
            if sub.get("known_failure"):
                cfg["known_failure"] = True
            if ignored_upstream or merged.get("ignore"):
                cfg["ignored_upstream"] = "ignore = true"
            elif renderer == "freetype":
                cfg["ignored_upstream"] = "device_font_renderer = freetype"
            elif canonical is not None and sub_name != canonical:
                cfg["ignored_upstream"] = (
                    f"player version {versions[sub_name]} variant not emulated "
                    f"(this row grades {canonical})")
            result[key] = cfg
    return result


def _parse_ic_section(ic_section):
    result = {}
    for name, config in ic_section.items():
        if not isinstance(config, dict):
            continue

        known_failure = config.get("known_failure", False)

        # Parse trigger: default "last_frame", can be int or string
        trigger_raw = config.get("trigger", "last_frame")
        if isinstance(trigger_raw, int):
            trigger = ("specific_iteration", trigger_raw)
        elif isinstance(trigger_raw, str):
            if trigger_raw == "last_frame":
                trigger = ("last_frame",)
            elif trigger_raw == "fs_command":
                trigger = ("fs_command",)
            else:
                # Try parsing as int
                try:
                    trigger = ("specific_iteration", int(trigger_raw))
                except ValueError:
                    trigger = ("last_frame",)
        else:
            trigger = ("last_frame",)

        # Parse checks: either simple (tolerance/max_outliers at top level)
        # or advanced (list of check dicts under "checks" key). Mirrors
        # Ruffle's `ImageComparison::checks()`
        # (tests/framework/src/options/image_comparison.rs).
        checks_raw = config.get("checks", [])
        has_simple = "tolerance" in config or "max_outliers" in config
        config_error = None

        if has_simple and checks_raw:
            # Ruffle rejects this outright ("Both simple and advanced checks
            # are defined") and the comparison fails. Keep the simple values
            # so the stats stay informative, but record the error so
            # compare_images() fails the comparison the way Ruffle does.
            config_error = "simple_and_advanced_checks"
            checks = [{
                "tolerance": config.get("tolerance", 0),
                "max_outliers": config.get("max_outliers", 0),
            }]
        elif checks_raw:
            checks = []
            for c in checks_raw:
                if isinstance(c, dict):
                    check = {
                        "tolerance": c.get("tolerance", 0),
                        "max_outliers": c.get("max_outliers", 0),
                    }
                    # Per-check platform gate (cfg-like expression over
                    # os/arch/family), evaluated in compare_images().
                    if c.get("filter") is not None:
                        check["filter"] = str(c["filter"])
                    checks.append(check)
            if not checks:
                checks = [{"tolerance": 0, "max_outliers": 0}]
        else:
            checks = [{
                "tolerance": config.get("tolerance", 0),
                "max_outliers": config.get("max_outliers", 0),
            }]

        result[name] = {
            "checks": checks,
            "trigger": trigger,
            "known_failure": known_failure,
        }
        if config_error:
            result[name]["config_error"] = config_error

    return result


def resolve_expected_filename(test_dir, suffix_override=None):
    """Pick the expected-output filename for `test_dir`, relative to it.

    Resolution order:
      1. If `suffix_override` is set, return f"output.{suffix_override}.txt"
         unconditionally (caller-asserted).
      2. If `output.txt` exists, use it.
      3. If `test.toml` has a `[subtests]` table with one or more
         `[subtests.NAME]` sub-tables, pick the variant with the highest
         `player_options.version` (Option A from SUBTESTS_HARNESS_PLAN —
         canonical-variant mode, no actual runtime version override) and
         return its `output_path`.
      4. Otherwise return None (caller treats as "no expected file").

    The returned filename is just a basename — callers form the full path
    with `test_dir / returned`.
    """
    if suffix_override:
        return f"output.{suffix_override}.txt"

    # A `<test>__<variant>` allow_networking row grades its own variant.
    if (SUBTEST_VARIANT is not None
            and Path(test_dir).resolve() == SUBTEST_VARIANT["dir"]):
        return SUBTEST_VARIANT["output_path"]

    if (test_dir / "output.txt").exists():
        return "output.txt"

    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return None
    try:
        with open(toml_path, "rb") as f:
            data = tomllib.load(f)
    except Exception:
        return None
    subtests = data.get("subtests")
    if not isinstance(subtests, dict) or not subtests:
        return None

    # -2, not -1: a [subtests] table whose variants carry NO version (the
    # allow_networking tests key variants on player_options.allow_networking)
    # scores every variant -1, and a -1 start made none of them win, leaving
    # the test silently undiscovered. Ties keep the FIRST variant.
    best_version = -2
    best_output_path = None
    for variant_name, variant in subtests.items():
        if not isinstance(variant, dict):
            continue
        output_path = variant.get("output_path")
        if not output_path:
            continue
        # player_options.version may be nested or flat (player_options is a
        # sub-table). Accept both shapes.
        version = None
        po = variant.get("player_options")
        if isinstance(po, dict):
            version = po.get("version")
        if version is None:
            version = variant.get("player_options.version")
        # Treat missing version as -inf so it loses to any explicit number.
        v = int(version) if isinstance(version, (int, float)) else -1
        if v > best_version:
            best_version = v
            best_output_path = output_path
    return best_output_path


# --- Subtest variant rows -------------------------------------------------
# (s27 w2-allow-networking-subtests; generalized to player-version sets by
# slice V1 "true variant grading", 2026-11-28, SWFRecompDocs/plans/variant-grading.md)
# Two kinds of `[subtests.X]` set are graded ONE ROW PER VARIANT:
#   * allow_networking sets (avm2 allow_networking /
#     local_connection_allow_networking, avm1 allow_networking_import_assets{,2}),
#     built with -DALLOW_NETWORKING=<0 all|1 internal|2 none>;
#   * player-version sets (every variant sets `player_options.version` and
#     nothing else in player_options; ~66 from_gnash tests), built with
#     -DPLAYER_VERSION=<n>. The runtime ignores PLAYER_VERSION for now (step 2
#     of variant grading is a separate decision), so lower-version rows whose
#     golden differs from the modern player's measure real gaps.
# The variant resolve_expected_filename() picks (the highest version, ties:
# first; for networking sets the first, `all`) keeps the BARE test name as an
# alias, so every existing results key, ignore entry and history diff keeps
# meaning the same thing; each further variant is its own row
# `<test>__<variant>` (the `__` join the image axis already uses for its
# `<subtest>__<cmp>` split), graded against that variant's `output_path`.
# A third kind (s31 w1-shared-objects):
#   * named sets, where the subtests differ by preloaded/expected shared objects
#     (`initialize` writes a .sol, `reload` starts from it) or by
#     `player_options.runtime` (AIR). Every subtest must have an output_path.
#     No versions, so the bare row stays the FIRST one (`initialize`, `flash`).
# Two variants may share an output_path (gnash `output.fp9-14.txt`): they are
# still separate rows, as Ruffle runs them separately.
ALLOW_NETWORKING_LEVELS = {"all": 0, "internal": 1, "none": 2}
SUBTEST_VARIANT = None  # set while running a `<test>__<variant>` row


def _subtest_version(v):
    po = v.get("player_options")
    ver = po.get("version") if isinstance(po, dict) else None
    if ver is None:
        ver = v.get("player_options.version")
    return int(ver) if isinstance(ver, (int, float)) else None


def _subtest_runtime(v):
    po = v.get("player_options")
    return po.get("runtime") if isinstance(po, dict) else None


def graded_variants(test_dir):
    """[{name, output_path, level, version}] for a test whose `[subtests]` set
    is graded per variant (allow_networking, player-version or named sets, see
    above), in test.toml order; [] otherwise. `level` is the ALLOW_NETWORKING
    level or None; `version` the player version or None. Named sets add `air`
    and `shared_objects`."""
    toml_path = test_dir / "test.toml"
    if not toml_path.is_file():
        return []
    try:
        with open(toml_path, "rb") as f:
            subtests = tomllib.load(f).get("subtests")
    except Exception:
        return []
    if not isinstance(subtests, dict):
        return []
    net, ver = [], []
    subs = [(n, v) for n, v in subtests.items()
            if isinstance(v, dict) and v.get("output_path")]
    for vname, v in subs:
        po = v.get("player_options")
        po = po if isinstance(po, dict) else {}
        lvl = po.get("allow_networking")
        if isinstance(lvl, str) and lvl.lower() in ALLOW_NETWORKING_LEVELS:
            net.append({"name": vname, "output_path": v["output_path"],
                        "level": ALLOW_NETWORKING_LEVELS[lvl.lower()],
                        "version": None})
        version = _subtest_version(v)
        if version is not None and set(po) <= {"version"}:
            ver.append({"name": vname, "output_path": v["output_path"],
                        "level": None, "version": version})
    if net:
        return net
    if len(subs) >= 2 and len(ver) == len(subs):
        return ver
    if (len(subs) >= 2 and len(subs) == len(subtests)
            and any(isinstance(v.get("shared_objects"), dict)
                    or _subtest_runtime(v) for _, v in subs)):
        return [{"name": n, "output_path": v["output_path"],
                 "level": None, "version": None,
                 "air": _subtest_runtime(v) == "AIR",
                 "shared_objects": v.get("shared_objects") or {}}
                for n, v in subs]
    return []


def canonical_variant(test_dir):
    """Name of the graded variant the BARE row aliases (the one
    resolve_expected_filename picks), or None when the bare row grades
    output.txt or the test has no per-variant rows."""
    variants = graded_variants(test_dir)
    if not variants or (test_dir / "output.txt").exists():
        return None
    best = max(-1 if v["version"] is None else v["version"] for v in variants)
    return next(v["name"] for v in variants
                if (-1 if v["version"] is None else v["version"]) == best)


def extra_variant_rows(tests_dir, name):
    """The `<name>__<variant>` rows a discovered test adds (every graded
    variant but the one its bare row aliases), whose expected file exists."""
    test_dir = tests_dir / name
    canon = canonical_variant(test_dir)
    return [f"{name}__{v['name']}" for v in graded_variants(test_dir)
            if v["name"] != canon and (test_dir / v["output_path"]).exists()]


def split_variant_row(tests_dir, name):
    """(dir_name, variant) for a results-row name: a `<test>__<variant>` row
    maps to its test dir plus {name, output_path, level, version}; anything
    else (including a real directory such as avm1/__framework__) is
    (name, None)."""
    if (tests_dir / name).is_dir() or "__" not in name:
        return name, None
    base, vname = name.rsplit("__", 1)
    if not base or not (tests_dir / base).is_dir():
        return name, None
    for v in graded_variants(tests_dir / base):
        if v["name"] == vname:
            return base, dict(v)
    return name, None


def bare_row_variant(test_dir):
    """The graded variant dict the BARE row aliases, or None."""
    canon = canonical_variant(test_dir)
    for v in graded_variants(test_dir):
        if v["name"] == canon:
            return v
    return None


def current_row_variant(test_dir):
    """The variant the row now running grades: its own for a
    `<test>__<variant>` row, else the one the bare row aliases."""
    if (SUBTEST_VARIANT is not None
            and Path(test_dir).resolve() == SUBTEST_VARIANT.get("dir")):
        return SUBTEST_VARIANT
    return bare_row_variant(test_dir)


def variant_defines(test_dir):
    """-D flags for the graded variant's player_options (networking level,
    player version, AIR runtime)."""
    v = current_row_variant(test_dir)
    out = []
    # The gnash goldens were recorded in an untrusted player, where a movie on disk
    # may not use the network; the other suites' were recorded trusted.
    if "from_gnash" in Path(test_dir).resolve().parts:
        out.append("-DSWF_SANDBOX_LOCAL_WITH_FILE=1")
    if v is None:
        return out
    if v.get("level"):  # 0 = all = the runtime default; emit only a restriction
        out.append(f"-DALLOW_NETWORKING={v['level']}")
    if v.get("version") is not None:
        out.append(f"-DPLAYER_VERSION={v['version']}")
    if v.get("air"):
        out.append("-DSWF_RUNTIME_AIR=1")
    return out


# --- Shared objects -------------------------------------------------------
# `[shared_objects."<storage key>"]` (top level, or inside a subtest) names .sol
# files in the test dir: `load` is put in the player's storage before the run,
# `expected` is what the run should leave there. The storage is a directory in
# the build dir, handed to the runtime as SWF_SO_STORE_DIR (amf_lso.h).
# `expected` is REPORT-ONLY: the verdict goes in the row's `shared_objects`
# field and never changes its status, which stays the trace comparison.

def row_shared_objects(test_dir):
    """{storage key: {load, expected}} for the row now running."""
    toml_path = test_dir / "test.toml"
    if not toml_path.is_file():
        return {}
    try:
        with open(toml_path, "rb") as f:
            base = tomllib.load(f).get("shared_objects")
    except Exception:
        return {}
    out = {}
    variant = current_row_variant(test_dir) or {}
    for table in (base, variant.get("shared_objects")):
        if isinstance(table, dict):
            for key, cfg in table.items():
                if isinstance(cfg, dict):
                    out.setdefault(key, {}).update(cfg)
    return out


def so_store_filename(key):
    """File name of a storage key; amf_packet.c so_store_path() must agree."""
    return re.sub(rb"[^A-Za-z0-9_.-]", lambda m: b"%%%02X" % m.group()[0],
                  key.encode("utf-8")).decode("ascii")


def prepare_so_store(test_dir, store, shared_objects):
    """Create the run's storage directory with its `load` files in place."""
    shutil.rmtree(store, ignore_errors=True)  # SWF_KEEP_BUILD_DIR reuses the dir
    store.mkdir()
    for key, cfg in shared_objects.items():
        if cfg.get("load"):
            shutil.copyfile(test_dir / f"{cfg['load']}.sol",
                            store / so_store_filename(key))


def check_so_store(test_dir, store, shared_objects):
    """{key: {status, ...}} comparing the storage with each `expected` file.
    status: match | ruffle_match (equals Ruffle's own `<name>.ruffle.sol`) |
    mismatch (with both lengths and the first differing offset) | missing |
    no_fixture. `nondeterministic = true` means Flash's file varies between
    runs and only Ruffle's is shipped, so that one is compared."""
    report = {}
    for key, cfg in shared_objects.items():
        if not cfg.get("expected"):
            continue
        ruffle = test_dir / f"{cfg['expected']}.ruffle.sol"
        want_path = (ruffle if cfg.get("nondeterministic")
                     else test_dir / f"{cfg['expected']}.sol")
        if not want_path.is_file():
            report[key] = {"status": "no_fixture"}
            continue
        want = want_path.read_bytes()
        actual_path = store / so_store_filename(key)
        if not actual_path.exists():
            report[key] = {"status": "missing", "expected_size": len(want)}
            continue
        got = actual_path.read_bytes()
        if got == want:
            report[key] = {"status": "ruffle_match" if want_path == ruffle else "match"}
        elif ruffle.is_file() and got == ruffle.read_bytes():
            report[key] = {"status": "ruffle_match"}
        else:
            first = next((i for i, (a, b) in enumerate(zip(got, want)) if a != b),
                         min(len(got), len(want)))
            report[key] = {"status": "mismatch", "size": len(got),
                           "expected_size": len(want), "first_diff": first}
    return report


# Platform the per-check `filter` expressions are evaluated against. Ruffle
# evaluates them against the host's `std::env::consts` (OS/ARCH/FAMILY); our
# grading platform is CI's Linux x86_64 (lavapipe), and pinning it keeps a
# local run on any host grading exactly like CI. Override only to ask "what
# would Ruffle on <platform> require" (e.g. SWFRECOMP_IMAGE_FILTER_OS=macos).
IMAGE_FILTER_PLATFORM = {
    "os": os.environ.get("SWFRECOMP_IMAGE_FILTER_OS", "linux"),
    "arch": os.environ.get("SWFRECOMP_IMAGE_FILTER_ARCH", "x86_64"),
    "family": os.environ.get("SWFRECOMP_IMAGE_FILTER_FAMILY", "unix"),
}


def evaluate_check_filter(expr, platform=None):
    """Evaluate a Ruffle `TestExpression` (cfg-like) image-check filter.

    Grammar (the subset of `cfg_expr` Ruffle's tests use): `key = "value"`,
    `all(e, ...)`, `any(e, ...)`, `not(e)`. Keys are `os`, `arch` and
    `family`; any other predicate is an error in Ruffle
    (tests/framework/src/options/expression.rs), and raises ValueError here.
    Returns True when the check applies on `platform`.
    """
    platform = platform or IMAGE_FILTER_PLATFORM
    tokens = re.findall(r'\s*(?:([A-Za-z_][A-Za-z0-9_]*)|("(?:[^"\\]|\\.)*")|(.))', expr)
    toks = []
    for ident, string, punct in tokens:
        if ident:
            toks.append(("id", ident))
        elif string:
            toks.append(("str", string[1:-1]))
        elif punct.strip():
            toks.append(("p", punct))
    pos = 0

    def peek():
        return toks[pos] if pos < len(toks) else (None, None)

    def expect(kind, val=None):
        nonlocal pos
        k, v = peek()
        if k != kind or (val is not None and v != val):
            raise ValueError(f"Cannot parse expression {expr!r} at token {pos}")
        pos += 1
        return v

    def parse():
        name = expect("id")
        if name in ("all", "any", "not"):
            expect("p", "(")
            args = []
            while peek() != ("p", ")"):
                args.append(parse())
                if peek() == ("p", ","):
                    expect("p", ",")
                else:
                    break
            expect("p", ")")
            if name == "not":
                if len(args) != 1:
                    raise ValueError(f"not() takes one argument: {expr!r}")
                return not args[0]
            return all(args) if name == "all" else any(args)
        if peek() == ("p", "="):
            expect("p", "=")
            val = expect("str")
            if name not in platform:
                raise ValueError(f"Unknown predicate used in expression: {name}")
            return platform[name] == val
        raise ValueError(f"Unknown predicate used in expression: {name}")

    result = parse()
    if pos != len(toks):
        raise ValueError(f"Cannot parse expression {expr!r}: trailing tokens")
    return result


def compare_images(actual_path, expected_path, checks, config_error=None):
    """Compare two PNG images using Ruffle's per-pixel per-channel algorithm.

    Args:
        actual_path: Path to the actual (rendered) PNG image.
        expected_path: Path to the expected PNG image.
        checks: List of dicts with 'tolerance' (int, 0-255), 'max_outliers'
                (int) and optional 'filter' (cfg-like platform expression).
                The comparison passes only if EVERY applicable check passes
                (Ruffle's `image_test.rs::test` returns on the first failing
                check). Checks whose filter does not match the grading
                platform are skipped; if none remain, the comparison fails
                ("No checks executed"), as in Ruffle.
        config_error: set by parse_image_comparisons() for a test.toml Ruffle
                itself rejects; fails the comparison (stats still computed).

    Returns:
        (passed: bool, message: str, max_diff: int, stats: dict)

    `stats` carries the magnitude data the image-baseline report needs
    (outlier counts, mean/peak channel drift, the check that decided the
    verdict). It is always a dict; on an early bail-out (no Pillow, missing
    file, size mismatch) it holds only `error`.

    Per-check stats land in `stats["checks"]` (one dict per configured check:
    tolerance, max_outliers, outliers, passed, and filter/skipped for a
    platform-gated check), plus `failed_checks` / `applicable_checks`. The
    flat `outliers` / `max_outliers` / `tolerance` / `excess_outliers` keys
    keep their old meaning for single-check comparisons; for multi-check
    ones they name the BINDING check: on a fail, the failing check furthest
    past its budget (largest excess); on a pass, the check with the least
    slack (excess_outliers is 0).

    Algorithm (matching Ruffle):
    1. Both images are converted to RGBA.
    2. Dimensions must match exactly.
    3. Per-pixel, per-channel absolute difference is computed (4 channels: R, G, B, A).
    4. For each applicable check: count how many individual channels exceed
       the tolerance. If the count <= max_outliers, the check passes.
    5. The comparison passes only if ALL applicable checks pass.
    6. max_diff is the maximum single-channel difference across all pixels.
    """
    if not HAS_PIL:
        return (False, "Pillow not installed, skipping image comparison", 0,
                {"error": "no_pillow"})

    actual_path = Path(actual_path)
    expected_path = Path(expected_path)

    if not actual_path.exists():
        return (False, f"Actual image not found: {actual_path}", 0,
                {"error": "no_actual"})
    if not expected_path.exists():
        return (False, f"Expected image not found: {expected_path}", 0,
                {"error": "no_expected"})

    try:
        actual_img = Image.open(actual_path).convert("RGBA")
        expected_img = Image.open(expected_path).convert("RGBA")
    except Exception as e:
        return (False, f"Failed to open image: {e}", 0,
                {"error": "open_failed"})

    # Check dimensions
    if actual_img.size != expected_img.size:
        return (False,
                f"Image size mismatch: actual {actual_img.size[0]}x{actual_img.size[1]}, "
                f"expected {expected_img.size[0]}x{expected_img.size[1]}",
                0,
                {"error": "size_mismatch",
                 "actual_size": list(actual_img.size),
                 "expected_size": list(expected_img.size)})

    # Compute per-pixel per-channel absolute difference
    actual_data = actual_img.tobytes()
    expected_data = expected_img.tobytes()

    # difference_data: one byte per channel (RGBA), abs diff
    num_pixels = actual_img.size[0] * actual_img.size[1]
    difference_data = bytearray(num_pixels * 4)
    max_diff = 0
    sum_diff = 0
    nonzero_channels = 0
    for i in range(num_pixels * 4):
        d = abs(actual_data[i] - expected_data[i])
        difference_data[i] = d
        if d:
            sum_diff += d
            nonzero_channels += 1
            if d > max_diff:
                max_diff = d

    total_channels = num_pixels * 4
    stats = {
        "width": actual_img.size[0],
        "height": actual_img.size[1],
        "total_channels": total_channels,
        "max_diff": max_diff,
        "diff_channels": nonzero_channels,
        "mean_diff": round(sum_diff / total_channels, 4) if total_channels else 0.0,
    }

    # Save the difference image whenever there's something to look at.
    # Skips strict passes (max_diff=0 → an all-black PNG that adds no
    # signal); tolerance passes still get a diff written so reviewers
    # can see which pixels drift even on a "pass". When skipping, also
    # remove any stale diff PNG from a prior failing run so the on-disk
    # state reflects the current outcome. Best-effort: a failed save
    # doesn't fail the check itself.
    diff_image_path = actual_path.parent / (actual_path.stem + ".difference.png")
    if max_diff > 0:
        try:
            # Copy into a separate buffer so the outlier counter below still
            # sees the true per-channel alpha diff. Set alpha=0 on pixels
            # where every channel matches (so matching regions show through
            # transparently in viewers that composite onto a background),
            # and alpha=255 where any channel differs (so mismatches are
            # opaque and clearly visible).
            png_bytes = bytearray(difference_data)
            for px in range(num_pixels):
                base = px * 4
                if png_bytes[base] | png_bytes[base + 1] | png_bytes[base + 2] | png_bytes[base + 3]:
                    png_bytes[base + 3] = 255
                else:
                    png_bytes[base + 3] = 0
            diff_img = Image.frombytes("RGBA", actual_img.size, bytes(png_bytes))
            # Brighten RGB channels (×4 clamped) without touching alpha.
            r, g, b, a = diff_img.split()
            lut = bytes(min(x * 4, 255) for x in range(256))
            r = r.point(lut); g = g.point(lut); b = b.point(lut)
            diff_img = Image.merge("RGBA", (r, g, b, a))
            diff_img.save(str(diff_image_path))
        except Exception:
            pass
    else:
        try:
            diff_image_path.unlink()
        except FileNotFoundError:
            pass
        except Exception:
            pass

    # Grade every check -- the comparison passes only if ALL applicable checks
    # pass (Ruffle's image_test.rs returns on the first failing check; a
    # check whose `filter` excludes the grading platform is skipped). All
    # checks are evaluated, not just up to the first failure, so the stats
    # show every check's outcome.
    # Outliers at tolerance t = channels whose diff > t; one histogram of the
    # channel diffs answers every check exactly.
    hist = [0] * 256
    for d in difference_data:
        hist[d] += 1
    above = [0] * 256          # above[t] = channels with diff > t
    running = 0
    for t in range(255, -1, -1):
        above[t] = running
        running += hist[t]

    check_stats = []
    failed = []
    passed_checks = []
    for check in checks:
        tolerance = int(check["tolerance"])
        max_outliers = int(check["max_outliers"])
        cs = {"tolerance": tolerance, "max_outliers": max_outliers}
        flt = check.get("filter")
        if flt is not None:
            cs["filter"] = flt
            try:
                applies = evaluate_check_filter(flt)
            except ValueError as e:
                stats.update(checks=check_stats + [cs], error="bad_filter")
                return (False, f"Image check filter error: {e}", max_diff,
                        stats)
            if not applies:
                cs["skipped"] = True
                check_stats.append(cs)
                continue
        outliers = above[max(0, min(tolerance, 255))]
        cs["outliers"] = outliers
        cs["passed"] = outliers <= max_outliers
        check_stats.append(cs)
        (passed_checks if cs["passed"] else failed).append(cs)

    applicable = len(passed_checks) + len(failed)
    stats.update(checks=check_stats, applicable_checks=applicable,
                 failed_checks=len(failed))

    if applicable == 0:
        stats["error"] = "no_checks_executed"
        return (False, "Image comparison failed: No checks executed "
                "(every check filtered out)", max_diff, stats)

    if failed:
        # The binding check: furthest past its own budget. `excess_outliers`
        # is the near-miss axis the baseline report bins on -- how far past
        # its own budget this comparison went, not how far from zero.
        worst = max(failed, key=lambda c: c["outliers"] - c["max_outliers"])
        stats.update(outliers=worst["outliers"],
                     max_outliers=worst["max_outliers"],
                     tolerance=worst["tolerance"],
                     excess_outliers=worst["outliers"] - worst["max_outliers"])
        if config_error:
            stats["error"] = config_error
        which = (f" (check tol {worst['tolerance']}; {len(failed)} of "
                 f"{applicable} checks failed)" if applicable > 1 else "")
        return (False,
                f"Image comparison failed: {worst['outliers']} outliers exceed "
                f"limit of {worst['max_outliers']}, max difference {max_diff}"
                f"{which}",
                max_diff, stats)

    # All applicable checks passed. Headline the check with the least slack.
    tight = min(passed_checks, key=lambda c: c["max_outliers"] - c["outliers"])
    stats.update(outliers=tight["outliers"], max_outliers=tight["max_outliers"],
                 tolerance=tight["tolerance"], excess_outliers=0)
    if config_error:
        # Ruffle rejects the test.toml itself; never report a pass.
        stats["error"] = config_error
        return (False,
                f"Image comparison config error ({config_error}): Ruffle "
                f"rejects 'tolerance'/'max_outliers' alongside 'checks'",
                max_diff, stats)
    which = f" ({applicable} checks)" if applicable > 1 else ""
    return (True,
            f"Image check passed: {tight['outliers']} outliers "
            f"(limit {tight['max_outliers']}), max difference {max_diff}{which}",
            max_diff, stats)


def suite_tag():
    """Corpus-relative name of the suite currently being run.

    `TESTS_DIR` is rebound by main() from --tests-dir, so this is read at call
    time. Falls back to the bare directory name for an out-of-corpus tree
    (e.g. a scratch --tests-dir under /tmp).
    """
    swfs_root = SCRIPT_DIR / "tests" / "swfs"
    try:
        return TESTS_DIR.resolve().relative_to(swfs_root.resolve()).as_posix()
    except ValueError:
        return TESTS_DIR.name


def export_failing_images(out_dir, test_name, cmp_name, actual_png):
    """Copy one FAILING comparison's actual + difference PNG into `out_dir`.

    Layout is `out_dir/<suite>/<test>/<cmp>.{actual,difference}.png` — suite
    included because shards run several suites into one export dir and test
    names are only unique within a suite. Passing renders are deliberately not
    exported: the point of the images branch is a small, review-sized set of
    what is wrong, and 159 correct PNGs per run is neither.

    Best-effort — a failed copy must not change a test's verdict.
    """
    try:
        dest = Path(out_dir) / suite_tag() / test_name
        dest.mkdir(parents=True, exist_ok=True)
        shutil.copy2(str(actual_png), str(dest / f"{cmp_name}.actual.png"))
        diff_png = Path(actual_png).parent / (Path(actual_png).stem + ".difference.png")
        if diff_png.exists():
            shutil.copy2(str(diff_png), str(dest / f"{cmp_name}.difference.png"))
    except Exception as e:
        print(f"    [images] export failed for {test_name}/{cmp_name}: {e}")


def preprocess_input_json(src, dst, scale_factor=1.0):
    """Convert input.json to simple line-based event format. Returns wait_count.

    Mouse coordinates in input.json are in the viewport's device pixels, so they
    are divided down to stage pixels here. NOTE: the divisor should really be the
    ShowAll fit (min(VW/FW, VH/FH)) that the renderer applies, not the declared
    scale_factor. Only two tests in the corpus ship an input.json AND a
    viewport that differs from the movie box (avm2/stage_scale_factor,
    avm1/mouse_pos_with_scale_factor), and in both the fit happens to equal
    scale_factor (2.0), so the two agree today. That is a coincidence, not a
    design: a future test with fit != scale_factor and mouse input would need
    this to divide by the fit instead.
    """
    with open(src) as f:
        events = json.load(f)
    lines = []
    for evt in events:
        t = evt.get("type", "")
        if t == "Wait":
            lines.append("WAIT")
        elif t == "MouseMove":
            x, y = evt["pos"]
            lines.append(f"MOUSE_MOVE {x / scale_factor:.6f} {y / scale_factor:.6f}")
        elif t == "MouseDown":
            x, y = evt["pos"]
            btn = evt.get("btn", "Left")
            # Explicit double-click index (Ruffle automation); default 0. AVM1
            # (swf_core.c) ignores the trailing token; AVM2 reads it.
            idx = evt.get("index", 0)
            lines.append(f"MOUSE_DOWN_{btn.upper()} {x / scale_factor:.6f} {y / scale_factor:.6f} {idx}")
        elif t == "MouseUp":
            x, y = evt["pos"]
            btn = evt.get("btn", "Left")
            lines.append(f"MOUSE_UP_{btn.upper()} {x / scale_factor:.6f} {y / scale_factor:.6f}")
        elif t == "MouseWheel":
            # Ruffle uses exactly one of 'lines' or 'pixels'
            delta = evt.get('lines') or evt.get('pixels') or 0
            lines.append(f"MOUSE_WHEEL {delta}")
        elif t == "KeyDown":
            code, char, loc = ruffle_key_full(evt.get("key", 0))
            # AVM1 reads the first two (getCode, getAscii); AVM2 reads all three.
            lines.append(f"KEY_DOWN {code} {char} {loc}")
        elif t == "KeyUp":
            code, char, loc = ruffle_key_full(evt.get("key", 0))
            lines.append(f"KEY_UP {code} {char} {loc}")
        elif t == "TextInput":
            cp_raw = evt.get("codepoint", "")
            cp = ord(cp_raw[0]) if cp_raw else 0
            lines.append(f"TEXT_INPUT {cp}")
        elif t == "TextControl":
            lines.append(f"TEXT_CONTROL {evt.get('code', 'Backspace')}")
        elif t == "FocusGained":
            lines.append("FOCUSGAINED")
        elif t == "SetClipboardText":
            # Escape backslashes/newlines so multi-line clipboard text stays on
            # one line (the AVM2 parser unescapes; AVM1 single-line is
            # unaffected since it has no newline to escape).
            ct = evt.get('text', '').replace('\\', '\\\\').replace('\n', '\\n').replace('\r', '\\r')
            lines.append(f"SET_CLIPBOARD_TEXT {ct}")
        elif t == "FocusLost":
            lines.append("FOCUSLOST")
        elif t == "ImePreedit":
            text = evt.get("text", "")
            cursor = evt.get("cursor")
            cursor_from = cursor[0] if cursor else -1
            cursor_to = cursor[1] if cursor else -1
            lines.append(f"IME_PREEDIT {cursor_from} {cursor_to} {text}")
        elif t == "ImeCommit":
            text = evt.get("text", "")
            lines.append(f"IME_COMMIT {text}")
        # Skip unknown event types
    with open(dst, "w") as f:
        f.write("\n".join(lines) + "\n")
    return sum(1 for l in lines if l == "WAIT")


def preprocess_socket_json(src, dst):
    """Convert socket.json to the runtime's line-based socket script.

    Ruffle's `tests/socket-format` events map one-for-one:
        Send{payload}      -> SEND <hex>
        Receive{expected}  -> RECV <hex>
        Disconnect         -> DISCONNECT
        WaitForDisconnect  -> WAITDISCONNECT
    An empty script ([]) still writes a file: its mere existence is what makes
    connect() succeed (the mock in src/utils.c), which is exactly what
    avm1/xml_socket_connect_null needs.
    """
    with open(src) as f:
        events = json.load(f)
    lines = []
    for evt in events:
        t = evt.get("type", "")
        if t == "Send":
            lines.append("SEND " + bytes(evt.get("payload", [])).hex())
        elif t == "Receive":
            lines.append("RECV " + bytes(evt.get("expected", [])).hex())
        elif t == "Disconnect":
            lines.append("DISCONNECT")
        elif t == "WaitForDisconnect":
            lines.append("WAITDISCONNECT")
    with open(dst, "w") as f:
        f.write("".join(l + "\n" for l in lines))
    return len(lines)


SCRIPT_DIR = Path(__file__).parent
PROJECT_ROOT = SCRIPT_DIR.parent
TESTS_DIR = SCRIPT_DIR / "tests" / "swfs" / "avm1"
RECOMP_BIN = PROJECT_ROOT / "SWFRecomp" / "build" / "SWFRecomp"
RECOMP_CONFIG = SCRIPT_DIR / "_shared" / "config.toml"
SWFMODERN = PROJECT_ROOT / "SWFModernRuntime"
MAIN_C = PROJECT_ROOT / "SWFRecomp" / "wasm_wrappers" / "main.c"
DIFF_SCRIPT = PROJECT_ROOT / "scripts" / "diff_ruffle_results.py"
DAWN_INSTALL = Path(os.environ.get("DAWN_INSTALL", PROJECT_ROOT.parent / "dawn-install"))
STB_DIR = PROJECT_ROOT / "SWFRecomp" / "lib" / "stb"

# CHARID() completeness oracle. The recompiler itself re-bases a loaded child's
# character ids (see the stride comment immediately below); the harness performs
# NO substitution. The wrapper stays because this oracle keys on it: a char id
# emitted WITHOUT it is one the recompiler wrote by a path that never reached
# charId(), so it would silently keep its raw value and disagree with every id
# that moved. The oracle derives the char-id argument positions and struct field
# indices from the runtime headers and fails on any bare integer literal in one;
# see the module docstring and the CHARACTER ID WRAPPER comment in libswf/tag.h.
# Per-child character-id stride. A loaded child movie is recompiled with
# `char_id_base = movie_id * CHILD_CHAR_ID_STRIDE`, which the recompiler adds
# to EVERY character id it emits — the tag pipeline (swf.cpp's charId()) and
# the ABC/AVM2 emissions (SymbolClass registry + timeline tables) alike — so a
# child's dictionary cannot collide with its parent's.
#
# 1000, not 10000, and the ceiling that fixes it is the AVM1 dictionary:
# INITIAL_DICTIONARY_CAPACITY is 8192 (SWFModernRuntime/include/libswf/swf.h,
# whose comment already says "1000 per child SWF"), and while tag.c GROWS the
# array past that, several bounds checks compare against the CONSTANT instead
# of the growable `dictionary_capacity` — all of tag_stubs.c's
# (:414/:883/:1511, the NO_GRAPHICS build, which never grows the array at all)
# and action.c's button-MC probes (every build). A 10000 stride would put the
# FIRST child's characters past 8192 and read back as "no such character".
# The cost is a cap of 999 characters per child movie; raising it means fixing
# those checks first. See SWFRecomp-CC-history:SWFRecompDocs/status/child-charid-stride-unify.md.
CHILD_CHAR_ID_STRIDE = 1000

# append, not insert(0): stdlib must keep winning if a future scripts/
# module is ever named after one.
sys.path.append(str(PROJECT_ROOT / "scripts"))
from check_charid_wrapping import check_text as check_charid_wrapping  # noqa: E402
# Ruffle upstream test assets (expected PNGs live here)
RUFFLE_UPSTREAM = Path.home() / "CC" / "ruffle" / "tests" / "tests" / "swfs" / "avm1"

# Every suite root, in the order `--test` searches them. Mirrors the *_DIR env
# vars in .github/workflows/ruffle-tests.yml — keep the two in sync.
SUITE_DIRS = [
    "avm1",
    "regression",
    "from_shumway",
    "from_shumway/avm1",
    "from_gnash/actionscript.all",
    "from_gnash/misc-ming.all",
    "from_gnash/misc-mtasc.all",
    "from_gnash/misc-swfc.all",
    "from_gnash/misc-swfmill.all",
    # avm2 is last so bare --test=NAME collisions keep resolving to the AVM1
    # suites first while AVM2 support is being built (plan: SWFRecomp-CC-history:SWFRecompDocs/plans/avm2-support-plan.md).
    "avm2",
    "from_avmplus",
    # Small categories from the full-suite import (2026-07-24).
    "timeline",
    "text",
    "swf",
    "import_assets",
    "audio",
    "fonts",
    "visual",
    "mixed_avm",
    "stage3d",
]

# JSON result files (re-derived from TESTS_DIR in main() when --tests-dir is used)
RESULTS_DIR = TESTS_DIR / "_results"
RESULTS_FINAL = RESULTS_DIR / "results.json"
RESULTS_PREVIOUS = RESULTS_DIR / "results_previous.json"
RESULTS_CURRENT = RESULTS_DIR / "results_current.json"

SKIP = {"__framework__"}

# Directory names that the recursive test walker must never descend into.
# These hold infrastructure / CI artifacts, not runnable tests.
DISCOVERY_SKIP_DIRS = {
    "__framework__",
    "_investigation",
    "_image-test-output",
    "_results",
    "RecompiledScripts",
    "RecompiledTags",
}


def discover_tests(tests_dir, expected_filename=None, suffix_override=None):
    """Walk `tests_dir` recursively and yield each discovered test's relative
    path name (with forward-slashes) in sorted order.

    A directory is considered a test iff it contains `test.swf` and a
    resolvable expected-output file. If `expected_filename` is given it's
    used directly (back-compat). Otherwise the file is resolved per-test via
    `resolve_expected_filename(test_dir, suffix_override)`, which honors
    `output.txt` first, then a `[subtests]` block's highest-version variant.

    Walks skip any directory whose name is in `DISCOVERY_SKIP_DIRS` and stops
    descending once it has found a test (tests don't nest inside each other).
    """
    results = []

    def _has_expected(current):
        if expected_filename is not None:
            return (current / expected_filename).exists()
        resolved = resolve_expected_filename(current, suffix_override)
        return resolved is not None and (current / resolved).exists()

    def _walk(current):
        # If this directory is itself a test, record it and don't descend.
        if (current / "test.swf").exists() and _has_expected(current):
            rel = current.relative_to(tests_dir)
            rel_str = rel.as_posix()
            if rel_str and rel_str != ".":
                results.append(rel_str)
            return
        # Otherwise recurse into children.
        try:
            children = sorted(current.iterdir())
        except (NotADirectoryError, PermissionError):
            return
        for child in children:
            if not child.is_dir():
                continue
            if child.name in DISCOVERY_SKIP_DIRS:
                continue
            if child.name in SKIP:
                continue
            _walk(child)

    _walk(tests_dir)
    if expected_filename is None and not suffix_override:
        results += [row for t in results
                    for row in extra_variant_rows(tests_dir, t)]
    return sorted(results)

# Lines to filter from runtime output
BOILERPLATE_PATTERNS = [
    re.compile(r"^SWF Runtime Loaded"),
    re.compile(r"^=== SWF Execution"),
    re.compile(r"^\[HEAP\]"),
    re.compile(r"^\[Frame \d+\]"),
    re.compile(r"^\[Tag\] ShowFrame"),
    re.compile(r"^No function for frame"),
    re.compile(r"^WASM SWF Runtime"),
    re.compile(r"^This is a recompiled"),
    re.compile(r"^Call runSWF"),
    re.compile(r"^Starting SWF execution"),
]


OUTPUT_CONTEXT_LINES = 50
OUTPUT_CONTEXT_BEFORE = 5


def snippet_around_mismatch(actual, expected, max_lines=OUTPUT_CONTEXT_LINES,
                            before=OUTPUT_CONTEXT_BEFORE):
    """Return (actual_snippet, expected_snippet) centered on the first mismatch.

    Shows `before` lines of matching context, then up to max_lines - before
    lines from the mismatch onward. Adds truncation notes if trimmed.
    """
    actual_lines = actual.split("\n")
    expected_lines = expected.split("\n")

    # Find first mismatching line
    first_diff = 0
    for i in range(min(len(actual_lines), len(expected_lines))):
        if actual_lines[i] != expected_lines[i]:
            first_diff = i
            break
    else:
        # All common lines match — mismatch is due to different lengths
        first_diff = min(len(actual_lines), len(expected_lines))

    start = max(0, first_diff - before)
    end_actual = min(len(actual_lines), start + max_lines)
    end_expected = min(len(expected_lines), start + max_lines)

    def format_snippet(lines, start, end, total):
        parts = []
        if start > 0:
            parts.append(f"... ({start} lines before) ...")
        parts.extend(lines[start:end])
        remaining = total - end
        if remaining > 0:
            parts.append(f"... ({remaining} lines after) ...")
        return "\n".join(parts)

    return (format_snippet(actual_lines, start, end_actual, len(actual_lines)),
            format_snippet(expected_lines, start, end_expected, len(expected_lines)))


def get_git_sha():
    """Get the current git commit SHA, or None."""
    try:
        result = subprocess.run(
            ["git", "rev-parse", "HEAD"],
            cwd=str(PROJECT_ROOT),
            capture_output=True, text=True, timeout=5,
        )
        if result.returncode == 0:
            return result.stdout.strip()
    except Exception:
        pass
    return None


def get_num_frames(test_dir, wait_count=0, has_input=False):
    """Parse num_frames (or num_ticks) from test.toml, default 1."""
    toml_path = test_dir / "test.toml"
    declared = 1
    if toml_path.exists():
        text = toml_path.read_text()
        m = re.search(r"num_frames\s*=\s*(\d+)", text)
        if m:
            declared = int(m.group(1))
        else:
            m = re.search(r"num_ticks\s*=\s*(\d+)", text)
            if m:
                declared = int(m.group(1))
    # With frame-first event delivery, the frame runs before events are pumped.
    # After the last Wait group's events fire, one more frame tick is needed to
    # process the resulting state changes (e.g. button transitions). So use +2
    # instead of +1 when input events are present.
    min_ticks = (wait_count + 2) if has_input else (wait_count + 1)
    return max(declared, min_ticks)


def get_max_execution_duration(test_dir):
    """Parse max_execution_duration from test.toml [player_options].
    Returns duration in milliseconds, or 0 if not set."""
    toml_path = test_dir / "test.toml"
    if toml_path.exists():
        text = toml_path.read_text()
        # Match: max_execution_duration = { secs = N, nanos = N }
        m = re.search(
            r"max_execution_duration\s*=\s*\{\s*secs\s*=\s*(\d+)\s*,\s*nanos\s*=\s*(\d+)\s*\}",
            text,
        )
        if m:
            secs = int(m.group(1))
            nanos = int(m.group(2))
            return secs * 1000 + nanos // 1_000_000
    return 0


RUNTIME_AIR_OVERRIDE = None  # set while rebuilding a [subtests] variant


def get_runtime_is_air(test_dir):
    """True when test.toml sets `[player_options] runtime = "AIR"`.

    A handful of classes are AIR-only and must be INVISIBLE to a Flash Player
    runtime — `avm2/air_hidden_lookup` asserts that `getDefinitionByName` on
    `flash.net.DatagramSocket` throws, while `avm2/air_datagram_socket` (which
    sets this flag) asserts that the same class constructs. Registering them
    unconditionally trades one test for the other, so the runtime gates on
    -DSWF_RUNTIME_AIR.
    """
    if RUNTIME_AIR_OVERRIDE is not None:
        return RUNTIME_AIR_OVERRIDE
    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return False
    # The top-level table only: a `[subtests.X]` that asks for AIR says nothing
    # about the other subtests (visual/edittext/edittext_selection_color).
    try:
        with open(toml_path, "rb") as f:
            po = tomllib.load(f).get("player_options")
    except Exception:
        return False
    return isinstance(po, dict) and po.get("runtime") == "AIR"


def get_freetype_fonts(test_dir):
    """The SWF_DEVICE_FT_FONTS value (src/rendering/device_freetype.c) of a test
    whose top-level `[player_options]` says `device_font_renderer = "freetype"`:
    its [fonts.*] faces, one a line. "" for every other test."""
    try:
        with open(test_dir / "test.toml", "rb") as f:
            data = tomllib.load(f)
    except Exception:
        return ""
    if (data.get("player_options") or {}).get("device_font_renderer") != "freetype":
        return ""
    faces = [(f["family"], int(bool(f.get("bold"))), int(bool(f.get("italic"))),
              (test_dir / f["path"]).resolve())
             for f in (data.get("fonts") or {}).values()
             if isinstance(f, dict) and "family" in f and "path" in f]
    # `_sans` and its like: the first declared family of the [default_fonts] list.
    defaults = data.get("default_fonts") or {}
    for key, alias in (("sans", "_sans"), ("serif", "_serif"), ("typewriter", "_typewriter")):
        for family in defaults.get(key) or []:
            rows = [f for f in faces if f[0].lower() == family.lower()]
            faces += [(alias, *f[1:]) for f in rows]
            if rows:
                break
    return "\n".join("\t".join(map(str, f)) for f in faces)


def get_player_mode_is_release(test_dir):
    """True when test.toml sets `[player_options] mode = "Release"`.

    Ruffle's `PlayerMode` is the flashplayer / flashplayerdebugger split, and
    its test framework assumes the DEBUGGER unless a test opts out
    (`tests/framework/src/options/player.rs`:
    `.with_player_mode(self.mode.unwrap_or(PlayerMode::Debug))`) — note that
    this inverts ruffle_core's own `PlayerMode::default()`, which is Release.
    So the harness default here is Debug and the flag marks the exception.

    Observable in `Error.getStackTrace()`, which returns null in the release
    player for SWF<18 (avm2/error_stack_trace_release_swf17 renders a red
    stage for exactly that reason). Only the four
    avm2/error_stack_trace_{debug,release}_swf1{7,8} tests set the key.
    """
    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return False
    return bool(re.search(r'^\s*mode\s*=\s*"Release"\s*$',
                          toml_path.read_text(), re.MULTILINE))


def get_epsilon(test_dir):
    """Parse [approximations] epsilon from test.toml.

    Returns None when the test has NO [approximations] section (exact string
    compare), and a float (default 0.0) when it does. Matching Ruffle's test
    framework, any [approximations] section enables parse-as-f64 numeric
    comparison; epsilon 0 then means exact *double* equality, which accepts
    differently-formatted representations of the same value (e.g. the avm2
    `divide` test's "5.9820955879054e-8" vs "5.982095587905399e-8")."""
    toml_path = test_dir / "test.toml"
    if toml_path.exists():
        try:
            import tomllib
            with open(toml_path, "rb") as f:
                data = tomllib.load(f)
            if "approximations" not in data:
                return None
            approx = data.get("approximations", {})
            eps = float(approx.get("epsilon", 0.0))
            max_rel = float(approx.get("max_relative", 0.0))
            return (eps, max_rel)
        except Exception:
            text = toml_path.read_text()
            if "[approximations]" not in text:
                return None
            eps = 0.0
            max_rel = 0.0
            m = re.search(r"epsilon\s*=\s*([0-9.eE+-]+)", text)
            if m:
                eps = float(m.group(1))
            m = re.search(r"max_relative\s*=\s*([0-9.eE+-]+)", text)
            if m:
                max_rel = float(m.group(1))
            return (eps, max_rel)
    return None


def get_number_patterns(test_dir):
    """Parse [approximations] number_patterns from test.toml. Returns a list of
    compiled regex objects, or empty list if none. Each regex's capture groups
    (excluding group 0) are compared as floats with epsilon tolerance."""
    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return []
    try:
        import tomllib
        with open(toml_path, "rb") as f:
            data = tomllib.load(f)
        approx = data.get("approximations", {})
        patterns = approx.get("number_patterns", [])
        return [re.compile(p) for p in patterns]
    except Exception:
        return []


def _lines_approx_equal(actual_line, expected_line, epsilon, number_patterns=None):
    """Check if two lines are approximately equal (for numeric values).
    If `number_patterns` is provided, also try matching each regex against
    both lines and comparing capture-group values numerically (matches
    Ruffle's test framework behavior for [approximations.number_patterns])."""
    if actual_line == expected_line:
        return True
    if epsilon is None:
        # No [approximations] section: exact string compare only.
        return False
    eps, max_rel = epsilon if isinstance(epsilon, tuple) else (epsilon, 0.0)
    # Try to parse both as a single number and compare (Ruffle framework
    # semantics: absolute epsilon and/or relative epsilon; 0/0 = exact
    # double equality).
    try:
        a = float(actual_line)
        e = float(expected_line)
        if a == e:
            return True
        if abs(a - e) <= eps:
            return True
        if max_rel > 0.0 and abs(a - e) <= max_rel * max(abs(a), abs(e)):
            return True
        return False
    except (ValueError, OverflowError):
        pass
    # Try regex-based numeric comparison via [approximations.number_patterns]
    if number_patterns:
        for pattern in number_patterns:
            am = pattern.search(actual_line)
            em = pattern.search(expected_line)
            if am is None or em is None:
                continue
            if len(am.groups()) != len(em.groups()):
                continue
            try:
                eps2, max_rel2 = epsilon if isinstance(epsilon, tuple) else (epsilon or 0.0, 0.0)
                def _close(av, ev):
                    fa = float(av)
                    fe = float(ev)
                    if fa == fe or abs(fa - fe) <= eps2:
                        return True
                    return max_rel2 > 0.0 and abs(fa - fe) <= max_rel2 * max(abs(fa), abs(fe))
                groups_match = all(
                    _close(av, ev)
                    for av, ev in zip(am.groups(), em.groups())
                )
            except (ValueError, OverflowError, TypeError):
                continue
            if not groups_match:
                continue
            # Strip all matches of this pattern from both lines, then compare remainders
            stripped_a = pattern.sub("", actual_line)
            stripped_e = pattern.sub("", expected_line)
            if stripped_a == stripped_e:
                return True
    return False


def filter_output(raw_output):
    """Remove runtime boilerplate, return only trace lines."""
    lines = raw_output.split("\n")
    filtered = []
    for line in lines:
        if any(p.match(line) for p in BOILERPLATE_PATTERNS):
            continue
        filtered.append(line)

    # Strip leading/trailing blank lines
    while filtered and filtered[0].strip() == "":
        filtered.pop(0)
    while filtered and filtered[-1].strip() == "":
        filtered.pop()

    return "\n".join(filtered)


# Generated/infrastructure folders that are never a child SWF's home.
_CHILD_SCAN_SKIP_DIRS = {
    "RecompiledScripts", "RecompiledTags", "RecompiledABC",
    "_investigation", "_results", "_image-test-output", "__pycache__",
}


def _dir_is_own_test(d):
    """True when `d` is itself a discoverable test (test.swf + expected output).

    `discover_tests` needs BOTH, so a subdirectory that carries only a
    `test.swf` is not a test at all — it is a child SWF that its parent loads
    by relative path (the three under `avm2/large_preload_from_*`).
    """
    if not (d / "test.swf").exists():
        return False
    resolved = resolve_expected_filename(d, None)
    return resolved is not None and (d / resolved).exists()


def _swf_body(data):
    """Uncompressed SWF body (after the 8-byte header), or None."""
    sig = data[:3]
    try:
        if sig == b"FWS":
            return data[8:]
        if sig == b"CWS":
            return zlib.decompress(data[8:])
        if sig == b"ZWS":
            import lzma
            size = struct.unpack("<I", data[4:8])[0] - 8
            return lzma.LZMADecompressor(format=lzma.FORMAT_ALONE).decompress(
                data[12:17] + struct.pack("<Q", size) + data[17:])
    except Exception:
        return None
    return None


def embedded_swf_payloads(swf_path):
    """[(char_id, bytes)] for every DefineBinaryData whose payload is a SWF.

    `[Embed(source='x.swf', mimeType='application/octet-stream')]` compiles to
    a DefineBinaryData (tag 87) holding the whole child SWF, which the test
    hands to `Loader.loadBytes`. The runtime already resolves loadBytes by
    matching the payload's size against the child-movie registry, so such a
    payload only needs to be recompiled like any on-disk child
    (from_shumway/as3-loader/LoaderLoadBytesTest embeds a Loadee.swf the test
    directory does not ship).
    """
    try:
        body = _swf_body(Path(swf_path).read_bytes())
    except OSError:
        return []
    if not body:
        return []
    nbits = body[0] >> 3
    pos = (5 + 4 * nbits + 7) // 8 + 4  # RECT + frame rate + frame count
    out = []
    while pos + 2 <= len(body):
        code_len = struct.unpack("<H", body[pos:pos + 2])[0]
        pos += 2
        code, length = code_len >> 6, code_len & 0x3F
        if length == 0x3F:
            if pos + 4 > len(body):
                break
            length = struct.unpack("<I", body[pos:pos + 4])[0]
            pos += 4
        tag = body[pos:pos + length]
        pos += length
        if code == 0:
            break
        # DefineBinaryData: u16 char id, u32 reserved, payload.
        if code == 87 and len(tag) > 14 and tag[6:9] in (b"FWS", b"CWS", b"ZWS"):
            out.append((struct.unpack("<H", tag[:2])[0], bytes(tag[6:])))
    return out


def swz_payload(data):
    """The SWF inside a signed `.swz` (a DER CMS SignedData wrapper), or None.

    Mirrors Ruffle's `swf::read::extract_swz` and the runtime's `swz_unwrap`:
    ContentInfo { OID, [0] SignedData { version, digests, { OID, [0] OCTET
    STRING } } }. The signature is not checked.
    """
    def elements(pos, end):
        while pos + 2 <= end:
            tag, length = data[pos], data[pos + 1]
            pos += 2
            if length & 0x80:
                n = length & 0x7F
                if n == 0 or n > 4 or pos + n > end:
                    return
                length = int.from_bytes(data[pos:pos + n], "big")
                pos += n
            if pos + length > end:
                return
            yield tag, pos, pos + length
            pos += length

    try:
        outer = next(elements(0, len(data)))
        wrap = next(e for e in elements(*outer[1:]) if e[0] == 0xA0)
        signed = next(elements(*wrap[1:]))
        content = list(elements(*signed[1:]))[2]
        explicit = list(elements(*content[1:]))[1]
        tag, start, end = next(elements(*explicit[1:]))
    except (StopIteration, IndexError):
        return None
    payload = bytes(data[start:end])
    if tag != 0x04 or payload[:3] not in (b"FWS", b"CWS", b"ZWS"):
        return None
    return payload


def find_child_swfs(test_dir, extract_dir=None):
    """Find child .swf/.png/.jpg files (non-test.swf) in a test directory.

    Recurses into subdirectories (loader-arc tranche 8): four Loader tests keep
    their children under `child/` or `loader_domain_child/` and load them by
    relative path. A subdirectory that holds its own `test.swf` AND an
    expected-output file is a SEPARATE test, not a child, and is pruned — as
    are our own generated output folders. A `test.swf` with no expected output
    is NOT a test (`discover_tests` needs both), so it is a child like any
    other: `avm2/large_preload_from_url/large_bytearray/test.swf` and the two
    under `avm2/large_preload_from_bytes/` are the only three in the corpus,
    and each is the very SWF its parent loads by relative path.

    Ordering is by path relative to the test dir, so a flat test's list — and
    therefore every movie_id, char_id_base and symbol prefix derived from it —
    is exactly what it was before the recursion landed.
    """
    children = []
    image_exts = {".png", ".jpg", ".jpeg"}
    for dirpath, dirnames, filenames in os.walk(test_dir):
        here = Path(dirpath)
        dirnames[:] = sorted(
            d for d in dirnames
            if d not in _CHILD_SCAN_SKIP_DIRS
            and not _dir_is_own_test(here / d))
        for name in sorted(filenames):
            f = here / name
            if f.suffix == ".swf" and f != test_dir / "test.swf":
                children.append(f)
            elif f.suffix.lower() in image_exts:
                children.append(f)
    children.sort(key=lambda p: p.relative_to(test_dir).as_posix())

    # SWFs embedded in test.swf (see embedded_swf_payloads). Written to the
    # caller's per-run build dir — never into the test directory, so nothing
    # appears in `git status` and a re-run starts from scratch — and appended
    # AFTER the on-disk children so their movie ids are unchanged. A payload
    # that is byte-identical to a child already on disk is skipped: two
    # same-size registry entries would make loadBytes' size match ambiguous
    # (avm2/loader_loadbytes_events, avm2/large_preload_from_bytes ship their
    # embedded SWFs as files too).
    if extract_dir is not None:
        on_disk = set()
        for c in children:
            if c.suffix == ".swf":
                try:
                    on_disk.add(hashlib.sha256(c.read_bytes()).hexdigest())
                except OSError:
                    pass
        for char_id, payload in embedded_swf_payloads(test_dir / "test.swf"):
            digest = hashlib.sha256(payload).hexdigest()
            if digest in on_disk:
                continue
            on_disk.add(digest)
            out = Path(extract_dir) / f"embedded_binarydata_{char_id}.swf"
            if not out.exists() or out.read_bytes() != payload:
                out.write_bytes(payload)
            children.append(out)
        # A signed `.swz` beside test.swf: the wrapper itself stays a data file
        # (URLLoader fetches it), and the SWF inside it is what
        # Loader.loadBytes runs (avm2/swz, avm2/loader_applicationDomain).
        for swz in sorted(Path(test_dir).glob("*.swz")):
            payload = swz_payload(swz.read_bytes())
            if payload is None:
                continue
            digest = hashlib.sha256(payload).hexdigest()
            if digest in on_disk:
                continue
            on_disk.add(digest)
            out = Path(extract_dir) / f"{swz.stem.replace('.', '_')}_swz.swf"
            if not out.exists() or out.read_bytes() != payload:
                out.write_bytes(payload)
            children.append(out)
    return children


def _child_key(test_dir, child_swf):
    """Registry key for a child SWF: its path relative to the test dir, POSIX.

    This is what the test's own URL says (`"child/child.swf"`), what
    `MovieEntry.filename` stores, and what the C symbol prefix is derived from.
    A flat child keys as its bare filename, exactly as before.
    """
    try:
        return child_swf.relative_to(test_dir).as_posix()
    except ValueError:
        return child_swf.name


def recompile_child_swf(swf_path, output_dir, symbol_prefix="", char_id_base=0,
                        curve_tol=None):
    """Recompile a child SWF into output_dir. Returns True on success.

    symbol_prefix/char_id_base (loader-arc tranche 6) are handed to the
    recompiler so an AVM2 child's RecompiledABC/ can be linked alongside the
    parent's: every exported symbol and emitted file name gains the prefix and
    every character id is offset by the base. Both default to the empty/zero
    value, which reproduces the pre-tranche-6 output exactly.
    """
    # Create a temp dir with the child SWF as test.swf
    with tempfile.TemporaryDirectory(prefix="swf_child_") as tmpdir:
        tmp = Path(tmpdir)
        shutil.copy2(swf_path, tmp / "test.swf")
        # The child needs its OWN config (the shared one has no per-child
        # keys), so write it rather than passing RECOMP_CONFIG's path.
        cfg = RECOMP_CONFIG.read_text()
        # `child_movie` on EVERY child, prefixed or not: it is what stops the
        # dead-payload skip (skip_avm1_payload) from dropping an AS3 child's
        # AVM1-side bitmap/sound payload, which the loader's init_func call
        # still needs. An AVM1 parent's children get no symbol_prefix, so the
        # prefix alone would not have covered exactly the seam it exists for
        # (regression/avm1_parent_as3_child_payload).
        extra = ['child_movie = true']
        if symbol_prefix or char_id_base:
            extra.append(f'symbol_prefix = "{symbol_prefix}"')
            extra.append(f'char_id_base = {char_id_base}')
        cfg = cfg.replace(
            'output_scripts_folder = "RecompiledScripts"',
            'output_scripts_folder = "RecompiledScripts"\n' + '\n'.join(extra))
        child_cfg = tmp / "config.toml"
        child_cfg.write_text(cfg)
        try:
            # A loaded child renders at its parent's quality: same timeline
            # curve tolerance as the parent (get_curve_tol_twips).
            child_env = dict(os.environ)
            if curve_tol is not None:
                child_env["SWFRECOMP_CURVE_TOL_TWIPS"] = curve_tol
            proc = subprocess.Popen(
                ["bash", "-c", "ulimit -v 4194304; exec \"$@\"", "--",
                 str(RECOMP_BIN), str(child_cfg)],
                cwd=str(tmp),
                env=child_env,
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
            )
            proc.communicate(timeout=30)
            if proc.returncode != 0:
                return False
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
            return False

        # Copy generated files to output_dir
        for folder in ["RecompiledScripts", "RecompiledTags", "RecompiledABC"]:
            src = tmp / folder
            dst = output_dir / folder
            if src.exists():
                dst.mkdir(exist_ok=True)
                for f in src.iterdir():
                    if f.suffix in (".c", ".h"):
                        shutil.copy2(f, dst)
    return True


def decompressed_swf_bytes(swf_path):
    """Return a SWF's DECOMPRESSED image (FWS header + body), or None.

    `LoaderInfo.bytes` is the uncompressed movie, so a CWS/ZWS file's byte
    count there is the header's declared file length, not the file size on
    disk (loader_events: an 893-byte CWS reports bytes.length == 1490 with
    bytesTotal == 893). An already-uncompressed FWS is returned verbatim.
    """
    try:
        raw = swf_path.read_bytes()
    except OSError:
        return None
    if len(raw) < 8:
        return None
    sig = raw[0:3]
    if sig == b"FWS":
        return raw
    if sig == b"CWS":
        try:
            body = zlib.decompress(raw[8:])
        except zlib.error:
            return None
    elif sig == b"ZWS":
        try:
            import lzma
            # SWF LZMA: 4-byte compressed length, 5-byte props, then the
            # stream with no end marker and no size field.
            props = raw[12:17]
            dec = lzma.LZMADecompressor(
                format=lzma.FORMAT_RAW,
                filters=[lzma._decode_filter_properties(lzma.FILTER_LZMA1, props)])
            body = dec.decompress(raw[17:])
        except Exception:
            return None
    else:
        return None
    return b"FWS" + raw[3:8] + body


def generate_root_swf_bytes(test_dir, build_dir):
    """Emit `root_swf_bytes.c` — the ROOT movie's own decompressed image.

    `LoaderInfo.bytes` on the root/stage LoaderInfo returns the movie's
    decompressed image (Ruffle `loader_info.rs::get_bytes` -> `root.data()`),
    which is what `avm2/loaderinfo_quine` prints. The runtime already knows how
    to hand a ByteArray back (`avm2_display.c::li_get_bytes`); the only thing
    missing was a generated symbol carrying the root movie's bytes, so this
    writes one and `avm2_display.c` picks it up through a weak default.

    The gate is load-bearing: the corpus is 4478 test SWFs / 70.4 MB
    decompressed, and emitting all of them as C initializer lists is ~280 MB of
    generated source. Only embed when the decompressed image contains the ASCII
    substring b"bytes" (any ABC that names the `bytes` property has it in its
    string pool) — 61 of 2468 AVM2 tests, ~1.8 MB — plus a hard 512 KB cap. A
    false negative just degrades to the old empty-ByteArray behaviour.

    The file is always written (with null/0 when the gate says skip) so the
    generated source set has the same shape for every test.
    """
    data = None
    swf = test_dir / "test.swf"
    if swf.exists():
        img = decompressed_swf_bytes(swf)
        if img and b"bytes" in img and len(img) <= 512 * 1024:
            data = img
    lines = ["// Auto-generated: root movie image for LoaderInfo.bytes."]
    if data:
        lines.append("static const unsigned char root_swf_bytes_data[] = {")
        for i in range(0, len(data), 16):
            lines.append("    " + "".join(f"{b}," for b in data[i:i + 16]))
        lines.append("};")
        lines.append("const unsigned char* g_root_swf_bytes = root_swf_bytes_data;")
        lines.append(f"unsigned int g_root_swf_bytes_len = {len(data)};")
    else:
        lines.append("const unsigned char* g_root_swf_bytes = 0;")
        lines.append("unsigned int g_root_swf_bytes_len = 0;")
    (build_dir / "root_swf_bytes.c").write_text("\n".join(lines) + "\n")


def _sanitize_prefix(filename):
    """Convert a filename like 'target.swf' to a C-safe identifier prefix like 'target'."""
    name = filename.rsplit(".", 1)[0]  # strip extension
    name = re.sub(r'[^a-zA-Z0-9]', '_', name)
    # C identifiers can't start with a digit
    if name and name[0].isdigit():
        name = "m_" + name
    return name


def _detect_image_child(swf_path):
    """Check if a .swf file is actually an image (PNG/JPEG). Returns (width, height) or None."""
    try:
        with open(swf_path, "rb") as f:
            header = f.read(32)
        if len(header) < 8:
            return None
        # PNG: magic bytes 89 50 4E 47 0D 0A 1A 0A, IHDR at offset 8
        if header[:8] == b'\x89PNG\r\n\x1a\n':
            if len(header) >= 24:
                import struct
                width = struct.unpack(">I", header[16:20])[0]
                height = struct.unpack(">I", header[20:24])[0]
                return (width, height)
        # JPEG: magic FF D8 FF
        if header[:3] == b'\xff\xd8\xff':
            # Parse JPEG markers to find SOF0/SOF2 for dimensions
            with open(swf_path, "rb") as f:
                import struct
                f.read(2)  # skip SOI
                while True:
                    marker = f.read(2)
                    if len(marker) < 2:
                        break
                    if marker[0] != 0xFF:
                        break
                    m = marker[1]
                    if m in (0xC0, 0xC2):  # SOF0 or SOF2
                        seg = f.read(7)
                        if len(seg) >= 7:
                            height = struct.unpack(">H", seg[3:5])[0]
                            width = struct.unpack(">H", seg[5:7])[0]
                            return (width, height)
                    elif m == 0xD9:  # EOI
                        break
                    elif m == 0xDA:  # SOS — no SOF found
                        break
                    else:
                        seg_len_raw = f.read(2)
                        if len(seg_len_raw) < 2:
                            break
                        seg_len = struct.unpack(">H", seg_len_raw)[0]
                        f.seek(seg_len - 2, 1)
    except (OSError, struct.error):
        pass
    return None


def generate_malformed_movie_file(child_swf_name, build_dir, file_size,
                                  raw_bytes, movie_id=1):
    """Generate a MovieEntry shell for a sibling .swf the recompiler can't read.

    An empty or garbage "SWF" has no frames to emit, so `recompile_child_swf`
    fails and — before this — no registry entry existed at all, which made
    `loader_resolve_url` miss and the AVM2 `Loader.load` stay silent. Flash
    instead fetches the bytes, fails to sniff them, and raises IOError #2124
    ("Loaded file is an unknown type") — see from_shumway/as3-loader/bug1157243.
    The shell carries only what that path reads: the filename it is keyed on,
    the byte count for the progress events, and the raw bytes the runtime
    sniffs (`avm2_display.c loader_resolve_url`). frame_funcs/init_func are
    NULL because nothing may ever execute this "movie".

    AVM2 parents only: an AVM1 `loadMovie` of a bad .swf must keep failing with
    `getBytesTotal() == -1` (avm1/movieclip_state_values pins exactly that for
    its own two header-less .swf files), and AVM1 reads the same registry.
    """
    prefix = _sanitize_prefix(child_swf_name)
    lines = []
    lines.append(f"// Auto-generated malformed-SWF MovieEntry for {child_swf_name}")
    lines.append("#include <libswf/swf.h>")
    lines.append("")
    raw_ptr, raw_len = "NULL", 0
    if raw_bytes:
        raw_len = len(raw_bytes)
        lines.append(f"static const u8 {prefix}_raw_bytes[] = {{")
        for i in range(0, raw_len, 16):
            lines.append("    " + "".join(f"{b}," for b in raw_bytes[i:i + 16]))
        lines.append("};")
        raw_ptr = f"{prefix}_raw_bytes"
    lines.append(f"MovieEntry {prefix}_movie_entry = {{")
    lines.append(f'    .filename = "{child_swf_name}",')
    lines.append(f"    .frame_funcs = NULL,")
    lines.append(f"    .init_func = NULL,")
    lines.append(f"    .swf_version = 0,")
    lines.append(f"    .frame_count = 0,")
    lines.append(f"    .stage_width = 0,")
    lines.append(f"    .stage_height = 0,")
    lines.append(f"    .file_size = {file_size},")
    lines.append(f"    .movie_id = {movie_id},")
    lines.append(f"    .transform_data_ptr = NULL,")
    lines.append(f"    .raw_bytes = {raw_ptr},")
    lines.append(f"    .raw_bytes_len = {raw_len},")
    lines.append(f"}};")
    out_path = build_dir / f"movie_{prefix}.c"
    out_path.write_text("\n".join(lines))
    return prefix


def generate_image_movie_file(child_swf_name, build_dir, image_width, image_height, file_size, movie_id=1):
    """Generate a synthetic MovieEntry C file for an image loaded via loadMovie.

    Image MovieEntries have swf_version=0 to signal the runtime that this is an
    image load (not a real SWF). The runtime uses stage_width/stage_height as the
    image dimensions.
    """
    prefix = _sanitize_prefix(child_swf_name)
    lines = []
    lines.append(f"// Auto-generated image MovieEntry for {child_swf_name}")
    lines.append("#include <libswf/swf.h>")
    lines.append("")
    lines.append(f"static void {prefix}_tagInit(SWFAppContext* app_context) {{ (void)app_context; }}")
    lines.append(f"static void {prefix}_frame0(SWFAppContext* app_context) {{ (void)app_context; }}")
    lines.append(f"static frame_func {prefix}_frame_funcs[] = {{ {prefix}_frame0, NULL }};")
    lines.append("")
    lines.append(f"MovieEntry {prefix}_movie_entry = {{")
    lines.append(f'    .filename = "{child_swf_name}",')
    lines.append(f"    .frame_funcs = {prefix}_frame_funcs,")
    lines.append(f"    .init_func = {prefix}_tagInit,")
    lines.append(f"    .swf_version = 0,")  # 0 = image (not a real SWF)
    lines.append(f"    .frame_count = 1,")
    lines.append(f"    .stage_width = {image_width},")
    lines.append(f"    .stage_height = {image_height},")
    lines.append(f"    .file_size = {file_size},")
    lines.append(f"    .movie_id = {movie_id},")
    lines.append(f"    .transform_data_ptr = NULL,")
    lines.append(f"}};")
    out_path = build_dir / f"movie_{prefix}.c"
    out_path.write_text("\n".join(lines))
    return prefix


# Arrays of draws.c that only some builds have: the condition SWF::finishTags
# (SWFRecomp/src/swf.cpp) puts around each.
_SCAN_GUARD = ("(defined(MSAA_SAMPLES) && MSAA_SAMPLES == 1) || defined(OFFSCREEN_RENDER)"
               " || (HIGH_SCAN + 0)")
CHILD_ARRAY_GUARDS = {
    "fill_run_data": _SCAN_GUARD,
    "stroke_path_data": _SCAN_GUARD,
    "glyph_path_index": _SCAN_GUARD,
    "glyph_path_data": _SCAN_GUARD,
    "morph_run_data": _SCAN_GUARD,
    "morph_paint_data": _SCAN_GUARD,
}


def generate_child_movie_file(child_swf_name, child_recomp_dir, build_dir, swf_file_size=0, movie_id=1, string_id_offset=0, is_prelude=False, avm2_tables_symbol=None, swf_bytes=None, raw_bytes=None):
    """Generate a self-contained C file for a child SWF movie.

    Reads the recompiled C files from child_recomp_dir and generates a single
    movie_<prefix>.c file in build_dir that wraps all symbols with a unique prefix.
    Returns the prefix used, or None on failure.

    movie_id: unique ID for this child movie (1, 2, 3, ...). Used for per-movie
    export table isolation. Char ids are offset by movie_id * CHILD_CHAR_ID_STRIDE
    to avoid dictionary collisions with the parent movie — but the RECOMPILER
    does that (it was handed the base as `[input] char_id_base`), not this
    function; all this function checks is that every emitted id went through
    charId() and so actually moved.
    """
    prefix = _sanitize_prefix(child_swf_name)

    # Read the child's constants.h to extract SWF_VERSION and frame dimensions
    constants_h = child_recomp_dir / "RecompiledTags" / "constants.h"
    swf_version = 8
    frame_width = 550
    frame_height = 400
    frame_count_val = 1
    child_bitmap_count = 0
    if constants_h.exists():
        text = constants_h.read_text(errors="replace")
        m = re.search(r"#define\s+SWF_VERSION\s+(\d+)", text)
        if m:
            swf_version = int(m.group(1))
        m = re.search(r"#define\s+FRAME_WIDTH\s+(\d+)", text)
        if m:
            frame_width = int(m.group(1))
        m = re.search(r"#define\s+FRAME_HEIGHT\s+(\d+)", text)
        if m:
            frame_height = int(m.group(1))
        m = re.search(r"#define\s+BITMAP_COUNT\s+(\d+)", text)
        if m:
            child_bitmap_count = int(m.group(1))

    # Read the child's out.h to extract FRAME_COUNT and script declarations
    out_h = child_recomp_dir / "RecompiledScripts" / "out.h"
    script_funcs = []
    if out_h.exists():
        text = out_h.read_text(errors="replace")
        m = re.search(r"#define\s+FRAME_COUNT\s+(\d+)", text)
        if m:
            frame_count_val = int(m.group(1))
        for m in re.finditer(r"void\s+([a-zA-Z_]\w+)\(", text):
            fname = m.group(1)
            if fname not in script_funcs:
                script_funcs.append(fname)

    # Read the child's script_decls.h for all user-defined functions
    # (func2_*, func_anonymous_*, func_* etc.)
    user_funcs = []  # list of (name, full_declaration_line)
    script_decls = child_recomp_dir / "RecompiledScripts" / "script_decls.h"
    if script_decls.exists():
        text = script_decls.read_text(errors="replace")
        # Match function declarations like:
        # ActionVar func2_getGlobal_0(SWFAppContext* ...)
        # ActionVar func_anonymous_0(SWFAppContext* ...)
        # void func_something(SWFAppContext* ...)
        for m in re.finditer(r'\b(func2?_[a-zA-Z_][a-zA-Z0-9_]*)\s*\(', text):
            fname = m.group(1)
            if fname not in user_funcs:
                user_funcs.append(fname)

    # Read the child's script_defs.c to get string definitions and function implementations
    script_defs_path = child_recomp_dir / "RecompiledScripts" / "script_defs.c"
    str_defs = []
    str_names = []  # all str_N identifiers (both pointer and buffer types)
    max_string_id = 0
    script_defs_source = ""
    if script_defs_path.exists():
        script_defs_source = script_defs_path.read_text(encoding="latin-1")
        for m in re.finditer(r'char\*\s+(str_\d+)\s*=\s*(".*?")\s*;', script_defs_source):
            str_defs.append((m.group(1), m.group(2)))
        # Also find buffer-type strings: char str_15[17];
        for m in re.finditer(r'\b(str_\d+)\b', script_defs_source):
            if m.group(1) not in str_names:
                str_names.append(m.group(1))
        for m in re.finditer(r"#define\s+MAX_STRING_ID\s+(\d+)", script_defs_source):
            max_string_id = max(max_string_id, int(m.group(1)))

    # Read the child's script_N.c files (exclude script_defs.c — handled above)
    script_sources = {}
    scripts_dir = child_recomp_dir / "RecompiledScripts"
    if scripts_dir.exists():
        for f in sorted(scripts_dir.iterdir()):
            if (f.name.startswith("script_") and f.suffix == ".c"
                    and f.name != "script_defs.c"):
                script_sources[f.name] = f.read_text(encoding="latin-1")

    # Read the child's tagMain.c
    tag_main = child_recomp_dir / "RecompiledTags" / "tagMain.c"
    tag_main_text = ""
    if tag_main.exists():
        tag_main_text = tag_main.read_text(encoding="latin-1")

    # Build a list of all symbols that need prefixing
    all_renames = {}  # old_name -> new_name
    for str_name in str_names:
        all_renames[str_name] = f'{prefix}_{str_name}'
    for str_name, _ in str_defs:
        all_renames[str_name] = f'{prefix}_{str_name}'
    for func_name in script_funcs:
        all_renames[func_name] = f'{prefix}_{func_name}'
    for func_name in user_funcs:
        all_renames[func_name] = f'{prefix}_{func_name}'
    # Detect sprite_N_frame_*, button_*, and clip_actions_* symbols in tagMain
    if tag_main_text:
        for m in re.finditer(r'\b(sprite_\d+_frame_(?:funcs|\d+))\b', tag_main_text):
            sym = m.group(1)
            if sym not in all_renames:
                all_renames[sym] = f'{prefix}_{sym}'
        for m in re.finditer(r'\b(button_\d+_\w+)\b', tag_main_text):
            sym = m.group(1)
            if sym not in all_renames:
                all_renames[sym] = f'{prefix}_{sym}'
        for m in re.finditer(r'\b(clip_actions_\d+)\b', tag_main_text):
            sym = m.group(1)
            if sym not in all_renames:
                all_renames[sym] = f'{prefix}_{sym}'

    # draws.c arrays referenced from tagMain (passed by raw pointer to draw/define
    # tags). Each child must own its prefixed copy so they don't collide.
    DRAWS_ARRAY_NAMES = (
        "shape_data", "transform_data", "color_data", "uninv_mat_data",
        "gradient_data", "bitmap_data", "glyph_data", "text_data",
        "text_char_codes", "cxform_data", "morph_end_shape_data",
        "morph_end_color_data", "sound_data", "path_data", "bitmap_descs",
    )
    if tag_main_text:
        for arr_name in DRAWS_ARRAY_NAMES:
            if re.search(rf'\b{arr_name}\b', tag_main_text):
                all_renames[arr_name] = f'{prefix}_{arr_name}'

    # Build a single compiled regex for all renames (single-pass replacement)
    # Match known symbol prefixes and check against rename dict in callback
    if all_renames:
        _rename_pattern = re.compile(
            r'\b(str_\d+|script_\d+|func2?_\w+|button_\d+_\w+'
            r'|clip_action(?:s)?_\d+|sprite_\d+_frame_\w+'
            r'|shape_data|transform_data|color_data|uninv_mat_data'
            r'|gradient_data|bitmap_data|glyph_data|text_data'
            r'|text_char_codes|cxform_data|morph_end_shape_data'
            r'|morph_end_color_data|sound_data|path_data|bitmap_descs)\b')
        _renames = all_renames  # capture for closure

        def apply_renames(text):
            """Apply all symbol renames to a block of C code (single pass)."""
            def _repl(m):
                sym = m.group(1)
                return _renames.get(sym, sym)
            return _rename_pattern.sub(_repl, text)
    else:
        def apply_renames(text):
            return text

    # Offset string_ids in PUSH_STR_ID calls to avoid var_array collisions
    # between parent and child movies. The third argument is the string_id.
    _sid_offset = string_id_offset
    if _sid_offset > 0:
        _push_str_id_pattern = re.compile(
            r'PUSH_STR_ID\(([^,]+),\s*([^,]+),\s*(\d+)\)')
        def apply_string_id_offset(text):
            def _offset_sid(m):
                name, length, sid = m.group(1), m.group(2), int(m.group(3))
                return f'PUSH_STR_ID({name}, {length}, {sid + _sid_offset})'
            return _push_str_id_pattern.sub(_offset_sid, text)
    else:
        def apply_string_id_offset(text):
            return text

    # Generate the combined wrapper file
    lines = []
    lines.append(f"// Auto-generated movie wrapper for {child_swf_name}")
    lines.append(f"// Prefix: {prefix}_")
    lines.append("")
    lines.append("#include <recomp.h>")
    lines.append("#include <setjmp.h>")
    lines.append("#include <string.h>")
    lines.append("#include <stackvalue.h>")
    lines.append("#include <variables.h>")
    lines.append("#include <actionmodern/action.h>")
    # Phase A side table type (SpriteFrameScriptEntry) is referenced by
    # the child's tagMain.c emission (renamed per-prefix). The include
    # is stripped from child sources; the wrapper has to provide it.
    lines.append("#include <sprite_frame_scripts.h>")
    lines.append("")

    # Forward declarations for all strings and functions
    ptr_str_names = {s for s, _ in str_defs}
    for str_name, _ in str_defs:
        lines.append(f"extern char* {prefix}_{str_name};")
    for str_name in str_names:
        if str_name not in ptr_str_names:
            lines.append(f"extern char {prefix}_{str_name}[];")
    for func_name in script_funcs:
        lines.append(f"void {prefix}_{func_name}(SWFAppContext* app_context);")
    for func_name in user_funcs:
        lines.append(f"// Forward decl: {prefix}_{func_name}")
    # Forward declarations for button and clip_actions arrays from tagMain
    if tag_main_text:
        for m in re.finditer(r'^frame_func\s+(button_\d+_state_funcs)\s*\[\]', tag_main_text, re.MULTILINE):
            lines.append(f"extern frame_func {prefix}_{m.group(1)}[];")
        for m in re.finditer(r'^ButtonAction\s+(button_\d+_actions)\s*\[\]', tag_main_text, re.MULTILINE):
            lines.append(f"extern ButtonAction {prefix}_{m.group(1)}[];")
        for m in re.finditer(r'^ButtonHitRecord\s+(button_\d+_hits)\s*\[\]', tag_main_text, re.MULTILINE):
            lines.append(f"extern ButtonHitRecord {prefix}_{m.group(1)}[];")
        for m in re.finditer(r'^ClipAction\s+(clip_actions_\d+)\s*\[\]', tag_main_text, re.MULTILINE):
            lines.append(f"extern ClipAction {prefix}_{m.group(1)}[];")
    # Forward declarations for any draws.c arrays referenced from tagMain.
    # The actual definitions are appended later (extracted from child draws.c).
    _draws_extern_types = {
        "shape_data": "u32", "transform_data": "float", "color_data": "float",
        "uninv_mat_data": "float", "gradient_data": "u8", "bitmap_data": "u8",
        "glyph_data": "u32", "text_data": "u32", "text_char_codes": "u16",
        "cxform_data": "float", "morph_end_shape_data": "float",
        "morph_end_color_data": "float", "sound_data": "u8", "path_data": "float",
        "bitmap_descs": "u32",
    }
    for arr_name in DRAWS_ARRAY_NAMES:
        if arr_name in all_renames:
            ctype = _draws_extern_types[arr_name]
            lines.append(f"extern {ctype} {prefix}_{arr_name}[];")
    lines.append("")

    # Include script_defs.c content (string definitions + function implementations)
    if script_defs_source:
        modified = script_defs_source
        # Remove #include lines and #define MAX_STRING_ID
        modified = re.sub(r'#include\s+[<"].*?[>"]\s*\n', '', modified)
        modified = re.sub(r'#define\s+MAX_STRING_ID\s+\d+\s*\n?', '', modified)
        # Apply all symbol renames and string_id offsets
        modified = apply_renames(modified)
        modified = apply_string_id_offset(modified)
        lines.append(modified)
    lines.append("")

    # Script function implementations
    for fname, source in script_sources.items():
        modified = source
        # Remove #include lines
        modified = re.sub(r'#include\s+[<"].*?[>"]\s*\n', '', modified)
        # Apply all symbol renames and string_id offsets
        modified = apply_renames(modified)
        modified = apply_string_id_offset(modified)
        lines.append(modified)
        lines.append("")

    # The child's character ids are ALREADY re-based when they get here: the
    # recompiler was handed `char_id_base = movie_id * CHILD_CHAR_ID_STRIDE`
    # and swf.cpp's charId() added it to every character id it emitted, on the
    # tag side and the ABC/AVM2 side alike. The harness used to do the tag half
    # itself — first with one `re.sub` per emitted call name, then with a
    # single substitution keyed on the CHARID() token — and that is what left
    # the two halves on DIFFERENT strides. Nothing is rewritten here now.
    #
    # What survives is the completeness check. `CHARID()` is still emitted (it
    # is the identity macro in SWFModernRuntime/include/libswf/tag.h) precisely
    # so this oracle has something to key on: a character id emitted WITHOUT
    # the wrapper is one charId() never saw, so it kept its raw value and
    # silently disagrees with every id in the movie that moved. tagMain.c is
    # the only generated file that carries character ids (the
    # RecompiledScripts/ bytecode translation emits none, and draws.c is raw
    # payload bytes).
    if tag_main_text:
        ok, problems = check_charid_wrapping(tag_main_text)
        if not ok:
            raise RuntimeError(
                "child movie %s: character ids in tagMain.c are not all "
                "wrapped in CHARID(), so they did not go through charId() and "
                "were NOT re-based with the rest of the movie — which leaves "
                "it internally inconsistent. Wrap the emission site in "
                "SWFRecomp/src/swf.cpp with charId(). Offenders:\n  %s"
                % (prefix, "\n  ".join(problems)))

    # Frame functions from tagMain.c
    if tag_main_text:
        modified = tag_main_text
        # Remove includes
        modified = re.sub(r'#include\s+[<"].*?[>"]\s*\n', '', modified)
        # Remove FrameLabelEntry typedef (already defined in runtime)
        modified = re.sub(
            r'// Frame labels.*?size_t frame_label_count = \d+;',
            '', modified, flags=re.DOTALL)
        # Strip `quit_swf = 1;` — the recompiler emits this in the last frame of
        # single-/few-frame movies to terminate the test, but for a child SWF
        # it would also stop the parent's frame loop.
        modified = re.sub(r'\n\s*quit_swf\s*=\s*1\s*;\s*\n', '\n', modified)
        # Prefix frame_N functions
        frame_funcs_in_tag = list(set(re.findall(r'\b(frame_\d+)\b', tag_main_text)))
        for ff in frame_funcs_in_tag:
            modified = re.sub(rf'\b{ff}\b', f'{prefix}_{ff}', modified)
        # Apply all symbol renames and string_id offsets (str_N, script_N, func_*)
        modified = apply_renames(modified)
        modified = apply_string_id_offset(modified)
        # Rename frame_funcs array
        modified = modified.replace('frame_func frame_funcs[]', f'frame_func {prefix}_frame_funcs[]')
        # Rename frame_label_data and frame_label_count
        modified = re.sub(r'\bframe_label_data\b', f'{prefix}_frame_label_data', modified)
        modified = re.sub(r'\bframe_label_count\b', f'{prefix}_frame_label_count', modified)
        # Rename Phase A side table (sprite_frame_scripts) per-prefix so
        # parent and child don't collide on the global symbol. The runtime
        # accessor only consults the most-recently-registered table; the
        # child's tagInit call to tagInitSpriteFrameScripts is stripped
        # below so the parent's registration survives. Session A's table
        # is dead code anyway — future phases that consume it for child
        # sprites will need a different registration model (per-MovieEntry
        # accessor, or a list of tables).
        modified = re.sub(r'\bsprite_frame_scripts_data\b', f'{prefix}_sprite_frame_scripts_data', modified)
        modified = re.sub(r'\bsprite_frame_scripts_data_count\b', f'{prefix}_sprite_frame_scripts_data_count', modified)
        # Strip the child's tagInitSpriteFrameScripts call so it doesn't
        # overwrite the parent's registration. Match the recompiler
        # emission shape: a single line with a leading tab.
        modified = re.sub(r'\n\s*tagInitSpriteFrameScripts\([^)]*\)\s*;\s*\n', '\n', modified)
        # Rename tagInit
        modified = modified.replace('void tagInit(', f'void {prefix}_tagInit(')
        # Rename initVarArray call's MAX_STRING_ID (with string_id offset)
        modified = re.sub(r'initVarArray\(MAX_STRING_ID\)',
                          f'initVarArray({max_string_id + string_id_offset})', modified)
        lines.append(modified)
        lines.append("")

    # Extract and include child's draws.c array definitions. Anything tagMain.c
    # passes to a draw/define tag as a raw pointer (sound_data + N, etc.) needs
    # to live in the combined wrapper, with prefixed names so multiple children
    # don't collide.
    draws_c_path = child_recomp_dir / "RecompiledTags" / "draws.c"
    has_child_transforms = False
    extracted_array_names = set()
    draws_array_counts = {}
    if draws_c_path.exists():
        draws_text = draws_c_path.read_text(encoding="latin-1")
        # All raw-data arrays emitted in draws.c (see SWFRecomp/src/swf.cpp).
        # Each is matched by its full type signature so the regex doesn't drift.
        draws_arrays = [
            (r'u32\s+shape_data\s*\[\s*3?\s*\*?\s*\d+\s*\]\s*\[\s*4\s*\]', 'shape_data'),
            (r'float\s+transform_data\s*\[\s*\d+\s*\]\s*\[\s*16\s*\]', 'transform_data'),
            (r'float\s+color_data\s*\[\s*\d+\s*\]\s*\[\s*4\s*\]', 'color_data'),
            (r'float\s+uninv_mat_data\s*\[\s*\d+(?:\s*\*\s*16)?\s*\]', 'uninv_mat_data'),
            (r'u8\s+gradient_data\s*\[\s*\d+\s*\]\s*\[\s*4\s*\]', 'gradient_data'),
            (r'u8\s+bitmap_data\s*\[\s*\d+\s*\]', 'bitmap_data'),
            (r'u32\s+glyph_data\s*\[\s*\d+\s*\]\s*\[\s*1\s*\]', 'glyph_data'),
            (r'u32\s+text_data\s*\[\s*\d+\s*\]', 'text_data'),
            (r'u16\s+text_char_codes\s*\[\s*\d+\s*\]', 'text_char_codes'),
            (r'float\s+cxform_data\s*\[\s*\d+(?:\s*\*\s*20)?\s*\]', 'cxform_data'),
            (r'float\s+morph_end_shape_data\s*\[\s*\d+\s*\]\s*\[\s*2\s*\]', 'morph_end_shape_data'),
            (r'float\s+morph_end_color_data\s*\[\s*\d+\s*\]\s*\[\s*4\s*\]', 'morph_end_color_data'),
            (r'u8\s+sound_data\s*\[\s*\d+\s*\]', 'sound_data'),
            (r'float\s+path_data\s*\[\s*\d+\s*\]\s*\[\s*3\s*\]', 'path_data'),
            (r'u32\s+bitmap_descs\s*\[\s*\d+\s*\]\s*\[\s*4\s*\]', 'bitmap_descs'),
            # Fill and stroke runs with their paths, and glyph outlines: what
            # the renderer scans at LOW and at HIGH.
            (r'u32\s+stroke_run_data\s*\[\s*\d+\s*\]\s*\[\s*5\s*\]', 'stroke_run_data'),
            (r'u32\s+stroke_centre_data\s*\[\s*\d+\s*\]\s*\[\s*2\s*\]', 'stroke_centre_data'),
            (r'u32\s+stroke_run_flags\s*\[\s*\d+\s*\]', 'stroke_run_flags'),
            (r'unsigned\s+char\s+stroke_snap_data\s*\[\s*\d+\s*\]', 'stroke_snap_data'),
            (r'u32\s+fill_run_data\s*\[\s*\d+\s*\]\s*\[\s*6\s*\]', 'fill_run_data'),
            (r'u32\s+stroke_path_data\s*\[\s*\d+\s*\]\s*\[\s*5\s*\]', 'stroke_path_data'),
            (r'u32\s+glyph_low_data\s*\[\s*\d+\s*\]\s*\[\s*\d+\s*\]', 'glyph_low_data'),
            (r'u32\s+glyph_path_index\s*\[\s*\d+\s*\]\s*\[\s*2\s*\]', 'glyph_path_index'),
            (r'float\s+glyph_path_data\s*\[\s*\d+\s*\]\s*\[\s*3\s*\]', 'glyph_path_data'),
            (r'u32\s+morph_run_data\s*\[\s*\d+\s*\]\s*\[\s*9\s*\]', 'morph_run_data'),
            (r's32\s+morph_paint_data\s*\[\s*\d+\s*\]', 'morph_paint_data'),
        ]
        # An array with no rows still has one placeholder row, so the row counts
        # of the run tables come from the generated counters.
        for name in ('stroke_run_count', 'fill_run_count', 'glyph_low_count', 'morph_run_count'):
            m = re.search(rf'u32\s+{name}\s*=\s*(\d+)\s*;', draws_text)
            if m:
                draws_array_counts[name] = int(m.group(1))
        for sig_re, name in draws_arrays:
            m = re.search(rf'({sig_re}\s*=\s*\{{.*?\}};)', draws_text, re.DOTALL)
            if m:
                arr_def = m.group(1)
                # Declared element count, for the MovieEntry render-table
                # fields below. `[N]` and `[N * K]` both appear (uninv_mat_data
                # and cxform_data are emitted flat); the first bracket is the
                # row count either way, so multiply the factors back out.
                dims = re.match(rf'[a-z0-9_]+\s+{name}\s*\[([^\]]*)\]',
                                arr_def)
                if dims:
                    prod = 1
                    for factor in dims.group(1).split('*'):
                        factor = factor.strip()
                        if factor.isdigit():
                            prod *= int(factor)
                    draws_array_counts[name] = prod
                # Rename only the first occurrence of `name` (the declaration);
                # don't touch any inline references inside the initializer.
                arr_def = re.sub(rf'\b{name}\b', f'{prefix}_{name}', arr_def, count=1)
                guard = CHILD_ARRAY_GUARDS.get(name)
                if guard:
                    lines.append(f"#if {guard}")
                lines.append(arr_def)
                if guard:
                    lines.append("#endif")
                lines.append("")
                extracted_array_names.add(name)
                if name == 'transform_data':
                    has_child_transforms = True

    # Generate the movie entry struct access function
    lines.append(f"// Movie entry for {child_swf_name}")
    lines.append(f"#include <libswf/swf.h>")
    lines.append("")
    td_ptr = f"{prefix}_transform_data" if has_child_transforms else "NULL"
    # loader-arc tranche 6: AVM2 tables + the decompressed movie image.
    # Both stay NULL for an AVM1 child, which is every entry before tranche 6.
    tables_ptr = "NULL"
    if avm2_tables_symbol:
        lines.append("#include <avm2/avm2_abc.h>")
        lines.append(f"extern const Avm2MovieTables {avm2_tables_symbol};")
        tables_ptr = f"&{avm2_tables_symbol}"
    bytes_ptr, bytes_len = "NULL", 0
    if swf_bytes:
        bytes_len = len(swf_bytes)
        lines.append(f"static const u8 {prefix}_swf_bytes[] = {{")
        for i in range(0, bytes_len, 16):
            lines.append("    " + "".join(f"{b}," for b in swf_bytes[i:i + 16]))
        lines.append("};")
        bytes_ptr = f"{prefix}_swf_bytes"
    # The untouched on-disk file, for a URLLoader fetch of the .swf (see the
    # MovieEntry comment in swf.h). Emitted only when it actually differs from
    # the decompressed image, so an uncompressed child bundles one copy.
    raw_ptr = "NULL"
    raw_len = 0
    if raw_bytes:
        raw_len = len(raw_bytes)
        if swf_bytes and bytes(raw_bytes) == bytes(swf_bytes):
            raw_ptr = bytes_ptr
        else:
            lines.append(f"static const u8 {prefix}_raw_bytes[] = {{")
            for i in range(0, raw_len, 16):
                lines.append("    " + "".join(f"{b}," for b in raw_bytes[i:i + 16]))
            lines.append("};")
            raw_ptr = f"{prefix}_raw_bytes"
    lines.append(f"MovieEntry {prefix}_movie_entry = {{")
    lines.append(f'    .filename = "{child_swf_name}",')
    lines.append(f"    .frame_funcs = {prefix}_frame_funcs,")
    lines.append(f"    .init_func = {prefix}_tagInit,")
    lines.append(f"    .swf_version = {swf_version},")
    lines.append(f"    .frame_count = {frame_count_val},")
    lines.append(f"    .stage_width = {frame_width},")
    lines.append(f"    .stage_height = {frame_height},")
    lines.append(f"    .file_size = {swf_file_size},")
    lines.append(f"    .movie_id = {movie_id},")
    lines.append(f"    .is_prelude = {1 if is_prelude else 0},")
    lines.append(f"    .transform_data_ptr = {td_ptr},")
    lines.append(f"    .avm2_tables = {tables_ptr},")
    lines.append(f"    .swf_bytes = {bytes_ptr},")
    lines.append(f"    .swf_bytes_len = {bytes_len},")
    lines.append(f"    .raw_bytes = {raw_ptr},")
    lines.append(f"    .raw_bytes_len = {raw_len},")

    # ---- per-movie render tables (multi-SWF render slice) -------------------
    # The recompiler numbers every geometry and style index from 0 in the movie
    # that emitted it, so the runtime has to know where each movie's rows are.
    # ng_buildMovieRenderTables concatenates these into one set at startup and
    # hands back the bases; a NULL table simply contributes nothing.
    #
    # Counts come from the DECLARED array dimensions in the child's draws.c, so
    # they cannot drift from the arrays actually emitted above. A movie with no
    # shapes still emits a one-element placeholder array, which costs one unused
    # row in the combined table and nothing else.
    def _tbl(name, ctype_cast=""):
        if name in extracted_array_names:
            return f"{ctype_cast}{prefix}_{name}"
        return "NULL"

    def _count(name, divisor=1):
        return draws_array_counts.get(name, 0) // divisor

    lines.append(f"    .shape_data_ptr = (const u32*){_tbl('shape_data')},")
    lines.append(f"    .shape_vert_count = {_count('shape_data')},")
    lines.append(f"    .color_data_ptr = (const float*){_tbl('color_data')},")
    lines.append(f"    .color_count = {_count('color_data')},")
    lines.append(f"    .uninv_mat_data_ptr = (const float*){_tbl('uninv_mat_data')},")
    lines.append(f"    .uninv_mat_count = {_count('uninv_mat_data', 16)},")
    lines.append(f"    .gradient_data_ptr = (const u8*){_tbl('gradient_data')},")
    lines.append(f"    .gradient_count = {_count('gradient_data', 256)},")
    lines.append(f"    .path_data_ptr = (const float*){_tbl('path_data')},")
    lines.append(f"    .path_count = {_count('path_data')},")
    lines.append(f"    .transform_count = {_count('transform_data')},")
    lines.append(f"    .cxform_data_ptr = (const float*){_tbl('cxform_data')},")
    lines.append(f"    .cxform_count = {_count('cxform_data', 20)},")
    lines.append(f"    .bitmap_data_ptr = (const u8*){_tbl('bitmap_data')},")
    lines.append(f"    .bitmap_descs_ptr = (const u32*){_tbl('bitmap_descs')},")
    lines.append(f"    .bitmap_count = {child_bitmap_count},")
    # Static text: text_data / text_char_codes are parallel (one row per glyph
    # DRAWN), glyph_data is 4 rows per glyph DEFINED.
    lines.append(f"    .text_data_ptr = (const u32*){_tbl('text_data')},")
    lines.append(f"    .text_char_codes_ptr = (const u16*){_tbl('text_char_codes')},")
    lines.append(f"    .text_count = {_count('text_data')},")
    lines.append(f"    .glyph_data_ptr = (const u32*){_tbl('glyph_data')},")
    lines.append(f"    .glyph_count = {_count('glyph_data', 4)},")
    # Morph shapes: the END halves (the START halves are shape_data/color_data).
    lines.append(f"    .morph_end_shape_data_ptr = (const float*){_tbl('morph_end_shape_data')},")
    lines.append(f"    .morph_end_vert_count = {_count('morph_end_shape_data')},")
    lines.append(f"    .morph_end_color_data_ptr = (const float*){_tbl('morph_end_color_data')},")
    lines.append(f"    .morph_end_color_count = {_count('morph_end_color_data')},")
    lines.append(f"    .stroke_run_data_ptr = (const u32*){_tbl('stroke_run_data')},")
    lines.append(f"    .stroke_run_count = {_count('stroke_run_count')},")
    lines.append(f"    .stroke_centre_data_ptr = (const u32*){_tbl('stroke_centre_data')},")
    lines.append(f"    .stroke_centre_count = {_count('stroke_centre_data')},")
    lines.append(f"    .stroke_run_flags_ptr = (const u32*){_tbl('stroke_run_flags')},")
    lines.append(f"    .stroke_snap_data_ptr = (const u8*){_tbl('stroke_snap_data')},")
    lines.append(f"    .fill_run_count = {_count('fill_run_count')},")
    lines.append(f"    .glyph_low_data_ptr = (const u32*){_tbl('glyph_low_data')},")
    lines.append(f"    .glyph_low_count = {_count('glyph_low_count')},")
    lines.append(f"    .morph_run_count = {_count('morph_run_count')},")
    for name, guard in CHILD_ARRAY_GUARDS.items():
        ctype = {"glyph_path_data": "float", "morph_paint_data": "s32"}.get(name, "u32")
        lines.append(f"#if {guard}")
        lines.append(f"    .{name}_ptr = (const {ctype}*){_tbl(name)},")
        lines.append("#endif")
    lines.append(f"}};")
    lines.append("")

    # Write the file
    out_path = build_dir / f"movie_{prefix}.c"
    out_path.write_text("\n".join(lines), encoding="latin-1")
    return prefix


def generate_movie_registry(prefixes, build_dir):
    """Generate movie_registry.c that maps filenames to MovieEntry pointers."""
    lines = []
    lines.append("// Auto-generated movie registry for multi-SWF tests")
    lines.append("#include <libswf/swf.h>")
    lines.append("#include <string.h>")
    lines.append("")
    for prefix in prefixes:
        lines.append(f"extern MovieEntry {prefix}_movie_entry;")
    lines.append("")
    lines.append(f"static MovieEntry* g_movie_entries[] = {{")
    for prefix in prefixes:
        lines.append(f"    &{prefix}_movie_entry,")
    lines.append("    NULL")
    lines.append("};")
    lines.append("")
    lines.append("MovieEntry* findMovieEntry(const char* filename) {")
    lines.append("    for (int i = 0; g_movie_entries[i] != NULL; i++) {")
    lines.append("        if (strcmp(g_movie_entries[i]->filename, filename) == 0)")
    lines.append("            return g_movie_entries[i];")
    lines.append("    }")
    lines.append("    return NULL;")
    lines.append("}")
    lines.append("")
    lines.append("MovieEntry* getMovieEntryAt(int idx) {")
    lines.append("    int n = (int)(sizeof(g_movie_entries)/sizeof(g_movie_entries[0])) - 1;")
    lines.append("    return (idx >= 0 && idx < n) ? g_movie_entries[idx] : NULL;")
    lines.append("}")
    lines.append("")
    lines.append("MovieEntry* getPreludeEntry(int idx) {")
    lines.append("    int count = 0;")
    lines.append("    for (int i = 0; g_movie_entries[i] != NULL; i++) {")
    lines.append("        if (g_movie_entries[i]->is_prelude) {")
    lines.append("            if (count == idx) return g_movie_entries[i];")
    lines.append("            count++;")
    lines.append("        }")
    lines.append("    }")
    lines.append("    return NULL;")
    lines.append("}")
    lines.append("")

    out_path = build_dir / "movie_registry.c"
    out_path.write_text("\n".join(lines))


def find_data_files(test_dir):
    """Find data files (non-.swf, non-.fla, non-config) in a test directory.
    These are files like testvars.txt that loadVariables loads at runtime.

    Returns a list of (key, Path). The key is the path RELATIVE to the test
    directory, which is what findDataFile is looked up by: Ruffle's test
    navigator maps `http://<host>/<path>` to `<test_dir>/<host>/<path>`
    (tests/framework/src/backends/navigator.rs), so a scripted response served
    from `http://localhost:8000/test1` lives at `localhost/test1` and has to
    keep that spelling. Flat siblings key by their bare filename as before.
    """
    # `test.as` is NOT skipped: Ruffle's test navigator serves every sibling
    # file, and from_shumway/flash_net_URLLoader fetches its own source with a
    # URLLoader (2674 bytes) and grades the body. `Test.as` was already bundled
    # everywhere for the same reason; excluding the lowercase spelling was an
    # accident of the original loadVariables implementation.
    skip_names = {"test.swf", "test.fla", "test.toml", "output.txt",
                   "output.ruffle.txt", "input.json", "test_harness.c"}
    # `.upstream` = the downloaded original of a golden that apply_flash_fixes.py
    # replaced with a Flash capture; never served.
    skip_suffixes = {".swf", ".fla", ".toml", ".json", ".c", ".h", ".py", ".upstream"}
    data_files = []

    def walk(d, prefix):
        for f in sorted(d.iterdir()):
            if f.is_dir():
                # A subtree with its own test.swf is a SEPARATE test that the
                # runner discovers on its own pass — never a served asset of
                # this one.
                if (f / "test.swf").exists():
                    continue
                walk(f, prefix + f.name + "/")
                continue
            if f.name in skip_names:
                continue
            if f.suffix in skip_suffixes:
                continue
            data_files.append((prefix + f.name, f))

    walk(test_dir, "")
    return data_files


def generate_data_registry(data_files, build_dir):
    """Generate data_registry.c that embeds data file contents as C strings."""
    lines = []
    lines.append("// Auto-generated data file registry for loadVariables tests")
    lines.append('#include <libswf/swf.h>')
    lines.append('#include <string.h>')
    lines.append("")

    var_names = []
    for key, df in data_files:
        content = df.read_bytes()
        var_name = "data_" + re.sub(r'[^a-zA-Z0-9]', '_', key)
        var_names.append((var_name, key, len(content)))
        # Emit as a C byte array to handle any content safely
        if content:
            hex_bytes = ", ".join(f"0x{b:02x}" for b in content)
            lines.append(f"static const char {var_name}[] = {{ {hex_bytes}, 0x00 }};")
        else:
            lines.append(f"static const char {var_name}[] = {{ 0x00 }};")
    lines.append("")

    lines.append("static DataFileEntry g_data_files[] = {")
    for var_name, filename, length in var_names:
        # Escape filename for C string
        escaped = filename.replace("\\", "\\\\").replace('"', '\\"')
        lines.append(f'    {{ "{escaped}", {var_name}, {length} }},')
    lines.append("    { NULL, NULL, 0 }")
    lines.append("};")
    lines.append("")

    lines.append("DataFileEntry* findDataFile(const char* filename) {")
    lines.append("    for (int i = 0; g_data_files[i].filename != NULL; i++) {")
    lines.append("        if (strcmp(g_data_files[i].filename, filename) == 0)")
    lines.append("            return &g_data_files[i];")
    lines.append("    }")
    lines.append("    return NULL;")
    lines.append("}")
    lines.append("")

    # Scan bundled data files for image dimensions so the renderer can size
    # its dynamic bitmap texture array to fit MCL image loads (.gif/.jpg/.png).
    # Uses stbi_info_from_memory (declared locally to avoid pulling in all of
    # stb_image.h from a generated file).
    # Only files that are actually images are probed: stb's TGA/PNM sniffers are
    # loose enough that arbitrary text could be misread as a huge image, and the
    # result sizes a GPU texture array.
    image_suffixes = {".png", ".jpg", ".jpeg", ".gif", ".bmp"}
    image_indices = [i for i, (_, filename, _) in enumerate(var_names)
                     if Path(filename).suffix.lower() in image_suffixes]
    lines.append("extern int stbi_info_from_memory(const unsigned char* buffer, int len,")
    lines.append("    int* x, int* y, int* comp);")
    lines.append("")
    lines.append("static const int g_data_image_files[] = { "
                 + "".join(f"{i}, " for i in image_indices) + "-1 };")
    lines.append("")
    lines.append("void getDataFilesMaxImageDims(int* out_w, int* out_h) {")
    lines.append("    int max_w = 0, max_h = 0;")
    lines.append("    for (int k = 0; g_data_image_files[k] >= 0; k++) {")
    lines.append("        int i = g_data_image_files[k];")
    lines.append("        int w = 0, h = 0, comp = 0;")
    lines.append("        if (stbi_info_from_memory(")
    lines.append("                (const unsigned char*)g_data_files[i].content,")
    lines.append("                g_data_files[i].content_length, &w, &h, &comp)) {")
    lines.append("            if (w > max_w) max_w = w;")
    lines.append("            if (h > max_h) max_h = h;")
    lines.append("        }")
    lines.append("    }")
    lines.append("    if (out_w) *out_w = max_w;")
    lines.append("    if (out_h) *out_h = max_h;")
    lines.append("}")
    lines.append("")

    out_path = build_dir / "data_registry.c"
    out_path.write_text("\n".join(lines))


def get_curve_tol_twips(test_dir):
    """Timeline-shape curve flattening tolerance (twips) for SWFRecomp
    (SWFRECOMP_CURVE_TOL_TWIPS, swf.cpp shapeCurveTolTwips). s30
    w2b-stroke-timeline: 0.2 tw (= 0.01 px at 1:1, the HIGH drawing-API
    tolerance) unless the test's main build is quality = "low"
    (get_msaa_samples == 1), which keeps the pre-s30 2 tw its MSAA-1 raster
    rules were tuned on. A [subtests] variant at another MSAA reuses the main
    build's recompiled shapes (the corpus has one such test,
    avm2/bitmapdata_drawwithquality, LOW main, drawing-API only).
    An explicit SWFRECOMP_CURVE_TOL_TWIPS in the environment wins (A/B legs).
    """
    env = os.environ.get("SWFRECOMP_CURVE_TOL_TWIPS", "")
    if env:
        return env
    return "2" if get_msaa_samples(test_dir) == 1 else "0.2"


def recompile_swf(test_dir, force=False):
    """Run SWFRecomp on test.swf if not already done (or if forced).

    Returns (success, stderr).
    """
    scripts_dir = test_dir / "RecompiledScripts"
    # Emission-mode stamp. SWF_TRY_HELPER / SWF_TU_SPLIT /
    # SWF_SKIP_AVM1_PAYLOAD change the generated C without touching the binary
    # or the SWF, so the mtime check below cannot see them; a cached tree from
    # a different mode must be regenerated.
    mode_stamp = scripts_dir / ".recomp_mode"
    curve_tol = get_curve_tol_twips(test_dir)
    want_mode = "try_helper=%s tu_split=%s skip_avm1_payload=%s curve_tol=%s\n" % (
        "1" if os.environ.get("SWF_TRY_HELPER", "") not in ("", "0") else "0",
        os.environ.get("SWF_TU_SPLIT", "") or "0",
        "1" if os.environ.get("SWF_SKIP_AVM1_PAYLOAD", "") not in ("", "0") else "0",
        curve_tol)
    if not force and scripts_dir.exists():
        # Stale-cache check: if the SWFRecomp binary is newer than the cached
        # output (or test.swf is newer), the cached code may use an older
        # function signature than the current runtime expects, leading to
        # compile_fail downstream. Auto-invalidate so a recompiler signature
        # change doesn't silently break previously-cached tests.
        try:
            cache_mtime = scripts_dir.stat().st_mtime
            recomp_mtime = RECOMP_BIN.stat().st_mtime
            swf_mtime = (test_dir / "test.swf").stat().st_mtime
            stamp_ok = mode_stamp.exists() and mode_stamp.read_text() == want_mode
            if cache_mtime >= recomp_mtime and cache_mtime >= swf_mtime and stamp_ok:
                return True, ""
        except OSError:
            return True, ""
        # Fall through to regenerate.
    elif not force:
        # No cache at all → must build.
        pass

    # Remove old output if forcing OR auto-invalidating.
    for d in ["RecompiledScripts", "RecompiledTags", "RecompiledABC"]:
        p = test_dir / d
        if p.exists():
            shutil.rmtree(p)

    # Recompiler wall-clock timeout (seconds). Override with the
    # SWFRECOMP_RECOMPILE_TIMEOUT env var for very large SWFs (e.g. multi-MB
    # games).
    #
    # Raised 30 -> 300 on 2026-08-01. The old 30 s cap was the *only* thing
    # failing visual/simple_shapes/heavy_tesselation: that SWF recompiles
    # SUCCESSFULLY in ~119 s of CPU (104 user + 14 sys, measured) and the test
    # then passes, so `recomp_fail` was a harness artifact reported as a
    # corpus failure. Sizing note: wall clock for that recompile ranged 55 s
    # (idle machine) to 205 s (8-way-contended machine) for the same work, so
    # a cap anywhere near the CPU figure is a load-dependent flake generator.
    # 300 s keeps a real cap — a runaway/looping recompile is still killed —
    # with ~2.5x headroom over the slowest known-good corpus test. The cost of
    # raising it is paid only by runs that were going to fail anyway.
    #
    # Deliberately NOT a per-test `recompile_timeout` key in test.toml:
    # download_tests.sh copies test.toml verbatim from the upstream corpus
    # (see its "Copy the essential files" loop), so any key we add to a
    # mirrored test's test.toml is silently clobbered on the next re-sync.
    recompile_timeout = 300
    _to_env = os.environ.get("SWFRECOMP_RECOMPILE_TIMEOUT")
    if _to_env:
        try:
            _to = int(_to_env)
            if _to > 0:
                recompile_timeout = _to
        except ValueError:
            pass

    try:
        recomp_env = dict(os.environ)
        recomp_env["SWFRECOMP_CURVE_TOL_TWIPS"] = curve_tol
        proc = subprocess.Popen(
            ["bash", "-c", "ulimit -v 4194304; exec \"$@\"", "--",
             str(RECOMP_BIN), str(RECOMP_CONFIG)],
            cwd=str(test_dir),
            env=recomp_env,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )
        _, stderr = proc.communicate(timeout=recompile_timeout)
        if proc.returncode == 0:
            try:
                mode_stamp.write_text(want_mode)
            except OSError:
                pass
        return proc.returncode == 0, stderr.decode("utf-8", errors="replace")
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.wait()
        return False, "recompiler timed out"


def get_mock_date_time(test_dir):
    """Parse mock_date_time from test.toml if present."""
    toml_path = test_dir / "test.toml"
    if toml_path.exists():
        text = toml_path.read_text()
        m = re.search(r"mock_date_time\s*=\s*(\d+)", text)
        if m:
            return int(m.group(1))
    return None


def get_mock_timezone(test_dir):
    """Parse mock_timezone from test.toml if present (a POSIX TZ string).

    A project-only key, like mock_date_time / mock_platform: Ruffle's runner has
    no per-test zone (DeterministicLocaleBackend is a FIXED +5:45 offset, no DST,
    for every test), and every other test keeps the NPT-5:45 pin run_binary sets.
    It exists for Flash goldens captured on a host in another zone: the avmplus
    ecma3/Date rows were captured by Windows FP32 in US Pacific time, which
    applies the CURRENT US DST rule to every year -- exactly what the POSIX rule
    spelling "PST8PDT,M3.2.0,M11.1.0" gives glibc (never "America/Los_Angeles":
    that zone file carries the historical rules, which Windows FP32 does not
    use). Upstream test.toml files receive the key through flash_fixes entries.

    Fail-safe: glibc silently treats a malformed TZ (no offset, unknown
    name) as UTC, which would grade the row against the wrong zone with no
    signal. So a present key must be a well-formed POSIX TZ string (std name
    + offset, optional dst name/offset and ,start[/time],end[/time] rule).
    Anything else -- an unparseable line, a tzdb name, a typo -- raises
    ValueError, which the run loop books as runtime_error
    ("invalid mock_timezone") instead of running under a fallback zone.
    """
    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return None
    text = toml_path.read_text()
    if not re.search(r'^\s*mock_timezone\s*=', text, re.MULTILINE):
        return None
    m = re.search(r'^\s*mock_timezone\s*=\s*"([^"]*)"\s*(?:#.*)?$', text,
                  re.MULTILINE)
    if not m:
        raise ValueError("mock_timezone must be a double-quoted string")
    tz = m.group(1)
    if not _POSIX_TZ_RE.match(tz):
        raise ValueError(f"mock_timezone {tz!r} is not a POSIX TZ rule string")
    return tz


def avm2_atom_bits_defines(test_dir):
    """-DAVM2_ATOM_BITS=32 for a test whose toml has mock_avm2_atom_bits = 32.

    A project-only key, like mock_timezone. avm2/array_sort_swf10_32bit and
    _64bit are one SWF; the goldens are the Windows (32-bit) and the Linux
    (64-bit) FP32 projector. We emulate the 64-bit one unless the key is there.
    Every other test keeps its compile command (and its ccache entries).
    """
    toml_path = test_dir / "test.toml"
    text = toml_path.read_text() if toml_path.exists() else ""
    m = re.search(r'^\s*mock_avm2_atom_bits\s*=\s*(\S+)', text, re.MULTILINE)
    if not m or m.group(1) == "64":
        return []
    if m.group(1) != "32":
        raise ValueError("mock_avm2_atom_bits must be 32 or 64")
    return ["-DAVM2_ATOM_BITS=32"]


def screen_size_defines(test_dir):
    """-DMOCK_SCREEN_WIDTH/_HEIGHT for a test whose toml has
    mock_screen_size = "2048x2600".

    A project-only key, like mock_timezone: the size of the recording host's
    screen, which AVM1's Stage reports in full screen with scaleMode noScale
    (gnash Stage-v6 to -v8, through flash_fixes entries). Without the key the
    runtime knows no screen, and entering full screen resizes nothing.
    """
    toml_path = test_dir / "test.toml"
    text = toml_path.read_text() if toml_path.exists() else ""
    if not re.search(r'^\s*mock_screen_size\s*=', text, re.MULTILINE):
        return []
    m = re.search(r'^\s*mock_screen_size\s*=\s*"(\d+)x(\d+)"\s*(?:#.*)?$', text,
                  re.MULTILINE)
    if not m:
        raise ValueError('mock_screen_size must be "<width>x<height>"')
    return [f"-DMOCK_SCREEN_WIDTH={m.group(1)}", f"-DMOCK_SCREEN_HEIGHT={m.group(2)}"]


# POSIX TZ (IEEE 1003.1 §8.3), the forms glibc parses without a zone file.
_TZ_NAME = r'(?:[A-Za-z]{3,}|<[A-Za-z0-9+-]{3,}>)'
_TZ_OFF = r'[+-]?\d{1,2}(?::\d{2}(?::\d{2})?)?'
_TZ_DATE = r'(?:J\d{1,3}|\d{1,3}|M\d{1,2}\.[1-5]\.[0-6])'
_TZ_RULE = rf'{_TZ_DATE}(?:/[+-]?\d{{1,3}}(?::\d{{2}}(?::\d{{2}})?)?)?'
_POSIX_TZ_RE = re.compile(
    rf'^{_TZ_NAME}{_TZ_OFF}(?:{_TZ_NAME}(?:{_TZ_OFF})?(?:,{_TZ_RULE},{_TZ_RULE})?)?$')


def get_mock_platform(test_dir):
    """Parse mock_platform from test.toml if present.

    Mirrors get_mock_date_time. Real Flash Player reports the HOST OS, and so
    does the runtime by default -- but graded output must not depend on which
    machine ran it, so every build gets an explicit -DMOCK_PLATFORM.

    The default is Linux because RUFFLE is the oracle every `output.txt` comes
    from, and Ruffle hardcodes Manufacturer::Linux / OperatingSystem::Linux in
    SystemProperties::new() on EVERY host (core/src/system_properties.rs), with
    no override in its web or desktop frontend -- a Ruffle user on Windows also
    sees "LNX 32,0,0,0". Accepts a name or a raw int.
    """
    names = {"windows": 0, "win": 0, "linux": 1, "lnx": 1,
             "macintosh": 2, "mac": 2, "macos": 2}
    toml_path = test_dir / "test.toml"
    if toml_path.exists():
        text = toml_path.read_text()
        m = re.search(r"mock_platform\s*=\s*\"?([A-Za-z0-9]+)\"?", text)
        if m:
            tok = m.group(1).lower()
            if tok.isdigit():
                return int(tok)
            if tok in names:
                return names[tok]
    return None


MSAA_OVERRIDE = None  # set while rebuilding a [subtests] variant


def get_msaa_samples(test_dir):
    """Parse [player_options].with_renderer.quality from test.toml and map it to
    an MSAA sample count, mirroring Ruffle's StageQuality::sample_count()
    (ruffle/render/src/quality.rs:66-76): Low -> 1, everything else -> 4.

    Ruffle renders `quality = "low"` goldens with NO antialiasing, so grading our
    always-4x render against them leaves a coverage fringe on every non-axis-
    aligned edge. The value is passed to the runtime as -DMSAA_SAMPLES=N.

    Medium (2) / 8 / 16 are clamped to 4: the corpus has exactly one `medium`
    comparison (already passing) and clamping removes a Dawn/lavapipe sample-count
    portability failure mode. Absent or unrecognised quality -> 4 (unchanged).
    """
    if MSAA_OVERRIDE is not None:
        return MSAA_OVERRIDE
    toml_path = test_dir / "test.toml"
    if not toml_path.exists():
        return 4
    text = toml_path.read_text()
    # Inline-table spelling used throughout the corpus:
    #   with_renderer = { optional = true, quality = "low" }
    m = re.search(r"with_renderer\s*=\s*\{[^}]*quality\s*=\s*\"(\w+)\"", text)
    if not m:
        # Flat spelling, e.g. a [player_options] section with `quality = "low"`.
        m = re.search(r"^\s*quality\s*=\s*\"(\w+)\"", text, re.MULTILINE)
    if not m:
        return 4
    return 1 if m.group(1).lower() == "low" else 4


def get_log_fetch(test_dir):
    """Parse log_fetch from test.toml.

    Ruffle swaps in a TestNavigatorBackend that traces every request the player
    would have made; tests with this flag grade that log interleaved with their
    own traces. The runtime emits it only under -DLOG_FETCH, so every other test
    stays byte-identical (see SWFModernRuntime/include/utils.h).
    """
    toml_path = test_dir / "test.toml"
    if toml_path.exists():
        if re.search(r"log_fetch\s*=\s*true", toml_path.read_text()):
            return True
    return False


def get_gpu_max_texture_array_layers(test_dir):
    """Parse `gpu_max_texture_array_layers = N` from test.toml (SWFRecomp-only).

    Becomes -DSWF_GPU_MAX_TEXTURE_ARRAY_LAYERS=N: the renderer requests at most
    N texture-array layers from the device and plans its bitmap pools for N.
    lavapipe grants 2048, so this is how a native graphics run reaches the
    256-layer wall SwiftShader and the WebGPU default limits impose
    (render_webgpu.c, "Bitmap texture pools"; regression/bitmap_pool_layer_cap).
    Only graphics mode compiles the renderer, so the define is inert elsewhere.
    """
    toml_path = test_dir / "test.toml"
    if toml_path.exists():
        m = re.search(r"^\s*gpu_max_texture_array_layers\s*=\s*(\d+)",
                      toml_path.read_text(), re.MULTILINE)
        if m:
            return int(m.group(1))
    return None


def get_self_load(test_dir):
    """Detect if the test loads itself (test.swf loads test.swf into a child MC).

    Auto-detects by scanning the recompiled AVM1 scripts and AVM2 ABC for a
    "test.swf" string literal. Falls back to an explicit `self_load = true`.

    An AS3 self-load can be invisible to both scans: `loader_loadbytes_url`
    builds its URLRequest from `loaderInfo.url` at runtime, so its own filename
    is nowhere in the emitted code. That test declares the flag instead —
    see `test.local.toml` below.
    """
    # Auto-detect: scan recompiled output for a "test.swf" string reference
    for folder in ("RecompiledScripts", "RecompiledABC"):
        recomp_dir = test_dir / folder
        if not recomp_dir.exists():
            continue
        for f in recomp_dir.iterdir():
            if f.suffix == '.c' and '"test.swf"' in f.read_text(errors="replace"):
                return True
    # Fallback: explicit flag, in the upstream test.toml or our overlay.
    for name in ("test.toml", "test.local.toml"):
        path = test_dir / name
        if path.exists() and re.search(r"self_load\s*=\s*true", path.read_text()):
            return True
    return False


# AVM2 (AS3) runtime module tree. An AVM1 test never compiles any of it; a
# test whose recompile produced RecompiledABC/ compiles all of it and defines
# -DSWF_AVM2, which routes main.c to runSWF_avm2() instead of swf_core.c's
# swfStart(). Shared by compile_native and compile_wasm so the two targets
# cannot drift apart — the whole point of running a fixture on both.
AVM2_CORE_SOURCES = [
    "src/avm2/avm2_value.c",
    "src/avm2/avm2_object.c",
    "src/avm2/avm2_class.c",
    "src/avm2/avm2_ops.c",
    "src/avm2/avm2_globals.c",
    "src/avm2/avm2_function.c",
    "src/avm2/avm2_error.c",
    "src/avm2/avm2_number.c",
    "src/avm2/avm2_string.c",
    "src/avm2/avm2_array.c",
    "src/avm2/avm2_vector.c",
    "src/avm2/avm2_regexp.c",
    "src/avm2/avm2_json.c",
    "src/avm2/avm2_nsqname.c",
    "src/avm2/avm2_dictionary.c",
    "src/avm2/avm2_proxy.c",
    "src/avm2/avm2_bytearray.c",
    "src/avm2/avm2_mops.c",
    "src/avm2/avm2_amf.c",
    "src/avm2/avm2_net.c",
    "src/avm2/avm2_date.c",
    "src/avm2/avm2_e4x.c",
    "src/avm2/avm2_xml.c",
    "src/avm2/avm2_events.c",
    "src/avm2/avm2_text.c",
    "src/avm2/avm2_display.c",
    "src/avm2/avm2_stage3d.c",
    "src/avm2/avm2_jpegxr.c",   # stub unless -DSWF_HAVE_LIBJXR (graphics probe)
    "src/avm2/avm2_pixelbender.c",
    "src/avm2/avm2_filters.c",
    "src/avm2/avm2_bitmap.c",
    "src/avm2/avm2_media.c",
    "src/avm2/avm2_external.c",
    "src/avm2/avm2_flixel.c",
    "src/avm2/avm2_gc.c",
    "src/avm2/avm2_main.c",
]


def copy_avm2_third_party(build_dir):
    """Vendored deps the AVM2 tree links: QuickJS libregexp (RegExp) and the
    LZMA SDK (ByteArray.compress/uncompress("lzma"))."""
    for sub in ("quickjs-libregexp", "lzma"):
        for f in (SWFMODERN / "third_party" / sub).iterdir():
            if f.suffix in (".c", ".h"):
                shutil.copy2(f, build_dir)


_INCLUDE_RE = re.compile(rb'^[ \t]*#[ \t]*(?:include|include_next|embed)[ \t]*(.*)$', re.MULTILINE)
_HAS_INCLUDE_RE = re.compile(rb'__has_include[ \t]*\([ \t]*[<"]([^>"\n]+)[>"]')
_C_TOKEN_RE = re.compile(
    rb'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/', re.DOTALL)


_stripped = {}  # md5 of a runtime file -> its text without comments


def _without_comments(data):
    # Every test of a run scans the same runtime files, and stripping the large ones
    # takes half a second, so the results are kept. Not those of a test's own files.
    key = hashlib.md5(data).digest()
    if _stripped.get(key) is not None:
        return _stripped[key]
    # Strings stay: `//` inside one is not a comment.
    text = _C_TOKEN_RE.sub(lambda m: b" " if m.group(0)[:1] == b"/" else m.group(0), data)
    if not _stripped:
        for root in (SWFMODERN / "src", SWFMODERN / "include"):
            for f in root.rglob("*.[ch]"):
                _stripped[hashlib.md5(f.read_bytes()).digest()] = None
    if key in _stripped:
        _stripped[key] = text
    return text


class DefineScanner:
    """Which of the per-test -D flags each source file needs.

    A flag that a file does not need still changes its ccache key, so a flag that
    differs from test to test compiles the whole runtime again. A file gets a flag
    when the file, or any header it includes (found the way gcc finds them, in every
    #if arm), has the macro's name anywhere outside a comment. When the scan cannot
    follow an include it gives the file every flag: a flag too many costs a compile,
    a flag too few would be a wrong result.

    names: the macros to look for. flags: the rest of the command line, for its -I
    directories and its other macros.
    """

    def __init__(self, names, build_dir, flags):
        self.names = {n.encode() for n in names}
        self.build_dir = Path(build_dir)
        self.include_dirs = [self.build_dir / f[2:] for f in flags if f.startswith("-I")]
        self.flag_macros = {_define_name(f).encode() for f in flags if f.startswith("-D")}
        self._files = {}

    def _find(self, name, quoted, from_dir):
        for d in ([from_dir] if quoted else []) + self.include_dirs:
            if (d / name).is_file():
                return Path(os.path.normpath(d / name))
        return None  # a system header, which knows none of our names

    def _scan(self, path):
        """(names in the file, files it includes, macros it includes, its text)"""
        if path in self._files:
            return self._files[path]
        data = _without_comments(path.read_bytes())
        found = {n for n in self.names
                 if n in data and re.search(rb"\b" + n + rb"\b", data)}
        includes, macros = set(), set()
        targets = [t.strip() for t in _INCLUDE_RE.findall(data)]
        targets += [b'"' + t + b'"' for t in _HAS_INCLUDE_RE.findall(data)]
        for target in targets:
            m = re.match(rb'"([^"\n]+)"|<([^>\n]+)>', target)
            if m is None:
                macros.add(target)
                continue
            name = (m.group(1) or m.group(2)).decode("utf-8", "replace")
            inc = self._find(name, bool(m.group(1)), path.parent)
            if inc is not None:
                includes.add(inc)
        self._files[path] = (found, includes, macros, data)
        return self._files[path]

    def needed(self, src):
        """The names that src or its headers use, as a set of str."""
        names, macros, todo, seen = set(), set(), [Path(src)], set()
        while todo:
            path = todo.pop()
            if path in seen:
                continue
            seen.add(path)
            found, includes, file_macros, _ = self._scan(path)
            names |= found
            macros |= file_macros
            todo += includes
            if todo or not macros:
                continue
            # `#include MACRO`: follow each value the files seen so far give it. With
            # none, the macro is not defined and the #include is in a dead #if arm
            # (o1heap.c), or a system header defines it and names a system header.
            for macro in macros:
                if macro in self.flag_macros or not re.fullmatch(rb"\w+", macro):
                    return {n.decode() for n in self.names}
                define = re.compile(
                    rb"^[ \t]*#[ \t]*define[ \t]+" + macro + rb"\b(.*)$", re.MULTILINE)
                for user in seen:
                    for value in define.findall(self._scan(user)[3]):
                        m = re.match(rb'\s*["<]([^">\n]+)[">]', value)
                        if m is None:
                            return {n.decode() for n in self.names}
                        inc = self._find(m.group(1).decode("utf-8", "replace"), True, path.parent)
                        if inc is not None and inc not in seen:
                            todo.append(inc)
        return {n.decode() for n in names}


def _define_name(flag):
    return flag[2:].split("=", 1)[0]


def compile_native(test_dir, num_frames, build_dir, mode="no-graphics", has_image_comparisons=False, asan=False, use_ccache=True):
    """Compile generated C code with runtime into native binary.

    mode is one of: "no-graphics", "graphics".
    """
    mem_dir = build_dir / "memory"
    mem_dir.mkdir(exist_ok=True)

    # Copy runtime sources
    core_sources = [
        "src/actionmodern/action.c",
        "src/actionmodern/math.c",
        "src/actionmodern/date.c",
        "src/actionmodern/registered_class.c",
        "src/actionmodern/avm1_amf.c",
        "src/actionmodern/timer.c",
        "src/actionmodern/variables.c",
        "src/actionmodern/object.c",
        "src/actionmodern/action_queue.c",
        "src/actionmodern/sprite_frame_scripts.c",
        "src/actionmodern/image_decode.c",
        "src/actionmodern/video_codec.c",
        "src/actionmodern/unicode_case_tables.h",
        "src/utils.c",
        "src/amf_packet.c",
        "src/libswf/tag.c",
        # AVM1 BitmapData.draw() rasterizes timeline shapes/text through the CPU
        # shape rasterizer (s26 w2-tail-bitmap-draw), so it is base, not AVM2-only.
        "src/avm2/avm2_cpu_raster.c",
        # AVM1 BitmapData.applyFilter's non-ColorMatrix kinds re-compile
        # avm2_bitmap.c's kernel block (s27 w2-applyfilter-cm); the .inc copy
        # below keeps the *.c glob from building the whole AVM2 TU.
        "src/actionmodern/avm1_filter_kernels.c",
        "src/libswf/tag_stubs.c",
        "src/libswf/shape_hit_test.c",
        "src/libswf/ng_shared.c",
        "src/libswf/hit_test.c",
        "src/libswf/stb_image_impl.c",
        "src/memory/heap.c",
    ]
    if mode == "graphics":
        # Full graphics-mode runtime + offscreen Dawn rendering, native target.
        core_sources.append("src/libswf/swf.c")
        core_sources.append("src/libswf/capture.c")
        core_sources.append("src/libswf/graphics_stubs.c")
        core_sources.append("src/libswf/input_events.c")
        core_sources.append("src/audio/audio.c")
        core_sources.append("src/audio/audio_output_web.c")  # native stub branch
        core_sources.append("src/rendering/render_webgpu.c")
    else:
        core_sources.append("src/libswf/swf_core.c")

    # AVM2 (AS3) test: the recompiler produced RecompiledABC/. Add the AVM2
    # runtime module tree; -DSWF_AVM2 (below) routes main.c to runSWF_avm2()
    # instead of swf_core.c's swfStart(). AVM1 tests never compile src/avm2.
    is_avm2 = (test_dir / "RecompiledABC").exists()
    if is_avm2:
        core_sources.extend(AVM2_CORE_SOURCES)
        copy_avm2_third_party(build_dir)
    for src in core_sources:
        shutil.copy2(SWFMODERN / src, build_dir)
    shutil.copy2(SWFMODERN / "src/avm2/avm2_bitmap.c", build_dir / "avm2_bitmap_kernels.inc")

    # Archipelago Rando class. Two opt-in backends, both define -DWITH_AP so
    # rando.c references the seam; only the backend differs:
    #   WITH_AP=1    — native APCpp (rando_ap.cpp, g++ shim, links APCpp).
    #   RANDO_STUB=1 — synthetic no-network stub (rando_stub.c, plain C). The
    #                  deterministic Phase-3 Layer-1 glue substrate; no APCpp.
    # See archipelago-randomizer-integration.md and
    # archipelago-phase3-substrate-and-item-application.md.
    with_ap = os.environ.get("WITH_AP", "") in ("1", "true")
    rando_stub = os.environ.get("RANDO_STUB", "") in ("1", "true")
    if with_ap or rando_stub:
        shutil.copy2(SWFMODERN / "src/actionmodern/rando.c", build_dir)
        if rando_stub:
            shutil.copy2(SWFMODERN / "src/actionmodern/rando_stub.c", build_dir)
        else:
            shutil.copy2(SWFMODERN / "src/actionmodern/rando_ap.cpp", build_dir)

    shutil.copy2(SWFMODERN / "lib/c-hashmap/map.c", build_dir)
    shutil.copy2(SWFMODERN / "lib/o1heap/o1heap.c", build_dir)
    shutil.copy2(SWFMODERN / "lib/o1heap/o1heap.h", build_dir)
    shutil.copy2(SWFMODERN / "lib/stb/stb_image.h", build_dir)
    shutil.copy2(SWFMODERN / "lib/stb/stb_image_write.h", build_dir)
    shutil.copy2(SWFMODERN / "include/memory/heap.h", mem_dir)
    # Copy libtess2 tessellation library
    libtess2_dir = SWFMODERN / "third_party" / "libtess2"
    if libtess2_dir.exists():
        for f in libtess2_dir.iterdir():
            if f.suffix in (".c", ".h"):
                shutil.copy2(f, build_dir)
    shutil.copy2(MAIN_C, build_dir)

    # Copy generated files for main SWF
    for folder in ["RecompiledScripts", "RecompiledTags", "RecompiledABC"]:
        src_dir = test_dir / folder
        if src_dir.exists():
            for f in src_dir.iterdir():
                if f.suffix in (".c", ".h"):
                    shutil.copy2(f, build_dir)

    # Handle child SWFs (multi-SWF tests like loadMovie)
    child_swfs = find_child_swfs(test_dir, extract_dir=build_dir)
    child_prefixes = []
    has_children = len(child_swfs) > 0

    # Read parent's MAX_STRING_ID to offset child string_ids (avoid var_array collision)
    parent_max_string_id = 0
    parent_script_defs = build_dir / "script_defs.c"
    if parent_script_defs.exists():
        for m in re.finditer(r'#define\s+MAX_STRING_ID\s+(\d+)', parent_script_defs.read_text(errors="replace")):
            parent_max_string_id = max(parent_max_string_id, int(m.group(1)))

    next_string_id_offset = parent_max_string_id + 1  # +1 to leave a gap

    for child_idx, child_swf in enumerate(child_swfs):
        child_movie_id = child_idx + 1  # 0 = main SWF, 1+ = children
        child_file_size = child_swf.stat().st_size if child_swf.exists() else 0
        # The registry key is the path the test's URL uses. Flat children key
        # as their filename; a nested one keys as "child/child.swf", which is
        # also what makes two same-named children in different subdirectories
        # (loader_duplicate_class) distinct symbols.
        child_name = _child_key(test_dir, child_swf)

        # Check if child is an image (PNG/JPEG with .swf extension)
        image_dims = _detect_image_child(child_swf)
        if image_dims is not None:
            prefix = generate_image_movie_file(
                child_name, build_dir,
                image_width=image_dims[0], image_height=image_dims[1],
                file_size=child_file_size, movie_id=child_movie_id)
            if prefix:
                child_prefixes.append(prefix)
            continue

        child_recomp_dir = build_dir / f"_child_{_sanitize_prefix(child_name)}"
        child_recomp_dir.mkdir(exist_ok=True)
        # loader-arc tranche 6: an AVM2 child's tables link alongside the
        # parent's under a per-child symbol prefix, with its character ids
        # lifted clear of the parent's range by CHILD_CHAR_ID_STRIDE.
        child_sym_prefix = f"{_sanitize_prefix(child_name)}_"
        child_char_base = child_movie_id * CHILD_CHAR_ID_STRIDE
        if recompile_child_swf(child_swf, child_recomp_dir,
                               symbol_prefix=child_sym_prefix,
                               char_id_base=child_char_base,
                               curve_tol=get_curve_tol_twips(test_dir)):
            # Detect prelude SWFs by filename convention (prelude_*.swf)
            child_is_prelude = child_swf.name.startswith("prelude_")
            # An AVM2 child: its prefixed ABC/timeline tables compile into the
            # same build dir (the *.c glob picks them up) and the MovieEntry
            # points at the aggregate they end with.
            # Only when the PARENT is an AVM2 test. An AVM1 parent does not
            # compile src/avm2 at all (is_avm2 gates the whole module tree),
            # so linking an AVM2 child's tables into it is an undefined-symbol
            # wall — that is `mixed_avm/avm1_loads_avm2`, and it belongs to the
            # dual-VM arc, not here. Same for a parent whose own ABC failed to
            # emit (the deliberately-malformed `verify_method_info_*` SWFs).
            child_abc = child_recomp_dir / "RecompiledABC"
            child_tables_sym = None
            if is_avm2 and child_abc.exists():
                for f in child_abc.iterdir():
                    if f.suffix in (".c", ".h"):
                        shutil.copy2(f, build_dir)
                if (child_abc / f"{child_sym_prefix}abc_timeline.c").exists():
                    child_tables_sym = f"{child_sym_prefix}avm2_movie_tables"
            prefix = generate_child_movie_file(
                child_name, child_recomp_dir, build_dir,
                swf_file_size=child_file_size, movie_id=child_movie_id,
                string_id_offset=next_string_id_offset,
                is_prelude=child_is_prelude,
                avm2_tables_symbol=child_tables_sym,
                swf_bytes=decompressed_swf_bytes(child_swf),
                raw_bytes=child_swf.read_bytes() if child_swf.exists() else None)
            if prefix:
                child_prefixes.append(prefix)
                # Read child's MAX_STRING_ID and advance offset for next child
                child_defs = child_recomp_dir / "RecompiledScripts" / "script_defs.c"
                if child_defs.exists():
                    child_max = 0
                    for m in re.finditer(r'#define\s+MAX_STRING_ID\s+(\d+)', child_defs.read_text(errors="replace")):
                        child_max = max(child_max, int(m.group(1)))
                    next_string_id_offset += child_max + 1
        elif is_avm2:
            # Recompilation failed: the file is not a readable SWF (empty, or
            # header-less garbage). Register a byte-only shell anyway so
            # `Loader.load` RESOLVES it and reports the #2124 "unknown type"
            # ioError Flash reports, instead of staying silent
            # (from_shumway/as3-loader/bug1157243/{empty,invalid}).
            # AVM2 parents only — see generate_malformed_movie_file.
            prefix = generate_malformed_movie_file(
                child_name, build_dir, child_file_size,
                child_swf.read_bytes() if child_swf.exists() else None,
                movie_id=child_movie_id)
            if prefix:
                child_prefixes.append(prefix)

    # Handle self-loading SWFs (test.swf loads itself into a child MC)
    self_load = get_self_load(test_dir)
    if self_load:
        has_children = True
        # Parse SWF version and dimensions from constants.h
        constants_h = build_dir / "constants.h"
        sl_version = 8
        sl_width = 550
        sl_height = 400
        sl_frame_count = 1
        if constants_h.exists():
            ctext = constants_h.read_text(errors="replace")
            m = re.search(r"#define\s+SWF_VERSION\s+(\d+)", ctext)
            if m: sl_version = int(m.group(1))
            m = re.search(r"#define\s+FRAME_WIDTH\s+(\d+)", ctext)
            if m: sl_width = int(m.group(1))
            m = re.search(r"#define\s+FRAME_HEIGHT\s+(\d+)", ctext)
            if m: sl_height = int(m.group(1))
            m = re.search(r"#define\s+SWF_FRAME_COUNT\s+(\d+)", ctext)
            if m: sl_frame_count = int(m.group(1))
        # Get file size
        test_swf_path = test_dir / "test.swf"
        sl_file_size = test_swf_path.stat().st_size if test_swf_path.exists() else 0
        # Generate a MovieEntry for test.swf that references the main movie's functions
        lines = []
        lines.append("// Auto-generated self-load MovieEntry for test.swf")
        lines.append("#include <libswf/swf.h>")
        lines.append("")
        lines.append("extern void tagInit(SWFAppContext* app_context);")
        lines.append("extern frame_func frame_funcs[];")
        lines.append("")
        # loader-arc tranche 8: an AS3 self-load goes through the same pipeline
        # a child SWF does, so the entry needs the MAIN movie's aggregate (new
        # in RecompiledABC/avm2_movie_tables.c) plus the bytes a URLLoader fetch
        # of test.swf and the loadBytes size-match both work off.
        sl_tables = "NULL"
        sl_bytes_ptr, sl_bytes_len = "NULL", 0
        sl_raw_ptr, sl_raw_len = "NULL", 0
        if is_avm2 and (build_dir / "avm2_movie_tables.c").exists():
            lines.append("#include <avm2/avm2_abc.h>")
            lines.append("extern const Avm2MovieTables avm2_movie_tables;")
            sl_tables = "&avm2_movie_tables"
            sl_swf_bytes = decompressed_swf_bytes(test_swf_path)
            sl_raw = test_swf_path.read_bytes() if test_swf_path.exists() else None
            if sl_swf_bytes:
                sl_bytes_len = len(sl_swf_bytes)
                lines.append("static const u8 self_swf_bytes[] = {")
                for i in range(0, sl_bytes_len, 16):
                    lines.append("    " + "".join(f"{b}," for b in sl_swf_bytes[i:i + 16]))
                lines.append("};")
                sl_bytes_ptr = "self_swf_bytes"
            if sl_raw:
                sl_raw_len = len(sl_raw)
                if sl_swf_bytes and bytes(sl_raw) == bytes(sl_swf_bytes):
                    sl_raw_ptr = sl_bytes_ptr
                else:
                    lines.append("static const u8 self_raw_bytes[] = {")
                    for i in range(0, sl_raw_len, 16):
                        lines.append("    " + "".join(f"{b}," for b in sl_raw[i:i + 16]))
                    lines.append("};")
                    sl_raw_ptr = "self_raw_bytes"
        lines.append("")
        lines.append("MovieEntry self_movie_entry = {")
        lines.append('    .filename = "test.swf",')
        lines.append("    .frame_funcs = frame_funcs,")
        lines.append("    .init_func = tagInit,")
        lines.append(f"    .swf_version = {sl_version},")
        lines.append(f"    .frame_count = {sl_frame_count},")
        lines.append(f"    .stage_width = {sl_width},")
        lines.append(f"    .stage_height = {sl_height},")
        lines.append(f"    .file_size = {sl_file_size},")
        lines.append("    .movie_id = 0,")  # Self-load: same movie as parent
        lines.append(f"    .avm2_tables = {sl_tables},")
        lines.append(f"    .swf_bytes = {sl_bytes_ptr},")
        lines.append(f"    .swf_bytes_len = {sl_bytes_len},")
        lines.append(f"    .raw_bytes = {sl_raw_ptr},")
        lines.append(f"    .raw_bytes_len = {sl_raw_len},")
        lines.append("};")
        (build_dir / "movie_self.c").write_text("\n".join(lines))
        child_prefixes.append("self")

    if has_children:
        generate_movie_registry(child_prefixes, build_dir)

    # The root movie's own image, for LoaderInfo.bytes (gated — see the helper).
    generate_root_swf_bytes(test_dir, build_dir)

    # Handle data files (loadVariables tests: testvars.txt, etc.)
    data_files = find_data_files(test_dir)
    has_data_files = len(data_files) > 0
    if has_data_files:
        generate_data_registry(data_files, build_dir)

    # Handle test harness (per-test custom C code, e.g. ExternalInterface mock)
    test_harness = test_dir / "test_harness.c"
    has_test_harness = test_harness.exists()
    if has_test_harness:
        shutil.copy2(test_harness, build_dir)

    # Compile
    inc = SWFMODERN / "include"
    # Per-test defines, each given only to the files that name it (DefineScanner).
    extra_defines = []
    # The same, but SWFRECOMP_EXTRA_DEFINES can override them.
    early_defines = []
    # Defines every file gets.
    global_defines = []
    # Opt-in extra compile defines (space-separated -DFOO tokens), e.g.
    # SWFRECOMP_EXTRA_DEFINES="-DAVM2_SLOT_VERIFY" to validate the compile-time
    # slot-specialization numbering against the runtime resolve.
    _extra = os.environ.get("SWFRECOMP_EXTRA_DEFINES", "").strip()
    if _extra:
        global_defines.extend(_extra.split())
    mock_time = get_mock_date_time(test_dir)
    if mock_time is None:
        # Default mock time matches Ruffle's deterministic mode:
        # 2001-02-03 04:05:06 NPT (UTC+5:45) = 981152406000 ms since epoch
        mock_time = 981152406000
    extra_defines.append(f"-DMOCK_DATE_TIME={mock_time}LL")
    mock_platform = get_mock_platform(test_dir)
    if mock_platform is None:
        mock_platform = 1  # Linux -- Ruffle's universal default, see the helper
    extra_defines.append(f"-DMOCK_PLATFORM={mock_platform}")
    extra_defines.extend(variant_defines(test_dir))
    extra_defines.extend(avm2_atom_bits_defines(test_dir))
    extra_defines.extend(screen_size_defines(test_dir))
    if get_log_fetch(test_dir):
        extra_defines.append("-DLOG_FETCH=1")
    if get_runtime_is_air(test_dir):
        extra_defines.append("-DSWF_RUNTIME_AIR=1")
    if get_player_mode_is_release(test_dir):
        extra_defines.append("-DSWF_PLAYER_MODE_RELEASE=1")
    if re.search(r'^\s*with_audio\s*=\s*true\s*$',
                 (test_dir / "test.toml").read_text() if (test_dir / "test.toml").exists() else "",
                 re.MULTILINE):
        extra_defines.append("-DSWF_HARNESS_WITH_AUDIO=1")
    _gpu_layers = get_gpu_max_texture_array_layers(test_dir)
    if _gpu_layers is not None:
        extra_defines.append(f"-DSWF_GPU_MAX_TEXTURE_ARRAY_LAYERS={_gpu_layers}")
    if is_avm2:
        extra_defines.append("-DSWF_AVM2")
    viewport = get_viewport_dimensions(test_dir)
    if viewport is not None:
        extra_defines.append(f"-DVIEWPORT_WIDTH={viewport[0]}")
        extra_defines.append(f"-DVIEWPORT_HEIGHT={viewport[1]}")
        # flash.system.Capabilities.screenResolution* is the viewport divided
        # by the HiDPI scale factor (Ruffle capabilities.rs).
        extra_defines.append(f"-DVIEWPORT_SCALE_FACTOR={get_scale_factor(test_dir)}")
    if has_children:
        extra_defines.append("-DHAS_CHILD_MOVIES")
    if has_data_files:
        extra_defines.append("-DHAS_DATA_FILES")
    if has_test_harness:
        extra_defines.append("-DHAS_TEST_HARNESS")
    # Pass max execution duration for script timeout
    max_exec_ms = get_max_execution_duration(test_dir)
    if max_exec_ms > 0:
        extra_defines.append(f"-DMAX_EXECUTION_MS={max_exec_ms}")
    # Pass SWF file size for getBytesLoaded/getBytesTotal
    # Use the uncompressed size from the SWF header (bytes 4-7), not the file system size,
    # because Flash reports the uncompressed size for compressed (CWS/ZWS) SWFs.
    test_swf = test_dir / "test.swf"
    if test_swf.exists():
        import struct
        with open(test_swf, "rb") as swf_f:
            swf_header = swf_f.read(8)
        if len(swf_header) >= 8:
            swf_file_size = struct.unpack("<I", swf_header[4:8])[0]
        else:
            swf_file_size = test_swf.stat().st_size
        # These sizes differ for every test. Only libswf/movie_values.h, swf.c and
        # swf_core.c may read them: a runtime file that does misses ccache on every
        # test. action.c did on 2026-12-24, and CI ran into its step timeouts.
        extra_defines.append(f"-DSWF_FILE_SIZE={swf_file_size}")
        _avail = _swf_available_len(test_swf)
        if _avail is not None and _avail < swf_file_size:
            extra_defines.append(f"-DSWF_BYTES_LOADED={_avail}")
        # LoaderInfo.bytesLoaded/bytesTotal for the ROOT movie report the
        # actual downloaded (on-disk, still-compressed) byte count — Ruffle
        # returns swf.compressed_len(). This differs from SWF_FILE_SIZE (the
        # uncompressed header size used by AVM1 getBytesLoaded/getBytesTotal).
        extra_defines.append(f"-DSWF_ONDISK_SIZE={test_swf.stat().st_size}")
    # Pass movie URL matching Ruffle's VFS format (file:///test.swf). The
    # GAME_SWF_URL env override lets a Seedling-style bring-up drive the
    # portal-URL auto-start path (a non-file:// URL) headlessly without
    # editing this file — see the avm2-stage12-seedling memory.
    swf_url = os.environ.get("GAME_SWF_URL", "file:///test.swf")
    extra_defines.append(f'-DSWF_URL="{swf_url}"')
    # Build compiler flags based on mode
    mode_defines = []
    mode_includes = []
    mode_libs = []
    freetype_flags = []  # for device_freetype.c alone
    if mode == "graphics":
        # Full graphics native: NO_GRAPHICS NOT defined; OFFSCREEN_RENDER
        # tells render_webgpu.c to skip SDL3 / browser paths.
        mode_defines = ["-DUSE_WEBGPU", "-DOFFSCREEN_RENDER", "-DNDEBUG"]
        if has_image_comparisons:
            early_defines.append("-DHEADLESS_RENDER_ENABLED")
        # Stage quality -> MSAA sample count (render_webgpu.c). Only emitted when
        # it differs from the runtime default of 4, so every quality != "low"
        # test keeps a byte-identical compile command (and its ccache entry).
        msaa_samples = get_msaa_samples(test_dir)
        if msaa_samples != 4:
            early_defines.append(f"-DMSAA_SAMPLES={msaa_samples}")
        mode_includes = [
            f"-I{inc}/rendering",
            f"-I{STB_DIR}",
            f"-I{DAWN_INSTALL}/include",
        ]
        mode_libs = [
            str(DAWN_INSTALL / "lib" / "libwebgpu_dawn.a"),
            "-lstdc++", "-lpthread", "-ldl",
        ]
        # libavcodec for Flash video codec coverage (Sorenson Spark, VP6, H.264,
        # etc.). See SWFRecompDocs/plans/video-codec-support-plan.md. Probe via
        # pkg-config; if libavcodec isn't installed, video_codec.c falls back to
        # ScreenVideo-only mode (only codec id 3 decodes).
        try:
            av_cflags = subprocess.check_output(
                ["pkg-config", "--cflags", "libavcodec", "libavutil", "libswscale"],
                stderr=subprocess.DEVNULL,
            ).decode().split()
            av_libs = subprocess.check_output(
                ["pkg-config", "--libs", "libavcodec", "libavutil", "libswscale"],
                stderr=subprocess.DEVNULL,
            ).decode().split()
            mode_defines.append("-DSWF_HAVE_LIBAVCODEC")
            mode_includes.extend(av_cflags)
            mode_libs.extend(av_libs)
        except (subprocess.CalledProcessError, FileNotFoundError):
            pass
        # jxrlib (libjxr-dev) + liblzma for JPEG-XR: Loader-loaded .jxr and
        # Stage3D ATF formats 1/4 (Ruffle's `jpegxr` crate wraps the same
        # jxrlib). Probe like libavcodec; absent, those decode paths stay off.
        try:
            jxr_cflags = subprocess.check_output(
                ["pkg-config", "--cflags", "libjxr", "liblzma"],
                stderr=subprocess.DEVNULL,
            ).decode().split()
            jxr_libs = subprocess.check_output(
                ["pkg-config", "--libs", "libjxr", "liblzma"],
                stderr=subprocess.DEVNULL,
            ).decode().split()
            mode_defines.append("-DSWF_HAVE_LIBJXR")
            mode_includes.extend(jxr_cflags)
            mode_libs.extend(jxr_libs)
        except (subprocess.CalledProcessError, FileNotFoundError):
            pass
    else:
        mode_defines = ["-DNO_GRAPHICS"]
        # Nothing is drawn, but scripts can read the stage quality.
        if get_msaa_samples(test_dir) == 1:
            early_defines.append("-DMSAA_SAMPLES=1")

    # Flash-on-Linux device text. The file is added only for the tests that
    # ask for it; the runtime refers to it weakly, so no other test's
    # compile or link command changes.
    if get_freetype_fonts(test_dir):
        try:
            ft_cflags = subprocess.check_output(
                ["pkg-config", "--cflags", "freetype2"], stderr=subprocess.DEVNULL,
            ).decode().split()
            ft_libs = subprocess.check_output(
                ["pkg-config", "--libs", "freetype2"], stderr=subprocess.DEVNULL,
            ).decode().split()
            shutil.copy2(SWFMODERN / "src/rendering/device_freetype.c", build_dir)
            freetype_flags = ft_cflags
            mode_libs.extend(ft_libs)
        except (subprocess.CalledProcessError, FileNotFoundError):
            print(f"WARNING: {test_dir.name} asks for FreeType device text; "
                  "libfreetype-dev is not installed, drawing outlines")

    # Archipelago (opt-in via WITH_AP=1): define WITH_AP + add APCpp include for
    # the C sources, and collect the prebuilt static libs for the link step.
    ap_includes = []
    ap_libs = []
    ap_root = Path(os.environ.get("AP_ROOT", Path.home() / "CC" / "APCpp"))
    # Either backend makes rando.c reference the seam.
    if with_ap or rando_stub:
        mode_defines.append("-DWITH_AP")
    # Only the real APCpp backend needs the include path + static libs; the stub
    # (rando_stub.c) is plain C in the *.c glob with no external deps.
    if with_ap:
        ap_build = ap_root / "build"
        ap_static = ap_build / "libAPCpp-static.a"
        if not ap_static.exists():
            return False, (f"WITH_AP set but APCpp not built at {ap_build}. "
                           f"Build it: cmake -S {ap_root} -B {ap_build} "
                           f"-DCMAKE_BUILD_TYPE=Release && cmake --build {ap_build} -j")
        ap_includes = [f"-I{ap_root}"]
        ap_libs = [
            str(ap_static),
            str(ap_build / "IXWebSocket" / "libixwebsocket.a"),
            str(ap_build / "lib" / "libjsoncpp.a"),
            "-lssl", "-lcrypto", "-lpthread", "-lstdc++",
        ]

    # Sanitizer flags for crash debugging
    sanitizer_flags = []
    opt_level = "-O2"
    if asan:
        sanitizer_flags = ["-fsanitize=address", "-fno-omit-frame-pointer", "-g"]
        opt_level = "-O1"  # ASan needs at least -O1 but -O2 can hide issues
    # SWFRECOMP_OPT_LEVEL overrides the optimization level (default -O2 / -O1
    # under ASan). Bring-up lever for huge single-TU AVM2 games (e.g. a Seedling
    # rebuilt with one DoABC tag emits a ~13 MB abc0_methods.c that exceeds the
    # -O2 compile budget) — set -O0 to compile in a fraction of the time.
    _opt_env = os.environ.get("SWFRECOMP_OPT_LEVEL")
    if _opt_env and not asan:
        opt_level = _opt_env

    # ccache speeds up repeat compiles massively (action.c alone is ~50s at -O2,
    # ~0.01s on a cache hit). Auto-detect and wrap gcc unless disabled. ccache
    # hashes preprocessed output, so hits happen whenever the preprocessed
    # source is identical — i.e. same macros that the file actually references.
    cc = ["gcc"]
    cc_env = None
    # Each test builds in a fresh tempfile.TemporaryDirectory so absolute paths
    # differ every run. -ffile-prefix-map strips the tempdir prefix from source
    # references in the preprocessed output so ccache sees identical content.
    prefix_map_flags = [f"-ffile-prefix-map={build_dir}=."]
    if use_ccache and shutil.which("ccache") and not asan:
        cc = ["ccache", "gcc"]
        cc_env = os.environ.copy()
        cc_env.setdefault("CCACHE_NOHASHDIR", "1")
        cc_env.setdefault("CCACHE_BASEDIR", "/tmp")
        cc_env.setdefault(
            "CCACHE_SLOPPINESS",
            "include_file_mtime,include_file_ctime,time_macros,locale",
        )

    # Split into two passes: per-file .o compile (cacheable), then link.
    # One-shot gcc src1.c src2.c ... -o bin bypasses ccache because ccache only
    # caches single-file compilations. Compiling per-file also lets unchanged
    # sources hit the cache while the changed generated scripts recompile.
    if os.environ.get("SWF_BROWSER_ARMS_TU") and "-DOFFSCREEN_RENDER" in mode_defines:
        # Browser-arm harness (see SWF_BROWSER_ARMS_TU below): symbols action.c
        # defines only under NO_GRAPHICS||OFFSCREEN_RENDER but the CI-graphics
        # TUs still reference. Weak, so a non-harness build never sees them.
        # In the real browser build graphics_stubs.c supplies the globals and
        # the callers of the three functions are compiled out.
        (build_dir / "zz_browser_arm_shim.c").write_text(
            "typedef struct FocusRectInfo FocusRectInfo;\n"
            "__attribute__((weak)) int g_settarget_none = 0;\n"
            "__attribute__((weak)) int g_settarget_invalid = 0;\n"
            "__attribute__((weak)) int g_settarget_explicit_root = 0;\n"
            "__attribute__((weak)) int g_clone_depth_already_unbiased = 0;\n"
            "__attribute__((weak)) void actionRewindCleanup(void* a) { (void)a; }\n"
            "__attribute__((weak)) void actionRenameMovieClip(const char* o, const char* n) { (void)o; (void)n; }\n"
            "__attribute__((weak)) int actionGetFocusRectInfo(FocusRectInfo* o) { (void)o; return 0; }\n")
    sources = sorted(build_dir.glob("*.c"))
    # Use "-I." for the per-test build dir and run gcc with cwd=build_dir so the
    # command line is identical across runs (no random tmpdir name embedded in
    # -I or source path). Combined with -ffile-prefix-map, this lets ccache
    # see identical preprocessed output across independent test builds.
    early_defines.append(f"-DMAX_FRAMES={num_frames}")
    common_flags = [
        *mode_defines,
        "-D_POSIX_C_SOURCE=200809L",
        *global_defines,
        "-I.",
        f"-I{inc}",
        f"-I{inc}/actionmodern",
        f"-I{inc}/libswf",
        f"-I{inc}/memory",
        f"-I{SWFMODERN}/lib/c-hashmap",
        *mode_includes,
        *ap_includes,
        *prefix_map_flags,
        "-w",
        "-std=c17",
        opt_level,
        # The runtime and generated code type-pun numbers through VAL() and
        # the char STACK buffer; gcc's -O2 TBAA has dropped such stores (s25
        # with-scope miscompile). VAL() is may_alias now (action.h); this flag
        # covers the remaining raw puns. Same flag on every build path.
        "-fno-strict-aliasing",
        # SWF_DEBUG_INFO=1 adds line tables (function names + file:line, no
        # locals) so a core dump captured by SWF_CORE_CAPTURE_DIR yields a
        # readable backtrace instead of bare symbol names. -g1 does not change
        # codegen, so it cannot perturb the crash it is there to explain.
        *(["-g1"] if os.environ.get("SWF_DEBUG_INFO") == "1" else []),
        *sanitizer_flags,
    ]

    # SWFRECOMP_COMPILE_TIMEOUT overrides the per-file gcc/link timeout (default
    # 300 s). Bring-up lever for huge single-TU AVM2 games — a ~13 MB
    # abc0_methods.c can exceed 300 s even at -O0 on a slow box.
    compile_timeout = 300
    _ct_env = os.environ.get("SWFRECOMP_COMPILE_TIMEOUT")
    if _ct_env:
        try:
            compile_timeout = max(1, int(_ct_env))
        except ValueError:
            pass

    # SWF_BROWSER_ARMS_TU=action.c[,tag.c]: browser-arm harness (s27
    # w1-browser-avm1-gaps). In --mode=graphics, compile the named TUs WITHOUT
    # -DOFFSCREEN_RENDER / -DHEADLESS_RENDER_ENABLED, so their
    # `#if NO_GRAPHICS || OFFSCREEN_RENDER ... #else` gates take the arm the
    # browser-WASM build takes, while the rest of the binary stays the CI
    # graphics build. Only valid for TUs that do not touch
    # WebGPURenderContext (whose layout differs by OFFSCREEN_RENDER); action.c
    # qualifies. Not a browser build: it runs one TU's browser arms natively.
    #
    # FIDELITY LIMIT (measured in the real browser, s27 browser-arms-land):
    # tag.c / swf.c / tag_stubs.c stay CI-graphics, so a row that passes here
    # can still fail in the browser when it depends on
    #   1. a definition-time table the browser never fills (tagDefineButton's
    #      ng_record_button was gated NG||OR: the harness passed avm1/color,
    #      the browser resolved `btn` to _root). gate_inventory.py flags these
    #      as `browser-registry`.
    #   2. the browser's LAZY sprite build: browser tagPlaceObject2 skips
    #      ng_on_place_object2 / process_sprite_needs_init, and sprite children
    #      exist only after tagShowFrame's advance_sprite_frames. A frame-N
    #      DoAction querying a sprite placed on frame N (getBounds, nested
    #      clip.clip lookups) sees no children (avm1/movieclip_getbounds).
    #   3. AQ_KIND_LOAD ordering (browser queue_clip_load_events_kind):
    #      onClipEvent(load) order differs (avm1/duplicate_movie_clip).
    # Confirm harness passes with tools/browser-test/child_probe/.
    browser_tus = set(filter(None, os.environ.get("SWF_BROWSER_ARMS_TU", "").split(",")))
    browser_flags = [f for f in common_flags if f != "-DOFFSCREEN_RENDER"]
    scanner = DefineScanner(
        {_define_name(f) for f in early_defines + extra_defines}, build_dir, common_flags)

    objects = []
    try:
        for src in sources:
            obj = src.with_suffix(".o")
            objects.append(obj)
            _browser = src.name in browser_tus and "-DOFFSCREEN_RENDER" in common_flags
            _needed = scanner.needed(src)
            _flags = [*(f for f in early_defines if _define_name(f) in _needed
                        and not (_browser and f == "-DHEADLESS_RENDER_ENABLED")),
                      *(browser_flags if _browser else common_flags),
                      *(f for f in extra_defines if _define_name(f) in _needed)]
            if src.name == "device_freetype.c":
                _flags = [*_flags, *freetype_flags]
            # The Flex framework inside a `.swz` is ~20 MB of generated C in one
            # file: 187 s at -O2, 45 s at -O0. The tests only look classes up.
            if "_swz_" in src.name and src.name.endswith("_methods.c"):
                _flags = [*_flags, "-O0"]
            proc = subprocess.Popen(
                [*cc, "-c", src.name, *_flags, "-o", obj.name],
                cwd=str(build_dir),
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                env=cc_env,
            )
            stdout, stderr = proc.communicate(timeout=compile_timeout)
            if proc.returncode != 0:
                return False, stderr.decode("utf-8", errors="replace")

        # Compile the APCpp C++ shim with g++ (rando_ap.cpp is not in the C
        # glob). Its .o joins the link below.
        if with_ap:
            shim_obj = build_dir / "rando_ap.o"
            objects.append(shim_obj)
            proc = subprocess.Popen(
                ["g++", "-c", "rando_ap.cpp", "-std=c++11", "-DWITH_AP",
                 f"-I{ap_root}", f"-I{ap_root}/jsoncpp/include",
                 f"-I{inc}", f"-I{inc}/actionmodern", f"-I{inc}/memory",
                 *sanitizer_flags, opt_level, "-o", "rando_ap.o"],
                cwd=str(build_dir),
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
            )
            stdout, stderr = proc.communicate(timeout=compile_timeout)
            if proc.returncode != 0:
                return False, stderr.decode("utf-8", errors="replace")

        # Link (no ccache; linking is not the bottleneck)
        proc = subprocess.Popen(
            [
                "gcc",
                *[str(o) for o in objects],
                *sanitizer_flags,
                "-o", str(build_dir / "test_run"),
                "-lm", "-lz",
                *mode_libs,
                *ap_libs,
            ],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )
        stdout, stderr = proc.communicate(timeout=compile_timeout)
        return proc.returncode == 0, stderr.decode("utf-8", errors="replace")
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.wait()
        return False, "compilation timed out"


EMSDK_ENV = PROJECT_ROOT / "emsdk" / "emsdk_env.sh"


def compile_wasm(test_dir, num_frames, build_dir):
    """Compile generated C code with Emscripten into WASM.

    Reuses compile_native's setup (runtime copy, child SWFs, etc.) then
    compiles with emcc instead of gcc.  Output: build_dir/test.js + test.wasm.
    """
    mem_dir = build_dir / "memory"
    mem_dir.mkdir(exist_ok=True)

    # Copy runtime sources (NO_GRAPHICS mode)
    core_sources = [
        "src/actionmodern/action.c",
        "src/actionmodern/math.c",
        "src/actionmodern/date.c",
        "src/actionmodern/registered_class.c",
        "src/actionmodern/avm1_amf.c",
        "src/actionmodern/timer.c",
        "src/actionmodern/variables.c",
        "src/actionmodern/object.c",
        "src/actionmodern/action_queue.c",
        "src/actionmodern/sprite_frame_scripts.c",
        "src/actionmodern/image_decode.c",
        "src/actionmodern/video_codec.c",
        "src/actionmodern/unicode_case_tables.h",
        "src/utils.c",
        "src/amf_packet.c",
        "src/libswf/tag.c",
        "src/libswf/ng_shared.c",
        "src/libswf/hit_test.c",
        "src/libswf/stb_image_impl.c",
        "src/memory/heap.c",
        "src/libswf/swf_core.c",
        "src/libswf/tag_stubs.c",
        "src/libswf/shape_hit_test.c",
        "src/actionmodern/avm1_filter_kernels.c",   # AVM1 applyFilter (s27)
        "src/avm2/avm2_cpu_raster.c",               # AVM1 draw() (s26)
    ]

    # AVM2 (AS3) test — same trigger and same module tree as compile_native.
    # The NO_GRAPHICS wasm build takes runSWF_avm2's plain bounded frame loop
    # (its while(1)+emscripten_sleep browser loop is `__EMSCRIPTEN__ &&
    # !NO_GRAPHICS`), so it needs no ASYNCIFY and runs to completion under node.
    is_avm2 = (test_dir / "RecompiledABC").exists()
    if is_avm2:
        core_sources.extend(AVM2_CORE_SOURCES)
        copy_avm2_third_party(build_dir)

    for src in core_sources:
        shutil.copy2(SWFMODERN / src, build_dir)
    shutil.copy2(SWFMODERN / "src/avm2/avm2_bitmap.c", build_dir / "avm2_bitmap_kernels.inc")

    # Archipelago Rando (opt-in via WITH_AP=1). WASM uses the EM_JS impl
    # (rando_ap_wasm.c → archipelago.js), NOT the native APCpp shim. See
    # SWFRecompDocs/plans/archipelago-phase2-wasm-bridge.md.
    with_ap = os.environ.get("WITH_AP", "") in ("1", "true")
    if with_ap:
        shutil.copy2(SWFMODERN / "src/actionmodern/rando.c", build_dir)
        shutil.copy2(SWFMODERN / "src/actionmodern/rando_ap_wasm.c", build_dir)

    shutil.copy2(SWFMODERN / "lib/c-hashmap/map.c", build_dir)
    shutil.copy2(SWFMODERN / "lib/o1heap/o1heap.c", build_dir)
    shutil.copy2(SWFMODERN / "lib/o1heap/o1heap.h", build_dir)
    shutil.copy2(SWFMODERN / "lib/stb/stb_image.h", build_dir)
    shutil.copy2(SWFMODERN / "lib/stb/stb_image_write.h", build_dir)
    shutil.copy2(SWFMODERN / "include/memory/heap.h", mem_dir)
    libtess2_dir = SWFMODERN / "third_party" / "libtess2"
    if libtess2_dir.exists():
        for f in libtess2_dir.iterdir():
            if f.suffix in (".c", ".h"):
                shutil.copy2(f, build_dir)
    shutil.copy2(MAIN_C, build_dir)

    # Copy generated files for main SWF
    for folder in ["RecompiledScripts", "RecompiledTags", "RecompiledABC"]:
        src_dir = test_dir / folder
        if src_dir.exists():
            for f in src_dir.iterdir():
                if f.suffix in (".c", ".h"):
                    shutil.copy2(f, build_dir)

    # Handle child SWFs (same logic as compile_native)
    child_swfs = find_child_swfs(test_dir, extract_dir=build_dir)
    child_prefixes = []
    has_children = len(child_swfs) > 0
    parent_max_string_id = 0
    parent_script_defs = build_dir / "script_defs.c"
    if parent_script_defs.exists():
        for m in re.finditer(r'#define\s+MAX_STRING_ID\s+(\d+)', parent_script_defs.read_text(errors="replace")):
            parent_max_string_id = max(parent_max_string_id, int(m.group(1)))
    next_string_id_offset = parent_max_string_id + 1
    for child_idx, child_swf in enumerate(child_swfs):
        child_movie_id = child_idx + 1
        child_file_size = child_swf.stat().st_size if child_swf.exists() else 0
        child_name = _child_key(test_dir, child_swf)
        image_dims = _detect_image_child(child_swf)
        if image_dims is not None:
            prefix = generate_image_movie_file(
                child_name, build_dir,
                image_width=image_dims[0], image_height=image_dims[1],
                file_size=child_file_size, movie_id=child_movie_id)
            if prefix:
                child_prefixes.append(prefix)
            continue
        child_recomp_dir = build_dir / f"_child_{_sanitize_prefix(child_name)}"
        child_recomp_dir.mkdir(exist_ok=True)
        # char_id_base must be passed here too. It used to be absent, and the
        # child's ids came out raw from the recompiler and were re-based
        # afterwards by generate_child_movie_file's CHARID() substitution; with
        # the offset moved into the recompiler, NOT passing it would leave a
        # WASM-built child's dictionary colliding with its parent's. No symbol
        # prefix: compile_wasm does not link an AVM2 child's tables (compile_native
        # does that, gated on an AVM2 parent), so there is nothing to deconflict.
        if recompile_child_swf(child_swf, child_recomp_dir,
                               char_id_base=child_movie_id * CHILD_CHAR_ID_STRIDE,
                               curve_tol=get_curve_tol_twips(test_dir)):
            child_is_prelude = child_swf.name.startswith("prelude_")
            prefix = generate_child_movie_file(
                child_name, child_recomp_dir, build_dir,
                swf_file_size=child_file_size, movie_id=child_movie_id,
                string_id_offset=next_string_id_offset,
                is_prelude=child_is_prelude)
            if prefix:
                child_prefixes.append(prefix)
                child_defs = child_recomp_dir / "RecompiledScripts" / "script_defs.c"
                if child_defs.exists():
                    child_max = 0
                    for m in re.finditer(r'#define\s+MAX_STRING_ID\s+(\d+)', child_defs.read_text(errors="replace")):
                        child_max = max(child_max, int(m.group(1)))
                    next_string_id_offset += child_max + 1
    self_load = get_self_load(test_dir)
    if self_load:
        has_children = True
        constants_h = build_dir / "constants.h"
        sl_version, sl_width, sl_height, sl_frame_count = 8, 550, 400, 1
        if constants_h.exists():
            ctext = constants_h.read_text(errors="replace")
            m = re.search(r"#define\s+SWF_VERSION\s+(\d+)", ctext)
            if m: sl_version = int(m.group(1))
            m = re.search(r"#define\s+FRAME_WIDTH\s+(\d+)", ctext)
            if m: sl_width = int(m.group(1))
            m = re.search(r"#define\s+FRAME_HEIGHT\s+(\d+)", ctext)
            if m: sl_height = int(m.group(1))
            m = re.search(r"#define\s+SWF_FRAME_COUNT\s+(\d+)", ctext)
            if m: sl_frame_count = int(m.group(1))
        test_swf_path = test_dir / "test.swf"
        sl_file_size = test_swf_path.stat().st_size if test_swf_path.exists() else 0
        lines = []
        lines.append("// Auto-generated self-load MovieEntry for test.swf")
        lines.append("#include <libswf/swf.h>")
        lines.append("")
        lines.append("extern void tagInit(SWFAppContext* app_context);")
        lines.append("extern frame_func frame_funcs[];")
        lines.append("")
        lines.append("MovieEntry self_movie_entry = {")
        lines.append('    .filename = "test.swf",')
        lines.append("    .frame_funcs = frame_funcs,")
        lines.append("    .init_func = tagInit,")
        lines.append(f"    .swf_version = {sl_version},")
        lines.append(f"    .frame_count = {sl_frame_count},")
        lines.append(f"    .stage_width = {sl_width},")
        lines.append(f"    .stage_height = {sl_height},")
        lines.append(f"    .file_size = {sl_file_size},")
        lines.append("    .movie_id = 0,")
        lines.append("};")
        (build_dir / "movie_self.c").write_text("\n".join(lines))
        child_prefixes.append("self")
    if has_children:
        generate_movie_registry(child_prefixes, build_dir)
    data_files = find_data_files(test_dir)
    has_data_files = len(data_files) > 0
    if has_data_files:
        generate_data_registry(data_files, build_dir)
    test_harness = test_dir / "test_harness.c"
    has_test_harness = test_harness.exists()
    if has_test_harness:
        shutil.copy2(test_harness, build_dir)

    # Build defines
    inc = SWFMODERN / "include"
    extra_defines = ["-DNO_GRAPHICS", f"-DMAX_FRAMES={num_frames}"]
    if is_avm2:
        extra_defines.append("-DSWF_AVM2")
    if with_ap:
        extra_defines.append("-DWITH_AP")
    mock_time = get_mock_date_time(test_dir)
    if mock_time is None:
        mock_time = 981152406000
    extra_defines.append(f"-DMOCK_DATE_TIME={mock_time}LL")
    mock_platform = get_mock_platform(test_dir)
    if mock_platform is None:
        mock_platform = 1  # Linux -- Ruffle's universal default, see the helper
    extra_defines.append(f"-DMOCK_PLATFORM={mock_platform}")
    # Player version only (the native build also passes ALLOW_NETWORKING;
    # the wasm build never has, and V1 does not change that).
    extra_defines.extend(d for d in variant_defines(test_dir)
                         if d.startswith("-DPLAYER_VERSION="))
    extra_defines.extend(screen_size_defines(test_dir))
    if get_log_fetch(test_dir):
        extra_defines.append("-DLOG_FETCH=1")
    if get_runtime_is_air(test_dir):
        extra_defines.append("-DSWF_RUNTIME_AIR=1")
    if get_player_mode_is_release(test_dir):
        extra_defines.append("-DSWF_PLAYER_MODE_RELEASE=1")
    if has_children:
        extra_defines.append("-DHAS_CHILD_MOVIES")
    if has_data_files:
        extra_defines.append("-DHAS_DATA_FILES")
    if has_test_harness:
        extra_defines.append("-DHAS_TEST_HARNESS")
    max_exec_ms = get_max_execution_duration(test_dir)
    if max_exec_ms > 0:
        extra_defines.append(f"-DMAX_EXECUTION_MS={max_exec_ms}")
    test_swf = test_dir / "test.swf"
    if test_swf.exists():
        import struct as struct_mod
        with open(test_swf, "rb") as swf_f:
            swf_header = swf_f.read(8)
        if len(swf_header) >= 8:
            swf_file_size = struct_mod.unpack("<I", swf_header[4:8])[0]
        else:
            swf_file_size = test_swf.stat().st_size
        extra_defines.append(f"-DSWF_FILE_SIZE={swf_file_size}")
        _avail = _swf_available_len(test_swf)
        if _avail is not None and _avail < swf_file_size:
            extra_defines.append(f"-DSWF_BYTES_LOADED={_avail}")
    # Write SWF_URL to a header file instead of -D (avoids shell/response-file quoting issues)
    (build_dir / "swf_url.h").write_text('#define SWF_URL "file:///test.swf"\n')
    extra_defines.append("-include")
    extra_defines.append(str(build_dir / "swf_url.h"))

    # Source emsdk and compile with emcc
    if not EMSDK_ENV.exists():
        return False, f"emsdk not found at {EMSDK_ENV}"

    c_files = sorted(str(f) for f in build_dir.glob("*.c"))

    # Build emcc command as a list to avoid shell quoting issues with -D defines.
    # We source emsdk_env.sh first, then exec emcc.
    includes = [
        f"-I{build_dir}",
        f"-I{inc}", f"-I{inc}/actionmodern", f"-I{inc}/libswf", f"-I{inc}/memory",
        f"-I{SWFMODERN}/lib/c-hashmap",
    ]

    emcc_args = c_files + extra_defines + includes + [
        "-w", "-Wno-error=implicit-function-declaration",
        "-O2", "-fno-strict-aliasing", "-include", "zlib.h",
        "-sWASM=1",
        "-sALLOW_MEMORY_GROWTH=1",
        "-sUSE_ZLIB=1",
        "-sNO_EXIT_RUNTIME=1",
    ]
    emcc_args += [
        "-sEXPORTED_FUNCTIONS=['_main','_runSWF']",
        "-sEXPORTED_RUNTIME_METHODS=['ccall','cwrap']",
        "-sINITIAL_MEMORY=16MB",
    ]
    emcc_args += ["-o", str(build_dir / "test.js")]
    # Write args to a response file to avoid shell escaping issues
    resp_file = build_dir / "emcc_args.txt"
    resp_file.write_text("\n".join(emcc_args))
    cmd = f"source {EMSDK_ENV} 2>/dev/null && emcc @{resp_file}"

    try:
        proc = subprocess.Popen(
            ["bash", "-c", cmd],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )
        stdout, stderr = proc.communicate(timeout=300)
        return proc.returncode == 0, stderr.decode("utf-8", errors="replace")
    except subprocess.TimeoutExpired:
        proc.kill()
        proc.wait()
        return False, "emcc compilation timed out"


def deploy_wasm(test_name, build_dir, deploy_dir):
    """Deploy WASM build to a directory with an HTML wrapper.

    Creates deploy_dir/<flat>/ with .js, .wasm, and index.html, where <flat>
    is `test_name` with any `/` separators replaced by `_` so nested test
    names like `bitmap_data_thorough/scroll` land in a single subdirectory.
    """
    flat_name = test_name.replace("/", "_")
    out_dir = deploy_dir / flat_name
    out_dir.mkdir(parents=True, exist_ok=True)

    # Copy WASM artifacts
    for ext in (".js", ".wasm"):
        src = build_dir / f"test{ext}"
        if src.exists():
            shutil.copy2(src, out_dir / f"{flat_name}{ext}")

    # Archipelago (WITH_AP): ship the JS bridge + vendored archipelago.js next to
    # the page, and inject the bridge module + a connect form. rando_bridge.js
    # imports ./archipelago.js, so loading the bridge module pulls in both.
    # WITH_AP: ship the JS bridge + vendored archipelago.js + the self-contained
    # connect panel (rando_panel.js, the single UI source shared with
    # docs2/demo.html), and load the bridge (module) + panel. rando_panel.js
    # builds its own DOM, so no inline form here.
    rando_scripts = ""
    rando_form = ""  # panel injects its own DOM
    if os.environ.get("WITH_AP", "") in ("1", "true"):
        rando_assets = PROJECT_ROOT / "SWFRecomp" / "wasm_wrappers" / "rando"
        for asset in ("archipelago.js", "rando_bridge.js", "rando_panel.js"):
            src = rando_assets / asset
            if src.exists():
                shutil.copy2(src, deploy_dir / asset)
        rando_scripts = ('<script type="module" src="rando_bridge.js"></script>'
                         '<script src="rando_panel.js"></script>')

    # Generate standalone HTML page
    html = f"""<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>SWFRecomp Demo - {test_name}</title>
<style>
* {{ margin: 0; padding: 0; box-sizing: border-box; }}
body {{ font-family: monospace; background: #1a1a1a; color: #e0e0e0; padding: 20px; }}
h1 {{ color: #4CAF50; margin-bottom: 10px; font-size: 1.3em; }}
#output {{ background: #111; border: 1px solid #333; border-radius: 8px;
           padding: 15px; white-space: pre-wrap; font-size: 14px;
           max-height: 80vh; overflow-y: auto; margin-top: 10px; }}
button {{ background: #4CAF50; color: white; border: none; padding: 8px 20px;
         border-radius: 4px; cursor: pointer; font-size: 14px; }}
button:hover {{ background: #45a049; }}
button:disabled {{ background: #555; cursor: default; }}
.info {{ color: #888; font-size: 0.9em; margin-bottom: 10px; }}
</style>
</head>
<body>
<h1>{test_name}</h1>
<p class="info">Recompiled SWF running in WebAssembly (trace output below)</p>
<button id="btn-run" disabled onclick="startDemo()">Run SWF</button>
{rando_form}
<div id="output"></div>
{rando_scripts}
<script>
var output = document.getElementById('output');
window.Module = {{
    locateFile: function(path) {{ return '{flat_name}/' + path.replace('test.', '{flat_name}.'); }},
    print: function(text) {{ output.textContent += text + '\\n'; }},
    printErr: function(text) {{ output.textContent += '[stderr] ' + text + '\\n'; }},
    onRuntimeInitialized: function() {{
        document.getElementById('btn-run').disabled = false;
        output.textContent = 'WASM module loaded. Click Run SWF.\\n';
    }}
}};
function startDemo() {{
    document.getElementById('btn-run').disabled = true;
    output.textContent = '';
    try {{ Module.ccall('runSWF', null, [], []); }}
    catch(e) {{ output.textContent += '\\nError: ' + e.message + '\\n'; }}
    output.textContent += '\\n=== done ===\\n';
}}
</script>
<script src="{flat_name}/{flat_name}.js"></script>
</body>
</html>"""
    (deploy_dir / f"{flat_name}.html").write_text(html)
    return True


# Hard cap on a single test binary's captured output. Legit trace tests emit at
# most a few hundred KB; a runaway (e.g. a gotoFrame2 frame-replay loop that
# never terminates) emits unbounded PASSED/FAILED lines. Without a cap,
# subprocess.communicate() buffers it ALL in RAM and OOMs the (memory-limited) CI
# runner — which surfaces as "runner received a shutdown signal" / exit 143 and
# kills the whole shard. Capping here turns a runaway into a clean per-test
# TIMEOUT instead. 32 MB is orders of magnitude above any real test.
MAX_OUTPUT_BYTES = 32 * 1024 * 1024


# The runtime prints uncaught VM errors to stderr as
# `AVM2 uncaught error: TypeError: Error #1006: abs is not a function.`
# (avm2_error.c print_uncaught). Capturing the message part in results.json
# lets a whole suite's failures be grouped by root cause without re-running
# anything — see `scripts/generate_failing_by_feature.py --suite=from_avmplus`.
_ERR_SIG_RE = re.compile(r"^AVM[12] uncaught error:\s*(.+?)\s*$", re.MULTILINE)


def extract_error_signature(stderr_text, max_len=200):
    """First uncaught-VM-error message on stderr, or None."""
    if not stderr_text:
        return None
    m = _ERR_SIG_RE.search(stderr_text)
    if not m:
        return None
    return m.group(1)[:max_len]


# --------------------------------------------------------------------------
# Crash capture — preserve a core dump + the exact binary on SIGSEGV
# --------------------------------------------------------------------------
# Intermittent crashes that only reproduce in CI (see
# SWFRecomp-CC-history:SWFRecompDocs/plans/loader-arc.md §7) are unrootable from a status word.
# When SWF_CORE_CAPTURE_DIR points at a writable directory, every test that
# dies on a signal leaves behind, in <dir>/<suite>__<test>/:
#
#   core.gz          the core dump (whatever the kernel's core_pattern wrote)
#   test_run         the exact unstripped binary the core belongs to
#   sources.tar.gz   the generated + runtime .c/.h that built it
#   meta.json        test, rc, pid, sha, shard, ldd, stderr tail
#
# The build dir is a TemporaryDirectory that dies with the test, so the copy
# has to happen here, at the crash site. CI sets the env var on every shard
# (.github/workflows/ruffle-tests.yml, "Enable core dumps"); locally it is
# opt-in. Capture is bounded by SWF_CORE_CAPTURE_MAX (default 3) per process
# so a shard that starts crashing everywhere cannot fill the runner disk.
CORE_CAPTURE_DIR = os.environ.get("SWF_CORE_CAPTURE_DIR") or None
try:
    CORE_CAPTURE_MAX = max(0, int(os.environ.get("SWF_CORE_CAPTURE_MAX", "3")))
except ValueError:
    CORE_CAPTURE_MAX = 3

_core_captures_done = 0
_last_child_pid = None


def enable_core_dumps():
    """Raise RLIMIT_CORE to its hard limit so children can dump core.

    Linux ships soft=0 by default; the hard limit is normally unlimited, so
    this needs no privileges. The *pattern* (where the core lands) is a system
    setting — CI sets it with sysctl; locally you get whatever is configured.
    """
    if not CORE_CAPTURE_DIR:
        return
    try:
        soft, hard = resource.getrlimit(resource.RLIMIT_CORE)
        resource.setrlimit(resource.RLIMIT_CORE, (hard, hard))
        os.makedirs(CORE_CAPTURE_DIR, exist_ok=True)
        print(f"[core-capture] enabled: dir={CORE_CAPTURE_DIR} "
              f"rlimit={soft}->{hard} max={CORE_CAPTURE_MAX}")
    except Exception as e:
        print(f"[core-capture] could not raise RLIMIT_CORE: {e}")


def _find_core_file(pid, deadline_s=15.0):
    """Locate the core the kernel wrote for `pid`, waiting for it to appear.

    Covers the two patterns we care about: CI's piped helper, which writes
    <capture-dir>/core.<comm>.<pid>.gz, and a plain `core`/`core.<pid>` in the
    cwd (the common local default). The dump is synchronous with process death
    so it is normally already there, but a piped helper gzipping a multi-GB
    sparse arena can lag — hence the poll.
    """
    pats = []
    if CORE_CAPTURE_DIR:
        pats += [os.path.join(CORE_CAPTURE_DIR, f"*{pid}*")]
    pats += [f"core.{pid}", f"core.{pid}.*", "core", "core.gz"]
    end = time.monotonic() + deadline_s
    while True:
        for pat in pats:
            hits = sorted(h for h in glob.glob(pat) if os.path.isfile(h))
            for h in hits:
                # Wait out a core still being written: size must hold steady.
                try:
                    s1 = os.path.getsize(h)
                    time.sleep(0.3)
                    if os.path.getsize(h) == s1:
                        return h
                except OSError:
                    continue
        if time.monotonic() >= end:
            return None
        time.sleep(0.5)


def capture_crash_artifacts(test_name, suite_tag, build_dir, pid, rc,
                            stderr_text, entry=None):
    """Preserve core + binary + sources for one crashed test. Best-effort."""
    global _core_captures_done
    if not CORE_CAPTURE_DIR:
        return None
    # Count directories already on disk, not just this process's captures: a
    # CI shard runs ~10 verify_output.py invocations (one per suite), and the
    # disk budget is shared across all of them.
    try:
        existing = len([p for p in Path(CORE_CAPTURE_DIR).iterdir() if p.is_dir()])
    except OSError:
        existing = _core_captures_done
    if max(existing, _core_captures_done) >= CORE_CAPTURE_MAX:
        print(f"[core-capture] SKIPPED {test_name}: {existing} capture(s) "
              f"already present (SWF_CORE_CAPTURE_MAX={CORE_CAPTURE_MAX})")
        return None
    _core_captures_done += 1
    safe = re.sub(r"[^A-Za-z0-9_.-]", "_", f"{suite_tag}__{test_name}")
    dest = Path(CORE_CAPTURE_DIR) / safe
    try:
        dest.mkdir(parents=True, exist_ok=True)
        core = _find_core_file(pid) if pid else None
        if core:
            shutil.move(core, str(dest / os.path.basename(core)))
        binary = Path(build_dir) / "test_run"
        ldd = ""
        if binary.exists():
            shutil.copy2(binary, dest / "test_run")
            try:
                ldd = subprocess.run(["ldd", str(binary)], capture_output=True,
                                     text=True, timeout=30).stdout
            except Exception:
                pass
        with tarfile.open(dest / "sources.tar.gz", "w:gz") as tar:
            for src in sorted(Path(build_dir).glob("*.[ch]")):
                tar.add(src, arcname=src.name)
        meta = {
            "test": test_name,
            "suite": suite_tag,
            "pid": pid,
            "returncode": rc,
            "core_file": os.path.basename(core) if core else None,
            "captured_at": datetime.now(timezone.utc).isoformat(),
            "host": socket.gethostname(),
            "git_sha": os.environ.get("GITHUB_SHA") or _git_head_sha(),
            "github_run_id": os.environ.get("GITHUB_RUN_ID"),
            "github_job": os.environ.get("GITHUB_JOB"),
            "ldd": ldd,
            "stderr_tail": (stderr_text or "")[-8000:],
            "entry": entry or {},
        }
        (dest / "meta.json").write_text(json.dumps(meta, indent=2, default=str))
        print(f"[core-capture] {test_name}: core={meta['core_file']} -> {dest}")
        return str(dest)
    except Exception as e:
        print(f"[core-capture] FAILED for {test_name}: {e}")
        return None


def _git_head_sha():
    try:
        return subprocess.run(["git", "rev-parse", "HEAD"], cwd=str(PROJECT_ROOT),
                              capture_output=True, text=True,
                              timeout=10).stdout.strip()
    except Exception:
        return None


def run_binary(build_dir, event_file=None, extra_env=None):
    """Run the compiled binary and capture output.

    Returns (stdout, returncode, stderr), or (None, -1, "") on wall-clock
    timeout OR output-size runaway (both graded as a timeout by the caller).
    Output is drained on background threads (so the child never blocks on a
    full pipe) and bounded to MAX_OUTPUT_BYTES (so a runaway can't OOM us).
    """
    cmd = [str(build_dir / "test_run")]
    if event_file is not None:
        cmd.append(str(event_file))
    env = os.environ.copy()
    # Ruffle tests use a fixed UTC+5:45 (Nepal) timezone for determinism.
    # Use POSIX fixed-offset TZ to avoid historical tz transitions.
    env.setdefault("TZ", "NPT-5:45")
    if extra_env:
        env.update(extra_env)

    proc = subprocess.Popen(
        cmd,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    global _last_child_pid
    _last_child_pid = proc.pid
    runaway = threading.Event()

    def _drain(stream, chunks, bound):
        # Read until EOF, appending chunks. If `bound` and the accumulated size
        # exceeds the cap, flag a runaway and kill the child (which closes the
        # pipe and ends this loop).
        total = 0
        try:
            while True:
                b = stream.read(65536)
                if not b:
                    break
                chunks.append(b)
                if bound:
                    total += len(b)
                    if total > MAX_OUTPUT_BYTES:
                        runaway.set()
                        proc.kill()
                        break
        except Exception:
            pass

    out_chunks, err_chunks = [], []
    t_out = threading.Thread(target=_drain, args=(proc.stdout, out_chunks, True))
    t_err = threading.Thread(target=_drain, args=(proc.stderr, err_chunks, True))
    t_out.start()
    t_err.start()

    try:
        proc.wait(timeout=30)
    except subprocess.TimeoutExpired:
        proc.kill()
        t_out.join(2)
        t_err.join(2)
        return None, -1, ""
    t_out.join(2)
    t_err.join(2)
    if runaway.is_set():
        return None, -1, ""
    return (b"".join(out_chunks).decode("utf-8", errors="replace"),
            proc.returncode,
            b"".join(err_chunks).decode("utf-8", errors="replace"))


def _diff_indices(actual, expected, epsilon=None, number_patterns=None):
    """Return the set of 0-based line indices where `actual` differs from
    `expected` after the same whitespace-stripping compare_output does.
    Used by the Ruffle-subset-match check to compare diff-sets line-wise."""
    actual_lines = actual.split("\n")
    expected_lines = expected.rstrip("\n").split("\n")
    for lines in (actual_lines, expected_lines):
        while lines and lines[0].strip() == "":
            lines.pop(0)
        while lines and lines[-1].strip() == "":
            lines.pop()
    n = max(len(actual_lines), len(expected_lines))
    return {
        i for i in range(n)
        if not _lines_approx_equal(
            actual_lines[i] if i < len(actual_lines) else "<missing>",
            expected_lines[i] if i < len(expected_lines) else "<missing>",
            epsilon,
            number_patterns,
        )
    }


def ruffle_subset_match(our_actual, flash_expected, ruffle_actual, epsilon=None, number_patterns=None):
    """Return True if our diffs against Flash's `output.txt` are a subset of
    Ruffle's diffs against the same file. The subset is taken over line
    indices, so at every line where we disagree with Flash, Ruffle also
    disagrees with Flash — i.e., we are no worse than Ruffle on this test.
    An empty our-diff set (we match Flash exactly) also qualifies."""
    our = _diff_indices(our_actual, flash_expected, epsilon, number_patterns)
    ruffle = _diff_indices(ruffle_actual, flash_expected, epsilon, number_patterns)
    return our.issubset(ruffle), len(our), len(ruffle)


def _test_is_known_failure(test_dir, expected_filename=None):
    """Return True if test.toml marks the GRADED run as a Ruffle known_failure.

    Two shapes are honored:
      1. `known_failure = true` at the top level (the common case).
      2. `known_failure = true` inside the `[subtests.NAME]` table whose
         `output_path` is the file we actually graded against. Upstream Ruffle
         scopes known_failure per subtest (e.g. from_gnash
         `action_order/action_execution_order_test` marks only its `fp10`
         variant), and `resolve_expected_filename` grades the highest-version
         variant — so a subtest-scoped flag is the one that governs the run.
         Without this arm the `output.fpN.ruffle.txt` oracle that
         verify_output already knows how to name could never be consulted.

    Uses tomllib (3.11+) so parsing matches the existing toml usage."""
    toml_path = test_dir / "test.toml"
    if not toml_path.is_file():
        return False
    try:
        import tomllib
        with open(toml_path, "rb") as f:
            data = tomllib.load(f)
    except Exception:
        return False
    if data.get("known_failure"):
        return True
    if not expected_filename:
        return False
    subtests = data.get("subtests")
    if not isinstance(subtests, dict):
        return False
    for variant in subtests.values():
        if not isinstance(variant, dict):
            continue
        if variant.get("output_path") != expected_filename:
            continue
        if variant.get("known_failure"):
            return True
    return False


def compare_output(actual, expected, epsilon=None, number_patterns=None):
    """Compare filtered actual output with expected output.
    Returns (match, diff_summary, stats_dict)."""
    actual_lines = actual.split("\n")
    expected_lines = expected.rstrip("\n").split("\n")

    # Strip leading/trailing blank lines from both (filter_output strips actual,
    # but split() can re-introduce a trailing empty element; treat both the same)
    for lines in (actual_lines, expected_lines):
        while lines and lines[0].strip() == "":
            lines.pop(0)
        while lines and lines[-1].strip() == "":
            lines.pop()

    max_lines = max(len(actual_lines), len(expected_lines))
    matching = sum(
        1
        for i in range(max_lines)
        if _lines_approx_equal(
            actual_lines[i] if i < len(actual_lines) else "<missing>",
            expected_lines[i] if i < len(expected_lines) else "<missing>",
            epsilon,
            number_patterns,
        )
    )
    line_stats = {
        "actual_lines": len(actual_lines),
        "expected_lines": len(expected_lines),
        "matching_lines": matching,
    }

    if matching == max_lines:
        return True, "", line_stats

    # Generate a brief diff summary
    diff = []
    mismatches = 0
    for i in range(min(max_lines, 20)):
        a = actual_lines[i] if i < len(actual_lines) else "<missing>"
        e = expected_lines[i] if i < len(expected_lines) else "<missing>"
        if not _lines_approx_equal(a, e, epsilon, number_patterns):
            mismatches += 1
            if mismatches <= 3:
                diff.append(f"  line {i+1}: got {a!r}, expected {e!r}")

    total_mismatches = max_lines - matching
    summary = f"{total_mismatches} line(s) differ (actual={len(actual_lines)}, expected={len(expected_lines)})"
    if diff:
        summary += "\n" + "\n".join(diff)
    return False, summary, line_stats


def format_diff(actual, expected, context=3, epsilon=None, number_patterns=None):
    """Generate a unified-diff-style view showing mismatches with context."""
    actual_lines = actual.split("\n")
    expected_lines = expected.split("\n")
    max_lines = max(len(actual_lines), len(expected_lines))

    out = []
    in_context = False
    skipped = 0

    for i in range(max_lines):
        a = actual_lines[i] if i < len(actual_lines) else None
        e = expected_lines[i] if i < len(expected_lines) else None

        if _lines_approx_equal(a if a is not None else "", e if e is not None else "", epsilon, number_patterns):
            if in_context:
                skipped += 1
                if skipped <= context:
                    out.append(f"  {i+1:4d}  {a}")
                elif skipped == context + 1:
                    out.append(f"       ...")
            continue

        # Show context lines before this mismatch
        if not in_context or skipped > context:
            # Show leading context
            start = max(0, i - context)
            if start > 0 and not in_context:
                out.append(f"       ...")
            for j in range(start, i):
                line = actual_lines[j] if j < len(actual_lines) else ""
                if not in_context or j >= i - context:
                    out.append(f"  {j+1:4d}  {line}")

        in_context = True
        skipped = 0

        if e is not None:
            out.append(f"- {i+1:4d}  {e}")
        else:
            out.append(f"- {i+1:4d}  <end of expected>")
        if a is not None:
            out.append(f"+ {i+1:4d}  {a}")
        else:
            out.append(f"+ {i+1:4d}  <end of actual>")

    return "\n".join(out)


def build_report(test_results, stats, total, total_available, run_start):
    """Build a JSON-serializable results report dict."""
    total_duration = round(time.monotonic() - run_start, 2)
    return {
        "metadata": {
            "timestamp": datetime.now(timezone.utc).isoformat(),
            "git_sha": get_git_sha(),
            "duration_seconds": total_duration,
            "total_available": total_available,
        },
        "total": total,
        "pass": stats["pass"],
        "ruffle_matched": stats.get("ruffle_matched", 0),
        "fail": total - stats["pass"] - stats.get("ruffle_matched", 0),
        "pass_rate": round(100 * stats["pass"] / total, 1) if total else 0,
        "effective_pass": stats["pass"] + stats.get("ruffle_matched", 0),
        "effective_pass_rate": round(
            100 * (stats["pass"] + stats.get("ruffle_matched", 0)) / total, 1
        ) if total else 0,
        "breakdown": {
            k: stats[k]
            for k in ["output_mismatch", "compile_fail", "recomp_fail",
                       "runtime_segfault", "runtime_error", "timeout",
                       "ruffle_matched"]
            if stats.get(k)
        },
        "tests": test_results,
    }


def write_json(report, path):
    """Write report dict to a JSON file."""
    with open(path, "w") as f:
        json.dump(report, f, indent=2)


def merge_results(existing_path, new_report):
    """Merge new_report into existing JSON results, updating tests by name.

    Tests from new_report replace any existing entries with the same name.
    Tests in the existing file that aren't in new_report are preserved.
    Summary stats are recomputed from the merged test list.
    """
    with open(existing_path) as f:
        existing = json.load(f)

    # Build dict of existing tests keyed by name
    merged = {t["test"]: t for t in existing.get("tests", [])}

    # Overlay new results
    for t in new_report.get("tests", []):
        merged[t["test"]] = t

    # Rebuild test list sorted by name
    all_tests = sorted(merged.values(), key=lambda t: t["test"])

    # Recompute stats
    pass_count = sum(1 for t in all_tests if t["status"] == "pass")
    ruffle_matched_count = sum(1 for t in all_tests if t["status"] == "ruffle_matched")
    total = len(all_tests)
    breakdown = Counter()
    for t in all_tests:
        s = t["status"]
        if s not in ("pass", "ruffle_matched"):
            # Map status to breakdown category
            cat = {"fail": "output_mismatch", "output_mismatch": "output_mismatch",
                   "segfault": "runtime_segfault", "runtime_segfault": "runtime_segfault",
                   "compile_fail": "compile_fail", "recomp_fail": "recomp_fail",
                   "runtime_error": "runtime_error", "timeout": "timeout"}.get(s, s)
            breakdown[cat] += 1
    if ruffle_matched_count:
        breakdown["ruffle_matched"] = ruffle_matched_count

    result = {
        "metadata": new_report.get("metadata", existing.get("metadata", {})),
        "total": total,
        "pass": pass_count,
        "ruffle_matched": ruffle_matched_count,
        "fail": total - pass_count - ruffle_matched_count,
        "pass_rate": round(100 * pass_count / total, 1) if total else 0,
        "effective_pass": pass_count + ruffle_matched_count,
        "effective_pass_rate": round(
            100 * (pass_count + ruffle_matched_count) / total, 1
        ) if total else 0,
        "breakdown": {k: v for k, v in breakdown.items() if v},
        "tests": all_tests,
    }
    return result


def run_diff_comparison(new_path, partial=False):
    """Run diff_ruffle_results.py comparing previous results to new_path.

    Prints a one-line summary to stdout. Requires results_previous.json to exist.
    """
    if not RESULTS_PREVIOUS.exists():
        return
    if not DIFF_SCRIPT.exists():
        return

    cmd = [
        sys.executable, str(DIFF_SCRIPT),
        str(RESULTS_PREVIOUS), str(new_path),
        "--summary-only", "--no-write",
    ]
    if partial:
        cmd.append("--partial")

    try:
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=10)
        if result.returncode == 0 and result.stdout.strip():
            print(f"  [diff] {result.stdout.strip()}")
    except Exception:
        pass


def parse_args():
    parser = argparse.ArgumentParser(
        description="Verify SWFRecomp runtime output against Ruffle AVM1 expected output.",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""\
examples:
  %(prog)s                          Run all tests
  %(prog)s --test=this_swf7         Run a single test
  %(prog)s --test=foo --test=bar   Run multiple tests
  %(prog)s --test=this_swf7 --diff  Show diff for a single test
  %(prog)s --recompile              Force SWF recompilation for all tests
  %(prog)s --diff --count=50         Run first 50 tests, show diffs for failures
  %(prog)s --start=100 --count=50   Run 50 tests starting from index 100
  %(prog)s --json=results.json      Write JSON report
  %(prog)s --shard=1/4              Run first quarter of tests (for CI)
""",
    )
    parser.add_argument(
        "--tests-dir", metavar="DIR",
        help="Directory containing test subdirectories (default: tests/swfs/avm1)")
    parser.add_argument(
        "--test", metavar="NAME", action="append",
        help="Run specific test(s) by name (repeatable, e.g. --test=foo --test=bar)")
    parser.add_argument(
        "--exclude", metavar="NAME", action="append",
        help="Exclude specific test(s) by name (repeatable, e.g. --exclude=foo --exclude=bar)")
    parser.add_argument(
        "-v", "--verbose", action="store_true",
        help="Print status for each test as it runs")
    parser.add_argument(
        "--diff", action="store_true",
        help="Show unified diff for each failing test")
    parser.add_argument(
        "--list-pass", action="store_true",
        help="List all passing test names")
    parser.add_argument(
        "--list-fail", action="store_true",
        help="List all failing test names with failure reason")
    parser.add_argument(
        "--recompile", action="store_true",
        help="Force SWF recompilation (delete and regenerate RecompiledScripts)")
    parser.add_argument(
        "--start", type=int, default=0, metavar="N",
        help="Start from test index N (0-based, into sorted test list; default: 0)")
    parser.add_argument(
        "--count", type=int, metavar="N",
        help="Run N tests starting from --start index")
    parser.add_argument(
        "--limit", type=int, metavar="N",
        help="Only run the first N tests (equivalent to --count)")
    parser.add_argument(
        "--shard", metavar="I/N",
        help="Run shard I of N (1-based, for CI parallelism)")
    parser.add_argument(
        "--json", metavar="PATH",
        help="Write JSON results report to PATH")
    parser.add_argument(
        "--mode", choices=["no-graphics", "graphics"],
        default=None,
        help="Build mode. Default 'no-graphics' (swf_core.c, no rendering). "
             "'graphics' is the full-graphics-native mode (swf.c + offscreen Dawn).")
    parser.add_argument(
        "--headless", action="store_true",
        help="REMOVED. The graphics-headless-legacy mode was deleted; use --mode=graphics.")
    parser.add_argument(
        "--append", action="store_true",
        help="Append to existing JSON results instead of overwriting (merge by test name)")
    parser.add_argument(
        "--resume", action="store_true",
        help="Skip tests already in the results file and append new results (implies --append)")
    parser.add_argument(
        "--auto-start", action="store_true",
        help="Start from the first test with no results in the results file (implies --append)")
    parser.add_argument(
        "--asan", action="store_true",
        help="Compile with AddressSanitizer (-fsanitize=address -g -O1) for crash debugging")
    parser.add_argument(
        "--no-ccache", action="store_true",
        help="Disable ccache even if installed (forces full recompile of every source)")
    parser.add_argument(
        "--save-actual", metavar="PATH",
        help="Save the actual output of the first test to PATH (for generating expected output files)")
    parser.add_argument(
        "--expected-suffix", metavar="SUFFIX",
        help="Use output.SUFFIX.txt instead of output.txt for expected output "
             "(e.g. --expected-suffix=flash uses output.flash.txt). "
             "Only tests that have the alternate file are included.")
    parser.add_argument(
        "--images", action="store_true",
        help="Image-comparison instrument mode (graphics only). Asserts Pillow is "
             "installed instead of degrading silently, records per-comparison "
             "magnitude stats in the results JSON, and exports the actual + "
             "difference PNG of every FAILING comparison to --image-out-dir. "
             "Does NOT change trace pass/fail: image results never gate status.")
    parser.add_argument(
        "--image-out-dir", metavar="DIR",
        help="With --images: directory to export failing comparisons into, as "
             "DIR/<suite>/<test>/<cmp>.{actual,difference}.png. Created on demand.")
    parser.add_argument(
        "--wasm", action="store_true",
        help="Build WASM instead of native (requires emsdk). Implies --deploy if --deploy-dir given.")
    parser.add_argument(
        "--deploy-dir", metavar="DIR",
        help="Deploy WASM builds to DIR (e.g. docs/injector). Used with --wasm.")
    return parser.parse_args()


def _fmt_phases(pt):
    if not pt:
        return ""
    parts = []
    for k, label in (("recomp", "r"), ("compile", "c"), ("run", "x")):
        if k in pt:
            parts.append(f"{label}={pt[k]:.2f}s")
    return f" [{' '.join(parts)}]" if parts else ""


def _main_build_key(test_dir):
    """(MSAA, AIR) of the build the row's main run uses."""
    return (get_msaa_samples(test_dir),
            get_runtime_is_air(test_dir)
            or bool((current_row_variant(test_dir) or {}).get("air")))


def _comparison_build_key(cfg, main):
    """(MSAA, AIR) a picture needs. Only a [subtests] picture can differ from
    the main build."""
    return (cfg.get("msaa", main[0]),
            bool(cfg.get("air")) if "subtest" in cfg else main[1])


def _rerun_subtest_variants(test_dir, num_frames, build_dir, args,
                            image_comparisons, run_env, event_file):
    """Rebuild + rerun once per [subtests] (MSAA, AIR) pair that differs from the
    main build, capturing only that variant's comparisons into build_dir."""
    global MSAA_OVERRIDE, RUNTIME_AIR_OVERRIDE
    main = _main_build_key(test_dir)
    by_key = {}
    for cmp_name, cfg in image_comparisons.items():
        key = _comparison_build_key(cfg, main)
        if key != main:
            by_key.setdefault(key, []).append(cmp_name)
    for (msaa, air), names in sorted(by_key.items()):
        vdir = build_dir / f"variant_msaa{msaa}{'_air' if air else ''}"
        vdir.mkdir(exist_ok=True)
        MSAA_OVERRIDE, RUNTIME_AIR_OVERRIDE = msaa, air
        try:
            ok, _err = compile_native(test_dir, num_frames, vdir, mode=args.mode,
                                      has_image_comparisons=True, asan=args.asan,
                                      use_ccache=not args.no_ccache)
        finally:
            MSAA_OVERRIDE = RUNTIME_AIR_OVERRIDE = None
        if not ok:
            continue
        env = dict(run_env)
        trig = []
        for n in names:
            t = image_comparisons[n]["trigger"]
            if t[0] == "specific_iteration":
                trig.append(f"{n}:iteration:{t[1]}")
            elif t[0] == "fs_command":
                trig.append(f"{n}:fs_command")
            else:
                trig.append(f"{n}:last_frame")
        env["CAPTURE_TRIGGERS"] = ",".join(trig)
        env["CAPTURE_OUTPUT_DIR"] = str(build_dir)
        run_binary(vdir, event_file=event_file, extra_env=env)


def main():
    global TESTS_DIR, RESULTS_DIR, RESULTS_FINAL, RESULTS_PREVIOUS, RESULTS_CURRENT
    global SUBTEST_VARIANT
    args = parse_args()
    enable_core_dumps()

    # The graphics-headless-legacy mode (swf_headless.c + HEADLESS_GRAPHICS)
    # was deleted. Its --headless alias errors rather than remapping to
    # --mode=graphics: the two modes wrote different results files, so a
    # silent remap would hide stale muscle memory and stale automation.
    if args.headless:
        print("error: --headless (graphics-headless-legacy) has been removed. "
              "Use --mode=graphics instead.", file=sys.stderr)
        sys.exit(2)
    if args.mode is None:
        args.mode = "no-graphics"
    args.uses_dawn = (args.mode == "graphics")

    # --images is the image-comparison INSTRUMENT switch. Everything it turns
    # on is additive (extra JSON fields, exported PNGs); the trace verdict is
    # untouched, and without the flag the run behaves exactly as before.
    #
    # Its one hard job is to stop the silent degradation: compare_images()
    # returns "Pillow not installed, skipping" when HAS_PIL is false, and the
    # caller records nothing at all — so a CI run with a broken pip step would
    # publish an empty image baseline and read as "no failures". Fail loudly
    # here instead. This check runs before any test does, so it costs nothing.
    if args.images:
        if not HAS_PIL:
            print("error: --images requires Pillow, which is not installed. "
                  "Install it (`python3 -m pip install Pillow`) or drop --images; "
                  "refusing to run and publish an empty image baseline.",
                  file=sys.stderr)
            sys.exit(2)
        if not args.uses_dawn:
            print(f"error: --images requires --mode=graphics (got "
                  f"{args.mode!r}); no renders are produced otherwise.",
                  file=sys.stderr)
            sys.exit(2)
        print(f"[images] image-comparison instrument ON (Pillow {PIL_VERSION})"
              + (f", exporting failures to {args.image_out_dir}"
                 if args.image_out_dir else ", no --image-out-dir (no PNG export)"))
    elif args.image_out_dir:
        print("error: --image-out-dir requires --images.", file=sys.stderr)
        sys.exit(2)

    # Expected-output filename is resolved per-test via
    # resolve_expected_filename, which honors --expected-suffix first, then
    # output.txt, then a [subtests] block's highest-version variant
    # (Option A from SUBTESTS_HARNESS_PLAN). Discovery uses the same logic.
    suffix_override = args.expected_suffix

    # Override tests directory if specified
    if args.tests_dir:
        TESTS_DIR = Path(args.tests_dir).resolve()
        if not TESTS_DIR.is_dir():
            print(f"Error: tests directory not found: {TESTS_DIR}")
            sys.exit(1)
    elif args.test:
        # `--test=NAME` without `--tests-dir`: find NAME in whichever suite owns
        # it, so callers need not know that (say) fn_call_type1_args lives in
        # regression/ rather than the default avm1/. Only exact names are
        # resolved; glob patterns stay scoped to the default suite. All named
        # tests must land in one suite, since results paths and the child-SWF
        # conventions are per-suite.
        swfs_root = SCRIPT_DIR / "tests" / "swfs"
        literals = [t for t in args.test if "*" not in t and "?" not in t]
        def _row_is_dir(d, t):
            return (d / split_variant_row(d, t)[0]).is_dir()
        if literals and not all(_row_is_dir(TESTS_DIR, t) for t in literals):
            suites = [swfs_root / s for s in SUITE_DIRS]
            homes = {}
            for t in literals:
                if _row_is_dir(TESTS_DIR, t):
                    homes[t] = TESTS_DIR
                    continue
                hits = [d for d in suites if _row_is_dir(d, t)]
                if len(hits) == 1:
                    homes[t] = hits[0]
                elif len(hits) > 1:
                    names = ", ".join(str(d.relative_to(swfs_root)) for d in hits)
                    print(f"Error: test '{t}' exists in several suites ({names}); "
                          f"pass --tests-dir to choose one")
                    sys.exit(1)
                # No hit: leave it unresolved. The per-test check below reports
                # it against whichever suite we settle on.
            chosen = set(homes.values())
            if len(chosen) > 1:
                names = ", ".join(sorted(str(d.relative_to(swfs_root)) for d in chosen))
                print(f"Error: named tests span multiple suites ({names}); "
                      f"run one suite at a time or pass --tests-dir")
                sys.exit(1)
            if chosen:
                TESTS_DIR = chosen.pop()

    # Re-derive results paths from TESTS_DIR
    RESULTS_DIR = TESTS_DIR / "_results"
    if args.expected_suffix:
        # Use separate results files for alternate expected output
        RESULTS_FINAL = RESULTS_DIR / f"results_{args.expected_suffix}.json"
        RESULTS_PREVIOUS = RESULTS_DIR / f"results_{args.expected_suffix}_previous.json"
        RESULTS_CURRENT = RESULTS_DIR / f"results_{args.expected_suffix}_current.json"
    else:
        RESULTS_FINAL = RESULTS_DIR / "results.json"
        RESULTS_PREVIOUS = RESULTS_DIR / "results_previous.json"
        RESULTS_CURRENT = RESULTS_DIR / "results_current.json"

    if not RECOMP_BIN.exists():
        print(f"Error: SWFRecomp not found at {RECOMP_BIN}")
        print(f"Build it first:  cd {PROJECT_ROOT}/SWFRecomp/build && cmake .. && make -j")
        sys.exit(1)

    if args.uses_dawn:
        dawn_lib = DAWN_INSTALL / "lib" / "libwebgpu_dawn.a"
        if not dawn_lib.exists():
            src = "from $DAWN_INSTALL" if "DAWN_INSTALL" in os.environ else \
                "the default: dawn-install next to the repo, e.g. ~/CC/dawn-install for ~/CC/SWFRecomp-CC"
            print(f"Error: Dawn library not found at {dawn_lib}")
            print(f"  (Dawn install dir {DAWN_INSTALL}, {src})")
            print("  Fix: unpack the prebuilt Dawn there (GETTING_STARTED.md section 6), or run")
            print(f"  `bash scripts/build_dawn.sh {DAWN_INSTALL}`, or set DAWN_INSTALL=<dir> to an")
            print("  existing install (the one holding lib/libwebgpu_dawn.a).")
            sys.exit(1)

    # Determine test list. Walks the tree recursively so nested tests like
    # `bitmap_data_thorough/scroll` are discovered alongside flat tests; test
    # names are forward-slashed relative paths under TESTS_DIR.
    if args.test:
        import fnmatch
        all_tests = discover_tests(TESTS_DIR, suffix_override=suffix_override)
        tests = []
        for t in args.test:
            if '*' in t or '?' in t:
                matched = fnmatch.filter(all_tests, t)
                if not matched:
                    print(f"Warning: no tests match pattern '{t}'")
                tests.extend(matched)
            else:
                test_dir = TESTS_DIR / split_variant_row(TESTS_DIR, t)[0]
                if not test_dir.is_dir():
                    print(f"Error: test directory not found: {test_dir}")
                    sys.exit(1)
                tests.append(t)
        tests = sorted(set(tests))
    else:
        tests = discover_tests(TESTS_DIR, suffix_override=suffix_override)

    # Apply --exclude filter
    if args.exclude:
        exclude_set = set(args.exclude)
        tests = [t for t in tests if t not in exclude_set]

    total_available = len(tests)

    # Slice by start index and count
    count = args.count or args.limit
    if args.start or count:
        end = args.start + count if count else None
        tests = tests[args.start:end]

    # Shard: divide test list into shard_total chunks, run chunk shard_idx (1-based)
    shard_idx = shard_total = None
    if args.shard:
        parts = args.shard.split("/")
        shard_idx = int(parts[0])
        shard_total = int(parts[1])
        chunk = len(tests) // shard_total
        rem = len(tests) % shard_total
        start = sum(chunk + (1 if j <= rem else 0) for j in range(1, shard_idx))
        count = chunk + (1 if shard_idx <= rem else 0)
        tests = tests[start:start + count]

    # Ensure results directory exists
    RESULTS_DIR.mkdir(parents=True, exist_ok=True)

    # Save previous results before starting
    if RESULTS_FINAL.exists() and not args.test:
        shutil.copy2(RESULTS_FINAL, RESULTS_PREVIOUS)

    run_start = time.monotonic()
    stats = Counter()
    pass_list = []
    fail_list = []
    fail_details = {}
    fail_diffs = {}
    test_results = []  # Per-test results for JSON output

    incremental = not args.test  # Write live results when running full suite

    # Determine json_path early so --append can write incrementally.
    # Only auto-default to the per-mode canonical path for full-suite runs;
    # single-test runs (--test=X) leave json_path as None unless the caller
    # passed --json explicitly. The canonical files (results_graphics.json
    # etc.) are CI-only artifacts (committed via the ruffle-test-results
    # branch), and clobbering them with a 1-test report on every local
    # invocation made every --test invocation dirty the working tree.
    json_path = args.json
    if json_path is None and not args.test:
        if args.mode == "graphics":
            json_path = str(RESULTS_DIR / "results_graphics.json")
        else:
            json_path = str(RESULTS_FINAL)

    # --auto-start: start from the first test with no results
    if args.auto_start:
        args.append = True
        if json_path and Path(json_path).exists():
            with open(json_path) as f:
                existing = json.load(f)
            already_done = {t["test"] for t in existing.get("tests", [])}
            first_missing = next((i for i, t in enumerate(tests) if t not in already_done), len(tests))
            if first_missing > 0:
                print(f"Auto-start: skipping to index {first_missing} ({tests[first_missing] if first_missing < len(tests) else 'end'}), {len(tests) - first_missing} tests remaining")
                tests = tests[first_missing:]

    # --resume: skip tests already present in the results file
    if args.resume:
        args.append = True
        if json_path and Path(json_path).exists():
            with open(json_path) as f:
                existing = json.load(f)
            already_done = {t["test"] for t in existing.get("tests", [])}
            before = len(tests)
            tests = [t for t in tests if t not in already_done]
            skipped = before - len(tests)
            if skipped:
                print(f"Resuming: skipped {skipped} already-completed tests, {len(tests)} remaining")

    def save_incremental():
        """Write current results to results_current.json and run diff."""
        if not incremental:
            return
        completed = len(test_results)
        report = build_report(test_results, stats, completed, total_available, run_start)
        write_json(report, RESULTS_CURRENT)
        run_diff_comparison(RESULTS_CURRENT, partial=True)
        # In --append mode, also merge into the target file after each test
        if args.append and json_path and Path(json_path).exists():
            merged = merge_results(json_path, report)
            write_json(merged, json_path)

    json_written = False  # Track whether final JSON was written successfully

    def write_partial_on_exit():
        """Write partial results if the test run was interrupted before final write."""
        if json_written or not json_path or not test_results:
            return
        try:
            report = build_report(test_results, stats, len(test_results), total_available, run_start)
            report["metadata"]["partial"] = True
            report["metadata"]["interrupted"] = True
            write_json(report, json_path)
            print(f"\nPartial results ({len(test_results)} tests) written to {json_path}", file=sys.stderr)
        except Exception:
            pass  # Best effort — don't mask the original error

    atexit.register(write_partial_on_exit)

    for i, name in enumerate(tests):
      try:
        _dir_name, SUBTEST_VARIANT = split_variant_row(TESTS_DIR, name)
        test_dir = TESTS_DIR / _dir_name
        if SUBTEST_VARIANT is not None:
            SUBTEST_VARIANT["dir"] = test_dir.resolve()
        epsilon = get_epsilon(test_dir)
        number_patterns = get_number_patterns(test_dir)
        if args.verbose:
            print(f"[{i+1}/{len(tests)}] {name}...", end=" ", flush=True)

        test_start = time.monotonic()
        entry = {"test": name}
        if SUBTEST_VARIANT is not None:
            entry["subtest"] = SUBTEST_VARIANT["name"]
        phase_times = {}
        entry["phases"] = phase_times
        image_comparisons = {}
        image_results = {}

        # Step 1: Recompile SWF
        _t = time.perf_counter()
        recomp_ok, recomp_stderr = recompile_swf(test_dir, force=args.recompile)
        phase_times["recomp"] = round(time.perf_counter() - _t, 3)
        if not recomp_ok:
            stats["recomp_fail"] += 1
            fail_list.append(name)
            fail_details[name] = "SWFRecomp failed"
            entry.update(status="recomp_fail", detail="SWFRecomp failed",
                         duration=round(time.monotonic() - test_start, 2))
            test_results.append(entry)
            if args.verbose:
                print("RECOMP_FAIL" + _fmt_phases(phase_times))
                if recomp_stderr.strip():
                    for line in recomp_stderr.strip().splitlines()[:10]:
                        print(f"  stderr: {line}")
            save_incremental()
            continue

        # Step 2: Compile native
        import contextlib as _ctxlib
        _keepdir = os.environ.get("SWF_KEEP_BUILD_DIR")
        _dir_cm = (_ctxlib.nullcontext(_keepdir) if _keepdir
                   else tempfile.TemporaryDirectory(prefix="swf_verify_"))
        with _dir_cm as tmpdir:
            os.makedirs(tmpdir, exist_ok=True)
            build_dir = Path(tmpdir)
            input_json = test_dir / "input.json"
            event_file = None
            wait_count = 0
            if input_json.exists():
                scale_factor = get_scale_factor(test_dir)
                event_file_path = build_dir / "input_events.txt"
                wait_count = preprocess_input_json(input_json, event_file_path, scale_factor)
                event_file = event_file_path
            num_frames = get_num_frames(test_dir, wait_count, has_input=input_json.exists())
            entry["num_frames"] = num_frames
            # Parse image comparisons early so we can enable rendering at compile time
            image_comparisons = parse_image_comparisons(test_dir) if args.uses_dawn else {}
            has_image_cmps = bool(image_comparisons) and HAS_PIL
            _t = time.perf_counter()
            if args.wasm:
                ok, err = compile_wasm(test_dir, num_frames, build_dir)
            else:
                ok, err = compile_native(test_dir, num_frames, build_dir,
                                         mode=args.mode,
                                         has_image_comparisons=has_image_cmps,
                                         asan=args.asan,
                                         use_ccache=not args.no_ccache)
            phase_times["compile"] = round(time.perf_counter() - _t, 3)
            if not ok:
                stats["compile_fail"] += 1
                fail_list.append(name)
                # Categorize compile error
                if "error:" in err:
                    first_err = next(
                        (l for l in err.splitlines() if "error:" in l), err[:200]
                    )
                    detail = first_err.strip()[:200]
                else:
                    detail = err[:200]
                fail_details[name] = f"compile: {detail[:120]}"
                entry.update(status="compile_fail", detail=detail,
                             duration=round(time.monotonic() - test_start, 2))
                test_results.append(entry)
                if args.verbose:
                    print("COMPILE_FAIL" + _fmt_phases(phase_times))
                    print(f"  Error: {detail}")
                save_incremental()
                continue

            # Step 3: Run binary (skip for WASM builds — deploy only)
            if args.wasm:
                entry.update(status="wasm_built",
                             duration=round(time.monotonic() - test_start, 2))
                if args.deploy_dir:
                    deploy_dir = Path(args.deploy_dir)
                    deploy_wasm(name, build_dir, deploy_dir)
                    if args.verbose:
                        print(f"WASM_BUILT → deployed to {deploy_dir}/{name}/")
                else:
                    if args.verbose:
                        print(f"WASM_BUILT ({build_dir})")
                stats["pass"] += 1
                test_results.append(entry)
                save_incremental()
                continue

            # Set up capture triggers for image comparison tests
            run_env = {}
            # mock_timezone: per-test host TZ (POSIX TZ string). Overrides the
            # NPT pin below AND any TZ the CI job exports (run_binary applies
            # extra_env after its setdefault). test_env.json can still win.
            try:
                mock_tz = get_mock_timezone(test_dir)
            except ValueError as _tz_err:
                stats["runtime_error"] += 1
                fail_list.append(name)
                fail_details[name] = f"invalid mock_timezone ({_tz_err})"
                entry.update(status="runtime_error",
                             detail=f"invalid mock_timezone: {_tz_err}",
                             duration=round(time.monotonic() - test_start, 2))
                test_results.append(entry)
                if args.verbose:
                    print(f"RUNTIME_ERROR (invalid mock_timezone: {_tz_err})")
                save_incremental()
                continue
            if mock_tz:
                run_env["TZ"] = mock_tz
            # Archipelago native __swfBridge: if the test ships a config, point the
            # runtime's native EI handler at it (installs the handler + connects
            # the rando_ap backend). Mirrors the browser's window.__swfBridge gate.
            sbn_cfg = test_dir / "swf_bridge_config.json"
            if sbn_cfg.exists():
                run_env["SWF_BRIDGE_CONFIG"] = str(sbn_cfg)
            # socket.json replay: argv slot 1 already belongs to the input
            # event file, so the socket script travels by env var instead.
            # test_env.json ({"NAME": "value", ...}): per-test runtime env —
            # e.g. the regression suite's memory-bounded tests set SWF_HEAP_MB
            # so a per-call leak exhausts a small arena instead of passing.
            test_env = test_dir / "test_env.json"
            if test_env.exists():
                run_env.update({str(k): str(v) for k, v in
                                json.loads(test_env.read_text()).items()})
            if is_wrapper_golden(test_dir):
                run_env.setdefault("SWF_ROOT_VERSION", "13")
            socket_json = test_dir / "socket.json"
            if socket_json.exists():
                socket_script = build_dir / "socket_script.txt"
                preprocess_socket_json(socket_json, socket_script)
                run_env["SWF_SOCKET_SCRIPT"] = str(socket_script)
            shared_objects = row_shared_objects(test_dir)
            so_store = build_dir / "so_store"
            if shared_objects:
                prepare_so_store(test_dir, so_store, shared_objects)
                run_env["SWF_SO_STORE_DIR"] = str(so_store)
            if ft_fonts := get_freetype_fonts(test_dir):
                run_env["SWF_DEVICE_FT_FONTS"] = ft_fonts
            if has_image_cmps and args.uses_dawn:
                triggers = []
                main_key = _main_build_key(test_dir)
                for cmp_name, cmp_config in image_comparisons.items():
                    if _comparison_build_key(cmp_config, main_key) != main_key:
                        continue  # captured by a rebuilt variant below
                    trig = cmp_config["trigger"]
                    if trig[0] == "last_frame":
                        triggers.append(f"{cmp_name}:last_frame")
                    elif trig[0] == "specific_iteration":
                        triggers.append(f"{cmp_name}:iteration:{trig[1]}")
                    elif trig[0] == "fs_command":
                        triggers.append(f"{cmp_name}:fs_command")
                run_env["CAPTURE_TRIGGERS"] = ",".join(triggers)
                run_env["CAPTURE_OUTPUT_DIR"] = str(build_dir)
                # Force lavapipe software Vulkan for WSL2 compatibility
                run_env["VK_ICD_FILENAMES"] = "/usr/share/vulkan/icd.d/lvp_icd.json"
                run_env["VK_DRIVER_FILES"] = "/usr/share/vulkan/icd.d/lvp_icd.json"
            _t = time.perf_counter()
            raw_output, rc, run_stderr = run_binary(build_dir, event_file=event_file,
                                                    extra_env=run_env if run_env else None)
            phase_times["run"] = round(time.perf_counter() - _t, 3)
            if shared_objects:
                so_report = check_so_store(test_dir, so_store, shared_objects)
                if so_report:
                    entry["shared_objects"] = so_report
                    if args.verbose:
                        for _key, _r in so_report.items():
                            print(f"[shared object {_key}: {json.dumps(_r)}]", end=" ")
            if (raw_output is not None and has_image_cmps and args.uses_dawn
                    and not args.wasm):
                _rerun_subtest_variants(test_dir, num_frames, build_dir, args,
                                        image_comparisons, run_env, event_file)
            if raw_output is None:
                stats["timeout"] += 1
                fail_list.append(name)
                fail_details[name] = "runtime timeout"
                entry.update(status="timeout", detail="runtime timeout (>10s)",
                             duration=round(time.monotonic() - test_start, 2))
                test_results.append(entry)
                if args.verbose:
                    print("TIMEOUT" + _fmt_phases(phase_times))
                save_incremental()
                continue
            # Root-cause signature: the first uncaught VM error on stderr.
            # A single uncaught error at script-init time silently truncates
            # the whole trace log (the avmplus driver builds its testcase
            # array eagerly), so this one field turns "empty actual" from a
            # symptom into a mechanically groupable cause. Kept short and
            # message-only so it aggregates across tests.
            err_sig = extract_error_signature(run_stderr)
            if err_sig:
                entry["error_signature"] = err_sig
            if rc != 0 and rc not in (-11, 139):
                crash_status = "runtime_error"
                crash_detail = f"exit code {rc}"
                stats["runtime_error"] += 1
            elif rc in (-11, 139):
                crash_status = "segfault"
                crash_detail = "SIGSEGV"
                stats["runtime_segfault"] += 1
            else:
                crash_status = None

            if crash_status is not None:
                fail_list.append(name)
                fail_details[name] = f"{crash_status} ({crash_detail})"
                entry.update(status=crash_status, detail=crash_detail,
                             duration=round(time.monotonic() - test_start, 2))
                # Died on a signal (SIGSEGV, SIGABRT, ...) — preserve the core
                # and the binary before this test's build dir is torn down.
                # No-op unless SWF_CORE_CAPTURE_DIR is set.
                if CORE_CAPTURE_DIR and (rc < 0 or rc >= 128):
                    try:
                        suite_tag = TESTS_DIR.name
                    except Exception:
                        suite_tag = "suite"
                    capture_crash_artifacts(name, suite_tag, build_dir,
                                            _last_child_pid, rc, run_stderr,
                                            entry)
                # Still compare output even for crashing tests
                if raw_output and raw_output.strip():
                    crash_actual = filter_output(raw_output)
                    _crash_expected_name = resolve_expected_filename(test_dir, suffix_override)
                    crash_expected = (test_dir / _crash_expected_name).read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n").rstrip("\n") if _crash_expected_name else ""
                    crash_match, crash_diff, crash_line_stats = compare_output(crash_actual, crash_expected, epsilon, number_patterns)
                    entry["lines"] = crash_line_stats
                    if crash_match:
                        entry["detail"] += " (output matches)"
                    if args.diff:
                        fail_diffs[name] = format_diff(crash_actual, crash_expected, epsilon=epsilon, number_patterns=number_patterns)
                test_results.append(entry)
                if args.verbose:
                    line_info = ""
                    if "lines" in entry:
                        ls = entry["lines"]
                        line_info = f" [{ls.get('matched',0)}/{ls.get('expected',0)} lines]"
                    print(f"{crash_status.upper()}{line_info}" + _fmt_phases(phase_times))
                    if run_stderr.strip():
                        max_stderr = 100 if args.asan else 20
                        for line in run_stderr.strip().splitlines()[:max_stderr]:
                            print(f"  stderr: {line}")
                save_incremental()
                continue

            # Step 3b: Image comparisons (only when rendering is enabled)
            # image_comparisons was already parsed before compile when uses_dawn
            if not args.uses_dawn:
                image_comparisons = {}
            elif not image_comparisons:
                image_comparisons = parse_image_comparisons(test_dir)
            image_results = {}
            if image_comparisons and HAS_PIL:
                for cmp_name, cmp_config in image_comparisons.items():
                    # Look for expected PNG: local test dir first, then Ruffle
                    # upstream. The upstream fallback is a LOCAL-ONLY
                    # convenience — ~/CC/ruffle does not exist on CI, so a
                    # comparison that only resolves through it passes locally
                    # and skips in CI. Record which source won so the baseline
                    # report can tell those apart instead of guessing.
                    png_name = cmp_config.get("png_name", cmp_name)
                    expected_png = test_dir / f"{png_name}.expected.png"
                    expected_source = "repo"
                    if not expected_png.exists() and RUFFLE_UPSTREAM.exists():
                        upstream_png = RUFFLE_UPSTREAM / name / f"{png_name}.expected.png"
                        if upstream_png.exists():
                            expected_png = upstream_png
                            expected_source = "upstream_checkout"
                    # Actual PNG: look in build_dir (produced by test binary)
                    actual_png = build_dir / f"{cmp_name}.png"
                    if not expected_png.exists():
                        image_results[cmp_name] = {
                            "status": "skip",
                            "message": f"No expected image: {png_name}.expected.png",
                            "reason": "no_expected_image",
                        }
                        continue
                    if not actual_png.exists():
                        image_results[cmp_name] = {
                            "status": "fail",
                            "message": f"No actual image produced for {cmp_name}",
                            "reason": "no_render",
                        }
                        continue
                    passed, message, max_diff, cmp_stats = compare_images(
                        actual_png, expected_png, cmp_config["checks"],
                        config_error=cmp_config.get("config_error"))
                    image_results[cmp_name] = {
                        "status": "pass" if passed else "fail",
                        "message": message,
                        "max_diff": max_diff,
                        "trigger": cmp_config["trigger"],
                        "known_failure": cmp_config.get("known_failure", False),
                    }
                    if cmp_config.get("ignored_upstream"):
                        # Not in Ruffle's graded set; keep the verdict visible.
                        image_results[cmp_name]["status"] = "ignored"
                        image_results[cmp_name]["would_pass"] = bool(passed)
                        image_results[cmp_name]["ignored_upstream"] = cmp_config["ignored_upstream"]
                    if cmp_config.get("subtest"):
                        image_results[cmp_name]["subtest"] = cmp_config["subtest"]
                        image_results[cmp_name]["png_name"] = png_name
                    # REPORT-ONLY "matches Ruffle" bucket (s23 H3). A
                    # known_failure comparison whose test ships Ruffle's own
                    # render (`<png>.ruffle.png`) is also graded against that
                    # sidecar with the SAME checks. It never changes the
                    # verdict or the denominator (Flash-over-Ruffle ruling:
                    # the Flash golden is the grade); it only tells a "we
                    # render what Ruffle renders" fail from a real outlier.
                    # The actual PNG is copied first so compare_images'
                    # difference image does not overwrite the real one.
                    ruffle_png = test_dir / f"{png_name}.ruffle.png"
                    if (cmp_config.get("known_failure") and not passed
                            and ruffle_png.exists()):
                        vs_png = build_dir / f"{cmp_name}.vs_ruffle.png"
                        try:
                            shutil.copy2(str(actual_png), str(vs_png))
                            r_pass, _r_msg, r_max, _r_stats = compare_images(
                                vs_png, ruffle_png, cmp_config["checks"],
                                config_error=cmp_config.get("config_error"))
                            image_results[cmp_name]["ruffle_match"] = bool(r_pass)
                            image_results[cmp_name]["ruffle_max_diff"] = r_max
                        except Exception:
                            pass
                        # Leave the build dir as before: render_canary.py
                        # harvests every *.png in it.
                        for tmp in (vs_png, build_dir / f"{cmp_name}.vs_ruffle.difference.png"):
                            try:
                                tmp.unlink()
                            except OSError:
                                pass
                    if args.images:
                        # Instrument-mode extras. Gated so a normal run's
                        # results JSON stays byte-for-byte what it was.
                        image_results[cmp_name]["stats"] = cmp_stats
                        image_results[cmp_name]["expected_source"] = expected_source
                        if not passed:
                            image_results[cmp_name]["reason"] = cmp_stats.get(
                                "error", "pixel_mismatch")
                    if args.images and args.image_out_dir and not passed:
                        export_failing_images(args.image_out_dir, name, cmp_name,
                                              actual_png)
                    # Save actual and difference images to test dir for inspection
                    if args.verbose:
                        saved_actual = test_dir / f"{cmp_name}.actual.png"
                        shutil.copy2(str(actual_png), str(saved_actual))
                        diff_in_build = actual_png.parent / (actual_png.stem + ".difference.png")
                        saved_diff = test_dir / f"{cmp_name}.difference.png"
                        if diff_in_build.exists():
                            shutil.copy2(str(diff_in_build), str(saved_diff))
                        else:
                            # No diff produced this run (strict pass) — remove any
                            # stale copy from a prior failing run so the test_dir
                            # state reflects the current outcome.
                            try:
                                saved_diff.unlink()
                            except FileNotFoundError:
                                pass
                            except Exception:
                                pass
                # An ignored comparison that bailed early (no expected image /
                # no render) is still out of Ruffle's graded set: keep its
                # reason, but never let it count as a graded skip or fail.
                for cmp_name, cmp_config in image_comparisons.items():
                    r = image_results.get(cmp_name)
                    if (r is not None and cmp_config.get("ignored_upstream")
                            and r["status"] != "ignored"):
                        r["would_pass"] = False
                        r["status"] = "ignored"
                        r["ignored_upstream"] = cmp_config["ignored_upstream"]

        # Step 4: Filter and compare trace output
        actual = filter_output(raw_output)
        # Ruffle's avm_warning output is suppressed when test.toml sets
        # `log_warnings = false`; mirror that filter for parity with Ruffle's
        # expected output (e.g. shape_test refuses Place-on-occupied with a
        # warning that the expected output omits).
        if not get_log_warnings(test_dir):
            actual = filter_log_warnings(actual)
        if args.save_actual and actual:
            Path(args.save_actual).write_text(actual + "\n", encoding="utf-8")
            print(f"  Saved actual output ({len(actual.splitlines())} lines) to {args.save_actual}")
            args.save_actual = None  # only save once
        # Resolve per-test (handles [subtests] for from_gnash/* tests that
        # don't ship a canonical output.txt — picks the highest-version variant).
        expected_filename = resolve_expected_filename(test_dir, suffix_override)
        expected = (test_dir / expected_filename).read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n").rstrip("\n")

        match, diff_summary, line_stats = compare_output(actual, expected, epsilon, number_patterns)
        entry["lines"] = line_stats
        entry["duration"] = round(time.monotonic() - test_start, 2)

        # Include image comparison results in entry if any were run
        if image_comparisons:
            entry["image_comparisons"] = image_results
            # Log image comparison results in verbose mode
            if args.verbose and image_results:
                for cmp_name, cmp_result in image_results.items():
                    status = cmp_result["status"].upper()
                    msg = cmp_result.get("message", "")
                    print(f"    [image:{cmp_name}] {status} - {msg}")

        if match:
            stats["pass"] += 1
            pass_list.append(name)
            entry["status"] = "pass"
            test_results.append(entry)
            if args.verbose:
                print("PASS" + _fmt_phases(phase_times))
        else:
            # Before reporting output_mismatch, check if this is a test Ruffle
            # itself marks as known_failure (ships output.ruffle.txt alongside
            # the Flash-generated output.txt). If so, and our diff lines are
            # a subset of Ruffle's diff lines against the same output.txt,
            # promote to `ruffle_matched` — we're doing at least as well as
            # Ruffle, which is the reference implementation for AVM1.
            # For subtests, the matching Ruffle-actual is named
            # output.fpN.ruffle.txt — derive from the resolved expected name.
            # (For canonical output.txt → output.ruffle.txt, same logic.)
            if expected_filename and expected_filename.endswith(".txt"):
                ruffle_actual_name = expected_filename[:-4] + ".ruffle.txt"
            else:
                ruffle_actual_name = "output.ruffle.txt"
            ruffle_actual_path = test_dir / ruffle_actual_name
            ruffle_matched = False
            if (ruffle_actual_path.is_file()
                    and _test_is_known_failure(test_dir, expected_filename)):
                try:
                    ruffle_actual = (
                        ruffle_actual_path
                        .read_text(encoding="utf-8", errors="replace")
                        .replace("\r\n", "\n")
                        .rstrip("\n")
                    )
                    is_subset, ours, theirs = ruffle_subset_match(
                        actual, expected, ruffle_actual, epsilon, number_patterns)
                    if is_subset:
                        ruffle_matched = True
                        entry["ruffle_diff_count"] = theirs
                        entry["ours_diff_count"] = ours
                except Exception:
                    pass  # fall through to output_mismatch

            if ruffle_matched:
                stats["ruffle_matched"] = stats.get("ruffle_matched", 0) + 1
                pass_list.append(name)
                entry["status"] = "ruffle_matched"
                entry["detail"] = (
                    f"diffs {entry['ours_diff_count']} ⊆ ruffle {entry['ruffle_diff_count']}"
                )
                test_results.append(entry)
                if args.verbose:
                    print("RUFFLE_MATCHED" + _fmt_phases(phase_times))
            else:
                stats["output_mismatch"] += 1
                fail_list.append(name)
                fail_details[name] = diff_summary
                if args.diff:
                    fail_diffs[name] = format_diff(actual, expected, epsilon=epsilon, number_patterns=number_patterns)
                entry["status"] = "output_mismatch"
                entry["detail"] = diff_summary.split("\n")[0]  # first line only
                actual_snip, expected_snip = snippet_around_mismatch(actual, expected)
                entry["actual_output"] = actual_snip
                entry["expected_output"] = expected_snip
                test_results.append(entry)
                if args.verbose:
                    print("MISMATCH" + _fmt_phases(phase_times))
                    if run_stderr.strip():
                        for line in run_stderr.strip().splitlines()[:200]:
                            print(f"  stderr: {line}")
        save_incremental()
      except Exception as exc:
        # Catch unexpected errors so one bad test doesn't abort the entire shard
        print(f"\nERROR: test '{name}' raised {type(exc).__name__}: {exc}", file=sys.stderr)
        entry = {"test": name, "status": "runtime_error",
                 "detail": f"runner exception: {type(exc).__name__}: {exc}"}
        test_results.append(entry)
        stats["runtime_error"] = stats.get("runtime_error", 0) + 1
        fail_list.append(name)
        fail_details[name] = f"runner exception: {exc}"
        save_incremental()

    # Print results
    total = len(tests)
    pass_count = stats["pass"]
    ruffle_matched_count = stats.get("ruffle_matched", 0)
    effective_pass = pass_count + ruffle_matched_count
    print(f"\n{'='*60}")
    print(f"Total tests:     {total}")
    if total:
        print(f"Pass:            {pass_count} ({100*pass_count/total:.1f}%)")
        if ruffle_matched_count:
            print(f"Ruffle-matched:  {ruffle_matched_count}"
                  f" ({100*ruffle_matched_count/total:.1f}%)")
            print(f"Effective pass:  {effective_pass}"
                  f" ({100*effective_pass/total:.1f}%)")
    print(f"Fail:            {total - effective_pass}")
    print()
    print("Failure breakdown:")
    for key in ["output_mismatch", "compile_fail", "recomp_fail", "runtime_segfault", "runtime_error", "timeout"]:
        if stats[key]:
            print(f"  {stats[key]:4d}  {key}")

    if args.list_pass:
        print(f"\nPassing tests ({len(pass_list)}):")
        for name in pass_list:
            print(f"  {name}")

    if args.list_fail:
        print(f"\nFailing tests ({len(fail_list)}):")
        for name in fail_list:
            detail = fail_details.get(name, "")
            print(f"  {name}: {detail}")

    if args.diff and fail_diffs:
        for name, diff_text in fail_diffs.items():
            print(f"\n--- {name} (expected vs actual) ---")
            print(diff_text)

    # Write final JSON results (json_path already computed above)
    if json_path:
        report = build_report(test_results, stats, total, total_available, run_start)
        if args.append and Path(json_path).exists():
            report = merge_results(json_path, report)
            print(f"\nMerged {len(test_results)} results into {json_path} ({report['total']} total)")
        write_json(report, json_path)
        json_written = True
        print(f"Results written to {json_path}")

        # Run final diff comparison (non-partial)
        if not args.test and not args.append:
            print("\nFinal diff vs previous results:")
            run_diff_comparison(json_path, partial=False)


if __name__ == "__main__":
    main()
