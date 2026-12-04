# DF-02 Reasoning Engine Forward-Chain Conflict and Evidence Adjudication — 2026-11-30

## Scope and refs
Audit-only exact candidate/donor/e737 comparison for reasoning API, implementation, tests, CMake registration and CognitiveCycle consumer. No runtime/source changes, adoption, retirement, deletion, baseline selection, merge/rebase/retarget, gate or Foundation acceptance.

- Candidate: PR #192 frozen `caf87986dfea7aca75728818651c8687e9f5faf0`.
- Donor: PR #97 frozen `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.
- e737 alternate: `e737cae7`.

## Exact blob inventory
| Path | Candidate | Donor/e737 |
|---|---|---|
| `include/jarvis/core/reasoning.hpp` | `5c6f82797d4f5052ad5d71a25624de192a2c87d9` | same `5c6f82797d4f5052ad5d71a25624de192a2c87d9` |
| `src/reasoning.cpp` | `feec78b2e8a1f2b0b58733fd509e4e5a750258fc` | `18bf2facc9f95c6bd2e8d9a559a0e5b1c5ae06e1` |
| `tests/reasoning_architecture_suite.cpp` | `a7119afd091e045d6294aa1b15c20de349ed6a1c` | `ceb6d471b3283f4a89fe243ac3c9e79f52f137a2` |
| `tests/CMakeLists.txt` | `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3` | `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261` |
| `src/cognitive_cycle.cpp` | `3df14c552f2048b0394dc362f7ee7a654a93fb32` | `f191dd610d6cbe1621756c35e7c13af2054a7266` |

The e737 reasoning implementation/test and donor versions are byte-identical in the fetched refs. The test target and CTest registration are identical across candidate/donor.

## Semantic delta
Candidate parses legacy `key=value` causal-link sides locally, using delimiter-based parsing and numeric/string coercion. Donor/e737 use the typed versioned `causal_link_codec` and preserve legacy `key=value` compatibility while rejecting malformed versioned encodings. Donor inference additionally excludes disputed beliefs as authoritative premises and propagates confidence as min(premise confidence, link strength); candidate conclusions use only link strength and do not have the disputed-premise gate. Donor `solve` also reports minimum confidence across authoritative premises when no new conclusion is derived, whereas candidate reports confidence 1.0 for a consistent no-new-conclusion case regardless of premise confidence.

Donor/e737 tests add a disputed-premise non-inference case, confidence propagation, typed delimiter-bearing key/value roundtrip, legacy decode and malformed versioned-side rejection. These are meaningful semantic improvements.

## Exact algorithmic gap: conflicting effects are order-dependent
The candidate and donor/e737 forward-chaining loop snapshot the current known facts at each step, collect all links whose causes match that snapshot and whose effect key is not already known, then insert frontier conclusions into the known map using first-successful `emplace`. If two eligible links in the same step derive the same effect key with different values, both enter the frontier; insertion accepts the first and silently drops the second. The selected value/confidence depends on causal-link vector order. The reasoning engine does not mark the derived conflict disputed, report a contradiction, or reconcile support/confidence across the competing links. `consistent()` is called on premises by `solve`, not on the generated conclusion frontier.

This is consequential because CognitiveCycle passes Brain causal links directly into ReasoningProblem and then uses the reasoning result in the cycle. A conflicting causal graph can therefore produce an order-dependent conclusion/prediction without an explicit conflict signal.

## Additional semantic limits
- `consistent()` detects conflicting premise values by key but does not incorporate trust/disputed status; disputed premises can still cause `solve` to return a high-confidence contradiction before inference excludes them.
- No explicit finite/range validation for belief confidence or causal strength. Non-finite values can affect clamp/comparison and reported confidence.
- Exact-value matching is deterministic forward chaining, not general reasoning; it lacks uncertainty-aware alternative hypotheses, weighted evidence aggregation, explanation/proof graph, or causal identification.
- Inference has bounded step count but no explicit candidate-count/graph-size bound in this API.
- Tests do not cover same-step conflicting effect values with reversed link order, disputed-premise conflict classification, malformed legacy sides, nonfinite confidence/strength, cyclic graph stress, or inference resource bounds.

## CMake and test boundary
Both candidate/donor test CMake register `jarvis_reasoning_architecture_suite` identically. Source tests are a contract, not execution evidence. No native build/CTest/static analysis was run in this session.

## Five distinct review passes
1. **Correctness/semantics:** exact algorithm examined; first-wins conflict is order-sensitive; candidate/donor semantic deltas and missing conflict tests traced.
2. **Build/test/reproducibility:** CMake target/CTest registration reconciled; test blobs fetched; execution blocked.
3. **Trust/security/integrity:** disputed evidence, malformed codecs and nonfinite numeric fields assessed; disputed premise conflict can overstate contradiction confidence; no source validation.
4. **Cognition/MCU JARVIS:** deterministic causal-link chaining is a narrow inference primitive, not robust reasoning. A useful real JARVIS must detect competing predictions, preserve uncertainty, explain evidence and avoid silent order-dependent conclusions.
5. **Hostile review:** challenged donor claims of fully conflict-safe inference. No test covers competing same-key conclusions; no behavioral execution claimed.

## Disposition
Status PARTIAL / OPEN. Exact source/API/test/CMake and CognitiveCycle consumer comparison completed. Owner/authority, retention, full reverse-consumer and independent review remain unresolved. No runtime change or donor selection implied.


## CognitiveCycle integration delta (exact source and test)

- Candidate `cognitive_cycle.cpp` blob `3df14c552f2048b0394dc362f7ee7a654a93fb32`; donor/e737 blob `f191dd610d6cbe1621756c35e7c13af2054a7266`. Candidate computes and stores `context.reasoning`, but forward simulation receives `context.beliefs` only. Reasoning conclusions are therefore diagnostic/context output and do not influence the prediction assumptions in this path. Donor/e737 explicitly selects valid reasoning conclusions as simulation assumptions (falling back to observed beliefs if reasoning is invalid/empty), so supported deductions can feed forward prediction.
- Candidate/donor cognitive-cycle test blobs: `38ff2c7d6e851b4745e9dc7c01f968b7245400a2` and `3e762cdec8b27030cf94478a1a68a4605a38c8c5`; target/CTest registration is identical. Donor test includes disputed-observation behavior affecting uncertainty/action choice, but no direct test asserts a reasoning-derived fact changes the simulation prediction compared with candidate behavior. Consumer integration is source-visible, behavior unexecuted.
