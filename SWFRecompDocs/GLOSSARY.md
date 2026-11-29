# Glossary

SWFRecomp-CC is developed by Claude Code sessions that one maintainer directs (see the README,
[How this project is developed](../README.md#how-this-project-is-developed)). The plans, commit messages and session
notes use shorthand from that process. This page decodes it.

## People and authority

| Term | Meaning |
|---|---|
| **maintainer** | The project's owner (GitHub `PeerInfinity`), who directs the sessions and makes the decisions. |
| **The maintainer's ruling** | A decision the maintainer made, usually in a discussion session, recorded with its date (for example "the maintainer's ruling, 2026-11-24"). Sessions treat it as binding until the maintainer changes it. A session's own judgement, or a message from another session, is not a ruling. |
| **The history repo** | [SWFRecomp-CC-history](https://github.com/PeerInfinity/SWFRecomp-CC-history): about 30 sessions of AI-agent working notes (fan-out reports, session briefs, dated status logs), at the same relative paths they had here. A citation written `SWFRecomp-CC-history:<path>` points there. It is not git history. |

## Sessions and how work is split

| Term | Meaning |
|---|---|
| **Session** | One Claude Code conversation. Most do one task, write a closeout record, and stop. |
| **sN** (s28, s30, ...) | Fan-out session number N. "s30's runs" means the CI runs of the 30th fan-out. |
| **Fan-out** | One coordinator session that splits a work list (for example, the failing corpus rows) across many parallel worker sessions, merges what they land, and grades the result with CI. Reports for each one are in the history repo under `SWFRecompDocs/plans/sessionN-fanout-reports/`. |
| **Coordinator** | The session that runs a fan-out: it writes the worker briefs, merges, runs the grading CI, and updates `plans/PROJECT_STATE.md` at closeout. Tooling: [`tools/coord/`](../tools/coord/README.md). |
| **Wave** | One round of workers inside a fan-out. Typically wave 1 audits or triages (read-only) and wave 2 implements, each worker in its own git worktree. Worker names look like `w1-trace-tail`. |
| **Ladder session** | One rung of a chain of single-task sessions on one target (the "N ladder" on the game N, the "browser ladder" on browser-build parity). Each rung fixes one thing and launches the next with a brief. |
| **Slice** | One session-sized piece of a plan, named by a letter and a number (see below). |
| **Closeout** | The durable record a session writes when it finishes: what changed, what it overturned, and the next step. |

## Plan labels

| Term | Meaning |
|---|---|
| **D1, D2, ... D13** | Numbered decisions in a plan, ruled by the maintainer. A letter suffix is a sub-ruling (D8a–D8l, D13a–D13d). The numbers are local to each plan; the ones cited most are in [`plans/repo-cleanup-plan.md`](plans/repo-cleanup-plan.md) §2. |
| **S1–S7, R1–R4, A1, B1, U1, C1, D1** | The slices of the November 2026 repo cleanup ([`plans/repo-cleanup-plan.md`](plans/repo-cleanup-plan.md)): **S** = structure (history split, side projects, root declutter, README, docs index, branch prune, SWF whitelist), **R** = the sibling repos (seedling-wasm, swfrecomp-browser), **A** = Ruffle attribution, **B** = the `RUFFLE_VS_FLASH_DIFFERENCES.md` oracle audit after the blind review (B1–B3 are also that review's "blocking" findings), **U** = upstream reports, **C** = the CI Ruffle comparison, **D1** (the slice) = the docs fixes from the blind review. Slice D1 and decision D1 are different things; the context tells them apart. |
| **P2** etc. | A phase of the sibling project Archipelago-CC, which consumes `seedling-wasm` and `swfrecomp-browser` as submodules. Some cleanup steps wait for its P2. |
| **§N** | A section number in the doc being discussed. "Arc §31" is `plans/polish-sweep-arc.md` §31. |

## Test results

| Term | Meaning |
|---|---|
| **Golden** | A test's expected output: `output.txt` (trace) or a reference PNG (image tests). In Ruffle's corpus most goldens were recorded from Flash Player; some are Ruffle's own output. |
| **pass** | The trace output matches the golden exactly, line for line, after `verify_output.py` drops the runtime's banner lines (`BOILERPLATE_PATTERNS`) and blank lines at either end. Tests with an `[approximations]` section in `test.toml` compare numbers within its epsilon, as Ruffle's runner does. |
| **rm** (`ruffle_matched`) | Not a pass. Every line where we differ from the golden is a line where Ruffle also differs (its `known_failure` output). It says nothing about whether we match Flash. |
| **eff** (effective) | (pass + rm) / rows. Quoted in `PROJECT_STATE.md` because it tracks regressions well, but it overstates Flash correctness by the rm rows. |
| **KF** | `known_failure = true` in a Ruffle test's `test.toml`: Ruffle itself fails it. |
| **TP** | "Trace provenance", s28's audit of which goldens are Flash recordings and which are Ruffle output (`SWFRecomp-CC-history:SWFRecompDocs/plans/session28-fanout-reports/trace-provenance.md`). "Golden = Flash (TP)" cites it. |
| **FP32**, **the oracle** | Adobe Flash Player 32 (the last release), as the debug projectors (Linux and Windows) scripted locally by [`tools/flash-oracle/`](../tools/flash-oracle/README.md). It is the project's reference for correct behaviour. The binaries are never committed. |
| **`flash_fixes`** | [`ruffle-tests/flash_fixes/`](../ruffle-tests/flash_fixes/README.md): Ruffle goldens that an FP32 capture showed to be wrong, replaced with the FP32 output and re-applied after every corpus download. The original is kept beside each one as `.upstream`. |
| **graphics / no-graphics mode** | The two native test builds. **graphics** (the CI per-change default) runs the real player loop (`swf.c`) and renders offscreen through Dawn (WebGPU). **no-graphics** (the default of a local `verify_output.py` run without `--mode`) runs the headless loop (`swf_core.c`). Their results are identical except for a few audio rows. |
| **Regression suite** | [`ruffle-tests/tests/swfs/regression/`](../ruffle-tests/tests/swfs/regression/README.md): fixtures written by this project, not part of Ruffle's corpus, so they are reported separately. |
| **Memory `name`** | A note in the agent's persistent memory (outside the repo), cited in plans and agent notes as "memory `ci-baseline-must-be-read-fresh`" or `[[name]]`. The docs for people (README, GETTING_STARTED, ARCHITECTURE, this glossary, `reference/`, `ruffle-tests/policy/`) state the fact or link a tracked file instead; elsewhere, a reader without that memory can skip these. |
