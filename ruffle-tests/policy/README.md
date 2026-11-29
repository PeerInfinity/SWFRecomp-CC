# Test policy documents

These files record every case where a test's diff is permanent or intentional, and every case where Ruffle's
behaviour or golden differs from Flash Player 32. Read them before calling a difference a bug.

| File | What it holds |
|---|---|
| [`ACCEPTED_DIFFS.md`](ACCEPTED_DIFFS.md) | Diffs that will never match: platform-dependent results, internally inconsistent goldens, Flash quirks that can't be reproduced. Each excluded test is also listed in [`../ignored_tests.txt`](../ignored_tests.txt). |
| [`GNASH_ACCEPTED_DIFFS.md`](GNASH_ACCEPTED_DIFFS.md) | The same for the Gnash suites (`from_gnash/`): diffs where our output is more correct than Gnash's expected output. Read by `scripts/image_triage.py`. Each excluded test is also in its sub-suite's `ignored_tests.txt`. |
| [`RUFFLE_VS_FLASH_DIFFERENCES.md`](RUFFLE_VS_FLASH_DIFFERENCES.md) | Where Ruffle's golden or Ruffle's own behaviour differs from Flash Player 32, each with the FP32 capture. Wrong goldens are replaced through [`../flash_fixes/`](../flash_fixes/README.md) and have a report in [`../upstream-reports/`](../upstream-reports/README.md). |
| [`RUFFLE_VS_FLASH_RETIRED.md`](RUFFLE_VS_FLASH_RETIRED.md) | Former `RUFFLE_VS_FLASH_DIFFERENCES.md` entries that an FP32 capture showed were wrong (CORRECTED) or that no longer apply (REMOVED), kept for traceability. |
| [`RUFFLE_COMPAT_TWEAKS.md`](RUFFLE_COMPAT_TWEAKS.md) | Implementation choices made to match Ruffle's expected output where the right behaviour was unclear. Entries that a later FP32 capture settled say so at the top. |
| [`FLASH_BUGS_REPLICATED.md`](FLASH_BUGS_REPLICATED.md) | Flash Player bugs that we reproduce on purpose, because Flash and Ruffle both show them. |
| [`B1_RVF_AUDIT.md`](B1_RVF_AUDIT.md) | The 2026-11-28 re-check of every `RUFFLE_VS_FLASH_DIFFERENCES.md` entry against FP32. |
| [`captures/`](captures/) | The FP32 captures those entries cite. |

## Reading the provenance labels

Entries are dated and often name where the work was done, in the form `s28 w2-loaded-shell-land`. `s28` is the 28th
parallel work session and `w2-loaded-shell-land` is the worker within it. Each worker's report, with the commands and
raw output behind the entry, is in the public history repository
[SWFRecomp-CC-history](https://github.com/PeerInfinity/SWFRecomp-CC-history) under
`SWFRecompDocs/plans/session28-fanout-reports/` (substitute the session number). The label is provenance only: the
entry itself states the finding and its evidence. Other shorthand is decoded in
[`SWFRecompDocs/GLOSSARY.md`](../../SWFRecompDocs/GLOSSARY.md).
