# JARVIS Brain Research and Construction Plan

**Research cut-off:** 7 December 2026  
**Status:** Builder research package — proposed for Project Director review; not approved architecture  
**Repository:** `methaneex-oss/MethaneX`  
**Pinned repository baseline:** `main` at `4f07d772beae03c99a8dd58b174201a3aa3074b2`  
**Live implementation reference:** PR #214, head `baf01f16d188329c6f76263b7f383295d99460dd`  
**Purpose:** Research artificial cognitive architectures and the human brain, reconcile that evidence with the actual MethaneX codebase, and propose a bounded, testable, deadline-driven plan to build the JARVIS Brain.

> This document is a proposal. It does not approve a new architecture, change project governance, close existing gates, authorise merging, or claim that the Brain is complete. It is deliberately focused on the Brain; peripheral MCU cataloguing and product-interface work are not its centre.

---

## 1. Executive conclusion

JARVIS should be engineered as a **persistent, hybrid, experience-driven cognitive system**. It should combine explicit symbolic structures and constraints with learned representations and models, memory systems, predictive world modelling, reasoning, planning, attention, action selection, outcome evaluation, and controlled learning.

The research does **not** support copying one existing cognitive architecture wholesale. ACT-R, Soar, CLARION, LIDA, ICARUS, RCS/4D-RCS and OpenCog/Hyperon each illuminate different parts of the problem. They have different assumptions, strengths, implementation maturity and evaluation domains. The human brain also does not provide a single settled blueprint: its cognitive functions emerge from interacting, distributed, recurrent systems, and several prominent theories remain contested.

The strongest engineering direction is therefore a **modular hybrid architecture with explicit shared representations and controlled feedback loops**. It should preserve the repository's existing C++20 cognitive substrate and build on current modules rather than restart or replace them.

The most important research conclusions are:

1. **Memory must be more than a transcript or event log.** The journal is the durable history; episodic, semantic, procedural and working-memory functions need distinct retrieval, update, confidence, provenance and lifecycle semantics.
2. **The world model must distinguish observation, association, prediction and causation.** Repeated co-occurrence is not causal proof. Predictions need conditions, horizon, context, uncertainty and prospective evaluation.
3. **Learning must change future behaviour in a measured way.** It must transfer where justified, resist noisy or malicious feedback, retain useful knowledge, and avoid catastrophic forgetting.
4. **Attention and cognitive control are first-class mechanisms.** The system must allocate limited compute and working context, protect goals from distraction, detect conflict, and switch when evidence or priorities change.
5. **Reasoning should be hybrid.** Neural models are useful for perception, language, representation and candidate generation; symbolic structures, search, solvers and explicit constraints support traceability and verification.
6. **Planning needs an action-conditioned model of consequences.** Textual plausibility is not a world model. JARVIS must compare candidate outcomes, track uncertainty and replan from observed results.
7. **Metacognition must be evidence-linked.** A self-explanation must correspond to recorded beliefs, evidence, assumptions, uncertainty and actual execution—not a generated story after the fact.
8. **Safety, permissions, persistence, recovery and observability belong in the cognitive substrate.** They are not optional add-ons after intelligence is built.

The current repository already contains a meaningful cognitive scaffold. The immediate job is not to create dozens of new classes. It is to verify the existing components' semantics, connect them into reliable end-to-end behaviour, close defects and evidence gaps, and only then extend the architecture where the research and tests justify it.

---

## 2. Scope and definition of the JARVIS Brain

### 2.1 Brain objective

The Brain is the central cognitive system that turns experience into future adaptive behaviour:

`experience → representation/context → memory/belief → prediction → outcome/error → learning → changed future behaviour`

That loop must cooperate with:

`goals → attention → reasoning → planning → decision → authorised action → observed outcome`

The Brain is not:
- a chat interface;
- a wrapper around one LLM;
- a vector database or RAG pipeline;
- a fixed set of phrase-to-action rules;
- a collection of disconnected agents;
- a collection of modules whose only evidence is that they compile;
- a fictional MCU system whose capabilities can be assumed to be technically reproducible.

### 2.2 What is in this research

- Artificial cognitive architectures and their implementation lessons.
- Human brain systems relevant to memory, learning, prediction, attention, executive control, valuation, reasoning and action.
- Strengths to emulate functionally and biological limitations to avoid.
- Memory, world models, predictive learning, continual learning, neuro-symbolic reasoning, planning and cognitive orchestration.
- Current MethaneX architecture and source-level evidence.
- Proposed architecture, dependencies, milestones, tests, workflows, documentation and target deadlines.

### 2.3 What is not the first Brain build target

The following remain future capability integrations, not substitutes for building the Brain:
- a polished voice assistant or UI;
- production computer-use/browser control;
- full production speech, vision and video models;
- home automation, vehicles, robotics or physical actuators;
- distributed multi-device/cloud deployment;
- autonomous source-code self-modification;
- claims about machine consciousness or personhood.

The Brain must expose clean contracts that can eventually support these capabilities, but building all peripheral systems simultaneously would fragment the core effort.

---

## 3. Artificial cognitive architecture research

### 3.1 ACT-R — structured cognitive processing and memory

**Core idea:** ACT-R models cognition through specialised modules and buffers coordinated by a procedural production system. Declarative memory stores facts/experiences; procedural memory contains condition-action productions; modules handle functions such as vision, manual action, goals and retrieval.

**Strengths**
- Explicit separation of declarative and procedural knowledge.
- Clear processing cycle and module/buffer contracts.
- Useful model for bounded working context, retrieval and goal state.
- Strong history of computational cognitive modelling and behavioural predictions.

**Limitations**
- Primarily designed to model human cognition and task behaviour, not to provide a turnkey general-purpose artificial brain.
- Production-rule knowledge and module assumptions can constrain open-ended adaptation.
- Psychological fit to selected tasks is not equivalent to broad real-world intelligence.

**JARVIS lesson:** Adopt explicit memory types, controlled processing cycles, and clear module contracts. Do not adopt ACT-R's complete runtime or assume that a human-cognition model automatically solves open-domain reasoning.

Sources: [ACT-R background and architecture references](https://act-r.psy.cmu.edu/); [methodological review of cognitive architectures](https://link.springer.com/article/10.1007/s10462-020-09901-x).

### 3.2 Soar — deliberate problem solving, impasses and learning

**Core idea:** Soar represents a current problem state in working memory, proposes and selects operators, applies them to transform state, and creates subgoals when an impasse occurs. Chunking can convert problem-solving results into reusable procedural knowledge. Soar also supports reinforcement, episodic and semantic learning mechanisms.

**Strengths**
- Explicit goal/operator/state model.
- A principled mechanism for decomposing difficult problems when knowledge is insufficient.
- Experience-derived chunking can reduce repeated problem-solving and transfer solutions to similar situations.
- Long-term procedural, semantic and episodic knowledge are differentiated.

**Limitations**
- Requires useful task/domain knowledge and representations.
- Production systems can become difficult to maintain if knowledge is authored as a large rule collection.
- A successful chunk in a bounded problem domain does not establish generalisation to unrelated domains.

**JARVIS lesson:** Build a genuine impasse/uncertainty pathway: when the Brain cannot select a safe, justified action, it should gather evidence, retrieve knowledge, reason, plan or ask for clarification. Capture successful solutions as candidate skills only after testing their applicability and transfer.

Sources: [Soar architecture](https://soar.eecs.umich.edu/soar_manual/02_TheSoarArchitecture/); [Soar learning/chunking](https://soar.eecs.umich.edu/soar_manual/04_ProceduralKnowledgeLearning/); [Soar introduction](https://soar.eecs.umich.edu/soar_manual/01_Introduction/).

### 3.3 CLARION — explicit and implicit cognition

**Core idea:** CLARION is a hybrid cognitive architecture with interacting subsystems and dual representations. Its architecture includes an action-centred subsystem, a non-action-centred subsystem, a motivational subsystem and a metacognitive subsystem. It combines explicit symbolic processes with implicit/subsymbolic processes.

**Strengths**
- Recognises that deliberate reasoning and learned intuitive responses are different but interacting capabilities.
- Makes motivation and metacognitive regulation part of the architecture.
- Offers a way to model gradual skill acquisition instead of treating every decision as explicit symbolic reasoning.

**Limitations**
- The interaction between explicit and implicit representations is difficult to engineer and evaluate.
- A theoretical architecture does not automatically provide scalable, production-ready memory, multimodal perception or safe action execution.

**JARVIS lesson:** Preserve both explicit knowledge that can be inspected and learned representations/policies that improve through experience. The system should be able to explain when it used a verified explicit rule, retrieved evidence, a learned policy or a model-generated candidate.

Sources: [CLARION overview](https://academic.oup.com/edited-volume/34641/chapter-abstract/295173431); [CLARION reasoning research](https://www.tandfonline.com/doi/full/10.1080/09528130600557713).

### 3.4 LIDA and Global Workspace approaches — attention and information broadcast

**Core idea:** LIDA is a biologically inspired architecture associated with Global Workspace Theory. It includes perceptual associative memory, episodic and procedural memory, attention/functional consciousness and action selection. Competing contents can be selected for broader processing and broadcast to other cognitive components.

**Strengths**
- Treats attention and limited access to shared cognitive resources as architectural problems.
- Provides a model for coordinating specialist subsystems through a shared workspace.
- Makes memory, action selection and learning interact rather than operating as isolated pipelines.

**Limitations**
- LIDA includes theoretical commitments about consciousness and learning that should not be treated as settled facts.
- Its authors acknowledge challenges in bridging conceptual mechanisms and implemented systems.
- Global Workspace mechanisms can be useful for coordination without proving subjective consciousness.

**JARVIS lesson:** A shared cognitive workspace and attention-mediated broadcast are worth prototyping as engineering mechanisms. Do not label the Brain conscious or import the full theory as a factual claim.

Sources: [LIDA architecture paper](https://aaai.org/papers/0011-fs07-01-011-%EF%80%A0lida-a-computational-model-of-global-workspace-theory-and-developmental-learning/); [Learning in LIDA and implementation challenges](https://doi.org/10.1016/j.cogsys.2020.11.001); [Global Workspace / IDA architecture paper](https://pubmed.ncbi.nlm.nih.gov/17998071/).

### 3.5 ICARUS — grounded concepts and hierarchical skills

**Core idea:** ICARUS connects perceptually grounded concepts, beliefs, goals and hierarchical skills. When the system cannot execute an existing skill, problem solving decomposes the goal and can generalise successful solution traces into new skills.

**Strengths**
- Connects perception, knowledge, goals, skill retrieval and action.
- Distinguishes concepts from executable skills.
- Offers a practical model for acquiring reusable skills from successful problem solving.

**Limitations**
- Depends on explicit concept and skill representations.
- The scope of its skills and transfer depends on the task environment and representation quality.

**JARVIS lesson:** The Brain should learn reusable, typed skills with preconditions, expected effects, permissions, evidence and postconditions. A skill is not just a natural-language instruction or a memorised action sequence.

Source: [ICARUS learning mechanisms](https://cdn.aaai.org/ocs/4219/4219-17786-1-PB.pdf).

### 3.6 RCS / 4D-RCS — hierarchical real-time control

**Core idea:** NIST's Real-time Control System architecture uses layered, multi-resolution control nodes with sensory processing, world modelling, value judgement, behaviour generation and knowledge databases. Higher levels handle broader goals and longer time horizons; lower levels handle finer-grained control.

**Strengths**
- Designed for sensory-interactive, goal-directed control in real environments.
- Explicit hierarchical abstraction and real-time control concerns.
- Integrates perception, world modelling, value judgement and behaviour generation at each level.

**Limitations**
- Strongly shaped by robotics, manufacturing and control applications.
- Real-time control architectures do not, by themselves, solve broad language understanding, general knowledge acquisition or open-domain reasoning.

**JARVIS lesson:** Separate high-level deliberation from low-latency execution and safety control. Do not make the LLM or high-level planner responsible for deterministic motor/device control.

Sources: [NIST RCS overview](https://www.nist.gov/el/intelligent-systems-division-73500/overview); [RCS cognitive architecture paper](https://www.nist.gov/publications/rcs-cognitive-architecture-intelligent-multi-agent-systems).

### 3.7 OpenCog / Hyperon — graph knowledge and probabilistic reasoning

**Core idea:** OpenCog/Hyperon aims to combine symbolic knowledge structures, probabilistic reasoning, neural learning and agent mechanisms. AtomSpace is a graph/hypergraph-oriented knowledge substrate; PLN addresses uncertain logical inference.

**Strengths**
- Explicit shared knowledge representation.
- Rich relational structures and pattern-based inference.
- An ambitious approach to integrating probabilistic and symbolic reasoning.

**Limitations**
- Architectural breadth and conceptual ambition create substantial implementation and integration complexity.
- Public descriptions of a proposed stack are not evidence that every component is production mature or suitable for JARVIS's resource and reliability constraints.
- A large graph alone does not solve provenance, entity resolution, temporal validity or reasoning correctness.

**JARVIS lesson:** Evaluate graph/hypergraph representation and probabilistic logic as candidate techniques. Do not import an entire ecosystem without a benchmark proving it is better than the repository's existing representation and world-model components.

Sources: [OpenCog Hyperon overview](https://bgicommons.org/opencog-hyperon); [AtomSpace concepts](https://wiki.opencog.org/w/Hyperon%3AAtomspace); [PLN documentation](https://wiki.opencog.org/w/AI_Documentation).

### 3.8 Modern model-based agents and world models

Foundation models and tool-using agents provide useful language, perception and action proposal capabilities, but an agent loop is not automatically a cognitive architecture. A common loop—model inference, tool selection, execution, observation, state update, continue/stop—can fail through bad state, stale memory, prompt injection, invalid tool calls, hallucinated success and weak long-horizon planning.

World models attempt to represent how state evolves under observations and actions. Joint-Embedding Predictive Architectures (JEPAs) predict latent representations rather than reconstructing every pixel. This can support efficient planning, but the quality of the learned state and action space is critical. Recent work reports improvements in embodied spatial memory and planning, but results remain task- and benchmark-specific.

**JARVIS lesson:** Use foundation models as replaceable cognitive resources. The Brain owns state, memory, evidence, goals, policies, action permissions and outcome verification. Treat world-model predictions as hypotheses that must be calibrated and tested against future observations.

Sources: [Brain-inspired spatial cognition for embodied agents, Nature Communications (2026)](https://www.nature.com/articles/s41467-026-74358-5); [Agentic-JEPA preprint (2026)](https://zenodo.org/records/20237490); [UniJEPA preprint (2026)](https://arxiv.org/abs/2608.07409); [Skill-JEPA preprint (November 2026)](https://arxiv.org/abs/2611.26825).

### 3.9 Architecture comparison and selection implications

| Architecture | Most useful contribution | Main caution | JARVIS use |
|---|---|---|---|
| ACT-R | Memory types, buffers, procedural cycle | Human-task modelling is not general intelligence | Working context and retrieval design |
| Soar | Goals, operators, impasses, chunking | Rule/knowledge engineering and domain limits | Deliberation, subgoals and candidate skill learning |
| CLARION | Explicit + implicit learning, motivation, metacognition | Integration and evaluation complexity | Hybrid knowledge/policy learning |
| LIDA | Attention, workspace and broadcast | Consciousness theory and implementation gap | Workspace coordination, not consciousness claims |
| ICARUS | Grounded concepts and hierarchical skills | Representation/task dependence | Skill acquisition and reuse |
| RCS/4D-RCS | Hierarchical real-time control | Robotics/control focus | Separate deliberation from real-time control |
| OpenCog/Hyperon | Graph knowledge and probabilistic reasoning | Complexity and maturity verification | Selectively benchmark graph/logic techniques |
| JEPA/world models | Action-conditioned latent prediction | Latent quality, action coverage, OOD limits | Candidate predictive model, not entire Brain |

**Selection conclusion:** No single architecture wins across all requirements. The research supports a hybrid synthesis, but the exact module boundaries and data contracts must be tested against the existing repository before approval.

---

## 4. Human brain research: capabilities worth translating

The human brain is a distributed, recurrent, plastic biological system. The following regions are useful functional reference points, not isolated software components. Their functions overlap and depend on wider networks.

### 4.1 Hippocampal and entorhinal systems — episodic binding and relational memory

The hippocampus and entorhinal cortex are important for binding components of experience into episodic memories and supporting spatial/relational learning. Their interactions with neocortical systems contribute to memory consolidation, abstraction and retrieval. Replay during rest and sleep can reactivate experience-related patterns and contribute to longer-term memory organisation.

**Engineering translation**
- Preserve episodes with time, context, participants/entities, actions, outcomes and source evidence.
- Retrieve episodes by context and relational structure, not only text similarity.
- Revisit selected experiences during consolidation to extract reusable semantic knowledge or skills.
- Keep the original episode available so that a generalised summary can be traced back to evidence.
- Permit later evidence to revise derived knowledge without silently rewriting history.

**Do not copy:** Human memory is reconstructive and can be distorted. JARVIS should preserve provenance and distinguish the original event from later interpretations.

Sources: [The human hippocampus beyond episodic memory (2024)](https://www.nature.com/articles/s41583-024-00798-x); [Sleep's contribution to memory formation (Physiological Reviews, 2026)](https://doi.org/10.1152/physrev.00054.2024); [Hippocampal-cortical circuits and memory (2026)](https://pubmed.ncbi.nlm.nih.gov/42552872/).

### 4.2 Prefrontal cortex — goals, working context and flexible control

Prefrontal systems contribute to maintaining goal-relevant representations, selecting behaviour based on context, monitoring ongoing behaviour and adapting when conditions change. Recent work also emphasises structured relational representations and cognitive maps, not just a passive short-term storage buffer.

**Engineering translation**
- Maintain an explicit working context containing active goals, current state, constraints, evidence and pending decisions.
- Represent hierarchical goals and task context.
- Protect important tasks against irrelevant events, but allow controlled switching when new evidence changes priorities.
- Detect when the current plan no longer fits the state and trigger replanning.
- Make context and goal updates observable and replayable.

Sources: [Cognitive Control, Annual Review of Psychology (2025)](https://doi.org/10.1146/annurev-psych-022024-103901); [Cognitive Maps in the Prefrontal Cortex (2025)](https://pmc.ncbi.nlm.nih.gov/articles/PMC12614045/); [Timescales of learning in prefrontal cortex (2024)](https://www.nature.com/articles/s41583-024-00836-8).

### 4.3 Basal ganglia and dopamine systems — action selection and learning signals

Basal ganglia circuits contribute to selecting and learning actions. Dopamine signalling is strongly related to reward prediction error, but current research cautions against reducing dopamine to one scalar reward signal. It can carry information about reward features and other learning-relevant variables.

**Engineering translation**
- Separate outcome quality, task reward, prediction error, source reliability, novelty and information gain.
- Track action-outcome associations and their context.
- Compare candidate actions against goals and consequences.
- Learn preferences from repeated outcomes, but avoid turning one noisy reward into a permanent preference.
- Retain the evidence that justified a learned policy.

Sources: [What Role Does Striatal Dopamine Play in Goal-directed Action? (2024)](https://www.sciencedirect.com/science/article/pii/S0306452224001337); [The curious case of dopaminergic prediction errors and learning associative information beyond value (2025)](https://www.nature.com/articles/s41583-024-00898-8); [Explaining dopamine through prediction errors and beyond (2024)](https://www.nature.com/articles/s41593-024-01705-4).

### 4.4 Cerebellum — prediction and rapid error correction

The cerebellum is associated with specialised predictive and adaptive control. Recent reviews compare feedforward control policies with internal-model interpretations; the precise computational account remains an active research area.

**Engineering translation**
- Use specialised predictive components for narrow, repeatedly encountered control tasks where low latency matters.
- Compare predicted and observed outcomes.
- Update local models without destabilising unrelated knowledge.
- Keep fast control separate from slower high-level deliberation.

**Do not copy:** The cerebellum is not a general-purpose reasoning engine. Its specialised control principles should not be stretched into a complete model of intelligence.

Source: [Cerebellar circuit computations for predictive motor control (Nature Reviews Neuroscience, 2025)](https://www.nature.com/articles/s41583-025-00936-z).

### 4.5 Neocortical systems — abstraction and distributed knowledge

Long-term semantic knowledge is distributed across cortical systems. Consolidation can transform specific experiences into more abstract representations, although the exact transformation and storage mechanisms remain debated.

**Engineering translation**
- Maintain semantic knowledge separately from event history.
- Generalise across multiple episodes only when evidence supports the abstraction.
- Track the scope and exceptions of a generalisation.
- Preserve links from abstractions to source episodes.
- Allow new experience to refine, split or retire an overly broad concept.

Sources: [Sleep's contribution to memory formation (2026)](https://doi.org/10.1152/physrev.00054.2024); [Constructing Memories, Episodic and Semantic (2025)](https://pubmed.ncbi.nlm.nih.gov/40952833/).

### 4.6 Attention and salience networks — resource allocation

Attention is not simply a score attached to an event. It is a resource-allocation problem involving relevance, goals, novelty, uncertainty, urgency, interference and task switching. Cognitive stability and flexibility are both necessary: the system must avoid distraction while remaining able to change course.

**Engineering translation**
- Use explicit attention candidates and priorities.
- Account for current goals, deadlines, uncertainty, risk and opportunity cost.
- Provide starvation prevention and priority aging.
- Allow interruption only under defined conditions.
- Record why a signal received or lost priority.

Sources: [Principles of cognitive control over task focus and task switching (2023)](https://doi.org/10.1038/s44159-023-00234-4); [Cognitive flexibility as shifting brain network flows (2024)](https://www.sciencedirect.com/science/article/pii/S2352154624000354).

### 4.7 Human cognitive limitations JARVIS should avoid

- Limited working context and interference.
- Forgetting, reconstruction errors and source confusion.
- Confirmation bias and overconfidence.
- Habit persistence when context changes.
- Attention capture by novelty or emotional salience.
- Fatigue and inconsistent performance.
- Slow switching and competing goals.
- Incomplete introspective access to the causes of one's own decisions.

The engineering response is not to claim perfect memory or perfect rationality. It is to build explicit provenance, calibrated uncertainty, contradiction handling, resource management, audit trails, reproducible tests and reversible adaptation.

### 4.8 Consciousness is not a build requirement

Global Workspace, Integrated Information, Recurrent Processing, Predictive Processing and other theories make different claims about consciousness. There is no settled consensus that can justify claiming a software system is conscious because it has a workspace, memory, self-model or recurrent processing.

JARVIS should be evaluated on observable cognitive behaviour: learning, memory, reasoning, planning, adaptation, self-monitoring and reliability. Consciousness claims are explicitly excluded from the engineering acceptance criteria.

Sources: [An integrative, multiscale view on neural theories of consciousness (Neuron, 2024)](https://doi.org/10.1016/j.neuron.2024.02.004); [Consciousness in the Brain: An Integrative Review of Contemporary Theories (2026)](https://pmc.ncbi.nlm.nih.gov/articles/PMC13406589/).

---

## 5. Artificial and biological strengths: design principles

| Capability | Human/architecture insight | JARVIS engineering requirement |
|---|---|---|
| Few-shot learning | Reuse structured prior knowledge | Measure learning efficiency and transfer from small experience sets |
| Episodic memory | Bind experience to context and time | Preserve immutable episodes and context-rich retrieval |
| Semantic abstraction | Extract reusable patterns from episodes | Generalise with evidence, scope and exceptions |
| Procedural skill | Convert successful problem solving into reusable action | Skills have preconditions, permissions, effects and verification |
| Attention | Allocate scarce cognitive resources | Explicit scheduling, goal protection and interruption policy |
| Prediction | Anticipate likely future states | Action-conditioned, context-sensitive predictive models |
| Error correction | Compare expected and observed outcomes | Typed error signals with source reliability and uncertainty |
| Cognitive flexibility | Switch behaviour as context changes | Replanning and policy switching without losing task state |
| Distributed processing | Multiple specialised circuits cooperate | Modular subsystems with shared typed representations |
| Consolidation | Reorganise experience over time | Background/event-triggered memory review and abstraction |
| Self-monitoring | Track task progress and performance | Evidence-linked metacognitive state and capability health |
| Robustness | Biological systems adapt but are fallible | Fault isolation, replay, rollback, corruption detection and recovery |

---

## 6. Repository-grounded Brain audit

### 6.1 Baseline and inventory

The live default branch was inspected at `4f07d772beae03c99a8dd58b174201a3aa3074b2`.

The recursive Git tree contains:
- 211 tracked file blobs;
- 167 files under `core/`;
- 58 C++ implementation source files under `core/cpp/src/`;
- 48 C++ test source files under `core/cpp/tests/`;
- 12 Markdown documents under `docs/`;
- C++20 configured in `core/cpp/CMakeLists.txt`.

The audited main tree does not contain model weights, training datasets, ML training scripts or production model-serving manifests. That is consistent with a cognitive substrate under development, not a trained multimodal Brain.

### 6.2 Existing cognitive components

| Existing subsystem | Source evidence | Current engineering interpretation |
|---|---|---|
| Event journal and memory | `memory.hpp/.cpp` | Durable event continuity, memory tiers, ranked recall, metadata and promotion exist. Needs deeper semantics, scale, retrieval evaluation, provenance and corruption/recovery validation. |
| World model | `world_model.hpp/.cpp`, `world_state.cpp` | Symbolic facts, relations, confidence and disputed state exist. Must verify temporal validity, updates, contradiction resolution and state reconstruction. |
| Association and causal models | `association_model.cpp`, `causal_model.cpp` | Experience-derived associations and observational transition links exist. Association and observed transition frequency must not be represented as validated causality. |
| Representation and perception | `representation.hpp/.cpp`, `perception_pipeline.hpp/.cpp` | Typed semantic nodes/relations, modality labels, evidence spans and provider contracts exist. Production speech, audio, vision and video providers are not present in the audited main tree. |
| Reasoning | `reasoning.hpp/.cpp` | Bounded symbolic deduction/prediction/consistency functions exist. The current interface does not establish open-domain, probabilistic, analogical, counterfactual or natural-language reasoning at broad scale. |
| Goals and intent | `goals.hpp/.cpp`, `intent.cpp` | Stateful goals and eligibility exist. Goal selection and conflict resolution need behavioural validation across competing goals, deadlines and changing context. |
| Attention | `attention.hpp/.cpp`, `attention_state.cpp` | Salience/novelty/uncertainty/urgency abstractions exist. Need demonstrate allocation under contention, starvation resistance and interruption handling. |
| Planning and decision | `planning.hpp/.cpp`, `decision.cpp` | Candidate-action planning and scoring exist. The current planner operates on supplied candidate actions; it is not yet a general task decomposition and environment-planning engine. |
| Learning and adaptation | `learning_loop.hpp/.cpp`, `adaptation.cpp`, evolution learning components | Feedback-driven metrics and proposals exist. This is not equivalent to general continual learning, foundation-model training or validated real-world reinforcement learning. |
| Self-state and self-model | `self_state.hpp/.cpp`, `self_model.hpp/.cpp` | Activity, goals, workload, uncertainty, resources and capability health are represented. Persistence, accuracy and use in cognitive control need stronger evidence. |
| Reflection and self-testing | `reflection.cpp`, `self_testing.cpp` | Reflection and diagnostic abstractions exist. Explanations must be traced to actual reasoning evidence; diagnostics need fault injection and recovery verification. |
| Action and capability boundaries | `action_authorization.cpp`, `action_execution.cpp`, `capability_execution.cpp` | Permission/risk gates and provider boundaries exist. Current tests use stubs; they do not prove safe real-world side effects. |
| Evolution and resilience | `evolution_*.cpp`, `resilience.cpp`, `process_isolation.cpp` | Experiment, candidate, sandbox, adoption, canary, rollback and isolation components exist. Must verify transaction boundaries, candidate evaluation integrity and rollback under injected faults. |
| Cognitive runtime | `cognitive_cycle.cpp`, `cognitive_runtime.cpp`, `cognitive_workspace.cpp`, `cognitive_trigger.cpp` | An orchestrated cycle and event-driven worker runtime exist. Need end-to-end evidence for continuous operation, prioritisation, state coherence, backpressure, interruption and recovery. |

### 6.3 Existing blueprint and documentation conflict

Two repository documents need reconciliation before implementation planning is frozen:

- `docs/JARVIS_BRAIN_MASTER_BLUEPRINT.md` describes 20 construction layers and says the next target is Layer 1 — Self-State and Self-Model.
- `docs/JARVIS_PHASE_2_COMPLETION.md` says Phase 2 — Perception and Representation is structurally complete and the next phase is the World Model.

The repository already contains implementations and tests for many named later-layer capabilities. These statements may describe different phase/layer schemes or stale sequencing. They must not be treated as interchangeable. The proposed work must map every existing component and approved milestone to one canonical dependency graph before declaring the next phase.

### 6.4 Current PR and CI evidence

PR #214 is open, draft and unmerged. It is stacked on PR #212, which is stacked on PR #208. Their current recorded heads are:
- PR #208: `d15d446a854a36331a6a3aa08f2130c5d0929039`
- PR #212: `4abf48dfce491c4d409133b94882db7585bd47be`
- PR #214: `baf01f16d188329c6f76263b7f383295d99460dd`

At the current PR #214 head, GitHub Actions reports:
- Native Brain Build: **success** (build stage);
- Brain CI: **failure**;
- JARVIS Brain Tests: **failure**;
- Brain ThreadSanitizer: **failure**.

The failing test is `jarvis_experience_to_behavior_suite`. The reported assertion at `experience_to_behavior_suite.cpp:132` expects an adjusted temperature prediction to exist after feedback; the lookup returns no matching prediction. The same test failure appears in the native test workflow, ASan/UBSan test workflow and TSan workflow. Other tests in those runs passed, but the suite is not green. Root cause has not yet been established.

This is a blocking defect for the current learning integration. It must be investigated and corrected on its existing branch under the existing PR/gate structure. This research document does not modify that branch.

### 6.5 Existing research package reconciliation

PR #217 and PR #220 already cover MCU AI, the broader AI industry, model creation, multimodal systems, tools, robotics, compute, security and a pinned repository audit. They are open draft research proposals, not accepted architecture.

PR #220's repository audit is pinned to main `4f07d772...`, but its PR #214 evidence describes the earlier #214 head `b2981e...` and earlier green CI. That evidence is now stale relative to the live #214 head `baf01f...` and the failures above. Any combined final research package must explicitly supersede that stale status rather than silently repeating it.

---

## 7. Proposed JARVIS Brain architecture — recommendation for review

This is the recommended functional architecture to evaluate against the existing code. It is not a command to create every module anew. Existing code should be reused, corrected or extended according to contract-level evidence.

### 7.1 Cognitive substrate and durable continuity

Responsibilities:
- immutable sequenced event history;
- deterministic replay and snapshots;
- state ownership and transaction boundaries;
- concurrency and lifecycle rules;
- schema/version migration;
- integrity checks, backup and recovery;
- observability and diagnostic events.

**Core invariant:** every durable cognitive change must be reconstructible from verified events or a validated snapshot plus subsequent events.

### 7.2 Perception and evidence ingestion

Responsibilities:
- accept typed input from text, speech, vision, audio, sensors, tools and internal events;
- normalize observations without losing raw source references;
- attach timestamp, source identity, modality, confidence, reliability, privacy classification and evidence provenance;
- isolate provider failures and malformed output;
- represent uncertainty and ambiguity instead of forcing one interpretation.

Models/providers are replaceable. No external model becomes the Brain's identity.

### 7.3 Shared representation and world model

Responsibilities:
- entities, attributes, events, temporal/spatial relations and state transitions;
- versioned facts and beliefs;
- observed versus inferred versus predicted versus intervened states;
- competing hypotheses and contradictions;
- source-specific confidence and freshness;
- action-conditioned transition models;
- explicit uncertainty and out-of-distribution detection.

**Non-negotiable distinction:** observational association is not causal identification. Causal claims require appropriate intervention/evaluation evidence or must remain explicitly labelled hypotheses.

### 7.4 Memory architecture

Keep functionally distinct but interoperable stores:
- **Working memory:** current task, active goals, recent evidence, pending hypotheses and plan state.
- **Episodic memory:** what happened, when, where, with whom, under what context, and what followed.
- **Semantic memory:** general facts and concepts derived from evidence, with scope and provenance.
- **Procedural memory:** learned skills, policies and action sequences with preconditions and verification.
- **Associative/relational memory:** links among entities, concepts, events and contexts.
- **Autobiographical/self memory:** history of the Brain's own capabilities, decisions, actions, errors and adaptations.

Required operations:
- encoding, retrieval, ranking, consolidation, correction, supersession, decay, selective forgetting, conflict handling, privacy/retention enforcement and recovery.

The event journal remains the history; memory indexes and abstractions are derived, rebuildable or transactionally persisted state.

### 7.5 Attention and cognitive workspace

Responsibilities:
- score candidate information using goal relevance, urgency, novelty, risk, uncertainty, expected information gain and resource cost;
- select what enters limited working context;
- broadcast relevant state to reasoning, planning, memory and action-selection subsystems;
- protect ongoing tasks from irrelevant interruption;
- support explicit interrupt, defer, observe and ask-for-information decisions;
- prevent starvation and priority oscillation.

The workspace is an information coordination mechanism, not a claim of consciousness.

### 7.6 Knowledge acquisition and reasoning

Use cooperating reasoning modes with explicit limits:
- deductive and constraint reasoning;
- inductive pattern discovery;
- abductive hypothesis generation;
- causal and counterfactual reasoning;
- temporal and spatial reasoning;
- probabilistic reasoning under uncertainty;
- analogical transfer;
- model-assisted language reasoning.

Each result should carry premises, evidence references, assumptions, method, confidence/uncertainty, unresolved alternatives and verification status. Model-generated output is a candidate conclusion until checked against evidence and constraints.

### 7.7 Goals, motivation, planning and decisions

Goals should be durable stateful objects with priority, dependencies, deadlines, constraints, progress, owner and completion evidence.

Planning should support:
- hierarchical decomposition;
- candidate action generation;
- search/lookahead where justified;
- resource/time budgets;
- uncertainty and risk;
- alternative and contingency plans;
- observation requests;
- replanning when state changes.

Decision outcomes must include act, defer, observe, ask, recommend, reject or escalate. Action authorization remains an explicit separate boundary.

### 7.8 Learning and consolidation

The learning subsystem should combine multiple time scales:
- online updates to bounded metrics and local models;
- episodic replay and counterexample review;
- consolidation into semantic abstractions;
- procedural skill acquisition from verified successful traces;
- preference/value learning from outcomes;
- model training or fine-tuning only where separately justified and evaluated.

Every update needs:
- evidence and provenance;
- a defined target and context;
- an uncertainty estimate;
- a before/after behavioural measure;
- a rollback or supersession path;
- a test for unwanted transfer and forgetting.

A simple error complement such as `1 - mean_error` must not be called a calibrated probability. Calibration must be measured using held-out outcomes and metrics such as Brier score, log loss and expected calibration error where appropriate.

### 7.9 Metacognition, evolution and resilience

The Brain should monitor:
- what it knows and does not know;
- why it believes a claim;
- which model/tool produced a result;
- how well a capability performs;
- which goals and plans are active;
- when it should seek evidence or defer.

Evolution must remain a gated lifecycle:

`detect limitation → formulate hypothesis → generate candidate → isolate → evaluate against baseline → independently scrutinise → adopt under authority → monitor → rollback if needed`

Resilience must preserve unaffected cognition, isolate failures, recover from journal/snapshot state, verify recovery and record lessons.

### 7.10 Three interacting operating loops

1. **Fast control loop:** bounded, low-latency, deterministic or safety-rated execution for already authorised skills. It must not depend on a slow generative model for critical control.
2. **Cognitive loop:** interpret, recall, attend, reason, predict, plan, decide, act through permission boundaries, and evaluate outcomes.
3. **Consolidation loop:** review selected episodes, resolve contradictions, update semantic knowledge, evaluate skills and improve models under controlled conditions.

The loops communicate through typed events and state contracts. They must not share mutable state without explicit ownership and synchronization rules.

---

## 8. Core data contracts and invariants to specify before new feature work

| Contract | Minimum required fields/semantics |
|---|---|
| Event | Stable sequence, event time, source, type, schema version, payload, integrity metadata |
| Observation | Raw/source reference, normalized representation, modality, timestamp, confidence, reliability, privacy label |
| Evidence | Source identity, provenance, independent corroboration, freshness, scope, uncertainty, correction status |
| Belief/fact | Subject, predicate, value, validity interval, evidence set, confidence, disputed/superseded state |
| Prediction | Unique ID, semantic target, context, assumptions, horizon, predicted distribution/value, uncertainty, model version |
| Outcome | Prediction reference, observed value, source, timestamp, evaluation window, reliability, error type |
| Memory record | Tier, episode/context links, provenance, retrieval features, confidence, retention and supersession state |
| Skill | Preconditions, context, required capabilities, permissions, action steps, expected effects, postconditions, rollback |
| Goal | Objective, priority, dependencies, constraints, deadline, progress, status and completion evidence |
| Plan | Steps, predicted state transitions, resource/risk budgets, alternatives, validity conditions and replanning triggers |
| Decision | Selected option, rejected alternatives, supporting evidence, uncertainty, risk, permission disposition |
| Learning update | Target, evidence, update rule/version, before/after state, evaluation, adoption status and rollback record |

### Required invariants

- Event history is append-only; corrections are new events or explicit supersession records.
- Replay of the same valid history yields equivalent cognitive state.
- Derived memory indexes can be rebuilt or verified against the journal.
- Untrusted external content cannot silently become trusted memory or executable instructions.
- A fact's confidence is not detached from source reliability, freshness, scope and contradictory evidence.
- Prediction IDs and semantic targets are distinct; feedback must attach to the correct prediction and context.
- The system never treats lack of evidence as evidence of correctness.
- Action execution requires explicit authorization and verified postconditions.
- Model-generated explanations must reference real cognitive records.
- Learning cannot bypass candidate evaluation, safety checks or approved adoption boundaries.

---

## 9. Construction plan, goals, deadlines and exit gates

The dates below are **target planning dates**, not a claim that work is already running. The first deliverable is this research package. The implementation schedule starts only after Project Director approval of the plan and architecture direction. The schedule assumes approval by 10 December 2026; if approval occurs later, shift the dates while preserving dependencies.

### Stage 0 — Research and Director decision package

**Target:** 7–9 December 2026  
**Status:** In progress; this document is the initial package.

Deliverables:
- artificial cognitive architecture comparison;
- human brain functional research and limitations;
- repository-grounded current-state map;
- proposed architecture and module responsibilities;
- phased implementation plan, tests, workflows and deadlines;
- risks, unresolved questions and approval decisions.

Exit gate:
- source register is traceable;
- existing repository work is reconciled;
- architecture proposals are clearly separated from facts;
- no implementation is started under an unapproved redesign.

### Stage 1 — Baseline reconciliation and learning-path repair

**Target:** 10–12 December 2026, after approval.

Work:
- reconcile the Master Blueprint's layer sequence with the Phase 2 completion document and existing code;
- map every subsystem to one canonical dependency graph and status ledger;
- investigate and fix the current PR #214 failing integration test at exact current head;
- verify the PR #208 → #212 → #214 dependency and authority boundaries;
- establish reproducible baseline behavioural tests and CI evidence.

Exit gate:
- all required workflows green on the exact candidate SHA;
- failure root cause documented;
- no bypass of experiment-bound evolution adoption;
- independent review and blind test requests anchored to the exact new SHA;
- no merge or acceptance claimed.

### Stage 2 — Cognitive substrate, state and memory contracts

**Target:** 14–25 December 2026.

Work:
- formalise event, observation, evidence, belief, memory and prediction contracts;
- validate journal ordering, idempotence, replay, snapshot compatibility and corruption recovery;
- define working, episodic, semantic, procedural and self-memory semantics;
- evaluate retrieval by relevance, provenance, contradiction and temporal validity;
- add migration and retention tests where needed.

Exit gate:
- clean replay and restart equivalence;
- property/fuzz tests for malformed records and schema versions;
- corruption/failure recovery tests;
- memory retrieval precision/recall and stale/contradictory fact tests;
- bounded performance and storage measurements.

### Stage 3 — World model, uncertainty and prediction

**Target:** 28 December 2026 – 8 January 2027.

Work:
- reconcile facts, relations, events and temporal state;
- separate observation, association, prediction and causal hypothesis;
- add explicit context, horizon, uncertainty and model version to predictions;
- evaluate prospective predictions on held-out sequences;
- add counterexample, ambiguity, missing-data and distribution-shift handling;
- use interventions or controlled environments before asserting causal effects.

Exit gate:
- prospective predictive performance measured against baselines;
- no arbitrary predictions under balanced/conflicting evidence;
- calibrated uncertainty measured on held-out data;
- causal claims limited to what the experimental design supports;
- deterministic replay reproduces the same world state and prediction history.

### Stage 4 — Attention, workspace, reasoning, goals and planning

**Target:** 11–22 January 2027.

Work:
- define shared workspace contents and ownership;
- implement/verify goal conflict and context switching;
- improve reasoning beyond exact-key inference where benchmarks justify it;
- integrate evidence-aware hypothesis generation and contradiction handling;
- improve hierarchical task decomposition and dynamic replanning;
- test resource-aware candidate selection and safe defer/observe/ask decisions.

Exit gate:
- multi-step tasks complete under changing context;
- conflicting goals resolved according to explicit priorities and constraints;
- attention avoids starvation and handles urgent interruptions;
- reasoning conclusions retain evidence and assumptions;
- planner replans after invalidated assumptions and never executes unapproved actions.

### Stage 5 — Learning, skill acquisition and consolidation

**Target:** 25 January – 5 February 2027.

Work:
- integrate outcome feedback with semantic targets and context;
- separate prediction error, reward/fitness, information gain and source reliability;
- add episodic replay and controlled semantic abstraction;
- learn candidate skills from verified successful traces;
- test transfer, forgetting, interference, contradiction and noisy feedback;
- add evaluation gates and rollback for learned updates.

Exit gate:
- repeated experience causes measurable future behaviour change;
- transfer to related tasks is measured;
- unrelated tasks do not regress beyond agreed thresholds;
- noisy/contradictory feedback is contained;
- learning state survives restart and replay;
- calibrated uncertainty is not inferred from uncalibrated averages.

### Stage 6 — Integrated cognitive operation and metacognition

**Target:** 8–19 February 2027.

Work:
- integrate perception, memory, world model, attention, reasoning, planning, decision, action assessment and learning;
- validate event-driven runtime, backpressure, cancellation and concurrency;
- link reflections to actual evidence, plans and actions;
- test degraded operation, self-diagnosis and recovery;
- benchmark long-duration operation and cognitive resource use.

Exit gate:
- end-to-end tasks demonstrate the complete experience-to-behaviour loop;
- state remains coherent across restart and component failure;
- reflections are evidence-linked;
- runtime stress and sanitizers pass;
- performance and resource costs are measured.

### Stage 7 — Independent scrutiny and Brain acceptance package

**Target:** 22 February – 5 March 2027.

Work:
- builder self-review and defect correction;
- Independent Reviewer assessment;
- Blind Fresh Tester evaluation using fresh tasks and no implementation hints;
- adversarial, regression, security and persistence verification;
- resolve blocking findings and document residuals;
- submit exact commits, CI runs, test reports and decision records to the Project Director.

Exit gate:
- no unresolved blocking defects;
- independent review verdict and blind test evidence are recorded;
- all non-blocking residuals are explicit;
- Director decides acceptance, partial acceptance or rejection.

**Schedule qualification:** These are target dates for the bounded Brain foundation programme, not a guarantee of a finished general intelligence or complete MCU-equivalent JARVIS. If evidence reveals a major architecture defect, the affected stage must be re-estimated rather than hiding the delay or lowering the exit criteria.

---

## 10. Test and evaluation programme

A test passing is evidence for a specific property, not proof of the whole Brain. Tests must exist at four levels: component, subsystem integration, end-to-end behaviour and independent evaluation.

### 10.1 Component and contract tests

- input validation, type and schema compatibility;
- confidence and uncertainty bounds;
- ownership and concurrency invariants;
- deterministic state transitions;
- memory encoding, retrieval, update and supersession;
- prediction creation, resolution and duplicate feedback rejection;
- goal dependency and lifecycle;
- planner constraints and decision consistency;
- authorization and capability contracts.

### 10.2 Persistence and replay tests

- restart at every meaningful cognitive boundary;
- replay from an empty state and from snapshots;
- interrupted writes and partial journal tails;
- duplicate/out-of-order events;
- schema upgrades and old event compatibility;
- metadata sidecar mismatch;
- corrupted journal and recovery;
- concurrent readers/writers;
- event count, sequence and derived-state consistency.

### 10.3 Behavioural learning tests

- one-step feedback changes future prediction appropriately;
- repeated experience improves the relevant behaviour;
- contradictory evidence reduces or revises a prior belief;
- balanced evidence produces uncertainty, not arbitrary certainty;
- noisy or untrusted feedback is down-weighted or quarantined;
- learned knowledge transfers to related tasks;
- unrelated tasks remain stable;
- the system can recover after learning a bad candidate;
- behavioural changes survive restart;
- an independent task set confirms the change.

### 10.4 Reasoning and planning tests

- multi-step deduction and constraint satisfaction;
- competing hypotheses and contradiction handling;
- missing evidence and calibrated abstention;
- causal intervention versus observational correlation;
- temporal and relational reasoning;
- goal conflict, deadlines and resource budgets;
- dynamic replanning after a failed action;
- action alternatives and reversible decisions;
- no execution without required permissions.

### 10.5 Human-brain-inspired functional tests

These test engineering analogues, not biological equivalence:
- episodic retrieval by context and relation;
- consolidation into a semantic abstraction with provenance;
- attention under competing priorities;
- task stability versus flexible switching;
- skill learning after successful problem solving;
- predictive error correction in repeated control tasks;
- selective forgetting/supersession without destroying important history.

### 10.6 Reliability, security and performance tests

- ASan/UBSan and TSan;
- property-based tests and fuzzing;
- fault injection, crash recovery and rollback;
- prompt injection and memory poisoning;
- permission escalation and tool misuse;
- resource exhaustion and backpressure;
- long-duration operation and memory growth;
- latency, throughput, CPU/RAM/storage and recovery time;
- deterministic reproduction of reported failures.

### 10.7 Metrics

| Area | Measures |
|---|---|
| Memory | Retrieval precision/recall, provenance completeness, contradiction resolution, stale fact rate |
| Prediction | MAE/RMSE for numeric outcomes where suitable, log loss/Brier score, calibration error, horizon-specific accuracy |
| Learning | Trials to criterion, improvement over baseline, forward/backward transfer, forgetting, robustness to noise |
| Reasoning | Task success, validity, evidence coverage, contradiction rate, abstention quality |
| Planning | Goal completion, constraint violations, replan success, cost, risk and resource efficiency |
| Attention | Relevant signal capture, missed urgent events, starvation, interruption cost |
| Action | Authorization violations, verified postcondition rate, rollback success |
| Runtime | Latency, throughput, resource consumption, restart/replay time, failure recovery |
| Security | Injection success rate, privilege violations, memory poisoning success, data leakage |
| Generalisation | Performance on held-out contexts, unseen combinations and distribution shifts |

No single composite score should hide failures. Report each dimension and its confidence interval or sample size where meaningful.

---

## 11. Required engineering workflows

### 11.1 Build workflow

1. Select one bounded cognitive behaviour.
2. Define its current baseline and expected observable change.
3. Specify contracts, failure modes and dependencies.
4. Write a failing behavioural test before or alongside implementation.
5. Implement the smallest coherent change.
6. Run focused tests, full CTest, sanitizers and relevant stress tests.
7. Inspect logs and exact CI job steps.
8. Correct root causes, not symptoms.
9. Re-run on the exact final commit SHA.
10. Update documentation and evidence ledger.

### 11.2 Research workflow

1. Define the specific architectural question.
2. Prefer primary papers, official architecture manuals, peer-reviewed reviews and reproducible technical reports.
3. Separate established findings, active hypotheses, vendor claims and engineering inference.
4. Compare at least two plausible approaches.
5. Map findings to existing source code and tests.
6. State trade-offs, resource costs and failure modes.
7. Recommend only what can be tested in MethaneX.

### 11.3 Review and acceptance workflow

- Builder self-review and correction first.
- Independent Reviewer receives exact SHA, scope, expected behaviour, changed files and evidence.
- Blind Fresh Tester receives a task description and expected observable outcomes, not implementation hints.
- Findings are classified as blocking, non-blocking or informational.
- Blocking defects are corrected and all affected tests rerun.
- The Project Director receives the final evidence package and makes acceptance decisions.

### 11.4 Status labels

Every milestone must be labelled accurately:
- **Proposed** — recommendation awaiting approval.
- **Implemented** — code or documentation exists.
- **Builder-tested** — tests executed by the builder on a named SHA.
- **CI-verified** — named CI jobs passed on that exact SHA.
- **Independently reviewed** — independent review evidence exists.
- **Blind-tested** — fresh tester evidence exists.
- **Director-accepted** — explicitly accepted by the Project Director.
- **Blocked** — a specific unresolved dependency or failure exists.

---

## 12. Documentation deliverables

The following documentation should be maintained as the Brain is built. The research package itself is not a substitute for these living engineering records.

1. **Canonical Brain architecture:** module responsibilities, interfaces, data flow, dependency graph, ownership and runtime boundaries.
2. **Cognitive data contract specification:** events, observations, evidence, beliefs, predictions, outcomes, memories, skills, goals, plans and decisions.
3. **Memory design and persistence specification:** tiers, retrieval, consolidation, provenance, retention, replay, migration and recovery.
4. **World model and prediction specification:** state representation, transition model, uncertainty, causal boundary, prediction horizons and evaluation.
5. **Learning specification:** feedback types, update rules, transfer, forgetting, skill acquisition, evaluation and rollback.
6. **Reasoning and planning specification:** supported inference modes, search, constraints, uncertainty and replanning.
7. **Attention/workspace specification:** priority, resource allocation, interruption, broadcast and starvation control.
8. **Security and safety model:** threat model, permissions, memory trust, tool isolation, audit and recovery.
9. **Test strategy and benchmark report:** datasets/environments, scenarios, metrics, baselines and regression policy.
10. **Milestone/evidence ledger:** exact SHA, test runs, reviewer verdicts, known residuals and Director decisions.

Each document must be updated with implementation evidence; avoid duplicating the same plan across several stale documents.

---

## 13. Main risks and mitigations

| Risk | Why it matters | Mitigation |
|---|---|---|
| Architecture sprawl | Many modules can exist without coherent cognition | One canonical dependency graph; one bounded end-to-end behaviour at a time |
| Stale phase documentation | Different documents give different next-phase instructions | Reconcile blueprint, phase documents and live code before freezing sequence |
| Association mistaken for causation | Behaviour can adapt to spurious correlations | Label epistemic status; use interventions/controlled environments for causal claims |
| Confidence miscalibration | Overconfident decisions cause cascading errors | Evaluate on held-out outcomes; use calibration metrics and abstention |
| Learning instability | New evidence can damage prior knowledge | Replay, counterexamples, modular updates, regression and rollback |
| Memory poisoning | Untrusted tool/content can alter future cognition | Source trust, provenance, isolation, sanitisation and memory review |
| LLM overreach | Generated explanations can be mistaken for evidence | Models propose; evidence/constraints verify; actions use explicit permissions |
| Overly slow cognitive loop | Large models and planning can block time-sensitive work | Separate fast control, deliberative cognition and consolidation |
| Excessive compute/storage | Full-history processing does not scale | Retrieval indexes, snapshots, bounded working memory, tiered retention and profiling |
| False completion claims | Green compilation can conceal behavioural gaps | Exact-SHA evidence and independent blind testing |
| Scope drift | Interfaces and robotics can displace Brain work | Brain-first sequencing; peripheral integrations only after core contracts |
| Self-modification risk | Unverified changes can destabilise the Brain | Sandbox, evaluated candidates, independent checks, staged adoption and rollback |

---

## 14. Decisions requested from the Project Director

The Builder recommendation is to approve the **direction for further design and validation**, not to declare the architecture final or approve every future implementation detail.

1. **Brain-first priority:** approve the Brain as the primary construction target; voice, vision, computer-use, device and robotics work remain downstream integrations.
2. **Hybrid architecture direction:** approve investigation and incremental validation of a hybrid cognitive architecture combining structured symbolic state, learned representations/models, explicit memory systems, reasoning/planning and controlled learning.
3. **Human brain as reference:** approve using biological findings as functional inspiration, while rejecting literal brain-region-to-software equivalence and unsupported consciousness claims.
4. **Existing code preservation:** approve reuse and correction of the current MethaneX architecture; no restart or replacement without a separate evidence-backed decision.
5. **Evidence gates:** retain Builder self-review, Independent Reviewer, Blind Fresh Tester and Director acceptance as distinct stages.
6. **Schedule:** approve or revise the target stages and dates in Section 9. Dates are planning targets, not permission to lower test criteria.

No decision is requested about a specific database, LLM provider, neural architecture, model-training stack, robotics platform or production deployment yet. Those choices should follow from workload and benchmark evidence.

---

## 15. Research source register

### Cognitive architectures
1. Kotseruba & Tsotsos, *40 years of cognitive architectures: core cognitive abilities and practical applications* (Artificial Intelligence Review, 2020): https://link.springer.com/article/10.1007/s10462-018-9646-y
2. Soar official architecture manual: https://soar.eecs.umich.edu/soar_manual/02_TheSoarArchitecture/
3. Soar procedural learning/chunking: https://soar.eecs.umich.edu/soar_manual/04_ProceduralKnowledgeLearning/
4. Soar official overview: https://soar.eecs.umich.edu/home/About/
5. CLARION overview: https://academic.oup.com/edited-volume/34641/chapter-abstract/295173431
6. LIDA / Global Workspace paper: https://aaai.org/papers/0011-fs07-01-011-%EF%80%A0lida-a-computational-model-of-global-workspace-theory-and-developmental-learning/
7. Kugele & Franklin, *Learning in LIDA* (2021): https://doi.org/10.1016/j.cogsys.2020.11.001
8. NIST RCS cognitive architecture: https://www.nist.gov/publications/rcs-cognitive-architecture-intelligent-multi-agent-systems
9. ICARUS learning mechanisms: https://cdn.aaai.org/ocs/4219/4219-17786-1-PB.pdf
10. OpenCog Hyperon overview: https://bgicommons.org/opencog-hyperon
11. OpenCog AtomSpace: https://wiki.opencog.org/w/Hyperon%3AAtomspace
12. OpenCog Probabilistic Logic Networks: https://wiki.opencog.org/w/AI_Documentation

### Human brain, memory and learning
13. Della-Maggiore, *The human hippocampus beyond episodic memory* (Nature Reviews Neuroscience, 2024): https://www.nature.com/articles/s41583-024-00798-x
14. Lutz, Harkotte & Born, *Sleep's contribution to memory formation* (Physiological Reviews, 2026): https://doi.org/10.1152/physrev.00054.2024
15. Liu, Harvey & Fernandez-Ruiz, *Hippocampal-Cortical Circuits and Memory* (2026): https://pubmed.ncbi.nlm.nih.gov/42552872/
16. Badre, *Cognitive Control* (Annual Review of Psychology, 2025): https://doi.org/10.1146/annurev-psych-022024-103901
17. Miller & Constantinidis, *Timescales of learning in prefrontal cortex* (Nature Reviews Neuroscience, 2024): https://www.nature.com/articles/s41583-024-00836-8
18. Ruan et al., *Brain-inspired spatial intelligence for embodied agents* (Nature Communications, 2026): https://www.nature.com/articles/s41467-026-74358-5
19. Nguyen & Person, *Cerebellar circuit computations for predictive motor control* (Nature Reviews Neuroscience, 2025): https://www.nature.com/articles/s41583-025-00936-z
20. Hart, Burton & Balleine, *What Role Does Striatal Dopamine Play in Goal-directed Action?* (2024): https://www.sciencedirect.com/science/article/pii/S0306452224001337
21. Kahnt & Schoenbaum, *The curious case of dopaminergic prediction errors and learning associative information beyond value* (Nature Reviews Neuroscience, 2025): https://www.nature.com/articles/s41583-024-00898-8
22. Egner, *Principles of cognitive control over task focus and task switching* (Nature Reviews Psychology, 2023): https://doi.org/10.1038/s44159-023-00234-4
23. Lee & Engle, *Beyond Working Memory Capacity: Attention Control as the Underlying Mechanism of Cognitive Abilities* (2026): https://pmc.ncbi.nlm.nih.gov/articles/PMC12941818/
24. Hodson, Mehta & Smith, *The empirical status of predictive coding and active inference* (Neuroscience & Biobehavioral Reviews, 2024): https://pubmed.ncbi.nlm.nih.gov/38030100/
25. Storm et al., *An integrative, multiscale view on neural theories of consciousness* (Neuron, 2024): https://doi.org/10.1016/j.neuron.2024.02.004

### Continual learning and predictive models
26. *Continual Learning Inspired by Brain Functionality: A Comprehensive Survey* (2025): https://onlinelibrary.wiley.com/doi/10.1155/int/3145236
27. Han, *Continual learning of multiple cognitive functions with a brain-inspired temporal development mechanism* (National Science Review, 2026): https://doi.org/10.1093/nsr/nwag066
28. *Advances in continual learning: A comprehensive review* (Expert Systems with Applications, 2025): https://doi.org/10.1016/j.eswa.2025.128739
29. *Continual Learning of Large Language Models: A Comprehensive Survey* (ACM, 2025): https://doi.org/10.1145/3735633
30. *Agentic-JEPA: A Self-Supervised World Model for Planning in Text-Based Agent Environments* (2026 preprint): https://zenodo.org/records/20237490
31. *UniJEPA: A Unified Joint-Embedding Predictive Architecture for Task-Agnostic Visual World Modeling* (2026 preprint): https://arxiv.org/abs/2608.07409
32. *Skill-JEPA: Learning Planner-Aligned Action Spaces for World Models* (2026 preprint): https://arxiv.org/abs/2611.26825

### Repository evidence
- Main baseline: https://github.com/methaneex-oss/MethaneX/tree/4f07d772beae03c99a8dd58b174201a3aa3074b2
- Master Brain blueprint: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/docs/JARVIS_BRAIN_MASTER_BLUEPRINT.md
- Phase 2 completion document: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/docs/JARVIS_PHASE_2_COMPLETION.md
- Architecture overview: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/docs/ARCHITECTURE.md
- Current learning integration PR: https://github.com/methaneex-oss/MethaneX/pull/214
- Expanded AI/MCU research dossier: https://github.com/methaneex-oss/MethaneX/blob/research/mcu-ai-industry-full-20261207/docs/research/2026-12-07_MCU_AI_AND_MODERN_AI_INDUSTRY_EXPANDED_RESEARCH.md

---

## 16. Final builder position

The evidence supports a Brain-first programme, but it does not support pretending that JARVIS already has a complete artificial brain. MethaneX has a meaningful cognitive substrate and a large set of named components; the remaining work is to prove their semantics, make their interactions reliable, close gaps in memory/world modelling/reasoning/learning, and demonstrate end-to-end adaptive behaviour.

The recommended path is not to add every fashionable AI technique. It is to construct a coherent system in which each subsystem has a precise role, evidence-bearing contracts, observable state transitions, behavioural tests and controlled failure recovery.

**Recommended first implementation gate after Director approval:** reconcile the canonical phase/dependency graph and repair the currently failing PR #214 behavioural integration test. Then validate the memory/world-model/prediction contracts before adding new high-level capabilities.

**Current status:** research package proposed; architecture not approved; no runtime code changed by this research task; no PR merged; no independent research verdict claimed; no Director acceptance claimed.
