# Planning Documents

What stays in this directory (ruling D17a, repo-cleanup 2026-11-28): a plan stays only if a script reads it, published
output links to it, or [`PROJECT_STATE.md`](PROJECT_STATE.md) names it as open work. Everything else lives in the
history repo [`SWFRecomp-CC-history`](https://github.com/PeerInfinity/SWFRecomp-CC-history) at the same path:

- closed arcs, early research and stale plans: [`moved-to-history.md`](moved-to-history.md) (51 plans, slice S8);
- finished or superseded plans with an outcome banner:
  [`completed/`](https://github.com/PeerInfinity/SWFRecomp-CC-history/tree/master/SWFRecompDocs/plans/completed/)
  (pointer: [`completed/README.md`](completed/README.md));
- fan-out reports: [`fanout-reports.md`](fanout-reports.md); the N (Metanet) docs: [`n-work.md`](n-work.md); Flash
  oracle captures: [`flash-oracle-captures/README.md`](flash-oracle-captures/README.md).

Conventions:

- When a plan closes, banner it (what landed, key commits) and move it to the history repo; add it to
  `moved-to-history.md` (or `completed/`) and drop its row here. Negative results go there too; the refutation is the
  value.
- How-to documentation is not a plan; it lives in [`../guides/`](../guides/).
- When adding a plan, add it to this index.

## Live state and procedure

- [PROJECT_STATE.md](PROJECT_STATE.md): current overall state, what is still worth doing, every non-corpus track.
- [NO_GO_REGISTER.md](NO_GO_REGISTER.md): work ruled not worth doing, with reopen criteria.
- [repo-cleanup-plan.md](repo-cleanup-plan.md): the repo cleanup for the Ruffle team (rulings, slices, closeouts).
- [graphics-fanout-playbook.md](graphics-fanout-playbook.md): graphics fan-out procedure.
- [polish-sweep-arc.md](polish-sweep-arc.md): near-pass polish sweep arc.
- [feature-priority-map.md](feature-priority-map.md): coverage gaps across the full Ruffle corpus.
- [graphics-image-baseline.md](graphics-image-baseline.md): the image-comparison baseline (the CI image dashboard
  links it).
- [variant-grading.md](variant-grading.md): per-version subtest variants graded as `<test>__<variant>` rows (V1 done;
  step 2 open).

## Open plans

- [archipelago-randomizer-integration.md](archipelago-randomizer-integration.md): umbrella; Phases 1 and 2 done.
  Phase 3: [archipelago-phase3-substrate-and-item-application.md](archipelago-phase3-substrate-and-item-application.md).
- [abc-verifier-type-lattice-arc.md](abc-verifier-type-lattice-arc.md): ABC verifier static type lattice (scoping).
- [fte-arc.md](fte-arc.md): `flash.text.engine` (scoping).
- [loader-arc-tranche6-design.md](loader-arc-tranche6-design.md): AVM2 child-SWF execution design.
- Video: [video-codec-support-plan.md](video-codec-support-plan.md),
  [video-display-flash-parity-plan.md](video-display-flash-parity-plan.md).
- [string-id-interning-plan.md](string-id-interning-plan.md): string-id interning, 3 stages.
- [in-browser-recompiler-refresh-assessment.md](in-browser-recompiler-refresh-assessment.md): in-browser recompiler
  refresh.
- [avm2-native-text-render-plan.md](avm2-native-text-render-plan.md): AVM2 native timeline TEXT / EDITTEXT rendering.
