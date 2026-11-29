# `from_gnash/misc-ming.all/loop/simple_loop_test`

- **Upstream test:** [`tests/tests/swfs/from_gnash/misc-ming.all/loop/simple_loop_test`](https://github.com/ruffle-rs/ruffle/tree/master/tests/tests/swfs/from_gnash/misc-ming.all/loop/simple_loop_test) in `ruffle-rs/ruffle`
- **Kind:** image
- **Marked known_failure by Ruffle:** no
- **Player:** Flash Player 32 debug projector, version 32,0,0,465 (Linux `flashplayerdebugger`; Windows `flashplayer_32_sa_debug.exe` where a Windows run is named)
- **Date added:** 2026-11-25
- **SWFRecomp-CC handling:** the FP32 file is stored in `ruffle-tests/flash_fixes/` and replaces the downloaded golden on every run ([`fixes.json`](../../../../flash_fixes/fixes.json)).

## Finding

### `frame1.expected.png`

- **Ruffle's golden:** [`frame1.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/loop/simple_loop_test/frame1.expected.png) (sha256 `9457577c0e2657ed…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame1.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame1.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 242 channel outliers (121 pixels) over tolerance 1 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame1.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame1.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/snap-pixel-audit/flash/png/from_gnash__misc-ming.all__loop__simple_loop_test__frame1.png)) (draw() wrapper, quality=low; .win.png identical, 0 px)

**Why the golden is not FP32:** Linux == Windows; no text. The golden is not FP32 output: 242 channels over tol 1 vs Flash (hairline stroke rows one pixel off). Since n-stroke-snap 09b2c9130 ours == Flash exactly (0 channels), so the row went pass -> fail against the Ruffle golden only. Frame 4's golden already equals Flash and is left alone.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 snap-pixel-audit.

### `frame2.expected.png`

- **Ruffle's golden:** [`frame2.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/loop/simple_loop_test/frame2.expected.png) (sha256 `fafe6f25840c65c9…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame2.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame2.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 482 channel outliers (241 pixels) over tolerance 1 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame2.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame2.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/snap-pixel-audit/flash/png/from_gnash__misc-ming.all__loop__simple_loop_test__frame2.png)) (draw() wrapper, quality=low; .win.png identical, 0 px)

**Why the golden is not FP32:** Linux == Windows; no text. The golden is not FP32 output: 482 channels over tol 1 vs Flash (hairline stroke rows one pixel off). Since n-stroke-snap 09b2c9130 ours == Flash exactly (0 channels), so the row went pass -> fail against the Ruffle golden only. Frame 4's golden already equals Flash and is left alone.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 snap-pixel-audit.

### `frame3.expected.png`

- **Ruffle's golden:** [`frame3.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/loop/simple_loop_test/frame3.expected.png) (sha256 `b8192efdd14b1030…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame3.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame3.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 722 channel outliers (361 pixels) over tolerance 1 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame3.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame3.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/snap-pixel-audit/flash/png/from_gnash__misc-ming.all__loop__simple_loop_test__frame3.png)) (draw() wrapper, quality=low; .win.png identical, 0 px)

**Why the golden is not FP32:** Linux == Windows; no text. The golden is not FP32 output: 722 channels over tol 1 vs Flash (hairline stroke rows one pixel off). Since n-stroke-snap 09b2c9130 ours == Flash exactly (0 channels), so the row went pass -> fail against the Ruffle golden only. Frame 4's golden already equals Flash and is left alone.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 snap-pixel-audit.

### `frame5.expected.png`

- **Ruffle's golden:** [`frame5.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/loop/simple_loop_test/frame5.expected.png) (sha256 `9457577c0e2657ed…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame5.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame5.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 242 channel outliers (121 pixels) over tolerance 1 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame5.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame5.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/snap-pixel-audit/flash/png/from_gnash__misc-ming.all__loop__simple_loop_test__frame5.png)) (draw() wrapper, quality=low; .win.png identical, 0 px)

**Why the golden is not FP32:** Linux == Windows; no text. The golden is not FP32 output: 242 channels over tol 1 vs Flash (hairline stroke rows one pixel off). Since n-stroke-snap 09b2c9130 ours == Flash exactly (0 channels), so the row went pass -> fail against the Ruffle golden only. Frame 4's golden already equals Flash and is left alone.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 snap-pixel-audit.

### `frame6.expected.png`

- **Ruffle's golden:** [`frame6.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/loop/simple_loop_test/frame6.expected.png) (sha256 `fafe6f25840c65c9…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame6.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame6.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 482 channel outliers (241 pixels) over tolerance 1 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame6.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame6.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/snap-pixel-audit/flash/png/from_gnash__misc-ming.all__loop__simple_loop_test__frame6.png)) (draw() wrapper, quality=low; .win.png identical, 0 px)

**Why the golden is not FP32:** Linux == Windows; no text. The golden is not FP32 output: 482 channels over tol 1 vs Flash (hairline stroke rows one pixel off). Since n-stroke-snap 09b2c9130 ours == Flash exactly (0 channels), so the row went pass -> fail against the Ruffle golden only. Frame 4's golden already equals Flash and is left alone.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 snap-pixel-audit.

### `frame7.expected.png`

- **Ruffle's golden:** [`frame7.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/loop/simple_loop_test/frame7.expected.png) (sha256 `b8192efdd14b1030…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame7.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame7.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 722 channel outliers (361 pixels) over tolerance 1 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame7.expected.png`](../../../../flash_fixes/from_gnash/misc-ming.all/loop/simple_loop_test/frame7.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/snap-pixel-audit/flash/png/from_gnash__misc-ming.all__loop__simple_loop_test__frame7.png)) (draw() wrapper, quality=low; .win.png identical, 0 px)

**Why the golden is not FP32:** Linux == Windows; no text. The golden is not FP32 output: 722 channels over tol 1 vs Flash (hairline stroke rows one pixel off). Since n-stroke-snap 09b2c9130 ours == Flash exactly (0 channels), so the row went pass -> fail against the Ruffle golden only. Frame 4's golden already equals Flash and is left alone.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 snap-pixel-audit.

## Capture method

`tools/flash-oracle/validate_images.py` / `run_image.py`: the SWF is loaded in an AS3 wrapper and the stage is captured with `BitmapData.draw()` at the tick and quality named in `test.toml` (here quality `low`, as the test runs). Linux runs under Xvfb, `LC_ALL=C`; the projector window is pinned to the stage size.

## Reproduce

1. Download the test from `ruffle-rs/ruffle` (`ruffle-tests/download_tests.sh <suite>`).
2. Run it in Flash Player 32 with the method above (`tools/flash-oracle/README.md` has the setup; the projectors are Adobe's own downloads and are not redistributed).
3. Compare the output with the upstream golden and with the FP32 file linked above.

_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._
