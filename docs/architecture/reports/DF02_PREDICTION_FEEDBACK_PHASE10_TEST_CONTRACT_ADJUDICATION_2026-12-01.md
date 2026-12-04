# DF-02 Prediction Feedback Phase 10 Test-Contract Adjudication — 2026-12-01

## Exact source inventory

Four exact blobs exist for `core/cpp/tests/prediction_feedback_phase10_suite.cpp` in the all-ref snapshot:

| Blob SHA | Lineage | Tip associations | Source size | `assert(...)` expressions |
|---|---|---:|---:|---:|
| `e72da8e7653aee775cfade9060064231c7a01630` | Frozen candidate | 125 | 2,446 bytes | 12 |
| `973350623e52bd9609ebaf1e01082ee52aeb480b` | Frozen donor; also the source at e737 | 61 | 73,217 bytes | 371 |
| `2f7c0688f1c5f092bdca05a1c8693bd92b64187c` | Alternate `docs/brain-constitution-planning-readiness-20261031` lineage | 15 | 73,807 bytes | 368 |
| `b714d43df5a7126912c3d207266c02aa2e676808` | Alternate `docs/jarvis-affective-plan` lineage | 1 | 7,739 bytes | 34 |

All four files were fetched by exact representative commit refs. The donor blob was also verified at frozen donor PR #97 and is the e737 source blob listed in the CMake/test identity report. The two alternate blobs are not assumed to have been executed by the e737 71/71 run.

## Behavioral contract comparison

### Frozen candidate — narrow integration smoke test

The 12 assertions create and activate one goal, execute a cognitive cycle, verify causal links and predictions exist, check a prediction key/sequence/confidence, resolve feedback and verify persistence. This confirms a narrow happy-path integration. It does not exercise direct contextual prediction APIs, multiple same-key outstanding predictions, invalid evidence rejection, feedback idempotency, numeric type safety, context-conditioned learning or broad failure behavior.

### Frozen donor / e737 — broad prediction-feedback contract

The 371 assertions exercise substantially more than the candidate:
- reject invalid/non-finite prediction and feedback values without mutating prediction, learning metrics, event sequence or affect state;
- reject mismatched or malformed feedback and keep the original prediction unresolved;
- preserve numeric type semantics across integer and real-valued outcomes;
- resolve contextual predictions and update context-sensitive learning metrics;
- validate prediction confidence and prevent invalid forecasts from entering the snapshot;
- test contextual retrieval, causal links, evidence strength, memory consolidation and learned context confidence;
- verify affective updates occur only on valid new feedback and remain unchanged for duplicate/mismatched/malformed feedback;
- verify prediction resolution sequence identity and persistence/replay;
- exercise direct learning-cycle adaptation and feedback propagation.

This is a materially stronger test contract than the candidate smoke test. It remains a deterministic synthetic suite: observed outcomes are supplied directly by the test, not independently collected from external task performance.

### Alternate 2f7 lineage — near-donor variant

The 368-assertion `2f7c...` variant is close in scope to the donor source and exercises the same major invalid-evidence, contextual prediction, feedback and affective interactions. It is not byte-identical to donor and is not authority by virtue of its branch name or tip fan-out. Its source must be treated as a distinct variant; the 3-assertion count difference is not a sufficient semantic summary.

### Alternate b714 lineage — prediction identity and concurrency focus

The 34-assertion `b714...` variant is much smaller than donor/2f7 but tests a different high-value dimension:
- multiple unresolved predictions sharing the same key receive distinct created-sequence identities;
- resolving one instance does not implicitly resolve the other;
- concurrent same-key predictions maintain two outstanding instances;
- the system can retain one unresolved prediction after another is resolved;
- contextual prediction, feedback resolution and persistence are exercised in a smaller integration path.

This is a distinct semantic contract, not simply a reduced donor suite. The candidate does not cover these same-key identity/concurrency scenarios in this file.

## Findings

### P01 — candidate test contract materially under-specifies contextual feedback

The candidate's 12 assertions prove one completed cycle, one prediction and one feedback resolution. They do not prove invalid feedback rejection, non-finite handling, type consistency, duplicate idempotency, contextual retrieval or sequence-safe multiple predictions. A passing candidate target would not establish these properties.

### P02 — donor/e737 test is stronger but still not independent evaluation

The donor/e737 test directly supplies outcomes and checks state transitions. It does not establish that the Brain can acquire correct observations from the external world, estimate calibrated uncertainty, generalize to held-out contexts, or improve task performance under independent evaluation. A large assertion suite is a behavioral contract, not a real-world capability benchmark.

### P03 — alternate concurrency contract is not covered by the candidate smoke test

The b714 alternate covers multiple predictions with identical keys and independent sequence identity. This matters because a key-global resolution path could conflate outstanding predictions. The candidate test does not test that invariant. The alternate is not selected; its contract should be independently reconciled against the actual implementation and registered build graph.

### P04 — historical execution must remain attached to exact source identity

The CMake report attributes the historical e737 71/71 result to the e737 source graph, including donor blob `973350...`. That result does not apply to candidate blob `e72da8...` or alternate blobs `2f7c...` and `b714...`. Current PR #203's `cpp` workflow is Configure+Build only and does not run CTest.

## Five review passes

1. **Semantic:** fetched and compared all four exact source blobs; distinguished happy-path, broad feedback and same-key concurrency contracts.
2. **Build/test/reproducibility:** reconciled the candidate/donor/e737 identities against the common CTest inventory; no candidate CTest run is claimed.
3. **Trust/persistence/failure:** reviewed malformed/nonfinite feedback, sequence identity, idempotency and persisted evidence assertions; external evaluator independence remains untested.
4. **Cognition/JARVIS realism:** contextual prediction and outcome-driven adjustment are necessary cognitive mechanisms, but the suite is a controlled synthetic contract, not proof of autonomous learning or generalization.
5. **Hostile review:** rejected test size, branch popularity and historical e737 pass as proof of candidate coverage, canonical source or real-world capability.

## Disposition

This path is source-adjudicated across four exact blobs, but remains **PARTIAL / OPEN**. Required next evidence: exact implementation/declaration/build graph for each behavior, AST-level caller closure, current-candidate CTest execution, independent malformed/concurrent feedback tests, held-out context/generalization evaluation, and owner/authority/retention plus independent review. No implementation or test change, source selection, baseline decision, donor adoption, retirement, deletion, merge, rebase, retarget, gate acceptance or Stage A action was performed. DF-02 remains OPEN.
