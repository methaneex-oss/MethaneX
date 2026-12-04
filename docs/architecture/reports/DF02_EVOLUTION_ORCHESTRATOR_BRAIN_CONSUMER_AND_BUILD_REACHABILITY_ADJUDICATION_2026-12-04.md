# DF-02 Evolution Orchestrator Brain-Consumer and Build-Reachability Adjudication — 2026-12-04

## Scope and evidence boundary

This is a bounded, documentation-only Option A audit of the evolution orchestrator integration boundary. It follows the 2026-12-03 checkpoint instruction to continue end-to-end evolution orchestrator/evaluation transition closure and exact reverse-consumer analysis.

Live PR #203 was reconciled before work:
- PR: `methaneex-oss/MethaneX#203`
- Branch: `docs/df02-option-a-full-semantic-adjudication-20261125`
- Base SHA: `a56526ae5896dfd06293ccab64289fd75507dda5`
- Pre-work HEAD: `98f22969a7b48e5f3b2aa7bb95a28487a5acc872`
- PR state: OPEN / DRAFT / UNMERGED.
- Current PR #203 `core/cpp/src/evolution_orchestrator.cpp` blob: `efd55281ba7d2edf95c6a9f6537ed2944022617e`, byte-identical to frozen candidate PR #192.

Frozen references:
- Candidate PR #192: `caf87986dfea7aca75728818651c8687e9f5faf0`
- Donor PR #97: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`

No runtime/source/test/CMake implementation was changed. No baseline selected, donor adopted, alternate retired/deleted, merge/rebase/retarget, review-state change, Gate A/B clearance, Foundation acceptance, or Stage A action was performed. This report does not authorize implementation.

## Exact source/API and Brain consumer comparison

### EvolutionOrchestrator implementation and API

| Artifact | Frozen candidate | Frozen donor |
|---|---|---|
| `core/cpp/src/evolution_orchestrator.cpp` | `efd55281ba7d2edf95c6a9f6537ed2944022617e` | `c913ff0f42fc4647605376579b3f343b5c12c387` |
| `core/cpp/include/jarvis/core/evolution_orchestrator.hpp` | `75105e51509156f1fad361ec47e0ae365a1a0291` | `05e5ca1578dc5b1635619aa61dc2da0459ef7708` |
| `core/cpp/src/brain.cpp` | `e9f3758fcc9c0e89b7280ce376db9033d547682d` | `dec9e5442b3ca4b81a7879855c6146b2619934cc` |
| `core/cpp/include/jarvis/core/brain.hpp` | `8268ef84e0b361ead536724ba7761904b30ee58f` | `671186f4c39879a182f9e511394fc564d86f2988` |

The public `EvolutionOrchestrator::run` API accepts an opportunity, candidate generator, sandbox, baseline and candidate executors, evolution history, scheduling timestamps/idle state, and an optional `EvolutionController*`. Its implementation runs the experiment coordinator, ranks candidate results, records evaluation, attempts one winner adoption, and performs three canary observations.

The candidate and donor orchestrator implementations differ materially in the pre-adoption check:
- Candidate calls `controller->record_evaluation(experiment)`; on failure it marks the lifecycle `EvaluationRejected`, but retains the previously selected winner index and later reaches `controller->adopt(selected)` without checking the winner's lifecycle again.
- Donor adds a guard requiring the selected winner lifecycle to remain `CandidateEvaluated` before proceeding to adoption. This is a source-level correction, not an accepted donor or a verified runtime result.

The donor constructor also accepts `EvolutionTrialConfig`; the candidate constructor only accepts the scheduling policy. Both use the same broad standalone API shape.

### Brain integration result

The frozen candidate Brain header/source and frozen donor Brain header/source were fetched by exact immutable refs and inspected for:
- inclusion or reference to `EvolutionOrchestrator`;
- construction or ownership of an orchestrator;
- calls to `EvolutionOrchestrator::run`;
- alternate wrappers that delegate to the orchestrator;
- direct controller entry points.

No `EvolutionOrchestrator` type, include, construction, or `.run(...)` call was found in either Brain header/source pair.

The Brain does own an `EvolutionController` and exposes direct evolution operations. Candidate Brain methods call the controller directly for experiment adoption and canary observation. The donor Brain adds evaluation/replay/adoption/rollback controller paths, but likewise does not call `EvolutionOrchestrator`.

**F-ORCH-BRAIN-01 — standalone orchestrator is not wired into the inspected Brain execution path (HIGH integration gap).**

The orchestrator translation unit is compiled into `jarvis_core`, and its dedicated test is registered, but the inspected Brain implementation does not invoke it. The evidence therefore supports a standalone, externally callable orchestration component with unit/integration-test coverage—not a demonstrated autonomous evolution loop initiated by the Brain's normal cognitive cycle. External callers may instantiate the public API; this audit does not claim the component is unreachable in every possible external application.

The artifact-wide consumer check below strengthens this conclusion within its snapshot, but does not prove the absence of consumers outside the scanned repository refs or after the artifact snapshot.

## Reverse-consumer corpus check

The previously used GitHub Actions artifact was downloaded again:
- Workflow run: `45470173876`
- Artifact: `14956148301`
- ZIP SHA-256 recomputed locally: `9902957475c76f4840d1d280c7d4f50537941e9445810afb805132374a328f38` (matches recorded digest).
- `consumer_blob_sources.jsonl`: 1,227 full consumer blob records.

A literal `EvolutionOrchestrator` symbol scan across the 1,227 blob contents returned 31 matching blobs. Every match belonged to one of:
- `core/cpp/include/jarvis/core/evolution_orchestrator.hpp`;
- `core/cpp/src/evolution_orchestrator.cpp`;
- `core/cpp/tests/evolution_opportunity_orchestration_suite.cpp`;
- `core/cpp/tests/evolution_experiment_coordinator_suite.cpp`.

No additional production source consumer of the `EvolutionOrchestrator` type was identified in that artifact corpus. This is a bounded source-text scan, not an AST/call-graph proof; lexical scanning can miss aliases, indirect construction, reflection-like generation, or consumers absent from the artifact's 2026-11-24 snapshot. Exact candidate and donor Brain source/header inspection independently found no call site.

## Build and test reachability

Candidate CMake:
- `core/cpp/CMakeLists.txt` blob `c51816888e1bddb7bc00c59e72529524e27a0717` lists `src/evolution_orchestrator.cpp` in `jarvis_core`.
- `core/cpp/tests/CMakeLists.txt` blob `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3` declares executable `jarvis_evolution_opportunity_orchestration_suite` and registers the corresponding CTest name.

Donor CMake:
- `core/cpp/CMakeLists.txt` blob `bc264ce7b4ae489404ca03ea6d9676d0330a6a56` also lists `src/evolution_orchestrator.cpp`.
- `core/cpp/tests/CMakeLists.txt` blob `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261` declares the same executable and CTest name.

Test source:
- Candidate orchestration suite blob `4ef1dc80a85a8e9247c5816bdb73c6876d3a1b22`.
- Donor orchestration suite blob `24d6dd905cb537cc6c14e329db6a7d52d49c97b8`.

The test target proves the standalone orchestrator's declared build/test reachability. It does not prove a Brain call path. The donor test adds adoption journal/history assertions, but the existing test-contract report records missing failure injection for evaluation-record failure, rollback failure propagation, write failures, and independent operational canary observations.

Native Brain Build run #3039 on exact PR #203 HEAD `98f22969a7b48e5f3b2aa7bb95a28487a5acc872` completed SUCCESS. Verified job steps were checkout, Configure and Build. No CTest, sanitizer, static-analysis, or behavioral step ran. This is build-only evidence.

## Five bounded review passes

1. **Semantic and API traceability:** exact candidate/donor orchestrator and Brain source/header blobs were fetched; candidate/donor durable-evaluation gate difference was confirmed; no Brain invocation was found.
2. **Build/test/reproducibility:** exact candidate/donor CMake and test blobs were fetched; target and CTest registration confirmed; current PR #203 run #3039 job steps checked. No CTest execution is claimed.
3. **Trust, authority, persistence and failure:** the candidate evaluation-record failure path can still reach adoption; donor adds a lifecycle guard; canary rollback outcome and multi-store failure findings remain governed by the existing 2026-12-01 controller report. No fault injection was run.
4. **Cognition and capability realism:** the orchestrator is not demonstrated as part of Brain's normal cognitive cycle. A standalone experiment API and synthetic callback tests do not establish experience-driven Brain adaptation, real telemetry, or autonomous self-improvement.
5. **Hostile claim and scope review:** the 1,227-blob artifact was hash-checked; its date/scope and lexical-scan limitations are explicit; CMake reachability was not confused with runtime integration; donor was not promoted to authority; no behavioral or independent verdict was invented.

## Disposition and next work

- `core/cpp/src/evolution_orchestrator.cpp` and `core/cpp/include/jarvis/core/evolution_orchestrator.hpp` remain PARTIAL / NOT CLOSED.
- F-ORCH-BRAIN-01 is a confirmed source-integration gap in the inspected candidate and donor snapshots. It is not fixed here.
- Candidate durable-evaluation failure path remains a source-confirmed defect; donor's guard is an unaccepted proposal and has not been executed in this sprint.
- CMake registration and successful Configure+Build do not establish Brain integration or behavioral correctness.
- Authority/owner, retention, independent review and complete reverse-consumer closure remain unresolved.
- DF-02 remains OPEN; Phase 2 PARTIAL; Phases 3–4 NOT COMPLETE; DF-09 BLOCKED; DF-11 BLOCKED; DF-12 Project Director decision pending.
- No baseline selected; no donor adoption/retirement/deletion; no runtime/source changes; no merge/rebase/retarget; no Gate A/B clearance, Foundation acceptance or Stage A.

Next bounded Builder task: trace all production entry points that can schedule or trigger evolution and reconcile them with the Brain's event/experience loop, then inspect candidate/donor/alternate orchestrator variants and reverse consumers for API ownership and lifecycle-state consistency. Any runtime wiring or correction remains outside this audit-only authorization boundary.

## Addendum — prediction-feedback entry point stops at proposal return

A second bounded check traced the Brain-owned prediction-feedback entry point rather than stopping at the orchestrator type search.

### Exact evidence

- Candidate Brain source `core/cpp/src/brain.cpp`: `e9f3758fcc9c0e89b7280ce376db9033d547682d`.
- Candidate Brain header `core/cpp/include/jarvis/core/brain.hpp`: `8268ef84e0b361ead536724ba7761904b30ee58f`.
- Donor Brain source `core/cpp/src/brain.cpp`: `dec9e5442b3ca4b81a7879855c6146b2619934cc`.
- Donor Brain header `core/cpp/include/jarvis/core/brain.hpp`: `671186f4c39879a182f9e511394fc564d86f2988`.

The candidate exposes `resolve_prediction`, `observe_evolution_fitness`, and `evolution_options` as separate operations. Resolving a prediction persists the outcome and updates the adaptation metric; it does not schedule an experiment or invoke `EvolutionOrchestrator`. Evolution fitness is separately supplied through the direct Brain API.

The donor adds `Brain::learn_from_prediction`. Its source:
1. finds the latest unresolved prediction and validates the observed outcome/fitness;
2. persists and replays the prediction outcome;
3. consolidates the experience;
4. persists and replays an `evolution_fitness` event;
5. calls `evolution_.propose()` and returns those proposals in `LearningCycle`.

The donor source comment explicitly states that proposal generation is not a candidate-versus-baseline experiment and that proposals are returned to the caller for explicit evaluation; they are not persisted or adopted in this method. The method does not call `EvolutionOrchestrator` or `EvolutionExperimentCoordinator`.

**F-ORCH-BRAIN-02 — prediction feedback can produce proposals, but the inspected Brain path stops before experiment orchestration (HIGH integration gap).**

This narrows the finding: the donor has a better experience-to-fitness-to-proposal path than the candidate, but it still relies on an external caller to evaluate proposals. The existence of proposals does not establish an integrated learning/evolution loop. No inference is made that an external application could not provide such a caller; no such production caller was identified in the scanned consumer corpus.

This remains source inspection only. No proposal-to-experiment runtime execution, trusted evaluator, durable evaluation, adoption, operational canary, rollback or restart test was run. Existing six-suite test-contract adjudication and historical CI boundaries remain unchanged.

## Addendum — durable-evaluation failure path root-cause trace

Exact controller implementations were fetched after the Brain call-path review:
- Candidate `core/cpp/src/evolution_controller.cpp`: `01484ebf12fc3902bce749030a1f54610b26236a`.
- Donor `core/cpp/src/evolution_controller.cpp`: `4e77ec2e5daa09a964132ca486b8c5ee1cebf2f5`.

Candidate `record_evaluation` performs:
1. `adoption_journal_.stage(experiment)`;
2. `history_.append(Evaluated)`;
3. if staging succeeded but history append failed, `adoption_journal_.reject(...)`;
4. returns `staged && recorded`.

Candidate `EvolutionOrchestrator::run` then changes the selected experiment's lifecycle to `EvaluationRejected` when this returns false, but it does not invalidate/recompute the previously selected winner. After the winner check, it can still call `controller->adopt(selected)`. This confirms the control-flow root cause, not just a missing test assertion.

Donor `record_evaluation` performs stronger input validation and recomputes the experiment outcome before staging. If history append fails, it leaves the staged evaluation Pending for replay and returns false. Donor `EvolutionOrchestrator::run` then explicitly checks that the selected winner lifecycle is still `CandidateEvaluated`; otherwise it returns before adoption.

The candidate/donor correction is therefore a paired source change: controller failure semantics plus orchestrator lifecycle gate. It is not proven by a passing test in this sprint. The existing candidate and donor orchestration test sources do not inject the selected winner's evaluation-history append failure and assert that the model remains unchanged. The six-suite contract report also records the missing dedicated failure-path assertion.

No runtime edit or test execution was performed. The donor implementation remains an unaccepted proposal and must not be copied/adopted without the required authority and full lifecycle/security/persistence review.
