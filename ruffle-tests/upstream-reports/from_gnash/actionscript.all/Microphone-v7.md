# `from_gnash/actionscript.all/Microphone-v7`

- **Upstream test:** [`tests/tests/swfs/from_gnash/actionscript.all/Microphone-v7`](https://github.com/ruffle-rs/ruffle/tree/master/tests/tests/swfs/from_gnash/actionscript.all/Microphone-v7) in `ruffle-rs/ruffle`
- **Kind:** trace
- **Marked known_failure by Ruffle:** yes (`known_failure` in upstream `test.toml`)
- **Player:** Flash Player 32 debug projector, version 32,0,0,465 (Linux `flashplayerdebugger`; Windows `flashplayer_32_sa_debug.exe` where a Windows run is named)
- **Date added:** 2026-12-24
- **SWFRecomp-CC handling:** the FP32 file is stored in `ruffle-tests/flash_fixes/` and replaces the downloaded golden on every run ([`fixes.json`](../../../flash_fixes/fixes.json)).

## Finding

### `output.txt`

- **Ruffle's golden:** [`output.txt`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/actionscript.all/Microphone-v7/output.txt) (sha256 `af92b19b29543209…`)
- **FP32 capture:** [`flash_fixes/from_gnash/actionscript.all/Microphone-v7/output.txt`](../../../flash_fixes/from_gnash/actionscript.all/Microphone-v7/output.txt)
- **Diff:** +31 / −31 lines (Ruffle golden 79 lines, FP32 79 lines).

```diff
--- a/output.txt (Ruffle golden)
+++ b/output.txt (FP32)
@@ -42,38 +42,38 @@
 PASSED: !Microphone.prototype.hasOwnProperty("useEchoSuppression") [./Microphone.as:79]
 PASSED: Microphone.hasOwnProperty("names") [./Microphone.as:82]
 PASSED: typeof (Microphone.names) == 'object' [./Microphone.as:83]
-PASSED: typeof(microphoneObj) == 'object' [./Microphone.as:87]
+FAILED: expected: 'object' obtained: null [./Microphone.as:87]
 PASSED: !Microphone.prototype.hasOwnProperty("get") [./Microphone.as:92]
-PASSED: Microphone.prototype.hasOwnProperty("activityLevel") [./Microphone.as:93]
-PASSED: Microphone.prototype.hasOwnProperty("gain") [./Microphone.as:94]
-PASSED: Microphone.prototype.hasOwnProperty("index") [./Microphone.as:95]
-PASSED: Microphone.prototype.hasOwnProperty("muted") [./Microphone.as:96]
-PASSED: Microphone.prototype.hasOwnProperty("name") [./Microphone.as:97]
-PASSED: Microphone.prototype.hasOwnProperty("rate") [./Microphone.as:98]
-PASSED: Microphone.prototype.hasOwnProperty("silenceLevel") [./Microphone.as:99]
-PASSED: Microphone.prototype.hasOwnProperty("useEchoSuppression") [./Microphone.as:100]
+FAILED: Microphone.prototype.hasOwnProperty("activityLevel") [./Microphone.as:93]
+FAILED: Microphone.prototype.hasOwnProperty("gain") [./Microphone.as:94]
+FAILED: Microphone.prototype.hasOwnProperty("index") [./Microphone.as:95]
+FAILED: Microphone.prototype.hasOwnProperty("muted") [./Microphone.as:96]
+FAILED: Microphone.prototype.hasOwnProperty("name") [./Microphone.as:97]
+FAILED: Microphone.prototype.hasOwnProperty("rate") [./Microphone.as:98]
+FAILED: Microphone.prototype.hasOwnProperty("silenceLevel") [./Microphone.as:99]
+FAILED: Microphone.prototype.hasOwnProperty("useEchoSuppression") [./Microphone.as:100]
 PASSED: microphoneObj == Microphone.get() [./Microphone.as:103]
 PASSED: typeof(microphoneObj.get) == 'undefined' [./Microphone.as:106]
-PASSED: typeof(microphoneObj.setGain) == 'function' [./Microphone.as:109]
-PASSED: typeof(microphoneObj.setRate) == 'function' [./Microphone.as:112]
-PASSED: typeof(microphoneObj.setSilenceLevel) == 'function' [./Microphone.as:115]
-PASSED: typeof(microphoneObj.setUseEchoSuppression) == 'function' [./Microphone.as:118]
-PASSED: typeof(microphoneObj.activityLevel) == 'number' [./Microphone.as:122]
-PASSED: typeof(microphoneObj.gain) == 'number' [./Microphone.as:123]
-PASSED: typeof(microphoneObj.index) == 'number' [./Microphone.as:124]
-PASSED: typeof(microphoneObj.muted) == 'boolean' [./Microphone.as:125]
-PASSED: typeof(microphoneObj.name) == 'string' [./Microphone.as:126]
-PASSED: typeof(microphoneObj.rate) == 'number' [./Microphone.as:127]
-PASSED: typeof(microphoneObj.silenceTimeout) == 'number' [./Microphone.as:128]
-PASSED: typeof(microphoneObj.useEchoSuppression) == 'number' [./Microphone.as:130]
-PASSED: microphoneObj.activityLevel == -1 [./Microphone.as:133]
-PASSED: microphoneObj.gain == 50 [./Microphone.as:134]
-PASSED: microphoneObj.muted == true [./Microphone.as:143]
-PASSED: microphoneObj.rate == 8 [./Microphone.as:144]
-PASSED: microphoneObj.silenceTimeout == 2000 [./Microphone.as:145]
-PASSED: microphoneObj.silenceLevel == 16 [./Microphone.as:158]
-PASSED: microphoneObj.useEchoSuppression == false [./Microphone.as:184]
-PASSED: microphoneObj.useEchoSuppression == true [./Microphone.as:187]
-#passed: 73
-#failed: 0
+FAILED: expected: 'function' obtained: undefined [./Microphone.as:109]
+FAILED: expected: 'function' obtained: undefined [./Microphone.as:112]
+FAILED: expected: 'function' obtained: undefined [./Microphone.as:115]
+FAILED: expected: 'function' obtained: undefined [./Microphone.as:118]
+FAILED: expected: 'number' obtained: undefined [./Microphone.as:122]
+FAILED: expected: 'number' obtained: undefined [./Microphone.as:123]
+FAILED: expected: 'number' obtained: undefined [./Microphone.as:124]
+FAILED: expected: 'boolean' obtained: undefined [./Microphone.as:125]
+FAILED: expected: 'string' obtained: undefined [./Microphone.as:126]
+FAILED: expected: 'number' obtained: undefined [./Microphone.as:127]
+FAILED: expected: 'number' obtained: undefined [./Microphone.as:128]
+FAILED: expected: 'number' obtained: undefined [./Microphone.as:130]
+FAILED: expected: -1 obtained: undefined [./Microphone.as:133]
+FAILED: expected: 50 obtained: undefined [./Microphone.as:134]
+FAILED: expected: true obtained: undefined [./Microphone.as:143]
+FAILED: expected: 8 obtained: undefined [./Microphone.as:144]
+FAILED: expected: 2000 obtained: undefined [./Microphone.as:145]
+FAILED: expected: 16 obtained: undefined [./Microphone.as:158]
+FAILED: expected: false obtained: undefined [./Microphone.as:184]
+FAILED: expected: true obtained: undefined [./Microphone.as:187]
+#passed: 44
+#failed: 29
 #total tests run: 73
```

**Capture evidence:** Flash Player 32 on Linux: [`SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__Microphone-v7.r1.txt`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__Microphone-v7.r1.txt); on Windows: from_gnash__actionscript.all__Microphone-v7.win1.txt beside it

**Why the golden is not FP32:** Both files are real Flash output from different machines: recorded with a microphone attached; Flash without one answers null from Microphone.get(). We imitate a Linux machine without devices, so the row is graded against that recording (ruling of the maintainer, 2026-12-24). The upstream recording is kept as output.recorded-on-another-host.txt beside the fix.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s32 tests recorded on Windows or with a device, graded against Linux Flash.

## Capture method

`tools/flash-oracle/run_trace.py <test_dir>`: direct mode (the SWF itself is the projector's movie, window pinned to the stage size), `flashlog.txt` taken as written, `mm.cfg` as in Ruffle's `tests/src/flashplayer/` (`TraceOutputFileEnable=1`; `ErrorReportingEnable=1` only for `log_warnings` tests), `LC_ALL=C`.

## Reproduce

1. Download the test from `ruffle-rs/ruffle` (`ruffle-tests/download_tests.sh <suite>`).
2. Run it in Flash Player 32 with the method above (`tools/flash-oracle/README.md` has the setup; the projectors are Adobe's own downloads and are not redistributed).
3. Compare the output with the upstream golden and with the FP32 file linked above.

_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._
