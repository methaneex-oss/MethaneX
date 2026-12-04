# DF-02 Decision, Planning and Reasoning Pipeline Variant Adjudication — 2026-11-27

**Scope:** candidate/donor decision and planning source, reasoning variants, and exact architecture-test contracts.  
**Candidate:** PR #192 frozen SHA `caf87986dfea7aca75728818651c8687e9f5faf0`. **Donor:** PR #97 `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.  
**Disposition:** donor integrates affective/contextual factors and disputed-premise handling; public input/policy validation and inference conflict behavior have gaps. Source/test inspection only.

## 1. Exact refs

| Component | Candidate SHA | Donor SHA |
|---|---|---|
| `decision.cpp` | `6a49e0f1f80c3c6b0955ddf98182fc6611c0e84c` | `012025bc2ef66b1b9555b9b9f2b220b49c8d36c4` |
| `planning.cpp` | `aab022b7cbc06f380413395757d590b56a1f3a20` | `9fcc2317e5acf0bfc24865a89eb9a54b80f8a80a` |
| `reasoning.cpp` | `feec78b2e8a1f2b0b58733fd509e4e5a750258fc` | `18bf2facc9f95c6bd2e8d9a559a0e5b1c5ae06e1` |
| decision/planning test | `16934f99898c3ffffcf5ac04a7a031e0845da050` | `3ed85a1acc55f47eb266599d809525ef08ba0b11` |
| reasoning test | candidate test path is alternate | `ceb6d471b3283f4a89fe243ac3c9e79f52f137a2` |

Reasoning source has one additional alternate `9ac7806cf7a68e3abd4a1da56e0d3da44ba5c5da`. Full owner and test-history details remain in the frozen artifact.

## 2. Candidate/donor behavior

- **Decision:** candidate scores utility/value, goal, plan, uncertainty, threat, risk and resource. Donor adds affective valence/arousal/uncertainty/tension/stability, signed expected consequence, urgency, reversibility and safer context modulation. Context-wide bonuses modulate expected value rather than adding a shared score that could make harmful actions pass thresholds. Inputs/action weights are finite-normalized; stable name tie-break.
- **Planning:** donor adds affective utility/reversibility/risk modifiers. It ranks candidate actions and builds a bounded horizon; the plan's summary expected value is a sum of nonnegative action expected values, and risk is accumulated as risk×(1−reversibility), capped at 1.
- **Reasoning:** donor accepts typed/legacy causal-link sides, ignores disputed premises for deduction, propagates minimum premise/link confidence and bounded-depth inference. Contradictory premises are detected by same key/different Scalar values.

## 3. Source-derived gaps

1. **Planning policy finite validation:** action/context values are sanitized, but policy weights are used directly in `score_action`. A caller-supplied NaN/Inf weight can produce nonfinite scores. The stable-sort comparator `score(a) > score(b)` may no longer satisfy strict weak ordering with NaN, so ordering behavior is not defined reliably. No policy validation/fuzz regression located.
2. **Plan-value accounting:** plan summary sums only nonnegative expected values. A negative expected-value action contributes zero rather than its negative value, so a multi-step plan can overstate aggregate expected value. This may be a deliberate benefit-only summary, but the field is named expected value and its contract needs clarity.
3. **Reasoning link strength:** reasoning skips links only when `strength <= 0`; it does not reject nonfinite strength. NaN passes the comparison and `std::clamp(NaN)` remains NaN; `std::min(cause_confidence, NaN)` can return the cause confidence, effectively treating malformed link strength as acceptable evidence. Infinity clamps to 1.0. 
4. **Premise confidence:** disputed premise filtering is present, but confidence values are clamped without explicit finite validation; NaN can propagate into result confidence. 
5. **Inferred conflicts:** multiple causal links can infer different values for the same effect key in a frontier. First link order wins through map insertion; no explicit conflict/dispute generation or order-independent resolution. Duplicate same-key premises with different confidence overwrite in `known`, making confidence input-order-dependent.
6. **Expected value/risk normalization:** plan risk is capped after summation; expected value is not bounded and does not include negative values. Decision/plan score fields use different formulas and should not be interpreted as calibrated probabilities.

## 4. Test contract

Donor decision/planning architecture suite is only 23 lines versus the candidate's 123-line suite; donor's broader coverage is distributed to affective and integration suites, but a full test-suite mapping is not completed. Donor reasoning suite asserts:
- contradictory same-key premises;
- disputed premise does not authorize deduction;
- two-hop inference and confidence propagation;
- bounded max steps;
- typed delimiter-bearing key/string values;
- legacy decoding and malformed V2 rejection.

No inspected reasoning tests cover NaN/Inf link strength, NaN premise confidence, conflicting inferred effects/link order, duplicate-premise confidence ordering, or nonfinite planning-policy weights. No native tests executed.

## 5. Five review lenses

1. **Semantics:** affective decision/planning integration and disputed premise handling compared.
2. **Build/test:** exact donor test source inspected; wider test mapping and execution incomplete.
3. **Integrity:** malformed numerical weights/links and order-dependent conflicts remain.
4. **Cognition:** scores and inference are bounded mechanisms, not calibrated probabilities or causal certainty.
5. **Hostile review:** score names/expected-value summary are qualified; no source preference/acceptance.

## 6. Open obligations / disposition

| Item | State |
|---|---|
| Candidate/donor decision/planning/reasoning source | Compared |
| Affective decision/planning delta | Source inspected |
| Reasoning disputed premise/codec behavior | Test source inspected |
| Policy/link/premise nonfinite validation | Gaps identified |
| Conflicting inference order independence | Open |
| Full consumers/authority/retention | Open |
| Native tests | Not performed |
| DF-02 | OPEN |

Decision/planning/reasoning remain **OPEN / NO AUTHORITY DECISION**. No source selected/adopted/retired/deleted; no DF-02 closure, Foundation clearance or Stage A authorization.


## Exact source/API/test/CMake and consumer verification addendum — 2026-11-30

### Exact source blob and API mapping
- PR #192 (confirmed current PR head `25265f88f96a42d6e797d04c27ead0a076a378f4`): decision `6a49e0f1f80c3c6b0955ddf98182fc6611c0e84c`; planning `aab022b7cbc06f380413395757d590b56a1f3a20`; decision/planning suite `16934f99898c3ffffcf5ac04a7a031e0845da050`; Brain `e9f3758fcc9c0e89b7280ce376db9033d547682d`.
- PR #97: decision `012025bc2ef66b1b9555b9b9f2b220b49c8d36c4`; planning `9fcc2317e5acf0bfc24865a89eb9a54b80f8a80a`; suite `3ed85a1acc55f47eb266599d809525ef08ba0b11`; Brain `dec9e5442b3ca4b81a7879855c6146b2619934cc`.
- API delta adds affective valence/arousal/uncertainty/tension/stability and policy weights/threshold dimensions in DecisionPolicy/PlanningPolicy and context structures. PR #97 source introduces signed consequence utility and stability/affective-risk modulation.

### Confirmed decision-score semantic correction
PR #97 computes consequence as signed expected utility, so beneficial consequence can raise score instead of being treated as an unconditional penalty. Goal/plan contextual terms multiply expected value rather than add shared score bonuses, preventing a positive context-wide bonus from making every harmful action pass an absolute act threshold. Reversibility reduces risk exposure but leaves 50% of nominal risk even at full reversibility; tension adds risk penalty. Classification prioritizes threat+risk escalation, then uncertainty clarification, then reject/act/defer thresholds. Deterministic action-name tie-breaking remains.

### Planning implementation gap confirmed
PR #97 planning adds affective utility, uncertainty, tension/risk and stability modulation; it uses effective risk = risk*(1-0.5*reversibility). However, unlike DecisionEngine, Planner score directly multiplies raw PlanningPolicy weights. The policy setter accepts any values and does not validate. A NaN/Inf weight can make scores nonfinite; comparator `score(a)>score(b)` can fail strict-weak-order assumptions when NaN appears. Cost/budget ratio can overflow for extreme finite inputs. Plan expected-value summary still sums only nonnegative action values and can overstate by omitting negative values; summation can overflow. These fields are heuristic score summaries, not calibrated utility/risk probabilities.

### Exact test contract and gaps
- PR #192 decision/planning test: 124 lines, broad ranking/utility/context/clarify/escalate/reject/tie/budget/horizon plus nonfinite action values; CMake registers the executable and CTest.
- PR #97 decision/planning suite: 24 compressed lines and much less standalone coverage; some coverage is in other affective/integration suites. CMake target/CTest name registration is present.
- Neither inspected suite directly checks NaN policy weights in Planner, extreme cost/budget division, negative action values in aggregate plan.expected_value, expected-value summation overflow, or strict-order behavior under corrupted policy weights. No native test was run.

### Brain consumer trace
Brain::choose derives eligible goals -> intent -> strategy/planning context -> Planner build(horizon=1) -> copies plan expected_value/risk/resource/uncertainty/threat/deadline/goal context -> DecisionEngine::decide(actions, context). This confirms plan summary feeds decisions. The exposed Brain::plan APIs independently invoke Planner. The inspected path ranks candidate actions; it does not itself execute selected actions or establish outcome feedback. Authorization/execution boundary remains in other components and must not be conflated with decision ranking.

### Five focused review passes
1. Correctness: traced action score, classification priority and planning aggregate semantics against both variants; confirmed signed-consequence and contextual-modulation improvements.
2. Build/test/CI: test targets and CTest registration verified; build #2961 success is Configure+Build only; no CTest.
3. Security/failure: nonfinite policy weights, ratio overflow, aggregate overflow and invalid comparator assumptions; planner lacks decision engine's weight sanitization.
4. Cognition: affect dimensions modulate action utility/risk but are heuristic inputs, not grounded appraisal or learned calibration. MCU JARVIS benchmark: useful context sensitivity, but planner score safety and calibrated uncertainty still unproven.
5. Hostile review: rejected assertions that affective planning is safe/robust or that tests demonstrate behavior. Policy-corruption and edge numeric tests are absent; no independent review.

Status remains PARTIAL/OPEN. This addendum is source/API/test/CMake/consumer evidence only; no runtime edit or donor adoption.
