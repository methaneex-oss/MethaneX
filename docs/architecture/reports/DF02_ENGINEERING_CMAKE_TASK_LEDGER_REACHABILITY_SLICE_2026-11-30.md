# DF-02 Engineering CMake and Task-Ledger Reachability Slice — 2026-11-30

## Scope and authority

This is additive DF-02 Option A audit evidence only. No runtime/source implementation change, baseline selection, donor adoption/retirement/deletion, merge, rebase, retarget, review-state change, Gate A/B decision, Foundation acceptance or Stage A action was performed.

Exact live PR under review: #203, branch `docs/df02-option-a-full-semantic-adjudication-20261125`, head `64cafd7e07555e9515c4d8e69bb451f5a4330573`, base `docs/pr192-independent-findings-response-20261125` at `a56526ae5896dfd06293ccab64289fd75507dda5`. Candidate comparison ref: PR #192 frozen head `caf87986dfea7aca75728818651c8687e9f5faf0`. Donor comparison ref: PR #97 frozen head `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.

## Exact source evidence

| Path | Candidate | Donor | Finding |
|---|---|---|---|
| `engineering/cpp/CMakeLists.txt` | `7e2621c8678ad784d6e8c9e777b22b7c5310b855` | `44ad82199248b9a6a53d996d046e2e3eb8265f1c` | Candidate library lists 5 translation units and 1 test target. Donor adds `src/task_ledger.cpp`, `find_package(Threads REQUIRED)`, and `tests/task_ledger_suite.cpp` as a second CTest target linked with `Threads::Threads`. |
| `engineering/cpp/src/coordinator.cpp` | `44f42429e9730683bd8b529b37ea4e53c4b09c74` | `e175dd61aaa3d8302aba6381401305db9f034062` | Donor adds `dispatch_tracked`, linking durable task state to claim/start/run/complete/fail transitions. It attempts to surface completion/failure persistence errors, but the identity-mismatch branch calls `ledger.fail` and ignores its return value. |
| `engineering/cpp/src/task_ledger.cpp` | absent | `7acff8990319392c9984035a4a14cc83f7154072` | Donor-only append/reload ledger. Uses a sidecar OS file lock and reload-before-CAS, hex-delimited records, torn-final-record tolerance, and in-memory latest-record reconstruction. It flushes through `ofstream` but has no checksum/MAC, fsync boundary, or durable journal-integrity certificate. Integer parsing performs range validation for enum fields but narrows general unsigned values by cast. |
| `engineering/cpp/include/jarvis/engineering/task_ledger.hpp` | absent | `95d3f2e42be742f9e75aed8e55ea389723534a64` | Donor exposes queued/claimed/running/blocked/completed/failed transitions and a versioned CAS API. The public contract documents torn-final-write tolerance, not authenticated or crash-consistent persistence. |
| `engineering/cpp/tests/task_ledger_suite.cpp` | absent | `e90c062261c95ff99d4b1bdcb55ce7bfad0512ec` | Donor test source covers CAS staleness, restart reconstruction, incomplete final append tolerance, shared-ledger visibility and a two-thread race. It does not test checksum/MAC tampering, fsync/power-loss durability, malformed status-transition replay, process crash during append, or artifact-digest binding. |

## Build graph / reachability conclusion

The donor CMake graph is materially broader: 6 production translation units and 2 registered tests versus the candidate's 5 translation units and 1 registered test. The donor task-ledger source is therefore not merely an unreferenced blob; it is reachable through the donor static library and its dedicated CTest target. The candidate graph has no corresponding source/header/test registration.

The exact inspected graph does not establish that the donor ledger is authoritative, safe to adopt, or behaviorally sufficient. It establishes a donor-only capability boundary: durable multi-agent task coordination exists in one historical lineage, while the candidate lineage lacks that implementation and test surface.

## Semantic / authority findings

1. **Capability gain:** donor adds persistent task lifecycle state, cross-instance locking, reload-before-CAS and tracked execution.
2. **Authority weakness:** `dispatch_tracked` treats the durable record as authoritative for task definition, but its identity-mismatch failure path does not verify that `ledger.fail` succeeded. A failed durable transition can therefore be under-reported.
3. **Evidence weakness:** task completion accepts a result revision and evidence vector, but the inspected API does not bind artifact digests or an accepted-result identity to the ledger record.
4. **Integrity weakness:** append-only text records tolerate a torn final write but provide no cryptographic integrity check, no fsync contract, and no explicit degraded/read-only state after corruption.
5. **Replay/transition weakness:** the test contract demonstrates normal CAS behavior, not exhaustive legal-transition replay or hostile journal mutation.
6. **Ownership/retention:** no per-path human owner, retention rationale or retirement authority was evidenced by this slice. These remain Project Director decisions.

## Verification performed

Commands/tools actually executed in this run:
- Live PR metadata fetch for #203.
- Live repository metadata fetch.
- Exact immutable source fetches for candidate and donor paths listed above.
- Current-head combined status fetch: no status entries.
- Current-head workflow fetch: Native Brain Build run #2945 completed successfully; this only proves the workflow's configured Configure + Build path, not CTest, sanitizers, engineering build or behavioral closure.
- Pull-request review fetch: no submitted reviews returned.
- No local shell/worktree/build/test/static-analysis execution was available through the connected GitHub execution path. No native test result is claimed.

## Five distinct review passes

### Pass 1 — correctness / semantic traceability
Re-read the exact candidate/donor CMake and coordinator/ledger/test sources. Confirmed the source-count delta, registration edge, and tracked-dispatch path. No report contradiction found; no code fix authorized or needed.

### Pass 2 — build / test / CI / reproducibility
Reconciled the CMake target graph against the current-head workflow result. The current workflow success is Configure + Build only and does not execute the donor task-ledger test. No reproducibility claim beyond exact blob and target registration was made. No build/test fix possible without execution access.

### Pass 3 — security / authority / provenance / persistence
Inspected journal locking, serialization, replay and failure-return paths. Recorded missing integrity/authentication, fsync/crash-consistency and ignored failure evidence. No runtime fix performed because the task authorizes audit/evidence only.

### Pass 4 — architecture / cognition / MCU-JARVIS benchmark
The donor ledger improves control-plane reliability and delegated-work traceability, but it is infrastructure, not cognition. If Tony Stark built real JARVIS with this design, this slice would improve operational discipline and recoverability, but it would still be paperwork/control-plane scaffolding unless paired with validated perception, memory, prediction, learning, decision and outcome loops. No claim of adaptive intelligence follows from this ledger.

### Pass 5 — hostile fresh review
Attempted to falsify the strongest completion interpretation. The evidence supports “donor-only reachable task-ledger capability with explicit integrity/authority gaps,” not “candidate capability implemented,” “donor safe,” “tests passed,” or “DF-02 closed.” No scope violation or unsupported closure claim was found in this report.

## Disposition

Status: PARTIAL / OPEN.

Dependencies:
- Complete semantic and authority adjudication for the remaining 159-path inventory.
- Per-path owner/authority and retention evidence, or explicit Director disposition.
- Current-branch CTest/sanitizer/static-analysis evidence through an authorized execution path.
- Independent Reviewer and Blind Fresh Tester evidence after Builder-resolvable work is complete.

No baseline, adoption, retirement, deletion, Gate A/B clearance, Foundation acceptance or Stage A start is implied.
