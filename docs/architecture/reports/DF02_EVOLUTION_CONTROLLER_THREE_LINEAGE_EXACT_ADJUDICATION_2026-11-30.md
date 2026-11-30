# DF-02 Evolution Controller Exact-Lineage Adjudication — 2026-11-30

## Scope and boundary
Additive Option A audit evidence. No runtime/source implementation changes authorized or performed; no baseline selection, donor adoption/retirement/deletion, merge, rebase, retarget, review-state change, Gate A/B, Foundation acceptance or Stage A action.

Live PR #203 is OPEN/DRAFT/UNMERGED. This cohort compares three exact source lineages:
- Candidate frozen PR #192: `caf87986dfea7aca75728818651c8687e9f5faf0`
- Donor frozen PR #97: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`
- Third-lineage e737 ref: `e737cae7`, resolved file blob `4d910df0fc6626bd7fb55ee35522f7869b4aa13c`

## Exact blob inventory
| Artifact | Candidate blob | Donor blob | e737 blob |
|---|---|---|---|
| `src/evolution_controller.cpp` | `01484ebf12fc3902bce749030a1f54610b26236a` | `4e77ec2e5daa09a964132ca486b8c5ee1cebf2f5` | `4d910df0fc6626bd7fb55ee35522f7869b4aa13c` |
| `include/jarvis/core/evolution_controller.hpp` | `e06441d23685093a3c533498a09adf3a8baf5914` | `c1af30f84f03d87d151fe3c5fbfd89ef39fbe34e` | fetched at `e737cae7`; see inventory fetch evidence |
| `tests/evolution_brain_integration_suite.cpp` | `3164cbc19bfb056cdccfdd58f0be047226d41a86` | `59d7dd68c42eea18d488d8e5e6aa9f7a9a327ded` | third-lineage suite fetched from e737 ref; see source contents in this adjudication |

## Semantic comparison
### Candidate
The candidate controller is a compact direct controller. `record_evaluation` stages the experiment and appends history but does not independently validate identifier, finite numeric fields, evaluator outcome, or isolation receipt. Adoption is guarded by a candidate-executed flag and safety gate, but is not tied to durable recorded evaluation evidence through the Brain-specific API surface found in donor/e737. The public interface exposes only record/adopt/observe-canary/rollback and a journal accessor.

The candidate rollback mutates the model first, then journal/history; it reports combined success but does not compensate model mutation if either later write fails. The candidate canary path does not surface rollback outcome distinctly from the canary decision.

### Donor and e737 improvement
Donor/e737 adds Brain-mediated validation and replay APIs; validates experiment fields for finiteness/range; recomputes evaluator outcome; binds adoption to an Evaluated history record and exact proposal/evaluation values; validates the pending journal record; and adds compensation/rollback validation surfaces. e737 strengthens the provenance/attestation checks further by requiring a valid isolation receipt or explicitly permitted simulated evidence and comparing procedure, executable fingerprint and artifact identifiers before adoption. Its integration tests include legacy replay guards, missing evaluation, false outcome, mismatched proposal, missing provenance and forged fitness rejection.

These are real safety improvements in the alternate lineages, but they are not proof that either is authoritative or safe to adopt.

## Residual defects confirmed by exact source
1. **Same-ID evaluation idempotency is content-blind.** Donor/e737 `record_evaluation` finds an existing Evaluated history entry and returns true when the journal state is Pending or Adopted; it does not compare the new experiment's proposal, measured fitness, confidence, outcome, attestation or artifacts to the stored evidence. Reusing an experiment ID with altered content can be reported as successfully recorded. Tests reject a changed object at adoption, but do not exercise changed-content re-recording with the same ID.
2. **Replay adoption bypasses evaluation gate at controller API.** Donor/e737 `replay_adoption` stages and commits the experiment directly; it does not itself call `validate_adoption_for_brain`. This is a trust boundary requiring proof that every caller gates and binds the replay event before invoking it. Controller-level method is not safe as a standalone authorization entry point.
3. **Rollback is not restricted to the latest active adoption.** `validate_rollback_for_brain` accepts any record still in Adopted state for the key. After sequential adoptions of the same parameter, a stale experiment can remain Adopted; rollback against it may restore baseline while newer journal evidence remains Adopted. No test covers this sequence.
4. **Canary decision and rollback result are conflated.** The direct `observe_canary` method calls `rollback(...)` when the decision says rollback, but discards the rollback bool and returns the CanaryDecision unchanged. The caller can receive rollback=true without evidence that state restoration succeeded.
5. **Compensation results are not fully surfaced.** Adoption/rollback paths attempt restoration across model, adoption journal and history, but ignore some compensation return values. Failure can leave divergent stores without an explicit recovery/degraded result.
6. **Cross-store durability is not atomic.** Model state, adoption journal and history use separate mutation/persistence boundaries. Existing tests demonstrate normal/successful compensation, not injected failure or process interruption between writes.

## Test evidence and coverage boundary
Candidate integration test is minimal and exercises an adoption/canary rollback/restart path. Donor/e737 integration test has substantially broader replay/provenance checks. The exact test contract does **not** cover same-ID changed-content recording, replay-adoption caller bypass, sequential same-key adoptions followed by stale rollback, rollback-return failure propagation, failed compensation operations, or crash between state stores.

No test executable was run in this audit. Historical e737 CI evidence previously recorded in the checkpoint applies to that alternate graph/source/test lineage only and is not current frozen candidate/donor or current-head CTest evidence.

## Five distinct review passes
1. **Correctness/traceability:** re-read all three controller implementations and interfaces, mapped evaluation→adoption→rollback transitions. Confirmed the source-level gaps above; no closure contradiction.
2. **Build/test/reproducibility:** exact blobs and test-source lineages fetched. Candidate/donor/e737 test registrations and historical execution boundaries reconciled. Native build/CTest/static analysis unavailable through this connector; pass is source/config reconciliation only and executable verification remains blocked.
3. **Security/trust/persistence:** focused on evidence identity, attestation, replay entry points, authorization bypass, compensation and cross-store partial writes. Replay-adoption entry point and ignored rollback outcomes remain trust risks.
4. **Cognition/MCU-JARVIS realism:** evolution control is a necessary guardrail, not adaptive intelligence. Without validated experiment provenance, context, causal evaluation, and feedback after real-world outcomes, the controller is a parameter mutation workflow—not a self-improving brain.
5. **Hostile reviewer:** challenged claims that donor/e737 are fully safe or that tests close these paths. No such claim is supported. Findings remain unresolved; no authority or selection decision.

## Disposition
Status: PARTIAL / OPEN. This report adds exact controller-lineage evidence but does not close the inventory path. Authority owner, retention/retirement evidence, full reverse-consumer closure and independent scrutiny remain absent. DF-02 remains OPEN; no donor adoption, retirement, deletion or baseline selection.
