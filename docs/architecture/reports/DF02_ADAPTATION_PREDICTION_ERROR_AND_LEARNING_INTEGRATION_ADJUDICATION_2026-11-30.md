# DF-02 Adaptation, Prediction Error, and Learning Integration Adjudication — 2026-11-30

## Scope and pinned source references
Audit-only semantic comparison of the prediction/adaptation pathway. No runtime edits, adoption, retirement, deletion, baseline selection, merge/rebase/retarget, gate or Foundation acceptance.

- PR #192 source ref: `25265f88f96a42d6e797d04c27ead0a076a378f4` (confirmed same adaptation.cpp blob as frozen candidate `caf87986dfea7aca75728818651c8687e9f5faf0`).
- PR #97 source ref: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.
- Exact source/test refs and blob SHA below. These are source comparisons; no native CTest executed.

## Exact blobs
| Path | PR #192 | PR #97 |
|---|---|---|
| `include/jarvis/core/adaptation.hpp` | `9a2bb897a120f7585286481a6138dc9cb767ac30` | `dec808ad879c9d1e7afc3adb3ae777ee611fadb7` |
| `src/adaptation.cpp` | `7e07a491a5b13379a5719882a834ecc2452a54ef` | `51b91a52c20f71a1be462f660c45bee9199259c3` |
| `src/brain.cpp` | `e9f3758fcc9c0e89b7280ce376db9033d547682d` | `dec9e5442b3ca4b81a7879855c6146b2619934cc` |
| `tests/learning_adaptation_phase8_suite.cpp` | `79cb7b8146686b35273628de213d33edd4328cff` | `59859480a6d09aaab70eaf09ffc94c731484d2ff` |
| `src/learning_loop.cpp` | `bc9a6aaca38d060667bcdf82f2b1a1f72c5936ba` | same `bc9a6aaca38d060667bcdf82f2b1a1f72c5936ba` |
| `tests/learning_loop_architecture_suite.cpp` | `1b01fc772f525619fb635579ccf7831187fee08a` | same `1b01fc772f525619fb635579ccf7831187fee08a` |
| `tests/CMakeLists.txt` | `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3` | `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261` |

Both suites are registered as CMake executables and CTest cases in both variants.

## Semantic differences

### PR #192 adaptation
- Metric estimate is initialized at a generic 0.5 and uses arithmetic running mean of raw actual values.
- Predicted and actual are clamped to [0,1] before calculating error/update. This silently transforms out-of-domain values rather than preserving their domain or rejecting them.
- Mean error is absolute error in bounded unit range.
- Confidence combines long-term mean accuracy with observation-count experience.
- No recency metric, explicit regime-change signal or recent-surprise streak.

### PR #97 adaptation
- First valid actual observation establishes estimate scale/level rather than imposing a 0.5 prior. This is better for non-probability real-valued domains.
- Error normalized by max(1, |prediction|, |actual|), supporting signed and unbounded finite values without raw-difference overflow.
- Keeps long-term mean error and recent-error EMA.
- Uses a consecutive large-surprise streak (threshold error >=0.75) to accelerate updates after 3/4 consecutive surprises. A single isolated surprise does not immediately switch to aggressive updating.
- Confidence uses the lower of long-term and recent accuracy, with an evidence-weighted floor so a highly surprising first observation can still produce nonzero learning confidence.
- Finite-input checks and extreme-double tests are added. Convex blending in long double avoids overflow from opposite-sign near-DBL_MAX subtraction.

This is meaningful technical advancement: the PR #97 adaptation variant is domain-general, more overflow-resistant and responsive to persistent environmental regime change, while retaining a stable estimate and slower response to isolated noise. It is not proof of causal learning, context-conditioned prediction, or model selection.

## Brain outcome provenance and behavioral integration
PR #192 replay maps `prediction_outcome` to latest unresolved prediction by key; does not validate a prediction-sequence reference. The prediction is marked resolved and numeric outcomes update adaptation. `resolve_prediction` directly appends outcome and updates adaptation. Learning outcomes persist through event journal and replay, so the metric is reconstructed from numeric prediction outcome events.

PR #97:
- Adds `valid_prediction_outcome_event`: nonempty key, actual field, matching unresolved prediction, optional positive sequence must match prediction, finite numeric values, error in [0,1], and finite/ranged salience/novelty/utility fields.
- Replay resolves a specific prediction by sequence when supplied; legacy events fall back to latest unresolved matching key. Sequence remains optional for backward compatibility, so legacy records can still be ambiguous if multiple same-key predictions are unresolved.
- `learn_from_prediction` emits prediction sequence, versioned error-model metadata, salience/novelty; uses normalized numeric error for finite numeric values and rejects incompatible categorical mismatch on this API (separate feedback path handles categorical learning).
- Prediction error is unsigned surprise; it does not become positive/negative reward by default. Explicit outcome utility is the signed target when supplied, avoiding false reward inference from a mismatch.
- Outcome replay additionally updates associations, developmental learning and attention. Numeric AdaptationModel is an extra pathway; categorical outcomes can still train these other models.
- New tests cover error consolidation/retrieval, recent error, confidence drop after four repeated environmental reversals, signed/extreme finite values, NaN/Inf rejection, isolated-noise resistance, repeated-surprise acceleration, persistence/reconstruction, and numeric/categorical feedback semantics.

## Remaining weaknesses and risk
1. The AdaptationModel is still per-key and unconditioned: no context, causal attribution, source quality, sample weighting, uncertainty intervals, model alternatives, or explicit drift detection with statistical calibration. Consecutive threshold surprises are a heuristic.
2. The normalized error saturates at 1 for very large relative error. A domain-specific loss function is not configurable; mixed scales/units under one key remain a design risk.
3. The surprise threshold (0.75) and 3/4-run acceleration rates are fixed parameters in implementation; no calibration evidence across domains was supplied.
4. Prediction outcome sequence validation accepts absent sequence for legacy compatibility. Legacy same-key concurrent/unresolved predictions can be resolved ambiguously by key.
5. The event outcome and subsequent evolution_fitness event are appended separately. If the second append fails, learning outcome is recorded and replayed but the returned cycle may not expose complete evolution proposals. This is a partial-operation outcome, not transactional pair persistence.
6. Replay validation verifies shape/ranges and prediction identity but does not cryptographically authenticate the event origin; journal integrity and provenance rely on surrounding persistence mechanisms, which require separate adjudication.
7. Test suite source is not execution evidence. CTest and behavioral execution were not available during this session.

## Five distinct review passes
1. **Correctness/semantics:** exact PR #192 vs #97 source and test delta traced. PR #97 is materially stronger adaptation semantics; learning-loop algorithm itself is identical.
2. **Build/test/CI:** CMake executable and CTest registration verified; build #2961 on current PR #203 HEAD succeeded (Configure+Build only). No CTest run, no sanitizers.
3. **Security/trust/persistence:** outcome validation, optional sequence compatibility, journal replay, two-event partial-write failure, unsigned surprise vs explicit utility and lack of cryptographic event provenance examined.
4. **Cognition/capability realism:** PR #97 demonstrates experience-dependent numeric adaptation and limited change responsiveness; it is not context-aware cognition or robust causal model learning. Real JARVIS needs context attribution, calibrated uncertainty, alternatives, outcome utility and demonstrated action/prediction improvement.
5. **Hostile review:** rejected claims of full adaptation closure. Fixed heuristic thresholds, per-key unconditioned model, sequence-less legacy ambiguity, no executable test and no independent scrutiny remain.

## Disposition
Adaptation cohort status: PARTIAL / OPEN. PR #97 is a stronger implementation lineage in source evidence, but this report does not select or adopt it. Authority/owner, retention, full consumer closure and independent review remain unresolved.
