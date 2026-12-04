# DF-02 Isolated Evolution Coordinator Alternate Integration and CI Failure Adjudication — 2026-11-30

## Exact lineage and scope
- Alternate branch: `fix/evolution-lifecycle-review-20261029`.
- Branch tip: `e78a2b28b566bd75af9420c0251cf7ba6297e18c` (unsigned commit).
- This is not the frozen candidate PR #192 `caf87986dfea7aca75728818651c8687e9f5faf0` or donor PR #97 `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`. No branch adoption/selection/merge/retarget.
- Audit-only; no implementation change.

## Alternate implementation path
| Path | Blob SHA |
|---|---|
| `src/evolution_experiment_coordinator.cpp` | `8d5b1a37425302b1c774efb547a951bfe7f268d3` |
| `include/jarvis/core/evolution_experiment_coordinator.hpp` | `6aeb13fda6f1657d4782d05788e6881c4bd9806b` |
| `src/evolution_experiment_runner.cpp` | `00c3a4d504ec5aee73270cd7b54772cfab9c76a1` |
| `include/jarvis/core/evolution_experiment_runner.hpp` | `e6be19d98c3bb8ede10956001b906f541550d7e3` |
| `src/evolution_orchestrator.cpp` | `b36cd71c75df0616ea2260853e3f54c77d018baa` |
| `include/jarvis/core/evolution_orchestrator.hpp` | `2541d156837f89918426379be44e58971ff2cccd` |
| `tests/evolution_experiment_coordinator_suite.cpp` | `6240b1f306fd2e6bbd7cc793b983ca63fff5a5ee` |
| `tests/evolution_brain_integration_suite.cpp` | `8aff2cf35541b4d2a108c7982c4702ced9cb53ae` |
| `tests/memory_learning_evolution_persistence_suite.cpp` | `fd4ac31042b6f7141ba3e9dcddf3c5fc38cc5df0` |
| `tests/process_isolation_suite.cpp` | `6539da294b55e537ed28c08f3f72aff5f6b869e2` |
| `src/brain.cpp` | `575fc4779d057617f995a4c6a3d3cdfe1fe56812` |
| `src/evolution_controller.cpp` | `1e218249ff77c3baf6b2de1df37553b239daf686` |
| `tests/CMakeLists.txt` | `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261` |

## 1. Integration contract demonstrated
This alternate coordinator has a separate `run_isolated` API taking `ProcessIsolationBackend` and an `IsolatedEvaluationProcedure`. It invokes `EvolutionExperimentRunner::run_isolated_evaluation` for repeated baseline/candidate trials. The orchestrator's `run_isolated` generates proposals, runs the same evaluator, records results, adopts and canaries through controller. The coordinator suite also asserts:
- default callback simulation rejected when isolation required;
- explicit simulation mode can run but produces no valid evaluation evidence;
- isolated local evaluator runs four baseline and four candidate trials with SHA-256 evaluator file digest;
- orchestration uses the isolated procedure and adoption path.

This is a material integration path absent from frozen candidate/donor current APIs. The alternate branch is an evidence candidate only; it is not authorized or accepted.

## 2. Historical CI evidence — exact branch tip
Workflow runs attached to `e78a2b28b566bd75af9420c0251cf7ba6297e18c`:

| Workflow | Run | Conclusion | Test evidence |
|---|---:|---|---|
| Native Brain Build | #1086 / `40851474219` | SUCCESS | Configure+Build only |
| JARVIS Core Verification | #1342 / `40851474163` | FAILURE | CTest 69/71; 2 failed |
| Brain ThreadSanitizer | #842 / `40851474140` | FAILURE | CTest 68/71; 3 failed |
| JARVIS Brain Tests | #861 / `40851474143` | FAILURE | brain + sanitizer CTest each 69/71; 2 failed |
| Brain CI | #1712 / `40851474100` | FAILURE | native + sanitizer CTest each 69/71; 2 failed |

### Reproduced failures from decoded logs
- `jarvis_evolution_brain_integration_suite` (#44) aborts at `evolution_brain_integration_suite.cpp:200`: expected `parameter->value == 0.35` after replay.
- `jarvis_memory_learning_evolution_persistence_suite` (#45) fails: “adopted evolution parameter survived journal replay”.
- `jarvis_process_isolation_suite` (#47) fails under TSAN at timeout contract: `timed.started && timed.isolated && timed.timed_out && !timed.completed`. It passed in the non-TSAN CTest run; cause is not established (possible timing/runtime effect, but no root-cause claim).

Other evolution tests in the native run passed: coordinator suite #37, runner suite #38, canary suite #43. Process isolation suite #47 and syscall suite #48 passed in native CTest.

## 3. Root cause of adoption replay failures — source-confirmed
The test constructs and attests a valid isolated evaluation live, then writes an unversioned legacy rollback event and expects replay to preserve the adopted value.

- `EvolutionExperiment::has_valid_isolation_attestation()` checks private state `isolation_attested_` and `attested_evidence_digest_`, not merely the persisted `isolated=true` Boolean.
- The runner calls `attest_isolated_result()` live, populating the private attestation.
- Brain journal events persist `isolated`, evaluator/artifact/evidence digests, procedure/config IDs and trial counts, but do **not** persist/reconstruct the private isolation attestation.
- `Brain::replay(evolution_evaluated)` reconstructs an `EvolutionExperiment` from journal fields, sets `isolated`, but does not restore/re-attest the private token.
- `EvolutionSafetyGate::approve` requires `has_valid_isolation_attestation()` whenever `policy.require_isolation` is true; `EvolutionController::replay_adoption` calls the gate. The replayed adoption therefore fails closed, leaving the parameter at its prior value and causing both integration/persistence tests to fail.

This is a confirmed consistency gap between durable replay contract and non-persisted attestation state. It is not a reason to weaken the gate or replay trust. Correct design requires a durable, cryptographically verifiable attestation or revalidation protocol that reconstructs trusted evidence after restart, plus negative tests for tampering. No code change authorized.

## 4. Five review passes
1. **Correctness/semantics:** isolated coordinator/orchestrator path and evidence replay contract inspected; source confirms attestation replay gap.
2. **Build/test/reproducibility:** historical run #1086 builds; exact CTest failures repeated in four workflows. Coordinator/runner/canary tests pass but do not clear integration failure.
3. **Security/trust/persistence:** gate fails closed when attestation missing; replay cannot reconstruct the attestation. Do not remove gate; durable trust evidence is missing. TSAN timeout behavior unresolved.
4. **Cognition/JARVIS:** local isolated evaluator and trial loop are engineering infrastructure. It does not show general cognitive capability; the replay defect prevents persistence of a validated adoption.
5. **Hostile review:** branch unsigned, alternate lineage, failures are real and not masked; no branch authority or acceptance claimed.

## Disposition
This alternate branch provides a more complete isolated evaluator/orchestrator integration than frozen candidate/donor, but it is **NOT CLEAR** due repeatable replay/persistence failures and TSAN timeout failure. It is not adopted. DF-02 remains OPEN; source authority, trusted-evaluator/key lifecycle, durable attestation, and independent review remain unresolved.
