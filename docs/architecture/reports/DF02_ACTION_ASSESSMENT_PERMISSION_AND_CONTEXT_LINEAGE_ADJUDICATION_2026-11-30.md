# DF-02 Action Assessment, Permission Semantics, and Context Lineage Adjudication — 2026-11-30

## Scope and pinned refs
Audit-only ActionModel source/API/test/CMake and Brain API consumer comparison. No runtime edits, donor adoption, retirement, deletion, baseline selection, merge/rebase/retarget, gate or Foundation acceptance.

- PR #192: `25265f88f96a42d6e797d04c27ead0a076a378f4`.
- PR #97: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.

## Exact blob mapping
| Path | PR #192 | PR #97 |
|---|---|---|
| `include/jarvis/core/action_model.hpp` | `6a3b1720d5b58630faf320ba1e3c082cb417b7a9` | `a4e67038e57eb7637e53a532b8da62f2d0f68727` |
| `src/action_model.cpp` | `1da9e70b4d0716ae6ee7ff2110b28424f094d6df` | same `1da9e70b4d0716ae6ee7ff2110b28424f094d6df` |
| `tests/action_model_architecture_suite.cpp` | `24f419a4ff469995bbc5961974c7ee3b869c9911` | `e2e0ecf121ab866f5793bb63c2f605ec5f68dafa` |
| `tests/CMakeLists.txt` | `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3` | `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261` |

The implementation is byte-identical across PR #192 and #97. PR #97 API adds `ActionAssessment::developmental_context` to carry context into outcome learning, but `ActionModel::assess` does not assign/populate it; it remains empty. No inspected call site fills the field. The source addition is currently a data-contract placeholder, not functioning context capture.

## Actual assessment semantics
- Sanitizes maximum risk and action risk to [0,1]. Confidence is `(1-risk) * (score >= 0 ? 1 : 0)`: binary score-sign plus inverse risk, not calibrated decision confidence.
- Exceeds maximum risk -> reject; require-reversible and reversibility below 1 -> clarify; confidence >=0.75 -> execute and permitted=true; otherwise recommend.
- Constraints are caller supplied; NaN maximum risk sanitizes to 0. No user/agent authorization, permission identity, provenance, execution capability, context validation or consequence prediction is checked by this model.
- The model outputs an assessment/disposition. It does not execute. Brain API `assess_actions` simply calls this model; actual action/capability execution is a separate boundary. Do not equate `permitted` here with authorization to perform a real-world action.
- The `require_reversible` condition requires reversibility exactly 1 after normalization, not merely a high threshold; that is conservative but needs a clear contract.
- Confidence can reach 0.9 for low-risk actions solely because score is nonnegative; negative score always zeroes it, regardless of other uncertainty. The rule ignores action expected-value magnitude, decision outcome category, threat, context, external authority and model calibration.

## Tests/build graph
Both variants register `jarvis_action_model_architecture_suite` executable and CTest. PR #192 test is 1,399 bytes; PR #97 test is 1,414 bytes and changes fixture risk/reversibility values but retains the same assertions: safe execute, high-risk reject, negative-score recommend, reversible condition, and NaN boundedness. No tests cover score-sign threshold discontinuity, decision outcome consistency, false/overbroad permission claims, missing developmental_context, constraints identity/provenance, invalid confidence or real execution boundary. Source suite not run in this session.

## Five distinct review passes
1. **Correctness/semantics:** implementation identical; donor field is added but never populated. Confidence/disposition formula traced.
2. **Build/test:** CMake executable and CTest registration confirmed; build #2961 success on PR #203 current predecessor is Configure+Build only; no CTest.
3. **Security/trust/authority:** assessment is not an authorization boundary; caller constraints and action score are not authenticated; `permitted` naming risks overinterpretation. Execution capability boundary remains separate.
4. **Cognition/MCU JARVIS:** deterministic low-risk/positive-score gate is not calibrated confidence or adaptive action competence; no context is carried despite the API field.
5. **Hostile review:** rejected claims that this component authorizes safe execution or records developmental context. The source is unchanged and the added field is currently inert.

## Disposition
Action assessment cohort PARTIAL/OPEN. Exact API, implementation, test, CMake and Brain consumer inspected. Context field is not operational; owner/authority, retention, full reverse-consumer, independent review and native tests remain unresolved. No adoption/selection/closure decision.
