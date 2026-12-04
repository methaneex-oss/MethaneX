# DF-02 High-Variation Runtime, Safety, Causal and Adaptation Alternate-Blob Semantic Adjudication — 2026-11-30

## Frozen refs and provenance source
- Candidate PR #192: `caf87986dfea7aca75728818651c8687e9f5faf0`.
- Donor PR #97: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.
- Branch-blob artifact workflow #45470173876, artifact #14956148301, SHA-256 `9902957475c76f4840d1d280c7d4f50537941e9445810afb805132374a328f38` (downloaded and hash verified). The ownership table was parsed and exact blob SHA/branch/tip metadata reconciled. The 4 paths contain 14 alternate blobs beyond candidate/donor versions.
- Scope audit-only. No runtime source change, donor/baseline selection, adoption, retirement, deletion, merge, rebase, retarget, gate, acceptance or Stage A.

## Exact version identities and owner-tip counts
| Path | Version blob SHA | Unique tips | Owner branch refs (summary) |
|---|---|---:|---|
| `cognitive_runtime.cpp` | `4b3ec814636ca0fb27c7f79557113f1f49f0b6f2` | 11 | phase-7, phase-5, cognitive-cycle-action-assessment, cognitive-feedback-loop, phase-6, phase-8, memory-phase-3, prediction-feedback, self-testing/healing, world-self-model |
| | `56143e8e200b65d683e81b66af4c6caead39b6ae` | 1 | affective-state plan/work branch family (27 refs, one shared tip) |
| | `7e8210a3e0ab1d00bdf1bc5d5d334d05933d77c2` | 1 | `feat/continuous-cognitive-runtime` |
| | `972804414c9522e52062568cb7227fad9b45ff06` | 1 | `feat/runtime-closed-loop-feedback` |
| | `c95a3baf64fc24ccdd00eb73bfd065b792f88f62` | 19 | capability-decision, engineering workbench/runtime and evolution branch family (28 refs) |
| `evolution_safety.cpp` | `51896ffafa4c6cf77ac596f11b4a01b342fe2902` | 1 | `feat/evolution-statistical-evaluation` |
| | `6e26176d79167a9e8fdfe3b96dfa232519aa7fa5` | 1 | `fix/evolution-lifecycle-review-20261029` |
| | `de2c2b37c68bab60c52001fd63dfd33eeacaf6f9` | 1 | `fix/learning-layer-review-20261028` |
| | `e1f284de99af699cac284bf33467920bfbe5b7c0` | 15 | authenticated-evidence/replay, isolation hardening, lifecycle and CI remediation branch family |
| `causal_model.cpp` | `15edd729640b58851e9c655d080e6a5e3aab5195` | 20 | affective-plan/work, DLT-002, codec/journal and memory-learning test branch family (46 refs) |
| | `3b30eac1dfc681087c309e338077f636a393d7b6` | 4 | cognitive-cycle/action assessment, feedback-loop, memory-phase-3, world-self-model |
| | `8b884ed11a1a019d0e52bf7f35b0295edcc912b0` | 26 | priority-one, typed-codec, unchanged-effect, knowledge-calibration and learning-contradiction branch family |
| `adaptation.cpp` | `4bb2dbaa00d09e86e8cefb7cd88b3e5961b6f274` | 6 | DLT-002 adaptive trial, fixed baseline, prediction lifecycle diagnostics, seed sweep, short stress |
| | `df20f86de3a9427a53f6ffef826ba82efee5c56b` | 1 | affective-state plan/work branch family (27 refs, one shared tip) |

The full exact owner-ref/tip-SHA arrays remain in the integrity-verified artifact. Branch-tip counts indicate content provenance only; they are not authority, maturity or acceptance.

## 1. CognitiveRuntime — five alternate implementations, non-monotonic capabilities
Candidate blob `1a1383cedc42e357dc9efce117328b8d55e30bca` (187 lines); donor `cf00acb6abd52308343f3a0e7016e6173b945603` (225 lines). Candidate has prioritized queue, trigger-signal filtering, workspace snapshot and result publication, but no runtime action adapter or feedback-processing loop. Donor adds feedback queue/validation, prediction/evidence/goal-outcome processing, action execution+verification/rollback/consequence observation, result publication and feedback counters.

Alternate semantics:
- `4b3ec814...` (153 lines): basic priority input/result worker; no trigger-signals, workspace snapshot, feedback queue or action execution. Shared across 11 tips.
- `7e8210a3...` (153 lines): same basic worker plus workspace reconstruction; one branch.
- `c95a3baf...` (167 lines): trigger-signal admission + workspace snapshot; no feedback/action-execution lifecycle; 19 tips/28 branch refs.
- `972804414...` (255 lines): feedback queue + trigger signals and feedback processing; no action adapter, no goal feedback. It prioritizes feedback over inputs.
- `56143e8e...` (267 lines): feedback queue and action execution/consequence feedback, but no goal-outcome processing. It has a more extensive execution integration than candidate and remains a different contract from donor.
- Donor combines action execution and consequence evidence with feedback validation, optional goal feedback and perception/trigger behavior. Capability history is not a monotonic line: each variant has a different feature boundary.

Static failure/risk contracts across these versions:
- `stop()` sets `stopping_`; feedback submissions reject during stopping. An in-flight action may finish and try to submit feedback after shutdown begins, so `drain_on_stop` can still lose that feedback.
- Feedback is always dequeued ahead of input work; sustained feedback can starve cognitive inputs. Queue saturation has no caller-level retry/backpressure.
- `process_feedback` ignores the return/status from `process_outcome` and catches failures; `feedback_processed` can count attempted/failed work as processed. This weakens observability and evidence retention.
- No branch version proves an external actuator boundary safe. Callback behavior and persistence failures remain untested here.

## 2. EvolutionSafetyGate — four materially different security policies
Candidate `6c930ebbe69ad92fe155e3c169e3e996442f22cf` (16 lines) checks Improved, finite baseline/candidate, CI range, NaN effect size, confidence and regression. Donor `5a4669de9296958eacc77534bad87ce7c30ae52d` (26 lines) validates minimum improvement/confidence/regression policy bounds, confidence [0,1], optional isolation attestation and recomputes claimed fitness improvement at the gate. Neither version binds trusted evaluator identity/digest or validated evaluation evidence.

Alternates:
- `51896ffafa4c6cf77ac596f11b4a01b342fe2902`: CI/effect-size-oriented statistical gate; does not validate all finite policy/confidence/minimum fields or isolation, and does not recompute the outcome from candidate/baseline/minimum improvement. It can accept invalid comparison fields through NaN-sensitive comparisons.
- `6e26176d79167a9e8fdfe3b96dfa232519aa7fa5`: donor validation plus required trusted-evaluator digest match, valid evaluation evidence and isolation attestation; recomputes improvement. It is the strictest evaluator-authenticity variant inspected, but is not authority.
- `de2c2b37c68bab60c52001fd63dfd33eeacaf6f9`: requires candidate_executed, isolation when policy requires, finite proposal/current/proposed/expected-gain and confidence comparisons, recomputes improvement. It lacks evaluator digest/evidence authentication.
- `e1f284de99af699cac284bf33467920bfbe5b7c0`: adds a policy-controlled simulated-evidence allowance; permits missing isolation only when neither isolation is required nor simulation disabled. This materially changes trust policy and must not be collapsed into a single “hardening” label.

These versions are semantically non-equivalent; confidence, simulation, evaluator authenticity, isolation and actual candidate execution are independent trust dimensions.

## 3. CausalModel — three alternate semantic branches
Candidate `f873d0a6e7fa0676bb88bf7a1f66436bc88a3c0d` (127 lines) uses legacy key/value serialization, post-transition cause values, starts link strength at 0.55 and increases it by 0.08; it does not apply observed prediction-error weakening. Donor `b7e1e6e6aeb929f09af33b9d17c80a6eed34948c` (148 lines) uses typed escaped codec, pre-transition cause values, starts at 0.40 and increases by 0.20, predicts up to 8 steps, and weakens links after mismatched predictions. Donor still creates links to unchanged effects, so co-change/stable facts can create spurious causal hypotheses.
- `15edd729640b58851e9c655d080e6a5e3aab5195` (20 tips): adds donor-style old-model outcome feedback, pre-transition cause and weakening, but keeps legacy `key=value` codec and does not filter unchanged effects.
- `3b30eac1dfc681087c309e338077f636a393d7b6` (4 tips): 80-line early model; post-state cause, co-occurrence association, strength 0.55 + 0.08; no prediction error feedback, no multi-step simulation or typed encoding.
- `8b884ed11a1a019d0e52bf7f35b0295edcc912b0` (26 tips): typed codec, before-state cause and unchanged-effect filter, feedback/weakening and multi-step prediction. The filter excludes stable facts from consequence links; this is a material causal-hypothesis correctness correction. No intervention/confounder identification is added; still observational hypothesis learning.

## 4. AdaptationModel — numeric domain and update policy variants
Candidate `7e07a491a5b13379a5719882a834ecc2452a54ef` (35 lines) clamps prediction/actual to [0,1], absolute error, and starts estimate from the default prior; this is unsuitable for unbounded numeric measures without a domain contract. Donor `51b91a52c20f71a1be462f660c45bee9199259c3` (103 lines) accepts finite unbounded values, uses scale-relative error, initializes from the first actual value, has recent-error tracking and surprise-streak acceleration, uses overflow-resistant long-double convex blending, and a first-surprise confidence floor.
- `4bb2dbaa00d09e86e8cefb7cd88b3e5961b6f274` (6 tips): includes relative scale, first-observation initialization and overflow-resistant blend, but no surprise-streak acceleration. This is a material policy difference from donor, not a duplicate.
- `df20f86de3a9427a53f6ffef826ba82efee5c56b` (one shared tip/27 refs): clamps [0,1], uses absolute bounded error and recent update, lacks scale normalization/first-value initialization; its finite-input check happens after obtaining the map entry, so invalid input can create an empty metric record.

## 5. Five review passes
1. **Correctness/semantics:** exact 14 alternate blobs compared with candidate/donor; policies and feature deltas traced; no “newer branch is better” inference.
2. **Build/test/CI:** source and existing CMake/reachability reports cross-referenced; no alternate version built or tested in this audit.
3. **Security/trust/persistence:** evaluator authenticity, simulation policy, isolation, feedback loss/saturation, serialization identity and numeric domains reviewed; no exploit/fault injection.
4. **Cognition/JARVIS/human grounding:** causal association is still observational; adaptation is numeric error correction; runtime closed-loop action-feedback adds usefulness but not grounded sensors, independent verifier or real-world actuator safety.
5. **Hostile review:** source variants have competing contracts; exact branch/blob/tip identity recorded, not authority. No implementation chosen or closure claim.

## Disposition
All four paths are PARTIAL evidence only. Exact alternate content/branch owner metadata is reconciled for these 14 blobs. Remaining historical versions, complete consumer/build/test edges, provenance/authority/retention, independent tests and trust-boundary acceptance remain OPEN. No baseline selection, adoption, retirement or deletion.


## Behavioral test-contract comparison (source only)

- `association_causality_phase5_suite.cpp`: candidate blob `d520025258805b02c1b3fbb2dbebe32e01562fbf` (56 lines); donor blob `0d31349857e85a019467e9864bbe6625a6ecdef7` (160 lines). Candidate asserts causal prediction after one transition with initial strength ≥0.5. Donor asserts first transition is below threshold/no prediction, then repeated evidence produces prediction, plus bounded depth, contradiction weakening, contextual associations/concepts, prediction confidence and replay. Neither test directly proves an intervention or tests the alternate stable-effect filter/typed codec delimiter and nonfinite cases.
- `learning_adaptation_phase8_suite.cpp`: candidate `79cb7b8146686b35273628de213d33edd4328cff` (2,594 chars); donor `59859480a6d09aaab70eaf09ffc94c731484d2ff` (8,590 chars). Donor tests recency error, environmental change reducing confidence, persistence, and extreme finite numeric values with overflow-safe blending; candidate uses bounded [0,1] and omits the extreme/unbounded/change-response contract. Source assertions only, no test execution.
- `evolution_brain_integration_suite.cpp`: candidate `3164cbc19bfb056cdccfdd58f0be047226d41a86` (1,600 chars); donor `59d7dd68c42eea18d488d8e5e6aa9f7a9a327ded` (15,929 chars). Donor tests isolated experiment attestation, missing evaluation rejection, equal/subthreshold/mismatched evaluation, adoption rollback/compensation, journal replay, and persisted fail-closed state. Candidate's shorter test asserts proposal adoption and basic rollback but omits those negative/trust-boundary scenarios. Donor suite does not independently establish trusted-evaluator digest binding; that stricter alternate gate version needs separate tests.

These candidate/donor test differences reinforce that alternate source contracts are not interchangeable. The current Native Brain Build workflow did not run CTest; the assertions remain source-inspected evidence only.
