# Flash Player 32 captures cited by the upstream reports

The reports in [`../../../upstream-reports/`](../../../upstream-reports/README.md) cite Flash Player 32 captures as
evidence. Those captures were first written into the project's notes archive,
[SWFRecomp-CC-history](https://github.com/PeerInfinity/SWFRecomp-CC-history). So that a report can be read without
that archive, every cited capture has a copy in this repo:

- **Most are already here as the swap source.** When a cited capture is byte-identical to the file in
  [`../../../flash_fixes/`](../../../flash_fixes/README.md) that replaces Ruffle's golden, the report links that file.
- **The rest are in this folder** (14 files, about 200 KB): captures that are not a swap source (a second platform's
  run, a run with warnings on, a different tick count, a high-quality image), the two native-table captures, and the
  for-in fixture (`forin_order/`: its source, `test.toml` and two FP32 runs that disagree).

[`history_map.json`](history_map.json) maps each cited history-repo path to its copy here (paths relative to
`ruffle-tests/`). `scripts/generate_upstream_reports.py` reads it, links the copy, and keeps the history-repo path as
an "original" link for provenance. A citation with no entry falls back to the history-repo link and prints a warning,
so add an entry (and the copy, unless it is identical to a `flash_fixes/` file) when a `fixes.json` evidence string
cites a new capture.
