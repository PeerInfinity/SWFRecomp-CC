# Legacy hand-written test suite

This is the project's original test suite (2025 to early 2026): about 170 trace tests and 67 graphics tests, one
directory each, with a per-test `validate.py`. Run it locally with `all_tests.sh`; results go to `test_results.json`
(last full run 2026-02-24). It is **legacy**:
- CI does not run it, and its validators were written by hand. They were never checked against Flash Player 32, so
  a passing test here does not show Flash behaviour.
- The project's evidence is the Ruffle test corpus and the hand-written `regression` suite
  ([`../../ruffle-tests/`](../../ruffle-tests/), results in
  [`../../ruffle-tests/results/`](../../ruffle-tests/results/README.md)). New tests go in
  `ruffle-tests/tests/swfs/regression/`, not here.

Parts of this directory are still used:
- `trace_swf_4/` and `graphics/three_boxes/` are the fixtures for CI's wasm link smoke test (`ruffle-tests.yml`).
- `wasm_probes/` is the browser probe suite (`tools/wasm_probe_runner.py`; see `wasm_probes/README.md`).
- The GitHub Pages demo gallery (`docs/examples/`) and its opcode table are frozen builds of tests from here.
- Local, untracked game folders (for example `flasharchive/`, `local_batch/`) live here on the machines that have
  them. Some perf and probe scripts point at them.
