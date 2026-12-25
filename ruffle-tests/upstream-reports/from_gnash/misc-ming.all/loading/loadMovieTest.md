# `from_gnash/misc-ming.all/loading/loadMovieTest`

- **Upstream test:** [`tests/tests/swfs/from_gnash/misc-ming.all/loading/loadMovieTest`](https://github.com/ruffle-rs/ruffle/tree/master/tests/tests/swfs/from_gnash/misc-ming.all/loading/loadMovieTest) in `ruffle-rs/ruffle`
- **Kind:** trace
- **Marked known_failure by Ruffle:** yes (`known_failure` in upstream `test.toml`)
- **Player:** Flash Player 32 debug projector, version 32,0,0,465 (Linux `flashplayerdebugger`; Windows `flashplayer_32_sa_debug.exe` where a Windows run is named)
- **Date added:** 2026-12-24
- **SWFRecomp-CC handling:** the FP32 file is stored in `ruffle-tests/flash_fixes/` and replaces the downloaded golden on every run ([`fixes.json`](../../../../flash_fixes/fixes.json)).

## Finding

### `output.txt`

- **Ruffle's golden:** [`output.txt`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/loading/loadMovieTest/output.txt) (sha256 `196d163ac1011c7d…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/loading/loadMovieTest/output.txt`](../../../../flash_fixes/from_gnash/misc-ming.all/loading/loadMovieTest/output.txt)
- **Diff:** +9 / −9 lines (Ruffle golden 80 lines, FP32 80 lines).

```diff
--- a/output.txt (Ruffle golden)
+++ b/output.txt (FP32)
@@ -9,7 +9,7 @@
 PASSED: -16376 == -16376
 PASSED: 160 == 160
 PASSED: true
-FAILED: expected: MovieClip.loadMovie , obtained:
+FAILED: expected: MovieClip.loadMovie , obtained: 
 0.1: Click on the second image. Wait for it to appear on the right, then click on it.
 PASSED: true
 PASSED: true
@@ -17,7 +17,7 @@
 PASSED: -16376 == -16376
 PASSED: 160 == 160
 PASSED: true
-FAILED: expected: MovieClip.loadMovie , obtained:
+FAILED: expected: MovieClip.loadMovie , obtained: 
 0.2: Click on the third image. Wait for it to appear on the right, then click on it.
 PASSED: true
 PASSED: true
@@ -25,7 +25,7 @@
 PASSED: -16376 == -16376
 PASSED: 160 == 160
 PASSED: true
-FAILED: expected: MovieClip.loadMovie , obtained:
+FAILED: expected: MovieClip.loadMovie , obtained: 
 1.0: Click on the first image. Wait for it to appear on the right, then click on it.
 PASSED: true
 PASSED: true
@@ -33,7 +33,7 @@
 PASSED: -16376 == -16376
 PASSED: 160 == 160
 PASSED: true
-FAILED: expected: GETURL, target:_level0.cont.coverart , obtained:
+FAILED: expected: GETURL, target:_level0.cont.coverart , obtained: 
 1.1: Click on the second image. Wait for it to appear on the right, then click on it.
 PASSED: true
 PASSED: true
@@ -41,7 +41,7 @@
 PASSED: -16376 == -16376
 PASSED: 160 == 160
 PASSED: true
-FAILED: expected: GETURL, target:_level0.cont.coverart , obtained:
+FAILED: expected: GETURL, target:_level0.cont.coverart , obtained: 
 1.2: Click on the third image. Wait for it to appear on the right, then click on it.
 PASSED: true
 PASSED: true
@@ -49,7 +49,7 @@
 PASSED: -16376 == -16376
 PASSED: 160 == 160
 PASSED: true
-FAILED: expected: GETURL, target:_level0.cont.coverart , obtained:
+FAILED: expected: GETURL, target:_level0.cont.coverart , obtained: 
 2.0: Click on the first image. Wait for it to appear on the right, then click on it.
 PASSED: true
 PASSED: true
@@ -57,7 +57,7 @@
 PASSED: -16376 == -16376
 PASSED: 160 == 160
 PASSED: true
-FAILED: expected: GETURL, target:/cont/coverart , obtained:
+FAILED: expected: GETURL, target:/cont/coverart , obtained: 
 2.1: Click on the second image. Wait for it to appear on the right, then click on it.
 PASSED: true
 PASSED: true
@@ -65,7 +65,7 @@
 PASSED: -16376 == -16376
 PASSED: 160 == 160
 PASSED: true
-FAILED: expected: GETURL, target:/cont/coverart , obtained:
+FAILED: expected: GETURL, target:/cont/coverart , obtained: 
 2.2: Click on the third image. Wait for it to appear on the right, then click on it.
 PASSED: true
 PASSED: true
@@ -73,7 +73,7 @@
 PASSED: -16376 == -16376
 PASSED: 160 == 160
 PASSED: true
-FAILED: expected: GETURL, target:/cont/coverart , obtained:
+FAILED: expected: GETURL, target:/cont/coverart , obtained: 
 The test is over
 #passed: 58
 #failed: 9
```

**Capture evidence:** Flash Player 32 on Linux, with the mouse input of the test replayed: [`SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/after-interim-3/loadMovieTest.mouse.lnx.txt`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/after-interim-3/loadMovieTest.mouse.lnx.txt)

**Why the golden is not FP32:** The upstream file lost the trailing blanks that Flash prints; nothing else differs. Mouse input cannot be replayed on Windows, so there is no second platform. Ruling of the maintainer, 2026-12-24, for exactly this row.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s32 Expected outputs replaced by a ruling.

## Capture method

`tools/flash-oracle/run_trace.py <test_dir>`: direct mode (the SWF itself is the projector's movie, window pinned to the stage size), `flashlog.txt` taken as written, `mm.cfg` as in Ruffle's `tests/src/flashplayer/` (`TraceOutputFileEnable=1`; `ErrorReportingEnable=1` only for `log_warnings` tests), `LC_ALL=C`.

## Reproduce

1. Download the test from `ruffle-rs/ruffle` (`ruffle-tests/download_tests.sh <suite>`).
2. Run it in Flash Player 32 with the method above (`tools/flash-oracle/README.md` has the setup; the projectors are Adobe's own downloads and are not redistributed).
3. Compare the output with the upstream golden and with the FP32 file linked above.

_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._
