# FP32 captures of the 18 un-swapped image rows (B1, 2026-11-28)

These are input for slice U1: rows whose upstream `output.expected.png` an FP32 capture disproves, and that have no
`flash_fixes` swap. Metrics are in `metrics.json`. They were measured with Ruffle's metric: outliers counted per
channel above the test's tolerance, against the upstream golden.

- **Player:** the Linux debug projector LNX 32,0,0,465.
- **Command:** `python3 tools/flash-oracle/validate_images.py <test dirs…> --json out.json --save-dir DIR`. This is
  the AS3 wrapper's `draw()` at the tick and quality from each test's `test.toml`, not `--screen`. Every one of these
  rows is `quality = "low"`.
- **Screen check:** no row here is a non-LAYER blend, so `draw()` == screen applies (`tools/flash-oracle/README.md`).
- **Platform:** Linux only. A Windows `draw()` check was not run, except for `h263`, which is in the parent directory.
- **Saved image:** `validate_images.py` saves the last compared tick only.
