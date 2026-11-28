# B1 FP32 captures (2026-11-28)

These are Flash Player 32 trace captures of the Ruffle corpus tests named in the pre-oracle entries of
[`RUFFLE_VS_FLASH_DIFFERENCES.md`](../../RUFFLE_VS_FLASH_DIFFERENCES.md), plus `avm1/global_instance_decls`. The
results are in [`B1_RVF_AUDIT.md`](../../B1_RVF_AUDIT.md).

- **Player:** the Linux debug projector `flashplayerdebugger` LNX 32,0,0,465 (sha256 in `tools/flash-oracle/README.md`).
- **Command:** `python3 tools/flash-oracle/run_trace.py ruffle-tests/tests/swfs/<test> -o <suite>_<test>.txt`. This is
  direct mode with the window pin. The trace is flashlog.txt as written.
- **File names:** the test path with `/` replaced by `_`.
- **Host-dependent lines:** `_url` / `loaderURL` lines carry the projector's temporary directory
  (`file:///tmp/flashpin-…/`), where Ruffle's goldens have `file:///`.
