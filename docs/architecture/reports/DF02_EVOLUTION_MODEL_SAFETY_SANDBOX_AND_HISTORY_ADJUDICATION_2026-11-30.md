# DF-02 Evolution Model, Safety Gate, Sandbox Attestation, and History Adjudication — 2026-11-30

## Scope and pinned refs
Audit-only candidate/donor source/API/test/CMake and evolution pipeline contract. No runtime edits, adoption, retirement, deletion, baseline selection, merge/rebase/retarget, gate or Foundation acceptance.

- PR #192: `25265f88f96a42d6e797d04c27ead0a076a378f4`.
- PR #97: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.

## Exact blob inventory
| Path | PR #192 | PR #97 |
|---|---|---|
| `include/jarvis/core/evolution.hpp` | `736876b339846e0ad4da62854a206712e79a201b` | `907cdf538671ad600c498b60b74a2281853b9076` |
| `src/evolution.cpp` | `3860a5a59495460c44e49b8539adff637d7ae65d` | `7a3bc311034c48181cc9b9d4df81c308ebaa8f3d` |
| `src/evolution_adoption.cpp` | `b62153de36395b3ef46e25a1af0520e15af85e3f` | `836216bb567e2c87d14b6442bd363e9861ac6974` |
| `src/evolution_safety.cpp` | `6c930ebbe69ad92fe155e3c169e3e996442f22cf` | `5a4669de9296958eacc77534bad87ce7c30ae52d` |
| `src/evolution_sandbox.cpp` | `837ab2adb087284fb370b623371693660b47624a` | `364641cf3616db100dd54853d12293341d609116` |
| `src/evolution_history.cpp` | `4c023ab4a726efb07f563c2b5425b824e19aeee9` | `e394042ba7fc6db85e4663722f735918aa1ce7fb` |
| `tests/evolution_brain_integration_suite.cpp` | `3164cbc19bfb056cdccfdd58f0be047226d41a86` | `59d7dd68c42eea18d488d8e5e6aa9f7a9a327ded` |
| `tests/evolution_adoption_journal_suite.cpp` | `24a1be9541cc038518065724aef1968efc4dc595` | `fc8ae17bb837831fef7bf69873ec0e5243e2bc22` |

## Semantic deltas

### EvolutionModel — algorithm unchanged
Both variants average bounded fitness observations and generate proposals after minimum observations. Confidence is count-based `1-exp(-n/8)`; proposed step magnitude is `abs(mean fitness)*step_fraction`; direction is sign of mean fitness; expected gain is a heuristic product. This is a fixed scalar update policy, not gradient/model search or calibrated expected gain.

`evaluate/adopt` checks key existence, finite proposal fields, current-value equality, gain threshold and confidence threshold, then clamps proposed value. It does not recompute proposal gain from model fitness or experiment outcomes, and does not validate that proposed direction/magnitude is consistent with the model's generated proposal. The public direct adoption API therefore relies on higher-level authorization/evaluation gates. No direct source test adversarially crafts a finite proposal with fabricated gain/confidence or extreme proposed value.

### SafetyGate
PR #192 checks Improved outcome, finite baseline/candidate fitness, confidence threshold and maximum regression, but does not validate policy minimum-improvement or max-regression numeric inputs and does not recompute the actual candidate-baseline gain.
PR #97 validates those policy/experiment fields and recomputes `candidate_fitness - baseline_fitness > minimum_improvement` before approval, rejecting a caller's fabricated Improved label/equal/subthreshold values. Isolation attestation is enforced when policy requires it.

### Sandbox
PR #192 trusts the callback's `SandboxResult.isolated` boolean, so a caller can claim isolation in a fixture/result. PR #97 explicitly resets `isolated=false` for callback executors; callback results cannot be isolation-attested. The trusted route is `EvolutionExperimentRunner::run_isolated_command`, which supplies structured isolation attestation. This is a material trust-boundary improvement.

### Adoption helper
PR #192 stateless `EvolutionAdoption::adopt` checks candidate_executed and SafetyGate, then directly adopts. PR #97 makes this helper fail-closed: it cannot validate durable matching evaluation history, so it returns false and requires `EvolutionController`. This reduces bypass routes.

### History
PR #192 appends duplicate experiment/key/action records. PR #97 returns idempotent success for an existing same experiment/key/action, avoiding duplicate lifecycle entries. It still uses in-memory history in this class; persistence is the controller/journal layer.

## Integration/test contracts
Donor evolution-brain integration suite expands from a small 1.6KB fixture to ~15.9KB, covering legacy replay adoption without durable evidence, legacy rollback not undoing newer adoption, registered parameter/fitness/prediction adaptation, proposal generation, isolation attestation, durable evaluation/adoption, canary rollback, persistence/reconstruction and safety rejection. Donor adoption-journal suite expands from 682 bytes to 6.8KB and covers transition/idempotency/compensation/replay behavior. CMake registers both targets and CTest names.

Tests were inspected only. The donor tests do not directly inject malicious proposal gain/confidence/magnitude to bypass EvolutionModel, test callback isolation attestation forged by executor, policy NaN/Inf, failure between adoption model mutation and journal/history commits, or durable-history I/O failures. Existing canary/orchestrator reports identify rollback transaction and live-observation gaps.

## Five distinct review passes
1. **Correctness/semantics:** evolution update rule and proposal validity traced; safety gate, adoption helper and history deltas verified.
2. **Build/test:** CMake targets registered and test source examined; no native CTest. Current build #2985 was queued at the then-current head.
3. **Security/trust/authority:** PR #97 removes trust in callback isolation Boolean, validates computed improvement and closes stateless adoption helper; direct model adopt still depends on higher-level authority and can accept fabricated finite proposal values.
4. **Cognition/MCU JARVIS:** adaptive scalar mutation is heuristic; independent experimental evaluation, trusted isolation and durable provenance are essential. This is bounded optimization, not self-directed cognition.
5. **Hostile review:** safety-gate improvements credited but no full evolution clearance; remaining controller/orchestrator/canary/journal failure gaps and test limits preserved.

## Disposition
Evolution model/safety/sandbox/history cohort PARTIAL/OPEN. Exact API/source/test/CMake inspected. No PR #97 source adoption, baseline selection or runtime change. Authority, provenance, retention, full consumer closure, independent review and native tests remain unresolved.
