# DF-02 Evolution Controller Canary/Rollback Transaction Adjudication — 2026-12-01

## Scope and evidence boundary

Audit-only semantic adjudication of current PR #203 source at pre-work HEAD 9cb86312e6288a6638f32b702855d1b67dfeb9ea. No runtime implementation, test, CMake, policy, baseline, donor, or protected review-state changes. Source content was fetched from the exact PR head; compared core source blobs were byte-identical between PR head and base branch. This report records findings and does not fix them or claim execution.

## Exact source identities

- evolution_controller.cpp: 01484ebf12fc3902bce749030a1f54610b26236a
- evolution_controller.hpp: e06441d23685093a3c533498a09adf3a8baf5914
- evolution_canary.cpp: b40c2eec58db1a3f7d3007781f0a5e6abe8c70a9
- evolution_canary.hpp: 46ca0938caf1b27b1ea804f1b5ea795683ab0ef0
- evolution.cpp: 3860a5a59495460c44e49b8539adff637d7ae65d
- evolution.hpp: 736876b339846e0ad4da62854a206712e79a201b
- evolution_adoption_journal.cpp: a9e141ac0b784466e86575eefdb3260b2e15dfc0
- evolution_adoption_journal.hpp: f902abfc65d705e15b6b9c8690f8e023f55afacc
- evolution_history.cpp: 4c023ab4a726efb07f563c2b5425b824e19aeee9
- evolution_history.hpp: 02efd6b4956393470902880c8a6ab73b3875c825
- evolution_rollback.cpp: b6d941d7388a95bf9fa0831cbf71ea39adafade1
- evolution_orchestrator.cpp: efd55281ba7d2edf95c6a9f6537ed2944022617e
- evolution_canary_controller_suite.cpp: 6acd8aedb7520aebe745b15a2a10c527262f28e0
- evolution_adoption_journal_suite.cpp: 24a1be9541cc038518065724aef1968efc4dc595
- evolution_brain_integration_suite.cpp: 3164cbc19bfb056cdccfdd58f0be047226d41a86
- evolution_opportunity_orchestration_suite.cpp: 4ef1dc80a85a8e9247c5816bdb73c6876d3a1b22
- core CMake: c51816888e1bddb7bc00c59e72529524e27a0717
- test CMake: dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3

## Semantic findings

### F01 — rollback result discarded; false lifecycle state possible (HIGH)
EvolutionController::observe_canary calls rollback(...) when the canary decision requests it, but discards the returned bool and returns the original CanaryDecision. EvolutionOrchestrator::run then sets lifecycle to RolledBack whenever canary.rollback is true. Therefore the orchestrator can report RolledBack without confirming that the state transition succeeded.

EvolutionModel::rollback(key) returns false if the key is absent or if the value is already at baseline. The controller treats either result as rollback failure before updating adoption journal/history. A canary decision and an actual rollback are distinct facts.

### F02 — rollback is a multi-store partial transaction (HIGH)
EvolutionController::rollback mutates the model first, then attempts adoption-journal rollback and history append, and returns their conjunction. If either record operation fails, the model may already be at baseline while journal/history remain inconsistent. The bool does not distinguish “model unchanged”, “model rolled back but journal failed”, or “model rolled back but history failed”.

Adoption compensation has similar gaps: after model adoption, journal commit failure triggers model_.rollback but ignores whether compensation succeeded; history append failure triggers model rollback and journal rollback without checking either result. Safety rejection also ignores journal/history append results. These are failure-path gaps, not proof that each failure has occurred in production.

### F03 — canary observations are controller-global, not experiment-scoped (HIGH)
The controller owns one EvolutionCanary canary_. adopt resets it and seeds one observation. observe_canary accepts arbitrary parameter and experiment IDs but does not bind those IDs to the canary state. Interleaved observations for different experiments/parameters can share count, delta sum and worst delta. The public API permits this interleaving even though the current orchestrator normally selects at most one winner per run. No per-experiment key or generation check is enforced at the controller boundary.

### F04 — finite deltas can overflow the aggregate (MEDIUM)
Individual baseline/candidate fitness values are checked finite, but repeated finite deltas accumulate in double delta_sum_ without overflow protection. evaluate later treats a non-finite mean as sufficient evidence to rollback. This fails toward rollback but loses a meaningful aggregate and does not distinguish arithmetic overflow from observed regression. No bound/count policy or regression test covers this path.

### F05 — rollback resets to original baseline, not prior adopted value (MEDIUM; contract decision required)
EvolutionModel::rollback sets current and previous values to StrategyParameter::baseline, not the immediately preceding adopted value. If sequential adoptions for a parameter are allowed, rollback of the latest experiment can erase earlier accepted adaptation. Whether this is intended “restore original baseline” or a defect requires an explicit lifecycle contract. Do not silently change it.

## Test and build-graph evidence

- evolution_canary_controller_suite.cpp exercises one successful adoption and a successful 3-observation rollback. It does not force journal/history failure, failed model rollback, already-at-baseline rollback, invalid canary inputs, numeric accumulation overflow, or interleaved experiment identities.
- evolution_adoption_journal_suite.cpp checks basic stage/commit/idempotent commit/rollback/idempotent rollback. It does not exercise controller multi-store atomicity or process restart; the journal shown here is in-memory.
- evolution_brain_integration_suite.cpp checks Brain-level adoption/canary/restart behavior, but does not assert durable controller journal/history identity or inject partial-write failure.
- evolution_opportunity_orchestration_suite.cpp asserts successful winner adoption and retained lifecycle, but no failed rollback path or independent observation isolation.
- core/cpp/CMakeLists.txt registers controller, canary, rollback, adoption journal and history TUs in jarvis_core. core/cpp/tests/CMakeLists.txt registers the four named suites as executable and CTest targets. This establishes declared reachability, not execution.
- Native Brain Build workflow #3023 for exact pre-work HEAD 9cb86312e6288a6638f32b702855d1b67dfeb9ea completed SUCCESS. Job steps: checkout, Configure, Build. No CTest step.

## Five bounded review passes

1. Correctness/semantics: traced canary decision → controller rollback → model mutation → journal/history → orchestrator lifecycle. Findings F01–F05 recorded.
2. Build/test/reproducibility: traced four relevant suites and CMake target/CTest registrations; exact-head Configure+Build succeeded, CTest not run.
3. Security/trust/persistence/failure: examined partial compensation, journal/history divergence, experiment identity binding and aggregate arithmetic. No fault injection or adversarial execution.
4. Cognition/JARVIS realism: safe adaptation requires knowing whether a change was actually reverted, preserving experiment identity and learning from trustworthy outcome evidence. Current bool-only partial-transaction path does not demonstrate this reliability.
5. Hostile review: challenged whether a canary rollback decision equals a completed rollback; it does not. No test result, independent verdict, owner authority or acceptance inferred.

## Disposition and next work

Cohort remains PARTIAL / NOT CLOSED. Source semantics and declared test reachability were inspected; runtime behavior remains unexecuted and findings are not fixed. No source or test edits; no donor/baseline selection, adoption, retirement, deletion, merge, rebase, retarget, gate acceptance or Stage A action.

Next bounded task: exact semantic disposition of all 19 evolution_controller.cpp blobs and 4 evolution_canary.cpp blobs, plus reverse consumers and per-variant test/build reachability; then inspect orchestrator/evaluation failure transitions as one end-to-end state machine.

## Candidate / donor / third-lineage reconciliation

The exact frozen candidate is the controller-global-canary implementation described above. The frozen donor controller blob `4e77ec2e5daa09a964132ca486b8c5ee1cebf2f5` and donor canary blob `8773507b4bc5842c60b78bcb384f09ea4c4caa2b` introduce an experiment-ID keyed canary map, preview without mutation, and a donor test with an interleaved `exp-other` observation. This is a material semantic improvement over the candidate's shared accumulator; it does not establish donor authority.

However, donor `EvolutionController::observe_canary` still calls `rollback(...)` and returns the original decision without exposing the rollback operation's result. The donor orchestrator still sets lifecycle `RolledBack` from `canary.rollback` alone. The false-lifecycle-reporting defect therefore persists in the donor lineage. The donor rollback path has stronger validation and attempts restoration when journal/history operations fail, but compensation is still multi-step and its complete crash/failure atomicity is unproven.

The e737 orchestrator blob `937306ae95bfa3584dd60c41847586a6abd2e087` retains the same repeated-canary-input loop. It invokes observe_canary three times with the exact same stored `baseline_fitness` and `candidate_fitness` pair. These are repeated historical trial values, not three independently collected observations from a live operating candidate. Thus the current orchestration path can satisfy the canary minimum-observation count without operational telemetry. The donor canary test improves state isolation but still uses synthetic fitness pairs; it does not turn the orchestrator into a live deployment canary.

Third-lineage e737 canary source blob is the donor blob above; its canary-controller test blob is `4b867af52e11a15e9d867a35cdefbf9c83333a2a` (6,133 bytes) and adds trusted evaluator fixture setup, per-experiment interleaving, preview and replay scenarios. This is source-level test-contract evidence only; no test executable was run here.

Exact references re-fetched: candidate frozen PR #192 `caf87986dfea7aca75728818651c8687e9f5faf0`; donor frozen PR #97 `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`; third-lineage e737 ref `e737cae7`. The prior three-lineage report inventories 19 controller blobs and 4 canary source blobs; this continuation materially adjudicates candidate/donor/e737 semantics but does not individually disposition all historical controller blobs.
