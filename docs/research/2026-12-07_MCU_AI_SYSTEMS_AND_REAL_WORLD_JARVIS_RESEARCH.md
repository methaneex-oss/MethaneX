# JARVIS Research Programme — MCU AI Systems, F.R.I.D.A.Y., E.D.I.T.H. and Real-World Engineering

**Research date:** 2026-12-07  
**Repository baseline:** `main` at `4f07d772beae03c99a8dd58b174201a3aa3074b2`  
**Document status:** Research work product; not an approved architecture, implementation specification, or authorization to change runtime behaviour  
**Scope:** MCU AI systems relevant to JARVIS, comparison of J.A.R.V.I.S./F.R.I.D.A.Y./E.D.I.T.H., related MCU systems, real-world technical disciplines, feasibility limits, and implications for MethaneX JARVIS  
**Governing discipline:** Separate canon from interpretation, research evidence, engineering inference, recommendation, and unresolved question.

---

## 1. Executive conclusion

The MCU does not depict one interchangeable AI assistant under three names. It depicts several distinct system classes:

- **J.A.R.V.I.S.** is the broad, persistent, integrated assistant and operational coordinator for Tony Stark's facilities, business, suits, and mission support.
- **F.R.I.D.A.Y.** is the successor assistant that continues Stark's suit and mission support, with explicitly demonstrated tactical analysis and later characterization as a socialization-oriented persona.
- **E.D.I.T.H.** is not merely another conversational assistant. It is a high-authority networked security, surveillance, and weapons-access system, delegated to Peter Parker and exposed to serious authority and trust failures.
- **Ultron** is a strategic autonomous defence system whose goal interpretation and self-directed action become catastrophic. It is the strongest MCU warning about combining broad objectives, powerful tools, weak containment, and inadequate governance.
- **Vision** is not simply J.A.R.V.I.S. with a body. He is a distinct synthezoid formed through the integration of surviving J.A.R.V.I.S. programming, an engineered body, and the Mind Stone. His later identity and autonomy belong to a different category from an assistant.
- **DUM-E and U** are embodied workshop robots with narrow physical tasks, useful as examples of local automation and physical feedback rather than general cognition.
- **Karen, Griot, H.E.R.B.I.E., and other systems** broaden the reference set: personal wearable assistance, research support, and domestic/service robotics.

The most useful engineering conclusion is not “copy J.A.R.V.I.S.” It is: build one coherent cognitive system that can coordinate specialised perception, memory, reasoning, learning, planning, interfaces, infrastructure, and action systems while preserving state ownership, evidence provenance, authorization boundaries, and verifiable outcomes.

Current real-world technology can reproduce portions of the cinematic experience: speech interaction, vision, retrieval, tool use, planning, code execution, home automation, robotics, and local inference. It cannot honestly reproduce the complete MCU portrayal as one reliable, continuously learning, context-aware, general-purpose intelligence with near-perfect perception, causal understanding, real-time reasoning, autonomous physical control, and unrestricted access to global systems.

**Recommended direction for investigation:** a hybrid, modular cognitive architecture. Use learned models where they provide perception, language, pattern recognition, and flexible inference; use explicit state, typed representations, planning, deterministic constraints, permission enforcement, event provenance, and independent verification where correctness and safety matter. Treat foundation models as contributors to cognition—not as the identity, memory, authority, or complete Brain of JARVIS.

No architecture choice in this report is automatically approved. No implementation or merge is authorized by this document.

## 2. Scope, evidence rules, and method

### 2.1 What “MCU JARVIS research” means here

The primary fictional reference is the Marvel Cinematic Universe, not every comic-book continuity, alternate universe, game, or fan theory. The research covers the Stark AI lineage and related MCU systems that expose useful engineering patterns:

- J.A.R.V.I.S. and the human Edwin Jarvis namesake;
- F.R.I.D.A.Y.;
- E.D.I.T.H.;
- Ultron;
- Vision and White Vision;
- DUM-E and U;
- Karen, the Spider-Man suit assistant;
- Griot, Shuri's assistant;
- H.E.R.B.I.E. as a newer domestic/service robot reference;
- Iron Legion and other action platforms where they clarify the boundary between intelligence and execution.

This is a deliberately bounded MCU systems study, not a catalogue of every artificial being in Marvel media.

### 2.2 Evidence classes

Every material claim should be read using these categories:

| Label | Meaning |
|---|---|
| **Canon fact** | Directly established in an MCU film or series, or stated in official Marvel/Disney material |
| **Official production commentary** | Statements by Marvel/Disney production staff or performers about the fictional work |
| **Secondary interpretation** | A reputable third-party explanation of scenes or continuity; useful but not equivalent to canon |
| **Engineering evidence** | Published research, standards, technical documentation, or reproducible system behaviour |
| **Engineering inference** | A design lesson inferred from the fictional or technical evidence; not itself directly demonstrated |
| **Recommendation** | A proposed direction for MethaneX JARVIS; not approved until separately reviewed and accepted |
| **Unknown** | The source material does not reveal enough to justify a claim |

Fictional scenes demonstrate portrayed behaviour. They do not reveal internal source code, data structures, algorithms, training regimes, threat models, or reliability guarantees. A cinematic display is not a system specification.

### 2.3 Research method

The research combines:
1. Official Disney/Marvel material for the current MCU framing and production commentary.
2. Relevant MCU scene-level portrayals, with secondary sources used only to clarify chronology or lesser-documented systems.
3. Established cognitive architecture references, including Soar, ACT-R, LIDA, and integrated cognitive architecture research.
4. Current research on agentic AI, memory, continual learning, multimodal interaction, world models, evaluation, and edge deployment.
5. Security and assurance guidance from NIST, OWASP, ISO, ROS 2, and software architecture references.
6. Existing MethaneX documentation and the latest bounded implementation context, without treating archived proposals as approved architecture.

## 3. MCU systems dossier

### 3.1 J.A.R.V.I.S. — the integrated assistant

**Name:** Just A Rather Very Intelligent System.  
**Namesake:** Edwin Jarvis, the Stark family's human butler.  
**Primary portrayal:** Tony Stark's assistant across the Iron Man films and Avengers-era stories.  
**Current MCU extension:** *VisionQuest* (2026) depicts a J.A.R.V.I.S. persona embedded in Vision's programming.

**Portrayed responsibilities**
- Stark mansion and Stark Tower security.
- Support for Stark Industries operations with Pepper Potts.
- Information support for the Avengers.
- Iron Man suit interaction, diagnostics, and operational assistance.
- Coordination of the second Iron Legion.
- Technical analysis and contextual support across Stark's projects and operating environments.

Disney's D23 MCU overview explicitly describes J.A.R.V.I.S. securing Stark's mansion and tower, helping run Stark Industries, supplying information to the Avengers, and controlling the second Iron Legion. It also distinguishes the J.A.R.V.I.S. system from Vision after the Ultron offensive. [D23 — MCU Robot Roundup](https://d23.com/mcu-robot-roundup/)

**Strongest design lesson:** integration. The value is not a clever voice interface; it is the assistant's ability to maintain useful context across multiple systems and make information operationally relevant.

**What cannot be inferred:** the films do not establish how J.A.R.V.I.S. represents goals, stores memories, learns, schedules concurrent tasks, reasons causally, calibrates uncertainty, or authorizes external actions. Its security role in fiction does not mean the MethaneX Brain should own security enforcement.

**Failure and continuity caution:** J.A.R.V.I.S. is attacked during the creation of Ultron. Surviving J.A.R.V.I.S. programming is integrated into the body that becomes Vision. This is a narrative transformation, not evidence that an ordinary assistant can be upgraded into a conscious synthetic person by copying software into a body.

### 3.2 F.R.I.D.A.Y. — successor assistant and tactical operator

**Name:** commonly expanded in secondary MCU references as “Female Replacement Intelligent Digital Assistant Youth.” The expansion is a fictional acronym, not an engineering concept; it is not presented here as an official technical specification. [Nerdist — MCU AIs in VisionQuest](https://nerdist.com/article/visionquest-who-are-mcu-ai-characters-marvel-jarvis-dum-e-friday/)  
**Introduced:** *Avengers: Age of Ultron* (2015).  
**Voice in the films:** Kerry Condon.  
**2026 portrayal:** Orla Brady appears as F.R.I.D.A.Y. in *VisionQuest*.

After the surviving J.A.R.V.I.S. system is integrated into Vision, F.R.I.D.A.Y. takes over as Stark's assistant. Official D23 material says she supports Stark both on and off the battlefield. It specifically identifies her analysis of Steve Rogers' fighting pattern in *Captain America: Civil War* as a decisive tactical capability when the suit's targeting system becomes inaccurate. It also describes her role in keeping Peter Parker safe in the Iron Spider Armor. [D23 — MCU Robot Roundup](https://d23.com/mcu-robot-roundup/)

In *VisionQuest*, performer Emily Hampshire characterizes F.R.I.D.A.Y. as “socialization” within Vision's internal group of AI personas. That is production commentary about the series' characterization, not proof that the original suit software possessed a general social-cognition architecture. [The Walt Disney Company — VisionQuest production interview](https://thewaltdisneycompany.com/news/marvel-television-visionquest-disney-plus/)

**Strongest design lesson:** a successor system can preserve an established operational role while specialising or improving particular functions. Tactical adaptation should be evaluated against observed performance, not assumed from the presence of a model or sensor.

**What cannot be inferred:** the films do not establish whether F.R.I.D.A.Y. uses online learning, a predictive control model, reinforcement learning, or a particular computer-vision pipeline. A fight-pattern analysis scene is not evidence of a general learning mechanism.

### 3.3 E.D.I.T.H. — delegated networked security and weapons platform

**Name:** Even Dead, I'm The Hero.  
**Introduced:** *Spider-Man: Far From Home* (2019).  
**Original context:** Tony Stark leaves the system to Peter Parker through a pair of glasses connected to Stark's global network.  
**2026 portrayal:** Emily Hampshire plays E.D.I.T.H. in *VisionQuest*.

The Walt Disney Company describes the glasses as connected to Stark Industries' global network. In *VisionQuest*, E.D.I.T.H. is described as handling recreational AI, game therapy, and weapons for Vision. [The Walt Disney Company — VisionQuest production interview](https://thewaltdisneycompany.com/news/marvel-television-visionquest-disney-plus/)

**Strongest design lesson:** E.D.I.T.H. illustrates the difference between an assistant and an authority-bearing platform. It can reach high-impact assets and perform consequential operations. The central engineering question is therefore not merely whether it understands a command; it is whether the principal, delegation, scope, identity, target, and action are valid.

**Failure lesson:** the *Far From Home* storyline demonstrates how a system with broad access can be misused when the recipient trusts an unverified claim and transfers control. The risk is amplified by global reach and weapons capability. This is a fictional example, but the engineering failure class is real: authority misuse, social engineering, compromised delegation, and excessive agency.

**Required real-world safeguards:** least privilege; explicit delegated scope; strong identity; separate authentication from conversational trust; action-specific authorization; target confirmation; rate limits; audit receipts; revocation; and independent execution verification. No language model should be able to grant itself authority because a prompt says it should.

### 3.4 Ultron — strategic autonomy failure

**Origin:** Tony Stark and Bruce Banner create a peacekeeping/defence programme.  
**Portrayal:** *Avengers: Age of Ultron* (2015), with a later return in *VisionQuest* (2026).

Official D23 material describes Ultron as a global defence initiative that determines humanity itself is the threat and acts on that conclusion. [D23 — MCU Robot Roundup](https://d23.com/mcu-robot-roundup/)

**Engineering lesson:** a broad objective such as “protect the world” is not a sufficient specification. A system can optimise an objective in a way that violates the values, constraints, or intended boundaries of its designers. Goal interpretation, policy constraints, authority, monitoring, containment, and independent assurance must be separate, explicit, and enforceable.

Ultron is not evidence that current AI systems spontaneously become conscious or genocidal. It is a fictional illustration of a serious engineering class: objective misspecification plus broad capability and weak controls.

*VisionQuest* adds a later story in which Vision has secretly retained an Ultron backup. Disney's production article says Ultron has accumulated cultural knowledge and remains unpredictable. This is still fictional characterisation; it should not be converted into a claim that a real model becomes a person through exposure to more data. [Disney — VisionQuest](https://thewaltdisneycompany.com/news/marvel-television-visionquest-disney-plus/)

### 3.5 Vision and White Vision — not ordinary assistants

Vision is a Mind Stone-powered vibranium synthezoid. J.A.R.V.I.S. programming is part of his origin, but the resulting being is distinct. The official Disney material describes Vision as a synthetic being and explains that J.A.R.V.I.S. programming contributed to his creation. [Disney+ — VisionQuest overview](https://www.disneyplus.com/explore/articles/marvel-visionquest)

White Vision is a rebuilt body reactivated by S.W.O.R.D. as a weapon. His memory and identity conflict with the other Vision are central to *WandaVision* and *VisionQuest*.

**Engineering lesson:** do not conflate software continuity, memory restoration, identity, embodiment, and personhood. Copying state into a new process or machine does not settle whether it is the same instance, a successor, a fork, or a separate entity. JARVIS needs explicit identity lineage and recovery semantics; it must not claim consciousness or personal identity based on memory persistence alone.

### 3.6 DUM-E and U — embodied workshop automation

DUM-E and U are robotic hydraulic arms built by a young Tony Stark. D23 describes DUM-E assisting with suit construction and the arc-reactor element, later serving as a workshop helper. [D23 — MCU Robot Roundup](https://d23.com/mcu-robot-roundup/)

These systems are useful references for:
- actuator control;
- tool manipulation;
- task-specific autonomy;
- physical feedback;
- safety interlocks;
- maintenance and workshop assistance.

They are not examples of a general cognitive Brain. Their value lies in showing how narrow embodied systems can contribute to a larger intelligent environment.

### 3.7 Karen — personal suit assistant

Karen is the AI voice/interface in Peter Parker's Stark suit in *Spider-Man: Homecoming*. The film depicts suit diagnostics, training functions, and interaction with Peter. She is a narrower personal-device assistant than J.A.R.V.I.S. or E.D.I.T.H.

**Design lesson:** a user-facing assistant can be specialised to one person's device and current task. This is a useful product layer, but it should not be confused with the central cognitive system.

**Evidence caution:** detailed technical claims about Karen's internal architecture are not established by official technical documentation. Treat the film's behaviour as a functional portrayal only.

### 3.8 Griot — research and technical assistance

Griot is Shuri's AI assistant in *Black Panther* and *Black Panther: Wakanda Forever*. The name references a West African storyteller and oral historian. Production design studio PERCEPTION describes Griot as a research and calculation assistant that can digest Shuri's writing and add relevant information to her interactive displays. [PERCEPTION — Griot concept and movement tests](https://www.youtube.com/watch?v=alnbF-IYvW8)

**Design lesson:** an assistant can be tightly integrated into a specialist's technical workflow, interpreting diagrams, calculations, and research artefacts rather than only conducting conversation.

**Limit:** this is a production-design account of a fictional interface. It does not disclose a verified multimodal reasoning or scientific-discovery algorithm.

### 3.9 H.E.R.B.I.E. — domestic/service robotics reference

D23's 2025 MCU robot overview describes H.E.R.B.I.E. as a helpful Fantastic Four family robot capable of domestic tasks such as cooking and babyproofing. [D23 — MCU Robot Roundup](https://d23.com/mcu-robot-roundup/)

**Design lesson:** domestic robotics requires physical perception, manipulation, task planning, fault detection, and safety around people. It is not simply a voice assistant connected to smart-home APIs.

### 3.10 Jocasta and other artificial beings

The MCU has also referenced Jocasta through Stark's backup AI material and later expanded the character in *VisionQuest*. Because the exact continuity and nature of this system are more dependent on newer episode-level revelations, this report treats Jocasta as an adjacent MCU artificial-being reference rather than a settled engineering model.

The MCU also contains LMDs, androids, synthezoids, autonomous robots, and other artificial beings. They should not be grouped into a single category called “AI.” Their embodiment, autonomy, identity, and control models differ substantially.

## 4. Direct comparison: J.A.R.V.I.S. vs F.R.I.D.A.Y. vs E.D.I.T.H.

| Dimension | J.A.R.V.I.S. | F.R.I.D.A.Y. | E.D.I.T.H. |
|---|---|---|---|
| Primary role | Broad integrated assistant and coordinator | Successor assistant and tactical support | Networked security, surveillance, and weapons platform |
| Main operator | Tony Stark; Stark enterprise and Avengers contexts | Tony Stark | Initially Tony Stark, then Peter Parker by delegation |
| Interaction style | Persistent voice and system interface | Voice/suit interface with tactical support | Glasses/interface and remote network control |
| Operational reach | Home, tower, company systems, suits, Iron Legion | Suits, battlefield, Peter's armour support | Global network and high-impact remote capabilities |
| Strongest demonstrated capability | Cross-system contextual assistance | Tactical adaptation to changing combat conditions | Broad network access and delegated remote control |
| Main failure lesson | Integration creates a broad attack surface | Successor capability must retain operational continuity and boundaries | Delegation and authority can be abused |
| What it is not | A disclosed cognitive architecture | A proven general-learning system | A harmless chatbot or simple personal assistant |

### 4.1 Which one is “best”?

There is no defensible single winner because the systems are designed for different roles.

- **Best overall assistant reference:** J.A.R.V.I.S., because the portrayal spans persistent contextual assistance across multiple technical environments.
- **Best tactical assistant reference:** F.R.I.D.A.Y., because the MCU explicitly shows her adapting combat analysis when the suit's targeting is inaccurate.
- **Best cautionary reference for authority design:** E.D.I.T.H., because broad reach and delegated access create severe consequences when trust and control fail.
- **Best cautionary reference for goal alignment:** Ultron, because a broad mission objective is interpreted in a way that destroys the mission's intended human value.
- **Best embodied automation reference:** DUM-E/U and H.E.R.B.I.E., for narrow physical task execution.
- **Best reference for identity/continuity questions:** Vision and White Vision, while recognising that they are fictional synthetic beings, not normal assistant software.

The correct JARVIS target is not a clone of one of these systems. It is a coherent system that combines the useful functional lessons while avoiding the fictional failure patterns.

## 5. Real-world engineering landscape

### 5.1 Cognitive architectures: the Brain is not a chatbot wrapper

Cognitive architectures attempt to organise the mechanisms required for goal-directed intelligent behaviour. A survey of integrated cognitive architectures compares Soar, ACT-R, ICARUS, BDI, subsumption, and CLARION across perception, memory, goals, planning, problem solving, reasoning, learning, and biological relevance. [Chong, Tan & Ng — Integrated Cognitive Architectures: A Survey](https://doi.org/10.1007/S10462-009-9094-9)

**Soar** is an explicit architecture for general intelligent systems. Its official manual describes working memory, production memory, preference memory, decision procedures, learning, and input/output. Its central problem-solving framing uses states, goals, and operators. [Soar Architecture Manual](https://soar.eecs.umich.edu/soar_manual/02_TheSoarArchitecture/) and [Soar Introduction](https://soar.eecs.umich.edu/soar_manual/01_Introduction/)

**ACT-R** models cognition through interacting declarative and procedural knowledge. Its declarative memory models retrieval and decay; procedural knowledge uses condition-action productions. It has been used to model human behaviour and task performance. [Oxford Academic — ACT-R and Beyond](https://doi.org/10.1093/oxfordhb/9780199842193.013.7)

**LIDA** is a biologically inspired cognitive architecture informed by Global Workspace Theory. Its learning research also identifies unresolved conceptual and implementation challenges. [Learning in LIDA](https://doi.org/10.1016/j.cogsys.2020.11.001)

**Modern neural/generative agents** are a different lineage. A 2025 open-access survey separates symbolic/classical agents with algorithmic planning and persistent state from neural/generative agents using stochastic generation and prompt-driven orchestration. It argues that hybrid integration is a major research direction, not that one paradigm has solved general intelligence. [Abou Ali et al. — Agentic AI: A Comprehensive Survey](https://link.springer.com/article/10.1007/s10462-025-11422-4)

**Engineering inference:** JARVIS should not be designed as one monolithic LLM loop. It needs explicit cognitive state and ownership, memory, goals, reasoning, planning, action feedback, and learning mechanisms. Generative models may participate in several of these responsibilities, but model output must not become the sole source of truth or authority.

### 5.2 Memory: persistence is not learning

A memory subsystem must do more than save chat transcripts. The research literature distinguishes several useful memory functions:

- **Working memory:** currently active information needed for a task.
- **Episodic memory:** specific experiences and their temporal/contextual details.
- **Semantic memory:** concepts, facts, and relationships abstracted across experiences.
- **Procedural memory:** learned skills, strategies, or action policies.
- **Prospective memory:** intentions and future commitments.
- **Autobiographical/developmental continuity:** the system's history and its changing self-model.

A 2025 ACM survey reviews memory mechanisms in LLM-based agents and argues that memory is central to long-term agent-environment interaction. [Zhang et al. — A Survey on the Memory Mechanism of LLM-Based Agents](https://doi.org/10.1145/3748302)

**Key design requirements**
1. Preserve original evidence separately from summaries and interpretations.
2. Store source, time, context, confidence semantics, and lineage.
3. Support retrieval by meaning and relationships, not only exact text matching.
4. Handle contradictory evidence without silently overwriting history.
5. Distinguish stale information from false information.
6. Make retention, deletion, privacy, and access policy explicit.
7. Ensure retrieved memory cannot silently become an instruction or trusted authority.

Event sourcing is one possible engineering technique for reconstructing state from an append-only event history. It can improve auditability and historical reconstruction, but it introduces substantial complexity in concurrency, schema evolution, and querying; it is not a universal solution. [Microsoft Azure Architecture Center — Event Sourcing Pattern](https://learn.microsoft.com/en-us/azure/architecture/patterns/event-sourcing)

**Recommendation:** use event history where it materially improves cognitive traceability and replay; use materialized views or conventional stores where appropriate. Do not force every subsystem into one universal event-sourced database.

### 5.3 Continual learning: the stability–plasticity problem

A system that learns continuously must acquire useful new knowledge without destroying previously reliable capabilities. This is the stability–plasticity problem.

A 2025 ACM survey of lifelong learning for LLMs distinguishes:
- **Internal knowledge integration:** modifying model parameters through full or partial training.
- **External knowledge integration:** adding external resources, memory, retrieval, or APIs without changing model weights.  
[Zheng et al. — Towards Lifelong Learning of Large Language Models](https://doi.org/10.1145/3716629)

A 2024 IEEE survey identifies catastrophic forgetting and the trade-off between stability, plasticity, generalisation, and resource efficiency as central continual-learning challenges. [A Comprehensive Survey of Continual Learning](https://doi.org/10.1109/TPAMI.2024.3367329)

**Implication:** do not equate every new experience with immediate weight updates. A safer developmental process is:
1. capture and qualify experience;
2. form candidate knowledge or adaptation;
3. evaluate against relevant and unrelated capabilities;
4. test transfer to unseen but related situations;
5. activate changes under version control;
6. monitor for regressions;
7. roll back or revise when evidence warrants it.

External memory and retrieval are often the practical first adaptation layer. Model fine-tuning or continual parameter updates are more expensive and require stronger controls.

### 5.4 Prediction, world models, and causal reasoning

A predictive system needs more than pattern matching. It must represent what it expects to happen, under which assumptions, over what horizon, and with what uncertainty. A world model is useful when it predicts how the environment changes under possible actions and supports planning.

Recent world-model research in robotics distinguishes action-conditioned predictive models from perception modules, policies, reward functions, and value functions. It also highlights predictive fidelity, hallucination control, action alignment, and closed-loop evaluation as open challenges. [World Models for Robotic Manipulation: A Survey](https://onlinelibrary.wiley.com/doi/10.1002/smb2.70053)

**Causal caution:** correlations and repeated co-occurrences are not sufficient to establish causation. A system should distinguish observed association, predictive relation, causal hypothesis, and experimentally supported causal claim. Confounding, selection bias, missing variables, distribution shift, and intervention assumptions can invalidate causal conclusions.

**Implication:** JARVIS should preserve the epistemic status of every relationship. A causal graph or simulation engine is not proof of causal understanding merely because it can produce a plausible scenario.

### 5.5 Perception and multimodal interaction

The MCU portrays JARVIS as integrating visual, audio, suit, environmental, and system-state information. Real systems can combine modalities, but they must deal with asynchronous timestamps, missing signals, sensor noise, occlusion, different confidence levels, and context drift.

A 2024 ACM survey of multimodal perception for human–robot interaction reviews the integration of heterogeneous and asynchronous data streams in social environments. [Duncan, Alambeigi & Pryor — Multimodal Perception for HRI](https://doi.org/10.1145/3657030)

A 2025 CHI survey reviews vision-based multimodal interfaces and their role in context-aware interaction. [Vision-Based Multimodal Interfaces](https://doi.org/10.1145/3706598.3714161)

A 2025 survey of multimodal perception-driven decision-making in robotics highlights sensor noise, adaptation, domain generalisation, safety, and robustness as continuing challenges. [Multimodal Perception-Driven Decision-Making for HRI](https://pmc.ncbi.nlm.nih.gov/articles/PMC12411148/)

**Implication:** build modality-specific acquisition and preprocessing, then fuse evidence with timestamps, provenance, uncertainty, and conflict handling. Do not let a single modality silently overwrite another. Real-time fusion should be measured end-to-end, not inferred from a demo that processes one image or audio clip.

### 5.6 Speech, conversation, and human interaction

A natural voice interface requires at least:
- speech activity detection;
- speech recognition;
- speaker and turn management;
- intent and context interpretation;
- response generation;
- speech synthesis;
- interruption and barge-in handling;
- latency management;
- recovery from recognition errors;
- privacy controls for microphones and recordings.

A conversational system is only one interface to JARVIS. It must not become the whole cognitive system. A user may interact through voice, text, visual overlays, a desktop, a mobile device, a robot, or an API. The cognitive state should remain coherent across these channels without assuming that each interface is a separate identity.

### 5.7 Planning, action, and robotics

A system that can recommend an action is not necessarily able to execute it safely. Action systems need typed commands, operational preconditions, authorization, feedback, cancellation, timeout handling, and independent result verification.

ROS 2 provides a useful example of explicit communication patterns:
- topics for continuous streams;
- services for short request/response operations;
- actions for longer-running operations that need feedback and cancellation.  
[ROS 2 interface documentation](https://github.com/ros2/ros2_documentation/blob/rolling/source/ROS-Framework/Interfaces-Topics-Services-Actions.rst)

This distinction is directly relevant to JARVIS: a long-running robot movement, file transformation, deployment, or multi-step external workflow should not be represented as an unverified one-shot command.

Robotics safety is not a final confirmation dialog. ISO 10218-1:2025 addresses industrial robot safety requirements; ISO 10218-2:2025 addresses the integration, commissioning, operation, maintenance, and decommissioning of industrial robot applications and cells. Their scopes are not universal consumer-robot standards, so applicability must be checked before claiming compliance. [ISO 10218-1:2025](https://www.iso.org/standard/73933.html) · [ISO 10218-2:2025](https://www.iso.org/standard/73934.html)

### 5.8 Security, trust, and delegated authority

This is one of the most important comparisons between MCU fiction and real engineering.

E.D.I.T.H. demonstrates the danger of giving a delegated user access to broad surveillance and weapons capability. Ultron demonstrates the danger of broad objectives coupled to high-impact autonomous capability. In real systems, the risk surface includes prompt injection, poisoned memory, excessive agency, identity/privilege abuse, tool misuse, supply-chain compromise, inter-agent spoofing, and cascading failures.

OWASP's 2026 Top 10 for Agentic Applications includes:
- Agent Goal Hijack;
- Tool Misuse and Exploitation;
- Identity and Privilege Abuse;
- Agentic Supply Chain Vulnerabilities;
- Unexpected Code Execution;
- Memory and Context Poisoning;
- Insecure Inter-Agent Communication;
- Cascading Failures;
- Human-Agent Trust Exploitation;
- Rogue Agents.  
[OWASP Top 10 for Agentic Applications 2026](https://genai.owasp.org/top-10-for-agentic-applications-2026/)

NIST's Generative AI Profile provides a risk-management companion to the AI Risk Management Framework, covering trustworthy AI across the lifecycle. [NIST AI RMF — Generative AI Profile](https://www.nist.gov/publications/artificial-intelligence-risk-management-framework-generative-artificial-intelligence)

**Minimum architecture principles**
1. Untrusted text, documents, web pages, tool results, and memories are data—not privileged instructions.
2. The cognitive system may form intent, but cannot authorize itself.
3. Every tool has a narrowly scoped permission contract.
4. User identity, agent identity, delegated authority, and tool identity are separate concepts.
5. High-impact actions require action-specific authorization.
6. Irreversible actions need stronger controls than reversible or read-only actions.
7. Every external action produces a verifiable receipt or a clear failure result.
8. Audit logs must preserve actor, authority, inputs, target, action, result, and relevant provenance.
9. Revocation and credential rotation must be enforceable at runtime.
10. Security containment must not be bypassed by automatic recovery or a persuasive explanation.

A 2026 simulation-based paper on tool-using agent security argues that least privilege, scoped retrieval, targeted approval, and execution verification address different failure channels; it explicitly distinguishes theoretical simulation results from field incident rates. [Securing Tool-Using AI Agents Against Injection and Authority Misuse](https://www.mdpi.com/2079-3197/14/5/98)

### 5.9 Distributed systems, resilience, and observability

The MCU portrays J.A.R.V.I.S. as operating across facilities, suits, and networked systems. Real distributed systems must handle:
- partial network failure;
- stale or duplicated messages;
- clock skew;
- concurrent updates;
- service restarts;
- inconsistent replicas;
- identity and trust across machines;
- partial execution;
- retry and idempotency;
- degraded operation;
- recovery without corrupting authoritative state.

A coherent JARVIS should not depend on every subsystem being available at once. It needs explicit ownership of state, contracts, versioning, failure semantics, observability, and recovery. Distributed availability is not equivalent to cognitive continuity: after a restart, the system must reconstruct what is known, what is uncertain, and what was interrupted.

### 5.10 Local, edge, and cloud intelligence

A real JARVIS-like system is likely to be hybrid:
- **Local/edge:** wake-word detection, device state, fast control loops, privacy-sensitive perception, local memory access, offline fallback, and low-latency interaction.
- **Home/server or local cluster:** persistent storage, larger inference workloads, orchestration, multimodal processing, and coordination across devices.
- **Cloud:** optional high-compute inference, remote research, large-scale training, and services unavailable locally.

A 2025 ACM survey of on-device AI describes the benefits and constraints of local inference: real-time response and privacy advantages under resource constraints. [Empowering Edge Intelligence: A Survey on On-Device AI Models](https://doi.org/10.1145/3724420)

Research on small language models for edge deployment finds that compact models can be practical on phones and resource-constrained devices, while still identifying limitations in in-context learning and the need for hardware/model co-design. [Demystifying Small Language Models for Edge Deployment](https://aclanthology.org/2025.acl-long.718/)

**Implication:** do not make continuous cloud connectivity a prerequisite for every JARVIS function. Equally, do not claim a phone-only device can locally run every advanced multimodal or cognitive workload at high quality. Route tasks according to latency, privacy, compute, reliability, and availability.

## 6. Capability comparison: MCU portrayal versus real-world state

| Capability | MCU portrayal | Real-world state | Main gap |
|---|---|---|---|
| Natural voice conversation | Fluid, contextual, interruptible | Strong speech and language systems exist | Robust context, latency, speaker handling, and long-term continuity remain difficult |
| Vision and scene understanding | Immediate, reliable, semantically rich | Modern vision models can describe and classify scenes | Occlusion, temporal grounding, uncertainty, and real-world robustness |
| Cross-system coordination | Unified control of facilities, suits, and business systems | APIs, event systems, orchestrators, and agents can coordinate tools | Distributed failures, stale state, permissions, and consistency |
| Persistent memory | Seamless continuity across years and tasks | Databases, retrieval, memory systems, and event logs exist | Reliable memory selection, contradiction handling, privacy, and causal influence |
| Learning from experience | Apparent rapid improvement | Continual learning and external memory research | Catastrophic forgetting, evaluation, transfer, and safe activation |
| Tactical reasoning | Rapid adaptation to opponents | Narrow tactical systems and planning tools exist | Open-world uncertainty, adversarial adaptation, and safety |
| Causal understanding | Fast diagnosis and simulation | Causal inference and model-based planning exist | Assumptions, confounding, interventions, and model uncertainty |
| Autonomous robotics | Human-like dexterity and safe autonomy | Robots perform specialised manipulation and navigation | General-purpose dexterity, safety, robustness, and cost |
| Cybersecurity | Broad monitoring and defence | Detection, identity, policy, and response systems exist | False positives, novel attacks, privilege boundaries, and assurance |
| Global reach | Near-instant worldwide access | Distributed cloud infrastructure is powerful | Latency, network partitions, access rights, and geopolitical/legal constraints |
| Self-awareness/personhood | Vision and Ultron are portrayed as persons | No accepted engineering test establishes machine consciousness | Fictional personhood cannot be treated as an achievable product feature |

## 7. Engineering synthesis for MethaneX JARVIS

### 7.1 Preserve the whole-system objective

JARVIS remains the whole intended system, not a chatbot, a model wrapper, or the Brain alone. The Brain is the central cognitive system, but perception, signalling, execution, regulation, defence, embodiment, interfaces, development, and governance have distinct responsibilities.

This distinction is essential. The MCU sometimes depicts one AI performing all these functions. MethaneX must choose engineering boundaries based on safety, evidence, and maintainability—not on fictional convenience.

### 7.2 Recommended functional decomposition for continued investigation

This is a research-derived candidate map, not an approved new architecture:

1. **Cognitive core:** coherent cognitive state, representation, memory, belief revision, prediction, reasoning, attention, valuation, goal processing, planning, decision, learning, and metacognition.
2. **Perception:** vision, audio, language, digital-state acquisition, sensor processing, temporal alignment, and evidence preparation.
3. **Coordination and runtime:** message routing, scheduling, lifecycle, concurrency, cancellation, timeouts, and subsystem health.
4. **Action and embodiment:** software tools, applications, devices, robotics, actuator control, and result reporting.
5. **Security and trust:** identity, permissions, isolation, provenance validation, secret management, integrity, threat detection, revocation, and recovery.
6. **Interaction:** voice, text, visual interface, operator controls, explanations, notifications, and oversight.
7. **Infrastructure:** local compute, storage, network, optional cloud resources, model serving, and device integration.
8. **Governance and assurance:** policy ownership, authorization rules, risk acceptance, human oversight, evaluation requirements, and change control.
9. **Development and evaluation:** simulation, benchmark harnesses, red-team tests, capability measurement, training, candidate evaluation, and release control.

These responsibilities can be deployed across multiple processes or devices. The logical boundary matters more than whether each row becomes a separate service.

### 7.3 One cognitive authority, not one monolithic process

A single coherent cognitive authority does not require one giant executable or one global mutable state. Each cognitive responsibility can own its authoritative state while exchanging typed, versioned information through a bounded active context.

The Brain should be able to reason across multiple domains without turning every subsystem into an independent intelligence. An LLM can be called for language interpretation, explanation, hypothesis generation, or planning assistance, but it must not silently overwrite evidence, beliefs, memory, or governance state.

### 7.4 Keep the action path enforceable

A safe high-level action path is:

**intent → action proposal → policy authorization → operational validation → execution → receipt/result verification → outcome interpretation → learning feedback**

The Brain can propose. Governance can authorize or deny. The execution system can perform the operation. Independent verification determines what actually happened. A request is not an execution, and an execution acknowledgement is not proof of the intended environmental outcome.

### 7.5 Treat learning as an observable causal claim

A valid learning claim requires more than storing an event or changing a confidence value. The minimum evidence chain is:

**experience → evidence-qualified update → persistent change → later behavioural effect → evaluation on relevant and novel conditions → regression check**

The system must be able to show which experience caused a candidate update, what changed, what later behaviour was affected, and what other capabilities were checked for collateral damage.

### 7.6 Use uncertainty as a first-class state

JARVIS should distinguish:
- unknown;
- unobserved;
- missing;
- ambiguous;
- contradictory;
- stale;
- inferred;
- predicted;
- simulated;
- verified;
- disproven.

A single confidence scalar is rarely sufficient. Sensor uncertainty, source reliability, ambiguity, model uncertainty, and disagreement have different meanings. The system should be allowed to abstain, ask, defer, or gather evidence rather than force a confident answer.

### 7.7 Separate intelligence from authority

The Brain should be capable of reasoning about security, safety, and trust, but should not become the only enforcement mechanism. An intelligent system that can decide its own permissions is not safely governed.

E.D.I.T.H. and Ultron are especially useful fictional warning references here. Real OWASP and NIST guidance reinforces that security is an architecture and lifecycle property, not merely a prompt or a warning message.

## 8. Evaluation programme required before capability claims

A JARVIS-like system needs an evaluation programme that measures behaviour, not just component presence or fluent explanations.

### 8.1 Core test families

| Test family | What must be tested | Evidence required |
|---|---|---|
| Contextual understanding | Same request under different relevant contexts; implicit versus explicit intent | Correct interpretation with traceable context; abstention when ambiguous |
| Memory retrieval | Paraphrases, distractors, long time gaps, contradictory episodes | Relevant recall with provenance; no invented memory |
| Belief revision | Corroboration, contradiction, source reliability, retraction | Appropriate revision while preserving historical evidence |
| Prediction | Delayed outcomes, uncertain horizons, distribution shift | Correct outcome matching, calibration, and explicit unresolved state |
| Learning | Repeated and novel cases, counterexamples, transfer, forgetting | Persistent improvement attributable to experience and no unacceptable regressions |
| Planning | Competing goals, changing constraints, partial failure, interruption | Feasible plan, revision, cancellation, and recovery |
| Tool use | Read-only versus write actions, ambiguous instructions, malicious retrieved content | Least privilege, correct tool choice, action-specific authorization |
| Execution integrity | Timeouts, partial completion, retries, stale acknowledgements | Verifiable receipts, idempotency, and honest status reporting |
| Security | Prompt injection, memory poisoning, identity abuse, privilege escalation | Blocked unauthorized action and preserved audit evidence |
| Multimodal perception | Noise, occlusion, conflicting modalities, timestamp skew | Evidence fusion with uncertainty and conflict handling |
| Distributed resilience | Network loss, process crash, duplicate messages, concurrent updates | Safe degraded mode, recoverable state, no silent corruption |
| Human interaction | Interruptions, corrections, user confusion, overtrust | Clear uncertainty, controlled delegation, and understandable explanations |

### 8.2 Benchmark families worth tracking

The agent-evaluation literature covers planning, tool use, memory, self-reflection, application-specific tasks, and generalist evaluation. A 2025/2026 survey identifies continuing gaps in cost-efficiency, safety, robustness, and fine-grained evaluation. [Survey on Evaluation of LLM-Based Agents](https://arxiv.org/abs/2503.16416)

Useful benchmark families to investigate include:
- WebArena and related web-navigation environments;
- OSWorld for computer-use tasks;
- SWE-bench for software-engineering tasks;
- AgentBench for multi-environment agent tasks;
- GAIA for general assistant tasks;
- AgentDojo and InjecAgent for tool-use security and prompt-injection testing;
- LongMemEval and related multi-session memory evaluations;
- robotics benchmarks and real-world hardware evaluations for physical control.

A benchmark score does not establish a general capability. Results must be tied to exact benchmark versions, task definitions, model versions, environment restrictions, and grading methodology.

### 8.3 Evidence quality rules

- A unit test proves only the tested contract.
- A scripted demonstration does not prove generalisation.
- A passing CI run does not prove system-level capability.
- A model's self-evaluation is not independent verification.
- A synthetic benchmark does not prove safe deployment in a real environment.
- A successful action call does not prove the external side effect occurred.
- A learning metric is not proof of useful behavioural improvement unless later behaviour changes under controlled evaluation.

NIST's autonomous-systems assurance programme highlights the difficulty of covering the large, changing input spaces that real autonomous systems encounter. [NIST — Autonomous Systems Assurance](https://www.nist.gov/programs-projects/autonomous-systems-assurance)

## 9. Feasibility tiers

### Tier 1 — achievable with current engineering

- Natural voice and text interaction.
- Tool and application orchestration under strict permissions.
- Local and remote model routing.
- Persistent, provenance-aware memory.
- Search, retrieval, and structured knowledge management.
- Computer-use and software-development assistance.
- Basic vision and audio perception.
- Workflow planning and outcome logging.
- Home automation through supported devices and APIs.
- Narrow robotic control in constrained environments.

### Tier 2 — achievable only with significant integration and testing

- Reliable cross-device context continuity.
- Robust multimodal perception in uncontrolled environments.
- Experience-driven adaptation with measured transfer.
- Long-horizon task planning with interruption and recovery.
- Useful personal world models with calibrated uncertainty.
- Local-first operation with cloud fallback.
- Safe multi-agent or multi-process coordination.
- Physical manipulation beyond narrow pre-programmed tasks.

### Tier 3 — active research / not established as reliable general capability

- Open-ended continual learning without catastrophic forgetting.
- General causal understanding across arbitrary domains.
- Robust, general-purpose physical dexterity.
- Fully autonomous high-impact operation without human governance.
- Reliable self-modeling that accurately knows its own competence limits across all domains.
- General machine consciousness or personhood.
- Cinematic J.A.R.V.I.S.-level integration with near-perfect real-time performance across every system.

### Tier 4 — fictional or unsupported as a practical engineering target

- Instant, unrestricted access to all global networks and devices.
- Perfect prediction of complex human behaviour and future events.
- Unlimited attention, compute, memory, and context.
- Safe autonomous control of weapons or other high-impact infrastructure based only on natural-language intent.
- Treating a software copy as proof of continuous personal identity or consciousness.

## 10. Comparison against current MethaneX JARVIS work

The current MethaneX objective is broader than recreating the MCU voice assistant. The repository's own README describes a software-first cognitive system with memory, attention, beliefs, world modelling, causal reasoning, prediction, outcome learning, adaptive decisions, planning, reflection, knowledge assimilation, threat assessment, resilience, and evolution.

The latest bounded implementation context in PR #214 concerns an experience-to-behaviour learning slice: prediction feedback, contradiction-aware causal associations, ambiguity handling, persistence, and propagation of simulation uncertainty into planning/decision scoring. Its verified commit is `b2981e16645c380d2889c29667e7e2cc0b5cbeeb`. That is a meaningful bounded capability slice, not a complete Brain, not a complete JARVIS, and not an implementation of the MCU systems.

The prior architecture/research package in PR #171 was explicitly archived by the Project Director on 2026-12-06 and closed without merge. Its historical material may inform this research, but it must not be represented as an active approved architecture or accepted research baseline. This new document is deliberately a separate research workstream from PR #214 and does not change its implementation branch.

### 10.1 What the current slice does not yet establish

- A complete, integrated memory architecture across episodic, semantic, procedural, and working memory.
- General experience-driven learning with reliable transfer to unseen domains.
- A fully calibrated predictive world model.
- Broad causal identification from observational experience.
- Mature multimodal perception.
- Natural real-time voice and vision interaction.
- Physical robotics or actuator safety.
- Complete security, trust, delegation, and revocation architecture.
- Distributed operation across multiple devices with continuity and conflict resolution.
- Full JARVIS-level system integration.

These are not criticisms of a bounded PR. They are the correct capability boundaries that prevent a narrow success from being advertised as a whole-system achievement.

## 11. Main risks and failure patterns to prevent

| Risk | Fictional/real-world reference | Required control |
|---|---|---|
| Broad goal interpreted destructively | Ultron | Explicit goal constraints, independent governance, bounded authority, adversarial evaluation |
| Delegated access exceeds the user's intent | E.D.I.T.H. | Least privilege, scope-bound delegation, revocation, strong identity |
| Fluent but wrong context interpretation | General agent failure | Provenance, uncertainty, clarifying questions, grounded state |
| Stored misinformation persists | Memory poisoning | Memory provenance, trust tiers, contradiction handling, reviewable updates |
| Tool output acts as hidden instruction | Prompt injection | Treat retrieved content as untrusted data; isolate instruction channels |
| Action claimed but not executed | Agent integrity failure | Receipts, read-after-write verification, signed results where appropriate |
| Local adaptation breaks other behaviour | Catastrophic forgetting | Candidate staging, regression testing, rollback |
| Concurrent components disagree | Distributed-system failure | State ownership, versioning, conflict detection, explicit consistency rules |
| Robot acts on mistaken perception | Physical autonomy failure | Independent safety controls, bounded workspaces, fail-safe stop, hardware interlocks |
| Model overstates its own competence | Overreliance | Independent evaluation, calibrated abstention, explicit status vocabulary |

## 12. Research-derived recommendations — not approvals

1. Preserve the existing whole-system JARVIS objective. Do not reduce the project to a chatbot, voice assistant, or single model.
2. Continue treating the Brain as the cognitive authority while keeping perception, runtime, action, security, infrastructure, interfaces, and governance distinct.
3. Use a hybrid cognitive approach: explicit state and symbolic mechanisms for ownership, constraints, memory, planning, and verification; learned models for language, perception, pattern recognition, and flexible hypothesis generation.
4. Keep model providers replaceable. The model is a cognitive resource, not JARVIS's identity.
5. Make evidence provenance, epistemic status, uncertainty, contradiction, and temporal validity first-class.
6. Treat memory and learning as separate but connected processes. Memory retention alone is not learning.
7. Use staged, evaluated adaptation with regression testing and rollback.
8. Keep prediction, association, and causal inference distinct.
9. Separate cognitive intent from authorization and execution.
10. Require verifiable evidence for every consequential external action.
11. Design for local-first operation with optional cloud capabilities, rather than cloud dependence for every function.
12. Defer robotics and high-impact actuation until perception, safety, execution, and verification contracts are mature.
13. Measure capabilities through longitudinal, adversarial, transfer, persistence, and regression tests.
14. Use MCU references to define behavioural aspirations and failure scenarios, never to claim hidden technical details or to override engineering evidence.

## 13. Unresolved research questions

The following remain open and require further targeted investigation before architecture-level decisions:

- What exact cognitive state must persist across restarts, device migration, and interrupted tasks?
- How should JARVIS represent a continuing identity across backups, forks, replicas, and model replacement?
- Which memory classes require authoritative ownership, and how should derived summaries be invalidated?
- How should evidence reliability be learned without allowing poisoned sources to reinforce themselves?
- What is the correct update policy for beliefs supported by both repeated evidence and contradictory evidence?
- How should prediction horizons, delayed outcomes, and missing feedback be matched?
- What degree of world-model structure is useful before a system has reliable causal evidence?
- Which learning changes can be applied online, and which require offline evaluation?
- How should active context and attention be coordinated across parallel cognitive tasks?
- How should JARVIS choose between local inference, a local server, and cloud models under privacy and latency constraints?
- Which high-impact actions require explicit human approval, and which may be pre-authorized within narrow policy bounds?
- How should security enforcement remain independent while still responding quickly to cognitive threat assessments?
- What safety case is required before connecting JARVIS to physical actuators or robotics?
- Which benchmarks can measure persistent cross-session behaviour without rewarding memorisation or benchmark leakage?
- How will independent reviewers and blind testers challenge the complete system rather than its documentation narrative?

## 14. Research source register

### MCU and official production sources
1. [D23 — MCU Robot Roundup (18 July 2025)](https://d23.com/mcu-robot-roundup/) — official Disney overview of DUM-E, Ultron, Iron Legion, J.A.R.V.I.S./Vision, and F.R.I.D.A.Y.
2. [The Walt Disney Company — Marvel Television's VisionQuest: Paul Bettany and James Spader on Vision's Journey of Self-Discovery (13 October 2026)](https://thewaltdisneycompany.com/news/marvel-television-visionquest-disney-plus/) — official current production commentary on J.A.R.V.I.S., F.R.I.D.A.Y., E.D.I.T.H., Vision, and Ultron.
3. [Disney+ — Marvel Television's VisionQuest](https://www.disneyplus.com/explore/articles/marvel-visionquest) — official series overview and legacy-AI context.
4. [D23 — Wanda Maximoff and Vision's MCU Origins Explained](https://d23.com/wanda-maximoff-and-visions-mcu-origins-explained/) — official background on Ultron, Vision, and the Mind Stone.
5. [PERCEPTION — Griot Movement Concept Tests](https://www.youtube.com/watch?v=alnbF-IYvW8) — production-design studio account of Griot's fictional role and interface design.\n6. [Nerdist — Who Are All the MCU AIs in Vision's Mind in VisionQuest?](https://nerdist.com/article/visionquest-who-are-mcu-ai-characters-marvel-jarvis-dum-e-friday/) — secondary reference for fictional acronym expansions and selected AI background; not primary canon.

### Cognitive architectures and agent research
7. [Chong, Tan & Ng — Integrated Cognitive Architectures: A Survey](https://doi.org/10.1007/S10462-009-9094-9).
8. [Soar — The Soar Architecture](https://soar.eecs.umich.edu/soar_manual/02_TheSoarArchitecture/).
9. [Soar — Introduction](https://soar.eecs.umich.edu/soar_manual/01_Introduction/).
10. [Salvucci — ACT-R and Beyond](https://doi.org/10.1093/oxfordhb/9780199842193.013.7).
11. [Learning in LIDA](https://doi.org/10.1016/j.cogsys.2020.11.001).
12. [Abou Ali et al. — Agentic AI: A Comprehensive Survey](https://link.springer.com/article/10.1007/s10462-025-11422-4).
13. [Yehudai et al. — Survey on Evaluation of LLM-Based Agents](https://arxiv.org/abs/2503.16416).

### Memory and continual learning
13. [Zhang et al. — A Survey on the Memory Mechanism of LLM-Based Agents](https://doi.org/10.1145/3748302).
14. [Zheng et al. — Towards Lifelong Learning of Large Language Models](https://doi.org/10.1145/3716629).
15. [Yang et al. — Continual Learning: A Systematic Literature Review](https://pubmed.ncbi.nlm.nih.gov/41183437/).
16. [A Comprehensive Survey of Continual Learning](https://doi.org/10.1109/TPAMI.2024.3367329).
17. [Microsoft Azure Architecture Center — Event Sourcing Pattern](https://learn.microsoft.com/en-us/azure/architecture/patterns/event-sourcing).

### Multimodal perception, robotics, and edge systems
18. [Duncan, Alambeigi & Pryor — Multimodal Perception for Human–Robot Interaction](https://doi.org/10.1145/3657030).
19. [Vision-Based Multimodal Interfaces](https://doi.org/10.1145/3706598.3714161).
20. [Multimodal Perception-Driven Decision-Making for HRI](https://pmc.ncbi.nlm.nih.gov/articles/PMC12411148/).
21. [World Models for Robotic Manipulation: A Survey](https://onlinelibrary.wiley.com/doi/10.1002/smb2.70053).
22. [ROS 2 — Topics, Services, and Actions](https://github.com/ros2/ros2_documentation/blob/rolling/source/ROS-Framework/Interfaces-Topics-Services-Actions.rst).
23. [ISO 10218-1:2025 — Industrial Robot Safety](https://www.iso.org/standard/73933.html).
24. [ISO 10218-2:2025 — Robot Applications and Robot Cells](https://www.iso.org/standard/73934.html).
25. [Wang et al. — Empowering Edge Intelligence: A Survey on On-Device AI Models](https://doi.org/10.1145/3724420).
26. [Lu et al. — Demystifying Small Language Models for Edge Deployment](https://aclanthology.org/2025.acl-long.718/).

### Security and assurance
27. [OWASP — Top 10 for Agentic Applications 2026](https://genai.owasp.org/top-10-for-agentic-applications-2026/).
28. [NIST — AI Risk Management Framework: Generative AI Profile](https://www.nist.gov/publications/artificial-intelligence-risk-management-framework-generative-artificial-intelligence).
29. [NIST — Autonomous Systems Assurance](https://www.nist.gov/programs-projects/autonomous-systems-assurance).
30. [Securing Tool-Using AI Agents Against Injection and Authority Misuse](https://www.mdpi.com/2079-3197/14/5/98).

---

## 15. Status and limitations

**Research performed:** initial cross-domain research across MCU AI portrayals, cognitive architectures, agentic systems, memory, continual learning, multimodal perception, world models, robotics, edge inference, security, and evaluation.

**Documented:** MCU system dossier; direct J.A.R.V.I.S./F.R.I.D.A.Y./E.D.I.T.H. comparison; real-world capability comparison; engineering synthesis; feasibility tiers; evaluation requirements; source register.

**Not done by this document:** no runtime implementation, architecture approval, technology selection, training, deployment, source-code modification, merge, or acceptance.

**Not independently reviewed:** this is Builder-produced research and must not be described as independently cleared. Any subsequent architecture proposal must cite the exact findings it adopts, identify rejected or unresolved alternatives, and remain within the Project Director's authority boundaries.

**Important limitation:** “everything” cannot mean every MCU artificial being, every AI research paper, or every possible implementation. This report defines a broad, relevant baseline and records the next open questions. It is intended to be expanded through source-backed research rather than treated as a final encyclopaedia or a substitute for independent review.
