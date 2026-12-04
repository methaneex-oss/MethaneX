# DF-02 Affective and DLT-002 Behavioral Test-Contract Adjudication — 2026-11-30

## Exact lineage
All six source/test paths in this cohort are donor-only in frozen candidate PR #192 `caf87986dfea7aca75728818651c8687e9f5faf0`, present in PR #97 donor `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`. Candidate tests are absent at the frozen candidate ref. CMake donor test graph blob: `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261`; candidate CMake blob: `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3`. Audit only.

## Exact blobs
| Path | Donor blob |
|---|---|
| `affective_brain_decision_suite.cpp` | `9ff9c0480fa34fa4f5600e514af419b2bbc79765` |
| `affective_decision_suite.cpp` | `982b11e117b8f59cce3719a5253cb52e96304c0d` |
| `affective_evidence_suite.cpp` | `c8a401cab1a29d57506f990043a1f82536fd9029` |
| `affective_state_model_suite.cpp` | `29f15bdd1a5d55afd5170a9d21bc3572befc97f0` |
| `dlt_002_long_run.cpp` | `cbd80951c2f331fa4893c1805fff45a4035d5d24` |
| `dlt_002_persistence.cpp` | `d818a75cff936bffc8a383e032302f51ac8a1034` |

## Affective test semantics and coverage
- Brain decision suite: establishes neutral/affected choice, salience propagation, finite affect dimensions, action callback failure consequence, and replay affecting subsequent choice. However, the assessment is constructed as permitted; it is not an authorization negative test.
- Decision suite: tests an unstable context preferring reversible action. Positive affect context only asserts rank count and finite score; it does not assert that the action ranking or score materially changes from the negative/unstable state.
- Evidence suite: checks prediction outcome feedback, activated experience's salience, reliability-vs-uncertainty without valence, appraisal bounds, replayed affect and salience. It does not establish calibration on held-out outcomes or robustness to forged evidence.
- State-model suite: checks sign/direction, decay and restore clamping. Despite the spec's non-finite requirement, no NaN/Inf input assertion appears in this suite. It is not proof of finite-input robustness.
- Donor CMake registers these suites; frozen candidate CMake does not. Registration does not establish execution. Current CI #2992 only Configure+Build; no CTest.

## DLT-002 persistence behavioral contract
- The training fixture creates 60 synthetic verified action outcomes across clear/flooded/tunnel contexts, reverses clear-context consequences, and asserts actual action choice changes while flooded/tunnel mappings remain context-local. It also checks prediction-feedback resolution and affective calibration.
- The verify mode is invoked as a separate OS process by the workflow, reconstructs the journal, and reasserts the revised context behavior. This is stronger than an in-process replay check and supports a bounded synthetic persistence claim.
- **Destructive path risk:** `train` mode unconditionally removes the supplied journal and `.meta` before training. The workflow currently passes a fresh runner-temporary path, so its use is controlled, but the executable itself is not safe for arbitrary pre-existing user paths. It should refuse overwrite or require an explicit destructive flag. No source change authorized.
- The long-run runner maps six time-based phases (baseline, flooded, tunnel, clear reversal, unseen canyon probe, flooded reversal), uses 20% outcome noise and partial observations, offers feedback-enabled and no-feedback modes, records metrics and checks that action-consequence predictions resolve when feedback is enabled. It refuses to overwrite output files/journal.
- Execution completion is not a learning pass: the runner does not impose an externally justified minimum decision accuracy, reversal speed, transfer threshold or statistical confidence. It reports such metrics. A single fixed-seed run is not sufficient to validate generalization; a matched feedback/no-feedback comparison and varied seeds/held-out environments are needed for stronger evidence.

## Five distinct review passes
1. **Correctness/semantics:** asserted behaviors and test gaps inspected; source assertions are not execution.
2. **Build/test/reproducibility:** CMake registration and candidate/donor test graph divergence checked; no CTest run; current CI run #2992 Configure+Build only.
3. **Security/trust/persistence:** arbitrary-path destructive journal deletion in train mode; test fixture's authorization is stubbed permissive; replay/feedback checks limited to synthetic inputs.
4. **Cognition/JARVIS/human grounding:** controlled reversal and context preservation are relevant measurable behavior, but the environment supplies simple labels, actions, consequences and controlled conditions; not sensory grounding or broad intelligence.
5. **Hostile reviewer:** trial COMPLETED does not imply capability PASS; finite dimensions tested in some suites, but no nonfinite state-model test; positive affect does not show ranking change; no independent test execution.

## Disposition
All six test paths semantically source-inspected and indexed as PARTIAL evidence, but remain OPEN pending native test execution, independent verification, authority/retention mapping, and resolution of destructive-path/coverage concerns. Donor-only source does not establish adoption authority. No implementation changed.
