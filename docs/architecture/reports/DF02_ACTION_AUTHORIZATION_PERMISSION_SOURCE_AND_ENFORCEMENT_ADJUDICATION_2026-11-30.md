# DF-02 Action Authorization Permission Source and Enforcement Adjudication — 2026-11-30

## Scope and pinned refs
Audit-only ActionAuthorizer API/implementation/test/CMake and ActionExecutor boundary comparison. No runtime edits, donor adoption, retirement, deletion, baseline selection, merge/rebase/retarget, gate or Foundation acceptance.

- PR #192: `25265f88f96a42d6e797d04c27ead0a076a378f4`.
- PR #97: `c1da222e6c94aeb3f2ad000392c21fe4fc81ab25`.

## Exact blob inventory
| Path | PR #192 | PR #97 |
|---|---|---|
| `include/jarvis/core/action_authorization.hpp` | `047f3f8d74c8558255750fbe14d29f7ae9153360` | same |
| `src/action_authorization.cpp` | `669bc86c8111ae9755bcd40715352b4fc71350d0` | same |
| `tests/action_authorization_suite.cpp` | `cf0cd95ec6fd83da756c305c54439a018cad796b` | `66127a2b574d5c44571332733edb800fb558bcaf` |
| `tests/CMakeLists.txt` | `dab0c52ab4dfe15e1e2cbccfa9e6c904abdf54e3` | `cbfd1fde52fffa6eeac025da2b7ddcb5ab493261` |

Authorization API/implementation are byte-identical. Test differences are the ActionAssessment aggregate initializer shape after the PR #97 developmental_context field was added; CMake registers the same target and CTest name.

## Authorization contract
1. Reject unless assessment.permitted is true and disposition is `execute`.
2. Normalize maximum risk: finite clamp [0,1], nonfinite -> 0. Normalize assessment action risk: finite clamp [0,1], nonfinite -> 1.
3. Reject when risk exceeds caller's maximum.
4. If reversible required, reject nonfinite reversibility or normalized reversibility < 1.
5. Every required permission must be nonempty and appear as an exact string in granted_permissions. No wildcard, hierarchy, role or alias semantics.
6. On success returns `authorized=true`.

ActionExecutor source checks authorization before calling the execution callback; the authorization suite verifies permission denial prevents callback invocation. This is a separate execution boundary from ActionModel's assessment output.

## Authority/security limits
- `granted_permissions` is an input vector supplied by the caller; this component does not authenticate the granting principal, issuer, expiration, scope, session, revocation, delegation or proof of consent.
- Authorization does not bind the assessment to a signed/current decision, action identity version, policy version, context or time; public structs can be constructed/modified by caller code.
- Required permissions are simple exact strings; no canonicalization, hierarchy, wildcard, or deny precedence. Empty required permissions are rejected, but empty/duplicate granted values have no additional semantics.
- Reversibility constraint is strict (normalized value must equal 1), which is fail-closed but may be too rigid for partial reversible operations. Risk and reversibility are caller-provided estimates, not measured/verified.
- ActionAuthorizer is not a full identity/authority control plane. Treat it as a local gate in an execution pipeline, not proof of authorization for external side effects. External provider trust, credential scope, revocation and persistence of authorization evidence need independent controls.

## Tests/build graph
The suite tests missing permission denial, exact permission allowed, maximum-risk denial, and ActionExecutor refusal before the callback. It does not test stale/forged assessments, revoked permissions, permission issuer/principal, expiration, context/action binding, partial reversibility thresholds, empty required permission, NaN/Inf action risk, callback execution under changed authorization, concurrency or real external provider. Native suite not run.

## Five distinct review passes
1. Correctness: traced each check and reject reason; PR #192/#97 source identical.
2. Build/test: target/CTest registration verified; build #2961 succeeded Configure+Build only; no CTest.
3. Security/authority: caller-granted strings are unauthenticated, no identity/expiry/revocation/binding; public assessment can be forged within code.
4. Cognition/real-JARVIS: gate provides a narrow fail-closed local constraint check, not an authority system; actual capability execution needs scoped credentials and auditable identity/consent.
5. Hostile review: rejected claim that this component alone securely authorizes external actions; tests prove only local denial path behavior in source assertions.

## Disposition
Action authorization PARTIAL/OPEN. Exact API/implementation/test/CMake and executor gate inspected. Independent review, owner/authority, retention, full external-provider reverse-consumer, and native execution remain unresolved. No source changes or authorization decision.
