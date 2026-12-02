# DF-02 — Priority-one alternate-branch 20-variant semantic reconciliation

**Date:** 2026-12-02  
**Repository:** `methaneex-oss/MethaneX`  
**Candidate source snapshot:** PR #192 source tree at `674bf4b273ff9a3f91c6582d50b08ce4bd8fce51`  
**Current PR #192 HEAD at this investigation:** `25265f88f96a42d6e797d04c27ead0a076a378f4`  
**Alternate branch:** `integration/priority-one-memory-bool-hardening-20261031`  
**Alternate exact tip:** `b627dcc6a0ec849386425c785ba567ff2d2198dc`  
**Purpose:** Resolve one material alternate implementation/ownership cluster from the DF-02 all-ref scan. This is a bounded semantic comparison, not a source-baseline decision or adoption request.

## 1. Artifact integrity and exact-revision boundary

The all-ref source-content scan is workflow [#45466755887](https://github.com/methaneex-oss/MethaneX/actions/runs/45466755887), artifact `14953933984`. The downloaded ZIP was independently SHA-256 hashed and matched the report digest:

`5d49f5bb81f646f295bfb5ea05ff6eb0a775d6933388c18072de0c9768a05ed7`.

The artifact records 254 remote branch refs, 213 unique tips, 159 donor paths, 798 exact path/blob ownership rows, 1,945 exact path-reference rows and 40,041 lexical symbol-match rows. It records 544 non-donor/non-candidate path/blob versions. These are exact ownership/discovery records; lexical matches are not semantic dependencies.

The alternate tip contains all 159 donor paths: 139 are byte-identical to the PR #97 donor and 20 are later, branch-specific variants. The 20 variants are listed in §2. This report inspects that one exact branch tip; it does not claim to have semantically adjudicated every one of the 544 other path/blob versions.

The candidate C++/engineering source tree used for the comparison is still applicable to current PR #192. Comparing candidate snapshot `674bf4b273ff9a3f91c6582d50b08ce4bd8fce51` to current PR #192 HEAD `25265f88f96a42d6e797d04c27ead0a076a378f4` shows 11 commits ahead / zero behind and ten changed paths; the changed paths are documentation, workflow or audit tooling. No C++ or engineering source path changed in that interval.

## 2. Exact 20-variant ownership table

Each alternate blob below is present at the exact `b627dcc6...` tip. Candidate blob values are from the same all-ref artifact and candidate snapshot.

| Path | Candidate relation | Candidate blob | Alternate blob |
|---|---|---|---|
| `core/cpp/include/jarvis/core/brain.hpp` | DIVERGENT | `8268ef84e0b361ead536724ba7761904b30ee58f` | `7679c207be9bb5e6a70b36d770d5dfb846137fb5` |
| `core/cpp/include/jarvis/core/developmental_learning.hpp` | CANDIDATE_ABSENT | — | `65174400d8c3ce1dea17667ac928767cf3af333a` |
| `core/cpp/include/jarvis/core/knowledge.hpp` | DIVERGENT | `50eb1113a4569c3de05489c421d1cabb1437733d` | `02aee42f33f9b206316e6978d5aa0117a04356d5` |
| `core/cpp/src/brain.cpp` | DIVERGENT | `e9f3758fcc9c0e89b7280ce376db9033d547682d` | `abcd80e21423ce846aa68190e757fab5ce4db849` |
| `core/cpp/src/brain_restored_api.cpp` | DIVERGENT | `618deb6976eed951eae02b7f0da741e6d730bb0c` | `00d69ab2eb3811d453a643ef18dc69741109cbc8` |
| `core/cpp/src/causal_model.cpp` | DIVERGENT | `f873d0a6e7fa0676bb88bf7a1f66436bc88a3c0d` | `8b884ed11a1a019d0e52bf7f35b0295edcc912b0` |
| `core/cpp/src/cognitive_cycle.cpp` | DIVERGENT | `3df14c552f2048b0394dc362f7ee7a654a93fb32` | `989f4d154f07b31bcdab175aefbea6edd61eb930` |
| `core/cpp/src/developmental_learning.cpp` | CANDIDATE_ABSENT | — | `c9a34d562fa1a20641530daba81bfdc1f3621fee` |
| `core/cpp/src/evolution_controller.cpp` | DIVERGENT | `01484ebf12fc3902bce749030a1f54610b26236a` | `6d08a04db4886e398e2a15c4e6697f6ace26f459` |
| `core/cpp/src/knowledge.cpp` | DIVERGENT | `25ecf822e6132f576266c1f86a964a227c7fb75f` | `b0f75a2a9e65ff71c4290e2e45bbc030acf6a7a0` |
| `core/cpp/src/memory.cpp` | DIVERGENT | `ba72a897306d4761246d0deab2fbab37c49d372f` | `0dd4b193c0e151fa856f17c913a5e320fc485b4d` |
| `core/cpp/tests/CMakeLists.txt` | DIVERGENT | `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3` | `4c034eefa3547cd6d070d24406f0ff159163fd6f` |
| `core/cpp/tests/affective_evidence_suite.cpp` | CANDIDATE_ABSENT | — | `b435292a9ef441737e5faa6cabc6e3b15fcb6a79` |
| `core/cpp/tests/association_causality_phase5_suite.cpp` | DIVERGENT | `d520025258805b02c1b3fbb2dbebe32e01562fbf` | `9099323d43b5af16d09c9356a239692fab5e136a` |
| `core/cpp/tests/developmental_brain_integration_suite.cpp` | CANDIDATE_ABSENT | — | `e6eba3db6df8da9ecfed21974936908a32ea11c5` |
| `core/cpp/tests/evolution_brain_integration_suite.cpp` | DIVERGENT | `3164cbc19bfb056cdccfdd58f0be047226d41a86` | `d9dc62b1c6aebdb4ab38f3d64150699d96f393c4` |
| `core/cpp/tests/evolution_canary_controller_suite.cpp` | DIVERGENT | `6acd8aedb7520aebe745b15a2a10c527262f28e0` | `f6fbbaa54771aa1ee3665148ce638d4e9aa390ae` |
| `core/cpp/tests/knowledge_memory_phase3_suite.cpp` | DIVERGENT | `f796977fd116418b3cf0a5f9c8d33ed7a48f811e` | `8ef0cc4ef6c61278ffc83aa7fa8b0bea8f47af4c` |
| `core/cpp/tests/memory_architecture_suite.cpp` | DIVERGENT | `2a9eb061427c622260304d09f45089e1debef294` | `9c8dcd89731c96eb69d7807d860d636796659342` |
| `core/cpp/tests/prediction_feedback_phase10_suite.cpp` | DIVERGENT | `e72da8e7653aee775cfade9060064231c7a01630` | `2f7c0688f1c5f092bdca05a1c8693bd92b64187c` |

## 3. Semantic comparison

### 3.1 Prediction feedback and identity

The candidate already stores predictions in a sequence-preserving vector and exposes sequence-based resolution in `brain_restored_api.cpp`. Therefore the earlier claim that the current candidate collapses repeated same-key predictions is not carried forward as a current finding.

The alternate branch adds a richer feedback contract: `PredictionFeedbackStatus`, key- and sequence-based `resolve_prediction_feedback` overloads, optional signed outcome utility, explicit rejection outcomes, numeric validation before journaling, and durable replay/consolidation of feedback. The exact `resolve_prediction_feedback` symbol was not found in candidate C++ consumer blobs in the all-ref artifact. This is a real contract delta beyond prediction identity.

### 3.2 Knowledge provenance and calibration

The alternate `knowledge.hpp/.cpp` adds `KnowledgeEvidence` with provenance identity, `KnowledgeAssessment`, `KnowledgeStatus`, `KnowledgeCalibrationPolicy`, calibration sequences and conflict-aware assessment. The Brain API adds trusted evaluator/provenance verifier callbacks and `record_knowledge_source_feedback`, bound to a claim sequence and attestation.

The candidate `knowledge.hpp` exposes the smaller `Evidence`, `KnowledgeMetric` and `KnowledgeModel` contract. The exact alternate calibration and evaluator-feedback API symbols were not found in candidate C++ consumer blobs. The alternate branch also contains a dedicated knowledge-source-feedback test file and a substantially expanded knowledge/memory suite.

### 3.3 Developmental learning and affective integration

The alternate branch contains a compiled `DevelopmentalLearning` header/source with association and strategy learning, related-context transfer, feature-strategy estimates and feature-composition evidence. The candidate tree has no same-path developmental-learning header/source, and the exact feature-strategy API symbols were not found in candidate C++ consumer blobs.

The alternate Brain replay path also calls `process_affective_experience`, using prediction outcomes and affective appraisal to update learned state and salience. The candidate exposes affective state/appraisal APIs, so this report does not claim that affective state is wholly absent there; it records that the exact replay-time integration contract is different and no equivalent path was established in this bounded comparison.

### 3.4 Causal outcome and cognitive-cycle integration

The alternate `CausalModel` adds `observe_outcome(before, after)`; the candidate same-path implementation exposes transition observation and simulation but not this outcome-observation method. The alternate cognitive-cycle implementation also integrates disputed facts/relations, affective context, developmental context inference, strategy transfer, action expected-consequence feedback and goal-outcome processing. The candidate has related mechanisms distributed across smaller translation units; file length is not used as a quality metric, and this report makes no blanket claim that every line of the alternate cycle is absent from candidate modules.

### 3.5 Evolution safety and recovery

The alternate `EvolutionController` validates durable matching evaluation records before adoption, checks isolation attestation and recomputed outcomes, verifies matching history during replay, and includes explicit compensation/recovery paths. The candidate evolution-adoption regression is already documented in [the focused action-feedback and evolution-adoption audit](DF02_ACTION_FEEDBACK_AND_EVOLUTION_ADOPTION_REGRESSION_AUDIT_2026-11-20.md). The alternate branch's larger integration and canary suites exercise forged/legacy imports, replay, rollback and recovery paths.

### 3.6 Memory persistence is a two-way comparison

The alternate memory implementation uses metadata format V2 with V1 compatibility, learned memory tiers, confidence/salience metadata, consolidation and ranked recall. Correction: the candidate memory implementation at exact snapshot `674bf4b273ff9a3f91c6582d50b08ce4bd8fce51` does **not** quarantine corrupt journal tails; `Memory::load` directly truncates the active journal to `valid_end`, and its 27-assertion memory suite has no corrupt-tail recovery test. The separate `fix/memory-journal-quarantine-20261028` branch adds `.corrupt` preservation and a dedicated recovery test. Neither implementation is declared globally superior. A future comparison must test metadata migration, quarantine/recovery guarantees and cognitive retrieval semantics before any replacement decision.

## 4. Selected test-surface comparison

The following counts are raw `assert(...)` occurrences in the named files fetched at the two exact tips. They are evidence of test-surface differences, not a normalized coverage score or proof that one assertion equals one requirement.

| Suite | Candidate assertions | Alternate assertions |
|---|---:|---:|
| `affective_evidence_suite.cpp` | Absent | 20 |
| `association_causality_phase5_suite.cpp` | 12 | 47 |
| `developmental_brain_integration_suite.cpp` | Absent | 373 |
| `evolution_brain_integration_suite.cpp` | 7 | 119 |
| `evolution_canary_controller_suite.cpp` | 9 | 40 |
| `knowledge_memory_phase3_suite.cpp` | 14 | 121 |
| `memory_architecture_suite.cpp` | 27 | 87 |
| `prediction_feedback_phase10_suite.cpp` | 12 | 368 |
| **Total across these eight named files** | **81** | **1,175** |

The alternate exact-tip test jobs report 74/74 tests passed. The candidate same-path CMake evidence records 45/45 test registrations; this is a different source/test line, not a like-for-like test result at the same commit.

## 5. Exact-tip CI evidence

The following GitHub Actions runs are attached to alternate tip `b627dcc6a0ec849386425c785ba567ff2d2198dc`:

- [Native Brain Build — run 41238156428](https://github.com/methaneex-oss/MethaneX/actions/runs/41238156428): configure/build succeeded. This job is build evidence, not a CTest claim.
- [Brain ThreadSanitizer — run 41238156415](https://github.com/methaneex-oss/MethaneX/actions/runs/41238156415): test-under-TSan job succeeded; log records 100% tests passed, 74/74.
- [Brain CI — run 41238156443](https://github.com/methaneex-oss/MethaneX/actions/runs/41238156443): native and ASan/UBSan jobs succeeded; both test logs record 74/74.
- [JARVIS Brain Tests — run 41238156399](https://github.com/methaneex-oss/MethaneX/actions/runs/41238156399): native and sanitizer jobs succeeded; both test logs record 74/74.

These are historical exact-tip CI records from 2026-10-31. They were inspected, not rerun during this documentation investigation. They do not establish current-main compatibility, independent review, production deployment or suitability as the selected baseline.

## 6. Disposition and boundaries

1. The `integration/priority-one-memory-bool-hardening-20261031` branch is a distinct, compiled and tested alternative source line with meaningful later variants across prediction feedback, knowledge provenance/calibration, developmental learning, cognitive-cycle integration, evolution recovery and memory.
2. The 20 later variants are now semantically characterized at a bounded capability level and bound to exact blobs at one exact branch tip. The 139 donor-identical paths remain donor-identical at that tip.
3. This report does not adjudicate every alternate version among the 544 non-main path/blob variants, every lexical consumer row, or every branch in the repository.
4. No source baseline is selected. No donor or alternate-branch code is adopted, copied, merged, cherry-picked or retired. No C++ source, CMake file, test source, runtime, or branch history was changed.
5. The Project Director retains all source-baseline, adoption, retirement and Stage A decisions. Any future proposal to nominate this branch for baseline consideration must trigger a separate compatibility, persistence-format, security, integration and behavioral evaluation against the accepted architecture.

**DF-02 remains OPEN under the current Project Director status.** This report closes one material alternate-branch semantic cluster; it is not DF-02 closure, Phase 2 completion, Foundation acceptance or Stage A authorization.


## 7. Related alternate branch clusters and exact-tip CI correction

The same all-ref artifact establishes three additional complete 159-path source lines. Their ownership counts are exact path/blob counts at the named tip, not quality rankings.

| Branch / exact tip | Donor paths present | Donor-identical | Later variants | Exact-tip verification |
|---|---:|---:|---:|---|
| `integration/knowledge-composition-20261031` / `52c367a4b53fdfe9b29776795200555076e8cb49` | 159 | 145 | 14 | Native build, Brain CI, JARVIS Brain Tests and TSan succeeded; the native, ASan/UBSan and TSan test logs each record 73/73. |
| `integration/priority-one-memory-bool-hardening-20261031` / `b627dcc6a0ec849386425c785ba567ff2d2198dc` | 159 | 139 | 20 | Native build, Brain CI, JARVIS Brain Tests and TSan succeeded; the native, ASan/UBSan and TSan test logs each record 74/74. |
| `ci/priority-one-validation-20261031` / `1e7b659ad0fdd9ffc6d77b0566c60e25d75cecf9` | 159 | 150 | 9 | All four exact-tip workflows failed during build; CTest steps were skipped. |
| `fix/gate-a-d1-d2-20261104` / `a37add18babf8afc2e9c12ca0449a2ee84ecd60d` | 159 | 142 | 17 | No exact-tip workflow runs were returned; no build/test claim is made. |

### 7.1 Knowledge-composition line

The `integration/knowledge-composition-20261031` tip contains the compiled `brain_affective_planning.cpp` and `brain_prediction_context.cpp` implementations with matching CMake integration, plus their test registrations. It is not the same source version as the b627 tip: it has 14 later variants rather than 20. The exact-tip TSan, native and sanitizer logs each show 73/73 tests passed. This confirms a second green alternative integration line; it does not make the two branches interchangeable.

### 7.2 Priority-one task-ledger line — build status correction

The `ci/priority-one-validation-20261031` tip contains the donor-identical task-ledger header, implementation and 43-assertion suite. Its engineering CMake includes `src/task_ledger.cpp` in `jarvis_engineering` and registers `jarvis_engineering_task_ledger_suite`.

However, exact-tip runs [41163129010](https://github.com/methaneex-oss/MethaneX/actions/runs/41163129010), [41163129030](https://github.com/methaneex-oss/MethaneX/actions/runs/41163129030), [41163128987](https://github.com/methaneex-oss/MethaneX/actions/runs/41163128987) and [41163128947](https://github.com/methaneex-oss/MethaneX/actions/runs/41163128947) all fail during the C++ build. The logs identify duplicate declarations of `closed_poor_flat` and `closed_poor_rough` in `core/cpp/tests/dlt_004_feature_composition.cpp`: the first declarations are at lines 178 and 180; the conflicting redeclarations are at lines 228 and 230. CTest is skipped in these runs.

This failure is in the shared Brain test source, not evidence of a defect in `task_ledger.cpp`. But the whole branch cannot be described as green or as having a verified successful task-ledger test at this exact tip. The correct status is: task-ledger source and CMake/test integration are present; isolated engineering build/test was not performed here; exact-tip whole-repository build is BLOCKED by the duplicate declarations above.

### 7.3 Gate-A branch

The `fix/gate-a-d1-d2-20261104` tip has all 159 donor paths and 17 later variants, but no workflow run was returned for that exact tip. Its code ownership is established; its build/test state remains unverified.

## 8. Consolidated alternate-lineage disposition

The scan now identifies multiple complete but non-identical source lines, including two exact-tip green branches (knowledge-composition and b627), one task-ledger branch whose exact-tip build is blocked by an unrelated duplicate declaration, and one Gate-A branch without exact-tip CI evidence. The 544 alternate path/blob versions remain grouped by exact blob and owning refs; they are not 544 proven dependencies or 544 separate features.

The earlier description of the task-ledger branch as a mature integrated line remains correct for source and CMake ownership, but any implication that the exact `1e7b...` tip has a successful whole-branch build/test is withdrawn. No source baseline or adoption is selected.


## 9. Memory-journal evidence correction — 2026-12-02

The original §3.6 sentence incorrectly attributed corrupt-tail quarantine to the candidate. The exact candidate blob `ba72a897306d4761246d0deab2fbab37c49d372f` directly resizes the active journal to the valid prefix at `Memory::load`; its same-path test blob `2a9eb061427c622260304d09f45089e1debef294` has 27 assertions and no corrupt-tail test. The quarantine behavior belongs to the separate `fix/memory-journal-quarantine-20261028` branch at `0c1d0b5f01fb448a07e9ca1c091285bc01830845`, whose `memory.cpp` blob is `ab42bba1d32d6f48d091787491c72294a4a55bb5` and whose 70-assertion memory suite explicitly verifies preservation to a `.corrupt` file before truncation. The new [knowledge/memory/causal branch reconciliation](DF02_KNOWLEDGE_CALIBRATION_MEMORY_RECOVERY_AND_CAUSAL_CODEC_RECONCILIATION_2026-12-02.md) records the full comparison.

This correction supersedes the inaccurate sentence in §3.6. No source code was changed.
