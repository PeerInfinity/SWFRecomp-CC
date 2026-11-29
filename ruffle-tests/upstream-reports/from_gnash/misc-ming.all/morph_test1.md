# `from_gnash/misc-ming.all/morph_test1`

- **Upstream test:** [`tests/tests/swfs/from_gnash/misc-ming.all/morph_test1`](https://github.com/ruffle-rs/ruffle/tree/master/tests/tests/swfs/from_gnash/misc-ming.all/morph_test1) in `ruffle-rs/ruffle`
- **Kind:** image
- **Marked known_failure by Ruffle:** no
- **Player:** Flash Player 32 debug projector, version 32,0,0,465 (Linux `flashplayerdebugger`; Windows `flashplayer_32_sa_debug.exe` where a Windows run is named)
- **Date added:** 2026-11-25
- **SWFRecomp-CC handling:** the FP32 file is stored in `ruffle-tests/flash_fixes/` and replaces the downloaded golden on every run ([`fixes.json`](../../../flash_fixes/fixes.json)).

## Finding

### `frame1.expected.png`

- **Ruffle's golden:** [`frame1.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/morph_test1/frame1.expected.png) (sha256 `a2863d38a26ddf6a…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame1.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame1.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 393 channel outliers (201 pixels) over tolerance 5 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame1.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame1.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/lowq-recapture/png/from_gnash__misc-ming.all__morph_test1__frame1.low.png)) (s28 lowq-recapture, quality=low, wrapper draw())

**Why the golden is not FP32:** Flash LOW (Linux == Windows draw() within the test tolerance, Linux deterministic x2). Golden is 393 channels over tol 5 vs Flash LOW (not FP32 at the row's quality). Ours vs Flash: origin/master 393, with the w2-lowq-sample-point model 193.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 lowq-recapture (quality=LOW golden swaps).

### `frame2.expected.png`

- **Ruffle's golden:** [`frame2.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/morph_test1/frame2.expected.png) (sha256 `ec067376161e496e…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame2.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame2.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 1,563 channel outliers (521 pixels) over tolerance 5 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame2.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame2.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/lowq-recapture/png/from_gnash__misc-ming.all__morph_test1__frame2.low.png)) (s28 lowq-recapture, quality=low, wrapper draw())

**Why the golden is not FP32:** Flash LOW (Linux == Windows draw() within the test tolerance, Linux deterministic x2). Golden is 1563 channels over tol 5 vs Flash LOW (not FP32 at the row's quality). Ours vs Flash: origin/master 1563, with the w2-lowq-sample-point model 1530.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 lowq-recapture (quality=LOW golden swaps).

### `frame3.expected.png`

- **Ruffle's golden:** [`frame3.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/morph_test1/frame3.expected.png) (sha256 `e0c82ff953a8177e…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame3.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame3.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 1,563 channel outliers (521 pixels) over tolerance 5 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame3.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame3.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/lowq-recapture/png/from_gnash__misc-ming.all__morph_test1__frame3.low.png)) (s28 lowq-recapture, quality=low, wrapper draw())

**Why the golden is not FP32:** Flash LOW (Linux == Windows draw() within the test tolerance, Linux deterministic x2). Golden is 1563 channels over tol 5 vs Flash LOW (not FP32 at the row's quality). Ours vs Flash: origin/master 1563, with the w2-lowq-sample-point model 1530.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 lowq-recapture (quality=LOW golden swaps).

### `frame4.expected.png`

- **Ruffle's golden:** [`frame4.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/morph_test1/frame4.expected.png) (sha256 `768bf7b0c490d26c…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame4.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame4.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 1,563 channel outliers (521 pixels) over tolerance 5 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame4.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame4.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/lowq-recapture/png/from_gnash__misc-ming.all__morph_test1__frame4.low.png)) (s28 lowq-recapture, quality=low, wrapper draw())

**Why the golden is not FP32:** Flash LOW (Linux == Windows draw() within the test tolerance, Linux deterministic x2). Golden is 1563 channels over tol 5 vs Flash LOW (not FP32 at the row's quality). Ours vs Flash: origin/master 1563, with the w2-lowq-sample-point model 1530.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 lowq-recapture (quality=LOW golden swaps).

### `frame5.expected.png`

- **Ruffle's golden:** [`frame5.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/morph_test1/frame5.expected.png) (sha256 `9f2c12c0452856ea…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame5.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame5.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 1,563 channel outliers (521 pixels) over tolerance 5 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame5.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame5.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/lowq-recapture/png/from_gnash__misc-ming.all__morph_test1__frame5.low.png)) (s28 lowq-recapture, quality=low, wrapper draw())

**Why the golden is not FP32:** Flash LOW (Linux == Windows draw() within the test tolerance, Linux deterministic x2). Golden is 1563 channels over tol 5 vs Flash LOW (not FP32 at the row's quality). Ours vs Flash: origin/master 1563, with the w2-lowq-sample-point model 1530.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 lowq-recapture (quality=LOW golden swaps).

### `frame6.expected.png`

- **Ruffle's golden:** [`frame6.expected.png`](https://github.com/ruffle-rs/ruffle/blob/master/tests/tests/swfs/from_gnash/misc-ming.all/morph_test1/frame6.expected.png) (sha256 `3015ef17ff682460…`)
- **FP32 capture:** [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame6.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame6.expected.png)
- **Diff (golden vs FP32, Ruffle's metric):** 760 channel outliers (320 pixels) over tolerance 5 (test's `max_outliers` 0); max channel delta 255; image 800x600.

**Capture evidence:** Flash Player 32 capture [`flash_fixes/from_gnash/misc-ming.all/morph_test1/frame6.expected.png`](../../../flash_fixes/from_gnash/misc-ming.all/morph_test1/frame6.expected.png) ([original](https://github.com/PeerInfinity/SWFRecomp-CC-history/blob/master/SWFRecompDocs/plans/session28-fanout-reports/lowq-recapture/png/from_gnash__misc-ming.all__morph_test1__frame6.low.png)) (s28 lowq-recapture, quality=low, wrapper draw())

**Why the golden is not FP32:** Flash LOW (Linux == Windows draw() within the test tolerance, Linux deterministic x2). Golden is 760 channels over tol 5 vs Flash LOW (not FP32 at the row's quality). Ours vs Flash: origin/master 760, with the w2-lowq-sample-point model 727.

**Cross-reference:** `ruffle-tests/policy/RUFFLE_VS_FLASH_DIFFERENCES.md` §s28 lowq-recapture (quality=LOW golden swaps).

## Capture method

`tools/flash-oracle/validate_images.py` / `run_image.py`: the SWF is loaded in an AS3 wrapper and the stage is captured with `BitmapData.draw()` at the tick and quality named in `test.toml` (here quality `low`, as the test runs). Linux runs under Xvfb, `LC_ALL=C`; the projector window is pinned to the stage size.

## Reproduce

1. Download the test from `ruffle-rs/ruffle` (`ruffle-tests/download_tests.sh <suite>`).
2. Run it in Flash Player 32 with the method above (`tools/flash-oracle/README.md` has the setup; the projectors are Adobe's own downloads and are not redistributed).
3. Compare the output with the upstream golden and with the FP32 file linked above.

_Generated by `scripts/generate_upstream_reports.py`. Nothing has been filed at `ruffle-rs/ruffle`._
