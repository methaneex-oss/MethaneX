# DF-02 EvolutionExperimentRunner Isolation, Trust and Consumer-Variant Adjudication — 2026-11-30

## Pinned identities and artifact
- Frozen candidate PR #192: `caf87986dfea7aca75728818651c8687e9f5faf0`.
- Frozen donor PR #97: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.
- Branch/blob artifact workflow #45470173876, artifact #14956148301, SHA-256 `9902957475c76f4840d1d280c7d4f50537941e9445810afb805132374a328f38`.
- This path has 17 implementation blobs and 13 header blobs (candidate/donor + alternate versions). All versions were identity/feature-level scanned; candidate/donor and selected high-impact variants were semantically inspected. Candidate/donor tests and CMake reachability were compared. No source change, baseline, adoption, retirement, deletion or gate action.

## Candidate/donor exact source and test refs
| Path | Candidate blob | Donor blob |
|---|---|---|
| `include/jarvis/core/evolution_experiment_runner.hpp` | `38668879bec3e1cd5d8bcdf884edad819b1573d6` | `eb7f5c23a47054d1e60aa65f28627199f511645d` |
| `src/evolution_experiment_runner.cpp` | `83d3c26e589cd16151818774a81ccb62f9d514fc` | `0545662ea0ef865feb0527207fc4c32ecb50566e` |
| `tests/evolution_experiment_runner_suite.cpp` | `08888276d875ce5e55f421e828f1bb4f061d1ea5` | `307fe75b42f804d9bb2b0e8199df1e9cf773e3c6` |
| `tests/evolution_brain_integration_suite.cpp` | `3164cbc19bfb056cdccfdd58f0be047226d41a86` | `59d7dd68c42eea18d488d8e5e6aa9f7a9a327ded` |
| `tests/evolution_canary_controller_suite.cpp` | `6acd8aedb7520aebe745b15a2a10c527262f28e0` | `80cac5df347987a9074e1ced43202f8759f797d7` |
| `src/process_isolation.cpp` | `eac7a12fafe36b6c5f463ad0a41caa3bb835a61c` | `8bb621fc986b4957f079bfdf99f4a1038949bc72` |


CMake candidate `c51816888e1bddb7bc00c59e72529524e27a0717`, donor `bc264ce7b4ae489404ca03ea6d9676d0330a6a56` both register `src/evolution_experiment_runner.cpp`. Test CMake candidate `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3`, donor `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261` both register runner, canary controller and brain integration suites. Registration is verified; current CTest execution is not.

## 1. Candidate vs donor behavior
- Candidate runner is a 23-line callback wrapper: resets candidate_executed, invokes `EvolutionSandbox::run`, accepts result fields if started/completed/not timed out/not output limited/result.isolated/finite fitness, sets executed and evaluates. It has no isolated-command runner or private evidence attestation. Candidate safety gate is weaker and candidate Brain integration tests direct proposal adoption.
- Donor runner (59 lines) resets executed/isolation, calls sandbox callback but explicitly sets `isolated=false` because callback-supplied Boolean is not proof. It adds `run_isolated_command`: process-backend result must be started+isolated+completed, not timed out/output-limited, exit code 0, nonempty output; stdout parses to a finite numeric value with trailing whitespace only. It then sets executed/isolation, evaluates and attests. This is stronger than callback-only, but numeric stdout still does not identify/authenticate the evaluator or measurement procedure.
- Candidate runner test uses a mock callback returning `isolated=true`; donor suite uses process-isolation backend and attestation, explicitly tests a callback that lies about isolation and rejects adoption. Candidate Brain integration suite is 1,600 chars; donor 15,929 chars and includes fail-closed legacy journal replay, isolated evidence, missing/equal/subthreshold/mismatched evaluation, compensation, rollback and replay contracts.
- Candidate canary suite (1,481 chars) tests basic record/adopt/rollback. Donor suite (5,069 chars) adds isolated evaluation, multi-observation canary, preview/observe, replay and journal-state contracts.

## 2. Source-version inventory — implementation
| Blob SHA | Tips | Branch-family signal / semantic family |
|---|---:|---|
| `00c3a4d504ec5aee73270cd7b54772cfab9c76a1` | 1 | `fix/evolution-lifecycle-review-20261029`; fail-closed legacy command/native evaluator |
| `1e496172b77f07b61fa6e4c70ff6e8873696b465` | 1 | `feat/evolution-experiment-runner`; early callback runner |
| `5233d99b709ffa2267bb34a4baea50ccffdb79a7` | 1 | `fix/evolution-evaluation-lifecycle-20261029`; rich protocol/evaluator |
| `5c625c72a617e53b467b8ba3747196fc584aa0ce` | 3 | `feat/prediction-developmental-validation`, `fix/evolution-authenticated-evidence`, `fix/evolution-authenticated-replay-final`; trusted registry/HMAC/rich protocol |
| `63b22246b311c4cfe99b5c9f65c096a8f6342aff` | 3 | lifecycle-final-review, lifecycle-reviewed, trusted-replay branch family; registry/rich protocol |
| `8d4cf370ac715758e3a41f7114e57cec6f437b70` | 2 | evaluation-lifecycle-CI and lifecycle-trust branch family; strict parser/interpreter check |
| `9a75ed106822e69b370729f146d912d27d5a5fdc` | 3 | executable-path-fd-isolation, lifecycle-release-candidate, replay-fail-closed; canonical-path/trial protocol |
| `a8f361ebefa1a20f8108412d35e24eb0afe5d603` | 2 | lifecycle-trust-final, lifecycle-verified; strict parser/interpreter check |
| `b216b6cc3e22debff7b6ee5ec26cb5228703a227` | 1 | `fix/evolution-trustworthy-lifecycle`; native evaluator/cases/revalidation |
| `c1f5b26971155d0c6077bd691cf5f4ebe20c6642` | 1 | `fix/evolution-isolation-review-remediation`; canonical path + registry/argument binding |
| `cdf956614786c53f963f588c28aa1ac2d7dbbaf9` | 1 | `fix/evolution-authenticated-replay`; registry/authenticated replay |
| `d3b40a00ecc8f05848a9a3efbee4b93b6fa5060f` | 1 | `fix/trusted-evolution-lifecycle`; local procedure trials/statistics |
| `ddaff9c7bea7e23b07e770d2e8f112d47de43cae` | 2 | lifecycle-CI-tests and lifecycle-verified-final; registry/rich protocol |
| `df4f20b7a0adf84e8372d40212ad2a2cabcc8cb3` | 1 | `fix/learning-layer-review-20261028`; callback-attestation variant |
| `eb6c71ad0b9444c6adf9617cba9ac631d23e9f6a` | 1 | `fix/evolution-lifecycle-ready-20261029`; trusted registry/rich protocol |

The exact branch refs and tip SHAs for every version are in the integrity-verified artifact. Feature families are not equivalent or monotonic; same branch names/tips do not imply acceptance.

## 3. Header/API variants (13 blobs)
Candidate `38668879...` is the callback-only API; donor `eb7f5c23...` exposes numeric isolated command. Alternates add different combinations:
- trusted evaluator registration and restore-attestation API: `02fcc192...`, `08b1c517...`, `0f8b1bf...`, `d07f0dc...`, `f13ddf...`;
- HMAC/authentication-key APIs: `02fcc192...`;
- local procedure evaluator and trial counts: `272e20b5...`;
- case-based native evaluator and revalidation: `71761027...`;
- generic evaluator callback API: `403c6907...`;
- command-only interface: `5d39168b...`;
- procedure + expected executable digest + native evaluation: `e6be19d9...`;
- direct evaluator measurement APIs: `d9138ea0...`.
These are incompatible interface contracts and must be paired with exact implementation/header/test/CMake versions.

## 4. Trust-boundary findings
### Numeric stdout is not evaluator identity
Donor `run_isolated_command` trusts a finite number from process stdout. Any command that prints an expected number can satisfy the parser. Backend isolation flags establish containment properties, not the measurement procedure's identity or scientific validity. Donor gate does not require trusted evaluator digest/evidence authentication.

### Alternate rich-protocol/HMAC implementation
Blob `5c625c72...`:
- requires backend no-new-privileges and network syscall block;
- trusted evaluator registry binds procedure ID, executable path, fingerprint and argument vector;
- response protocol validates experiment, parameter, role, procedure, evaluator fingerprint, artifact ID, trial index and finite measured fitness;
- evidence uses HMAC-SHA-256 and constant-time compare; key must be at least 32 bytes and is process-memory configured once.
However the executable fingerprint helper is FNV-1a 64-bit, not a cryptographic digest; the registry path is not canonicalized in this blob; the key has no rotation/revocation API and registry is process-local. HMAC authenticity cannot strengthen a weak evaluator identity hash or validate measurement methodology.

### Strict fail-closed/native evaluator variants
Blob `00c3a4d5...` makes numeric-only command path fail-closed and uses a registered local `IsolatedEvaluationProcedure` with baseline/candidate trials, evidence/config/artifact digests and confidence. This reduces arbitrary-output trust but does not establish evaluator authority or independent statistical validity by itself.
Blob `b216b6cc...` compiles a native evaluator path/case protocol and revalidation; its evaluation digest uses a non-cryptographic fingerprint, and revalidation is only meaningful if the evaluator/cases remain authoritative and unchanged.
Blob `d3b40a00...` runs a supplied local procedure in isolation and uses trial statistics; it has no trusted-evaluator registry or authenticated evidence.
Blob `e6be19d9...` requires expected evaluator digest but the fingerprint is FNV-64 and trust/key/revocation is not established.

### Path and process isolation
Branch `fix/evolution-executable-path-fd-isolation-20261029` process-isolation source blob `98ddc6ffbfb93b24404c8ba507df54d9e17099b1` resolves path-containing executables with `realpath` before child chdir, then executes via `execv` (or `execvp` for names without slash). It closes inherited descriptors, applies configured network namespace/no-new-privileges/seccomp requirements, and fails closed if required controls unavailable. It does **not** pin an opened executable FD/execveat; path replacement between resolution/fingerprint and execution remains a TOCTOU risk. Canonicalization alone is not race-free execution identity. Interpreter filtering is a basename blacklist of common shells; it is not a general executable allowlist.

## 5. Reverse-consumer reachability
All-ref artifact symbol `run_isolated_command`: 416 lexical rows across 8 consumer paths, 6 donor paths:
- runner header: 55 rows/11 blob versions/35 tips;
- coordinator source: 30/5/9;
- runner source: 70/14/33;
- sandbox source: 6/1/55;
- Brain integration test: 80/16/15;
- canary controller test: 50/10/17;
- runner test: 75/15/34;
- memory-learning-evolution persistence test: 50/10/36.
Candidate-tip absent. These are exact-blob lexical hits; source/API and CMake context must be checked for each. The 416 match rows are not 416 call edges.

## 6. Five review passes
1. **Correctness/semantics:** candidate/donor contracts, identity/feature scan of 17 implementation and 13 header versions, plus selected strict/local/rich protocol variants line-level compared; parser and evidence behavior inspected.
2. **Build/test/CI:** candidate/donor CMake registration and three test-source variants checked; no native CTest run in this audit.
3. **Security/trust/persistence:** callback false isolation, numeric-output spoofing, FNV-64 identity, HMAC key lifecycle, registry path binding, path TOCTOU, interpreter blacklist, replay/revalidation.
4. **Cognition/JARVIS:** experiments must test actual capability changes with independent evaluator, matched baseline/candidate and repeat trials; this machinery is governance/trust infrastructure, not cognition. Fictional self-improvement cannot justify unsafe source adoption.
5. **Hostile reviewer:** source alternatives contradict one another; none is accepted based on branch name or tip count. HMAC does not make evaluator claims true; sandbox containment does not prove evaluation quality.

## Disposition
Runner, header, process-isolation and test contracts remain PARTIAL. Exact candidate/donor and alternate identity evidence is reconciled; semantic disposition of all versions, dependency/API consumers, trusted evaluator authority, cryptographic identity, key lifecycle, executable pinning, independent behavior tests, provenance and retention remain OPEN. No implementation or gate change.


## Production reachability correction and direct consumer semantics

Exact frozen donor blobs were re-fetched:
- `brain.cpp` `dec9e5442b3ca4b81a7879855c6146b2619934cc`: no `EvolutionExperimentRunner::run_isolated_command` or `EvolutionExperimentCoordinator::run` call.
- `evolution_controller.cpp` `4e77ec2e5daa09a964132ca486b8c5ee1cebf2f5`: validates/records/replays provided `EvolutionExperiment` values and attestation; does not invoke runner/coordinator.
- `evolution_experiment_coordinator.cpp` `93d2e01c785ed4867efec07673cd802afbe27427`: calls `sandbox.run` for baseline and candidate callback; no `run_isolated_command` call. It attests only when every result's isolation bit is true.
- `evolution_sandbox.cpp` `364641cf3616db100dd54853d12293341d609116`: contains only a comment referencing `run_isolated_command`; callback Boolean is not accepted as trusted isolation evidence.
- `evolution_experiment_runner.cpp` donor `0545662ea0ef865feb0527207fc4c32ecb50566e`: defines `run_isolated_command`; no current donor production caller.

Thus the 416 lexical matches are not 416 call edges. Current donor has no Brain/controller/coordinator production call into the command runner; direct calls are in test suites, plus the implementation/declaration. The runner is a public standalone API, but the inspected Brain path does not wire the trusted process evaluator into experiment generation/recording/adoption. The callback coordinator cannot produce donor isolation attestation because donor sandbox deliberately marks callback results non-isolated. This is a material integration/reachability gap, not a CMake build failure.

The donor `evolution_experiment_runner_suite.cpp` explicitly uses `/bin/sh -c printf 0.86` as a successful evaluator fixture. This test validates process containment/result parsing, but it does not establish evaluator authenticity or measurement validity; it demonstrates that arbitrary numeric output is accepted by the donor runner when the process result is marked isolated. The alternate trusted-registry/HMAC suite variants reject unregistered evaluator identities, but are not the frozen donor test source.
