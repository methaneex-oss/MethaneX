# DF-02 Engineering Task Ledger Semantic and Authority Adjudication — 2026-11-28

**Scope:** exact frozen candidate vs donor task-ledger source, API, CMake, coordinator integration, and behavioral test contract.  
**Candidate:** PR #192 frozen SHA `caf87986dfea7aca75728818651c8687e9f5faf0`.  
**Donor:** PR #97 frozen HEAD `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.  
**Donor source blobs:** `engineering/cpp/src/task_ledger.cpp` 7acff8990319392c9984035a4a14cc83f7154072; `task_ledger.hpp` 95d3f2e42be742f9e75aed8e55ea389723534a64; `task_ledger_suite.cpp` e90c062261c95ff99d4b1bdcb55ce7bfad0512ec; `coordinator.cpp` e175dd61aaa3d8302aba6381401305db9f034062; `engineering/cpp/CMakeLists.txt` 44ad82199248b9a6a53d996d046e2e3eb8265f1c.  
**Candidate CMake blob:** 7e2621c8678ad784d6e8c9e777b22b7c5310b855.  
**Disposition:** source/API/build/test contract compared. Donor adds task-ledger persistence and tracked dispatch, but evidence integrity, transition validation and durability remain OPEN. No implementation adopted, no build/test executed.

## 1. CMake/TU/test reachability

Candidate engineering CMake builds five TUs: agent, coordinator, execution, message_bus, operator_console; it registers one test. Donor CMake adds task_ledger.cpp (six library TUs), finds Threads when BUILD_TESTING, and registers task_ledger_suite (two tests total). Candidate path does not contain task_ledger.cpp or task_ledger_suite.cpp.

The task-ledger source and suite are included only in donor CMake, not a separate engineering/cpp/tests/CMakeLists. Historical Engineering workflow #199 does not establish execution for these exact blobs; it built a different 13-TU worker/provider architecture. The donor task-ledger TU and suite have no verified CI execution in the available evidence.

The suite uses standard `assert`; unless its build explicitly undefines NDEBUG for Release, checks can disappear. Existing report records this configuration risk; this suite has not been executed here.

## 2. API and transition semantics

The public API exposes create, claim, start, complete, fail, block, requeue, get and list. The journal is append-only snapshots with per-task version/CAS and OS file locking; mutations reload under the lock before transition.

Observed contracts:
- create validates task shape, dependency existence, duplicate/self dependency; dependencies are fixed at creation and must already exist, making creation-order cycles impossible.
- claim checks queued status, CAS version, agent and base revision, and dependencies completed.
- start requires claimed status and matching agent.
- complete requires running status, matching agent and CAS version.
- fail accepts running or claimed status; block accepts running; requeue accepts blocked or failed and clears agent/base/result revisions.

## 3. Builder findings — not fixed (runtime changes unauthorized)

**F-ENGTL-01 — completion can be recorded without meaningful evidence.** `complete()` accepts empty result revision, empty evidence and empty detail; task-ledger test exercises successful completion with a non-empty evidence value but does not test evidence-free completion. This allows a task to become completed without verifiable output. Coordinator dispatch also treats `AgentResult.accepted` as the success signal and does not bind artifact digests or evidence to the recorded result revision. The record schema stores evidence and revision but not the result artifact list/digests. Source anchors: task_ledger.cpp:385–404; coordinator.cpp:63–70; task_ledger_suite.cpp:31–34.

**F-ENGTL-02 — status-transition validation is incomplete on journal replay.** Replay verifies the first record is version 1 queued, subsequent versions increment by one, and immutable task ID/objective/dependencies match. It does not validate that the previous status is permitted to transition to the next status, nor that assignment/revision/evidence fields obey the transition contract. A syntactically valid, sequential record can therefore encode an illegal transition. Source anchors task_ledger.cpp:254–293 (replay validation); exact line details should be independently rechecked before implementation.

**F-ENGTL-03 — integer narrowing/overflow in generic parser.** `parse_integer<T>` uses `stoull` then unchecked `static_cast<T>`. Risk/status are subsequently range-checked, but list-count and version fields use generic conversion; values can narrow or overflow on platform widths before validation. The risk/status enum conversions are range-guarded. Source anchors task_ledger.cpp:133–141, 170–195.

**F-ENGTL-04 — torn-tail truncation is checked, but append is not crash-durable.** Replay checks `resize_file` error; unlike some other memory-journal variants, it does not ignore truncation failure. Append uses stream flush and `good()`, but no fsync/FlushFileBuffers. The lock protects cooperating concurrent writers; it does not guarantee persistence through power loss. Source anchors task_ledger.cpp:294–313.

**F-ENGTL-05 — coordinator failure compensation has unchecked result.** If start() fails after claim, coordinator calls ledger.fail() but ignores its return. If result identity mismatches, it also calls fail() and ignores persistence failure, then returns a rejection without flagging that the failure state may not be durably recorded. Other execution exception paths do surface failed fail() persistence. Source anchor coordinator.cpp:40–53.

**F-ENGTL-06 — incomplete durability/integrity format.** Journal records are hex-delimited snapshots; torn final append is ignored/truncated. There is no per-record checksum/MAC or fsync. Interior corruption fails replay rather than quarantining/repairing. No cross-process crash-injection tests are evidenced.

**F-ENGTL-07 — test coverage gap.** The donor suite tests dependency gating, CAS/stale claims, transition happy paths, reload, torn final record, concurrent instances sharing a file and lock behavior. It does not test empty completion evidence/revision, invalid transition injection, narrow-integer overflow, fsync/crash durability, failed append compensation, corrupted interior records, or evidence/artifact-digest binding. No exact donor build/test was executed in this sprint.

## 4. Authority and lineage

Candidate frozen CMake is 5-TU/1-test; donor frozen CMake is 6-TU/2-tests. Donor task-ledger source/test are a candidate-absent mechanism. Historical workflow #199 is not source-specific verification. No code-owner file was found at root or .github on PR head/base; technical owner and retention rationale are UNASSIGNED / NOT EVIDENCED. Donor inclusion does not authorize adoption.

## 5. Five actual bounded self-review passes

1. **Semantics/traceability:** re-read API, create/claim/start/complete/fail/block/requeue and replay; corrected dependency-cycle interpretation (creation order prevents cycles) and separated replay transition validation from CAS. Findings F-ENGTL-01/02.
2. **Build/test/reproducibility:** compared candidate/donor CMake, TU and test registrations; verified exact blob identities. No build/test execution; marked incomplete. Release assert behavior and source-specific CI gaps remain.
3. **Security/trust/persistence:** examined locking, encoding, parse validation, journal append/recovery and coordinator compensation. Findings F-ENGTL-03/04/05/06.
4. **Capability realism:** ledger is a useful durable control-plane state store, not an autonomous agent workforce. Task orchestration remains synchronous at execution boundary; MessageBus is not wired into coordinator/EngineeringAgent and is in-memory best-effort. No claim of autonomous multi-agent capability.
5. **Hostile review:** checked source attribution, candidate-absent status, exact CI attribution, unsupported closure wording and whether findings are authorized for runtime edits. No source changes; runtime fixes require Director authorization. Re-review confirmed bounded report remains PARTIAL, not CLEAR.

## 6. Acceptance status

| Work | Status |
|---|---|
| Exact candidate/donor CMake/API/source/test identity | IMPLEMENTED (audit evidence) |
| Semantic/API and transition contract review | TESTED by source inspection only |
| Historical independent CI for exact donor task-ledger blobs | NOT VERIFIED |
| Local build/CTest | BLOCKED (environment DNS/repository access) |
| Defects corrected in runtime | NOT AUTHORIZED |
| Independent Reviewer | NOT REQUESTED |
| Blind Fresh Tester | NOT REQUESTED |
| Human owner / authority / retention | NOT EVIDENCED |
| Path semantic/authority closure | OPEN |

No donor selection, adoption, retirement, deletion, baseline selection, merge/rebase, Gate A/B clearance or Foundation acceptance is implied.
