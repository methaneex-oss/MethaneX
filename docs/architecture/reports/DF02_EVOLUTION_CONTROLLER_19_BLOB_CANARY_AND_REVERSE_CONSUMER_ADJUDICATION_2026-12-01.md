# DF-02 Evolution Controller 19-Blob, Canary Contract and Reverse-Consumer Adjudication — 2026-12-01

## Scope and evidence boundary

This is an additive Option A source-lineage and semantic audit. It covers every exact blob inventoried for `core/cpp/src/evolution_controller.cpp` (19 distinct blobs), the four `evolution_canary.hpp` variants, all three `evolution_canary.cpp` variants, five controller-header variants, ten orchestrator variants, the candidate/donor experiment-coordinator implementations, and reverse-consumer text evidence.

No runtime, source, test, or CMake implementation was changed. No donor or baseline was selected. No adoption, retirement, deletion, merge, rebase, retarget, gate acceptance, Foundation acceptance, Stage A action, or review-state change was performed.

The all-ref ownership artifact was downloaded from workflow run `45470173876`, artifact `14956148301`. Its local SHA-256 was recomputed as `9902957475c76f4840d1d280c7d4f50537941e9445810afb805132374a328f38`, matching the previously recorded artifact digest. The artifact records 798 path/blob ownership records, 159 donor paths, exact blob SHAs, branch names and tip SHAs. The following tables use its 2026-11-30 snapshot. Branch-tip counts are snapshot ownership associations, not proof of present-day branch currency or source authority.

## Exact controller source inventory: all 19 blobs

Each blob was fetched by a representative exact tip SHA and inspected for evaluation recording, replay, adoption validation, rollback validation, and canary transitions. The 19 rows are distinct file contents, not 19 independent implementations with equal maturity.

| Controller blob SHA | Representative branch | Tip associations | Semantic disposition |
|---|---|---:|---|
| `01484ebf12fc3902bce749030a1f54610b26236a` | `architecture/brain-foundation-planning-20261103` | 51 | Frozen candidate. Minimal evaluation staging/history append; no evaluation-field validation or replay APIs; one controller-global canary; rollback result discarded by canary path. |
| `04a9659c3622e7138454b7121eab3acb769af29b` | `fix/evolution-trustworthy-lifecycle-20261029` | 1 | Adds finite/range checks, evaluator recomputation, isolation attestation, Brain-specific APIs and per-experiment canary map. Same-ID re-record is content-blind; replay-adoption directly stages/commits without matching Evaluated history; stale rollback remains possible. |
| `066cdbd6c91724204d2d4b34c87686ad2e48821c` | `fix/evolution-evaluation-lifecycle-ci-20261029` | 2 | Adds stronger numeric validation and replay-evaluation reconstruction, but replay-evaluation accepts any prior Evaluated row before staging without comparing its evidence fields; replay-adoption remains direct stage/commit. |
| `1e218249ff77c3baf6b2de1df37553b239daf686` | `fix/evolution-lifecycle-review-20261029` | 1 | Stronger trusted-evaluator digest and evaluation-evidence checks; existing Evaluated history is compared field-by-field; replay-adoption verifies matching evaluation and journal evidence plus safety gate. Still accepts rollback records by Adopted state rather than latest-active-adoption identity. |
| `2773be8288a2e5553142d5a1d0ee4b5146664f58` | `fix/evolution-lifecycle-final-review-20261029` | 5 | Adds explicit simulated-evidence policy and broader finite checks. Replay-evaluation checks for an Evaluated row but not its evidence identity; replay-adoption still stages/commits without the Brain evaluation gate. |
| `4d910df0fc6626bd7fb55ee35522f7869b4aa13c` | `feat/prediction-developmental-validation-20261030` | 2 | Third-lineage/e737 controller. Adds Brain/replay surfaces and policy-controlled simulated evidence, but replay-adoption remains a direct journal stage/commit path; replay-evaluation does not bind an existing Evaluated row to all supplied evidence fields. |
| `4e77ec2e5daa09a964132ca486b8c5ee1cebf2f5` | `ci/priority-one-provenance-validation-20261031` | 16 | Frozen donor PR #97 controller. Adds validation, evaluator recomputation, per-experiment canaries and broader compensation. Same-ID record_evaluation returns success when an Evaluated row and Pending/Adopted journal exist without comparing new content; replay-adoption remains direct stage/commit. |
| `5d2b255ca19180f6695225ebba139ffa8e4d4624` | `fix/evolution-lifecycle-trust-final-20261029` | 1 | Donor-family variant with stronger replay-evaluation numeric/persisted-evidence checks; it still repairs the journal on the basis of an existing Evaluated row without full evidence-field matching, and replay-adoption remains direct stage/commit. |
| `64766e86faf5222b9f9e244895d1d979326e54eb` | `feat/evolution-isolation-boundary` | 4 | Reduced isolation-boundary controller: minimal history recording, global canary state, no Brain replay/validation API family. Not a safe superset of candidate or donor. |
| `6d08a04db4886e398e2a15c4e6697f6ace26f459` | `docs/brain-constitution-planning-readiness-20261031` | 17 | Stronger evidence-aware lineage. Re-record compares history fields; replay-evaluation compares stored evidence and journal state; replay-adoption checks matching history/journal fields. Stale-adoption rollback and cross-store atomicity remain unresolved. |
| `97ff47b6f93b19eaff6d2181a54171f855e635c9` | `fix/evolution-replay-fail-closed-20261029` | 1 | Fail-closed replay variant; requires live process-local isolation attestation where policy demands it. Same-ID record-evaluation shortcut remains content-blind; replay-adoption still directly stages/commits. |
| `994fc414b199efad562fa202b3ebe4b6b60db7a2` | `fix/isolation-replay-attestation-20261029-v2` | 1 | Attestation-focused variant. Record path validates and recomputes, but replay-evaluation accepts a prior Evaluated row without comparing evidence; replay-adoption remains direct stage/commit. |
| `a150e54af2220cd4844999a0ecfea496394f3d00` | `fix/evolution-authenticated-evidence-20261030` | 7 | Authenticated-evidence family with policy-controlled simulated evidence and rejection replay. Replay-evaluation still treats an existing Evaluated row as sufficient without full content matching; replay-adoption remains direct stage/commit. |
| `a39501ed925cc11aaa7c64c774e03bf2b6b2c880` | `chore/agent-engineering-workbench` | 62 | Minimal controller family: no evaluation validation or replay API; one global canary; weak compensation/rollback result propagation. Large branch fan-out is not authority. |
| `c1013b75a9b9aeb544b2738057d53377e0bf6868` | `feat/dlt-002-adaptive-trial` | 20 | DLT/test-oriented variant. Record path validates basic numeric fields but does not recompute the evaluator result; replay-evaluation checks only identifiers before journal/history repair; replay-adoption is direct stage/commit. |
| `c67606f5e9831c00d5da6f91025458d230bf34df` | `fix/evolution-evaluation-lifecycle-20261029` | 1 | Adds evaluation procedure, artifact and command identity requirements; replay-evaluation requires isolation metadata and recomputes outcome. Replay-adoption revalidates and attempts model restoration if journal commit fails. Still does not establish a durable cross-store transaction or latest-adoption rollback identity. |
| `c7b005f06d9fdc86cd438a214e0d5a5c57f912d3` | `fix/learning-layer-review-20261028` | 1 | Uses an `isolation_verified`/journal-metadata route and calls `attest_current_evaluation()` during adoption replay. This synthesizes current evaluation attestation from recorded state rather than proving the original trusted runner invocation at this boundary; provenance must be independently established. |
| `e0b94acf4afdbe312cdf0adf7b7c338692d7ee87` | `feat/evolution-adoption-journal` | 2 | Minimal adoption-journal controller; no replay API or meaningful evaluation validation; global canary; direct multi-store writes. |
| `ea5f5c2a03145c7eaa6ed928516f309fbee84613` | `feat/evolution-statistical-evaluation` | 1 | Early statistical-evaluation controller. Attempts model/journal compensation on some history failures but compensation results are not a complete recovery contract; no Brain replay/validation API; global canary remains. |

### Controller-lineage conclusions

1. The source inventory contains 19 exact blobs: one frozen candidate, one frozen donor, and 17 other historical variants. Branch names and branch fan-out do not establish ownership, authority, retention, or suitability.
2. The most developed variants add valuable controls—finite/range checks, evaluator recomputation, trusted evaluator identity, isolation evidence, per-experiment canary state, replay checks, and compensation. These controls are not consistently present across variants, and no single alternate blob is a proven drop-in replacement.
3. The repeated same-ID evaluation shortcut is a recurring defect: an existing Evaluated history record plus a Pending/Adopted journal can cause `record_evaluation` to return true without proving the new request matches the originally recorded proposal, fitness, confidence, outcome, attestation, or artifact evidence.
4. Replay-adoption is a direct stage/commit operation in most variants. A controller API that can mark an experiment adopted without independently requiring matching Evaluated evidence and current safety authorization is not safe as a standalone trust boundary.
5. The stronger 1e218 and 6d08 lineages improve evidence matching, but neither establishes process-crash atomicity across model, journal, and history, nor resolves stale rollback after sequential adoptions.
6. Rollback validation generally accepts any journal record still marked Adopted for the parameter. It does not consistently bind rollback to the latest active adoption/version. An older still-Adopted record can therefore be used after a newer adoption unless a higher layer prevents it.
7. Controller canary observation continues to return a decision even when the rollback operation fails. The decision's `rollback` flag is not an acknowledgement that model state, journal state, and history state were successfully restored.

## Canary API and implementation variants

### Four exact `evolution_canary.hpp` blobs

| Header blob SHA | Representative branch | Tip associations | Contract |
|---|---|---:|---|
| `46ca0938caf1b27b1ea804f1b5ea795683ab0ef0` | `architecture/brain-foundation-planning-20261103` | 116 | Candidate contract: mean and worst delta; no preview API or minimum-observation accessor. |
| `9a2e2966a242df345ebb778e78b69b7db90dc502` | `ci/priority-one-provenance-validation-20261031` | 76 | Donor contract: adds non-mutating `preview`; retains mean and worst delta. |
| `454ec636cd21fc5b7c433f5ffed8b6ab08c396e0` | `feat/evolution-statistical-gates` | 3 | Adds `minimum_observations()` accessor; does not expose preview. |
| `9ea0bf912c9a7a3cd5963f9bfec4e73b5a3dfa87` | `feat/evolution-isolation-boundary` | 1 | Reduced contract: mean delta only; no worst-delta field or preview. |

### Three exact `evolution_canary.cpp` blobs

| Source blob SHA | Representative lineage | Semantic difference |
|---|---|---|
| `b40c2eec58db1a3f7d3007781f0a5e6abe8c70a9` | Candidate | Rejects non-finite inputs, tracks observation count, mean and worst delta; no preview. |
| `8773507b4bc5842c60b78bcb384f09ea4c4caa2b` | Donor | Adds copy-based preview that does not mutate live canary state; retains worst-delta tracking. |
| `f1b57709bd57e2457e7a500b389712a96daae960` | Isolation-boundary alternate | Mean-only policy; no worst-delta tracking or preview. |

The candidate/donor implementation accumulates finite deltas into an unbounded `double` sum. There is no explicit overflow guard on the subtraction or accumulation. A non-finite mean is treated as a rollback condition, but that is not equivalent to detecting and reporting numeric corruption with a recoverable, auditable state. The mean-only alternate loses worst-single-observation protection. Preview is a useful inspection capability, but does not itself establish a safe adoption or rollback transaction.

### Five exact controller-header blobs

The controller interface itself has five distinct versions: candidate `e06441d23685093a3c533498a09adf3a8baf5914`; donor `c1af30f84f03d87d151fe3c5fbfd89ef39fbe34e`; e737 `52a33294585c10dd6bd2fdbfa37b7aacaf70c6b4`; isolation-boundary `2f4849a3cf05d8c678093e1c19a61c71fe0d6979`; and statistical-gates `cb196ced5133696e8e87664c9a4b599c5f305eb2`. These vary materially in journal exposure, replay/validation/compensation APIs, per-experiment canary storage, and the canary minimum-observation accessor. This is API incompatibility, not merely implementation refactoring.

## Orchestrator and evaluation failure transitions

The frozen candidate `core/cpp/src/evolution_orchestrator.cpp` blob is `efd55281ba7d2edf95c6a9f6537ed2944022617e`. The frozen donor blob is `c913ff0f42fc4647605376579b3f343b5c12c387`; e737 is `937306ae95bfa3584dd60c41847586a6abd2e087`. Ten distinct orchestrator blobs exist in the ownership snapshot.

### F06 — candidate adoption can proceed after durable evaluation recording fails

In the candidate `run` flow, the winner is selected before the `record_evaluation` loop. If recording fails, the loop changes `result.lifecycle[i]` to `EvaluationRejected`, but the previously selected `winner` remains unchanged. The candidate then proceeds to `controller->adopt(selected)` without rechecking that winner's lifecycle is still `CandidateEvaluated`. The donor adds the explicit pre-adoption guard:

- candidate: winner selected → record loop may set EvaluationRejected → adoption proceeds;
- donor: winner selected → record loop → require winner lifecycle still CandidateEvaluated → otherwise return without adoption.

This is a concrete source-level control-flow defect in the frozen candidate, not an observed production incident. The exact failure path lacks a corresponding regression test in the inspected candidate suite.

### F07 — three canary observations are the same aggregate trial result

Both frozen candidate and donor orchestrators call `observe_canary` three times with the exact same values:
`CanaryObservation{selected.baseline_fitness, selected.candidate_fitness}`.
The coordinator already aggregated the baseline and candidate trial samples into those two scalar fitness values. Re-submitting the same pair three times increments the observation counter; it does not collect three independent post-adoption operational observations. The statistical-gates orchestrator variant obtains `minimum_observations()` and repeats the same pair for that budget, which has the same evidence defect. This can satisfy a minimum-count condition without new telemetry.

The candidate coordinator blob `c689d16b31c039a7be9ab5c9bde0de49e677b32d` validates completion, timeout, output limit and finite fitness. The donor coordinator blob `93d2e01c785ed4867efec07673cd802afbe27427` additionally checks process start and isolation where required, tracks all-trials-isolated, and attests the evaluated result. This improves provenance but does not make repeated aggregate fitness values into independent canary observations.

### F08 — rollback lifecycle is inferred from a decision, not a confirmed transition

The controller's `observe_canary` calls rollback when the decision says rollback, ignores the rollback return value, and returns the original decision. Candidate and donor orchestrators then set lifecycle `RolledBack` solely from `canary.rollback`. This is not valid evidence that the model was restored or that journal/history were reconciled.

### F09 — compensation is not an atomic transaction

Candidate rollback mutates the model before journal and history updates. The stores are separate mutation boundaries; the journal and history implementations shown in these lineages are in-memory structures. Donor adds compensation helpers and attempts model restoration if journal/history updates fail, but some compensation results are not propagated as a distinct degraded/recovery-required state. No transaction spans model, journal, and history, and no process-interruption test demonstrates crash consistency.

### Ten orchestrator blobs

The exact distinct orchestrator blobs are `efd55281ba7d2edf95c6a9f6537ed2944022617e` (candidate, 110 tip associations), `c913ff0f42fc4647605376579b3f343b5c12c387` (donor, 34), `937306ae95bfa3584dd60c41847586a6abd2e087` (e737, 18), `a6ed61020b2354329bd84492b4dc71a9c20ab066` (statistical-gates, 3), `c0f4a3f7b69bfaf365c6a23b91787b8fa63acd81` (DLT adaptive trial, 21), `94aeee47e934a1473d802409e8581049fbb45f8b` (adoption-journal, 5), `73c07694e0f2a0b023113cb1e53ad4a2563f95d0` (evaluation-lifecycle, 1), `78e0abfdf7afaa5892654a1d48f7742e1e908959` (statistical-evaluation, 1), `b36cd71c75df0616ea2260853e3f54c77d018baa` (lifecycle-review, 1), and `cc16288dccf4a42fdea01a7073470ba447a2fdbd` (trustworthy-lifecycle, 1). The ten are not interchangeable: isolated-runner presence, evaluation-record gates, candidate selection, lifecycle guards, and canary sampling differ.

## Reverse-consumer evidence

The downloaded `consumer_blob_sources.jsonl` contains 1,227 content-matched consumer-blob records across the wider audit. Filtering those records for controller/canary symbols produced the following text-occurrence inventory:

- `EvolutionController`: 116 matching blobs across 18 distinct paths.
- `observe_canary_for_brain`: 77 matching blobs across 5 paths.
- `replay_adoption`: 70 matching blobs across 6 paths.
- `validate_adoption_for_brain`: 46 matching blobs across 6 paths.

The relevant source/API/test consumers include `brain.hpp` (15 variants), `brain.cpp` (27 matching variants for the replay/canary surface), `brain_restored_api.cpp` (19 matching variants), `evolution_controller.hpp` (5), `evolution_experiment.hpp` (12), `evolution_orchestrator.hpp` (5), `evolution_orchestrator.cpp` (10 inventory blobs), `evolution_adoption.cpp` (2), `evolution_adoption_journal.cpp` (11), `evolution_history.cpp` (2), `evolution_canary_controller_suite.cpp` (17), `evolution_adoption_journal_suite.cpp` (5), `evolution_brain_integration_suite.cpp` (24), and `evolution_opportunity_orchestration_suite.cpp` (14 inventory rows). Additional matches are in the coordinator, planning, inventory and audit documents.

These are exact-text consumer-blob matches, not a compiler-derived call graph. They establish that the APIs have a broad historical consumer surface and that header/API selection has downstream impact; they do not prove every matching blob is compiled, reachable, or authoritative. Full AST/build-graph reverse-consumer closure remains open.

## Test and build evidence

The inventory includes 17 canary-controller test blobs, 24 Brain-integration test blobs, five adoption-journal test blobs, and 13 experiment-coordinator test blobs. The candidate canary/controller suite is materially smaller than donor/e737 variants. Existing source contracts exercise successful adoption/rollback, per-experiment behavior in some alternates, and selected replay/provenance checks. They do not establish:
- rollback failure propagation from controller through orchestrator lifecycle;
- model/journal/history failure injection at each write boundary;
- process interruption between model, journal and history mutation;
- same-ID changed-content evaluation recording;
- replay-adoption bypass through the controller API;
- sequential same-parameter adoptions followed by stale-experiment rollback;
- three distinct post-adoption canary measurements;
- actual operational canary telemetry rather than repeated stored aggregate fitness;
- overflow handling for accumulated canary deltas.

CMake source/test registration was inspected in the earlier bounded cohort report. No native build, CTest, fault-injection suite, sanitizer run, or live canary trial was executed in this audit. Historical CI evidence from another SHA/lineage is not current-head test evidence. A successful Configure+Build workflow does not establish behavioral correctness or CTest success.

## Five bounded review passes

1. **Correctness and lineage:** fetched every one of the 19 controller source blobs, all four canary headers, all three canary implementations, five controller headers and ten orchestrator variants; compared evaluation, replay, adoption, rollback and canary contracts.
2. **Build/test/reproducibility:** reconciled exact blob identities, branch-tip snapshot, consumer paths and existing CMake/test inventory. No executable verification is claimed.
3. **Trust, security and persistence:** examined evaluator identity, isolation evidence, replay authorization, experiment-ID reuse, compensation, rollback binding and process-restart limits.
4. **Cognition/JARVIS realism:** a safe adaptive system needs independent outcome evidence, correctly scoped experiments, verified rollback, persistent causal history and explicit uncertainty. Replaying a scalar result to satisfy a sample count is not feedback learning; a controller that can misreport rollback is not a dependable self-modifying mechanism.
5. **Hostile review:** challenged whether a branch label, a passing canary decision, a journal commit, a historical CI run, or a repeated scalar observation proves authority, a completed rollback, durable learning or runtime reliability. None does.

## Disposition

Status: **PARTIAL / OPEN**. The 19 controller blobs and canary/header contracts now have exact inventory and bounded semantic dispositions. This does not close the 159-path DF-02 inventory. Remaining blockers include full AST/build-graph and reverse-consumer closure; complete coordinator/runner/evaluator variant adjudication; fault-injected execution and CTest; authority/owner, provenance and retention/retirement decisions for each alternate; independent review; and blind fresh testing.

No baseline is selected. No donor is adopted, retained by authority, retired or deleted. No runtime change or training action is authorized by this report. DF-02 remains OPEN; Phase 2 remains PARTIAL; Phase 3 and Phase 4 remain NOT COMPLETE.


## Coordinator 13-blob and trusted-evaluator cross-check — 2026-12-01

The 13 exact `core/cpp/src/evolution_experiment_coordinator.cpp` blobs were re-fetched using the representative tip SHAs in the 2026-11-30 ownership artifact. This re-check builds on the prior coordinator/statistical-gate and isolated-runner reports; it does not replace them.

### F10 — isolation accumulator is initialized to the wrong identity value in one variant

In blob `941dc0567178f9e517d831adee5b888d7709d001` (`fix/evolution-trustworthy-lifecycle-20261029`), the non-isolated callback path initializes `bool all_trials_isolated = false` and then updates it with `all_trials_isolated = all_trials_isolated && result.isolated`. It can therefore never become true, even when every returned SandboxResult says isolated. The separate `config.require_isolation` path returns through `EvolutionExperimentRunner::run_isolated_evaluation` before reaching this accumulator, so the defect is an under-reporting/attestation-loss path in the non-required branch, not evidence of an isolation bypass. If a higher-level policy independently requires an attestation while the coordinator config does not, the mismatch can produce a false rejection. This variant must not be treated as a canonical fix.

### F11 — per-trial isolated evidence is collapsed to the last trial in one paired runner path

In coordinator blob `17a5e826ef3c95592e057f9eb51bfdf043e6fb81`, `run_isolated` executes a sequence of paired trials through `EvolutionExperimentRunner::run_isolated_command`, collecting baseline and candidate fitness values. It retains an `evidence` experiment overwritten on every iteration, then copies evaluator fingerprint and baseline/candidate artifact identifiers from that final iteration into the aggregate experiment after calculating means across all trials. The corresponding runner blob is `9a75ed106822e69b370729f146d912d27d5a5fdc`; the experiment contract is `3d2683a71bbfb7eef6d450a93c3bd4472b76ecc7`.

The private `attest_isolated_result()` binds the aggregate scalar values and the single copied evaluator/artifact identity, but the inspected experiment contract has no per-trial evidence list or digest of every raw trial result. Therefore the aggregate's full sample provenance is not independently reconstructable from the stored identity fields. This is a provenance completeness limitation, not proof that the runner did not execute each trial. A durable, independently verifiable evidence bundle would need to bind every trial index, baseline/candidate result, evaluator identity, artifact identity and aggregation rule.

### Statistical variants remain semantically non-equivalent

- Blob `74005da8d126159d599c2ddce14837cbe39d6b8f` adds a standard-error comparison and an error-function-derived comparison score, but its sandbox loops do not check `started` or isolation and the score is not a validated statistical-significance guarantee.
- Blob `76db9b56d6ad3ea34b99754fcb1e9ac02d0e2212` calculates confidence intervals and effect size, but assigns `experiment.confidence` from `max(config.minimum_confidence, proposal.confidence)`; that field is not an empirically estimated confidence statistic. The sandbox loops also do not enforce process-start or isolation checks.
- The more complete isolated variants add process start/completion checks, timeouts/output-limit handling, required isolation, repeated samples and attestation. Their existence does not close evaluator authority, per-trial evidence persistence, replay reconstruction or test coverage.

### Current-head CI evidence correction

After this report was first committed, the `cpp` check for current PR #203 head `c3e611fd2af2679d82c863aea9b780ee1f0984b7` completed successfully in workflow run `46603453884`. Its job steps were checkout, Configure and Build. It did **not** run CTest. This is valid current-head compile/build evidence for the documentation-only PR checkout; it is not behavioral verification of the failure paths above.

No implementation was changed. No CTest, fault-injection, sanitizer or live isolated evaluation was executed in this re-check. DF-02 remains OPEN.
