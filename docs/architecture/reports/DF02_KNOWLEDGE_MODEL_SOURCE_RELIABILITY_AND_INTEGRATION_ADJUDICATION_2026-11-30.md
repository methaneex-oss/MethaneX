# DF-02 Knowledge Model Reliability and Brain Integration Adjudication — 2026-11-30

## Scope
Audit-only exact candidate/donor/third-lineage source, API, test, CMake and consumer comparison. No runtime edits, adoption, retirement, deletion, baseline selection, merge/rebase/retarget, gate or Foundation acceptance.

Refs: candidate PR #192 frozen `caf87986dfea7aca75728818651c8687e9f5faf0`; donor PR #97 frozen `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`; e737 alternate `e737cae7`.

## Exact blob inventory
| Path | Candidate blob | Donor/e737 blob |
|---|---|---|
| `include/jarvis/core/knowledge.hpp` | `50eb1113a4569c3de05489c421d1cabb1437733d` | `3da0d2059331af405bbb0ba98c61308ead99c405` |
| `src/knowledge.cpp` | `25ecf822e6132f576266c1f86a964a227c7fb75f` | `21de8abbcd4426cb4ead70cb089e7d7c4ed0e81a` |
| `tests/knowledge_memory_phase3_suite.cpp` | `f796977fd116418b3cf0a5f9c8d33ed7a48f811e` | `e33b9813edbfaf02a91a3f94988f5c7a54ceed8f` |
| `tests/CMakeLists.txt` | `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3` | `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261` |
| `src/brain.cpp` | `e9f3758fcc9c0e89b7280ce376db9033d547682d` | `dec9e5442b3ca4b81a7879855c6146b2619934cc` |

The e737 knowledge header/source/test/CMake are byte-identical to donor versions in this fetch. Candidate and donor test target/CTest registration for `jarvis_knowledge_memory_phase3_suite` are equivalent.

## Model semantics: capability boundary
KnowledgeModel stores only a per-source `KnowledgeMetric` (running arithmetic mean reliability and observation count). `Evidence/KnowledgeEvidence.key` and `.value` are not retained or used by the metric; they are discarded by `assimilate` after the source metric update. The API has no fact retrieval, source/key association query, contextual calibration, contradiction handling, forgetting, provenance record, or persistence contract. `score_source` only folds a boolean correctness value into the same source average.

The source-level averaging is mathematically straightforward but unweighted by evidence quality/uncertainty, time, context, dependency or correlated observations. Repeated observations from one source can dominate by count. It is not a robust evidence aggregation scheme by itself.

No explicit validation rejects empty source/key or non-finite reliability. In C++, `std::clamp` does not sanitize NaN; comparisons against NaN are false, so NaN may be returned/retained and contaminate the metric. No tests cover NaN, infinities, invalid identifiers or extreme observation count behavior.

## Brain integration and semantic difference
Candidate Brain replay (`brain.cpp` blob above, around the learning-event processing) iterates the event's unordered data map, selects the first non-`reliability` key, and calls KnowledgeModel.assimilate. Thus event metadata or another field can be selected as evidence, and which item is selected can depend on unordered iteration order. The returned source reliability is ignored by downstream belief/world updates; those use the event reliability directly.

Donor Brain uses an explicit `evidence_key`/`evidence_value` payload when present, and has a backward-compatibility fallback that excludes reliability, salience, novelty, confidence, evidence payload fields and source-action sequence before selecting one fact. It avoids metadata contamination and nondeterministic first-key selection for the explicit payload path. It still assimilates one evidence fact per event into a source-only reliability metric; the metric return value is not used to weight downstream belief, world, causal, association, decision or action behavior in the inspected code.

Brain owns a `KnowledgeModel knowledge_` member. The knowledge metric itself is not separately persisted; it can be reconstructed only if Brain's event replay re-executes assimilation on relevant learning events. No standalone durability or migration contract was found for this component.

## Tests and build registration
Candidate/donor/e737 all register the same executable and CTest name, `jarvis_knowledge_memory_phase3_suite`. The suite checks source metric arithmetic after two assimilations and two binary source scores, including bounds. It does not test:
- that knowledge key/value are retained or queryable (there is no API for this);
- source reliability affecting downstream decisions/behavior;
- deterministic evidence-key selection from multi-field event data;
- explicit evidence payload vs metadata fallback;
- NaN/Inf or empty identifier validation;
- context-specific reliability, correlated evidence, decay, conflict/contradiction or persistence recovery.

The suite source is a test contract only. It was not executed in this session.

## Findings / disposition
1. The `KnowledgeModel` is a narrow source-reliability accumulator, not a knowledge representation or adaptive evidence engine.
2. Candidate integration can select an arbitrary first non-reliability event field; donor's explicit evidence payload is a genuine semantic improvement, but fallback remains heuristic.
3. The source metric is observational: the inspected Brain path ignores its returned reliability. It is not demonstrated to influence behavior.
4. Evidence identity/value are not retained in the model; provenance and retrieval of knowledge claims are absent at this abstraction.
5. Numeric validation is insufficient for nonfinite reliability.
6. Tests are limited to average calculation and source-score updates; no behavioral or persistence test proves a knowledge capability.

Status: PARTIAL / OPEN. Existing broader Knowledge/Adaptation/Representation/Reflection cohort remains a pointer, not semantic closure. Per-path authority/owner, retention, reverse consumers, and independent scrutiny remain unresolved.

## Five distinct review passes
1. **Correctness/semantics:** candidate and donor/e737 exact source; API delta is type rename and Brain event contract, not richer model algorithm. Verified that metric averages source reliability and does not store key/value.
2. **Build/test/CI:** CMake executable and CTest registration identical in inspected refs. No native build/CTest/static analysis; verification blocked.
3. **Security/trust/persistence:** metadata can contaminate candidate's selected fact; explicit donor evidence reduces ambiguity but no validation/integrity or independent provenance verification in KnowledgeModel. Model metric lacks standalone persistence.
4. **Cognition/MCU JARVIS:** a Stark-grade system would need evidence claims, context, retrieval, confidence calibration, contradiction resolution and measured feedback affecting decisions. This implementation records a source average, but the metric is not connected to behavior; it is scaffolding, not demonstrated knowledge or adaptive cognition.
5. **Hostile review:** rejected claims that this cohort proves “knowledge learning.” The only directly tested behavior is arithmetic source reliability. No unsupported closure claim.

No runtime source correction is authorized by the audit-only scope. This finding requires future technical design/implementation authorization, not donor adoption by implication.
