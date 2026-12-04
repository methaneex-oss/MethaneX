# DF-02 Affective State, Appraisal Learning, and Brain Integration Adjudication — 2026-11-30

## Scope and pinned ref
The affective learning/state subsystem is candidate-absent in PR #192 and present in PR #97. This is an additive donor lineage; absence in the candidate does not establish donor authority. Audit-only source/API/test/CMake/consumer review. No runtime edits, adoption, retirement, deletion, baseline selection, merge/rebase/retarget, gate or Foundation acceptance.

PR #97 ref: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.

## Exact blob inventory
| Path | PR #97 blob |
|---|---|
| `include/jarvis/core/affective_learning.hpp` | `fa06043dc481336ba544247f365d37f5476a0651` |
| `src/affective_learning.cpp` | `dd1735a10871512691d4b518d1ce45246c80f708` |
| `include/jarvis/core/affective_state.hpp` | `f63da2e0060938864bf434012d0b3b4d74fa5f29` |
| `src/affective_state.cpp` | `563a61cd8f6440f78a084f76a799b2c84bdd6813` |
| `src/brain_affective_planning.cpp` | `2a9406257c23f3a66a64071842be7d6448799406` |
| `tests/affective_learning_suite.cpp` | `bfbbca315c60c9b1c941dbc553a0cabba304581c` |
| `tests/affective_state_suite.cpp` | `3956eec2ed9885e80ada1d038de6c581338b8f8c` |
| `tests/affective_planning_suite.cpp` | `32e5f04cfb6e4764cb205744266375367228bedf` |
| `tests/affective_decision_learning_suite.cpp` | `920ddcbc8a422783bb8724093afd952cc885e6b6` |
| `tests/CMakeLists.txt` | `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261` |

The `affective_learning.cpp` TU is intentionally a stable compilation boundary; implementation is header-only. Donor CMake registers eight affective-related test executables/CTest targets, including the inspected state, learning, evidence, goal-outcome, planning, decision, Brain-decision and affective-decision-learning suites. Candidate CMake lacks the donor affective suite registrations.

## Model/API semantics
AffectiveState stores five continuous dimensions: valence [-1,1], arousal, uncertainty, tension and stability [0,1], plus update count. AffectiveSignal carries outcome, prediction error, novelty, salience, uncertainty, confidence and a distinct tension-error channel. State update sanitizes inputs/weights, clamps dt to [0,60], uses a bounded integration factor, normalized weighted signals and exponentially retained uncertainty/tension. Decay applies different time constants. Restore sanitizes values but preserves update count.

AffectiveLearningModel learns six sensitivity weights from explicit consequence evidence: outcome, prediction-error, novelty, salience, uncertainty and tension-error. It tracks mean absolute consequence error and derives a bounded learning-rate scale (0.5–1.5); confidence in appraisal is (1-\text{MAE}). Evidence relevance weights salience, novelty, confidence and uncertainty. Sensitivity updates are bounded [0,2]. The model does not map named emotions to action rules; appraisal weights modulate continuous channels.

## Brain event integration and behavioral tests
Replay of explicit `affective_learning` records deduplicates by source action sequence and updates appraisal learner. The event-observation path modulates raw signals through learned appraisal before affective-state update; non-action-outcome events also feed compatibility learning. Affective state and appraisal influence attention, memory consolidation, intent, planning and decision pathways. The affective-planning Brain APIs pass learned-weight-modulated valence/arousal/uncertainty/tension/stability to planner/decision; developmental evidence additionally adjusts action utility by context similarity/confidence.

Tests inspected assert:
- repeated poor vs accurate consequence evidence changes appraisal/calibration/influence confidence in distinct directions;
- learned weights modulate future signals, including a separate tension channel;
- state update and decay behavior, restoration clamps;
- affected plan/action score changes from calm to activated state;
- affective evidence increases memory consolidation/salience;
- attention weights and decision context change after repeated experience;
- replay/reconstruction preserves appraisal, calibration, affective state and attention;
- explicit and legacy evidence paths are exercised.

These tests are source assertions only; no native CTest executed here.

## Gaps / risks
1. The model is low-dimensional heuristic appraisal, not a biologically or sensor-grounded affect system; no physiological/embodied calibration or user-specific semantic ground truth.
2. Appraisal sensitivities are learned with bounded scalar gradient-like updates; no independent validation set, uncertainty interval, causality attribution, cross-context separation or robust statistical calibration.
3. `consequence_error` is clamped to [-1,1], so true signed differences outside that range saturate; scale/units must be normalized before evidence enters.
4. Context dependence is not intrinsic to AffectiveLearningModel; global learned sensitivities can conflate different domains/tasks. Event fields are clamped/sanitized but evidence provenance/authenticity is handled elsewhere.
5. The legacy adapter reconstructs expected consequence from observed utility and error sign/magnitude. It is compatibility behavior, not equivalent to explicit expected/actual evidence and should not be mistaken for direct calibration.
6. State update counts increment on calls (even dt=0); decay does not increment them. The counter's semantics should be documented before treating it as elapsed experience.
7. Affective learning/state is reconstructed by replay, not separately persisted as an independent snapshot. Replay idempotency and source-event provenance are critical; current tests cover ordinary reconstruction, not tampered journals, truncation or duplicate conflicting source sequences.
8. Tests do not establish that affective dimensions are calibrated, reduce harmful actions under adversarially conflicting inputs, or improve externally measured task outcomes. Decision/planning uses the dimensions as heuristic modulations.

## Five distinct review passes
1. **Correctness/semantics:** equations, bounds, replay event paths, compatibility adapter, distinct tension channel and behavioral assertions inspected.
2. **Build/test/reproducibility:** CMake registrations verified; no native CTest. Current CI build is Configure+Build only and does not establish these test results.
3. **Security/trust/persistence:** source-sequence dedup, replay-derived state, bounded event fields and tamper/truncation gaps examined.
4. **Cognition/MCU JARVIS:** useful continuous appraisal feedback and meta-calibration, but no sensor grounding or calibrated causal emotional intelligence; heuristics must not be presented as human-like emotion.
5. **Hostile review:** feature presence and tests are not capability acceptance. No candidate baseline or donor authority; no independent reviewer; adversarial journal/scale/context tests missing.

## Disposition
Affective cohort PARTIAL/OPEN. Donor-only source/API/test/CMake/consumer evidence indexed. Owner/authority, retention, provenance authenticity, reverse-consumer completeness, independent review and native tests remain unresolved. No donor selection/adoption implied.
