# DF-02 Six Alternate Evolution Test-Contract Adjudication — 2026-12-01

## Scope and evidence

This report compares the six common evolution CTest sources for which the frozen candidate, frozen donor and e737 branch contain three distinct source blobs. The exact candidate/donor/e737 blobs were fetched from frozen refs `caf87986dfea7aca75728818651c8687e9f5faf0`, `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`, and `e737cae7f907696ef787a4e85b0dee3a739d71b1`.

The CMake lineage report identifies 45 common CTest names, of which 20 sources are byte-identical between candidate and e737, 19 are exact donor variants on e737, and six are neither candidate nor donor: the six sources below. The historical e737 71/71 CTest result includes these six alternate sources and is evidence for that e737 test/source graph only. It is not a candidate or current PR #203 CTest pass.

Assertion counts below are exact `assert(...)` expression counts from fetched source. Counts are descriptive, not a quality metric.

## Exact three-lineage matrix

| Suite | Candidate blob / asserts | Donor blob / asserts | e737 blob / asserts | Material contract delta |
|---|---|---|---|---|
| Adoption journal | `24a1be9541cc038518065724aef1968efc4dc595` / 8 | `fc8ae17bb837831fef7bf69873ec0e5243e2bc22` / 53 | `ad3c58179cc150d303f5bcbbfa50beb40a1327c6` / 53 | Candidate tests only stage/commit/idempotent commit/rollback/idempotent rollback. Donor/e737 add restore_pending/restore_adopted compensation transitions, record-evaluation validation, neutral/pending/unsafe cases, model/journal compensation and replay-compensation paths. They still do not inject actual journal/history write failures or process crashes. |
| Brain integration | `3164cbc19bfb056cdccfdd58f0be047226d41a86` / 7 | `59d7dd68c42eea18d488d8e5e6aa9f7a9a327ded` / 97 | `b065a301397c83bcb460d43fa36421a7bebc9060` / 105 | Candidate is a short happy-path adoption/canary/rollback smoke test. Donor adds legacy replay/adoption/rollback handling, learning/prediction feedback, record/adopt history ordering and persistence cases. e737 adds fail-closed replay cases for missing, equal, mismatched, provenance-free and forged-fitness events. |
| Canary/controller | `6acd8aedb7520aebe745b15a2a10c527262f28e0` / 9 | `80cac5df347987a9074e1ced43202f8759f797d7` / 36 | `4b867af52e11a15e9d867a35cdefbf9c83333a2a` / 36 | Candidate tests one successful adoption followed by a regression rollback. Donor/e737 add adoption journal/history ordering, experiment-scoped canary interleaving, preview-without-mutation, sufficient-evidence progression and evaluation/adoption replay. The evidence is synthetic; rollback failure, write failure, overflow and actual operational telemetry remain untested. |
| Experiment coordinator | `83d884dd97cbcf2d002249a70e44bb29e6ac0560` / 6 | `5b410197e3c5e48acb381e274ae22e8ba037aa84` / 6 | `04507a590b23d64bc03bb94d3c3d76c87092305d` / 17 | Candidate/donor each test one deterministic positive four-trial baseline/candidate comparison. e737 adds trusted-evaluator registration, untrusted callback rejection, mismatched trial rejection, isolated success and invalid-evidence rejection. It does not cover all timeout, process-start, output-cap, statistical-bias or persisted per-trial evidence cases. |
| Experiment runner | `08888276d875ce5e55f421e828f1bb4f061d1ea5` / 11 | `307fe75b42f804d9bb2b0e8199df1e9cf773e3c6` / 17 | `3338273fe972292c1ea25035ba45fed1be3da378` / 43 | Candidate covers numeric result and several invalid-result cases. Donor adds attestation validity, callback non-isolation and safety-gate rejection. e737 adds trusted evaluator identity, malformed/mismatched response rejection, persisted-evidence authentication, tamper rejection and trusted-attestation restoration. It does not establish key lifecycle, evaluator truthfulness, OS sandbox effectiveness or general evaluation quality. |
| Opportunity orchestration | `4ef1dc80a85a8e9247c5816bdb73c6876d3a1b22` / 17 | `24d6dd905cb537cc6c14e329db6a7d52d49c97b8` / 21 | `a4ece67094aa89f659254e01f226af49ae02f91e` / 26 | Candidate tests opportunity discovery, schedule, two candidates, one adoption and basic state. Donor adds adopted experiment/journal/history consistency. e737 adds a process-isolated orchestration path and trusted-evaluator fixture. No failure injection verifies that evaluation-record failure prevents adoption, that rollback succeeded before RolledBack is reported, or that three canary inputs are independent measurements. |

## Semantic findings

### T01 — candidate tests under-specify lifecycle invariants

The candidate versions of adoption, Brain integration and canary/controller suites are compact positive-path smoke tests. They do not specify the richer invariants present in donor/e737 test contracts: compensation transitions, replay authorization, provenance, journal/history ordering, experiment isolation and fail-closed behavior. A passing candidate test target would therefore not establish the full evolution lifecycle.

### T02 — e737 tests are stronger, but do not validate the frozen candidate

The e737 sources add useful negative replay and trusted-evaluator cases. The historical 71/71 result belongs to the e737 source and build graph. It cannot be transferred to candidate blobs, even when CTest names match. The e737 tests are not accepted as a baseline or donor authority.

### T03 — synthetic fixtures do not independently validate trust controls

The donor/e737 test fixtures construct isolated evaluation evidence using the same runner path being tested. This is useful integration coverage but not independent adversarial verification of evaluator truthfulness, OS enforcement, key lifecycle or measurement quality. The isolated-runner report separately identifies that arbitrary numeric output can be accepted by a process fixture unless evaluator identity is independently bound to an authorized procedure.

### T04 — important failure paths remain absent even in expanded suites

Across the six suites, the inspected tests do not establish:
- injected failures at every model/journal/history mutation boundary;
- process interruption and recovery between those writes;
- rollback failure propagation to the orchestrator's lifecycle result;
- prevention of adoption after `record_evaluation` fails in the frozen candidate;
- same-ID changed-content replay/evaluation rejection across every controller variant;
- stale rollback rejection after a newer adoption;
- canary accumulation overflow handling;
- three distinct post-adoption operational observations;
- per-trial evidence bundle integrity across an aggregated isolated evaluation.

### T05 — CTest naming and target registration are not source-equivalence evidence

All six suites share CTest names across candidate/donor/e737 graphs, but the compiled source blobs differ. The exact source identity matrix must accompany every execution claim. A green CTest run for one graph does not validate another graph's implementation or test source.

## Five review passes

1. **Semantic contract:** compared all 18 exact source blobs and the distinct assertion/test paths for six suites.
2. **Build/test/reproducibility:** reconciled the six source blobs against the CMake inventory and historical e737 71/71 evidence; current PR #203 check runs Configure+Build only and does not run CTest.
3. **Trust/persistence/failure:** reviewed replay, evaluator identity, attestation, journal compensation and failure-injection gaps.
4. **Cognition/JARVIS realism:** these tests validate bounded adaptation/evaluation plumbing, not open-ended cognition, held-out transfer or reliable autonomous self-improvement.
5. **Hostile review:** rejected assertion count, common CTest name, historical e737 pass and donor branch label as evidence of candidate correctness or authority.

## Disposition

All six three-lineage test contracts are now source-compared. Their runtime/source authority, full historical variants, failure injection, current-candidate execution, independent review and retention decisions remain open. No source, test or CMake implementation was changed. No baseline selected, donor adopted, alternate retired/deleted, merge/rebase/retarget, gate acceptance or Stage A action. DF-02 remains OPEN; all 159 ledger rows remain PARTIAL.
