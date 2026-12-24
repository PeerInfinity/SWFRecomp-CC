# `from_gnash/actionscript.all/Stage-v8`

- **Upstream test:** [`tests/tests/swfs/from_gnash/actionscript.all/Stage-v8`](https://github.com/ruffle-rs/ruffle/tree/master/tests/tests/swfs/from_gnash/actionscript.all/Stage-v8) in `ruffle-rs/ruffle`
- **Kind:** toml/trace
- **Marked known_failure by Ruffle:** yes (`known_failure` in upstream `test.toml`)
- **Player:** Flash Player 32 debug projector, version 32,0,0,465 (Linux `flashplayerdebugger`; Windows `flashplayer_32_sa_debug.exe` where a Windows run is named)
- **Date added:** 2026-12-24
- **SWFRecomp-CC handling:** the FP32 file is stored in `ruffle-tests/flash_fixes/` and replaces the downloaded golden on every run ([`fixes.json`](../../../flash_fixes/fixes.json)).

## Finding

### `output.fp32.txt`

- **Ruffle's golden:** [`output.fp32.txt`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/actionscript.all/Stage-v8/output.fp32.txt) (sha256 `2b2e6fc1b7c40d6f…`)
- **FP32 capture:** [`flash_fixes/from_gnash/actionscript.all/Stage-v8/output.fp32.txt`](../../../flash_fixes/from_gnash/actionscript.all/Stage-v8/output.fp32.txt)
- **Diff:** +2 / −4 lines (Ruffle golden 64 lines, FP32 62 lines).

```diff
--- a/output.fp32.txt (Ruffle golden)
+++ b/output.fp32.txt (FP32)
@@ -48,15 +48,13 @@
 PASSED: Stage.scaleMode == "showAll" [./Stage.as:149]
 PASSED: Stage.scaleMode == "noBorder" [./Stage.as:152]
 PASSED: Stage.scaleMode == "noScale" [./Stage.as:155]
-Resize event received, args to handler: 0 Stage.width=656, Stage.height=539
 onFullScreen event received: value true
-Resize event received, args to handler: 0 Stage.width=3063, Stage.height=1333
+Resize event received, args to handler: 0 Stage.width=2048, Stage.height=2600
 onFullScreen event received: value false
-Resize event received, args to handler: 0 Stage.width=640, Stage.height=480
 Resize event received, args to handler: 0 Stage.width=640, Stage.height=480
 PASSED: fscount == 2 [./Stage.as:161]
 NOTE: Linux version of the proprietary player is known to fail a test (sending a bogus onResize event)
-FAILED: expected: 0 obtained: 4 [./Stage.as:168]
+FAILED: expected: 0 obtained: 2 [./Stage.as:168]
 PASSED: valtype == "boolean" [./Stage.as:171]
 PASSED: stageheightcheck != 1 [./Stage.as:174]
 #passed: 50
```

**Capture evidence:** Flash Player 32 on Linux: [`SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__Stage-v8.r1.txt`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__Stage-v8.r1.txt)

**Why the golden is not FP32:** Both files are real Flash output from different machines: the upstream one holds the other host's screen size (3063x1333) and two resizes made by its window manager. We imitate the Linux machine of our recording, whose screen was 2048x2600 (ruling of the maintainer, 2026-12-24, for exactly the rows Stage-v6, -v7 and -v8). The upstream recording is kept as output.recorded-on-another-host.txt beside the fix.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s32 NetStream seeking and closing, and Stage in full screen.

### `test.toml`

- **Ruffle's test config:** [`test.toml`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/actionscript.all/Stage-v8/test.toml) (sha256 `d01bb85606bdc11c…`)
- **Corrected test config:** [`flash_fixes/from_gnash/actionscript.all/Stage-v8/test.toml`](../../../flash_fixes/from_gnash/actionscript.all/Stage-v8/test.toml)
- **Diff:** +2 / −0 lines (Ruffle 14 lines, corrected 16 lines).

```diff
--- a/test.toml (Ruffle)
+++ b/test.toml (corrected)
@@ -1,3 +1,5 @@
+# The bare row is graded against Flash Player 32 on Linux, whose screen was 2048x2600.
+mock_screen_size = "2048x2600"
 num_ticks = 30
 known_failure = true
 
```

**Capture evidence:** Flash Player 32 on Linux: [`SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__Stage-v8.r1.txt`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__Stage-v8.r1.txt)

**Why the golden is not FP32:** Names the screen of the recording host (mock_screen_size), which Stage reports in full screen with noScale. Nothing else in the file changes.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s32 NetStream seeking and closing, and Stage in full screen.

## Capture method

`tools/flash-oracle/run_trace.py <test_dir>`: direct mode (the SWF itself is the projector's movie, window pinned to the stage size), `flashlog.txt` taken as written, `mm.cfg` as in Ruffle's `tests/src/flashplayer/` (`TraceOutputFileEnable=1`; `ErrorReportingEnable=1` only for `log_warnings` tests), `LC_ALL=C`.

## Reproduce

1. Download the test from `ruffle-rs/ruffle` (`ruffle-tests/download_tests.sh <suite>`).
2. Run it in Flash Player 32 with the method above (`tools/flash-oracle/README.md` has the setup; the projectors are Adobe's own downloads and are not redistributed).
3. Compare the output with the upstream golden and with the FP32 file linked above.

_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._
