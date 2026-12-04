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

## Addendum — ten exact orchestrator source variants

The frozen ownership artifact identifies ten distinct `core/cpp/src/evolution_orchestrator.cpp` blobs. Each was fetched by a representative exact branch-tip commit and checked against the expected blob SHA.

| Source blob | Representative branch / tip | Source-level evaluation gate | Canary behavior |
|---|---|---|---|
| `94aeee47e934a1473d802409e8581049fbb45f8b` | `feat/evolution-adoption-journal` / `4bf2f2bf7d4759960c75e77f11d6e0dbe89452e9` | No controller evaluation-record step; evaluates and returns experiments without adoption/canary | No canary path |
| `efd55281ba7d2edf95c6a9f6537ed2944022617e` | `architecture/brain-foundation-planning20261103` / `030d03cd6460db1ffc563a4009270e0bfaf65d04` | Selects winner before recording; marks failed record rejected but does not re-check selected winner before adoption | Three repeated identical baseline/candidate fitness pairs |
| `78e0abfdf7afaa5892654a1d48f7742e1e908959` | `feat/evolution-statistical-evaluation` / `502565c0018b05bc3247585d7b42d1422b88e333` | Records first; winner selection filters to `CandidateEvaluated` | Three repeated identical pairs |
| `73c07694e0f2a0b023113cb1e53ad4a2563f95d0` | `fix/evolution-evaluation-lifecycle-20261029` / `9c6a80a230922f96ada7a4a78af5362d6f9f1cc0` | Selects then records; explicit selected-winner `CandidateEvaluated` guard | Three repeated identical pairs |
| `937306ae95bfa3584dd60c41847586a6abd2e087` | `feat/prediction-developmental-validation-20261030` / `1488bdd0fdf9cad1c97965bf54582d854afa1ba4` | Two orchestration code paths; both include selected-winner gate | Both paths repeat identical pairs three times |
| `a6ed61020b2354329bd84492b4dc71a9c20ab066` | `feat/evolution-statistical-gates` / `3723f0cef080ca7f88985c504f76b6f8facb9f25` | Records first; winner selection filters to `CandidateEvaluated` | Controller-provided observation budget, but every iteration still receives the same fitness pair |
| `b36cd71c75df0616ea2260853e3f54c77d018baa` | `fix/evolution-lifecycle-review-20261029` / `e78a2b28b566bd75af9420c0251cf7ba6297e18c` | Two orchestration code paths; both gate the winner; one also requires valid evaluation evidence | Both paths repeat identical pairs three times |
| `c0f4a3f7b69bfaf365c6a23b91787b8fa63acd81` | `feat/dlt-002-adaptive-trial` / `06aee3174ba850ed8142ca95f54a840ad565cc93` | Explicit selected-winner gate | Three repeated identical pairs |
| `cc16288dccf4a42fdea01a7073470ba447a2fdbd` | `fix/evolution-trustworthy-lifecycle-20261029` / `b95203efc771ab3dcffd6db75c922c2eff70de87` | Explicit selected-winner gate | Three repeated identical pairs; adds a `require_isolation` trial-config check |
| `c913ff0f42fc4647605376579b3f343b5c12c387` | `ci/priority-one-provenance-validation-20261031` / `004e8753d01c9b18bb243b257591657f9b19d7db` | Explicit selected-winner gate | Three repeated identical pairs |

### Variant conclusions

1. The current frozen candidate `efd55281...` is the only one of the nine controller-based variants that records evaluation after selecting a winner without then filtering or re-checking the selected winner's lifecycle. This is a concrete regression relative to multiple historical alternatives; branch frequency does not confer authority.
2. Eight of the ten source blobs have a source-level durable-evaluation gate (either filter-before-selection or explicit winner guard). The oldest `94aeee47...` version predates that controller-recording flow entirely.
3. All nine controller/canary variants feed the canary controller repeated copies of the same offline baseline/candidate fitness values. The one dynamic-budget variant changes the number of observations, not the source or independence of the observations. These loops do not establish three independent post-adoption operational measurements.
4. Across the inspected orchestrator variants, the lifecycle is still set to `RolledBack` from the returned `CanaryDecision.rollback` flag. No variant inspected here captures an explicit successful rollback transaction result. The 2026-12-01 controller transaction report separately establishes that the controller can discard the rollback bool and that model/journal/history compensation can partially fail.
5. The `require_isolation` flag in one variant is configuration-level gating. It is not, by itself, proof that the evaluator is independently authenticated or that an OS isolation boundary is effective; see the runner trust report and security issue #206.

This is source-variant adjudication, not runtime verification. Historical branches and variants are provenance only. No source was selected, copied, merged, adopted, retired or deleted. No test was executed.

## Addendum — Brain persistence boundary and lifecycle authority — 2026-12-04

### Exact source identities

Frozen donor PR #97:
- `core/cpp/src/evolution_orchestrator.cpp`: `c913ff0f42fc4647605376579b3f343b5c12c387`.
- `core/cpp/include/jarvis/core/evolution_orchestrator.hpp`: `05e5ca1578dc5b1635619aa61dc2da0459ef7708`.
- `core/cpp/src/evolution_controller.cpp`: `4e77ec2e5daa09a964132ca486b8c5ee1cebf2f5`.
- `core/cpp/include/jarvis/core/evolution_controller.hpp`: `c1af30f84f03d87d151fe3c5fbfd89ef39fbe34e`.
- `core/cpp/src/evolution_history.cpp`: `e394042ba7fc6db85e4663722f735918aa1ce7fb`.
- `core/cpp/src/evolution_adoption_journal.cpp`: `d8df30a2902d3dac734fb1a571cbbecdd881b76f`.
- `core/cpp/src/brain.cpp`: `dec9e5442b3ca4b81a7879855c6146b2619934cc`.
- `core/cpp/src/brain_restored_api.cpp`: `7155d4d9c8eef527836fb79bf901aa32ddbae38b`.
- `core/cpp/src/memory.cpp`: `ab42bba1d32d6f48d091787491c72294a4a55bb5`.
- `core/cpp/CMakeLists.txt`: `bc264ce7b4ae489404ca03ea6d9676d0330a6a56`.
- `core/cpp/tests/evolution_opportunity_orchestration_suite.cpp`: `24d6dd905cb537cc6c14e329db6a7d52d49c97b8`.

Current PR #203 candidate at exact HEAD `a3757bf1ebab07aeeac583a1e6fc5b98b06e749e`:
- `core/cpp/src/brain.cpp`: `e9f3758fcc9c0e89b7280ce376db9033d547682d`.
- `core/cpp/src/brain_restored_api.cpp`: `618deb6976eed951eae02b7f0da741e6d730bb0c`.
- `core/cpp/CMakeLists.txt`: `c51816888e1bddb7bc00c59e72529524e27a0717`.
- The current candidate CMake compiles `evolution_orchestrator.cpp` and `evolution_controller.cpp`, but does not list `brain_restored_api.cpp`. The current candidate Brain source contains no `EvolutionOrchestrator` call.

### F-ORCH-PERSIST-01 — standalone orchestrator bypasses Brain's durable event boundary (HIGH integration blocker)

The donor orchestrator's public `run` signature accepts an `EvolutionHistory const&` and optional `EvolutionController*`. It has no `Brain`, `Memory`, durable event sink, persistence callback, or transaction coordinator dependency. Its control flow directly invokes:
- `controller->record_evaluation(experiment)`;
- `controller->adopt(selected)`;
- `controller->observe_canary(...)`.

The donor controller in turn mutates the controller-local adoption journal, model and `EvolutionHistory`. Exact donor `EvolutionHistory` stores records in an in-memory vector guarded by a mutex; exact donor `EvolutionAdoptionJournal` stores records in an in-memory unordered_map. Neither class owns or writes the Brain event journal.

The donor Brain has separate persistence-aware entry points in `brain_restored_api.cpp`:
- `record_evolution_evaluation` appends an `evolution_evaluated` event to `Memory`, then calls `record_evaluation_for_brain`;
- `adopt_evolution_experiment` validates, mutates via `adopt_for_brain`, appends `evolution_adopt`, and attempts compensation if event append fails;
- `observe_evolution_canary` appends each canary observation, updates controller canary state, appends an `evolution_rollback` event when required, then applies rollback through the Brain controller path.

The donor CMake explicitly compiles `brain_restored_api.cpp`. The donor orchestrator does not call these Brain APIs and has no adapter for them. The donor orchestration test constructs `EvolutionModel`, `EvolutionHistory`, `EvolutionController`, and `EvolutionOrchestrator` directly; it asserts in-memory history/journal state and never constructs a Brain or inspects a durable event log.

**Disposition:** a direct call to the standalone orchestrator cannot, by its declared API, use the Brain's event persistence path. Its successful standalone adoption demonstrates model/controller mutation and in-memory records, not durable Brain replay. This does not prove an external application cannot separately persist equivalent events; no such adapter or production call site was identified in the inspected donor path. Wiring the orchestrator into Brain without first designing this boundary would be incomplete and risks restart divergence.

### F-ORCH-LIFECYCLE-01 — lifecycle state is split across non-equivalent authorities (MEDIUM/HIGH contract gap)

Three distinct representations exist:
1. `EvolutionLifecycleState` in the orchestrator: `Scheduled`, `CandidateEvaluated`, `SafetyRejected`, `Canarying`, `Retained`, `Adopted`, `RolledBack`, `Superseded`, `EvaluationRejected`.
2. `AdoptionState` in the journal: `Pending`, `Adopted`, `Rejected`, `RolledBack`.
3. `EvolutionRecordAction` in history: `Evaluated`, `Adopted`, `Rejected`, `RolledBack`.

The orchestrator's lifecycle vector is returned as a value; neither controller nor Brain owns or persists it. In particular, the orchestrator may report `Retained` after canary evidence is sufficient while the journal remains `Adopted` and history contains only `Adopted`. `Canarying`, `Superseded`, and the precise transition reason are not first-class durable lifecycle records. The Brain event journal records evaluations, adoptions, canary observations and rollbacks, but not a canonical orchestrator lifecycle transition stream.

This may be an intentional projection rather than an implementation defect, but no explicit mapping, authoritative state owner, transition invariants, or replay contract was found. The same experiment can therefore have a transient orchestrator status and a different persisted journal/history status without a defined reconciliation rule.

**Disposition:** define one authoritative lifecycle contract and deterministic projection/replay mapping before integrating the orchestrator. Do not simply add the missing call or duplicate the three state models.

### Supporting persistence evidence and limits

- Donor `Memory::append` serializes events to its configured binary journal and reloads them in sequence order. `Memory::persist` flushes bytes and rolls back file size on a failed write. This is the Brain's durable event path; it is separate from the in-memory controller journal/history.
- The inspected binary event writer stores event fields but does not itself provide a cryptographic event MAC/checksum. This audit does not claim tamper-evident journal integrity; that remains a separate security/persistence question.
- Donor `brain.cpp` replay handlers reconstruct controller evaluation/canary/adoption/rollback state from events. This is the mechanism the standalone orchestrator currently bypasses.
- Current PR #203 candidate source remains the earlier Brain API shape; current CMake does not compile donor `brain_restored_api.cpp`. Donor-only persistence APIs are not current candidate capabilities and are not accepted implementation authority.

### Five bounded review passes

1. **API ownership:** exact orchestrator/controller/Brain declarations and call sites compared; no Brain invocation of orchestrator found.
2. **Durability:** direct controller state containers distinguished from the Memory event journal; Brain persistence wrappers and CMake registration inspected.
3. **Lifecycle semantics:** all three enums and the direct orchestrator test's `Retained` versus journal `Adopted` assertion compared; no canonical mapping found.
4. **Replay/restart:** donor Brain event replay path inspected; standalone orchestration test has no Brain restart/replay assertion.
5. **Scope and claim review:** current candidate and donor exact refs separated; no runtime test, fault injection, donor selection, source edit or integration claim made.

### Updated disposition

- F-ORCH-BRAIN-01: PARTIAL / NOT CLOSED.
- F-ORCH-BRAIN-02: PARTIAL / NOT CLOSED.
- F-ORCH-PERSIST-01: PARTIAL / NOT CLOSED; durable Brain event path is bypassed by the standalone orchestrator API.
- F-ORCH-LIFECYCLE-01: PARTIAL / NOT CLOSED; authoritative lifecycle owner/mapping is unspecified.
- Candidate durable-evaluation failure remains source-confirmed.
- Donor persistence wrappers are evidence of a separate path, not accepted authority or proof that donor orchestration is integrated.
- No source/runtime/test/CMake changes; no test executed; no baseline/donor selected; no gate or review-state change.

## Addendum — current candidate Brain adoption bypass and replay identity loss — 2026-12-04

### Exact current-candidate evidence

At PR #203 HEAD `a3757bf1ebab07aeeac583a1e6fc5b98b06e749e`:
- Brain source `e9f3758fcc9c0e89b7280ce376db9033d547682d`.
- Controller source `01484ebf12fc3902bce749030a1f54610b26236a`.
- Brain integration test `3164cbc19bfb056cdccfdd58f0be047226d41a86`.
- Orchestrator source `efd55281ba7d2edf95c6a9f6537ed2944022617e`.

### F-ORCH-BRAIN-03 — current candidate Brain API bypasses durable evaluation before adoption (HIGH)

The current candidate `Brain::adopt_evolution_experiment` calls `evolution_controller_.adopt(experiment)` directly. It does not call `record_evaluation` first and does not require a matching `Evaluated` history record.

The exact candidate controller `EvolutionController::adopt` checks `candidate_executed`, stages the journal, applies `EvolutionSafetyGate::approve`, mutates the model, commits the adoption journal, and appends an `Adopted` history record. It does not require a prior durable evaluation record. `record_evaluation` exists as a separate API and is not enforced by `adopt`.

The exact candidate Brain integration test constructs an `EvolutionExperiment` with `Improved` outcome and `candidate_executed=true`, then directly asserts `brain.adopt_evolution_experiment(experiment)`. It does not first call an evaluation-recording API. This is a test-source contract, not a test execution claim.

This is distinct from the orchestrator's selected-winner gate. Even if the candidate orchestrator is never invoked, the current Brain public API exposes a direct adoption path that bypasses the durable-evaluation precondition. The orchestrator's own durable gate therefore does not protect all Brain adoption entry points.

### F-ORCH-BRAIN-04 — candidate adoption event omits experiment identity/evaluation provenance (HIGH replay gap)

After the direct controller adoption, the candidate Brain writes an `evolution_adopt` event containing only the parameter key, proposal current/proposed values, expected gain and proposal confidence. It omits experiment ID, evaluated outcome, baseline/candidate measurements, minimum improvement and isolation evidence.

The candidate Brain replay handler for `evolution_adopt` reconstructs a bare `EvolutionProposal`, calls `evolution_.adopt(proposal)` directly, and appends a synthetic history record using the literal fallback ID `replayed` when no experiment ID is present. It does not reconstruct the controller adoption journal or verify a corresponding evaluation event. The candidate `evolution_evaluated` replay handler only appends an `Evaluated` history record; it does not rebuild the controller journal.

Therefore the current candidate Brain path's event replay is not a faithful reconstruction of the controller's experiment identity and durable-evaluation authority state. The Brain model may replay an adoption while the controller-local journal has no corresponding experiment record. This is a source-confirmed replay-contract gap; no restart fault injection or runtime test was executed here.

### Relationship to donor APIs

The frozen donor adds Brain persistence APIs that include experiment identity and evaluation fields, and the donor controller's `validate_adoption_for_brain` checks matching evaluation history and journal fields before adoption. That is a stronger source-level contract than the current candidate. However, donor's standalone orchestrator still calls the controller directly and does not route through those Brain APIs (F-ORCH-PERSIST-01). Donor is not selected or accepted, and its separate persistence API is not evidence that the orchestrator is integrated.

### Required Builder follow-up

Before any runtime integration decision:
1. Inventory every public Brain/controller adoption entry point and make the durable-evaluation invariant universal, not dependent on callers remembering a separate method.
2. Specify the canonical event payload for evaluation/adoption/rollback, including experiment ID, parameter identity, outcome, baseline/candidate evidence, policy/version, evaluator identity/attestation reference and transition sequence.
3. Define replay behavior that reconstructs controller journal/history and validates the event chain rather than replaying a bare proposal.
4. Add targeted tests: direct adoption without evaluation must fail; event-write failure must compensate and report compensation failure; restart must restore the same experiment ID and controller state; mismatched/tampered evaluation payload must fail closed.
5. Keep all changes within explicit implementation authority; this audit has not modified source or tests.

These findings are now recorded as separate from the orchestrator candidate failure gate and donor persistence-boundary gap.

## Addendum — candidate mutation-before-persistence and rollback replay divergence — 2026-12-04

### Exact source refs
- Current PR #203 candidate Brain source at pre-addendum HEAD `1f43bdcc5fca7f79059de53c6ccd541b38d3a04d`: blob `e9f3758fcc9c0e89b7280ce376db9033d547682d`.
- Current candidate controller source: `01484ebf12fc3902bce749030a1f54610b26236a`.
- Frozen donor Brain persistence API: `7155d4d9c8eef527836fb79bf901aa32ddbae38b`.
- Frozen donor controller source: `4e77ec2e5daa09a964132ca486b8c5ee1cebf2f5`.
- Candidate Brain integration test: `3164cbc19bfb056cdccfdd58f0be047226d41a86`.

### F-ORCH-BRAIN-05 — candidate mutates before event persistence and compensation is incomplete (HIGH)

Three current candidate Brain paths have the same ordering hazard:

1. `adopt_evolution_experiment` first calls `evolution_controller_.adopt(experiment)`, which mutates the model and commits the controller-local adoption journal/history. Only afterward does it append `evolution_adopt` to Memory. If the event append fails, it calls `evolution_.rollback(key)` directly and returns false. It does not call a controller compensation operation or restore the adoption journal/history. The model can therefore be restored while controller-local state remains Adopted.
2. `rollback_evolution` first calls `evolution_.rollback(key)`, then appends `evolution_rollback`. If the append fails, the method returns false after the model has already changed; there is no restoration in this branch.
3. `observe_evolution_canary` calls candidate `EvolutionController::observe_canary` first. That controller invokes `rollback(...)` when the decision requires rollback and discards the rollback bool. The Brain only appends `evolution_rollback` after the controller call returns. If event persistence fails, the in-memory model/journal may already be rolled back but no rollback event is durable.

The candidate replay handler later reconstructs `evolution_adopt` and `evolution_rollback` by mutating the model and appending history directly. It does not reconstruct the controller adoption journal. Consequently, after a failed event write and process restart, the replayed state can differ from the pre-restart model/controller state; the candidate replay contract cannot reconcile the journal/history/model disagreement.

This is a source-level ordering and compensation defect. No event-write failure was injected and no restart behavior was executed in this audit.

### Donor comparison — improved ordering, residual transaction boundary

The donor Brain persistence API changes rollback ordering:
- persists the canary observation before mutating canary state;
- persists the rollback event before calling `rollback_for_brain`;
- returns explicit `rollback_not_persisted` or `rollback_failed` reasons rather than reporting a completed rollback merely because the canary decision requested one.

Donor manual rollback likewise appends its event before applying controller/model rollback. This is materially safer ordering than the candidate.

Donor adoption still mutates through `adopt_for_brain` before appending the adoption event, then calls `compensate_adoption_for_brain` if the event append fails. The compensation result is ignored by the Brain wrapper. The controller compensation itself restores the model and then restores the journal to Pending; if the first step succeeds and the second fails, or if compensation cannot restore the model, the wrapper does not surface a structured partial-transaction state. Donor adoption is therefore improved but not proven atomic.

Donor replay can use experiment ID and event evidence fields to rebuild controller state; the current candidate's bare-proposal event cannot.

### Required failure-injection contract

The source findings require tests that independently force:
- adoption-event append failure after controller/model mutation;
- model restoration failure during adoption compensation;
- journal restoration failure after model restoration;
- rollback-event append failure before/after the canary decision;
- rollback model mutation failure and journal/history append failure;
- restart after each partial state, asserting model, journal, history and event log converge to one defined state.

A boolean return alone is insufficient to represent all partial outcomes. A future transaction API needs explicit committed/compensated/compensation-failed/replay-required results and an authoritative event ordering contract.

No implementation authority is inferred. No source or test file was changed.

## Addendum — test-contract coverage and CI execution boundary — 2026-12-04

### Candidate test contract

Frozen candidate Brain integration suite `3164cbc19bfb056cdccfdd58f0be047226d41a86` (46 lines):
- registers an evolution parameter and observes fitness;
- constructs an `Improved`, `candidate_executed=true` experiment;
- calls `adopt_evolution_experiment` directly without a preceding `record_evaluation` call;
- asserts adoption succeeds;
- sends three canary observations and asserts rollback decision;
- restarts Brain and asserts parameter returns to baseline.

This test contract reproduces the public direct-adoption bypass (F-ORCH-BRAIN-03) at source level. It does not assert experiment-ID/controller-journal restoration or inject Memory append failures.

### Donor test contract

Frozen donor Brain integration suite `59d7dd68c42eea18d488d8e5e6aa9f7a9a327ded` (298 lines) adds:
- explicit `record_evolution_evaluation` before adoption;
- missing/equal/subthreshold/mismatched evaluation rejection;
- fail-closed legacy direct proposal adoption;
- evaluation/adoption/canary/rollback replay scenarios;
- restart persistence and experiment identity assertions.

Donor persistence suite `98e6598f60912714234f2dfabfbe52fa5eb77044` (209 lines) verifies experience, prediction, evolution fitness, evaluation/adoption and learning persistence through a fresh Brain instance.

Donor orchestrator suite `24d6dd905cb537cc6c14e329db6a7d52d49c97b8` constructs the orchestrator/controller/history/model directly with simulated evaluators and checks the returned lifecycle and in-memory journal/history. It does not instantiate Brain, assert durable event persistence, or test restart of orchestrated adoption.

Donor adoption-journal suite `fc8ae17bb837831fef7bf69873ec0e5243e2bc22` checks journal transition and compensation helpers, but its controller/model/journal objects are in-process fixtures. It does not inject filesystem Memory event append failure or prove end-to-end Brain/controller/model atomicity.

### Missing failure-injection coverage

No inspected candidate or donor suite injects:
- Memory event append failure after candidate controller adoption;
- controller journal/history compensation failure after a Brain event write failure;
- candidate rollback mutation followed by rollback-event write failure;
- orchestrator durable-evaluation failure for the selected winner and no-model-mutation assertion;
- orchestrator restart/replay through Brain's durable event API;
- replay after a partial model/journal/history transaction.

The donor happy-path restart tests are valuable but do not replace those failure-path contracts.

### CI boundary

- Exact candidate source/build baseline is Native Brain Build run #3039 on `98f22969a7b48e5f3b2aa7bb95a28487a5acc872`, SUCCESS. The verified job steps were setup, checkout, Configure and Build only. No CTest, sanitizer, static analysis or fault-injection step ran.
- The exact frozen donor commit `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25` returned no associated pull_request workflow runs in the connector query. This does not establish that no CI ever ran elsewhere; no exact-commit execution evidence was available from that query.
- The current PR #203 changes since #3039 are documentation-only, so the #3039 build is still the latest relevant source-build evidence. It is not behavioral verification.

**Disposition:** test contracts are source-inspected and CMake-registered; no current-head CTest or failure-injection run is claimed. The exact behavior gaps remain PARTIAL / OPEN.

## Addendum — proposal-only adoption and experiment-unbound rollback APIs — 2026-12-04

### F-ORCH-BRAIN-06 — candidate retains proposal-only direct adoption (HIGH authority gap)

Current candidate Brain header `8268ef84e0b361ead536724ba7761904b30ee58f` publicly declares `adopt_evolution(const EvolutionProposal&)`. Its implementation in Brain source `e9f3758fcc9c0e89b7280ce376db9033d547682d` directly calls `evolution_.adopt(proposal)`, then appends an `evolution_adopt` event containing only proposal values. This path does not require a completed candidate-vs-baseline experiment, candidate execution attestation, experiment ID, durable `Evaluated` record, or controller adoption-journal entry.

The underlying `EvolutionModel::adopt` checks its own proposal eligibility from accumulated parameter statistics, so this is not an assertion that it accepts every arbitrary value. The defect is that model-level eligibility is not experiment-bound evaluation authority and the resulting mutation has no experiment identity/provenance.

The frozen donor Brain API explicitly changes `adopt_evolution` to return false and directs callers to `record_evolution_evaluation` followed by `adopt_evolution_experiment`. The donor integration suite asserts the legacy proposal-only method fails closed. This is a material candidate/donor safety-contract divergence; donor remains unselected.

### F-ORCH-BRAIN-07 — candidate rollback is parameter-keyed, not experiment-bound

Current candidate Brain declares `rollback_evolution(const std::string& key)`. It mutates `EvolutionModel::rollback(key)` and persists an `evolution_rollback` event containing only the parameter key. The candidate replay handler applies `evolution_.rollback(key)` for any such event. It cannot identify which adoption is being reversed, distinguish an old rollback from a newer adoption, or require that the referenced experiment is the currently adopted owner.

The candidate model's rollback resets the parameter to its original baseline. If sequential adoptions are possible, a key-only rollback can erase earlier accepted changes; the existing controller report records this as a contract decision requiring explicit semantics.

The frozen donor implementation improves the API path by looking up the adopted experiment ID for the parameter and including it in the rollback event when available. Its replay handler fails closed for an unversioned legacy rollback rather than applying it to whichever value currently exists. Donor integration tests explicitly inject an unversioned legacy rollback event after an experiment-bound adoption and assert that the newer adoption is preserved. This is a test-source contract, not an execution claim.

The donor fallback path when no experiment ID exists still needs a clearly specified legacy policy; the current donor test covers the protected replay case but does not settle every possible unowned parameter rollback scenario.

### Required contract

- Disable or fail-close candidate proposal-only adoption unless an experiment-bound durable evaluation is supplied.
- Require rollback to reference a specific adopted experiment and validate the parameter/experiment relation before mutation.
- Specify whether rollback means restore original baseline or restore the immediately preceding accepted value; encode the decision in the lifecycle contract.
- Ensure the event payload, controller journal, history and Brain replay all preserve the same experiment identity and transition order.

No code/test changes or execution were performed.

## Addendum — candidate prediction-feedback loop performs unexperimented automatic adoption — 2026-12-04

### Exact source and test identities
Current PR #203 candidate at the audited source snapshot:
- `core/cpp/include/jarvis/core/brain.hpp`: `8268ef84e0b361ead536724ba7761904b30ee58f`.
- `core/cpp/src/learning_loop.cpp`: `bc9a6aaca38d060667bcdf82f2b1a1f72c5936ba`.
- `core/cpp/tests/learning_adaptation_phase8_suite.cpp`: `79cb7b8146686b35273628de213d33edd4328cff`.

Frozen donor:
- `core/cpp/src/brain_restored_api.cpp`: `7155d4d9c8eef527836fb79bf901aa32ddbae38b`.
- `core/cpp/src/brain.cpp`: `dec9e5442b3ca4b81a7879855c6146b2619934cc`.

### F-ORCH-BRAIN-08 — prediction-feedback learning loop directly adopts without candidate experiment (HIGH)

The current candidate's inline `Brain::learn_from_prediction` performs this sequence:
1. Appends a `prediction_outcome` event and marks the prediction resolved.
2. Appends an `evolution_fitness` event.
3. Calls `LearningLoop::process(..., adaptation_, evolution_)`.
4. The candidate `LearningLoop::process` updates adaptation and evolution fitness, generates proposals, then directly calls `evolution.adopt(proposal)` when proposal confidence is at least 0.75 and expected gain is positive.
5. Only after the model has already mutated does Brain attempt to append a bare `evolution_adopt` event. If that event append fails, this path does not restore the model.

This path does not call `EvolutionOrchestrator`, `EvolutionExperimentCoordinator`, `EvolutionExperimentRunner`, `EvolutionController::record_evaluation`, the adoption journal, or an experiment-bound Brain adoption API. The adoption decision is based on accumulated prediction/fitness statistics and proposal thresholds; it does not first execute and compare a candidate against a baseline in an isolated experiment. It is therefore a separate automatic-adoption route that bypasses the experiment lifecycle and controller trust/persistence gates.

The candidate `learning_adaptation_phase8_suite` repeatedly feeds prediction outcomes and fitness into this API and asserts that the evolution parameter value rises above its initial baseline and survives restart. This demonstrates that the test contract expects this automatic model mutation. It does not establish candidate-vs-baseline experiment evidence or controller/journal lifecycle.

### Donor behavior

The frozen donor replaces this automatic adoption behavior in `Brain::learn_from_prediction`: it persists/replays prediction outcome, consolidates experience, persists/replays evolution fitness, and returns `evolution_.propose()` results to the caller. It does not call `evolution_.adopt` in that method. This is safer with respect to experiment authority but leaves proposal-to-experiment evaluation/adoption as an external responsibility; no integrated Brain-owned orchestrator caller was found.

### Consequences

- Candidate Brain has at least three distinct direct evolution mutation surfaces: proposal-only `adopt_evolution`, experiment-shaped `adopt_evolution_experiment` without required prior durable evaluation, and prediction-feedback `LearningLoop` automatic adoption.
- These routes bypass or incompletely use the orchestrator/controller lifecycle and can create model state without a corresponding experiment-bound journal record.
- Candidate event persistence occurs after automatic mutation, and the event lacks experiment identity/evaluation provenance. A failed append leaves the live model changed without a durable adoption event.
- Donor removes this automatic adoption behavior but does not complete the missing proposal-to-experiment-to-adoption integration.

### Required Builder follow-up

Inventory and classify every direct model mutation route. A single authoritative policy must decide which route may propose, evaluate, adopt and rollback. Prediction-feedback may update fitness/proposals, but must not silently bypass experiment evaluation unless a separately approved learning contract explicitly authorizes and tests that behavior. All mutations must use the same durable event/transaction and replay contract.

No source/test change or execution was performed.

## Addendum — donor replay reconstructs isolation attestation from a serialized Boolean — 2026-12-04

### Exact evidence
- Donor experiment header: `551d0d41b19abbeca425d102ec4c61984dfac0b6`.
- Donor experiment runner: `0545662ea0ef865feb0527207fc4c32ecb50566e`.
- Donor Brain replay source: `dec9e5442b3ca4b81a7879855c6146b2619934cc`.
- Donor Memory source: `ab42bba1d32d6f48d091787491c72294a4a55bb5`.
- Donor Brain persistence API: `7155d4d9c8eef527836fb79bf901aa32ddbae38b`.

### F-ORCH-REPLAY-02 — replay regenerates private isolation attestation from persisted `isolated` bit (HIGH trust/replay gap)

The live donor runner's `run_isolated_command` sets `isolated=true` and calls the private `attest_isolated_result()` only after the process backend reports started, isolated, completed, successful exit, valid finite numeric output and successful experiment evaluation. The private attestation is a snapshot of the experiment fields; it is not a cryptographic signature or evaluator identity.

The donor Brain persists the public `isolated` Boolean in the `evolution_evaluated` event. On restart, `Brain::replay` reconstructs an `EvolutionExperiment`, sets `candidate_executed=true`, reads the persisted Boolean, and—if it is true—calls the private `attest_isolated_result()` again. The replayed object therefore receives a fresh private attestation from the serialized flag and replayed field values, not from a durable evaluator receipt, trusted evaluator registry proof, signed digest or independent revalidation.

The donor Memory writer serializes event fields to its binary journal and flushes them, but the inspected event format has no cryptographic MAC/checksum or authenticated evaluator evidence. The existing runner report separately establishes that donor command evaluation accepts a numeric stdout value and does not authenticate the measurement procedure. Together these facts mean the persisted `isolated=true` bit is not durable proof that the recorded evaluator actually ran under the expected authority. If the local event journal can be modified, replay can reconstruct a trusted-looking in-memory snapshot from modified fields and a Boolean flag.

This is a source-level trust-boundary finding, not an exploit demonstration. No journal tampering or replay fault injection was performed. It is related to, but not identical with, alternate-branch issue #207: #207 concerns a different attested-evidence-digest lineage where private attestation is not reconstructed; this frozen donor lineage reconstructs it from a Boolean.

### Required direction

Persist a verifiable evaluator receipt bound to experiment ID, parameter/proposal, baseline/candidate measurements, procedure identity, executable/artifact digest, arguments, trial identity, policy version and event sequence. On replay, verify the receipt using a provisioned trust root and revocation/rotation policy, or re-run an authoritative evaluator where safe. A stored Boolean must never recreate trust by itself. Keep fail-closed behavior when evidence cannot be verified.

No source or test changes were made; no exploit, runtime or fault-injection test was executed.

## Classification note — direct learning updates versus experiment adoption

F-ORCH-BRAIN-08 identifies a parallel candidate mutation path, but it does not assume that every experience-driven parameter update must be a candidate-versus-baseline experiment. A bounded online learning update may be a legitimate separate mechanism if the accepted architecture explicitly defines its authority, evidence, safety limits, persistence semantics and rollback behavior.

The concrete unresolved issue is that the candidate path mutates the same `EvolutionModel` parameters and emits the same `evolution_adopt` event family used by experiment adoption, while bypassing the orchestrator, controller journal, experiment identity and experiment-specific durable evaluation. No separate lifecycle/event type or documented authority contract was found in the inspected source slice. The donor changes this behavior to proposal-only, but that change is not itself accepted architecture.

Therefore F-ORCH-BRAIN-08 is classified as a **HIGH-impact parallel mutation-authority and persistence-contract gap**, not a conclusion that direct learning updates are categorically forbidden. The Director/accepted architecture must decide whether this is a separate learning-update path or whether all such mutations must enter the experiment lifecycle. Builder must not silently choose either contract.

## Addendum — artifact-wide Brain mutation-entry-point lineage scan — 2026-12-04

The previously downloaded ownership artifact was re-hash-checked locally:
- Artifact #14956148301, workflow #45470173876.
- ZIP SHA-256: `9902957475c76f4840d1d280c7d4f50537941e9445810afb805132374a328f38` (matches the recorded digest).
- `consumer_blob_sources.jsonl`: 1,227 exact blob records.

A bounded lexical scan across those blob contents found the following source-path variant counts. These are blob/tip inventory statistics and literal symbol matches, not compiler call edges or a semantic verdict for every historical variant.

| Path | Distinct blobs | Artifact tip-count total | Relevant literal matches |
|---|---:|---:|---|
| `core/cpp/src/brain.cpp` | 34 | 211 | 48 `evolution_model_adopt` matches; 8 each `adopt_evolution` and `rollback_evolution` matches; 4 `adopt_evolution_experiment` matches |
| `core/cpp/include/jarvis/core/brain.hpp` | 21 | 212 | 21 `adopt_evolution`; 15 `adopt_evolution_experiment`; 21 `rollback_evolution`; 10 `record_evolution_evaluation` |
| `core/cpp/src/brain_restored_api.cpp` | 20 | 116 | 20 `adopt_evolution`; 38 `adopt_evolution_experiment`; 37 `record_evolution_evaluation`; 20 `rollback_evolution` |
| `core/cpp/src/evolution_orchestrator.cpp` | 10 | 195 | 32 orchestrator/run-related matches; 11 controller-adopt lexical matches |
| `core/cpp/include/jarvis/core/evolution_orchestrator.hpp` | 6 | 195 | 12 orchestrator/type/run-related matches |
| `core/cpp/src/learning_loop.cpp` | 1 | 212 | 1 direct `evolution.adopt` match |

Exact candidate source blobs `e9f3758...` (Brain.cpp) and `8268ef84...` (Brain.hpp) each appear in 100 artifact tips. Frozen donor Brain.cpp `dec9e544...` appears in 8 tips; donor Brain.hpp `671186f4...` in 51; donor restored API `7155d4d9...` in 9. This supports the exact candidate/donor distinction already recorded; tip frequency is not authority or acceptance.

The lexical scan reinforces that evolution mutation behavior is distributed across multiple Brain source/header lineages and a separate LearningLoop implementation. It does not prove all 48 source matches are executed call edges, nor that each historical variant has identical semantics. The exact candidate and donor source paths above were separately fetched and semantically inspected. No additional production consumer or new authority was inferred from raw match counts.
