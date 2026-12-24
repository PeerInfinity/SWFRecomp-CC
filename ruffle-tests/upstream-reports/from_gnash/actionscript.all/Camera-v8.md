# `from_gnash/actionscript.all/Camera-v8`

- **Upstream test:** [`tests/tests/swfs/from_gnash/actionscript.all/Camera-v8`](https://github.com/ruffle-rs/ruffle/tree/master/tests/tests/swfs/from_gnash/actionscript.all/Camera-v8) in `ruffle-rs/ruffle`
- **Kind:** trace
- **Marked known_failure by Ruffle:** yes (`known_failure` in upstream `test.toml`)
- **Player:** Flash Player 32 debug projector, version 32,0,0,465 (Linux `flashplayerdebugger`; Windows `flashplayer_32_sa_debug.exe` where a Windows run is named)
- **Date added:** 2026-12-24
- **SWFRecomp-CC handling:** the FP32 file is stored in `ruffle-tests/flash_fixes/` and replaces the downloaded golden on every run ([`fixes.json`](../../../flash_fixes/fixes.json)).

## Finding

### `output.txt`

- **Ruffle's golden:** [`output.txt`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/actionscript.all/Camera-v8/output.txt) (sha256 `e3ee565cdcfc3a05…`)
- **FP32 capture:** [`flash_fixes/from_gnash/actionscript.all/Camera-v8/output.txt`](../../../flash_fixes/from_gnash/actionscript.all/Camera-v8/output.txt)
- **Diff:** +57 / −57 lines (Ruffle golden 90 lines, FP32 90 lines).

```diff
--- a/output.txt (Ruffle golden)
+++ b/output.txt (FP32)
@@ -23,68 +23,68 @@
 PASSED: !Camera.prototype.hasOwnProperty("quality") [./Camera.as:65]
 PASSED: Camera.get [./Camera.as:70]
 PASSED: cameraObj.get == undefined [./Camera.as:71]
-Camera.get() returns: [object Object]
+Camera.get() returns: null
 PASSED: !Camera.prototype.hasOwnProperty("names") [./Camera.as:78]
 PASSED: !Camera.prototype.hasOwnProperty("get") [./Camera.as:79]
-PASSED: Camera.prototype.hasOwnProperty("activityLevel") [./Camera.as:84]
-PASSED: Camera.prototype.hasOwnProperty("bandwidth") [./Camera.as:85]
-PASSED: Camera.prototype.hasOwnProperty("currentFps") [./Camera.as:86]
-PASSED: Camera.prototype.hasOwnProperty("fps") [./Camera.as:87]
-PASSED: Camera.prototype.hasOwnProperty("height") [./Camera.as:88]
-PASSED: Camera.prototype.hasOwnProperty("index") [./Camera.as:89]
-PASSED: Camera.prototype.hasOwnProperty("width") [./Camera.as:90]
-PASSED: Camera.prototype.hasOwnProperty("motionLevel") [./Camera.as:91]
-PASSED: Camera.prototype.hasOwnProperty("motionTimeout") [./Camera.as:92]
-PASSED: Camera.prototype.hasOwnProperty("muted") [./Camera.as:93]
-PASSED: Camera.prototype.hasOwnProperty("name") [./Camera.as:94]
-PASSED: Camera.prototype.hasOwnProperty("quality") [./Camera.as:95]
+PASSED: !Camera.prototype.hasOwnProperty("activityLevel") [./Camera.as:98]
+PASSED: !Camera.prototype.hasOwnProperty("bandwidth") [./Camera.as:99]
+PASSED: !Camera.prototype.hasOwnProperty("currentFps") [./Camera.as:100]
+PASSED: !Camera.prototype.hasOwnProperty("fps") [./Camera.as:101]
+PASSED: !Camera.prototype.hasOwnProperty("height") [./Camera.as:102]
+PASSED: !Camera.prototype.hasOwnProperty("index") [./Camera.as:103]
+PASSED: !Camera.prototype.hasOwnProperty("width") [./Camera.as:104]
+PASSED: !Camera.prototype.hasOwnProperty("motionLevel") [./Camera.as:105]
+PASSED: !Camera.prototype.hasOwnProperty("motionTimeout") [./Camera.as:106]
+PASSED: !Camera.prototype.hasOwnProperty("muted") [./Camera.as:107]
+PASSED: !Camera.prototype.hasOwnProperty("name") [./Camera.as:108]
+PASSED: !Camera.prototype.hasOwnProperty("quality") [./Camera.as:109]
 PASSED: Camera.setMode == undefined [./Camera.as:113]
 PASSED: Camera.setMotionLevel == undefined [./Camera.as:114]
 PASSED: Camera.setQuality == undefined [./Camera.as:115]
 PASSED: Camera.setCursor == undefined [./Camera.as:116]
-PASSED: typeof(cam.setMode) == 'function' [./Camera.as:118]
-PASSED: typeof(cam.setMotionLevel) == 'function' [./Camera.as:119]
-PASSED: typeof(cam.setQuality) == 'function' [./Camera.as:120]
-PASSED: typeof(cam.setCursor) == 'function' [./Camera.as:121]
-PASSED: typeof(cam.setKeyFrameInterval) == 'function' [./Camera.as:122]
-PASSED: typeof(cam.setLoopback) == 'function' [./Camera.as:123]
-PASSED: typeof(cam.activityLevel) == 'number' [./Camera.as:126]
-PASSED: typeof(cam.bandwidth) == 'number' [./Camera.as:127]
-PASSED: typeof(cam.currentFps) == 'number' [./Camera.as:128]
-PASSED: typeof(cam.fps) == 'number' [./Camera.as:129]
-PASSED: typeof(cam.height) == 'number' [./Camera.as:130]
-PASSED: typeof(cam.index) == 'string' [./Camera.as:131]
-PASSED: typeof(cam.motionLevel) == 'number' [./Camera.as:132]
-PASSED: typeof(cam.motionTimeout) == 'number' [./Camera.as:133]
-PASSED: typeof(cam.muted) == 'boolean' [./Camera.as:134]
-PASSED: typeof(cam.name) == 'string' [./Camera.as:135]
+FAILED: expected: 'function' obtained: undefined [./Camera.as:118]
+FAILED: expected: 'function' obtained: undefined [./Camera.as:119]
+FAILED: expected: 'function' obtained: undefined [./Camera.as:120]
+FAILED: expected: 'function' obtained: undefined [./Camera.as:121]
+FAILED: expected: 'function' obtained: undefined [./Camera.as:122]
+FAILED: expected: 'function' obtained: undefined [./Camera.as:123]
+FAILED: expected: 'number' obtained: undefined [./Camera.as:126]
+FAILED: expected: 'number' obtained: undefined [./Camera.as:127]
+FAILED: expected: 'number' obtained: undefined [./Camera.as:128]
+FAILED: expected: 'number' obtained: undefined [./Camera.as:129]
+FAILED: expected: 'number' obtained: undefined [./Camera.as:130]
+FAILED: expected: 'string' obtained: undefined [./Camera.as:131]
+FAILED: expected: 'number' obtained: undefined [./Camera.as:132]
+FAILED: expected: 'number' obtained: undefined [./Camera.as:133]
+FAILED: expected: 'boolean' obtained: undefined [./Camera.as:134]
+FAILED: expected: 'string' obtained: undefined [./Camera.as:135]
 PASSED: typeof(cam.names) == 'undefined' [./Camera.as:136]
-PASSED: typeof(cam.quality) == 'number' [./Camera.as:137]
-PASSED: typeof(cam.width) == 'number' [./Camera.as:138]
-PASSED: cam.activityLevel == -1 [./Camera.as:141]
-PASSED: cam.bandwidth == 16384 [./Camera.as:142]
-FAILED: expected: 120 obtained: -1 [./Camera.as:143]
-PASSED: cam.motionLevel == 50 [./Camera.as:144]
-PASSED: cam.motionTimeout == 2000 [./Camera.as:145]
-PASSED: cam.muted == true [./Camera.as:146]
-FAILED: expected: 160 obtained: -1 [./Camera.as:147]
-FAILED: expected: 160 obtained: -1 [./Camera.as:153]
-FAILED: expected: 120 obtained: -1 [./Camera.as:154]
-FAILED: expected: 15 obtained: -1 [./Camera.as:155]
-FAILED: expected: 320 obtained: -1 [./Camera.as:159]
-FAILED: expected: 280 obtained: -1 [./Camera.as:160]
-FAILED: expected: 30 obtained: -1 [./Camera.as:161]
-PASSED: cam.motionLevel == 50 [./Camera.as:165]
-PASSED: cam.motionTimeout == 2000 [./Camera.as:166]
-PASSED: cam.motionLevel == 75 [./Camera.as:170]
-PASSED: cam.motionTimeout == 3000 [./Camera.as:171]
-PASSED: cam.motionLevel == 100 [./Camera.as:175]
-PASSED: cam.bandwidth == 16384 [./Camera.as:179]
-PASSED: cam.quality == 0 [./Camera.as:180]
-PASSED: cam.bandwidth == 18000 [./Camera.as:184]
-PASSED: cam.quality == 75 [./Camera.as:185]
-PASSED: cam.bandwidth == 18000 [./Camera.as:189]
-PASSED: cam.quality == 100 [./Camera.as:190]
-#passed: 75
-#failed: 8
+FAILED: expected: 'number' obtained: undefined [./Camera.as:137]
+FAILED: expected: 'number' obtained: undefined [./Camera.as:138]
+FAILED: expected: -1 obtained: undefined [./Camera.as:141]
+FAILED: expected: 16384 obtained: undefined [./Camera.as:142]
+FAILED: expected: 120 obtained: undefined [./Camera.as:143]
+FAILED: expected: 50 obtained: undefined [./Camera.as:144]
+FAILED: expected: 2000 obtained: undefined [./Camera.as:145]
+FAILED: expected: true obtained: undefined [./Camera.as:146]
+FAILED: expected: 160 obtained: undefined [./Camera.as:147]
+FAILED: expected: 160 obtained: undefined [./Camera.as:153]
+FAILED: expected: 120 obtained: undefined [./Camera.as:154]
+FAILED: expected: 15 obtained: undefined [./Camera.as:155]
+FAILED: expected: 320 obtained: undefined [./Camera.as:159]
+FAILED: expected: 280 obtained: undefined [./Camera.as:160]
+FAILED: expected: 30 obtained: undefined [./Camera.as:161]
+FAILED: expected: 50 obtained: undefined [./Camera.as:165]
+FAILED: expected: 2000 obtained: undefined [./Camera.as:166]
+FAILED: expected: 75 obtained: undefined [./Camera.as:170]
+FAILED: expected: 3000 obtained: undefined [./Camera.as:171]
+FAILED: expected: 100 obtained: undefined [./Camera.as:175]
+FAILED: expected: 16384 obtained: undefined [./Camera.as:179]
+FAILED: expected: 0 obtained: undefined [./Camera.as:180]
+FAILED: expected: 18000 obtained: undefined [./Camera.as:184]
+FAILED: expected: 75 obtained: undefined [./Camera.as:185]
+FAILED: expected: 18000 obtained: undefined [./Camera.as:189]
+FAILED: expected: 100 obtained: undefined [./Camera.as:190]
+#passed: 41
+#failed: 42
 #total tests run: 83
```

**Capture evidence:** Flash Player 32 on Linux: [`SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__Camera-v8.r1.txt`](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/trace-provenance/from_gnash__actionscript.all__Camera-v8.r1.txt)

**Why the golden is not FP32:** Both files are real Flash output from different machines: recorded with a camera attached; Flash without one answers null from Camera.get(). We imitate a Linux machine without devices, so the row is graded against that recording (ruling of the maintainer, 2026-12-24). The upstream recording is kept as output.recorded-on-another-host.txt beside the fix.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s32 tests recorded on Windows or with a device, graded against Linux Flash.

## Capture method

`tools/flash-oracle/run_trace.py <test_dir>`: direct mode (the SWF itself is the projector's movie, window pinned to the stage size), `flashlog.txt` taken as written, `mm.cfg` as in Ruffle's `tests/src/flashplayer/` (`TraceOutputFileEnable=1`; `ErrorReportingEnable=1` only for `log_warnings` tests), `LC_ALL=C`.

## Reproduce

1. Download the test from `ruffle-rs/ruffle` (`ruffle-tests/download_tests.sh <suite>`).
2. Run it in Flash Player 32 with the method above (`tools/flash-oracle/README.md` has the setup; the projectors are Adobe's own downloads and are not redistributed).
3. Compare the output with the upstream golden and with the FP32 file linked above.

_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._
