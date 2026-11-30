# DF-02 Remaining OPEN Path Cohort — Workflows, Test Contracts, Example and Causal Codec — 2026-11-30

## Pinned state
- PR #203 head reviewed: `1ddcee84c09126e732fd80a51e7f25eda19b4cd8`, draft/open/unmerged.
- Frozen candidate PR #192: `caf87986dfea7aca75728818651c8687e9f5faf0`.
- Frozen donor PR #97: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.
- Scope: audit-only. No runtime source, baseline, donor adoption, retirement, deletion, merge, rebase, retarget, gate, acceptance or Stage A changes.

## 1. Workflow cohort (8 OPEN paths)
### Exact lineage and reachable work
- `.github/workflows/brain-ci.yml`: candidate `0d5d0c9b9528a418e3c1358420ee2ea708c4dd8c`, donor `74182cd073ef4b1eec77f78800f96c337545007e`. Candidate narrows push branch trigger to main; both workflow versions configure/build and CTest, plus ASan/UBSan configure/build/CTest. The currently reported Native Brain Build workflow is not this full workflow.
- `dlt-002-four-hour.yml`: candidate/donor blob identical `52d08751d29c1b7c7b60e07834ac1bfdc4eba626`. Manual seed validation, exact revision checkout, existing-journal overwrite guard, persistence checks, trial run and artifact collection. This is a bounded synthetic developmental-learning experiment; deterministic seed and constructed world do not establish open-world capability.
- Donor-only `dlt-001-long-run.yml` blob `1706d3b41552f43f0e3b172b61da092f8fc053d7`: manual/push-triggered two-hour trial, fixed seed, route reversal and one-minute evidence checkpoints; candidate absent. Long-run executable source `896caa7e4d14ce6e4f12e453181a14bbb74c62fd` resets its journal at startup. Interruptions do not resume state and time-based phase switching is synthetic.
- Donor-only `dlt-002-overnight-validation.yml` blob `7ac465a333a2191cdc76e488bcafac4a8fe08802`: manual 1–240-minute full-suite + persistence soak, input range checked, artifact collection; candidate absent. Evidence requires the specific run and tested SHA; no current run evidence is asserted.
- Donor-only `jarvis-brain-probe-001.yml` blob `812a0fdbb706ca4e12a9b31efc4f1e2af0a6e483`: 5–30 minute synthetic noisy/partially observed probe, validates duration/seed, records evidence. Candidate absent.
- Donor-only `jarvis-core.yml` blob `60e6ec17ad6078bc8ad767c8375540629de0f143`: configure/build/CTest; candidate absent. Older checkout action v4 and branch triggers are not inherently unsafe, but lineage and trigger scope differ.
- Donor-only `jarvis-learning-seed-sweep.yml` blob `f40a859a9b6b4f8138cd14df9fa09ad362f3515c`: three fixed seeds, short trial durations, evaluates against a fixed-policy baseline (not a learning-disabled matched brain), reports phase accuracy and outcomes; candidate absent. No held-out independent validation/calibration or statistical uncertainty is built into this workflow.
- `jbp-mem-001.yml`: candidate `9e1efd73a9a91a70c1d9ceda0d6b458f9bdd7f7f`, donor `82cec28819357a26881584b4ceb951c258ea24ac`. Candidate adds user-controlled source_ref for exact checkout; donor checks out triggering ref. It runs memory suites and separate-process persistence train/verify in a 30-minute loop and uploads evidence for 90 days. **Security finding:** source_ref is interpolated directly inside a shell heredoc JSON string in run_metadata. Because the expression is expanded into shell script before execution, quotes or shell-substitution syntax in the input can alter/execute the script. It should be moved to an environment variable and encoded with a safe JSON encoder, with ref validation. Checkout uses the same input but is not the vulnerable sink. This is source-level finding, not exploit execution.

Workflow registration/contents are not equivalent to trial evidence. All long-run and probe outcomes require run artifact, tested commit, actual duration, and evaluator analysis. No donor workflow was dispatched by this audit.

## 2. Test-contract cohort
### Exact inspected test variants
- `brain_10_suite.cpp`: candidate `be220d6bdaf1af2a584f6c628fd03b9aea12811c` (3,795 chars) vs donor `1da00539509824ba282d05501307febd27e21219` (4,918 chars). Donor creates/cleans a unique journal and asserts that fitness-derived proposals cannot be adopted or rolled back absent verified experiment evidence. Candidate default Brain test accepts proposal adoption and rollback. This is a semantic contract divergence; a synthetic test's accepted action does not establish authorization policy.
- `brain_contract.cpp`: candidate `54340d74eca3d8613db1763f8e01e3bc6fc221ba` vs donor `3536648d901b004a644db79e9d50ff9a765182ed`. Candidate asserts direct proposal adoption and persistence counters 8; donor asserts unverified adoption/rollback are rejected and counters 6. This is a material test contract mismatch, not a harmless assertion update.
- `brain_deep_suite.cpp`: candidate `ca8e7012c92822608c3be0539784d281b0578bfd` (7,861 chars) vs donor `1314123ea3b524b24fd6693fc6fb4873b6c550d5` (46,583 chars). Candidate retains basic persistence, recall, learning, decision, resilience, evolution and prediction checks but is a substantially smaller suite. The inspected donor suite includes detailed causal attention/planning context, replay, outcome-feedback, developmental context and negative contracts. The full candidate test contract is not established by the smaller source.
- Donor-only `dlt_001_trial.cpp` blob `deca50aec499a04d46cbc7aed429e335fff18f72`: deterministic controlled route environment, initial executor-outage control, 8 clear episodes, 24 reversal episodes, observed consequence and context-specific strategy assertions. It exercises synthetic runtime behavior; it is not external task/generalization evidence.
- Donor-only `dlt_001_long_run.cpp` blob `896caa7e4d14ce6e4f12e453181a14bbb74c62fd`: repeat trial over duration, fixed seed, two context phases, resets output journal at start, periodic metrics. No restart-resume contract; metrics do not alone demonstrate statistically reliable learning.
- CMake candidate `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3`, donor `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261`. Donor registers additional affective suites and long-run/test targets; exact registration does not prove execution. The current PR #203 Native Brain Build #2990 succeeded Configure+Build only; job steps contain no CTest.

Other OPEN test paths (affective brain decision, affective decision, affective evidence, affective state-model suite and DLT-002 persistence/long-run source) are inventoried but not individually content-adjudicated in this bounded pass. Their status remains OPEN.

## 3. Donor-only developmental example
- `core/cpp/examples/CMakeLists.txt` blob `31b61c8566062fe5d7c06c3e4dcf8a5f18e0c1eb` registers `jarvis_developmental_world`.
- `README.md` blob `ab5537cfc152a3fb467d256ff9ef749c4a22987b` documents build/run and 8 clear then 16 reversed episodes.
- `developmental_world.cpp` blob `d865c8d66c4529be78c3d7c2cd1a0ed4eb10d3e6`: Brain goal + CognitiveRuntime, two actions, condition-specific context, outcome callback and strategy print. It is an executable synthetic demonstration. Risk: the execute/verify callbacks return true for offered actions and consequence callback gives exact scalar consequence; the simulated environment, not JARVIS perception or external verification, defines outcome. No independent test target is registered for this example. Candidate absence does not establish donor authority.
- Candidate examples directory absent in frozen candidate. No build/run was executed.

## 4. Donor-only typed causal codec
- `causal_link_codec.hpp` donor blob `a6286281e4b22564a39e02a7e38a778bb81042f0`, candidate absent. Donor `causal_model.cpp` blob `b7e1e6e6aeb929f09af33b9d17c80a6eed34948c` uses type-tagged length-prefixed `@2|` encoding; frozen candidate causal model `f873d0a6e7fa0676bb88bf7a1f66436bc88a3c0d` uses legacy `key=value` encoding.
- Codec correctly handles delimiter-bearing keys/string payloads in v2 and preserves type tags. Legacy decoding remains ambiguous: a legacy string value `"1"` becomes integer; keys containing `=` are not recoverable; null/boolean/numeric string values can be type-confused. V2 doubles accept `std::stod` representations of NaN/Inf; neither encoder nor decoder applies finite-value rejection. The decoder also permits empty keys. These cases are not covered by the inspected phase-5 suite.
- Donor CMake `bc264ce7b4ae489404ca03ea6d9676d0330a6a56`, candidate CMake `c51816888e1bddb7bc00c59e72529524e27a0717`: donor production graph registers causal TU and test suite; candidate graph also registers causal TU but with legacy encoding. The donor-only codec's authority/retention and consumer compatibility remain unproven.

## 5. Five review passes — this cohort
1. **Correctness/semantics:** exact test contract differences and codec wire format reviewed; legacy ambiguity and invalid floating values are concrete gaps.
2. **Build/test/CI/reproducibility:** CMake graph and workflow contents inspected. Current HEAD Native Brain Build #2990 is SUCCESS for Configure+Build; job-step evidence confirms CTest was not run. No local execution, sanitizers or static analysis.
3. **Security/trust/provenance/persistence:** JBP MEM-001 shell interpolation risk; fixed seed and synthetic result provenance; codec nonfinite values, legacy decoding ambiguity and donor-only authority examined. No exploit/fault-injection executed.
4. **Cognition/MCU JARVIS/human grounding:** DLT/world demonstrates bounded reversal in synthetic, fully observable action-consequence loop. It is not perception-grounded, open-ended, independent evaluator verified, or statistically validated. MCU JARVIS fictional abilities remain reference aspirations.
5. **Hostile review:** tests and workflow names are not evidence of execution; donor-only assets are not canonical; no current native CTest; no semantic closure or owner/authority/retention/review evidence.

## 6. Disposition and next
- Workflow cohort: semantic inspection partial; owner/authority and retention evidence not established; OPEN.
- Test-contract cohort: three candidate/donor tests semantically compared, two donor-only DLT tests inspected; other five OPEN test files not individually inspected; OPEN.
- Examples: source/docs/CMake inspected, no execution, donor-only; OPEN.
- Codec: donor-only source inspected and candidate legacy implementation compared; no runtime validation/fuzzing; OPEN.
- No source/runtime implementation change or adoption. The audit identifies defects to be corrected only in a separately authorized implementation task.


## Additional document-cohort semantic review

The four implementation plans and four matching specs are donor-only in the frozen candidate and have been inspected by exact blob. All four plans contain **0 checked / 31 unchecked**, **0 / 26**, **0 / 65**, and **0 / 31** checkbox tasks respectively (153 unchecked tasks total). This is a stale task-status signal: do not infer implementation missing solely from unchecked plans, but the plans also do not provide auditable implementation closure.

- `docs/developmental-training-environment.md` blob `d4831d44cb6e3ee327428d3bbd43094e46954b7f`: describes staged synthetic experience, executor failure, context reversal, restart and transfer boundary. Its stated test path `developmental_training_environment_suite.cpp` was not present in the inspected tree; related DLT-001 test/world and long-run files instead implement a related but distinct protocol. This document's protocol must not be presented as an executed test.
- `specs/2026-09-25-cognitive-action-feedback-loop-design.md` blob `6b601d18898422143978bfdea3a971cfdc794cfd` and plan blob `a2f4bfc8dfba5a7bf8973f94c68c1978ac66969b`: define authorization/outcome ordering/failure/persistence requirements; plans remain entirely unchecked. Actual reports found executor/feedback gaps and incomplete failure tests; no complete evidence matrix links every requirement to implementation and executed test.
- `specs/2026-09-26-concept-context-prediction-design.md` blob `264d0a10e3f3d5d31be485c4ddc35633eea2c974` and plan blob `7f06d469820cf2fb973485bbf76237c602b59c60`: require contradictory evidence, confidence/provenance, state immutability and feedback; all plan tasks unchecked. Current contextual prediction report identifies key-global numeric calibration/context leakage, heuristic graph confidence and serialization identity issues. Requirement closure is not proven.
- `specs/2026-09-30-developmental-cognition.md` blob `562c2505f0cae58601067095222b2ee3d77001a6` and plan blob `17abc6fb32a79571ada116d44ed4aa63b4092ee7`: require future behavior/state change, unique experience identity, replay, interference isolation and related-context generalization; 65 tasks unchecked. Synthetic tests exercise some behaviors but not independent statistical/generalization validation.
- `specs/2026-10-01-affective-state.md` blob `89f0d76f48284a817789bff50affe277136fb6f7` and plan blob `339fe43d9332bab8ff2d21165b6be5cf7c9a6f81`: require bounded finite state, neutral legacy replay, persistence, no action authority, and learned rather than fixed emotion-to-action behavior. 31 tasks unchecked. The current affective cohort report documents low-dimensional heuristic appraisal and lacks calibration/robust-context validation.

Disposition: these documents are useful design intent, but status/traceability is stale and their source-path claims are not fully reconciled to current implementation/test names. All 9 document paths remain OPEN pending a durable requirement-to-current-code/test/review map and explicit archival/retention authority. No plan checklist was edited because changing stale checkboxes without validating each task would create false closure.
