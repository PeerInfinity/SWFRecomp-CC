# Why FP32 rejects the signed `.swz` load (Error #2046)

Date: 2026-11-29. Tests: `avm2/swz` and `avm2/loader_applicationDomain`. Reports:
`ruffle-tests/upstream-reports/avm2/{swz,loader_applicationDomain}.md`. Background:
[`2026-11-ruffle-issue-search.md`](2026-11-ruffle-issue-search.md) §"`avm2/loader_applicationDomain` and `avm2/swz`".

## Verdict

**The refusal is an artefact of the capture date.** The `.swz` was signed with a certificate that expired on
**2026-02-25 20:42:57 UTC**. FP32 checks the signature against the current wall clock. With the clock set back to
any time inside the certificate's validity, FP32 loads the file, and both tests print **byte-for-byte Ruffle's
golden**. With the clock set to 2026-02-25 20:44 UTC or later, FP32 refuses with #2046, exactly as our capture shows.

So Ruffle's goldens are FP32 output for the whole of Flash's supported life, and for the time they were recorded
(2022). Our two `flash_fixes` entries record an expired certificate, not Flash behaviour. Proposed changes are below;
nothing was edited here.

## The signature

`framework_4.5.0.20967.swz` (sha256 `3e620ef8…`, the same bytes in both test dirs) is a DER PKCS#7 / CMS
`SignedData` (SHA-1 with RSA) that wraps a `CWS` SWF of 322 640 bytes. The SHA-256 of that inner SWF is
`9f67b1c2…804971ff`, which is the `URLRequest.digest` both tests set. The digest is therefore correct, and is not the
cause.

| Certificate | Issuer | Valid from | Valid to |
|---|---|---|---|
| Leaf: `CN=Flex Framework (4.5.0.20407)`, OU=Adobe Flex, serial 0x8b, `CA:FALSE` | Flash Player Asset Cache CA | 2011-03-01 20:42:57 UTC | **2026-02-25 20:42:57 UTC** |
| Intermediate: `CN=Flash Player Asset Cache CA`, OU=Flash Player, serial 3, `CA:TRUE` | Macromedia Flash Certificate Authority | 2007-05-24 01:22:17 UTC | 2027-05-19 01:22:17 UTC |
| Root: `CN=Macromedia Flash Certificate Authority` | (not in the file; built into the player) | — | — |

The CMS `signingTime` is 2011-03-25 16:40:30 UTC. `openssl cms -verify -noverify` verifies the content signature.

Commands:

```bash
openssl pkcs7 -inform DER -in framework_4.5.0.20967.swz -print_certs -text -noout
openssl cms -cmsout -print -inform DER -in framework_4.5.0.20967.swz      # signingTime
openssl cms -verify -inform DER -in framework_4.5.0.20967.swz -noverify -out content.swf && sha256sum content.swf
```

## How the clock was faked (projector process only)

The system clock was not touched on this machine or on the Windows host. `faketime` is not installed, and there is
no sudo, so the Ubuntu packages were unpacked locally without installing them:
`apt-get download libfaketime faketime` + `dpkg-deb -x` into `~/CC/faketime-local/root/`, outside the repo. The
harness takes the projector path from `FLASH_PLAYER`. That was pointed at a wrapper that preloads libfaketime into the
projector alone (xvfb-run, Xvfb and the harness keep the real clock):

```sh
#!/bin/sh
exec env LD_PRELOAD="$HOME_FT/root/usr/lib/x86_64-linux-gnu/faketime/libfaketimeMT.so.1" \
  FAKETIME="$FT_TIME" FAKETIME_DONT_FAKE_MONOTONIC=1 "$REAL_FP" "$@"
```

```bash
FLASH_PLAYER=<wrapper> HOME_FT=~/CC/faketime-local REAL_FP=~/CC/flashplayer/linux/flashplayerdebugger \
  TZ=UTC FT_TIME="@2025-06-01 12:00:00" python3 tools/flash-oracle/run_trace.py ruffle-tests/tests/swfs/avm2/swz -o out.txt
```

**Proof that faketime reaches the projector:** an AS3 probe (`trace(new Date().toUTCString())`, mxmlc
`-target-player=11.1 -swf-version=13`) printed `Sun Nov 29 17:16:35 2026 UTC` with the real clock, and
`Sun Jun 1 19:00:01 2025 UTC` under `FT_TIME="@2025-06-01 12:00:00"` (that run used the host's US Pacific TZ; later
runs set `TZ=UTC`). Every run below is the Linux debug projector 32,0,0,465 in the harness's default direct mode,
pinned, with `pin=settled`.

## Runs

| # | Clock (fake unless noted) | `swz` | `loader_applicationDomain` |
|---|---|---|---|
| 0 | real (2026-11-29) | #2046, == `flash_fixes` | #2046, == `flash_fixes` |
| 1 | 2011-04-01 12:00 (Pacific) | loads, == Ruffle golden | loads, == Ruffle golden |
| 2 | 2025-06-01 12:00 (Pacific) | loads, **== Ruffle golden (cmp)** | loads, **== Ruffle golden (cmp)** |
| 3 | 2026-02-24 12:00 (Pacific) | loads | loads |
| 4 | 2026-02-26 12:00 (Pacific) | #2046, **== `flash_fixes` (cmp)** | #2046, **== `flash_fixes` (cmp)** |
| 5 | 2026-02-25 20:42:00 UTC (57 s before notAfter) | loads | — |
| 6 | 2026-02-25 20:44:00 UTC (63 s after notAfter) | #2046 | — |
| 7 | 2001-02-03 04:05:06 UTC (the corpus `MOCK_DATE_TIME`) | #2046 | — |
| 8 | 2005-01-01; 2007-05-24 01:20 and 01:25; 2007-06-01; 2010-01-01; 2011-02-01; 2011-02-28 20:42 (all UTC) | #2046 | — |
| 9 | 2011-02-28 20:45 and 23:59; 2011-03-01 00:00, 12:00, 20:40 and 20:45 (all UTC) | loads | — |

- **Upper edge:** notAfter is enforced to within the 2-minute bracket (runs 5–6), with no grace period.
- **Lower edge:** the load starts working between 2011-02-28 20:42 and 20:45 UTC, about **24 hours before** the
  leaf's notBefore (runs 8–9). FP32 seems to allow one day of grace on notBefore only. Runs 7–8 show that the corpus
  mock date (2001) is outside the validity too.

## Other causes tried

- **A warm asset cache (separate runs).** A successful fake-2025 run writes
  `~/.adobe/Flash_Player/AssetCache/<id>/9F67B1C2…1D101B.swz` (byte-identical to the test's file) plus a `.heu` index
  (stamped with the fake time, `1748804401266` ms) and `cacheSize.txt`. A wrapper snapshotted that `~/.adobe` tree and
  seeded it into a fresh harness HOME. Both tests were then run with the **real** clock, and both still gave #2046. The
  cached copy is checked against the current clock as well, so a missing or cold cache is not the cause. The
  "store common Flash components" setting is evidently on by default, because the cache was written without
  configuring anything.
- **A policy file or network setup:** this does not apply. The fetch is a local relative-URL file in a
  `localTrusted` sandbox, and the same setup loads the file once the clock is moved.
- **Windows:** not re-run. Faking the clock for a single Windows process would need a Windows-side hook (nothing
  like `LD_PRELOAD` from WSL), and the system clock is off limits. The s28 Linux == Windows #2046 agreement is
  consistent with the same expiry check on both platforms, but this is unverified on Windows.

## Proposals (not applied)

1. **Retire both `flash_fixes` entries** (`avm2/swz`, `avm2/loader_applicationDomain` in
   `ruffle-tests/flash_fixes/fixes.json`), so that Ruffle's golden is graded again. Move the `RUFFLE_VS_FLASH_DIFFERENCES.md`
   §s29 w2-disposition-land SWZ bullet to `RUFFLE_VS_FLASH_RETIRED.md`, citing this doc. The regenerated
   upstream-reports for the two rows then disappear. That needs `scripts/generate_upstream_reports.py`, which another
   session owns right now, so it goes in the same commit as the fixes change and is done by whoever owns that script.
2. **Revert the runtime's unconditional #2046** (`SWFModernRuntime/src/avm2/avm2_display.c` around lines 7219–7302:
   `sig_error` when `URLRequest.digest` is set). Instead, ignore the digest and deliver the payload, as Ruffle does.
   Neither row is expected to pass from that alone: `CURRENT_STATUS.md` records `loader_applicationDomain` as won't-do because it needs the real Flex
   framework SWZ. They would be graded against a golden that is Flash.
   - **Do not key the check to `MOCK_DATE_TIME`:** at the corpus mock date (2001), real FP32 also refuses (run 7).
   - Ruffle's choice (#8069: no digest check) matches FP32 at any date inside the validity.
3. **Upstream filing:** nothing to file. The issue search's "hold" becomes "drop": the goldens are Flash, and the
   difference only appears after the Adobe certificate expired in 2026. A note to Ruffle would be at most an
   informational remark that this signed Flex RSL stops loading in a present-day FP32. Real content that ships this
   SWZ (Paladog, #18423) would fail in today's FP32 too, which supports Ruffle's stub.
4. **Oracle README:** add "certificate-bearing content (signed `.swz`) depends on the wall clock; capture with a
   per-process faketime (recipe in this doc)". It belongs in `tools/flash-oracle/README.md` §Timezone, next to the
   B1 line that says "there is no mocked clock".

Run outputs, wrappers and snapshots are in the session scratchpad only. The Flash binaries and captures stay on this
machine.

## Closeout (2026-11-29): landed

Proposals 1–4 are applied in `6547eb091`, which the maintainer approved:

- **Runtime:** `avm2_display.c` no longer raises #2046. The `sig_error` arm, the `URLRequest.digest` read and the
  per-`new URLLoader()` stack capture are removed (that capture's only reader was the #2046 report). A digest load
  now delivers the file, as Ruffle does. The check is not keyed to `MOCK_DATE_TIME`.
- **Data:** the two `fixes.json` entries and their files are retired, leaving 98 entries, and
  `flash_fixes/README.md` §"Retired entries" says why. The generator's design-choice tier is now empty and
  `_SWZ_NOTE` is gone. Regenerating gives 108 reports. The two orphaned reports and their `history_map.json` rows
  were removed by hand, because the generator does not delete stale files. `apply_flash_fixes.py --check` passes.
- **Docs:** both RvF bullets (s28 trace-provenance and s29) are moved verbatim to `RUFFLE_VS_FLASH_RETIRED.md`.
  `ACCEPTED_DIFFS.md` Category 13 and its summary row are rewritten. The issue search is marked "drop: nothing to
  file". `NO_GO_REGISTER.md` and `upstream-comparison/README.md` are updated. The oracle README now points to the
  faketime recipe.
- **Both rows still fail, against Flash goldens.** Our output is empty. `Loader.loadBytes` of the CMS-wrapped `.swz`
  does nothing. Ruffle unwraps it (`swf::read::extract_swz`), but for us the inner Flex SWF would also have to be
  recompiled as a child movie. Both are listed in `avm2/ignored_tests.txt` (suite-local), with a prune criterion.

**Reach proof (why two single-test runs stand in for a full run):**
1. The removed code ran only when `URLRequest.digest` was a string, with one exception: the ctor stack capture ran
   for every `URLLoader`, but it had no reader except the #2046 arm.
2. A grep of every suite's `*.as` and `test.toml` for `digest` hits only these two tests. Two other hits are not
   `URLRequest.digest`: `av_classes` has the `CRYPTO_ERROR_DIGEST_*` constant names, and `md5_t` has an md5 local.
   Neither SWF contains `URLRequest`.
3. A scan of all 5 485 decompressed SWFs/SWZs under `ruffle-tests/tests/swfs/` finds `digest` in the same four only.
   The 2 604 local `RecompiledABC/` trees contain `digest` only in these two tests.
4. The 12 other corpus tests that construct a `URLLoader` were run locally in graphics mode: `allow_networking`,
   `blend_shader_luma_lighten`, `bom`, `bytearray_bad_symbol_class_other_movie`, `json_errors`,
   `loader_error_in_root_ctor`, `loader_loadbytes_url`, `pixelbender_ordered_dither`, `sandbox_type_inherited`,
   `url_loader`, `from_shumway/flash_net_URLLoader` and `flash_net_URLRequest`. All 12 match the graphics baseline
   at `d3415956c`: 11 pass, and `bom` stays an accepted, Flash-nondeterministic `output_mismatch`.

**Runs:**
- Local, both modes: `swz` and `loader_applicationDomain` are `output_mismatch`, with identical empty output in each
  mode.
- CI graphics single-test: `swz` run `46291526587` and `loader_applicationDomain` run `46291856293`. Both jobs
  succeeded, with `flash-fixes: APPLIED 98`. Both rows are `output_mismatch` with empty output, as they are locally
  (the expected state, graded against Ruffle's goldens).
- `WASM link-smoke` passed in run `46291526587`. A local `emcc -c` of `avm2_display.c` with the
  `build_wasm_avm2.sh` defines (`USE_WEBGPU`, `SWF_AVM2`) compiles. Its one warning (`doc_get_child_index`) is
  pre-existing.

**The published results still show the old status.** `results_graphics.json` and `results.json` list both rows as
`pass` until the next normal full run. That run will show them as **pass → output_mismatch**, an expected booked
move (graded against Flash goldens again, and ignored), not a regression.
