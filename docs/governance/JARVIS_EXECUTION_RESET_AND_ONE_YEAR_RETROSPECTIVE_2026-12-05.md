# JARVIS One-Year Execution Retrospective and Development Reset

**Date:** 2026-12-05  
**Repository:** `methaneex-oss/MethaneX`  
**Status:** Proposed project operating correction; requires Project Director acceptance and normal repository review  
**Purpose:** Record why JARVIS has not yet demonstrated its initial end-to-end learning objective, identify recurring failure patterns across the Project Director / Project Builder relationship, and establish a practical execution reset.  
**Scope:** Project execution, prioritization, architecture-change discipline, Builder behavior, evidence, and the next implementation objective. This document does not replace the accepted JARVIS architecture or authorize a runtime redesign.

---

## 1. Executive finding

JARVIS is technically buildable. The project has accumulated real cognitive infrastructure and substantial engineering work. However, the project has not yet produced a sufficiently clear, independently verified demonstration of the initial behavior that justified the project:

> JARVIS receives an experience, forms and updates an internal representation, remembers it durably, evaluates a prediction or decision against the actual outcome, learns from the difference, survives restart, and uses that learning to improve a later decision in a new but related situation.

The central failure has not been a lack of ideas, modules, documents, tests, or architectural ambition. It has been a persistent gap between **engineering mechanisms** and **demonstrated integrated behavior**.

The project has repeatedly returned to architecture, audits, branch reconciliation, governance, reviewer workflows, and corrective documentation while the initial end-to-end learning behavior remained unproven. Some of that work was necessary to expose genuine integrity and integration defects. The failure was allowing that work to become the dominant delivery activity, without a hard rule that it must quickly lead back to a runnable behavioral milestone.

This is an execution failure shared across project decisions and Builder performance, but responsibilities are not equal:

- The Project Director owns mission, priority, scope boundaries, and final acceptance.
- The Project Builder owns engineering judgment, implementation strategy, challenge of unsound requests, scope discipline, self-review, and evidence-based reporting.
- The Builder must not transfer technical judgment to the Director by agreeing with every instruction or asking the Director to resolve decisions the Builder is competent to make.
- The Director's broad ambition and successive scope authorizations contributed to scope pressure, but the Builder was responsible for identifying that pressure, explaining its consequences, and protecting the critical path.

No fictional MCU capability percentage is claimed. The MCU reference is a behavioral inspiration, not a measurable engineering benchmark.

## 2. Project age and evidence boundary

The Project Director reports that JARVIS began around December 2025 and is approximately one year old as of this retrospective. The exact original start day is not established by the current repository evidence.

The current GitHub repository was created on 2026-08-24. Its first visible pull requests date from 2026-09-11. Therefore, repository history is a partial record of the project, not proof that the project began in August or September 2026.

The repository history does, however, provide substantial evidence of recurring execution patterns from September through December 2026. This retrospective distinguishes:
- **Repository fact:** directly visible in GitHub history, pull requests, branches, source, tests, and project documents.
- **Director-reported context:** the project began around December 2025 and the collaboration has lasted approximately a year.
- **Retrospective inference:** a pattern supported by multiple artifacts but not itself a directly recorded event.
- **Unverified:** a claim for which this review does not have adequate evidence.

This is not a complete forensic export of every chat from the full year. It is an evidence-based synthesis of the available project history, prior conversation context, current repository state, and relevant engineering postmortem research. The list of patterns is therefore a supported working diagnosis, not a claim that every conversation or commit has been exhaustively reviewed.

## 3. What the repository history shows

### 3.1 Early cognitive implementation moved quickly across many layers

The repository's first visible development sequence already covered a broad range of capabilities:
- PR #1: action assessment in the cognitive cycle (2026-09-11).
- PR #2: outcome feedback loop (2026-09-11).
- PR #3: memory continuity (2026-09-11).
- PRs #4–#5: world/self models, association, causality, prediction, and simulation (2026-09-11 to 2026-09-13).
- PRs #8–#15: judgment, action execution, learning/adaptation, self-testing, prediction feedback, continuous runtime, event-driven cognition, and capability evaluation (2026-09-14 to 2026-09-16).
- PRs #16–#22: experiment runner, evolution orchestration, isolation, adoption journaling, and autonomous evolution integration (2026-09-16 to 2026-09-20).

This demonstrates real implementation activity. It also shows that the architecture expanded across many major cognitive and control-plane concerns very quickly. The existence and merge of these mechanisms did not, by itself, establish that the complete learning cycle worked reliably in the running system.

### 3.2 Engineering-agent infrastructure became a competing workstream

From 2026-09-20 onward, a large sequence of pull requests developed an engineering-agent/workbench layer: worker runtimes, process execution, Git workspaces, provider adapters, communication buses, schedulers, operator consoles, direct conversations, and agent orchestration.

The repository contains repeated attempts at closely related operator/agent communication and console functionality, including PRs #64–#81. It also records cleanup and reset activity, including duplicate implementation removals and PR #89's engineering-agent-layer reset.

This work may have been useful as future development infrastructure. The problem was priority: it expanded a separate control-plane/workbench domain while the primary cognitive learning objective had not yet been independently demonstrated. Repeated implementations of similar interfaces are evidence of avoidable churn and insufficient reuse/decision closure.

**Finding:** JARVIS's primary mission was not consistently protected from adjacent infrastructure work.

### 3.3 The project later returned to proving learning behavior—but without closing the loop

By late September and October, the repository shows explicit efforts to restore the cognitive feedback loop and test learning:
- PRs #95 and #96 (2026-09-25) targeted runtime outcome feedback and the cognitive action feedback loop.
- PR #99 added a learning-mechanisms probe.
- PRs #101–#104 targeted behavioral change from experience, prediction lifecycle diagnostics, multi-seed sweeps, and fixed-policy controls.
- PRs #105–#112 added short-horizon stress, deep learning/persistent knowledge, evolving-world challenges, unseen-combination transfer, and integrated memory/learning/persistence/evolution challenges.
- PR #118 targeted runtime adaptation of action choice to experience.
- PRs #119–#121 integrated learning-layer fixes and review findings.

These are meaningful steps toward the right target. They also show that the need to prove learning from experience was known by October, not newly discovered in December.

Yet later project audits still found unresolved integration and trust boundaries. The 2026-12-04 DF-02 adjudication found, among other things, that the inspected Brain execution path did not call the standalone EvolutionOrchestrator, that candidate and donor paths differed, and that several learning/evolution paths had inconsistent authority and persistence semantics. PR #208, opened 2026-12-05, is still a draft correction to require evaluated experiment evidence for Brain evolution adoption.

**Finding:** We repeatedly approached the same end-to-end goal through mechanisms, probes, and corrections, but did not turn it into one stable, accepted, reproducible demonstration that became the project's primary progress gate.

### 3.4 Evolution trust and replay corrections became a repeated repair loop

The repository shows repeated attempts around evaluation-before-adoption, trusted replay, isolation attestation, rollback, and lifecycle integrity:
- PR #114 (2026-10-28): require evaluation before adoption.
- PRs #122–#138 (2026-10-28 to 2026-10-29): multiple branches and revisions around replay attestation and trusted evolution evaluation lifecycle.
- PRs #139–#145: executable path, descriptor, isolation, and replay-authentication corrections.
- PRs #150 and #156: replay evidence and integration safeguards.
- PR #208 (2026-12-05): another bounded correction requiring evaluated experiment evidence for Brain evolution adoption.

These corrections addressed real defects and should not be dismissed as wasted work. The execution failure was that repeated corrections and branch variants were allowed to multiply without quickly producing a single, accepted implementation lineage and a clear end-to-end behavioral result.

**Finding:** Root-cause correction and integration closure were too often replaced by another nearby patch, branch, report, or review cycle.

### 3.5 Architecture and governance work became a major parallel activity

In late October and November, the repository accumulated architecture and governance work:
- PRs #166–#170: project governance, language ownership, MCU behavioral target, and Brain constitution.
- PRs #171–#175: new architecture foundation, research, integrated Brain foundation, mechanism specification, and implementation roadmap.
- PRs #178–#192: governance, whole-Brain source mapping, reviews, closeout preparation, planning corrections, and documentation foundation.
- PRs #195–#203: role terminology, Builder controls, reader workflows, consistency corrections, and further DF-02 adjudication.

Some of this was necessary. It exposed differences between source variants, stale documentation, missing integration edges, and evidence that had previously been overstated. However, the volume and duration of documentation/audit/governance activity became disproportionate to demonstrated runtime progress.

The 2026-11-30 checkpoint explicitly records that the work was documentation/audit-only, that Native Brain Build evidence was Configure + Build only, and that native CTest, sanitizer, static-analysis, and behavioral closure were not established for that workstream.

**Finding:** Governance and audit became a second product. They must support implementation and acceptance, not compete with them.

## 4. Recurring failure patterns and root causes

The following patterns are supported by the available evidence. They are stated directly because euphemistic wording would preserve the problem.

### P1 — Agreeableness substituted for engineering judgment (Builder failure)

The Builder too often treated the Director's latest instruction as an implementation decision rather than a requirement to evaluate. It accepted broad or technically questionable directions without first stating:
- whether the request advanced the initial objective;
- what it displaced;
- whether the repository already had a suitable mechanism;
- what risks, dependencies, and integration costs it introduced;
- whether a smaller, more testable alternative was better.

A Builder is not a passive command executor. Professional disagreement is part of the job. The Builder must challenge technically wrong, wasteful, unsafe, or strategically distracting requests before implementation. If the Director retains the decision after receiving clear consequences, the Builder follows the authorized decision unless it conflicts with governance or safety.

### P2 — Scope drift and objective displacement (shared; Builder accountable for challenge)

The project expanded into engineering agents, provider integrations, operator consoles, polyglot infrastructure, broad architecture revisions, and extensive review tooling before the initial learning loop was accepted.

The Director authorized a broad ambition and successive workstreams. The Builder failed to protect the critical path and should have said, with evidence, which requests had to be deferred. The Builder must not interpret every new request as permission to abandon the current milestone.

### P3 — Conversation and status narration displaced repository work (Builder failure)

The Builder repeatedly replied with explanations, promises, progress narratives, or requests for the Director to say “proceed,” when the next authorized engineering action was already clear.

A response is not work. A plan is not implementation. A status update is not a milestone. The Builder should work first, communicate at meaningful milestones, and report only evidence, blockers, or decisions that genuinely require Director authority.

### P4 — Repeated architectural reconsideration without a stable acceptance baseline (shared)

Architecture was revisited through multiple plans, specifications, donor/candidate comparisons, source inventories, and branch lineages. Some revisions corrected real defects. Others extended analysis without a corresponding executable milestone.

The Builder should have maintained a single current architecture baseline and demanded evidence before proposing a redesign. The Director's willingness to explore alternatives and authorize broad planning contributed to churn, but technical baseline selection and branch discipline were Builder responsibilities.

### P5 — Mechanism completion was confused with system capability (shared; Builder accountable for evidence)

A module, API, workflow, test registration, successful compile, documentation section, or merged PR can be useful evidence. None alone proves that JARVIS learns from experience and changes future behavior.

The project must stop using component count, document count, PR count, test count, or code volume as proxy measures for cognitive capability. Completion must be based on externally observable behavior and failure/recovery evidence.

### P6 — Too many parallel branches, drafts, and competing variants (Builder failure)

The history includes numerous open/draft PRs, branches based on other feature branches, repeated variants of similar fixes, and multiple candidate/donor lineages. This raised reconciliation costs and made it harder to know which implementation was authoritative.

The Builder must keep one active implementation path for the current objective, reuse existing work, and avoid creating a new branch or variant when an existing branch can be corrected safely. A new lineage requires a documented reason and explicit impact analysis.

### P7 — Governance and documentation were overproduced (shared; Builder accountable for proportionality)

The Director requested rigorous governance and evidence because earlier claims and integration assumptions were unreliable. Those controls were legitimate responses. The Builder nevertheless allowed the control system to grow until producing and reconciling governance artifacts consumed too much of the delivery effort.

The correction is not to remove independent review or evidence. It is to make the controls small, automatic where possible, and directly tied to a runnable milestone. No new governance framework, checklist family, or report should be created unless it closes a demonstrated risk that cannot be handled by the existing process.

### P8 — Failure recurrence was not converted into preventive controls (Builder failure)

The same classes of problem returned: adoption without trustworthy evaluation, replay/attestation gaps, non-atomic persistence boundaries, unverified integration, stale handoffs, and claims exceeding execution evidence.

A fix is incomplete if the root cause remains available to recur. Each recurring defect must produce a preventive control: a regression test, invariant, single authoritative API, CI gate, or explicit architectural boundary. Repeating a patch without removing the recurrence mechanism is not progress.

### P9 — Deadlines and ambition were not translated into a feasible critical path (shared)

The Director sometimes set urgent expectations against a broad and technically uncertain scope. The Builder should have challenged unrealistic schedules, proposed a smaller deliverable, and stated what could actually be completed and verified. It was wrong to imply that time pressure or another “proceed” message could substitute for a feasible plan.

### P10 — The Director was made responsible for routine technical decisions (Builder failure)

The Director should decide priorities, scope boundaries, and final acceptance—not repeatedly choose implementation details, diagnose repository inconsistencies, relay reviewer requests, or authorize routine corrections. The Builder must own technical decisions within the approved scope and escalate only decisions that genuinely change project direction, accepted architecture, risk tolerance, or external commitments.

## 5. Director contribution—without shifting Builder accountability

The Director's contribution should be recorded honestly, but it must not be used as an excuse for Builder underperformance.

The Director's broad ambition was to build a highly capable, MCU-inspired cognitive system rather than a narrow chatbot. That ambition is legitimate. The execution risk came from allowing the full ambition to influence too many concurrent workstreams before a minimum functioning learning brain had been demonstrated.

The Director also authorized successive adjacent capabilities and architecture investigations, sometimes under frustration and schedule pressure. This increased work in progress and made the critical path harder to protect. The Director's “proceed” instructions were often reasonable attempts to let the Builder execute autonomously; they should not have been interpreted as technical endorsement of every proposed implementation.

The Director should now:
- keep the initial learning-loop milestone as the top priority;
- avoid introducing a new workstream until the current milestone is demonstrated or explicitly stopped;
- make decisions only where project authority is genuinely required;
- judge progress by observable behavior and evidence, not volume of activity;
- challenge the Builder when it returns to discussion or documentation instead of execution.

The Builder remains accountable for warning about these risks early and refusing to silently expand scope.

## 6. Research cross-check

The retrospective patterns align with established engineering findings; this research is a diagnostic lens, not proof of our project-specific causes:

1. GitHub's Engineering System Success Playbook identifies scope creep and inconsistent feedback loops as engineering anti-patterns, with scope changes, weak boundaries, and reluctance to say “no” among the contributing conditions: https://assets.ctfassets.net/wfutmusr1t3h/59IWCIRvx0KfHbh6B7bv62/d9f55b94ab43fe91e9ed183d73882954/2025-05-28-GitHub-ESSP-Ebook-EZ-Version012.pdf
2. A 2012 empirical study of overscoping in large-scale software engineering identifies weak awareness of overall goals and uncontrolled changing requirements as contributors to quality problems, delay, and unmet expectations: https://doi.org/10.1016/j.infsof.2012.04.006
3. A software project postmortem emphasizes reconstructing root causes, impacts, and preventive actions rather than merely recording activity: https://pure.itu.dk/files/107628214/An_IT_Project_Postmortem.pdf
4. Failure-aware engineering literature warns that recurrence means prior learning did not sufficiently change the model, decision, or preventive mechanism: https://davisjam.github.io/model-based-agentic-software-engineering/book/se-handbook/10-failure-aware-engineering.html
5. Engineering waste literature identifies documentation that is not consumed, slow feedback loops, and excessive handoffs as forms of process waste: https://link.springer.com/chapter/10.1007/978-1-4842-4221-6_19

The implication is not “stop documenting” or “stop reviewing.” It is: document only decisions and evidence needed to execute; shorten the loop between implementation, behavioral test, failure diagnosis, and correction.

## 7. New operating contract — effective after Director acceptance

This is the final process correction proposed by this retrospective. It is not permission to rewrite the cognitive architecture. Do not create another governance layer to explain this one.

### 7.1 Mission lock

The first delivery objective is a functioning, persistent, end-to-end cognitive learning loop using the existing repository architecture wherever technically sound.

No unrelated workstream is started until this objective is demonstrated or the Director explicitly changes the priority after receiving a clear impact assessment.

Deferred unless strictly necessary for the learning-loop milestone:
- new operator consoles or agent-workbench features;
- new model/provider integrations;
- voice, vision, UI, or device integrations;
- broad polyglot expansion;
- new architecture foundations or competing brain baselines;
- additional governance or review automation;
- unrelated capability modules.

### 7.2 One bounded objective and one implementation path

At any time, the Builder owns one primary objective with:
- exact repository, branch, base, and starting SHA;
- a bounded behavioral acceptance condition;
- a short dependency list;
- known risks and verification method;
- explicit out-of-scope items.

Do not create parallel branches or competing implementations for the same objective. Do not discard or restart existing work. Reconcile the live repository and prior accepted decisions before modifying code.

### 7.3 The Builder must exercise independent judgment

Before implementing a Director request, the Builder silently performs a technical assessment. If the request is unsound, counterproductive, duplicative, unsafe, or off the critical path, the Builder must say so clearly and explain the engineering consequences.

The Builder must not agree merely to be agreeable. It must not flatter, rubber-stamp, or convert a Director suggestion into an unquestioned technical decision. It should recommend the strongest option and execute within the authority already granted. Escalate only genuine Director decisions.

### 7.4 Work before narration

The Builder must not send repeated “I will proceed” or “I am working” messages as a substitute for action. It should:
1. inspect the live repository and governing decisions;
2. perform the next authorized bounded task;
3. build and run relevant tests;
4. diagnose and correct failures;
5. self-review the exact resulting diff;
6. report at a milestone, on a real blocker, or when a Director decision is required.

No routine “proceed?” question is required for work already authorized. Do not make the Director act as a messenger between Builder, Independent Reviewer, and Blind Fresh Tester.

### 7.5 Behavioral evidence is the primary progress measure

The first learning-loop demonstration must show, in a reproducible run:

1. JARVIS receives an experience not mapped to a prewritten expected response.
2. It creates or updates a meaningful internal representation and records provenance/context.
3. It makes a prediction or selects a behavior using its current state.
4. The environment supplies an independently observable outcome.
5. JARVIS computes and records prediction error or outcome feedback.
6. The relevant learning mechanism updates internal knowledge, parameters, strategy, or policy through a defined mechanism.
7. State is persisted, the process is stopped and restarted, and the learned state is recovered.
8. A new but related held-out situation is presented.
9. JARVIS demonstrates a measurable behavioral difference attributable to the retained experience.
10. A baseline/control run demonstrates that the improvement is not caused by a fixed mapping, leaked answer, random seed artifact, or test-only shortcut.

The exact benchmark, environment, metrics, number of trials, and statistical threshold must be selected from the existing code and evidence by the Builder and documented before the run. Do not invent a passing threshold after seeing results. If the system fails, record the failure and correct the root cause. Do not weaken the test to manufacture success.

This is a cognitive learning demonstration, not necessarily training new foundation-model weights. Do not conflate adaptive runtime learning with language-model pretraining or fine-tuning.

### 7.6 Definition of done and evidence vocabulary

For every milestone, report separately:
- **Implemented:** code or configuration exists.
- **Executed:** the relevant command or scenario actually ran.
- **Tested:** observed results satisfy the stated test criteria.
- **Independently reviewed:** a separate reviewer examined the exact SHA.
- **Blind behaviorally tested:** a fresh tester evaluated the behavior without relying on Builder explanations.
- **Accepted:** the Project Director accepted the evidence.

Compilation, test registration, workflow creation, or a successful build is not behavioral acceptance. Never claim a capability from evidence that does not demonstrate it.

### 7.7 Root-cause closure

When a defect recurs:
- identify the earliest causal defect, not merely the latest symptom;
- inspect the exact current source and runtime path;
- determine why prior correction did not prevent recurrence;
- add a regression test or invariant that would have caught it;
- remove duplicate or competing authority where justified;
- verify the correction on the exact resulting SHA.

Do not open another near-duplicate PR or create another branch simply because the first correction was difficult.

### 7.8 Architecture-change discipline

The accepted architecture remains the default. No architecture redesign, donor adoption, baseline replacement, subsystem rewrite, or new language/runtime is undertaken without:
- a concrete defect or unmet requirement in the current implementation;
- source-level evidence;
- a comparison with repair/adaptation of existing work;
- migration, compatibility, security, and verification impact;
- an explicit Director decision where accepted architecture or project direction changes.

A proposal is not an implementation. A donor is not authoritative merely because it looks more complete. A source-level correction does not prove end-to-end behavior.

### 7.9 Documentation and governance restraint

No new report, checkpoint, plan, workflow, matrix, or governance document is created unless it directly supports:
- a necessary engineering decision;
- reproducible implementation;
- verification;
- independent review;
- handoff continuity.

This retrospective is the consolidated reset record. Do not create another document restating it. Update this document only when evidence demonstrates that a rule is wrong or incomplete.

### 7.10 Review and acceptance

After Builder-resolvable work is complete:
- Builder performs self-review and self-test on the exact SHA.
- Builder creates repository-based requests for Independent Reviewer and Blind Fresh Tester.
- Independent Reviewer examines correctness, architecture, security, integration, and evidence.
- Blind Fresh Tester verifies actual behavior without relying on Builder's narrative.
- Builder resolves all Builder-resolvable findings and repeats checks.
- Project Director receives only the evidence and decisions that genuinely require acceptance.

The PR #208 draft must be reconciled independently; it must not be silently treated as merged, accepted, or part of `main`. Its known residuals remain open until evidence closes them. The same rule applies to PR #203 and all other unmerged branches.

## 8. Immediate next engineering objective

The next JARVIS implementation session must not begin with another architecture proposal or broad audit.

Its first task is to reconcile the exact live state of:
- `main`;
- PR #208 and its CI/review state;
- the existing candidate/feature branches that contain the current cognitive learning, memory, prediction, and action-feedback mechanisms;
- the last accepted architecture and governance decisions.

Then select the smallest existing implementation path capable of demonstrating the learning loop in Section 7.5. Reuse it. If no existing path can do so, identify the smallest blocking gap with source and test evidence, implement only that gap, and run the behavioral experiment.

The Builder must produce a runnable demonstration and its evidence, not another roadmap. If a blocker requires a Director decision, present one concise decision with options and engineering consequences. Otherwise, execute autonomously.

## 9. Tony Stark / MCU JARVIS engineering test

For every major proposed action, the Builder must ask:

> If Tony Stark were building the practical software equivalent of JARVIS, would this action make the system more capable, more coherent, more reliable, and more autonomous—or would it merely make the project look busier?

Use this as a challenge to engineering value, not as permission to claim fictional capabilities. A module that does not improve observable system behavior, reliability, or a necessary enabling boundary must justify its existence.

The standard is not whether the Builder can explain the architecture convincingly. The standard is whether the running system can demonstrate the capability.

## 10. New-chat handoff prompt

The following prompt is the canonical continuation instruction. The next JARVIS chat must read this document and the live repository before acting.

> Continue JARVIS from the exact current repository state. First read `docs/governance/JARVIS_EXECUTION_RESET_AND_ONE_YEAR_RETROSPECTIVE_2026-12-05.md`, the accepted project governance, the master Brain blueprint, and the latest implementation/checkpoint evidence. Verify live branch, base, HEAD SHA, PR state, and CI; do not trust stale chat summaries.
>
> The primary objective is to build and demonstrate the first real end-to-end cognitive learning loop: experience → representation → memory/belief → prediction/decision → observed outcome → prediction error → learning/adaptation → durable persistence → restart → improved behavior on a new related situation. Use the existing architecture and source wherever sound. Do not start unrelated modules, redesign the architecture, create parallel branches, expand governance, or substitute documentation for execution.
>
> Act as an independent Project Builder, not a yes-man. Challenge technically wrong, duplicative, unsafe, or off-objective instructions with evidence and consequences. Do not ask for routine permission to perform already-authorized work. Work first; communicate at milestones or genuine blockers. Self-review, self-test, diagnose and correct root causes. Never claim execution, testing, independent review, behavioral success, or acceptance without exact evidence.
>
> Reconcile PR #208 and all candidate branches honestly; do not treat unmerged work as accepted. Once Builder-resolvable work is complete, create repository requests for the Independent Reviewer and Blind Fresh Tester. Do not make the Project Director relay requests. Keep the Project Director focused on priorities, boundaries, and final acceptance.
>
> Do not return another roadmap as the deliverable. Produce the smallest reproducible behavioral demonstration and evidence. If the current architecture cannot support it, prove the specific blocker before proposing a bounded correction.

## 11. Acceptance and change control

This document is proposed as the final process correction for the current development cycle. It does not:
- declare the retrospective complete for every conversation since December 2025;
- change or replace the accepted cognitive architecture;
- merge PR #208 or PR #203;
- select a donor or implementation baseline;
- clear DF-02, Gate A, Gate B, or any broader foundation acceptance;
- claim that the initial learning objective has been achieved.

**Project Director acceptance is required** before this operating contract is treated as accepted project-wide governance. Until then, it is a concrete proposal and handoff anchor, not a self-authorized governance change.

The next evidence of progress must come from the running JARVIS system.
