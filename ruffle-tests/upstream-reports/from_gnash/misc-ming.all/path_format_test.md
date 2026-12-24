# `from_gnash/misc-ming.all/path_format_test`

- **Upstream test:** [`tests/tests/swfs/from_gnash/misc-ming.all/path_format_test`](https://github.com/ruffle-rs/ruffle/tree/master/tests/tests/swfs/from_gnash/misc-ming.all/path_format_test) in `ruffle-rs/ruffle`
- **Kind:** toml/trace
- **Marked known_failure by Ruffle:** yes (`known_failure` in upstream `test.toml`)
- **Player:** Flash Player 32 debug projector, version 32,0,0,465 (Linux `flashplayerdebugger`; Windows `flashplayer_32_sa_debug.exe` where a Windows run is named)
- **Date added:** 2026-11-25, 2026-12-24
- **SWFRecomp-CC handling:** the FP32 file is stored in `ruffle-tests/flash_fixes/` and replaces the downloaded golden on every run ([`fixes.json`](../../../flash_fixes/fixes.json)).

## Finding

### `test.toml`

- **Ruffle's test config:** [`test.toml`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/path_format_test/test.toml) (sha256 `3ec2bea767cbe6fc…`)
- **Corrected test config:** [`flash_fixes/from_gnash/misc-ming.all/path_format_test/test.toml`](../../../flash_fixes/from_gnash/misc-ming.all/path_format_test/test.toml)
- **Diff:** +3 / −0 lines (Ruffle 2 lines, corrected 5 lines).

```diff
--- a/test.toml (Ruffle)
+++ b/test.toml (corrected)
@@ -1,2 +1,5 @@
 num_ticks = 30
+# flash_fixes (s28): this golden is Flash 32 WITHOUT ErrorReportingEnable (FP32 --log-warnings adds
+# "Warning: ..." lines, e.g. "Failed to place object"); grade with warnings stripped.
+log_warnings = false
 known_failure = true
```

**Capture evidence:** [`policy/captures/reports/path_format_test.logwarn.txt`](../../../policy/captures/reports/path_format_test.logwarn.txt) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/w1-local-oracles/w2-occupied-depth/path_format_test.logwarn.txt)): FP32 with ErrorReportingEnable == output.txt + 'Warning:' lines (the gnash golden was captured without it); FP32 without it == output.txt (w1-local-oracles/w1-render-flash-headroom)

**Why the golden is not FP32:** Corpus convention mismatch: Ruffle's runner defaults log_warnings=true (ErrorReporting on), but this gnash golden is Flash with ErrorReporting off. Set log_warnings=false so Flash's debug-warning lines are stripped from our output, as Ruffle does for such rows.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 w2-occupied-depth.

### `output.txt`

- **Ruffle's golden:** [`output.txt`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/path_format_test/output.txt) (sha256 `2993e68e01304fa4…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/path_format_test/output.txt`](../../../flash_fixes/from_gnash/misc-ming.all/path_format_test/output.txt)
- **Diff:** +1 / −0 lines (Ruffle golden 27 lines, FP32 28 lines).

```diff
--- a/output.txt (Ruffle golden)
+++ b/output.txt (FP32)
@@ -19,6 +19,7 @@
 PASSED: _root.x4  ==  'mc1_frame4' [path_format_test.c:285]
 PASSED: _root.x5  ==  'mc1_frame5' [path_format_test.c:286]
 PASSED: _root.x6  ==  'mc1_frame6' [path_format_test.c:287]
+Parameters of primitive types are no longer coerced into the required type - Object.
 PASSED: checkpoint  ==  undefined [path_format_test.c:296]
 PASSED: checkpoint  ==  0 [path_format_test.c:305]
 PASSED: checkpoint  ==  0 [path_format_test.c:314]
```

**Capture evidence:** Flash Player 32: Linux [`SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__misc-ming.all__path_format_test.r1.txt`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__misc-ming.all__path_format_test.r1.txt); Windows [`SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/w2-avm1-paths/path_format_test.win.txt`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/w2-avm1-paths/path_format_test.win.txt) (identical)

**Why the golden is not FP32:** Flash Player 32 prints the debug line 'Parameters of primitive types are no longer coerced...' before the check at line 296 on both platforms; the golden lacks it.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s32 AVM1: the rest of the target path rules, SWF 4 scales, and wrappers that call by name.

## Capture method

The correction is to `test.toml` (the test's host or harness assumptions), not to the golden. The golden was checked with `tools/flash-oracle/run_trace.py` (direct mode, pinned window); the host property the golden depends on (time zone, capture instant, or ErrorReportingEnable) is named in the finding above.

## Reproduce

1. Download the test from `ruffle-rs/ruffle` (`ruffle-tests/download_tests.sh <suite>`).
2. Run it in Flash Player 32 with the method above (`tools/flash-oracle/README.md` has the setup; the projectors are Adobe's own downloads and are not redistributed).
3. Compare the output with the upstream golden and with the FP32 file linked above.

_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._
