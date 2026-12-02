# DF-02 — Knowledge calibration, memory recovery and causal-codec branch reconciliation

**Date:** 2026-12-02  
**Candidate source snapshot:** `674bf4b273ff9a3f91c6582d50b08ce4bd8fce51` (C++ source tree unchanged in later PR #192 documentation-only commits)  
**All-ref evidence:** workflow `45466755887`, artifact `14953933984`, SHA-256 `5d49f5bb81f646f295bfb5ea05ff6eb0a775d6933388c18072de0c9768a05ed7`  
**Scope:** Four exact alternate branch tips in knowledge calibration, memory-journal recovery and causal modeling. This is semantic evidence only; no code adoption or baseline selection.

## 1. Branch ownership and exact-tip verification

| Branch | Exact tip | Donor paths present | Donor-identical | Candidate-identical | Other variants | Exact-tip CI |
|---|---|---:|---:|---:|---:|---|
| `fix/knowledge-calibration-conflicting-sequences-20261031` | `14f060c66b3877989ac2966f2bcf51086f511c5a` | 159 | 141 | 1 | 18 | Green; native and ASan/UBSan CTest 74/74; TSan workflow success |
| `fix/knowledge-calibration-freshness-20261031` | `edacf39d91a086480358f6878ecb8461c3cbd7af` | 159 | 141 | 1 | 18 | Green; native and ASan/UBSan CTest 74/74; TSan workflow success |
| `fix/memory-journal-quarantine-20261028` | `0c1d0b5f01fb448a07e9ca1c091285bc01830845` | 157 | 121 | 15 | 22 | Green; native and ASan/UBSan CTest 70/70; TSan workflow success |
| `fix/causal-key-value-codec-20261028` | `52e363a911a9a93d1e59c70358e75f180120c265` | 157 | 122 | 14 | 22 | Green; native and ASan/UBSan CTest 70/70; TSan workflow success |

Ownership counts come from the exact `path_blob_ownership.csv` and `donor_path_presence.csv` rows in the all-ref artifact. The donor-identical and candidate-identical flags are independent and may overlap when the donor and candidate blobs are the same; do not sum those columns as disjoint categories. Branch names do not establish semantic correctness; exact source and test contents were inspected.

## 2. Knowledge calibration: conflicting-sequence handling is materially different

The two 159-path branches share the same higher-level knowledge calibration design and 16 of the 18 later path/blob variants, but their exact `knowledge.cpp` and `knowledge_memory_phase3_suite.cpp` blobs differ.

### 2.1 Conflicting-sequences branch — `14f060c...`

- `knowledge.hpp` blob: `02aee42f33f9b206316e6978d5aa0117a04356d5`.
- `knowledge.cpp` blob: `539c6eddc0e55d31367167726a4aedc8df73138d`.
- `knowledge_memory_phase3_suite.cpp` blob: `cd568a4ec254bfd0e922f1f1636cf196fe42ca35`, 119 raw `assert(...)` occurrences.
- A globally reused calibration sequence is tracked. Repeated identical delivery is idempotent; a conflicting verdict or source reuse marks the sequence ambiguous, invalidates that event's calibration contribution and recomputes the affected source metrics.
- Tests cover reverse insertion order, cross-source sequence reuse, duplicate/conflicting verdicts, and preservation of unrelated valid calibration history.

### 2.2 Freshness branch — `edacf39...`

- `knowledge.hpp` blob: `1d5c3ede4695b642f763bb55c3ca0bf08bb27978`.
- `knowledge.cpp` blob: `e85be9bab4b2e79d17cb1f8c03df10eadb9cae0d`.
- `knowledge_memory_phase3_suite.cpp` blob: `d1b42154b967b9953ad851960d6c523b52c69d56`, 100 raw `assert(...)` occurrences.
- The implementation returns early when a sequence is already present for that source; it does not preserve the earlier branch's global conflict/invalidation path for the same sequence reused with a different verdict or source.
- The test revision removes the reverse-order and cross-source conflict scenarios present in the 119-assert branch.

Both branches have green exact-tip CI and both expose freshness-window assessment. A green build does not make their conflict semantics equivalent. For trust calibration, the `14f060c...` behavior is the stronger verified contract in this comparison; the `edacf39...` variant must not silently replace it without restoring and testing the missing conflict cases. This is a branch-level technical finding, not a baseline selection.

## 3. Memory-journal recovery: candidate truncates; quarantine branch preserves the unreadable suffix

### 3.1 Candidate source snapshot

- Candidate `memory.cpp` blob: `ba72a897306d4761246d0deab2fbab37c49d372f`.
- Candidate `memory_architecture_suite.cpp` blob: `2a9eb061427c622260304d09f45089e1debef294`, 27 assertions.
- In `Memory::load`, after reading the valid prefix, the candidate directly resizes the active journal to `valid_end`. It does not copy the unreadable suffix to a quarantine file first.
- The candidate test file does not contain a corrupt-tail preservation test.

### 3.2 Quarantine branch

- Alternate `memory.cpp` blob: `ab42bba1d32d6f48d091787491c72294a4a55bb5`.
- Alternate `memory_architecture_suite.cpp` blob: `ecabc6af76c52ed1e4175b151e76fadecae7729d`, 70 assertions.
- Recovery copies the unreadable suffix to `.corrupt`, verifies the copy, and only then truncates the active journal to the valid prefix. If quarantine cannot be written or verified, the original journal is left untouched.
- The test deliberately damages the second record, verifies that the recovered active journal retains the first record, verifies that the corrupt suffix exists in `.corrupt` at the expected byte length, and then checks the repaired journal can be used.

This is a material data-recovery capability absent from the candidate source snapshot. The quarantine branch is not a complete replacement baseline: it has only 157/159 donor paths and its other source variants still require reconciliation.

## 4. Causal outcome learning: added behavior, but the advertised codec fix is not present

The `fix/causal-key-value-codec-20261028` branch contains:

- `causal_model.cpp` blob `15edd729640b58851e9c655d080e6a5e3a3ab5195` (172 lines).
- Candidate `causal_model.cpp` blob `f873d0a6e7fa0676bb88bf7a1f66436bc88a3c0d` (128 lines).
- Alternate `association_causality_phase5_suite.cpp` blob `0d31349857e85a019467e9864bbe6625a6ecdef7`, 46 assertions; candidate same-path suite blob `d520025258805b02c1b3fbb2dbebe32e01562fbf`, 12 assertions.

The alternate branch adds `CausalModel::observe_outcome` and calls it before learning from the current transition. It evaluates prior predictions against the observed result so stale causal hypotheses can be weakened. It also changes the initial causal-link strength from 0.55 to 0.40 and the reinforcement increment from 8% to 20% of the remaining strength.

However, the actual key/value codec in this branch is byte-for-byte the same implementation as the candidate:
- `encode` concatenates `key + "=" + value`;
- `decode_effect` splits at the first `=`;
- `decode` heuristically maps `null`, `true`, `false`, integer-looking and floating-point-looking strings back to non-string Scalar variants.

Therefore the codec is not a type-preserving, delimiter-safe round trip. Examples:
- `std::string("true")` encodes as `key=true` and decodes as Boolean `true`;
- `std::string("42")` can decode as an integer;
- a key containing `=` is split into the wrong key/value pair.

The candidate and this alternate branch share this defect. The 46-assertion alternate causality suite exercises multi-hop predictions, causal strength, contradictions and brain integration, but does not test delimiter-bearing keys or string values that collide with the decoder's sentinel/numeric forms. The branch name must not be treated as evidence that this codec defect was fixed.

The same alternate branch's `memory.cpp` blob `537ea5bea3244ed51b1c44445c6a43047e4ee037` directly truncates the corrupt journal suffix; it does not include the `.corrupt` quarantine behavior of the dedicated memory-journal-quarantine branch.

## 5. Exact-tip CI evidence

### Knowledge branches

- Conflicting-sequences: [Brain CI 41227790326](https://github.com/methaneex-oss/MethaneX/actions/runs/41227790326) native and ASan/UBSan logs each record 74/74; [ThreadSanitizer 41227790307](https://github.com/methaneex-oss/MethaneX/actions/runs/41227790307), [Native Brain Build 41227790364](https://github.com/methaneex-oss/MethaneX/actions/runs/41227790364), and [JARVIS Brain Tests 41227790299](https://github.com/methaneex-oss/MethaneX/actions/runs/41227790299) succeeded.
- Freshness: [Brain CI 41223238426](https://github.com/methaneex-oss/MethaneX/actions/runs/41223238426) native and ASan/UBSan logs each record 74/74; [ThreadSanitizer 41223238396](https://github.com/methaneex-oss/MethaneX/actions/runs/41223238396), [Native Brain Build 41223238402](https://github.com/methaneex-oss/MethaneX/actions/runs/41223238402), and [JARVIS Brain Tests 41223238401](https://github.com/methaneex-oss/MethaneX/actions/runs/41223238401) succeeded.

### Memory and causal branches

- Memory quarantine: [Brain CI 40717995663](https://github.com/methaneex-oss/MethaneX/actions/runs/40717995663) native and ASan/UBSan logs each record 70/70; [ThreadSanitizer 40717995783](https://github.com/methaneex-oss/MethaneX/actions/runs/40717995783), [Native Brain Build 40717995627](https://github.com/methaneex-oss/MethaneX/actions/runs/40717995627), [JARVIS Brain Tests 40717995648](https://github.com/methaneex-oss/MethaneX/actions/runs/40717995648) and [JARVIS Core Verification 40717995706](https://github.com/methaneex-oss/MethaneX/actions/runs/40717995706) succeeded.
- Causal-key-value-codec: [Brain CI 40729862113](https://github.com/methaneex-oss/MethaneX/actions/runs/40729862113) native and ASan/UBSan logs each record 70/70; [ThreadSanitizer 40729862122](https://github.com/methaneex-oss/MethaneX/actions/runs/40729862122), [Native Brain Build 40729862137](https://github.com/methaneex-oss/MethaneX/actions/runs/40729862137), [JARVIS Brain Tests 40729862356](https://github.com/methaneex-oss/MethaneX/actions/runs/40729862356) and [JARVIS Core Verification 40729862094](https://github.com/methaneex-oss/MethaneX/actions/runs/40729862094) succeeded.

These are historical exact-tip CI records, not fresh test runs performed in this documentation investigation. They establish the state of those specific branch tips only.

## 6. Disposition

1. The `14f060c...` knowledge calibration line preserves conflicting-sequence invalidation and stronger tests; the `edacf39...` freshness line is green but removes those conflict cases. They are not semantically interchangeable.
2. The candidate memory source truncates unreadable suffixes without quarantine. The `0c1d0b...` branch has explicit `.corrupt` preservation and tests, but is not a complete 159-path baseline.
3. The `52e363...` causal line adds outcome-based causal correction and stronger tests, but its advertised key/value codec is still the candidate's ambiguous delimiter/heuristic codec. It also lacks the dedicated memory quarantine behavior.
4. No source baseline is selected. No code is adopted, copied, merged, cherry-picked or retired. No runtime source, test source, CMake file or branch history is changed.
5. The causal codec ambiguity and candidate memory-journal truncation are documented as technical risks requiring explicit source-baseline/implementation authority before runtime correction. DF-02 remains OPEN; this report closes only the four bounded branch comparisons above.


### 3.3 Preserve-corrupt-tail branch — full-journal backup variant

A second recovery variant exists at `fix/memory-journal-preserve-corrupt-tail`, exact tip `292f406d0ce5bfae85d96e188822212f571750eb`. Its ownership is 157 donor paths, 119 donor-identical, 15 candidate-identical and 24 other variants. It also has green native and ASan/UBSan CTest at 70/70, with TSan success.

Its `memory.cpp` blob `fffb6c0ad6e43cb0b93b873969449e569b3d3f5e` copies the entire original journal to a unique `.recovery-backup[.N]` path before truncating the active journal to the verified prefix. If the copy fails, it leaves the source journal untouched. This differs from the `0c1d0b...` branch, which preserves only the unreadable suffix in `.corrupt` before truncation.

The `292f...` memory test blob `5d824f08437916e48749bf539cc94e10c9f44347` has 58 assertions, but no direct assertion referencing the `.recovery-backup` path was found. Thus the backup behavior is confirmed by source inspection and green whole-suite CI, but its exact backup/restore behavior has weaker direct test coverage than the 70-assertion quarantine branch. The `0c1d0b...` quarantine branch remains the better directly tested recovery contract in this bounded comparison.
