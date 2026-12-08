# JARVIS Brain Research and Construction Plan

**Research cut-off:** 7 December 2026  
**Status:** Builder research package — proposed for Project Director review; not approved architecture  
**Repository:** `methaneex-oss/MethaneX`  
**Pinned repository baseline:** `main` at `4f07d772beae03c99a8dd58b174201a3aa3074b2`  
**Live implementation reference:** PR #214, head `734701c1a4866c72c3bec387ef0986a8e07f8413` (tree identical to corrected code commit `2f3c5cf395992428cba336622964c56a25825d35`)  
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

**Execution model:** continuous, task-driven LLM engineering. There is no sleep or human workday assumption in these estimates. Work proceeds across bounded tasks, with CI, repository access, test duration and independent-review turnaround as the real constraints. Dates are aggressive target checkpoints, not permission to skip evidence or claim work that has not happened.

**Target programme:** 7–14 December 2026, assuming the Director approves the architecture direction promptly. If a blocking defect or external review dependency takes longer, report the exact blocker and revised estimate; do not silently lower exit criteria.

### Stage 0 — Research package and Director decision

**Target:** 7 December 2026  
**Status:** Research proposal submitted in draft PR #221.

Deliverables:
- cognitive architecture and human brain research;
- repository-grounded architecture inventory;
- proposed Brain architecture and contracts;
- dependency-ordered build sequence, test programme and documentation plan.

Exit gate:
- Director reviews the scope and proposed architecture direction;
- unresolved decisions are explicit;
- no unapproved architecture is treated as accepted.

### Stage 1 — Baseline reconciliation and current learning-path repair

**Target:** 7 December 2026

Work:
- reconcile the Master Blueprint, Phase 2 completion document and live source tree into one canonical dependency/status map;
- verify the PR #208 → #212 → #214 stack and current heads;
- root-cause the failing `jarvis_experience_to_behavior_suite` test on the exact live #214 head;
- implement the smallest justified correction on the authorised working branch;
- rerun focused tests, full CI and sanitizers on the final SHA.

Exit gate:
- the failure is explained by a reproducible root cause;
- required CI workflows pass on the exact final SHA;
- the test demonstrates real future behavioural change, not merely metric creation;
- no gate is bypassed and no PR is merged.

### Stage 2 — Cognitive substrate and memory contract validation

**Target:** 8 December 2026

Work:
- specify and verify event, evidence, belief, memory and prediction contracts;
- test append-only journal behaviour, idempotence, replay, snapshots, migration and crash recovery;
- distinguish working, episodic, semantic, procedural and self-memory semantics;
- test retrieval against context, provenance, contradiction and temporal validity.

Exit gate:
- restart/replay equivalence;
- recovery from malformed, interrupted and corrupted records;
- retrieval and provenance tests pass;
- resource costs are measured on representative histories.

### Stage 3 — World model, prediction and uncertainty

**Target:** 8–9 December 2026

Work:
- reconcile facts, relations, temporal state and belief revision;
- distinguish observation, association, prediction and causal hypothesis;
- evaluate action-conditioned predictions prospectively;
- add context, horizon, uncertainty and model-version semantics where absent;
- test contradictory evidence, missing data and distribution shift.

Exit gate:
- predictions are evaluated against future observations on held-out sequences;
- uncertainty/abstention is measured rather than assumed;
- causal claims do not exceed the evidence;
- replay reproduces equivalent world state.

### Stage 4 — Attention, workspace, reasoning, goals and planning

**Target:** 9–10 December 2026

Work:
- define shared workspace ownership and update contracts;
- verify attention under competing priorities, interruption and starvation;
- test goal conflict, dependencies and context switching;
- extend reasoning and hierarchical planning only where baseline tests show a real gap;
- test replanning after invalidated assumptions and failed actions.

Exit gate:
- multi-step benchmark tasks complete under changing conditions;
- urgent events are not starved;
- conclusions preserve evidence and assumptions;
- planner can defer, observe or ask instead of inventing certainty;
- no action escapes its permission boundary.

### Stage 5 — Experience-driven learning and consolidation

**Target:** 10–11 December 2026

Work:
- separate prediction error, task reward, source reliability and information gain;
- validate semantic learning keys, context binding and duplicate/out-of-order feedback handling;
- add episodic replay and evidence-backed abstraction where needed;
- test candidate skill extraction from verified successful traces;
- evaluate transfer, forgetting, contradiction, noisy feedback and rollback.

Exit gate:
- repeated experience measurably changes relevant future behaviour;
- related-task transfer is measured;
- unrelated-task regressions are measured and bounded;
- feedback survives restart and replay;
- uncertainty is empirically evaluated, not inferred from an uncalibrated score.

### Stage 6 — Integrated cognitive operation and metacognition

**Target:** 11–12 December 2026

Work:
- run the full perception/experience → representation → memory/belief → prediction → decision/action → outcome → learning loop;
- test runtime scheduling, backpressure, cancellation, concurrency and degraded operation;
- ensure reflections link to real beliefs, evidence, plans and outcomes;
- fault-inject persistence, provider and subsystem failures;
- profile latency, memory growth and recovery.

Exit gate:
- end-to-end behavioural scenarios pass;
- adaptive changes survive restart;
- fault recovery is demonstrated;
- sanitizers and stress tests pass on the final candidate SHA;
- resource costs and known limits are reported.

### Stage 7 — Independent scrutiny and Director acceptance package

**Target:** 12–14 December 2026, subject to reviewer availability.

Work:
- builder self-review and correction;
- submit exact SHA and scoped evidence to the Independent Reviewer;
- run a Blind Fresh Tester against fresh scenarios without implementation hints;
- resolve blocking findings and rerun affected CI;
- assemble residuals, test evidence, review verdicts and decision record.

Exit gate:
- no unresolved blocking defect;
- independent review and blind-test results are recorded;
- residual risks are explicit;
- Director decides acceptance, partial acceptance or rejection.

**Schedule discipline:** The dates are compressed because execution is not organised around human sleep or office hours. They remain conditional on actual test results, repository/CI availability and independent reviewer response. If a gate fails, work continues on that bounded failure and the dependent deadline moves; quality criteria do not move. The programme is a focused Brain foundation sprint, not a promise of general intelligence or a complete MCU-equivalent system.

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



---

## Day 1 implementation baseline and reconciliation

**Evidence snapshot:** 7 December 2026; source code and CI evaluated against JARVIS PR #214 head `734701c1a4866c72c3bec387ef0986a8e07f8413`. The code correction is commit `2f3c5cf395992428cba336622964c56a25825d35`; the current head adds an empty commit solely to produce a fresh PR synchronization event. GitHub confirms the empty commit adds zero files and the tree is identical to the corrected code commit.

### 1. Resolve the apparent phase-order conflict

The two documents describe different things but currently present them as if they were the same construction sequence:

- `docs/JARVIS_BRAIN_MASTER_BLUEPRINT.md` defines a **conceptual dependency order** and says Layer 1 (Self-State/Self-Model) is next after Layer 0.
- `docs/JARVIS_PHASE_2_COMPLETION.md` records a **historical delivery milestone**: Perception & Representation completed, with World Model named as the next phase.

These statements cannot both be used as the single authoritative "next implementation" instruction. The phase record is evidence of a delivered milestone, not proof that every dependency in the master blueprint was built in that order. Conversely, the blueprint's layer numbering is a proposed architecture order, not proof that the repository has no later subsystems.

**Reconciliation rule for this build:** use the master blueprint to express conceptual dependencies; use phase records and source/tests to express delivery history. Do not infer completion or implementation priority from a phase number alone. Before a phase is called complete, verify its contracts and behavioral evidence in code and tests. The immediate Day 1 implementation order is therefore based on observed blockers and dependency checks, not on blindly following either document's "next phase" sentence.

### 2. Source-backed implementation inventory

The inspected C++20 core already contains source-level implementations and test targets for:
- persistent event journal, Brain state, beliefs, prediction records, and replay;
- perception/representation contracts and input handling;
- world-state and causal/association models;
- memory architecture and knowledge memory;
- self-model and self-state;
- attention and threat assessment;
- reasoning, intent, goals, strategy, planning, and decisions;
- action authorization, capability evaluation/execution, and action verification;
- learning/adaptation and prediction feedback;
- self-testing, healing, resilience, and evolution;
- cognitive workspace/runtime and cognitive-cycle orchestration.

This inventory means the repository is not an empty Layer 0 foundation. It also does **not** establish that these systems meet their behavioral exit criteria. Existing suite names and compilable APIs are not acceptance evidence. The research audit found no model weights, training datasets, training scripts, or model-serving manifests in the audited main-tree snapshot; therefore this C++ cognitive substrate must not be described as a trained general-purpose model.

### 3. PR #214 blocker: root cause and correction

The failing test was not evidence that the production prediction path had lost the temperature prediction. The test searched the stable semantic `Prediction.learning_key` for a suffix `.temperature`, while the cognitive cycle deliberately supplies the causal variable key itself (for this prediction, exactly `temperature`) as the stable learning key. The unique, cycle-scoped prediction ID has the `cycle.<sequence>.temperature` form; the stable learning key does not.

The test now compares the later prediction's `learning_key` to the exact `learned_prediction_learning_key` captured from the original prediction. This preserves the intended behavioral assertion: feedback from one cycle must be found on a later prediction of the same semantic variable. The correction changes only the test lookup; it does not weaken the confidence/adaptation assertions or alter production behavior.

- Original failing assertion: `experience_to_behavior_suite.cpp:132`.
- Correction commit: `2f3c5cf395992428cba336622964c56a25825d35`.
- Scope: test-only; no production source changed.
- CI verification: complete on current PR head `734701c1a4866c72c3bec387ef0986a8e07f8413`.
- Native Brain Build: PASS (`47801626953`).
- JARVIS Brain Tests: PASS (`47801626796`); standard and sanitizer jobs each passed 46/46 tests.
- Brain CI: PASS (`47801626900`); native and ASan/UBSan jobs each passed 46/46 tests.
- Brain ThreadSanitizer: PASS (`47801626840`); 45/45 tests passed, with `jarvis_process_isolation_suite` explicitly excluded by the workflow.
- `jarvis_experience_to_behavior_suite` passed in every applicable test job. The former blocker is closed at builder/CI level.
- Non-blocking compiler warnings remain in `evolution_rollback.cpp:23` for omitted `EvolutionHistoryRecord::reason` and `parent_experiment_id` initializers. These are outside the test-only correction and were not changed here.

### 4. Day 1 exit evidence

| Item | Status | Evidence / remaining gate |
|---|---|---|
| Identify architecture-document conflict | Complete | Master blueprint vs Phase 2 completion record inspected |
| Separate conceptual layers from historical delivery phases | Complete as a reconciliation rule | Recorded above; canonical-doc rewrite still requires Director acceptance |
| Inventory implemented cognitive subsystems | Source inventory complete; behavior not certified | Source/test audit; each subsystem still needs contract-level validation |
| Diagnose PR #214 failure | Root cause identified | Stable learning key is `temperature`, not `.temperature` |
| Correct failing test | Implemented | Commit `2f3c5cf395992428cba336622964c56a25825d35` |
| Verify corrected test and full CI | Complete — CI PASS | Current head `734701c...`; Native Build, Brain Tests, Brain CI, and ThreadSanitizer all succeeded; 46/46 or 45/45 tests as documented above |
| Builder self-review of correction and CI evidence | Complete | Diff confirms test-only correction; CI logs confirm the target suite passes in standard and sanitizer jobs |
| Independent reviewer / blind fresh tester | Outstanding | Must be requested/performed before PR acceptance; no independent clearance is claimed |

### 5. Boundaries and next execution gate

Day 1 builder work is complete: architecture/dependency conflict reconciled, source inventory recorded, the PR #214 test defect corrected, and the current head passed the required build/test/sanitizer workflows. This is not independent review, blind-test clearance, architecture acceptance, or proof of general intelligence. PR #214 remains draft and unmerged.

The next bounded build objective is to validate memory and world-model semantics against their claimed contracts. The source audit has identified investigation targets requiring explicit tests: memory journal/metadata recovery behavior, world-state historical ordering/checkpoint semantics, and causal-model inference from co-changing beliefs. These are not yet accepted defects. Establish invariants, write failing tests for demonstrated violations, and only then implement the smallest correction. Do not expand into unrelated layers.

No architecture is approved, no cognitive layer is marked complete, no PR is merged, and no runtime architecture is changed by this research checkpoint.


---

## Day 2 implementation checkpoint — atomic memory metadata recovery

**Scope:** one bounded persistence/recovery defect, implemented separately from the experience-to-behaviour PR in PR #222.

### Defect established by regression test

The original `Memory::load_metadata()` applied each decoded metadata record directly to live state before validating the complete sidecar. A truncated later record therefore left earlier metadata changes applied while later records retained journal-derived defaults.

- Test-first commit: `d9ae5a871c9b999bf91c95f3152cb2722636ef1d`.
- The regression wrote a valid first record and a truncated second record.
- The expected atomic-recovery assertion failed in JARVIS Brain Tests, Brain CI and ThreadSanitizer. Native compilation passed.
- The failure was observed at `memory_architecture_suite.cpp:93`: a semantic-tier record from the valid prefix had been applied despite the invalid remainder.

### Correction implemented

Current PR #222 head: `90a7528e83c6c047687db4c814a968bfbc53c534`.

`Memory::load_metadata()` now:
1. Validates the metadata header and bounded record count.
2. Requires the sidecar record count to match the journal-derived metadata set.
3. Validates each record and its sequence against the journal in order.
4. Rejects truncated, malformed, mismatched, reordered, or trailing-byte content before mutating live state.
5. Builds restored records and learned-tier counts separately, then swaps them into place only after full validation.

If validation fails, the loader retains journal-derived defaults rather than applying a valid prefix of a corrupt snapshot.

### Exact-head verification

- Native Brain Build: PASS — `47928113119`.
- JARVIS Brain Tests: PASS — `47928113084`; standard and sanitizer jobs each passed 45/45.
- Brain CI: PASS — `47928113390`; native and ASan/UBSan jobs each passed 45/45.
- Brain ThreadSanitizer: PASS — `47928113092`; 44/44 passed, with the process-isolation suite excluded by workflow configuration.
- The new memory recovery regression passes in every applicable job after reproducing the failure against the old loader.

### Status and boundaries

**Implemented and CI-verified at builder level.** PR #222 remains draft and unmerged. Independent review and blind fresh testing are not complete. This closes only the atomic metadata recovery defect; it does not certify the entire memory architecture, journal integrity, world model, or cognitive system.

The next memory audit should separately test concurrent access to public memory APIs and journal-tail recovery. Do not combine those investigations with this completed metadata correction or claim them fixed.


---

## Day 2 implementation checkpoint — memory tier read synchronization

**Scope:** separate concurrency defect in the public `Memory::tier_of()` API, tracked in PR #223.

### Defect established by ThreadSanitizer

The public `tier_of()` method read `learned_tiers_` without locking, while `promote()` mutated that unordered map under the exclusive memory mutex.

- Test-only commit: `e34f4d5e817e5e80eb6979dc113a30642427d214`.
- A concurrent reader/writer regression repeatedly called `tier_of()` while promoting the same event.
- ThreadSanitizer reported data races at `memory.cpp:254–256` (reader) and `memory.cpp:362` (writer).
- Native build and non-TSan CI passed on the test-only head; TSan provided the decisive failure evidence.

### Correction implemented

Current PR #223 head: `a46e40ba1c3a8cef39d9416cc4fc99ef902120c5`, stacked on PR #222's atomic metadata recovery head.

- Public `tier_of()` now acquires a shared lock.
- Private `tier_of_unlocked()` supports `append()`, which already holds the exclusive lock; this avoids recursive locking.
- Tier selection and persistence semantics are unchanged.

### Exact-head verification

- Native Brain Build: PASS — `47932711677`.
- JARVIS Brain Tests: PASS — `47932711648`; standard and sanitizer jobs each passed 45/45.
- Brain CI: PASS — `47932711696`; native and ASan/UBSan jobs each passed 45/45.
- Brain ThreadSanitizer: PASS — `47932711694`; 44/44 passed, with process-isolation suite excluded by workflow configuration.
- The concurrency regression passes and TSan reports no data race.

### Status and boundaries

**Implemented and CI-verified at builder level.** PR #223 remains draft and unmerged. Independent review and blind fresh testing are outstanding. This does not certify all Memory methods as thread-safe; the remaining audit must test other public reads/writes and journal-tail recovery separately.


---

## Day 2 implementation checkpoint — journal continuation after torn-tail recovery

**Scope:** strengthen the existing journal recovery contract in PR #224; test-only.

### Test coverage added

The existing failure suite already verified that a three-byte torn final record is discarded and that the valid prefix and next sequence are retained. The new regression extends this through a complete recovery cycle:

1. Record the valid journal size.
2. Append a partial final record.
3. Reopen and verify the journal is truncated to the valid prefix and next sequence is unchanged.
4. Append a new event after recovery and verify it receives sequence 2.
5. Reopen again and verify both events survive replay and next sequence is 3.

Current PR #224 head: `2a0445e3c2f4ec3c1e9dd4d0b6ebc39cf52c4c36`.

### Exact-head verification

- Native Brain Build: PASS — `47929511757`.
- JARVIS Brain Tests: PASS — `47929511827`; standard and sanitizer jobs each passed 45/45.
- Brain CI: PASS — `47929511795`; native and ASan/UBSan jobs each passed 45/45.
- Brain ThreadSanitizer: PASS — `47929511792`; 44/44 passed, with process-isolation suite excluded by workflow configuration.
- `jarvis_brain_failure_suite` passed in all applicable test jobs.

### Status and boundaries

**Existing torn-tail recovery behavior is now tested through append and a second replay.** PR #224 is test-only, draft and unmerged. This does not establish recovery from arbitrary interior corruption, disk-write failures during truncation, or power-loss durability/fsync semantics. Those remain separate persistence questions.


---

## Day 3 implementation checkpoint — world-fact temporal provenance

**Scope:** event-to-world-state provenance in both standalone `WorldState` and the real `Brain::replay()` path, tracked in PR #225.

### Defect established test-first

Two event-to-fact producers omitted `Fact::first_sequence` and `Fact::updated_sequence`:
- `WorldState::apply()` initialized only the first five aggregate fields.
- `Brain::replay()` bypasses `WorldState::apply()` and directly called `world_.observe(Fact{...})` with the same omitted fields.

As a result, real Brain observations also produced facts with zero temporal provenance.

- Test-only commit `4e327f415990ee70586098400b30218b4e264f0d` failed at `world_state_suite.cpp:15`.
- A second Brain-path regression in `cfd711b2fb7693f8038294ac3ef4f3cd3709dafe` failed at `world_self_model_phase4_suite.cpp:43`.
- Failures appeared in JARVIS Brain Tests, Brain CI and ThreadSanitizer; native compilation passed.

### Correction implemented

Current PR #225 head: `cbad0e3553a4a92ee909c3ce2cc9e2b8b414255b`.

Both `WorldState::apply()` and `Brain::replay()` now initialize first-seen and updated sequence from `event.sequence`. Repeated same-value observations preserve first sequence and advance updated sequence. Tests cover direct WorldState use, live Brain observation, and reconstruction in a fresh Brain from the journal.

### Exact-head verification

- Native Brain Build: PASS — `47931871185`.
- JARVIS Brain Tests: PASS — `47931871689`; standard and sanitizer jobs each passed 45/45.
- Brain CI: PASS — `47931871219`; native and ASan/UBSan jobs each passed 45/45.
- Brain ThreadSanitizer: PASS — `47931871270`; 44/44 passed, with process-isolation suite excluded by workflow configuration.
- `jarvis_world_state_suite` and `jarvis_world_self_model_phase4_suite` passed in every applicable test job.

### Status and boundaries

**Implemented and CI-verified at builder level.** PR #225 remains draft and unmerged. This fixes event provenance for the two audited event-to-fact paths; it does not certify the full world model, out-of-order history handling, or causal inference.


---

## World-model audit — causal inference boundary identified

A source-level audit of `CausalModel::observe_transition()` found that the current mechanism is an observational co-change heuristic, not a causal identification method.

### Direct implementation evidence

- For each belief whose value changed, the implementation creates a directed `CausalLink` to every other belief in the post-transition state, including beliefs that did not change.
- A first observed link is assigned strength `0.55` with one observation.
- `simulate()` accepts links at strength `>= 0.5`, so one co-occurrence is enough to generate a prediction.
- The algorithm can create reciprocal links for variables that change in the same observation batch.
- `Brain::replay()` invokes this transition learner on ordinary observation/learning events.
- The separate `AssociationModel` already records co-changing variables, but the causal model does not currently require intervention evidence, temporal precedence, controlled comparisons, counterfactual evaluation, confounder handling, or calibrated uncertainty.

### Engineering interpretation

The current implementation can produce a transition-conditioned prediction from observed co-occurrence. It cannot establish that one variable caused another. An unchanged post-state variable is not an observed effect, and simultaneous changes do not establish causal direction.

This is an acceptance boundary, not a code fix to improvise. Replacing or redefining the model would change the cognitive architecture and could affect PR #214's planning behavior. No runtime changes are made in this checkpoint.

### Required decision before causal-model redesign

A future causal-learning design must define:
- which evidence qualifies as intervention or causal attribution;
- how observational associations remain distinct from causal links;
- how confounders and alternative explanations are represented;
- how evidence counts, confidence calibration, contradiction and distribution shift affect predictions;
- how the system avoids promoting a single co-occurrence into a causal claim.

Until that design is reviewed and approved, describe the existing component as an observational transition heuristic. Do not claim validated causal reasoning or causal discovery.

---

## Day 3 continuation — enforce chronological WorldState event application

**Scope:** close the out-of-order event-history defect identified after the temporal-provenance correction; implemented in PR #225.

### Contract and defect

`WorldState::at(sequence)` searches snapshots in reverse arrival order and returns the latest snapshot whose sequence is not greater than the requested sequence. That lookup is correct only when event snapshots are appended in strictly increasing sequence order. Before this correction, `WorldState::apply()` accepted duplicate and older event sequences, allowing a historical lookup to return a snapshot whose state included an event that was later in the event journal.

### Correction

- `WorldState::apply()` now rejects an event when its sequence is less than or equal to the most recently applied event sequence, throwing `std::invalid_argument` before mutating the model, event history, or snapshots.
- The public header documents the monotonic sequence precondition.
- Regression coverage checks rejection of both an older event and a duplicate sequence, verifies rejected events leave facts/history/snapshots unchanged, then verifies a subsequent valid event still advances history and historical lookup correctly.
- The implementation intentionally rejects out-of-order delivery rather than attempting to reorder/rebuild state. Journal replay is sequence-ordered; callers that receive events out of order must reorder them before applying. No implicit buffering or conflict-resolution policy was introduced.

### Evidence and status

- Regression-test commit: `28dbd0529d7aa4b115dfaf8c9cff5ab94af908f0`.
- Production guard commit: `dabbe8a8baac7ec2950db01002a8c354ccc05a84`.
- API contract documentation commit: `88c1b7cdc790264659e3e6fb94c89da2e744c711`.
- Final PR #225 code/test head: `a9e51a7ba95994bb9d5c8c53c3aac593a361adc9`.
- Exact-head verification passed after two test-only corrections: Native Brain Build run `47935516472`; Brain CI run `47935516435`; JARVIS Brain Tests run `47935516469` (45/45 standard and sanitizer); ThreadSanitizer run `47935516530` (44/44; process-isolation suite excluded by workflow configuration).
- The test now checks historical sequence metadata using a repeated same-value event; it deliberately does not assume an equal-confidence conflicting fact wins.

### Remaining boundaries

This guard validates event sequence order, not timestamp monotonicity, event authenticity, duplicate delivery idempotency, or consistency between direct `observe()/relate()` mutations and event-sourced history. Those require separate contracts and must not be inferred from this fix. PR #225 remains draft and unmerged; independent review, blind fresh testing and Director acceptance remain outstanding.

### Follow-up CI correction

The first ordering-test revision exposed two test-authoring defects, not production defects:
- The test compared the `Scalar` variant directly with a `double`; corrected to use `std::get<double>()`.
- A subsequent assertion expected a changed value to win a confidence tie. The existing `WorldModel::observe()` contract instead marks equal-confidence conflicting values disputed and retains the current value. The chronology regression now uses a repeated same-value event and asserts the historical `updated_sequence` remains 2 at sequence 2 and advances to 3 at sequence 3. It no longer assumes or changes conflict-resolution policy.

Latest regression correction commit: `a9e51a7ba95994bb9d5c8c53c3aac593a361adc9`. Exact-head CI passed: Native Brain Build run `47935516472`; Brain CI run `47935516435`; JARVIS Brain Tests run `47935516469` (45/45 standard and sanitizer); ThreadSanitizer run `47935516530` (44/44, with the process-isolation suite excluded by workflow configuration).

---

## Attention subsystem audit — scoring exists; Brain-level feedback learning is not connected

**Scope:** source and test audit only. No runtime or API changes.

### Implemented behavior found

- `AttentionModel::score()` combines bounded novelty, uncertainty and urgency features using the configured policy weights.
- Urgency accepts numeric/bool event attributes and is clamped to [0, 1].
- `AttentionModel::reinforce()` and `suppress()` adjust the three weights.
- `AttentionState` separately aggregates per-key salience/priority and can rank contexts.
- The standalone `attention_architecture_suite` tests feature-driven salience, direct policy adjustment and basic context ranking.

### Integration gap

The inspected `Brain` owns a private `AttentionModel`, but the only call found in `Brain::replay()` is `attention_model_.score(...)` for observation events. No Brain-level call path invokes `reinforce()` or `suppress()`; the public Brain header exposes the current `AttentionSignal` but no feedback operation. The separate `AttentionState` class is not owned or updated by Brain. The standalone `AttentionModel::focus()` also assigns novelty=1.0 to every candidate event, so it cannot rank candidates by their actual historical novelty.

Consequently, the repository demonstrates feature-based attention scoring and stand-alone weight adjustment, but not durable, experience-driven attention-policy learning inside the Brain. The existing standalone test does not prove end-to-end feedback integration.

### Boundary and next requirement

Do not invent a reward mapping or mutate the architecture in this audit. A Brain-level attention-learning contract must first specify:
- which outcomes provide valid attention feedback and who is authorised to provide it;
- whether feedback reinforces or suppresses novelty, uncertainty and urgency separately;
- how policy changes are journaled, replayed and validated after restart;
- bounds, finite-value handling and protection against unbounded weight growth;
- how actual novelty and recency enter candidate focus ranking.

Until that contract is reviewed and implemented with replay/restart tests, describe attention as **feature-driven scoring with stand-alone adaptive primitives**, not as a completed Brain-level attention-learning loop.

---

## Attention numeric-integrity correction — implemented and exact-head CI verified

**PR #227:** [Guard attention policy against non-finite inputs](https://github.com/methaneex-oss/MethaneX/pull/227)

A test-first regression showed that NaN in novelty, belief confidence or urgency could propagate into `AttentionSignal::salience`; NaN feedback could also poison adaptive policy weights. Public `AttentionState` ingestion and feedback accepted non-finite salience/urgency/reward/penalty values as well.

The correction:
- Sanitizes `AttentionModel` constructor and `set_policy()` weights to finite, non-negative values.
- Bounds scoring features; treats invalid novelty/urgency as neutral zero and invalid belief confidence as neutral zero uncertainty.
- Scales weights before normalization to prevent overflow from extreme finite weights.
- Ignores non-finite reinforcement/suppression inputs and uses saturating finite weight addition.
- Rejects non-finite `AttentionState` salience/urgency ingestion and ignores non-finite state feedback.
- Adds regressions for NaN, infinity, negative policy values, invalid feedback, and extreme finite policy weights.

The initial test-only commit `a24749747812f51de0ec8638e2d442a2a2455999` failed at the new salience-finiteness assertion, reproducing the defect. Final code/test head: `2cd4c88a6973fe2e9ecf17fb2ae698675c219968`.

Exact-head CI:
- Native Brain Build PASS — `47938031693`.
- Brain CI PASS — `47938031604`, native and ASan/UBSan jobs.
- JARVIS Brain Tests PASS — `47938031764`, 45/45 standard and sanitizer.
- ThreadSanitizer PASS — `47938031683`, 44/44; the process-isolation integration test is excluded only from TSan because it fails in that runner, and remains covered by Native and ASan/UBSan suites.

This closes numeric input integrity for the existing attention scoring and state primitives. It does **not** connect attention feedback to the Brain, establish reward attribution or persistence, or correct the existing `focus()` novelty heuristic. Those remain open design/integration work; no architecture approval is implied. PR #227 remains draft and unmerged.

---

## CognitiveRuntime shutdown semantics — implemented and exact-head CI verified

**PR #228:** [Honor CognitiveRuntime discard-on-stop mode](https://github.com/methaneex-oss/MethaneX/pull/228)

Source audit found that `CognitiveRuntimeConfig::drain_on_stop` was not honored: `worker_loop()` continued processing until the input queue became empty, and only then cleared the queue. Consequently, `drain_on_stop=false` behaved like `true` and could make shutdown wait for the entire backlog.

Correction at exact head `cd57e0c827a9f23cc30bf2b9861e1f4d6b331525`:
- `stop()` now marks the runtime stopping and, when drain is disabled, counts and clears queued inputs while holding the runtime mutex before notifying/joining the worker.
- An item already removed from the queue is allowed to finish; pending queued work is discarded without unsafe in-flight cancellation.
- `CognitiveRuntimeMetrics::dropped_inputs` exposes discard accounting. After shutdown, accepted inputs reconcile as processed + dropped.
- Regression coverage verifies both `drain_on_stop=false` (backlog discarded, no pending inputs) and `true` (all accepted inputs processed, none dropped).

Exact-head CI:
- Native Brain Build PASS — `47939181551`.
- Brain CI PASS — `47939181547`, native and ASan/UBSan.
- JARVIS Brain Tests PASS — `47939181541`, 45/45 standard and sanitizer; `jarvis_cognitive_workspace_runtime_suite` passed.
- ThreadSanitizer PASS — `47939181697`, 44/44; `jarvis_process_isolation_suite` excluded only from TSan and retained in Native/ASan/UBSan coverage.

PR #228 remains draft and unmerged. This closes the configured runtime shutdown behavior; it does not establish full runtime reliability, multi-worker execution, or persistence of queued-but-discarded inputs.

---

## Cognitive trigger weight normalization — implemented and exact-head CI verified

**PR #229:** [Prevent overflow in cognitive trigger priority](https://github.com/methaneex-oss/MethaneX/pull/229)

A test-first regression demonstrated that three finite weights at `std::numeric_limits<double>::max()` overflowed both the total-weight denominator and weighted numerator, collapsing a valid all-signals-high priority to zero. The implementation scales each sanitized non-negative weight by the maximum weight before computing the denominator and weighted sum. It preserves relative weights, zero-weight behavior, thresholds and OR-trigger semantics.

Test-first commit: `3a1219ab5de1a2ac1a1634f4890b88c4e2c84746`. Final code/test head: `b8c3093002d1df4d2bc576f0b103f9ce385a16d9`.

Exact-head CI: Native Brain Build PASS (`47939822985`); Brain CI PASS (`47939822892`, native and ASan/UBSan); JARVIS Brain Tests PASS (`47939823026`, 45/45 standard and sanitizer); ThreadSanitizer PASS (`47939822743`, 44/44 with process-isolation integration excluded only from TSan and retained in Native/ASan coverage). PR #229 remains draft/unmerged.

---

## Reasoning causal-input numeric validation — implemented and exact-head CI verified

**PR #230:** [Reject non-finite causal evidence in reasoning](https://github.com/methaneex-oss/MethaneX/pull/230)

Source audit found that `std::stod()` accepts NaN/infinity tokens and the reasoning parser could turn them into non-finite `Scalar` effects. `ReasoningEngine::infer()` also accepted NaN/infinite causal-link strength because `NaN <= 0.0` is false; this could create conclusions with non-finite confidence. Numeric parse overflow could also fall back to a string token.

The correction rejects non-finite parsed numeric tokens, rejects numeric parse overflow, and skips non-finite/non-positive causal-link strengths before inference. Tests cover NaN/infinite strengths and NaN/infinite/overflowing encoded effect values. This is input validation only; it does not make the existing observational causal heuristic into causal discovery.

Test-first commit: `8e325857deed8608b2c180923d27a6643c9f51d6`. Final code/test head: `a677783e2d2dfc4ee2f5f1c4a160f23e5498f39f`.

Exact-head CI: Native Brain Build PASS (`47940399055`); Brain CI PASS (`47940399297`, native and ASan/UBSan); JARVIS Brain Tests PASS (`47940398554`, 45/45 standard and sanitizer); ThreadSanitizer PASS (`47940398648`, 44/44 with process-isolation integration excluded only from TSan and retained in Native/ASan coverage). PR #230 remains draft/unmerged.

---

## Reasoning ambiguity handling — implemented and exact-head CI verified

**PR #232:** [Suppress ambiguous conflicting reasoning effects](https://github.com/methaneex-oss/MethaneX/pull/232), stacked on PR #230.

Source audit found that multiple simultaneously applicable causal links could predict different values for the same effect key. The old inference loop appended both candidates to a frontier, then `known.emplace()` silently retained whichever link appeared first. Reversing link order could therefore change the inferred value.

The correction groups candidates by effect key for each inference step. Conflicting values for the same key are withheld for that step. When links agree, one conclusion is retained with the strongest single link confidence and maximum observation count; evidence is not summed. The loop now stops if a step adds no conclusions. Tests cover conflicting-link order reversal and agreeing-link confidence order independence.

Exact-head CI passed on `a82f318d3a4bcdb48cc24d2ead355362345347f7`: Native Brain Build (`47941438099`); Brain CI (`47941437553`, native and ASan/UBSan); JARVIS Brain Tests (`47941437596`, 45/45 standard and sanitizer); ThreadSanitizer (`47941438129`, 44/44, process-isolation integration excluded only from TSan and retained in Native/ASan coverage). PR #232 remains draft/unmerged and depends on PR #230.

This handles conflicts only among simultaneously applicable candidates in the same inference step. It is not a general contradiction model, causal arbitration framework, or validated causal-discovery system.

---

## WorldState direct-observation temporal provenance — implemented; CI pending

**PR #225** — continued on `execution/jarvis-world-fact-sequence-provenance-20261207`.

A second temporal-provenance defect was found in the same WorldState path. `Brain::replay()` correctly supplies each event's sequence to `WorldState::observe(Fact)`, but `WorldState::observe()` previously checkpointed using only `history_.back().sequence` (or zero when no `WorldState::apply()` event existed). Thus replayed facts could have valid `first_sequence/updated_sequence` metadata while their snapshots were indexed at sequence zero. `at(sequence)` could then return a later replayed state for an earlier requested sequence.

Correction:
- `WorldState::observe()` now indexes the checkpoint by `Fact::updated_sequence` when nonzero, falling back to the applied-event sequence for legacy facts without provenance.
- `WorldState::relate()` now applies the corresponding rule using `Relation::updated_sequence`.
- Regression tests create direct observations at sequences 1 and 2 and verify `at(1)` returns the first value/provenance while `at(2)` returns the second.
- The existing event-application monotonicity guard and its duplicate/older sequence tests remain intact.

Commits: source `b9617c3df2a81b95814334e0b754cf675da46040`; regression `10318d793729cb56a421005afa6418774c7ade8c`. Current PR #225 head: `10318d793729cb56a421005afa6418774c7ade8c`.

Exact-head CI was triggered: Native Brain Build run `48029674007`; JARVIS Brain Tests `48029674064`; Brain CI `48029674073`; Brain ThreadSanitizer `48029673999`. All four were in progress at the time of this entry. No pass is claimed until all exact-head results are inspected.

This is a bounded WorldState history-indexing correction. It does not establish complete event sourcing, timestamp monotonicity, event authenticity, duplicate-delivery idempotency, or causal learning.

---

## 8 December 2026 research update — human memory, control and continual learning

This update supplements (and does not silently replace) the 7 December research baseline.

### Human-brain findings relevant to engineering

1. **Hippocampal prediction is not a single scalar confidence update.** A 2026 review of human hippocampal subregions discusses complementary candidate functions: CA3 pattern completion and memory-based prediction, CA1 responses to learned predictions and prediction violations, and dentate-gyrus pattern separation for distinguishing similar experiences. The review also notes that goal relevance changes prediction-match/error responses and that prediction errors can lead to either integration or separation. Engineering implication: JARVIS should not blindly overwrite a memory after every mismatch. It needs a context-sensitive decision between updating an existing representation and keeping a distinct competing episode/hypothesis. Source: https://pubmed.ncbi.nlm.nih.gov/42421586/

2. **Memory is distributed and transforms over time.** A 2026 review of hippocampal–cortical circuits describes interactions among hippocampus, entorhinal cortex and neocortex supporting episodic memory, spatial learning and transformation of experience into abstract concepts. A 2025 review of engrams examines encoding, consolidation, retrieval and forgetting across hippocampus, retrosplenial cortex, medial prefrontal cortex and anterior thalamic nuclei. Engineering implication: separate raw episode retention from abstraction/consolidation; preserve provenance links from semantic summaries back to episodes. Sources: https://journals.sagepub.com/doi/10.1177/10738584261469147 and https://onlinelibrary.wiley.com/doi/full/10.1002/hipo.70032

3. **Replay is a plausible offline-learning mechanism, not merely a storage operation.** A 2025 Annual Review describes human replay and sharp-wave ripples as mechanisms associated with prioritising experiences, offline learning, hypothetical solution generation and factorising structural representations for generalisation. Engineering implication: JARVIS can implement an explicit, bounded replay/consolidation job over recorded episodes, but must evaluate whether it improves held-out future decisions; it must not claim biological equivalence. Source: https://www.annualreviews.org/content/journals/10.1146/annurev-neuro-112723-024516

4. **Executive control includes suppressing thought/retrieval, not only selecting actions.** A 2025 Nature Reviews Neuroscience review discusses inhibitory control and the right lateral prefrontal cortex, with special attention to stopping memory retrieval. Engineering implication: attention and cognitive control should include suppression/deprioritisation of irrelevant or unsafe recalled content, not simply ranking candidate memories. Source: https://www.nature.com/articles/s41583-025-00929-y

5. **Goal context must persist while remaining switchable.** A 2026 human intracranial study reports different temporal coding properties in hippocampus and medial frontal cortex during minute-scale task context: the hippocampus showed temporally dynamic context coding, while medial frontal cortex showed slower decorrelation supporting cross-time generalisation; inferred latent context changed the coding pattern. Engineering implication: distinguish short-lived episode context from longer-lived task/goal context, and test both context maintenance and context switching. Source: https://www.nature.com/articles/s41562-026-02537-x

6. **Working-memory capacity should not be equated with cognitive control.** Recent review evidence argues that attention control—goal maintenance, interference management and inhibition—may explain substantial portions of performance often attributed to storage capacity, with effects varying by task. Engineering implication: evaluate goal maintenance, interference resistance and retrieval inhibition separately from the number of facts held in a buffer. Source: https://pubmed.ncbi.nlm.nih.gov/41745208/

### AI continual-learning findings

A 2026 systematic review covering 189 peer-reviewed papers (2010–2025) emphasises catastrophic forgetting, stability–plasticity trade-offs and structural/functional causes of forgetting. A 2026 TPAMI roadmap for lifelong learning in LLM-based agents organises the problem around perception, memory and action, and highlights long-term adaptation and evaluation. Engineering implication: JARVIS must measure both positive transfer and regressions on prior tasks; a new memory or adaptation metric increasing is not sufficient evidence of learning. Every learning change should be tested against a retained regression suite and a held-out transfer set.

Sources:
- https://www.sciencedirect.com/science/article/pii/S0893608025011074
- https://pubmed.ncbi.nlm.nih.gov/41489969/

### Engineering consequences for the Brain

The immediate implementation priorities remain:
- context-indexed episodic memory with traceable semantic abstraction;
- explicit contradiction handling that can preserve alternatives instead of forced overwrite;
- prediction-error processing that distinguishes novelty, noise, context shift and genuine model failure;
- bounded replay/consolidation with pre/post evaluation;
- separate measures for goal maintenance, interference control, inhibition and working-memory load;
- continual-learning regression and transfer benchmarks.

These are engineering hypotheses derived from neuroscience and AI research, not claims that software modules should mimic specific neural circuits one-to-one. The research does not establish that a single brain-inspired architecture is optimal, nor does it imply machine consciousness.

### CI-driven correction to the direct-observation regression

The first test revision incorrectly expected an equal-confidence conflicting value to replace the current fact. Exact-head CI caught this in both Native Brain Build and ThreadSanitizer test execution: `jarvis_world_state_suite` failed at the assertion for the sequence-2 value. The production checkpoint change compiled successfully; the failing assertion conflicted with the established `WorldModel::observe()` rule that equal-confidence conflicts remain disputed and do not replace the current value.

The test now gives the sequence-2 conflicting fact higher confidence (0.9 versus 0.8), which exercises the existing replacement rule without changing it. It asserts the sequence-1 snapshot retains value 20/provenance 1 and the sequence-2 snapshot contains value 21/provenance 2.

Correction commit: `ce16b3c51f3c2be1b820990f63c11ac970d195db`. CI for this corrected head has not yet returned a workflow run at the time of writing. The prior exact-head test failure remains recorded; no pass is claimed.

### Final exact-head CI evidence — direct-observation chronology fix

Corrected head: `ce16b3c51f3c2be1b820990f63c11ac970d195db`.

All configured workflows passed on this exact head:
- Native Brain Build: PASS — `48029946895`.
- Brain CI: PASS — `48029946919`; native and ASan/UBSan jobs passed.
- JARVIS Brain Tests: PASS — `48029946947`; 45/45 standard and 45/45 ASan/UBSan tests passed.
- Brain ThreadSanitizer: PASS — `48029947020`; 44/44 passed (process-isolation suite is excluded from TSan by workflow configuration).

The previous test failure was fixed by aligning the regression with the established confidence-based conflict policy; production code was not changed to accommodate the mistaken assertion. PR #225 remains draft/unmerged, and independent review, blind fresh testing and Director acceptance remain outstanding.

### Final PR #225 state — exact head verified

PR #225 head is now `75eda7482321f3663ccdd01fec7219acc8f5e756`. Final self-review removed a duplicate assertion only; no production behavior changed after the preceding exact-head CI pass. The final head has its own full workflow evidence:
- Native Brain Build PASS: `48030336565`; 45/45 tests.
- Brain CI PASS: `48030336572`; native 45/45 and ASan/UBSan 45/45.
- JARVIS Brain Tests PASS: `48030336554`; standard 45/45 and sanitizer 45/45.
- Brain ThreadSanitizer PASS: `48030336647`; 44/44 (process-isolation suite excluded by workflow configuration).

Independent Reviewer request is issue #233; Blind Fresh Tester request is issue #234. Both target the exact head above. PR #225 remains draft and unmerged. Passing CI is builder verification, not independent clearance or Director acceptance.
