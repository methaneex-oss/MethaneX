# DF-02 — Learning contradiction and compositional-generalization branch reconciliation

**Date:** 2026-12-02  
**Candidate source snapshot:** `674bf4b273ff9a3f91c6582d50b08ce4bd8fce51`  
**All-ref evidence:** workflow `45466755887`, artifact `14953933984`, SHA-256 `5d49f5bb81f646f295bfb5ea05ff6eb0a775d6933388c18072de0c9768a05ed7`  
**Scope:** Exact source-lineage and exact-tip CI comparison of learning, contradiction and compositional-generalization branches. No code adoption or baseline selection.

## 1. Branch matrix

| Branch | Exact tip | Donor paths | Donor-identical | Candidate-identical | Other variants | Exact-tip CI |
|---|---|---:|---:|---:|---:|---|
| `fix/learning-contradiction-resolution-after-dlt003` | `be848d35d575dc0a6d48052ad1ac5265039c879e` | 159 | 148 | 1 | 11 | Green; native and ASan/UBSan CTest 73/73; TSan success |
| `feat/feature-compositional-learning-20261031` | `8c8889fc225fbefbda27989e06e656aad9bbfd33` | 159 | 150 | 1 | 9 | Green; native and ASan/UBSan CTest 73/73; TSan success |
| `test/learning-mapping-generalization-20261029` | `94d02976ef4bcf36ad2e7a67f53cfc09d7018494` | 159 | 156 | 1 | 3 | Green; native and ASan/UBSan CTest 72/72; TSan success |
| `fix/learning-contradiction-resolution-20261030` | `23196511ab04fe7ec2095a6640ef9691ad07b3f9` | 159 | 158 | 1 | 1 | All five recorded workflows succeeded |
| `fix/learning-layer-review-20261028` | `67fdeb0026ced8218f835b16ffec4534ae69a993` | 159 | 133 | 9 | 18 | Build succeeds; native and sanitizer CTest each fail 6/71; TSan fails |

Donor-identical and candidate-identical are independent flags and may overlap when the donor and candidate blobs are identical. Do not sum these columns as disjoint categories.

Two additional 159-path lines are fully donor-identical rather than later variants: `integration/learning-layer-20261028` at `fb994fed8b1bd39482aafd98110055032e8bc82f` and `fix/learning-review-findings-20261028` at `804497f7458ccd8346332cc0bd63bb0a9313858d`. Both have successful exact-tip CI records; they provide historical donor-line evidence, not later semantic replacements.

## 2. Contradiction-resolution after DLT-003

At `be848d35...`, the branch includes 11 later variants across Brain, Knowledge, causal and developmental test surfaces. The knowledge implementation blob is `c38e0909c220b450502b46fd4a145e63ab6d21a0`; its knowledge test blob is `108e4c07259df599bb7371a2f4b3b497be97f844` (89 assertions).

The KnowledgeModel assessment retains a disputed result when supporting and conflicting evidence origins remain, even when a weighted lead exists. The tests cover calibrated source accuracy, same-origin conflict, supporting/conflicting origin counts and a disputed result without a selected candidate. The developmental-learning implementation blob `dbf5f43271dfa0a3c57236e2faa82eb88d15490d` includes a conservative context-polarity guard: contexts with different polarity should not transfer strategies. It also parses hierarchical context paths and feature/value segments, including older persisted context forms.

Exact-tip evidence:
- [Brain CI 41169020805](https://github.com/methaneex-oss/MethaneX/actions/runs/41169020805): native and ASan/UBSan CTest each record 73/73.
- [ThreadSanitizer 41169020846](https://github.com/methaneex-oss/MethaneX/actions/runs/41169020846), [Native Brain Build 41169020901](https://github.com/methaneex-oss/MethaneX/actions/runs/41169020901) and [JARVIS Brain Tests 41169020837](https://github.com/methaneex-oss/MethaneX/actions/runs/41169020837) succeeded.

## 3. Feature-compositional learning

At `8c8889fc...`, the branch includes the developmental-learning header/source and nine later variants. Its `developmental_learning.cpp` blob is `c9a34d562fa1a20641530daba81bfdc1f3621fee` (564 lines), with context-feature pairing and compositional strategy estimates. The same branch contains the expanded Brain integration and association/causality tests.

Exact-tip native and ASan/UBSan CTest each record 73/73; TSan, native build and JARVIS Brain Tests succeed:
- [Brain CI 41168608767](https://github.com/methaneex-oss/MethaneX/actions/runs/41168608767)
- [ThreadSanitizer 41168609057](https://github.com/methaneex-oss/MethaneX/actions/runs/41168609057)
- [Native Brain Build 41168608797](https://github.com/methaneex-oss/MethaneX/actions/runs/41168608797)
- [JARVIS Brain Tests 41168608770](https://github.com/methaneex-oss/MethaneX/actions/runs/41168608770)

The branch is a tested feature-composition line, not proof that all transferred strategies are safe in every context. The separate learning-layer-review branch's control-case failure in §5 is relevant counter-evidence.

## 4. Mapping-generalization branch

At `94d02976...`, 156 donor paths are donor-identical and three paths have later variants: `causal_model.cpp`, test CMake and `association_causality_phase5_suite.cpp`. Native and ASan/UBSan CTest each record 72/72; TSan, native build and JARVIS Brain Tests succeed:
- [Brain CI 40932838897](https://github.com/methaneex-oss/MethaneX/actions/runs/40932838897)
- [ThreadSanitizer 40932838949](https://github.com/methaneex-oss/MethaneX/actions/runs/40932838949)
- [Native Brain Build 40932838890](https://github.com/methaneex-oss/MethaneX/actions/runs/40932838890)
- [JARVIS Brain Tests 40932839020](https://github.com/methaneex-oss/MethaneX/actions/runs/40932839020)

This is a test/causal-line variant with green exact-tip evidence. It does not establish a separate accepted baseline.

## 5. Learning-layer-review branch — generalization control case fails

At `67fdeb002...`, the branch contains 18 later path/blob variants, including a cognitive-runtime learning integration suite with 99 assertions. Its native and ASan/UBSan builds succeed, but both test jobs fail 6/71 and TSan fails.

The failures include:
- `cognitive_runtime_learning_integration_suite.cpp:312`: the control Brain unexpectedly has a best developmental strategy for `runtime-learning-context`; the test expects `nullptr`.
- `evolution_canary_controller_suite.cpp:95`: replayed adoption fails.
- `evolution_brain_integration_suite.cpp:292`: the restarted Brain fails the expected replayed-adoption check.
- `evolution_opportunity_orchestration_suite.cpp:58`: expected adoption count is not reached.
- `evolution_adoption_journal_suite.cpp:27`: evaluation recording fails.

This is a useful counterexample for context-transfer/generalization and evolution integration. A strategy appearing in the control context may indicate an over-broad transfer boundary or an incorrect control fixture; the current evidence establishes a failing test, not which explanation is correct. It must not be presented as a green learning implementation.

Evidence: [Brain CI 40777542019](https://github.com/methaneex-oss/MethaneX/actions/runs/40777542019), [ThreadSanitizer 40777541983](https://github.com/methaneex-oss/MethaneX/actions/runs/40777541983), [Native Brain Build 40777542027](https://github.com/methaneex-oss/MethaneX/actions/runs/40777542027), [JARVIS Brain Tests 40777541839](https://github.com/methaneex-oss/MethaneX/actions/runs/40777541839).

## 6. Single-suite contradiction regression branch

The `fix/learning-contradiction-resolution-20261030` branch has 158 donor-identical paths and one later test-path variant, `developmental_brain_integration_suite.cpp` blob `fbf0155750d1c23b4ac2f8f5d63408a8342b508e`. Its five recorded workflows succeeded: Brain CI `41048024590`, ThreadSanitizer `41048024579`, Native Brain Build `41048024630`, JARVIS Brain Tests `41048024600`, and JARVIS Core Verification `41048024574`. This is a green test-only branch over donor-identical source, not a separate implementation baseline.

## 7. Disposition

1. The `be848d35...` line has green evidence for contradiction-aware knowledge assessment and conservative developmental context transfer.
2. The `8c8889...` feature-composition line is green at 73/73, but strategy transfer must still be evaluated against negative/control contexts.
3. The `94d029...` mapping-generalization line is green at 72/72 and changes only a small causal/test surface.
4. The `67fdeb...` learning-layer-review line is not green: its control-context strategy assertion and multiple evolution integration tests fail.
5. No source baseline is selected. No learning implementation is copied, adopted, merged, cherry-picked or retired. No runtime source, test source, CMake file or branch history is changed.

DF-02 remains OPEN. These are bounded branch comparisons; the 544 non-donor/non-candidate path/blob versions and their full semantic/authority relationships remain unresolved.
