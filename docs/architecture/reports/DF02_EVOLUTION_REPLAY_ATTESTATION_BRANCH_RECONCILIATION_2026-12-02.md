# DF-02 — Evolution replay, attestation and lifecycle branch reconciliation

**Date:** 2026-12-02  
**Candidate source snapshot:** `674bf4b273ff9a3f91c6582d50b08ce4bd8fce51`  
**All-ref evidence:** workflow `45466755887`, artifact `14953933984`, SHA-256 `5d49f5bb81f646f295bfb5ea05ff6eb0a775d6933388c18072de0c9768a05ed7`  
**Scope:** Exact branch ownership and exact-tip build/test evidence for four evolution replay/lifecycle lines. No code adoption or baseline selection.

## 1. Branch matrix

| Branch | Exact tip | Donor paths | Donor-identical | Candidate-identical | Other variants | Exact-tip result |
|---|---|---:|---:|---:|---:|---|
| `fix/evolution-replay-evidence-20261031` | `ec1ce132d9d2c46f9562eeee42e6cfe8eee8ef7b` | 159 | 150 | 1 | 9 | Green; native and ASan/UBSan CTest 71/71; TSan workflow success |
| `fix/evolution-replay-attestation-20261029` | `1ff213900bfe50378a9c577d26cf26d962bb776f` | 159 | 156 | 1 | 3 | Build succeeds; native and sanitizer CTest each fail 1/71; TSan and other test workflows fail |
| `fix/evolution-authenticated-evidence-20261030` | `cc00afaebb4da58eb75993f0386eaab333e8282d` | 159 | 136 | 1 | 23 | Native build succeeds; native and sanitizer CTest each fail 1/71; TSan fails |
| `fix/evolution-lifecycle-trust-20261029` | `5f4595336ee3a94e0ee42bbd96ce6bee73087964` | 159 | 141 | 1 | 18 | Native build succeeds; native CTest fails 3/71, sanitizer CTest fails 6/71; TSan fails |

Counts are exact path/blob ownership values from the all-ref artifact. The donor-identical and candidate-identical flags are independent and may overlap when the donor and candidate blobs are the same; do not sum those columns as disjoint categories. They are not quality rankings.

## 2. Green replay-evidence line

At `ec1ce132...`, the alternate branch has 159/159 donor paths, 150 donor-identical and nine later variants. Its key evolution controller blob is `6d08a04db4886e398e2a15c4e6697f6ace26f459`, also present in the b627 branch. The controller exposes durable evaluation validation, replay, adoption validation, compensation after persistence failure, adoption replay, rollback replay and rollback restoration.

Exact-tip CI:
- [Brain CI 41159216168](https://github.com/methaneex-oss/MethaneX/actions/runs/41159216168): native and ASan/UBSan test logs each record 71/71.
- [Brain ThreadSanitizer 41159216135](https://github.com/methaneex-oss/MethaneX/actions/runs/41159216135): succeeded.
- [Native Brain Build 41159216142](https://github.com/methaneex-oss/MethaneX/actions/runs/41159216142): succeeded.
- [JARVIS Brain Tests 41159216145](https://github.com/methaneex-oss/MethaneX/actions/runs/41159216145): succeeded.

This is a green exact-tip replay/evolution line. It remains an alternate branch, not an accepted baseline.

## 3. Replay-attestation branch — rollback behavior fails

At `1ff213900...`, 156 of 159 donor paths are byte-identical and only three donor paths have later variants: `brain.cpp`, `brain_restored_api.cpp` and `evolution_brain_integration_suite.cpp`. The controller implementation itself remains donor-identical at this tip.

The exact-tip native and ASan/UBSan test jobs each report 99% passed, 1 of 71 failed. The failing assertion is in `core/cpp/tests/evolution_brain_integration_suite.cpp:62`:

`parameter != nullptr && parameter->value == parameter->baseline`

The test expects a replay/rollback path to restore the parameter to its baseline, but the observed value does not. The TSan test job also fails. This branch cannot be treated as a passing replay-attestation implementation.

Evidence: [Brain CI 40789170705](https://github.com/methaneex-oss/MethaneX/actions/runs/40789170705), [JARVIS Brain Tests 40789170767](https://github.com/methaneex-oss/MethaneX/actions/runs/40789170767), [ThreadSanitizer 40789170809](https://github.com/methaneex-oss/MethaneX/actions/runs/40789170809).

## 4. Authenticated-evidence branch — restart accepts a replay that should be rejected

At `cc00afaebb4...`, the branch contains a larger alternate evolution stack: adoption journal, evolution controller, experiment coordinator/runner/orchestrator, safety, process isolation and corresponding test suites. It has 136 donor-identical paths and 23 later variants.

The native build succeeds, but native and ASan/UBSan CTest each report 99% passed, 1 of 71 failed. The failing assertion is in `core/cpp/tests/evolution_brain_integration_suite.cpp:421`:

`!restarted.adopt_evolution_experiment(replayed)`

The test expects a restarted Brain to reject an already replayed adoption; the implementation accepts it. This is a material replay/authorization failure, not a formatting or test-discovery issue. TSan and the other test workflows also fail.

Evidence: [Brain CI 41031463736](https://github.com/methaneex-oss/MethaneX/actions/runs/41031463736), [JARVIS Brain Tests 41031463657](https://github.com/methaneex-oss/MethaneX/actions/runs/41031463657), [ThreadSanitizer 41031463629](https://github.com/methaneex-oss/MethaneX/actions/runs/41031463629).

## 5. Lifecycle-trust branch — several integration contracts fail

At `5f459533...`, the branch has 141 donor-identical paths and 18 later variants, including experiment coordinator/runner, process isolation, adoption journal and evolution controller implementations.

The native CTest job reports 96% passed, 3 of 71 failed. The sanitizer CTest job reports 92% passed, 6 of 71 failed. The failures include:
- `evolution_canary_controller_suite.cpp:92`: `replay_controller.replay_evaluation(replay_experiment)` returns false;
- `evolution_brain_integration_suite.cpp:211`: `brain.record_evolution_evaluation(experiment)` returns false;
- `evolution_experiment_coordinator_suite.cpp:52`: `isolated_batch.executed` is false;
- `evolution_experiment_runner_suite.cpp:51`: the experiment outcome is not `Improved`;
- `evolution_canary_controller_suite.cpp:40`: `controller.record_evaluation(experiment)` returns false;
- `evolution_brain_integration_suite.cpp:73`: `brain.record_evolution_evaluation(valid_adoption)` returns false;
- `evolution_opportunity_orchestration_suite.cpp:137`: `isolated_result.adopted` is not 1.

Evidence: [Brain CI 40854675902](https://github.com/methaneex-oss/MethaneX/actions/runs/40854675902), [JARVIS Brain Tests 40854675912](https://github.com/methaneex-oss/MethaneX/actions/runs/40854675912), [ThreadSanitizer 40854675840](https://github.com/methaneex-oss/MethaneX/actions/runs/40854675840).

## 6. Disposition

1. The `ec1ce132...` replay-evidence branch is the only one of these four exact tips with green native, ASan/UBSan and TSan evidence.
2. The `1ff213...` branch fails its baseline-restoration assertion; the `cc00afa...` branch fails its restart/replay rejection assertion; and the `5f4595...` branch fails multiple evaluation, isolation, replay and orchestration assertions.
3. A larger or more security-oriented implementation is not accepted merely because its API surface is richer. Exact behavioral failures are gating evidence.
4. No branch is selected as the source baseline. No evolution implementation is copied, adopted, merged, cherry-picked or retired. No runtime source or test code is changed.
5. DF-02 remains OPEN. These comparisons narrow the viable alternate evolution lines but do not complete the full 544-version semantic/authority reconciliation.
