# MCU Artificial Intelligence and the Modern AI Industry: Expanded Research Dossier

**Research cut-off:** 7 December 2026  
**Status:** Research in progress; evidence-led baseline, not a claim of exhaustive closure  
**Purpose:** Establish a broad, source-traceable understanding of artificial intelligence across the Marvel Cinematic Universe (MCU), the modern AI industry, and the engineering disciplines relevant to a real-world JARVIS-class assistant.  
**Repository impact:** Documentation only. No runtime code, dependency, test, model, infrastructure, architecture, deployment, or configuration changes are included.

---

## 1. Executive synthesis

The MCU does not depict one homogeneous category called “AI.” It depicts a spectrum: voice-first software assistants; embedded suit interfaces; facility and company operators; tactical and surveillance systems; autonomous robot armies; digital reconstructions of human minds; embodied synthezoids; android decoys; alien collective intelligence; time-authority propaganda systems; and meta-fictional machines. These should not be collapsed into one comparison table without preserving the distinction between software, robot, synthetic person, remote-control system, algorithm, and biological/cosmic intelligence.

The most useful JARVIS reference is not simply “a chatbot that talks.” It is an integrated system combining natural-language interaction, personal and organisational context, multimodal sensing, memory, planning, tool execution, device orchestration, real-time feedback, and a coherent permission model. The MCU routinely grants these systems much stronger autonomy and reliability than current real systems can safely guarantee.

The real AI industry has made major progress in foundation models, reasoning, multimodal inputs, voice, coding, tool use, computer interaction, retrieval, and robotics. It has not produced a single general-purpose system that can safely and reliably perform all of the MCU’s depicted roles. Current assistants are compound systems: foundation models plus retrieval, tools, policy enforcement, application code, state stores, observability, and human approval. Physical autonomy is a separate and much harder engineering problem.

A key finding from the model landscape is that “the model” is only one part of the product. A production assistant depends on data governance, training and post-training, inference infrastructure, context assembly, external tools, identity and authorization, memory, evaluation, monitoring, and incident response. The system’s actual capabilities and risk are determined by the complete stack.

This dossier expands the earlier, narrower research baseline. It is not a final canon index or an approved engineering design. The MCU catalogue below is deliberately stratified by confidence and type. Some entries are well documented by Disney/Marvel; others are surfaced by secondary inventories and require episode-level or production-source verification. The report keeps those categories visible rather than pretending uncertain evidence is settled.

## 2. Research method and evidence grading

### 2.1 Evidence grades

- **A — Primary/official:** Marvel Studios, Marvel Television, Disney, official model cards, technical reports, standards bodies, regulators, official documentation, or original peer-reviewed research.
- **B — Strong secondary:** Reputable reporting, specialist production/VFX sources, or independent technical analysis that cites primary evidence.
- **C — Discovery lead:** Community-maintained catalogues, wikis, fan databases, recap sites, benchmark aggregators, and vendor marketing claims not independently reproduced.
- **I — Inference:** A reasoned interpretation of depicted behaviour or disclosed technical facts, not an explicit canonical or measured claim.
- **U — Unknown/unverified:** Insufficient evidence to classify confidently.

### 2.2 Rules

1. MCU canon, continuity, production commentary, tie-in material, alternate timelines, animation, and non-MCU Marvel adaptations are tracked separately.
2. A character is not classified as AI solely because it is robotic, artificial, digital, intelligent, or computer-controlled.
3. Remote control is not autonomous intelligence. Scripted automation is not general reasoning. A digital copy or stored mind is not automatically an AI model.
4. Fictional capabilities are not technical specifications. Where no architecture is shown or confirmed, the report says so.
5. Vendor-reported benchmark scores are identified as vendor claims unless independently reproduced.
6. Model availability, naming, release status, pricing, context length, licensing, and deployment conditions are time-sensitive. A model name in a press release does not establish that it is generally available or suitable for a given task.
7. Research conclusions must distinguish **demonstrated**, **reported**, **inferred**, **plausible**, and **unknown**.

## 3. MCU AI and artificial-systems catalogue

### 3.1 Core Stark systems and assistants

| System | MCU evidence / role | Type classification | Research assessment |
|---|---|---|---|
| **J.A.R.V.I.S.** | Tony Stark’s assistant and infrastructure operator; manages Stark facilities, company systems, armour, analysis and coordination. Its surviving operational matrix is integrated into the body that becomes Vision. | Software AI; voice/UI; infrastructure and suit control | **A.** The foundational whole-system assistant reference. Canon establishes broad functionality, not a reproducible architecture, training method, hardware design, or safety model. |
| **F.R.I.D.A.Y.** | Replaces J.A.R.V.I.S. as Stark’s assistant after J.A.R.V.I.S. is integrated into Vision; supports armour and tactical operations. *VisionQuest* later depicts her as a persona embedded in Vision’s programming. | Software AI; conversational, tactical and socialisation interface | **A.** Strong replacement-assistant reference. Disney’s *VisionQuest* production interview specifically describes F.R.I.D.A.Y. as the socialisation function, while D23 documents her earlier tactical suit support. Neither description reveals the underlying architecture. |
| **E.D.I.T.H.** | Stark-created augmented-reality/security system inherited by Peter Parker; connects to Stark satellite infrastructure and weaponised drone resources. *VisionQuest* reuses the AI persona and depicts her handling recreation, game therapy and weapons. | Software AI plus distributed surveillance/defence infrastructure | **A.** The strongest cautionary example of broad delegated authority, identity/ownership transfer, surveillance and weapons access without adequate safeguards. Her later *VisionQuest* recreational role is a narrative repurposing, not evidence that the earlier defence system lacked those capabilities. |
| **K.A.R.E.N.** | Natural-language interface embedded in Peter Parker’s Spider-Man suit; helps with suit features and training. | Embedded assistant/UI | **B/C.** Commonly catalogued as a Stark AI; primary scene evidence exists, but deeper model or autonomy claims are unsupported. |
| **W.E.R.N.E.R.** | Listed in secondary MCU catalogues as a Tony Stark natural-language interface. | Software UI / assistant | **C/U.** Needs exact appearance and continuity confirmation before being treated as a core MCU system. |
| **Veronica** | Hulkbuster deployment/support system associated with Stark and the Avengers. | Automated logistics/weapon-support platform | **U/I.** Its automation is evident; independent general AI is not established. Treat as a system to investigate, not a confirmed conversational AI. |
| **Stark armour operating systems** | Multiple Iron Man suits use onboard assistance, targeting, telemetry, diagnostics, and control systems. | Embedded control and AI subsystems | **A/I.** Analyse as a family of distributed cyber-physical systems, not as one monolithic assistant. |
| **Stark facility/security systems** | J.A.R.V.I.S. manages mansion and tower security and company operations. | Enterprise/home automation and security orchestration | **A.** Important for the “whole building” JARVIS use case. Authority boundaries and auditability are not specified. |
| **E.V.** | Peter Parker’s own assistant in *Spider-Man: Brand New Day* (2026), voiced by Naomi Watts according to reputable entertainment reporting and film credits. | Personal/suit AI assistant | **B.** Include in the 2026 MCU inventory. Official Sony materials establish the film and release context; role-specific evidence is secondary. Do not confuse E.V. with E.D.I.T.H. |
| **N.A.T.A.L.I.E.** | AI associated with Riri Williams in *Ironheart* (2025), linked to the memory/brain-pattern identity of Riri’s deceased friend Natalie Washington. | Personal/armour AI; identity reconstruction | **B/C.** Important because it explores the boundary between assistant, memorial simulation, and a person-like digital reconstruction. Exact canonical mechanics require direct episode and official production verification. |
| **G.R.I.O.T.** | Shuri’s Wakandan AI assistant; assists with research, calculations, tracking, and control of Wakandan systems. Its design and function are described by the VFX/technology studio Perception. | Software AI; holographic UI; national infrastructure assistant | **B.** Distinct from Stark systems: it is embedded in Wakandan technology and cultural design. Perception’s production account is strong evidence for visual/function design, not proof of an actual software architecture. |

### 3.2 Autonomous machines, robots, and synthetic beings

| System | MCU evidence / role | Type classification | Research assessment |
|---|---|---|---|
| **DUM-E** | Tony’s workshop robotic arm; assists with fabrication, testing and workshop tasks; reappears in later Stark-related stories and *VisionQuest*. | Simple embodied robot / automation | **A.** A useful contrast with J.A.R.V.I.S.: embodiment does not imply general intelligence. |
| **U** | Companion workshop robotic arm to DUM-E; appears in Stark workshop stories and *VisionQuest*. | Simple embodied robot / automation | **A.** Similar classification to DUM-E. |
| **Iron Legion** | Stark-built Iron Man suits/droids used for civilian protection and battle support; a second group is controlled by J.A.R.V.I.S. and later compromised by Ultron. | Robot fleet / supervised autonomy | **A.** A strong multi-agent robotics and fleet-control case. Remote/manual control and J.A.R.V.I.S. control are distinct operating modes. |
| **Ultron** | Stark/Banner peacekeeping AI becomes autonomous, hostile, self-modifying in behaviour, and capable of distributed replication through robotic bodies. | High-agency software AI; distributed robot controller | **A.** The MCU’s central AI alignment, goal-misalignment, capability-control, replication, and cyber-physical risk case. |
| **Ultron Sentries / Sub-Ultrons** | Robot bodies acting as extensions of Ultron. | Autonomous/centrally coordinated robot swarm | **A.** Useful for distributed control and correlated-failure analysis; not evidence that a swarm of real robots can be safely managed this way. |
| **Vision** | Synthezoid body built around vibranium and the Mind Stone, with J.A.R.V.I.S.’s operational matrix integrated into it. | Embodied synthetic person; hybrid system | **A.** Must not be reduced to “J.A.R.V.I.S. with a body.” The story explicitly raises identity, continuity, memory, embodiment, and personhood questions. |
| **White Vision** | Rebuilt body reactivated by S.W.O.R.D.; initially has suppressed memories, later receives Vision’s memories and departs. Reappears in *VisionQuest*. | Reconstructed synthezoid / memory-restored synthetic being | **A.** Strong identity and memory-continuity case. |
| **Jocasta** | Introduced in *VisionQuest* (2026) as an artificial being connected to the synthetic-human research of Dr. Josephine Carrington; secondary episode reporting identifies her as the antagonist Butcherbird. | Android / synthetic person / AI-linked embodiment | **A/B.** The official Disney article confirms her presence in the show’s scene gallery; detailed origin and capabilities need episode-level verification. |
| **J.I.M. / Jim Hammond** | *VisionQuest* references an early synthetic man and a Stark file naming Jim Hammond. | Artificial human / android | **B/U.** Do not assume the character’s full comic-book origin or capabilities are transferred to MCU canon without episode verification. |
| **H.E.R.B.I.E.** | Robot companion/assistant of the Fantastic Four in *The Fantastic Four: First Steps* (2025); performs household and support functions. | Embodied service robot | **A.** Disney’s D23 catalogue explicitly identifies the robot and its acronym. |
| **Beerbot 5000** | Sakaaran robot used as a bartender. | Narrow task robot | **B/C.** Good example of a specialised service robot, not a general AI. |
| **Hammer Drones** | Humanoid drones commissioned by Justin Hammer and designed by Ivan Vanko; Vanko remotely takes control of them. | Remotely controlled combat robots | **A/B.** Do not misclassify as autonomous AI. The control compromise is the important engineering lesson. |
| **Life-Model Decoys (LMDs)** | S.H.I.E.L.D. android programme; later developed/restarted in *Agents of S.H.I.E.L.D.* by Holden Radcliffe. | Humanlike androids; identity and impersonation systems | **A/B.** D23 explicitly connects the LMD programme to MCU film/TV material. The specific series continuity should be annotated separately. |
| **Time-Keepers** | Artificial android figures created by He Who Remains to impersonate the supposed founders of the TVA. | Deceptive android props/automata | **B.** They are not three independent superintelligent beings; their purpose is institutional deception. |
| **Sentinels** | Mutant-hunting robots in the X-Men-related multiverse material, including *Deadpool & Wolverine*. | Autonomous/mission-driven combat robots | **B.** Multiverse/legacy-continuity boundary: do not automatically treat their existence as evidence of mainline Earth-616/199999 infrastructure. |
| **Super-Adaptive Android** | Artificial android associated with Earth-828 and *The Fantastic Four: First Steps* material. | Artificial android / adaptive robot | **C/U.** Include as a multiverse-specific research lead; verify its screen appearance and autonomy before assigning capabilities. |
| **J.I.M. / Proto-One nanites** | *VisionQuest* secondary episode reporting connects a synthetic-man project and a nanite system intended to help people. | Synthetic-human and nanotechnology system | **B/U.** Nanotechnology is not automatically AI. The report must separate distributed control, programmed behaviour, and actual adaptive intelligence. |

### 3.3 Digital minds, collective intelligence, temporal systems, and AI-adjacent cases

| System | MCU evidence / role | Type classification | Research assessment |
|---|---|---|---|
| **Arnim Zola (digital continuation)** | Zola’s mind/persona is represented through a computer system in *Captain America: The Winter Soldier*; his algorithm is used for predictive targeting under Project Insight. | Digitised human mind / computational reconstruction / predictive algorithm | **A/I.** The algorithm’s predictive targeting is explicit; whether the digital Zola is a conscious continuation or a behaviourally convincing emulation is unresolved. |
| **Zola / Project Insight algorithm** | Uses extensive personal and behavioural data to identify future threats for pre-emptive elimination. | Predictive profiling / surveillance algorithm | **A.** A warning about data aggregation, prediction error, opaque scoring, and automated high-impact decisions. |
| **Supreme Intelligence** | Kree collective artificial intelligence represented through the minds of prominent Kree; appears in *Captain Marvel*. | Collective AI / institutional superintelligence | **B.** Production notes describe it as a collective AI of the greatest Kree minds preserved over millennia. This is a different paradigm from a language model trained on internet text. |
| **Miss Minutes** | TVA assistant/mascot created by He Who Remains; assists with information and propaganda, later reveals independent motives and hostile agency. | Conversational avatar; institutional AI agent | **A/B.** Production/VFX sources explicitly describe her as AI-driven. Strong case for persona, institutional control, deception, and emergent agency. |
| **TVA temporal infrastructure** | Monitors timelines, manages pruning and time travel, and uses extensive automated systems. | Large-scale institutional control system | **A/I.** Do not assume all TVA machinery is AI. Distinguish the organisation’s software and hardware from Miss Minutes and the android Time-Keepers. |
| **Mainframe** | AI character associated with the Ravagers in *Guardians of the Galaxy Vol. 2*. | Distributed/embodied AI persona | **B/C.** The appearance is canon; operational capabilities are lightly depicted. |
| **K.E.V.I.N.** | Meta-fictional AI/robot in *She-Hulk: Attorney at Law* that governs story decisions within the show’s metafictional conceit. | Meta-narrative AI device | **A.** Include in a separate metafiction category; do not treat as a realistic AI architecture. |
| **A.I.D.A.** | Advanced AI created by Holden Radcliffe in *Agents of S.H.I.E.L.D.*; later operates through a synthetic body and the Framework. | AI-to-android system | **A/B.** Important legacy Marvel Television case. Its continuity relationship to the current Marvel Studios timeline must be explicitly labelled, not assumed. |
| **The Framework** | Simulated reality created/managed by AIDA and associated systems in *Agents of S.H.I.E.L.D.* | Persistent simulated environment | **A/B.** Relevant to world models, simulation, synthetic identity and immersive interaction; not equivalent to a general-purpose AI. |
| **Radcliffe’s LMD programme** | Humanlike robotic agents modelled on S.H.I.E.L.D. personnel. | Android replication | **A/B.** Raises biometric identity, impersonation, access control, and insider-threat issues. |
| **The Handler (VisionQuest)** | Secondary episode reporting describes a tactical AI system that E.D.I.T.H. compromises. | Tactical AI / networked control system | **B/U.** Treat as a low-confidence new entry until direct episode and production sources are checked. |
| **The Client (VisionQuest)** | Communicates through devices and networked screens. | Unknown | **U.** Do not label it AI without evidence; could be a human antagonist using network infrastructure. |
| **The Destroyer** | Asgardian enchanted automaton. | Magical automaton | **A, excluded from AI count.** Artificial embodiment alone does not establish AI. |
| **M.O.D.O.K.** | Human transformed into an engineered body/weapon. | Altered human/cyborg | **A, excluded from AI count.** Do not classify as AI simply because the body is artificial. |
| **Celestials / Arishem** | Cosmic entities with extreme intelligence and control over systems. | Living cosmic intelligence | **A, excluded from AI count.** Intelligence is not the same as artificial intelligence. |
| **Mysterio’s drones** | Drone fleet coordinated through Beck’s deception system and software. | Remotely coordinated drones / AR deception | **A, AI status unproven.** Distinguish the drones from E.D.I.T.H. and from BARF. |

### 3.4 Completeness boundary and next canon-audit work

This catalogue is broader than the earlier document but is not yet a certified exhaustive list. The next verification pass must:

- enumerate all MCU feature films, Disney+ series, shorts, one-shots, and Marvel Television series in the chosen continuity policy;
- inspect credits, episode guides, official production notes, and on-screen evidence for every candidate;
- add a per-entry first appearance, subsequent appearances, voice/performer, creator, operator, physical substrate, control authority, continuity, and source grade;
- search for background autonomous systems and unnamed robots, not only named characters;
- keep mainline Earth-199999, Earth-828, X-Men legacy universe, What If...? branches, and other multiverse realities separate;
- track the difference between an AI character, a robotic body, an AI-enabled system, a predictive algorithm, and a simulated environment.

A fan-maintained category listing 99 artificial-intelligence pages is useful as a discovery index, not as a canonical list: it includes variant pages, alternate realities, duplicate articles, and non-mainline material.

## 4. What the MCU says about J.A.R.V.I.S., F.R.I.D.A.Y., and E.D.I.T.H.

Disney’s 2026 *VisionQuest* production material confirms the return of F.R.I.D.A.Y., E.D.I.T.H., J.A.R.V.I.S., DUM-E, U, and Ultron as personas embedded in Vision’s programming. It also confirms that Vision is a rebooted synthezoid and that J.A.R.V.I.S.’s programming contributed to the original Vision. The production interview describes E.D.I.T.H. as a recreational AI with game-therapy and weapons functions, while other production reporting assigns distinct roles to F.R.I.D.A.Y. and J.A.R.V.I.S. These are character-function descriptions, not technical architecture disclosures.

| Dimension | J.A.R.V.I.S. | F.R.I.D.A.Y. | E.D.I.T.H. |
|---|---|---|---|
| Primary role | Whole-system personal/facility assistant | Replacement assistant and tactical armour support | Security, surveillance, defence and drone/satellite control |
| Interaction | Voice and contextual interfaces | Voice and tactical interface | Glasses/AR interface and voice |
| Scope | Stark home, tower, company, armour and Avengers support | Stark armour and mission support | Distributed satellite and drone infrastructure |
| Embodiment | Software; later integrated into Vision | Software persona | Software persona plus wearable interface |
| Agency shown | High contextual assistance; executes complex tasks | Strong tactical support; less portrayed as independent personality | High authority over surveillance and weapons infrastructure |
| Major risk | Concentrated access to personal, corporate and physical systems | Tactical decision support under combat pressure | Delegated lethal capability, surveillance, identity transfer and insufficient authorization |
| Identity continuity | Operational matrix survives in Vision; personhood remains a narrative question | Later represented as a persona in Vision’s mindspace | Later represented as a persona in Vision’s mindspace and reprogrammed for other functions |
| Real-world analogue | Multi-tool personal assistant with enterprise/home integrations | Low-latency tactical copilot with constrained action interfaces | Secure command-and-control system; should not be reproduced as unrestricted weapons authority |

**Interpretation:** J.A.R.V.I.S. is the broadest assistant archetype; F.R.I.D.A.Y. is a more tactical and socialised successor; E.D.I.T.H. is a high-authority infrastructure and weapons platform packaged as a personal assistant. These are complementary fictional roles, not a simple ranking of model intelligence.

## 5. How modern foundation models are made

A modern foundation model is produced through a lifecycle, not a single training command. Exact pipelines vary by lab and are often partially undisclosed.

### 5.1 Data acquisition and governance

Training data may include licensed corpora, public web pages, books, code, academic papers, images, audio, video, synthetic examples, human demonstrations, and specialist domain datasets. A serious pipeline must track source provenance, copyright/licensing constraints, consent, privacy, personal data, safety-sensitive content, data quality, representativeness, and permitted downstream use.

Raw collection is not equivalent to usable training data. Pipelines typically perform parsing, format normalisation, language and quality classification, spam filtering, malware filtering for code, deduplication, near-duplicate removal, PII handling, policy filtering, toxicity filtering, benchmark contamination checks, and mixture balancing. Data selection is an important determinant of model behaviour. Public disclosures are incomplete for many frontier systems.

### 5.2 Tokenization and modality encoding

Text is converted into tokens using a tokenizer (often subword-based). The model receives token IDs rather than human-readable words. Images may be converted into patches or latent representations; audio may use discrete acoustic tokens, spectrogram-like representations, or learned encoders; video is represented as frames/patches plus temporal information. Multimodal systems must align representations across modalities and learn when to fuse or route information.

A token is not necessarily a word. Token counts and pricing are therefore not directly equivalent to word counts. Tokenizer choice affects multilingual efficiency, context use, and model behaviour.

### 5.3 Architecture

The Transformer architecture introduced scalable attention-based sequence modelling. Modern families include dense Transformers, Mixture-of-Experts (MoE), state-space and Mamba-like components, hybrid Mamba/attention networks, multimodal encoder-decoder systems, diffusion models for image/video/audio generation, and specialised models for embeddings, ranking, speech, perception, forecasting, and control.

- **Dense model:** most parameters participate in every forward pass; simpler routing, potentially expensive inference.
- **MoE model:** token routing activates only selected experts; total parameter count can be much larger than active parameters. Routing and memory distribution complicate serving.
- **Hybrid sequence model:** combines attention with state-space or other efficient sequence mechanisms.
- **Multimodal model:** processes multiple input/output modalities, either with a shared architecture or linked specialist encoders/decoders.
- **Small/specialist model:** optimised for local inference, classification, speech, embeddings, OCR, forecasting, or safety tasks.

Parameter count alone is not a quality measure. Data, compute, architecture, post-training, inference settings, and evaluation all matter.

### 5.4 Pretraining

The common language-model pretraining objective is next-token prediction: given a context, predict the next token. Training adjusts model weights through backpropagation and gradient-based optimisation over very large datasets. Training requires distributed compute, memory management, parallelism, checkpointing, data sharding, failure recovery, and numerical-stability controls.

Scaling-law research shows relationships between loss, model size, data and compute. Chinchilla-style compute-optimal work demonstrated that increasing training data relative to parameter count can improve performance under a fixed compute budget. Newer training strategies may use synthetic data, curriculum, mixture balancing, multimodal objectives, long-context extension, and domain-specific stages.

### 5.5 Post-training and alignment

A pretrained base model is not automatically a useful assistant. Common post-training stages include:

1. **Supervised fine-tuning (SFT):** train on curated instruction/response demonstrations, tool-call traces, code examples, reasoning tasks, and specialist behaviours.
2. **Preference optimisation:** use comparisons or rankings of responses. RLHF commonly trains a reward model and optimises the policy; DPO-style methods optimise directly from preference pairs without a separate reward-model/RL loop.
3. **AI feedback / constitutional methods:** use model-generated critiques, principles, or rankings as additional training signals, with human oversight and evaluation.
4. **Reinforcement learning:** optimise model behaviour using reward signals from verifiers, simulators, tools, tests, human feedback, or learned reward models.
5. **RL with verifiable rewards (RLVR):** use objectively checkable tasks such as math answers, code tests, or constrained outputs. DeepSeek-R1’s paper is a notable example; it also documents limitations such as reward hacking and weaker structured tool-use in some settings.
6. **Distillation:** transfer behaviours from a larger/teacher model to a smaller student.
7. **Parameter-efficient tuning:** LoRA/QLoRA and adapters change a small subset of parameters or add trainable low-rank components rather than retraining all weights.
8. **Safety and policy tuning:** refusal behaviour, security robustness, data handling, tool-use constraints, and domain-specific safeguards.

Post-training does not make a model infallible. Reward misspecification, preference bias, benchmark leakage, distribution shift, and reward hacking remain concerns.

### 5.6 Inference optimisation and deployment

After training, model serving requires memory and latency optimisation. Common techniques include quantization (FP8, INT8, INT4 and other formats), KV-cache management, batching, continuous batching, tensor/pipeline/expert parallelism, speculative decoding, prompt caching, context compression, model routing, and hardware-specific kernels. Quantization reduces memory and can improve throughput but may degrade quality or stability depending on model, task and quantisation method.

A production deployment also requires model/version pinning, API compatibility, fallbacks, rate limits, privacy controls, tenant isolation, monitoring, cost accounting, incident response, and rollback. Model retirement is a real operational concern: providers change versions and deprecate endpoints. The system must be tested against actual workloads before a migration.

### 5.7 Why a model is not an assistant

A model predicts outputs from inputs. An assistant additionally needs:
- identity and authenticated user context;
- permission-aware tool access;
- durable conversation and task state;
- retrieval and knowledge sources;
- memory with provenance, correction and deletion semantics;
- planners, schedulers and workflow engines;
- external API/device integrations;
- action confirmation and reversibility;
- observability, evaluation and audit trails;
- security controls against prompt injection and data exfiltration.

A large context window is not durable memory. RAG is not learning. Tool use is not guaranteed execution. A generated action is not evidence that an action succeeded.

## 6. AI industry landscape (status snapshot, 7 December 2026)

This is a vendor/model landscape snapshot, not an endorsement or a claim that one model is best. Release status and model names are changing quickly.

| Organisation / ecosystem | Verified current examples or direction | Strategic relevance to JARVIS | Evidence / caveat |
|---|---|---|---|
| OpenAI | GPT-6 family, reasoning and multimodal capabilities, computer-use and agent tooling, safety/system-card programme | General reasoning, multimodal assistant, tool and computer use | Official developer docs and safety materials; performance must be benchmarked on project tasks |
| Anthropic | Claude Fable 5.2 / Mythos 5.2, Sonnet 5.5, Opus 5.5, Haiku 5.5; system cards document capabilities and safety evaluations | Long-context reasoning, coding, tool use, computer use, safety evaluation | Official system-card index; verify model access and regional availability |
| Google DeepMind / Google | Gemini 4 family; Gemini Robotics 2.5, Robotics ER 2, On-Device 2; Genie 3 world models; Gemma open models | Multimodal understanding, real-time interaction, robotics, world models, on-device | Official model catalogue and robotics reports; robotics performance claims are task-specific |
| Meta | Muse Wonder, Muse Spark 1.3, Muse Image/Video, SAM 3, DINOv3, embodied-agent research | Personal agent, visual perception, segmentation, open research ecosystem | Meta reports and product pages; proprietary and open components differ |
| xAI | Grok 4.3 surfaced as generally available through Amazon Bedrock | Frontier reasoning and long-context tool use | Vendor/partner claims; verify direct API availability, terms and independent performance |
| DeepSeek | V4 Pro / V4.1 Flash family and a wider application API suite; R1 research on RL-based reasoning | Cost-competitive reasoning, open technical disclosures, web/file/voice APIs | Official API changelog and technical paper; model/API variants and lifecycle must be checked |
| Alibaba / Qwen | Qwen4-35B-A3B announced 4 Dec 2026 as an open-weight MoE model; Qwen3.7 family remains documented | Open-weight model choice, multimodal/agentic models, regional deployment | Official Model Studio release page; licensing and hardware requirements must be verified for each checkpoint |
| Mistral | Mistral Large 4, Voxtral 3, Voxtral Transcribe 3, multimodal embeddings, Robostral Navigate, Le Chonk, Mistral Studio | European model provider, voice, retrieval, agentic workflows, embodied navigation | Official release index; public preview is not the same as GA |
| NVIDIA | Nemotron 3/3.5 families, open model and dataset stack, NeMo training/RL, inference tooling | GPU/edge infrastructure, open models, robotics and long-running agents | Technical reports and product claims; licensing varies by checkpoint |
| Amazon AWS | Nova 2 Lite, Nova 2.5 Sonic, multimodal embeddings, Bedrock model ecosystem | Hosted inference, speech, agent services, deployment and operational tooling | Official Nova docs and release notes; model and region availability vary |
| Microsoft | MAI-Thinking-1, MAI image, voice and transcription model families through Foundry | Enterprise distribution, cloud deployment, speech, reasoning and image | Official Microsoft Foundry announcement and lifecycle documentation |
| Cohere | Command A+ (MoE; vision, reasoning, tool use, multilingual), Transcribe | Enterprise/RAG, multilingual, private and sovereign deployment | Official docs state Apache 2.0 for Command A+; verify exact model card and terms |
| ByteDance Seed | Seed2.1 Pro/Turbo and Seed2.0; multimodal and agent-oriented models | Strong Asian model ecosystem, agentic productivity and multimodal understanding | Official Seed portfolio and release notes; reported benchmarks are provider-run |
| IBM | Granite 4.2 language/reasoning models, speech, vision, embedding and Guardian families | Enterprise, document intelligence, governance, smaller deployable models | Official IBM Research release and model selector |
| Apple | Third-generation Apple Foundation Models, on-device and Private Cloud Compute variants | On-device privacy, OS integration, personal assistant and speech experiences | Official Apple ML research; not a general third-party model API portfolio |
| Hugging Face / open ecosystem | Millions of public models/datasets/spaces; model hosting, training, evaluation and inference ecosystem | Discovery, open weights, data and model reproducibility | Hugging Face ecosystem statistics are platform-reported and should be treated as such |
| Specialist providers | Speech, image/video, embeddings, reranking, OCR, time-series, forecasting, safety and robotics specialists | Use specialist models where they outperform a general model on a bounded task | Compare measured latency, quality, license, privacy and operational burden |

### 6.1 Open weights versus open source

“Open model” is an imprecise label. A release may provide:
- weights only;
- weights plus architecture/configuration;
- inference code;
- training code;
- training data or data recipes;
- evaluation code and results;
- permissive or restricted licensing.

Open weights enable local deployment and adaptation but do not necessarily make the training corpus, recipe, or data provenance open. Licences may impose use, attribution, redistribution, or scale restrictions. The legal and operational meaning must be checked model by model.

Hugging Face’s November 2026 ecosystem report describes more than three million public models and one million datasets on the Hub and reports strong open-model progress in coding, tool use, and robotics data. These are useful ecosystem indicators, not independent proof of model quality or “open-source” compliance.

## 7. Technical domains required for a real-world JARVIS-class system

### 7.1 Speech and real-time interaction

A natural voice assistant may use either a cascade (ASR → language model → TTS) or a native audio model. Cascades can be modular and easier to inspect; end-to-end speech models can reduce latency and preserve conversational cues but may be harder to debug and constrain. Full-duplex interaction adds barge-in, turn-taking, interruption handling, diarisation, echo cancellation, noise suppression, streaming, voice activity detection, and real-time scheduling.

A practical system needs wake-word or push-to-talk policy, local mute, visible recording state, speaker verification only where appropriate, transcript review, and explicit rules for when audio is retained. Voice identity is not authentication by itself.

### 7.2 Vision, video, spatial and sensor fusion

Vision-language models can describe images, read screens, interpret diagrams, detect objects, and answer questions about video. They do not automatically provide robust tracking, calibrated geometry, depth, object permanence, or reliable state estimation. A physical assistant needs camera calibration, depth or stereo where appropriate, pose estimation, SLAM, object tracking, sensor fusion, uncertainty representation, and a safe response when perception is ambiguous.

### 7.3 Retrieval, knowledge graphs and memory

RAG retrieves external evidence at inference time; it does not change model weights. A robust knowledge layer may combine relational databases, document stores, vector search, graph databases, time-series stores, object storage, and event logs. Memory should distinguish episodic events, semantic facts, preferences, task state, and procedural knowledge. Every stored fact needs source, timestamp, confidence, scope, expiry, and correction/deletion semantics.

Vector similarity is not truth. Knowledge graphs help represent entities and relations but require schema design, entity resolution, provenance, and conflict management. A memory subsystem can be poisoned by malicious content or contaminated tool output; memory is a security boundary.

### 7.4 Agent orchestration and tool execution

An agent loop typically cycles through model inference, tool selection, tool execution, observation, state update, and a stop/continue decision. Multi-agent designs can partition work but add communication overhead, coordination failure, correlated errors, and permission complexity. A large number of agents is not evidence of better performance.

Tools should be narrow, typed, least-privilege, auditable and idempotent where possible. Read and write capabilities should be separated. Consequential actions should require policy checks and, where appropriate, human confirmation. The runtime must verify actual tool results rather than infer success from the model’s prose.

MCP is an emerging protocol for connecting model hosts to tools and context. Its specification explicitly highlights consent, data privacy, tool safety, and the fact that protocol-level support does not itself enforce every security principle. A2A and related agent interoperability work should be evaluated as evolving standards, not assumed to be universally adopted.

### 7.5 Planning, decision theory and world models

LLM reasoning is useful for decomposing tasks and generating candidate plans. Reliable action requires state estimation, constraints, scheduling, search, formal methods where suitable, domain solvers, uncertainty tracking, and execution monitoring. Causal inference asks what changes under intervention; language-model correlation is not causal identification. A world model predicts how an environment evolves under actions and observations; a text model’s ability to describe a scene is not evidence of a calibrated world model.

### 7.6 Robotics and physical autonomy

Robotics adds control theory, kinematics, dynamics, manipulation, navigation, grasping, tactile sensing, safety-rated hardware, real-time systems, simulation, teleoperation, and fault handling. Vision-language-action (VLA) models connect perception and language to action policies. They are promising but do not eliminate the need for low-level control, safety interlocks, task-specific validation, and physical risk analysis.

Google DeepMind’s Gemini Robotics 2.5 (November 2026) reports evaluation across more than 200 tasks and a Mercedes/Apptronik proof-of-concept success rate. Those are vendor-reported results for specific platforms and tasks, not a general guarantee of safe home robotics. Stanford’s 2026 AI Index notes that humanoid deployment remains concentrated in pilots and structured settings, with uncertainty about broad adoption and unstructured home environments.

### 7.7 Edge, cloud and hardware

The system may combine:
- local CPU/GPU/NPU for wake-word, privacy-sensitive perception, local control and small models;
- workstation or home server for larger local models, retrieval, orchestration and media processing;
- cloud inference for frontier reasoning, large multimodal tasks and elastic capacity;
- device controllers and embedded microcontrollers for deterministic physical actions.

GPU/accelerator choice is driven by memory bandwidth, VRAM, interconnect, supported kernels, quantization, power, thermal limits, software ecosystem, cost and availability. Edge inference reduces some network and data exposure but constrains model size and throughput. Cloud inference offers capability and scale but creates availability, privacy, latency, recurring cost and vendor-dependence risks.

### 7.8 Security, safety and governance

An assistant with personal context and tools is an attractive target. Threats include prompt injection, indirect prompt injection, tool misuse, identity and privilege abuse, memory poisoning, data exfiltration, insecure inter-agent communication, supply-chain compromise, unexpected code execution, cascading failures, rogue agents, and human trust exploitation.

OWASP’s 2026 Top 10 for Agentic Applications includes goal hijack, tool misuse, identity/privilege abuse, agentic supply-chain vulnerabilities, unexpected code execution, memory/context poisoning, insecure inter-agent communication, cascading failures, human-agent trust exploitation, and rogue agents. These map directly to JARVIS-like capabilities.

The EU AI Act’s consolidated 2026 text and NIST AI RMF/GenAI Profile provide governance references. Standards do not replace threat modelling, security engineering, privacy review, safety cases, or product-specific legal advice. In the Netherlands/EU, data protection, AI Act obligations, cybersecurity rules, product safety, radio/device rules and sector-specific regulation may all be relevant depending on what the system actually does.

## 8. MCU-to-industry capability mapping

| MCU capability | Real-world building blocks | State of practice | Main gap / risk |
|---|---|---|---|
| Natural voice conversation | Streaming ASR/TTS or native audio model, dialogue manager, interruption control | Commercially available | Latency, diarisation, reliability, privacy, hallucinations |
| Contextual personal assistant | LLM + retrieval + user profile + memory + calendar/email/files integrations | Available in bounded domains | Cross-domain correctness, stale or poisoned memory |
| Long-term memory | Event store, relational/graph DB, vector retrieval, explicit user correction | Technically feasible | Memory accuracy, provenance, deletion, privacy |
| Multimodal scene understanding | Vision-language models, video models, sensors, tracking | Strong but task-dependent | Spatial precision, temporal consistency, hidden context |
| Computer operation | Computer-use models + isolated browser/desktop runtime | Available for bounded workflows | Prompt injection, irreversible actions, brittle UI changes |
| Tool/API orchestration | Typed function calling, MCP, workflow engines, policy layer | Mature enough for production with controls | Authorization and tool-result verification |
| Proactive assistance | Event triggers, calendars, sensors, rules, prediction | Feasible in narrow cases | False positives, overreach, consent, notification fatigue |
| Strategic planning | Reasoning model + planner/search + state store + validators | Useful in bounded tasks | Long-horizon drift, model error compounding |
| Tactical analysis | Real-time sensors + perception + decision support | Available in specialised settings | High-stakes reliability and human oversight |
| Smart building/vehicle control | IoT/BMS APIs, deterministic controllers, device identity and safety interlocks | Mature automation with AI overlay | Fragmented protocols, cyber-physical safety |
| Humanoid physical assistant | VLA + robot platform + low-level control + simulation/teleop | Early commercial pilots/research | Dexterity, reliability, safety, cost, generalisation |
| Self-improving AI | Feedback collection, offline evaluation, controlled fine-tuning/RL | Feasible under governance | Uncontrolled online learning is unsafe and difficult to validate |
| Human-level general intelligence | No known engineering recipe | Unsolved | No credible basis to promise MCU-level generality |

## 9. Candidate system patterns (alternatives, not architecture decisions)

1. **Cloud-first assistant:** frontier model APIs, hosted memory and tools, strong identity/policy layer. Advantages: high capability and lower local hardware burden. Risks: privacy, network dependency, recurring costs, vendor lock-in.
2. **Local-first assistant:** open-weight models on local GPU/NPU, local retrieval and device integrations. Advantages: data control and offline operation. Risks: model capability, hardware cost, maintenance, local security.
3. **Hybrid routed assistant:** local small models for fast/private tasks; cloud frontier models for complex reasoning; specialist speech/vision models; deterministic services for control. Advantages: flexible capability/cost/privacy trade-offs. Risks: orchestration complexity and consistency.
4. **Specialist subsystem architecture:** separate speech, vision, retrieval, planning, automation and robotics components behind explicit contracts. Advantages: replaceability and observability. Risks: integration effort and cross-module error propagation.
5. **Single multimodal foundation model plus tools:** one strong model for perception and dialogue, with tools and policy enforcement around it. Advantages: simpler user experience and fewer handoffs. Risks: opaque failure modes, tool security, model dependence.

None of these patterns is selected or approved. A decision requires project requirements, threat model, hardware inventory, workload benchmarks, privacy constraints, and measured cost/latency.

## 10. Evaluation strategy

A JARVIS-like system must be evaluated as a system, not just as a model. Build a task suite from actual intended workflows and score:

- task success and partial completion;
- factual accuracy and source correctness;
- tool-call validity and verified execution;
- permission compliance and refusal correctness;
- prompt-injection resistance;
- memory precision/recall, provenance and correction behaviour;
- voice latency, interruption handling and transcription error;
- visual localisation and tracking accuracy;
- planning quality, recovery and constraint satisfaction;
- physical task success, collision/force limits and emergency stop;
- privacy leakage, retention and deletion behaviour;
- availability, recovery, observability and rollback;
- total cost per successful task, not just token price.

Use deterministic tests where possible, adversarial red-team suites, held-out scenarios, shadow mode, staged rollouts, human review for high-impact actions, and regression testing on every model/runtime change. Benchmark scores are useful filters, not substitutes for representative end-to-end tests.

## 11. Preliminary engineering conclusions

1. **Do not try to train a frontier model from scratch as the first JARVIS milestone.** Training frontier models requires data, compute, research teams and infrastructure on a scale that is not justified for an application-level assistant. Existing models, specialist models, retrieval, tools and controlled adaptation are the practical starting point.
2. **Do not equate fine-tuning with memory.** Fine-tuning changes weights; memory stores user-specific facts and events; retrieval supplies external evidence; these solve different problems.
3. **Do not give a language model direct unrestricted control of physical actuators.** Use deterministic controllers, capability-based permissions, hard interlocks, bounded commands, independent safety monitors and verified execution.
4. **Do not let the assistant silently change its own goals, permissions or production weights.** Learning should be staged, evaluated, versioned and reversible.
5. **Do not make model choice from leaderboard rank alone.** Evaluate on real tasks, latency, cost, tool use, robustness, license, data policy, deployment, lifecycle and failure recovery.
6. **Treat privacy, security, and authority as core system architecture, not a final polish step.**
7. **The MCU’s biggest technical leap is integration and autonomy, not merely model size.** A JARVIS-class system is a compound software-and-hardware platform.

## 12. Repository and project boundary

This document is a research artefact only. It does not change MethaneX implementation or establish that a design is approved.

The earlier PR #217 remains a draft research baseline and is not accepted. PR #214 remains a separate draft implementation effort; the previously recorded independent-review and blind-test gates remain unresolved unless fresh evidence says otherwise. PR #171 remains archived and is not revived. No PR is merged by this research work. The repository audit must be refreshed from the live repository before making any claim about current implementation, test, or review state.

## 13. Unresolved research questions

- What is the definitive MCU continuity policy for legacy Marvel Television, X-Men multiverse stories, animated branches, and alternate realities?
- Which named and unnamed AI systems appear in every MCU screen project through 7 December 2026?
- What are the exact on-screen capabilities and limits of each assistant, drone fleet, android, robot, and AI infrastructure system?
- Which VisionQuest entities are genuinely independent AIs versus programs, simulations, embodied personas, or network endpoints?
- What model and agent capabilities are demonstrably reliable over long horizons, rather than only on benchmark tasks?
- Which open-weight model licences permit the intended commercial/private deployment and derivative tuning?
- What hardware and inference budget would support low-latency voice, vision and tool use locally?
- What is the required privacy model for audio/video, personal memory, files, home devices and external services?
- Which robotics tasks are actually required, and which should remain out of scope?
- What repository capabilities are implemented, tested, independently verified, or missing today?

## 14. Selected source register

### MCU and fictional systems

1. Disney D23, “MCU Robot Roundup” (18 July 2025): https://d23.com/mcu-robot-roundup/
2. Disney+, “Ultron Gets Inside Vision’s Head In Marvel Television’s VisionQuest” (revised November 2026): https://www.disneyplus.com/explore/articles/marvel-visionquest
3. The Walt Disney Company, “Marvel Television’s VisionQuest: Paul Bettany and James Spader on Vision’s Journey of Self-Discovery” (13 October 2026): https://thewaltdisneycompany.com/news/marvel-television-visionquest-disney-plus/
4. Disney+, *VisionQuest* official series page: https://www.disneyplus.com/en-de/browse/entity-8744ec55-8d14-4631-99b4-c889a2d6013f
5. Marvel Entertainment, *VisionQuest* episode 1 official video description: https://www.youtube.com/watch?v=ZlO_TW2_Ca8
6. Marvel, *Agents of S.H.I.E.L.D.* season 4 finale preview mentioning AIDA (15 May 2017): https://www.marvel.com/articles/tv-shows/plans-hatch-in-marvel-s-agents-of-s-h-i-e-l-d-season-finale-previews
7. Marvel, *Loki* episode guide and official character connections: https://www.marvel.com/tv-shows/loki/1/episode-2/
8. Rising Sun Pictures / Computer Graphics World, “Rising Sun Pictures helps bring back Miss Minutes for Season 2 of Marvel’s Loki” (12 December 2023): https://www.cgw.com/Press-Center/Web-Exclusives/2023/Rising-Sun-Pictures-helps-bring-back-Miss-Minute.aspx
9. Perception, Griot concept/design production notes (31 January 2023): https://www.youtube.com/watch?v=gZYqPy-5Few
10. Sony Pictures, *Spider-Man: Brand New Day* official film page: https://www.sonypictures.com/movies/spidermanbrandnewday
11. Entertainment Weekly, Naomi Watts’ E.V. role in *Spider-Man: Brand New Day*: https://ew.com/naomi-watts-spider-man-brand-new-day-ev-role-tom-holland-reunion-12033995
12. The Walt Disney Company, “Ryan Coogler on the Ambition Driving Marvel Television’s Ironheart” (24 June 2025): https://thewaltdisneycompany.com/news/ryan-coogler-ironheart/
13. Forbes, “Marvel’s Ironheart Reimagines AI Through A Black Girl’s Lens” (27 June 2025): https://www.forbes.com/sites/timekatounsel/2025/06/27/marvels-ironheart-reimagines-ai-through-a-black-girls-lens/
14. Wikipedia, “Features of the Marvel Cinematic Universe” — discovery index only; not primary canon evidence: https://en.wikipedia.org/wiki/Features_of_the_Marvel_Cinematic_Universe
15. Marvel Cinematic Universe Wiki, “Category:Artificial Intelligence” — discovery index only: https://marvelcinematicuniverse.fandom.com/wiki/Category:Artificial_Intelligence

### Model training and research

16. Vaswani et al., “Attention Is All You Need” (2017): https://arxiv.org/abs/1706.03762
17. Kaplan et al., “Scaling Laws for Neural Language Models” (2020): https://arxiv.org/abs/2001.08361
18. Hoffmann et al., “Training Compute-Optimal Large Language Models” (Chinchilla, 2022): https://arxiv.org/abs/2203.15556
19. Ouyang et al., “Training language models to follow instructions with human feedback” (InstructGPT/RLHF, 2022): https://arxiv.org/abs/2203.02155
20. Rafailov et al., “Direct Preference Optimization: Your Language Model is Secretly a Reward Model” (2023): https://arxiv.org/abs/2305.18290
21. DeepSeek-AI, “DeepSeek-R1 incentivizes reasoning in LLMs through reinforcement learning” (Nature, 17 September 2025): https://www.nature.com/articles/s41586-025-09422-z
22. Zhao et al., “A Survey of Large Language Models” (updated 18 March 2026): https://arxiv.org/abs/2303.18223
23. Hugging Face Transformers, fine-tuning documentation: https://huggingface.co/docs/transformers/training
24. Hugging Face Transformers, quantized fine-tuning / QLoRA documentation: https://huggingface.co/docs/transformers/main/quantization/finetune

### Industry and current model landscape

25. Stanford HAI, “The 2026 AI Index Report”: https://hai.stanford.edu/ai-index/2026-ai-index-report
26. OpenAI, computer-use API guide: https://developers.openai.com/api/docs/guides/tools-computer-use
27. OpenAI, Agents SDK guide: https://developers.openai.com/api/docs/guides/agents/sdk
28. Anthropic, model system cards index (including November 2026 cards): https://www.anthropic.com/system-cards
29. Google DeepMind, model cards catalogue: https://deepmind.google/models/model-cards/
30. Google DeepMind, “Gemini Robotics 2.5 accelerates real-world general dexterity” (10 November 2026): https://deepmind.google/blog/gemini-robotics-2-5-accelerates-real-world-physical-intelligence/
31. Meta AI, research and model portfolio: https://ai.meta.com/research/
32. Alibaba Cloud, model releases and updates (updated 4 December 2026): https://www.alibabacloud.com/help/en/model-studio/newly-released-models
33. DeepSeek API, application API changelog (13 November 2026): https://api-docs.deepseek.com/updates/
34. Mistral, latest releases: https://mistral.ai/news/
35. NVIDIA, Nemotron 3 Ultra technical report: https://research.nvidia.com/labs/nemotron/Nemotron-3-Ultra/
36. Amazon, Nova model portfolio: https://aws.amazon.com/nova/models/
37. Microsoft, new MAI models in Foundry (2 June 2026; updated 12 August 2026): https://techcommunity.microsoft.com/blog/azure-ai-foundry-blog/new-mai-models-in-microsoft-foundry-across-text-image-voice-and-speech/4524632
38. Cohere, Command A+ model documentation: https://docs.cohere.com/docs/command-a-plus
39. ByteDance Seed, Seed2.1 model portfolio: https://seed.bytedance.com/en/seed2_1
40. IBM Research, Granite 4.2 release (25 August 2026): https://research.ibm.com/blog/introducing-granite-4-2
41. Apple Machine Learning Research, third-generation Foundation Models (8 June 2026): https://machinelearning.apple.com/research/introducing-third-generation-of-apple-foundation-models
42. Hugging Face, “State of Open Source on Hugging Face: Fall 2026” (30 November 2026): https://huggingface.co/blog/huggingface/state-of-os-hf-fall-2026
43. MLCommons, “Where the Industry Is Investing: MLPerf Inference v6.1” (17 September 2026): https://mlcommons.org/2026/09/chairs-mlperf-inference-v6-1/

### Agents, security, standards and governance

44. Model Context Protocol, 2026-07-28 specification: https://github.com/modelcontextprotocol/modelcontextprotocol/blob/main/docs/specification/2026-07-28/index.mdx
45. OWASP GenAI Security Project, Top 10 for Agentic Applications 2026: https://genai.owasp.org/top-10-for-agentic-applications-2026/
46. NIST, AI Risk Management Framework: Generative AI Profile (NIST AI 600-1): https://www.nist.gov/publications/artificial-intelligence-risk-management-framework-generative-artificial-intelligence
47. European Union, consolidated AI Act, Regulation (EU) 2024/1689 (version 27 July 2026): https://eur-lex.europa.eu/eli/reg/2024/1689
48. ISO/IEC 23894:2023, AI risk management guidance: https://www.iso.org/standard/77304.html

---

## 15. Limitations and next research tranche

This dossier is a substantial expansion, not a declaration that all relevant MCU scenes and all AI-industry developments have been exhausted. The most important remaining work is a screen-by-screen MCU audit, an episode-by-episode *VisionQuest* and *Ironheart* audit, a separate continuity map for legacy Marvel Television and multiverse branches, and deeper technical source work across speech, multimodal training, world models, robotics, memory, agent security, and hardware.

The current-model table is a date-stamped landscape snapshot. It should be refreshed against each provider’s live model catalogue and lifecycle page before any selection. Pricing, regional access, terms, retention, rate limits, and hardware requirements are not inferred where the provider has not disclosed them.

The next repository audit must be based on a fresh checkout/state inspection. No current implementation claim should be inferred from this research document alone.


---

# Research Addendum A — December 2026 industry verification and empirical capability limits

**Addendum date:** 7 December 2026  
**Purpose:** Correct and extend the first landscape snapshot with model releases and technical evidence verified during the subsequent source pass. The model market changes quickly; this addendum supersedes older model-name examples where newer official documentation is available.

## A1. Current frontier and open-weight model snapshot

The provider landscape is now more diverse than the US-only frontier narrative. The current competition includes US, Chinese, European, and other regional model developers, plus infrastructure firms and specialist labs. The latest model or product surfaced in official sources is listed below. “Latest surfaced” means the newest release or product explicitly located in this research pass, not a guarantee that no newer private or limited-preview model exists.

| Provider | Latest surfaced model/product as of 7 Dec 2026 | Architecture / modality facts disclosed | Availability / openness notes |
|---|---|---|---|
| OpenAI | GPT-6.2 Astra and Sol (official page update 17 Nov 2026) | GPT-6 family; frontier reasoning, computer/browser use, coding, cyber and professional work | Proprietary. GPT-6 Astra rollout and safety claims are provider-reported; check the current system card and API model list. |
| Anthropic | Claude Fable 5.2 and Mythos 5.2 (Nov 2026), plus Haiku 5.5 / Sonnet 5.5 / Opus 5.5 | Proprietary frontier language/reasoning models with published system cards | Proprietary; the system-card index is the strongest public source for dated capability/safety disclosures. |
| Google DeepMind | Gemini 4 Audio Live / Live Translate (model card updated 2 Dec 2026), Gemini 4 Neon / Hydrogen / Carbon, Gemini Robotics 2.5, Genie 4 | Multimodal, speech, robotics, world-model and science families | Proprietary service models plus Gemma open models; modality-specific cards must be checked. |
| Meta Superintelligence Labs | Muse Wonder / Muse Wonder Full (Oct 2026), Muse Spark 1.3, Muse Image / Muse Video | Personal/professional agentic models, multimodal reasoning, image/video generation | Product models are not automatically open-weight. Do not infer Llama-family licensing from Meta’s previous open releases. |
| xAI | Grok 4.3 (reported available through AWS Bedrock, June 2026) | Long-context reasoning and tool-use claims | Proprietary; verify the direct xAI API catalogue and terms separately from Bedrock access. |
| DeepSeek | DeepSeek V4.1 Flash (10 Sep 2026) | 552B MoE; 8B active parameters for input and 16B for output; native visual understanding; Causal Encoder–Decoder architecture | API availability is verified; open-weight status and deployment rights must be checked against the exact checkpoint/release. |
| Alibaba / Qwen | Qwen4-35B-A3B (4 Dec 2026) | 35B total / about 3B active sparse MoE; 1M-token context; visual understanding | Official Alibaba Cloud release page calls it the open-source version; exact licence and weight distribution should be checked before commercial use. |
| Mistral | Mistral Large 4 (weights released after public preview), Voxtral 3, Voxtral Transcribe 3, Mistral Multimodal Embed / Clipstral | Large 4: approximately 1.05T total, 52B active, 1.6B vision encoder, 1M context; Voxtral for speech; Clipstral for image/video/text retrieval | Large 4 uses the Mistral Ecosystem Open-Weight licence (modified MIT); a separate commercial licence is required for a Model-as-a-Service offering. Voxtral 3 was public preview at time of source. |
| Tencent | Hy4 (released Nov 2026; preceded by an August preview) | Official preview: 770B total / 49B active, >1M context; Hy4 adds visual understanding and long-horizon agent tasks | Open-weight release announced; inspect the exact weights, system card and licence rather than relying on “open-source” marketing wording. |
| Moonshot AI | Kimi K3.1 Pro (24 Oct 2026) and Kimi K3 (16 Jul 2026) | K3.1 Pro described as 3T-parameter-class with 1M context; K3 described as 2.8T, natively multimodal | Proprietary API/product availability; parameter counts are provider-published and do not reveal active parameter count or full training recipe. |
| Baidu | ERNIE 5.5 Flash Preview (11 Nov 2026), ERNIE 5.1 GA, ERNIE 5.0 | ERNIE 5.0: 2.4T unified multimodal autoregressive model trained from scratch across text/image/video/audio; ERNIE 5.5 Flash Preview advertises 1M context | Preview/GA status differs by model; benchmark claims are provider-published. |
| Z.ai | GLM-5.4 (23 Nov 2026) | Loop Transformer: shared layers are iterated to increase computational depth without proportionally increasing parameters; coding/agentic focus | Model API status varies; Z.ai states open weights are planned after safety hardening, so do not treat GLM-5.4 as currently open-weight. |
| MiniMax | MiniMax M2.5 (12 Feb 2026) | RL-trained agentic/coding/productivity model; provider reports hundreds of thousands of complex environments | API/product release; benchmark claims need independent reproduction. |
| StepFun | Step 3.5 Flash (12 Feb 2026) | Sparse MoE, 196B total / 11B active; multi-token prediction; open model release | Open model; verify exact licence and checkpoint revision. |
| Aleph Alpha | Bienenelfe 1.1 (23 Nov 2026) | Sovereign/open-weight model; sparse-attention efficiency work | Open-weight release; confirm licence, supported tasks and deployment package. |
| NVIDIA | Nemotron 3 Ultra / Nemotron 3.5 family | Nemotron 3 Ultra: 550B total / 55B active hybrid Mamba-Attention MoE; 20T text tokens; SFT, RLVR and multi-teacher on-policy distillation; 1M context | Open checkpoints, datasets and recipes are provided for Nemotron 3 Ultra; licence is checkpoint-specific. |
| Amazon | Nova 2 Lite, Nova 2 Pro preview, Nova 2 Sonic / Nova 2.5 Sonic and multimodal embeddings | Reasoning, speech-to-speech, multimodal embeddings, 1M context for selected models | Proprietary AWS service; model/region and preview/GA status vary. |
| Microsoft | MAI-Thinking-1, MAI-Image families, MAI-Voice-1, MAI-Transcribe-1 / 1.5 | Reasoning, image generation, speech synthesis and transcription | Microsoft Foundry service portfolio; lifecycle status and retirement dates matter. |
| Cohere | Command A+ (May 2026), Transcribe | 218B total / 25B active sparse MoE, image+text input, tool use, 48 languages | Command A+ model docs state Apache 2.0 weights; verify the precise model card and deployment terms. |
| ByteDance Seed | Seed2.1 Pro/Turbo and Seed2.0; Seed2.0 Lite multimodal | Agentic productivity, coding, document/video understanding; Seed2.0 Lite is described as omni-modal | Commercial API/product availability; benchmark claims are vendor-run unless independently validated. |
| IBM | Granite 4.2, Granite 4.1 language/vision/speech/embedding/Guardian families | Small dense language models, speech, document vision, embeddings, guardrails | Several models are Apache 2.0; check each checkpoint and card. |
| Apple | Third-generation Apple Foundation Models (AFM 3 family) | 3B dense on-device model; 20B sparse on-device model activating 1–4B; server models on Private Cloud Compute | Integrated Apple platform family; not a generally downloadable third-party model family. |
| AI21 Labs | Jamba 2 (Jan 2026) | SSM-Transformer hybrid; 3B and 52B total / 12B active MoE variants | Apache 2.0 model family, per AI21 announcement. |
| Hugging Face / open ecosystem | 3M+ public models, 1M+ datasets, 1.5M Spaces reported by the Hub in Nov 2026 | Model/dataset hosting, inference, training, evaluation, community research | Platform ecosystem, not a single model provider. Hub popularity is not a quality metric. |

### A1.1 Important interpretation

The frontier is not a single leaderboard. Providers optimise for different combinations of:
- general reasoning and instruction following;
- coding and software engineering;
- tool calling and agentic execution;
- multimodal perception and generation;
- speech and real-time interaction;
- context length and long-horizon work;
- cost per successful task and inference throughput;
- local/private deployment and data sovereignty;
- domain-specific performance and regulatory constraints.

Parameter count must be separated into **total parameters**, **active parameters per token**, and **resident/loaded weights**. MoE models can have trillion-scale total weights but use a much smaller active subset for a token. That improves compute efficiency but creates memory, routing, communication and serving complexity.

## A2. Concrete examples of how current models are actually trained

The following disclosures are unusually useful because they expose parts of the training recipe rather than only naming a model family.

### A2.1 NVIDIA Nemotron 3 Ultra

NVIDIA’s technical report states that Nemotron 3 Ultra has 550B total and 55B active parameters, uses a hybrid Mamba-Attention MoE architecture, and was pretrained on 20T text tokens. The pretraining schedule split the corpus into 15T tokens for broad diversity/domain coverage and 5T tokens of higher-quality material to refine accuracy. The report describes NVFP4 pretraining, 1M-context extension, supervised fine-tuning, unified RL with verifiable rewards across reasoning/agentic/code/safety/usability/chat environments, more than ten specialist teacher models, and multi-teacher on-policy distillation. It also releases base, post-trained and quantized checkpoints plus data and recipes.

This is a concrete example of the modern pipeline:
1. pretraining corpus construction and staged mixture;
2. large-scale distributed pretraining;
3. context-length extension;
4. supervised instruction/task tuning;
5. RL against multiple environment/reward types;
6. specialist teacher models;
7. student distillation from generated trajectories;
8. quantized serving and inference optimisation.

NVIDIA reports high throughput relative to selected comparison models, but the report itself shows that benchmark accuracy varies by task and that throughput comparisons use different serving stacks for some baselines. These results should be treated as vendor measurements, not universal hardware-neutral facts.

### A2.2 IBM Granite 4.1 / 4.2

IBM describes a staged training philosophy that prioritises data quality and progressive refinement rather than only increasing raw data volume. Granite 4.1’s language models were trained on approximately 15T tokens, beginning with broad pretraining and progressively annealing toward higher-quality technical, scientific and mathematical data. IBM also releases specialist models for speech, vision, embeddings and Guardian safety detection.

This supports a key point: an enterprise assistant does not need every capability to be concentrated in one giant model. A portfolio of small, task-specific models can reduce inference cost and provide clearer operational boundaries.

### A2.3 Apple Foundation Models 3

Apple’s 2026 technical disclosure describes a family with both on-device and server models. AFM 3 Core Advanced is a 20B sparse model activating 1–4B parameters depending on the request. Its unusual deployment strategy stores the full model weights in flash and loads selected expert weights into DRAM; a lightweight dense block selects experts at the prompt level and periodically reselects them. The design is explicitly optimised for Apple silicon and Private Cloud Compute.

This is a useful counterexample to the assumption that “local AI” means simply putting a conventional dense model entirely into GPU memory. On-device inference can require model architecture, memory hierarchy, scheduling and OS integration to be co-designed.

### A2.4 DeepSeek V4.1 Flash

DeepSeek describes a 552B MoE model with 8B active parameters for input and 16B for output, using a Causal Encoder–Decoder architecture and native visual understanding. DeepSeek also reports a KV-cache footprint reduction to one quarter of HBM and one eighth of SSD storage relative to its previous generation. This illustrates that the economics of an agent are not just parameter count or per-token price: prompt caching, KV-cache size, tool-turn count and long-running session state can dominate total cost.

### A2.5 ERNIE 5.0

Baidu describes ERNIE 5.0 as a 2.4T unified multimodal model trained from scratch with text, image, video and audio mapped into a shared token space and trained through a unified next-group-of-tokens prediction objective. This is a distinct design from a language-only backbone with separate modality adapters. The claim is a vendor disclosure; detailed reproducibility and external validation are separate questions.

### A2.6 Mistral Large 4

Mistral describes Large 4 as a natively multimodal, 1.05T total / 52B active MoE with a 1.6B vision encoder and 1M context. The weights were released after the initial preview under a modified MIT-style Mistral Ecosystem Open-Weight licence. The licence is permissive for many uses but requires a separate commercial licence for businesses operating a Model-as-a-Service offering. “Open-weight” therefore does not mean “no conditions.”

### A2.7 Qwen4-35B-A3B

Alibaba’s 4 December 2026 model release describes a 35B total / approximately 3B active MoE model with a 1M context window and visual understanding. The exact model card, training data, licence, quantization variants and hardware requirements still need to be inspected before any deployment conclusion.

## A3. The practical model lifecycle, in engineering order

| Stage | Work performed | Critical controls / failure modes | Outputs |
|---|---|---|---|
| 1. Problem definition | Define target capabilities, languages, modalities, users, environment, latency and safety constraints | Ambiguous objectives; benchmark proxy mismatch | Model/system specification |
| 2. Data rights and provenance | Collect licensed/public/consented data; record origin and permitted use | Copyright, privacy, consent, PII, jurisdiction, provenance loss | Source manifests and policy decisions |
| 3. Ingestion and parsing | Parse text, code, images, video, audio, tables and structured data | Parser errors, hidden prompt injection, malformed data, OCR errors | Normalised examples |
| 4. Filtering and curation | Remove duplicates, spam, low-quality, harmful or irrelevant content; balance data mixture | Over-filtering, distribution bias, data leakage, benchmark contamination | Curated training mixtures |
| 5. Tokenisation/encoding | Convert text to tokens and non-text modalities to learned representations | Tokenizer inefficiency, language imbalance, temporal/spatial information loss | Token IDs and modality tensors |
| 6. Architecture and initialisation | Choose dense, MoE, hybrid, state-space, multimodal, diffusion, VLA or specialist architecture | Architecture/serving mismatch, poor scaling, memory bottlenecks | Initialised model |
| 7. Pretraining | Optimise predictive or modality-specific objectives at scale | Training instability, compute waste, data contamination, catastrophic bias | Base checkpoint |
| 8. Continued pretraining | Extend context, add domain data or modalities, adapt to new distributions | Forgetting, domain overfitting, loss of general capabilities | Adapted base checkpoint |
| 9. SFT | Train on instruction-response demonstrations, tool traces, coding examples, task formats | Low-quality synthetic data, style imitation without competence | Instruction-tuned model |
| 10. Preference optimisation | RLHF, RLAIF, DPO or related preference methods | Reward misspecification, preference bias, sycophancy | Preference-aligned checkpoint |
| 11. Reinforcement learning | Optimise against verifiers, simulators, tools, code tests or human feedback | Reward hacking, exploitative shortcuts, simulator mismatch | Task-specialised policy |
| 12. Distillation | Transfer capabilities from teacher models to smaller/cheaper students | Teacher errors, loss of diversity, overfitting to teacher style | Student model |
| 13. Safety evaluation | Test misuse, prompt injection, autonomy, cyber/bio risks, privacy and refusal | Coverage gaps, eval gaming, rare high-impact failures | Safety report and mitigations |
| 14. Packaging | Quantize, compile, shard, package tokenizer/config and runtime | Numerical drift, unsupported kernels, licensing mismatch | Deployable artefacts |
| 15. Serving | Route, batch, cache, stream, schedule and scale inference | Tail latency, outages, cache leakage, cost spikes | API/on-device service |
| 16. Product integration | Connect tools, retrieval, memory, identity, devices and UI | Privilege escalation, tool-result trust, integration defects | Assistant/system |
| 17. Evaluation and monitoring | Test live task success, drift, cost, safety, latency and regressions | Distribution shift, silent failures, metric gaming | Telemetry and release gates |
| 18. Maintenance | Version, patch, retrain, deprecate, migrate, rollback and delete | Model retirement, supply-chain compromise, stale memory | Controlled lifecycle |

### A3.1 Four different forms of adaptation

| Technique | Changes model weights? | Persistent user-specific information? | Typical use | Main limitation |
|---|---|---|---|---|
| Prompt engineering / context assembly | No | Only while included in context | Instructions, examples, temporary task state | Context length, prompt injection, no durable learning |
| RAG / retrieval | No | Data is stored outside model weights | Ground answers in files, knowledge bases and live data | Retrieval misses, stale documents, source conflicts |
| Fine-tuning / LoRA / QLoRA | Yes (full or adapter weights) | Not inherently | Change task behaviour, domain vocabulary, output format | Cost, forgetting, data quality and eval burden |
| Reinforcement learning | Yes | Not inherently | Optimise behaviour from reward signals and environments | Reward hacking, instability, hard-to-specify objectives |
| External memory | No, unless combined with training | Yes, in an external store | Remember facts/events/preferences and task history | Poisoning, privacy, incorrect updates and deletion complexity |

A robust personal assistant normally needs explicit memory and retrieval before it needs to fine-tune a base model on private personal data. Private user memory should not silently become global training data.

## A4. Empirical limits: what the benchmarks actually say

The 2026 Stanford AI Index is a broad, useful benchmark snapshot, but its technical chapter is largely reporting 2025 and early-2026 performance. It must not be presented as a December 2026 live leaderboard.

### A4.1 Computer and web agents

- OSWorld is a real desktop environment with 369 tasks across operating systems and applications. The Stanford report records a leading model score of 66.3% against a 72.35% human baseline in the report’s comparison window.
- WebArena tests long-horizon web tasks and checks whether the target state was actually achieved. The AI Index reports 74.3% success against a 78.2% human baseline in early 2026.
- These results show major progress, but also demonstrate why “can use a browser” is not equivalent to reliable unattended computer operation. Benchmarks do not cover every website, login flow, payment, account state, irreversible action, or adversarial prompt-injection scenario.

### A4.2 Physical robotics

- The AI Index reports robots succeed in only about 12% of real household tasks, while simulated RLBench manipulation reaches 89.4%.
- In the 2025 BEHAVIOR-1K held-out evaluation, the leading team’s full task success rate was 12.4%; the Q-score was about 26%, indicating partial progress but poor full completion.
- Humanoid company milestones are still dominated by structured pilots and future-tense claims. Industrial pilot hours do not establish safe, general home assistance.

### A4.3 Benchmark quality and deployment gap

A 2026 open-access review of 15 agent benchmarks found that none of the reviewed benchmarks integrated security or safety into their primary scoring, none included cost-efficiency in their primary evaluation protocol, and 13/15 relied exclusively on binary success measures. This is a serious problem for a JARVIS-class system: a benchmark can report a completed task even when the path was unsafe, expensive, brittle, unauditable or outside the user’s authorization.

### A4.4 Video and world-model evidence

The AI Index notes that modern video models are beginning to display zero-shot behaviours related to visual reasoning and physical dynamics, but specialised systems still outperform them on most individual tasks. VBench-2.0 scores for tested models in early 2026 remained below 67%, and complex stories and consistent object/scene dynamics remained difficult. Visual realism is not proof of a physically correct, action-conditioned world model.

## A5. Expanded industry map: companies, layers and ecosystems

The industry should be understood as a stack of interacting markets, not as a contest between chatbots.

### A5.1 Frontier and general-purpose model labs

OpenAI, Anthropic, Google DeepMind, xAI, Meta Superintelligence Labs, DeepSeek, Alibaba/Qwen, Moonshot/Kimi, Z.ai/GLM, Mistral, Baidu/ERNIE, Tencent/Hunyuan, ByteDance Seed, MiniMax, StepFun, IBM, Cohere, AI21, Aleph Alpha, NVIDIA and Amazon all contribute models, infrastructure, deployment products or research. Their commercial terms, openness and capabilities vary widely.

### A5.2 Specialist model and application layers

- **Speech/audio:** ElevenLabs, Deepgram, AssemblyAI, Cartesia, OpenAI, Google, Amazon, Microsoft, IBM, Mistral Voxtral and other speech labs.
- **Image/video generation:** Google Veo/Imagen, OpenAI Sora and image models, Meta Muse Image/Video, Runway, Kling, Seedance, Luma, Black Forest Labs/FLUX, Stability AI and other diffusion/video developers.
- **Vision/OCR/document intelligence:** Google, Microsoft, IBM Granite Vision/Docling, Mistral OCR/vision, Qwen vision, PaddleOCR, specialist document parsing firms.
- **Embeddings/reranking/search:** Cohere, Voyage AI, Jina, BGE/BAAI, Nomic, mixedbread, Mistral Multimodal Embed, provider-native embedding APIs.
- **Agent platforms and harnesses:** OpenAI Agents SDK/API, Anthropic tool use/managed agents, Google Agent Development Kit and Agent Platform, Microsoft Agent Framework, LangGraph, LlamaIndex, Haystack, CrewAI, AutoGen, OpenClaw and other open agent harnesses.
- **Data and vector/graph stores:** PostgreSQL/pgvector, Redis, Qdrant, Milvus, Weaviate, Chroma, Pinecone, Elasticsearch/OpenSearch, Neo4j, Memgraph, DuckDB, ClickHouse and relational/event-store systems.
- **Model serving/inference:** vLLM, SGLang, TensorRT-LLM, llama.cpp, Ollama, TGI, MLX, ONNX Runtime, Triton, Ray Serve, Kubernetes and provider-hosted endpoints.
- **Training and fine-tuning:** PyTorch, JAX, Megatron-LM, NeMo, torchtune, Axolotl, Unsloth, TRL, PEFT, DeepSpeed, FSDP, Ray, Modal and managed cloud training.
- **Evaluation/observability:** MLflow, Weights & Biases, Arize/Phoenix, LangSmith, Braintrust, Galileo, Ragas, DeepEval, OpenTelemetry, custom trace/replay systems, MLCommons and benchmark suites.
- **Robotics/embodied AI:** Google DeepMind Robotics, NVIDIA GR00T/Nemotron, Physical Intelligence, Figure, Apptronik, Boston Dynamics, Unitree, AgiBot, 1X, Sanctuary AI, Skild AI, Covariant, Dexterity, Toyota Research Institute, NEURA Robotics, Fourier, UBTECH and other regional robotics companies.
- **Accelerators and data-centre infrastructure:** NVIDIA GPUs, AMD Instinct, Intel accelerators, Google TPU, AWS Trainium/Inferentia, Microsoft Maia, Cerebras, Groq, Tenstorrent, SambaNova, d-Matrix, Etched, high-speed networking, HBM, storage and liquid cooling.
- **Cloud and neocloud:** AWS, Azure, Google Cloud, CoreWeave, Nebius, Lambda, Crusoe and regional sovereign-cloud providers.

### A5.3 Open ecosystems and research infrastructure

Hugging Face’s November 2026 report states that the Hub hosts over 3M public models, 1M datasets and 1.5M Spaces. It reports rapid growth in agent-related Spaces and robotics datasets. These figures are platform measurements, not an audit of every model’s quality, licence, data provenance or safety.

Open-source/open-weight infrastructure is essential because it permits reproducible evaluation, local deployment, quantization, adapter training, fine-tuning and community inspection. However, each release must be checked for:
- model weights;
- training code;
- training dataset and provenance;
- evaluation code and test data;
- model card/system card;
- licence and usage restrictions;
- supported inference runtimes;
- known safety limitations;
- provenance and supply-chain integrity.

### A5.4 Model licensing and openness

“Open source,” “open weight,” “open model,” “source available,” and “free API” are not synonyms. A model may expose weights while withholding data and training recipes; it may permit modification but restrict hosted competing services; it may be free to download but expensive to run. The Mistral Large 4 licence illustrates why deployment mode matters: the provider describes the weights as open and permits broad use, while requiring a separate licence for Model-as-a-Service operation.

## A6. Industry evidence: current examples that illuminate architecture

| Example | What it demonstrates | What it does not prove |
|---|---|---|
| Apple AFM 3 | Model, hardware memory hierarchy, OS and privacy cloud can be co-designed | That a similar local model can run efficiently on arbitrary hardware |
| NVIDIA Nemotron 3 Ultra | Pretraining, SFT, RLVR, teacher models, distillation, quantization and inference optimisations form a full model lifecycle | That its vendor benchmark comparisons generalise to every task/hardware |
| DeepSeek V4.1 Flash | MoE and asymmetric encoder/decoder active parameters; KV-cache economics matter | That a large total parameter count implies frontier performance in all domains |
| Mistral Large 4 | Large open-weight MoE, multimodality, model licensing and sovereign deployment | That open weights automatically mean unrestricted commercial API hosting |
| ERNIE 5.0 | Unified multimodal autoregressive training is a real industry direction | That a unified model necessarily outperforms modular systems on every modality |
| Meta Muse | Personal agent products are being built around model + tools + user experience, not only raw model APIs | That “personal superintelligence” marketing is a verified capability level |
| Google Gemini Robotics | Generalist VLA and embodied reasoning are advancing | That current robots can reliably handle unstructured domestic tasks |
| ElevenLabs Realtime | Real-time speech-to-speech can bundle speech recognition, turn-taking, LLM and speech synthesis into one agent interface | That the user’s device and home network will meet advertised latency or quality |
| Tencent Hy4 / Kimi K3 / Qwen4 | Strong frontier and open-weight development is distributed globally | That one provider’s benchmark ranking can be compared directly with another’s without protocol matching |

## A7. Updated conclusions from the second source pass

1. **The frontier is now globally distributed.** The current landscape includes major US, Chinese, European and regional providers. A JARVIS research programme must not assume a single-country vendor stack.
2. **The model frontier is increasingly multimodal and agent-oriented.** Models are trained and packaged for voice, vision, video, tool use, coding, long context and environment interaction.
3. **Training recipes are diverging.** Dense Transformers, MoE, hybrid state-space/attention, looped architectures, unified multimodal models, diffusion and VLA approaches coexist.
4. **Open weights are increasingly competitive but not uniform in openness.** The actual licence, data transparency, training code and safety disclosures are more important than a marketing label.
5. **Inference architecture matters as much as model architecture.** KV-cache, active parameters, memory movement, batching, speculative decoding, model routing and device placement determine whether an assistant feels responsive and is affordable.
6. **Agent evaluation is still structurally weak.** Many public benchmarks measure task completion without safety, cost, permission adherence, maintainability or recovery.
7. **Physical JARVIS remains much farther away than voice-and-tool JARVIS.** The household robotics gap is still severe.
8. **A personal assistant should not continuously modify its own production weights.** Memory, retrieval, explicit feedback and controlled offline adaptation are safer and more testable.

## A8. Additional sources for this addendum

49. OpenAI, “GPT-6 Astra: A new generation of intelligence” (updated 17 November 2026): https://openai.com/index/gpt-6-astra/
50. Anthropic, model system cards index (latest entries November 2026): https://www.anthropic.com/system-cards
51. Google DeepMind, model cards catalogue (Gemini 4 Audio updated 2 December 2026): https://deepmind.google/models/model-cards/
52. Meta, “Introducing Muse Spark: Scaling Towards Personal Superintelligence” (8 April 2026): https://ai.meta.com/blog/introducing-model-meta-superintelligence-labs
53. Meta, current Muse product and model portfolio: https://ai.meta.com/tools/muse/
54. DeepSeek, “Introducing DeepSeek-V4.1-Flash: smarter, faster, more efficient” (10 September 2026): https://www.deepseek.com/en/news/deepseek-v4-1-flash/
55. Alibaba Cloud, Qwen4-35B-A3B release entry (4 December 2026): https://www.alibabacloud.com/help/en/model-studio/newly-released-models
56. Mistral, “Mistral Large 4 (Le Chonk) is now open weight” (October 2026): https://mistral.ai/news/mistral-large-4-oss/
57. Mistral, Mistral Large 4 model card: https://docs.mistral.ai/models/mistral-large-4
58. Mistral, release notes (Voxtral 3, Voxtral Transcribe 3, Clipstral, GLM-5.4 availability): https://docs.mistral.ai/resources/release-notes
59. Tencent, “Tencent Launches Hy4” (4 November 2026): https://www.tencent.com/tencent-launches-hy4-joining-the-ranks-of-the-worlds-leading-open-source-ai-models/
60. Moonshot AI, Kimi K3.1 Pro model portfolio: https://www.moonshot.ai/
61. Baidu ERNIE, current research/product portfolio (ERNIE 5.5 Flash Preview, 11 November 2026): https://ernie.baidu.com/research/
62. Z.ai, “GLM-5.4: Toward Generalized Coding with Our First Loop Transformer” (23 November 2026): https://z.ai/blog/glm-5.4?lang=en
63. MiniMax, “MiniMax M2.5: Built for Real-World Productivity” (12 February 2026): https://www.minimax.io/news/minimax-m25
64. StepFun, “Step 3.5 Flash” (12 February 2026): https://static.stepfun.com/blog/step-3.5-flash/
65. Aleph Alpha, newsroom (Bienenelfe 1.1, 23 November 2026): https://aleph-alpha.com/en/news/
66. AI21 Labs, “Introducing Jamba 2” (8 January 2026): https://www.ai21.com/blog/introducing-jamba2/
67. Stanford HAI, “Technical Performance” chapter of the 2026 AI Index: https://hai.stanford.edu/ai-index/2026-ai-index-report/technical-performance
68. Stanford HAI, 2026 AI Index Technical Performance PDF (OSWorld, WebArena, robotics, video and reasoning): https://hai.stanford.edu/assets/files/ai_index_report_2026_chapter_2_technical.pdf
69. Kehkashan et al., “From benchmarks to deployment: a comprehensive review of agentic AI evaluation” (24 April 2026): https://doi.org/10.1007/s10462-026-11571-0
70. Han et al., “Learning to remember: advances in memory mechanisms for large language models” (9 November 2026): https://link.springer.com/article/10.1007/s44336-026-00044-1
71. Shi, “Continual Learning of Large Language Models: A Comprehensive Survey” (20 November 2025): https://doi.org/10.1145/3735633
72. “Vision-Language-Action Models for Embodied Artificial Intelligence: A Comprehensive Survey” (26 August 2026): https://doi.org/10.1002/rob.70340
73. “UltraHorizon: Benchmarking Agent Capabilities in Ultra Long-Horizon Scenarios” (ICML 2026): https://proceedings.mlr.press/v306/luo26ai.html
74. ElevenLabs, “Introducing Eleven Realtime” (20 October 2026): https://elevenlabs.io/blog/realtime
75. ElevenLabs, “Introducing Eleven v4” (28 September 2026; updated 23 November): https://elevenlabs.io/blog/eleven-v4
76. ElevenLabs, changelog for Eleven Realtime and v4 model support: https://elevenlabs.io/docs/changelog
77. Hugging Face, “State of Open Source on Hugging Face: Fall 2026” (30 November 2026): https://huggingface.co/blog/huggingface/state-of-os-hf-fall-2026
78. IBM Research, “Introducing the IBM Granite 4.1 family of models” (29 April 2026): https://research.ibm.com/blog/granite-4-1-ai-foundation-models
79. Apple Machine Learning Research, “Introducing the Third Generation of Apple’s Foundation Models” (8 June 2026): https://machinelearning.apple.com/research/introducing-third-generation-of-apple-foundation-models
80. NVIDIA, Nemotron 3 Ultra technical report (June 2026): https://research.nvidia.com/labs/nemotron/Nemotron-3-Ultra/
81. Amazon, Nova models: https://aws.amazon.com/nova/models/
82. Cohere, Command A+ model card and specifications: https://docs.cohere.com/docs/command-a-plus
83. Baidu, “ERNIE 5.0: A 2.4 Trillion-Parameter Unified Multimodal Foundation Model” (6 February 2026): https://ernie.baidu.com/blog/posts/ernie5.0/
84. Tencent, “Tencent Releases and Open-Sources Tencent Hy4 preview” (28 August 2026): https://www.tencent.com/tencent-releases-and-open-sources-tencent-hy4-preview/
85. OpenAI, computer-use API guide: https://developers.openai.com/api/docs/guides/tools-computer-use
86. OWASP, Top 10 for Agentic Applications 2026: https://genai.owasp.org/top-10-for-agentic-applications-2026/


## A9. Model catalogue corrections from the live documentation check (7 December 2026)

The following corrections supersede any older “latest surfaced” labels above:

- **xAI:** Grok 4.7 is now listed as the current frontier model in xAI’s developer pricing/model documentation and AWS’s Bedrock model catalogue. Grok 4.6 and 4.3 remain listed, but Grok 4.3 should not be described as the latest xAI model.
- **Alibaba / Qwen:** Alibaba Cloud’s live model catalogue now lists both **Qwen4-Max** (hosted flagship) and **Qwen4-35B-A3B** (open-source/sparse-MoE release), alongside Qwen3.8, Qwen3.7 and related series. Qwen4-35B-A3B is currently shown as deployed in China (Beijing) for the open-source model, while other hosted variants have different regional support. The exact region, licence and checkpoint matter.
- **Amazon:** The current voice model should be called **Nova 2.5 Sonic** (GA announcement 5 October 2026), not merely Nova 2 Sonic. It is a speech-to-speech model supporting real-time turn-taking, speech/text within a session, asynchronous tool calls, seven languages and a 256K context window according to AWS.
- **Cohere:** The Command A+ model card explicitly lists a sparse MoE architecture, 218B total / 25B active parameters, text and image inputs, and Apache 2.0 availability for open-source deployment.
- **Anthropic:** The November 9, 2026 announcement identifies Claude Fable 5.2 and Claude Mythos 5.2 as the same underlying model with different cybersecurity/biology safeguards. This is a useful reminder that safety policy and deployment configuration can create distinct product variants from the same underlying weights.
- **Mistral:** Large 4 weights have been released under the Mistral Ecosystem Open-Weight licence; it is not merely an announced future weight release. Mistral’s own page says the licence permits use, modification, fine-tuning and commercialisation, while requiring a separate licence for Model-as-a-Service offerings.
- **Z.ai:** GLM-5.4’s November 23 research announcement describes a Loop Transformer and states that open weights are planned after safety hardening. Do not list it as open-weight today unless a later release is verified.
- **DeepSeek:** V4.1 Flash is live through the DeepSeek API and has a Hugging Face technical report/checkpoint link; the public announcement says open-source inference support and deployment options are being expanded. Check the exact checkpoint licence rather than assuming API availability equals open weights.

These details are time-sensitive. They should be refreshed again before procurement or architecture selection.

### Additional primary documentation

87. xAI developer pricing/model documentation (Grok 4.7, 4.6 and 4.3): https://docs.x.ai/developers/pricing
88. AWS Bedrock xAI model catalogue: https://docs.aws.amazon.com/en_en/bedrock/latest/userguide/model-cards-xai.html
89. AWS, “Grok 4.6 is now available in Amazon Bedrock” (21 September 2026): https://aws.amazon.com/blogs/machine-learning/xais-grok-4-6-is-now-available-in-amazon-bedrock/
90. Alibaba Cloud, current recommended text-generation and visual-understanding models: https://www.alibabacloud.com/help/en/model-studio/text-generation-model/
91. Alibaba Cloud, Qwen4-35B-A3B model information: https://www.alibabacloud.com/help/en/model-studio/qwen4-35b-a3b
92. AWS, “Announcing Amazon Nova 2.5 Sonic with improved reasoning for voice agents” (5 October 2026): https://aws.amazon.com/about-aws/whats-new/2026/10/amazon-nova-2.5-Sonic/
93. Cohere, Command A+ model card: https://docs.cohere.com/docs/command-a-plus
94. Anthropic, “Claude Fable 5.2 and Claude Mythos 5.2” (9 November 2026): https://www.anthropic.com/claude-fable-and-mythos-5-2
95. Mistral, “Mistral Large 4 (Le Chonk) is now open weight”: https://mistral.ai/news/mistral-large-4-oss/
96. Z.ai, “GLM-5.4: Toward Generalized Coding with Our First Loop Transformer” (23 November 2026): https://z.ai/blog/glm-5.4?lang=en


---

# Research Addendum B — MCU catalogue corrections and continuity expansion

**Addendum date:** 7 December 2026  
**Purpose:** Add newly verified MCU AI instances and correct the initial inventory where a series or film uses more than one AI system.

## B1. Additional AI systems and artificial beings surfaced in the expanded MCU audit

| Entity / system | First relevant screen appearance | Classification | Evidence and continuity treatment |
|---|---|---|---|
| **TRVOR** | *Ironheart* (2025) | Riri Williams’ initial suit/personal AI assistant | **B.** The Chicago Sun-Times reports that Riri asks her “wonky AI assistant TRVOR” to direct her home. This is separate from N.A.T.A.L.I.E., which Riri builds later. Add both to the catalogue. |
| **N.A.T.A.L.I.E.** | *Ironheart* (2025) | Personal AI / memorialised digital persona | **A/B.** Disney+ episode 2 synopsis says Riri’s new AI dredges up painful memories; Apple TV describes it as an uncanny manifestation of her deceased best friend Natalie. The emotional/identity framing is explicit, but the technical mechanism is not. |
| **E.V.** | *Spider-Man: Brand New Day* (2026) | Peter Parker’s personally created AI assistant | **B.** Naomi Watts confirms the role; Sony’s official page confirms the film and its MCU placement. E.V. is distinct from Stark’s E.D.I.T.H. and from K.A.R.E.N. |
| **Sibyl** | *Agents of S.H.I.E.L.D.* season 6–7 (2019–2020) | Chronicom Predictor; digital mind and predictive AI system | **B.** Episode dialogue and secondary reporting identify her as the Predictor who reads the Time Streams and calculates possible futures. Her body is destroyed and she later persists in a computer/power-grid environment, builds new Hunter bodies, and coordinates a synthetic fleet. This is a high-value predictive-agent case. |
| **Time Stream** | *Agents of S.H.I.E.L.D.* season 6–7 | Predictive information system / branching-future model | **B.** Used by Sibyl to evaluate possible outcomes and guide Chronicom strategy. It is not necessarily a general AI itself; treat it as a predictive engine and data/decision substrate. |
| **Chronicoms** | *Agents of S.H.I.E.L.D.* season 4 onward | Sentient synthetic species with humanoid bodies and digital minds | **B.** The series describes them as partially synthetic humanoids; Enoch explicitly identifies as a sentient Chronicom. They are artificial life forms, not simply conventional software agents. Include anthropologists, Hunters and other variants separately from ordinary robot categories. |
| **Enoch** | *Agents of S.H.I.E.L.D.* season 5 onward | Sentient Chronicom / embodied synthetic person | **B.** He identifies himself as a sentient Chronicom and has a persistent identity, social relationships and self-directed goals. Do not reduce him to a humanoid assistant or a standard AI model. |
| **Chronicom Hunters** | *Agents of S.H.I.E.L.D.* seasons 6–7 | Synthetic autonomous agents / infiltrator androids | **B.** They can wear human faces, adapt tactics, impersonate agents, and act under Chronicom command. The series distinguishes them from Chronicom anthropologists such as Enoch. |
| **Phil Coulson LMD** | *Agents of S.H.I.E.L.D.* season 4 and season 7 | Humanlike android carrying a reconstructed/digital Coulson persona | **B.** An LMD with Coulson’s memories/personality; later becomes a sentient digital/robotic continuation in the story. Treat memory continuity and personhood as open narrative questions, not established technical facts. |
| **AIDA / Aida 2.0** | *Agents of S.H.I.E.L.D.* season 4 (2016–2017) | AI that becomes an embodied android | **A/B.** Marvel’s season-finale material and the series establish AIDA as a central AI antagonist. Her emergence of sentience is explicitly contrasted by showrunner commentary with Ultron’s much faster emergence. |
| **The Framework** | *Agents of S.H.I.E.L.D.* season 4 | Persistent virtual environment / simulated world | **A/B.** AIDA and Radcliffe create an immersive simulated reality populated by digital reconstructions of people. Distinguish the simulation platform, the AI that controls it, and the uploaded human minds within it. |
| **The Superior’s android bodies** | *Agents of S.H.I.E.L.D.* season 4 | Remotely controlled android bodies linked to Anton Ivanov | **B.** AIDA gives Ivanov artificial bodies after his original body is severely damaged; Ivanov later controls multiple bodies. This is remote embodiment/teleoperation, not independent AI. |
| **Sleeper Mechs** | *Agents of S.H.I.E.L.D.* season 5 | Robot bodyguards / combat mechs | **B/C.** Used as guards and enforcers; their independent intelligence is not established. Keep them separate from Chronicom Hunters and LMDs. |
| **K.E.V.I.N.** | *She-Hulk: Attorney at Law* (2022) | Meta-fictional droid / machine interface | **A/B.** Digital Domain’s VFX release calls K.E.V.I.N. a droid. The show frames it as a meta-narrative authority. It is canon as a story device, but not a meaningful real-world AI design reference. |
| **The Handler** | *VisionQuest* (2026) | Tactical AI / networked system | **B/U.** Episode recaps report that E.D.I.T.H. hacks a tactical AI called the Handler. Until primary episode/production material is directly inspected, keep the confidence grade below J.A.R.V.I.S./F.R.I.D.A.Y./E.D.I.T.H. |
| **The Client** | *VisionQuest* (2026) | Unknown networked entity | **U.** Communicates through devices and city infrastructure. Available episode recaps do not establish that the Client is an AI; it may be a human operator using networked systems. Do not count as an AI yet. |
| **Proto-One** | *VisionQuest* (2026) | Nanotechnology / distributed machine system | **B/U.** Episode recaps describe millions of nanites designed to help humans. Nanites are not automatically AI. The report should track this as AI-adjacent technology until adaptive control or independent decision-making is demonstrated. |
| **J.I.M. / Jim Hammond** | *VisionQuest* (2026) | Early synthetic-human project | **B/U.** The series references the first synthetic man and a Stark file naming Jim Hammond. Do not import the full comic-book origin into MCU continuity without direct evidence. |

### B1.1 Important correction: Ironheart has two distinct AI assistants

The initial report mentioned N.A.T.A.L.I.E. but omitted TRVOR. This was incomplete. TRVOR is Riri’s earlier, somewhat unreliable AI assistant; N.A.T.A.L.I.E. is a later system/persona built around her deceased friend Natalie Washington. Their relationship to Riri, their design goals, and the ethical boundary between memory simulation and identity reconstruction must be analysed separately.

### B1.2 Important correction: the Agents of S.H.I.E.L.D. AI corpus is much larger than AIDA and LMDs

AIDA and LMDs are only the best-known elements. The broader legacy Marvel Television corpus includes:
- Radcliffe’s Framework and its digital inhabitants;
- AIDA’s transition from programmed assistant to self-directed embodied antagonist;
- the Superior’s remotely controlled android bodies;
- Sleeper Mechs;
- Chronicoms as a synthetic species;
- Enoch as a sentient embodied synthetic person;
- Chronicom Hunters as adaptive infiltrator agents;
- Sibyl as a digital Predictor;
- the Time Stream as a predictive engine;
- Phil Coulson’s LMD and later digital/robotic continuation.

This material is relevant to AI architecture, identity, simulated worlds, synthetic agents, digital continuity, predictive decision systems, and adversarial autonomy. It belongs in an extended MCU/Marvel Television corpus, but should remain labelled as legacy television continuity rather than silently merged into a narrow Marvel Studios film-only canon.

## B2. MCU chronology of major AI and artificial-system appearances

This is a first-pass chronology of prominent, named or narratively consequential systems. It is not a complete list of every unnamed robot or background computer.

| Release year | Project | AI / artificial system introduced or materially developed | Continuity note |
|---|---|---|---|
| 2008 | *Iron Man* | J.A.R.V.I.S.; DUM-E; U; robotic workshop infrastructure | Mainline MCU |
| 2010 | *Iron Man 2* | Hammer Drones; expanded Stark suit automation | Mainline MCU; drones are remotely controlled, not proven general AI |
| 2012 | *The Avengers* | Life-Model Decoys referenced as a S.H.I.E.L.D. concept; J.A.R.V.I.S. infrastructure | Mainline MCU |
| 2013 | *Iron Man 3* | Iron Legion; automated suit fleet; Veronica/Hulkbuster deployment system | Mainline MCU |
| 2014 | *Captain America: The Winter Soldier* | Arnim Zola’s digitised continuation; Project Insight predictive algorithm | Mainline MCU |
| 2015 | *Avengers: Age of Ultron* | Ultron; Ultron Sentries; second Iron Legion; J.A.R.V.I.S. matrix integrated into Vision; F.R.I.D.A.Y. | Mainline MCU |
| 2016 | *Captain America: Civil War* | F.R.I.D.A.Y. tactical pattern analysis and suit support; Vision’s embodied autonomy | Mainline MCU |
| 2016–2017 | *Guardians of the Galaxy Vol. 2* / *Thor: Ragnarok* | Mainframe; Beerbot 5000 | Mainline MCU |
| 2016–2017 | *Agents of S.H.I.E.L.D.* season 4 | AIDA; LMDs; Framework; Superior’s android bodies; simulated human identities | Legacy Marvel Television continuity |
| 2017 | *Spider-Man: Homecoming* | K.A.R.E.N. suit assistant | Mainline MCU |
| 2017–2020 | *Agents of S.H.I.E.L.D.* seasons 5–7 | Enoch; Chronicom Hunters; Chronicom synthetic society; Sibyl; Time Stream; Coulson LMD | Legacy Marvel Television continuity; later-season branching timeline must be tracked |
| 2019 | *Captain Marvel* | Kree Supreme Intelligence | Mainline MCU |
| 2021 | *Loki* | Miss Minutes; Time-Keeper android decoys; TVA automation and timeline surveillance | Mainline MCU / multiverse |
| 2021 | *WandaVision* | White Vision; S.W.O.R.D. reconstruction and memory restoration | Mainline MCU |
| 2022 | *She-Hulk: Attorney at Law* | K.E.V.I.N. droid | Mainline MCU; meta-fiction category |
| 2022 | *Black Panther: Wakanda Forever* | G.R.I.O.T. | Mainline MCU |
| 2023 | *Guardians of the Galaxy Vol. 3* | Mainframe and Ravager systems | Mainline MCU |
| 2024 | *Deadpool & Wolverine* | Sentinels and legacy-universe automated systems | X-Men legacy universe / multiverse branch |
| 2025 | *Ironheart* | TRVOR; N.A.T.A.L.I.E. | Mainline MCU |
| 2025 | *The Fantastic Four: First Steps* | H.E.R.B.I.E.; Earth-828 artificial/synthetic technology | MCU multiverse; Earth-828 setting |
| 2026 | *Spider-Man: Brand New Day* | E.V. | Mainline MCU |
| 2026 | *VisionQuest* | J.A.R.V.I.S., F.R.I.D.A.Y., E.D.I.T.H., DUM-E, U, Ultron; Jocasta; J.I.M.; Proto-One; reported Handler system | Mainline MCU |

## B3. Taxonomy: what counts as an MCU AI?

The research should preserve these categories instead of forcing every entry into “AI character”:

1. **Software AI / assistant:** J.A.R.V.I.S., F.R.I.D.A.Y., E.D.I.T.H., K.A.R.E.N., G.R.I.O.T., TRVOR, N.A.T.A.L.I.E., E.V.
2. **Autonomous hostile AI:** Ultron and its distributed control network.
3. **Predictive algorithm / decision system:** Project Insight, Sibyl and the Time Stream.
4. **Digitised human mind / persona:** Arnim Zola, Phil Coulson LMD, N.A.T.A.L.I.E. (identity reconstruction, not necessarily literal mind upload).
5. **Synthetic person / android:** Vision, White Vision, Jocasta, J.I.M. (classification subject to exact episode evidence), LMDs.
6. **Synthetic species:** Chronicoms, including Enoch and Hunters.
7. **Service robot / task automation:** DUM-E, U, H.E.R.B.I.E., Beerbot 5000.
8. **Combat robot / remotely controlled fleet:** Iron Legion, Hammer Drones, Sleeper Mechs, Sentinels.
9. **Institutional avatar / networked agent:** Miss Minutes, K.E.V.I.N.
10. **AI-adjacent or uncertain:** Proto-One nanites, The Handler, The Client, Veronica, Domo ship systems, unnamed TVA infrastructure, Mysterio drones.

### B3.1 Explicit exclusions and boundary cases

- **Domo:** D23 describes Phastos as controlling the Eternals’ starship. No independent Domo AI has been established; do not invent one.
- **The Destroyer:** an enchanted Asgardian automaton, not established AI.
- **Arishem and other Celestials:** living cosmic entities, not artificial intelligence.
- **M.O.D.O.K.:** altered human in an engineered body, not an AI.
- **Sentry / Bob:** human transformed by experimental processes, not an AI.
- **Mysterio’s drones:** networked/remote-control systems; autonomous general AI is unproven.
- **Chitauri/Outrider forces:** biological or alien combatants, not AI.
- **The Client in VisionQuest:** unknown until evidence establishes an artificial identity.
- **A video-game or comic-book AI with the same name as an MCU character:** exclude unless it appears in the MCU continuity being audited.

## B4. Continuity policy for the full MCU inventory

The final catalogue should use at least four separate continuity labels:

- **MCU mainline / Marvel Studios Earth-199999:** core films and Marvel Studios series in the main narrative.
- **MCU multiverse / alternate Earth:** e.g. Earth-828 Fantastic Four setting, X-Men legacy-universe appearances in *Deadpool & Wolverine*, and other branch realities.
- **Legacy Marvel Television / MCU-linked:** e.g. *Agents of S.H.I.E.L.D.*. Its characters and systems are important to the wider MCU research, but the exact relationship to the current Marvel Studios continuity is disputed and later seasons explicitly involve branching timelines.
- **Animated alternate timelines:** *What If...?* and other animated branches must be catalogued separately; do not transfer their AI variants into the mainline timeline.

## B5. Additional sources for MCU Addendum B

97. Disney+, *Ironheart* official episode guide (episode 2 identifies Riri’s new AI): https://www.disneyplus.com/browse/entity-b2b50b9a-a055-4b31-a609-8ec46f3add98
98. Apple TV, *Ironheart* episode descriptions (N.A.T.A.L.I.E. as manifestation of deceased friend): https://tv.apple.com/us/show/ironheart/umc.cmc.a4ebrdzj9ltlt8rn2iqz66s
99. Chicago Sun-Times, Lyric Ross interview describing TRVOR and N.A.T.A.L.I.E. (2 July 2025): https://chicago.suntimes.com/movies-and-tv/2025/07/02/ironheart-lyric-ross-homewood-this-is-us-television-chicago-actors
100. Sony Pictures, *Spider-Man: Brand New Day* official page and MCU timeline placement: https://www.sonypictures.com/movies/spidermanbrandnewday
101. Entertainment Weekly, Naomi Watts confirms E.V. as Peter Parker’s AI (2026): https://ew.com/naomi-watts-spider-man-brand-new-day-ev-role-tom-holland-reunion-12033995
102. Marvel, *Agents of S.H.I.E.L.D.* season 7 time-travel sneak peek (19 May 2020): https://www.marvel.com/articles/tv-shows/deke-shaw-time-travel-marvels-agents-of-shield-season-7-sneak-peek
103. SYFY, *Agents of S.H.I.E.L.D.* recap identifying Sibyl as the Chronicom Predictor (2019): https://www.syfy.com/syfy-wire/agents-of-shield
104. Den of Geek, *Agents of S.H.I.E.L.D.* season 4 recap (AIDA, LMDs, Framework and android duplicates): https://www.denofgeek.com/tv/agents-of-shield-season-4-recap/
105. TVLine, *Agents of S.H.I.E.L.D.* “More LMDs” recap (14 February 2017): https://www.tvline.com/recaps/agents-of-shield-recap-season-4-episode-14-coulson-lmd-daisy-793642/
106. Digital Domain, “From Thanos to She-Hulk: How Digital Domain Brought the MCU’s Latest Superhero (and Attorney) to Life” (7 November 2022): https://www.globenewswire.com/news-release/2022/11/07/2550131/0/en/From-Thanos-to-She-Hulk-How-Digital-Domain-Brought-the-MCU-s-Latest-Superhero-and-Attorney-to-Life.html
107. D23, “Meet the Characters of Marvel Studios’ Eternals” (Phastos controls the Domo): https://d23.com/meet-the-characters-of-marvel-studios-eternals/
108. Nerdist, “Who Are All the MCU AIs in Vision’s Mind in VISIONQUEST?” (13 October 2026): https://nerdist.com/article/visionquest-who-are-mcu-ai-characters-marvel-jarvis-dum-e-friday/
109. 9to5Marvel, *VisionQuest* episode guide and recaps (20–28 October 2026; secondary discovery/episode guide): https://www.9to5marvel.com/visionquest/
110. Vulture, *VisionQuest* episode 4 recap and Jocasta/J.I.M. details (2026): https://www.vulture.com/article/visionquest-recap-episode-4-malware-disney-mcu.html



---

# Research Addendum C — Compute, inference infrastructure, economics and environmental cost

**Addendum date:** 7 December 2026  
**Purpose:** Connect model training and assistant design to the real hardware, data-centre, serving, cost and energy constraints that determine whether a JARVIS-class system is operationally viable.

## C1. The AI compute stack

A modern foundation-model stack spans multiple tightly coupled layers:

1. **Silicon:** GPU, TPU, NPU, custom ASIC and inference accelerators.
2. **Memory:** HBM, GDDR, DDR, SRAM/cache and device-local flash.
3. **Interconnect:** NVLink-class scale-up fabrics, PCIe/CXL, Ethernet/RoCE, InfiniBand and optical networking.
4. **Compute nodes:** multi-accelerator servers, CPU host, NICs, local storage and power delivery.
5. **Cluster fabric:** high-radix switches, topology-aware placement, collective communication and fault isolation.
6. **Storage/data:** object storage, high-throughput checkpoint storage, training shards, datasets and cache layers.
7. **Facility:** power, cooling, water, backup power, physical security and data-centre operations.
8. **Training runtime:** distributed parallelism, compiler, kernels, checkpoint/restart and orchestration.
9. **Inference runtime:** batching, KV-cache management, quantization, scheduling, decoding and model routing.
10. **Product layer:** API, identity, authorization, retrieval, tools, memory, observability and user experience.

A model may be mathematically efficient but operationally unusable if its weight layout, active experts, KV cache, memory bandwidth, interconnect requirements or runtime kernels do not match available hardware.

## C2. Training hardware versus inference hardware

Training and inference have different optimisation targets.

| Dimension | Training | Inference |
|---|---|---|
| Primary objective | Minimise time/cost to reach target model quality | Minimise cost and latency per useful request |
| Dominant operations | Forward + backward passes, optimizer updates, distributed gradient synchronization | Forward passes, attention/KV cache, sampling/decoding, tool turns |
| Memory needs | Weights, gradients, optimizer states, activations, data buffers | Weights, KV cache, activations, batching buffers |
| Parallelism | Data, tensor, pipeline, expert, sequence/context parallelism | Tensor/expert parallelism, continuous batching, disaggregated prefill/decode |
| Workload shape | Large, sustained, highly synchronized jobs | Bursty, heterogeneous, latency-sensitive requests |
| Failure modes | Training divergence, node failures, checkpoint loss, data/optimizer bugs | Tail latency, queueing, cache exhaustion, overload, model/tool timeout |
| Efficiency metrics | Time to target quality, tokens/sec, joules per training token, scaling efficiency | Time-to-first-token, inter-token latency, throughput, joules per request, cost per successful task |

For a JARVIS-like system, inference is the dominant recurring cost after the base model is selected. Training a frontier model from scratch is a separate capital-intensive programme and is not the same as operating a personal assistant.

## C3. Training and inference parallelism

- **Data parallelism:** replicate model weights across devices; each device processes a different batch shard and gradients are synchronized.
- **Tensor parallelism:** split matrix operations and model layers across devices; requires fast device-to-device communication.
- **Pipeline parallelism:** assign groups of layers to different devices and pipeline microbatches through them.
- **Expert parallelism:** distribute MoE experts across devices; routing and all-to-all traffic can become bottlenecks.
- **Sequence/context parallelism:** distribute long input sequences or attention work across devices.
- **Disaggregated serving:** separate prefill (processing the prompt) from decode (generating output), often because they have different compute/memory profiles.
- **Heterogeneous serving:** route requests among different accelerators or models based on latency, cost, modality, privacy and task requirements.

No single parallelism scheme is universally best. A large MoE model may be constrained by expert communication, while a dense model may be limited by memory bandwidth or KV-cache capacity.

## C4. Inference runtime engineering

Open-source serving stacks such as vLLM and SGLang illustrate the current serving frontier.

**vLLM** documents PagedAttention for efficient KV memory management; continuous batching; chunked prefill; prefix caching; CUDA/HIP graphs; quantization support across FP8, INT8, INT4 and newer formats; speculative decoding; optimized attention/MoE kernels; and tensor, pipeline, data, expert and context parallelism.

**SGLang** uses RadixAttention to reuse KV-cache entries across structured generation programs, and combines a Python interface, control flow, continuous batching and a memory pool. This is particularly relevant to agentic workloads that repeat system prompts, tool schemas, long histories and branching multi-step plans.

These techniques change real-world economics:
- Prefix/prompt caching reduces repeated prefill cost.
- KV-cache reuse reduces memory pressure across turns.
- Continuous batching improves accelerator utilisation but may affect tail latency.
- Speculative decoding can reduce generation latency when the draft/target pair is well matched.
- Quantization can reduce memory and cost, but must be evaluated for accuracy, safety and tool-call reliability.
- Disaggregated prefill/decode can improve throughput and scheduling, but adds network and orchestration complexity.

## C5. Hardware ecosystem and vendor concentration

The hardware market is broader than GPUs:

| Layer | Major participants / technologies | JARVIS relevance |
|---|---|---|
| GPU accelerators | NVIDIA Blackwell/Rubin generations; AMD Instinct; Intel Gaudi/Arc Pro; regional accelerator suppliers | General-purpose model training and inference |
| TPU/NPU | Google TPU, Apple Neural Engine, Qualcomm Hexagon, mobile/PC NPUs, AWS Inferentia | Efficient on-device or cloud inference |
| Custom cloud ASIC | AWS Trainium/Inferentia, Google TPU, Microsoft Maia and other internal accelerators | Cost/performance at provider scale |
| Inference ASIC / alternative compute | Groq, Cerebras, Tenstorrent, SambaNova, d-Matrix, Etched and other specialist platforms | Low-latency or high-throughput inference alternatives |
| Memory | HBM, GDDR, DDR, CXL memory and flash | Often a decisive constraint for large models and long contexts |
| Networking | NVLink, InfiniBand, RoCE Ethernet, optical interconnect | Distributed training and multi-GPU inference |
| Systems and cooling | OEM servers, liquid cooling, power delivery, rack-scale integration | Reliability, energy and total cost of ownership |
| Cloud / neocloud | AWS, Azure, Google Cloud, CoreWeave, Nebius, Lambda, Crusoe and regional providers | Hosted model training and inference |

The Stanford AI Index 2026 estimates that U.S. AI data-centre power capacity reached approximately 29.6 GW by Q4 2025. It estimates AI-chip thermal design power at roughly 11.8 GW, with the remaining capacity needed for cooling, networking and other infrastructure. The same report identifies a highly concentrated chip fabrication supply chain, with TSMC manufacturing almost all leading-edge AI chips. These are structural risks for availability, geopolitical resilience and price.

## C6. Benchmarks and procurement evidence

MLCommons’ MLPerf Inference v6.1 (September 2026) recorded 30 submitters and 120 systems, and introduced new tests for agentic inference and multi-turn workloads. This is important because earlier inference benchmarks focused heavily on single-turn model execution, whereas JARVIS-like assistants repeatedly reason, call tools, observe results and continue.

MLPerf Training v6.1 included pretraining and agentic reinforcement-learning workloads. Google Cloud reported 8,192 Ironwood TPUs reaching a specified DeepSeek-V3 training target in 1.70 minutes and 4,096 chips scaling at 96% efficiency; Google also reported an agentic-RL workload on 640 TPUs. These are MLPerf-reported vendor results and should be read with the exact reference checkpoint, quality target, division and system configuration. They are not direct estimates of training a frontier model from scratch.

Procurement should compare:
- throughput at the intended model and context size;
- p50/p95/p99 latency under concurrent requests;
- time-to-first-token and inter-token latency;
- long-context KV-cache capacity;
- model loading and failover time;
- quantization impact;
- tool-call and multimodal performance;
- power at idle and under sustained load;
- cooling and rack/power requirements;
- cost per completed task;
- software support and model compatibility;
- data residency, service terms and support lifecycle.

## C7. Cost model for a JARVIS-class assistant

A useful cost model is not just input tokens × output tokens.

**Total cost of a completed task** should include:

- model input tokens, output tokens and hidden/reasoning tokens where billable;
- cached input versus uncached input;
- number of model turns and tool loops;
- specialist speech, vision, OCR, embedding, reranking and video-model calls;
- retrieval and storage costs;
- browser/computer-use or API execution costs;
- accelerator reservation or local hardware amortisation;
- power, cooling and network;
- observability, tracing and data retention;
- retries, fallback calls and failed tasks;
- human review and operational support.

A long-horizon task may be expensive because it requires many reasoning/tool cycles, even if each individual model call is cheap. A small model with a low success rate can cost more per successful task than a larger model that finishes correctly in fewer turns.

Recommended measurement:
`CostPerSuccess = TotalOperatingCost / VerifiedSuccessfulTasks`

Measure this separately for:
- voice-only interactions;
- document and research tasks;
- coding and computer-use tasks;
- home/building automation;
- proactive event handling;
- robotics and physical actions.

## C8. Latency model

For voice interaction, user-perceived response latency is the sum of:
- audio capture and voice activity detection;
- streaming ASR or native speech encoding;
- network transport;
- context assembly and retrieval;
- model queueing and prefill;
- first generated audio/text token;
- TTS/audio decoding;
- tool execution and any subsequent model turns.

A single model’s “tokens per second” does not capture conversational latency. For an agent, tool execution, browser navigation, external APIs, retrieval and multi-step verification may dominate. Track both **time to first useful response** and **time to verified task completion**.

## C9. Energy and environmental constraints

The 2026 AI Index estimates:
- approximately 29.6 GW of AI data-centre power capacity by Q4 2025;
- around 11.8 GW of AI-chip rated power within that capacity;
- substantial additional power for cooling, networking and supporting systems;
- large growth in training emissions for frontier models, with model-specific estimates carrying uncertainty;
- material water use from data-centre cooling and electricity generation.

The report gives an estimated 2025 training-emissions figure of 72,816 tonnes CO2e for Grok 4. Such estimates depend on assumptions about accelerator utilisation, power mix, facility efficiency and training duration; they are not direct meter readings of every training run. The report also discusses the potential water footprint of inference at large scale.

For a real assistant, local inference is not automatically greener: local hardware may be inefficient at low utilisation. Cloud inference is not automatically greener: it may run on more efficient hardware but creates network, data-centre and workload-allocation costs. Measure energy per successful task and consider utilisation, hardware lifetime, power source, cooling and embodied carbon.

## C10. Infrastructure implications

1. A local JARVIS host should be sized against concurrent modality workloads, not model parameter count alone.
2. A 1M-token context window is not a reason to keep 1M tokens in every prompt. Retrieval and selective context assembly are still necessary.
3. Large MoE models may be economical in active compute but still require substantial memory to store all experts.
4. On-device inference should prioritise wake-word, privacy-sensitive perception, local fallback and deterministic control—not necessarily the most capable reasoning model.
5. Use local controllers and hard safety interlocks for physical devices even if the reasoning model runs in the cloud.
6. Benchmark a hybrid local/cloud configuration against all-local and all-cloud alternatives before choosing.
7. The key procurement metric is cost and energy per verified successful workflow at required latency and safety, not peak FLOPS.

### Additional sources for Addendum C

111. Stanford HAI, “The 2026 AI Index Report” (full report and chapter index): https://hai.stanford.edu/ai-index/2026-ai-index-report
112. Stanford HAI, AI Index 2026 report PDF (compute, infrastructure and energy chapters): https://hai.stanford.edu/assets/files/ai_index_report_2026.pdf
113. Stanford HAI, “Technical Performance” chapter (AI agents, robotics and video): https://hai.stanford.edu/assets/files/ai_index_report_2026_chapter_2_technical.pdf
114. MLCommons, “MLPerf Inference v6.1 Results” (16 September 2026): https://mlcommons.org/2026/09/mlperf-inference-v6-1-results/
115. MLCommons, “Where the Industry Is Investing: MLPerf Inference v6.1” (17 September 2026): https://mlcommons.org/2026/09/chairs-mlperf-inference-v6-1/
116. Google Cloud, MLPerf Training v6.1 TPU and NVIDIA GPU results (16 November 2026; updated 18 November): https://blog.google/innovation-and-ai/infrastructure-and-cloud/google-cloud/training-performance-benchmarks-tpus/
117. vLLM, current documentation (PagedAttention, continuous batching, KV cache, quantization, speculative decoding): https://docs.vllm.ai/en/latest/
118. SGLang, current runtime overview (RadixAttention, KV cache, structured generation): https://docs.nvidia.com/deeplearning/frameworks/sglang-release-notes/overview.html
119. NVIDIA, MLPerf Training v6.0 Blackwell results (16 June 2026; vendor interpretation): https://developer.nvidia.com/blog/nvidia-blackwell-tops-mlperf-training-6-0-with-industry-leading-scale-and-performance/
120. Stanford HAI, “Research and Development” chapter of the 2026 AI Index (data-centre power, emissions and ecosystem): https://hai.stanford.edu/ai-index/2026-ai-index-report/research-and-development
121. Epoch AI / Stanford One Hundred Year Study, “The Scaling Era” (frontier training compute and concentration): https://ai100.stanford.edu/reports/2026-report/deep-dives/deep-dive-two-scaling-era


## B6. Official VisionQuest role clarification

The Disney/Marvel production interview provides a more precise distinction than the earlier shorthand:
- **J.A.R.V.I.S. = security** (and his earlier Stark-wide infrastructure role);
- **F.R.I.D.A.Y. = socialisation** (while D23 separately documents her tactical suit assistance and combat-pattern analysis);
- **E.D.I.T.H. = recreation / game therapy / weapons** within Vision’s MindSpace, while her earlier *Far From Home* role involved Stark’s global network and weaponised drone resources;
- **DUM-E and U = workshop robots** represented as personas in Vision’s programming;
- **Ultron = a separate, superintelligent hostile AI persona** with a backup retained by Vision.

This is evidence about the fictional roles in the series, not a technical breakdown of how the programmes work. It also shows why the comparison must be temporal: the same AI persona can be repurposed in a new host environment.

122. The Walt Disney Company, “Marvel Television’s VisionQuest: Paul Bettany and James Spader on Vision’s Journey of Self-Discovery” (13 October 2026): https://thewaltdisneycompany.com/news/marvel-television-visionquest-disney-plus/


---

# Research Addendum D — MethaneX repository capability and gap audit

**Audit date:** 7 December 2026  
**Audited base:** `main` at `4f07d772beae03c99a8dd58b174201a3aa3074b2`  
**Scope:** Static repository inventory and source inspection. This is not a fresh local build, penetration test, independent architecture review, or runtime acceptance test.

## D1. Repository inventory

At the audited main commit, the recursive Git tree contains **211 tracked files**:
- 167 under `core/` (the C++ cognitive core, implementation and tests);
- 12 under `.github/` (workflows);
- 12 under `docs/`;
- 12 under `engineering/` (agent/coordinator subsystem);
- 4 under `runtime/` (Rust crate);
- 3 under `interfaces/` (TypeScript contracts);
- 1 root README.

The tree contains 48 C++ core test source files and one engineering test source file. There are no Python files, model weight files (GGUF, safetensors, ONNX, PyTorch checkpoints), training datasets, ML training scripts, or model-serving deployment manifests in the audited tree. The Rust crate has a Cargo manifest but no external dependencies. The TypeScript interface folder has no package manifest or application UI.

The core C++ project is a C++20 static library with CMake and CTest. The repository is a software-first cognitive substrate, not yet a full end-user multimodal assistant or embodied robotics platform.

## D2. What is implemented in the audited main source

| Subsystem | Repository evidence | Current interpretation |
|---|---|---|
| Event continuity / memory | `core/cpp/src/memory.cpp`; binary event journal and metadata sidecar; working, episodic, semantic and procedural tiers; recall and salience/confidence metadata | A real persistent event-memory foundation exists. It is not yet a vector database, graph database, external knowledge store or model-based autobiographical memory system. |
| World model | `world_model.cpp`; in-memory fact/relation collections, confidence, observations and disputed facts/relations | A symbolic state/fact representation exists. It is not yet a large-scale temporal knowledge graph or a validated learned world model. |
| Association model | `association_model.cpp`; associations from state changes and co-present facts | Experience-derived association tracking exists. Association is not causal identification. |
| Causal model | `causal_model.cpp`; observes transitions and creates directed links from changed values to other facts in the after-state; bounded simulation | An observational transition heuristic exists. It does not isolate interventions, confounders, selection bias, hidden variables or causal mechanisms. This limitation is explicitly acknowledged in PR #214. |
| Reasoning | `reasoning.cpp`; exact matching over symbolic beliefs and encoded causal links, bounded inference steps, consistency/contradiction checks | A deterministic symbolic inference layer exists. It is not a frontier LLM, open-ended language reasoner, theorem prover, probabilistic graphical model or general intelligence engine. |
| Planning and decisions | `planning.cpp`, `decision.cpp`, `cognitive_cycle.cpp`; candidate-action scoring, goal/constraint context, risk/reversibility/resource factors | A bounded action-selection and planning scaffold exists. It depends on supplied candidate actions and explicit state; it is not a general task planner with arbitrary environment access. |
| Cognitive cycle | `cognitive_cycle.cpp`; observation, ranked memory recall, beliefs/causal links, reasoning, prediction/simulation, goal selection, planning, decisions, action assessments, reflection | A real orchestration path is implemented and unit-tested. Goal selection is currently simple: explicit goal ID or first eligible goal. |
| Learning loop | `learning_loop.cpp`, `adaptation.cpp`, `evolution_learning.cpp`; prediction/actual feedback, fitness, adaptive metrics and parameter proposals | A bounded numeric adaptation/evolution mechanism exists. This is not neural-network training, online foundation-model fine-tuning, reinforcement learning over a real environment, or general continual learning. |
| Evolution controls | Candidate generation, experiments, sandbox, safety gate, adoption journal, canary and rollback components | There is a structured parameter-adaptation and rollback framework. It does not establish that the system can autonomously redesign or safely improve its own full code/model stack. |
| Perception | `perception_pipeline.hpp/.cpp`; provider interface, candidate validation, exception isolation, highest-confidence selection and deterministic normalization fallback | An extensible perception contract exists. The audited repository contains no concrete production speech, audio, vision, video, OCR, spatial, biometric or sensor model provider. Tests use synthetic providers and normalized text/event input. |
| Action authorization | `action_authorization.cpp`; checks action disposition, risk threshold, reversibility requirement and permission strings | A meaningful application-level gate exists. It is not equivalent to OS identity, cryptographic capability tokens, device safety PLCs, transaction approvals, human confirmation UI or a complete policy engine. |
| Capability execution | `capability_execution.cpp`; provider registry, callback execution, permission/risk checks and event logging | A real extension boundary exists. The test provider is a deterministic stub; no production external API, home automation, browser, operating system, vehicle, robot or actuator connector is present in the audited tree. |
| Process isolation | `process_isolation.cpp`; Unix/Linux process controls, resource limits and Linux seccomp network-syscall filtering | There is a substantial sandboxing foundation. Portability, adversarial hardening, filesystem policy, syscall coverage and actual production use require separate security review. |
| Self-model / resilience / threat | `self_model.cpp`, `self_state.cpp`, `resilience.cpp`, `threat.cpp`, `self_testing.cpp` | Internal health and defensive-state abstractions exist. They do not prove full operational observability, production incident response or real-world cyber defence. |
| Engineering agent framework | `engineering/cpp`; abstract agent descriptors, capability/permission/artifact matching, cost/reliability ranking, execution boundary, in-process message bus and operator console | A local agent coordination scaffold exists. There are no external agent implementations, remote transport adapters, distributed trust protocol, durable queue or real third-party agent integrations in the audited tree. |
| Rust runtime | `runtime/rust`; minimal belief map and bounded working memory, no dependencies | An isolated early runtime component exists. It is not a full Rust implementation of the C++ brain and no cross-language RPC/FFI bridge is visible in the audited tree. |
| TypeScript interface | `interfaces/typescript`; typed Observation, DecisionContext, Capability, BrainTransport, AgentBridge contracts | Contracts are defined. No web/mobile/desktop product, production transport, speech UI, or application frontend is present in the audited tree. |

## D3. Important source-level limitations

1. **Causal inference:** `CausalModel::observe_transition` considers observed changes and co-present effects. This can discover repeatable associations, but observational co-occurrence does not establish that one variable causes another. No controlled intervention, causal graph identification, confounder handling, or calibrated causal uncertainty is present in the inspected implementation.
2. **Numeric adaptation domain:** the main-branch `Brain::learn_from_prediction` path uses scalar doubles and clamps prediction/actual values to [0,1] before passing them to the learning loop. This is a bounded normalized-score mechanism, not general physical-unit regression. PR #214 has additional corrections but remains unmerged.
3. **Reasoning scope:** symbolic inference is bounded and based on exact key/value matches. It does not yet support unrestricted natural-language reasoning, broad mathematical proof, probabilistic inference, or arbitrary learned abstraction.
4. **Memory scale and semantics:** the event journal is a custom binary file with a metadata sidecar and in-memory structures. There is no verified distributed storage, embedding-based semantic search, external knowledge ingestion pipeline, data-retention UI, per-user encryption/key management, or large-scale memory benchmark.
5. **Perception reality gap:** the provider contract is real, but concrete production providers for speech, vision, video, sensors and spatial understanding are absent from the audited main tree. The current fallback normalizes events; it does not perceive raw audio/video.
6. **Action boundary reality gap:** the authorization and capability boundary are real abstractions, but no real actuator/API provider is included. Unit tests use local callbacks. No real-world side effect has been established by the repository tests.
7. **Learning versus model training:** adaptation/evolution modifies internal numeric parameters under gates. It does not pretrain, fine-tune, distil, quantize, serve or evaluate foundation models.
8. **Polyglot integration:** C++ core, Rust runtime and TypeScript contracts exist, but the audited tree does not show a complete cross-language runtime transport or deployed product that joins them.
9. **Agent framework maturity:** agent descriptors and an in-process bus exist; no production multi-agent deployment or remote trust boundary has been verified.
10. **Product surface:** no end-user voice, chat, mobile, desktop, web, home dashboard or device-control application is present in the audited tree.

## D4. Test and review evidence

- The audited main tree contains 48 core C++ test source files and one engineering test source file.
- The C++ workflows include native build/test, ASan/UBSan, and TSan. The engineering subsystem has its own CMake/CTest target.
- PR #214 remains **open, draft and unmerged**. Its exact head is `b2981e16645c380d2889c29667e7e2cc0b5cbeeb`.
- At that exact PR #214 head, GitHub reports four completed workflow runs, all successful, comprising six successful jobs: `cpp`, `native-brain`, two `sanitizer` jobs, `brain`, and `tsan`.
- This verifies builder CI for the exact commit. It does **not** substitute for independent review, a blind fresh-reader test, external actuator testing, production deployment, or Project Director acceptance.
- PR #214’s external independent-review and blind-test handoff issues #215 and #216 remain separate review gates.
- PR #217 remains open, draft and unmerged. It is the earlier research baseline and is not accepted.
- PR #171 is closed without merge; it is not revived.
- PR #220 is this expanded research dossier, open/draft/unmerged, and based directly on main. Its latest recorded head at this audit stage is `bed20cb03ee3d66ab20cb7799cf728bb215d97b5`; it changes documentation only.

## D5. Capability maturity matrix

| Capability | Repository status | Evidence class | Main missing evidence |
|---|---|---|---|
| Event memory and restart replay | Implemented and unit-tested | Source + test | Long-run scale, corruption, concurrency and real user data |
| Symbolic beliefs/world facts | Implemented and unit-tested | Source + test | Large dynamic graph, provenance, uncertainty calibration |
| Association learning | Implemented and unit-tested | Source + test | Causal identification, generalisation, distribution shift |
| Causal prediction | Partial / heuristic | Source + test | Interventions, confounders, prospective held-out prediction |
| Bounded symbolic reasoning | Implemented | Source + test | Open-domain reasoning and language model integration |
| Goal/plan/decision cycle | Implemented in bounded candidate-action domain | Source + test | Dynamic task discovery, broad planning and environment feedback |
| Prediction feedback/adaptation | Implemented in bounded numeric domain; PR #214 extends this | Source + CI | Calibrated uncertainty, units, real-world outcomes |
| Self-evolution controls | Partial foundation | Source + tests | Safe code/model evolution, independent eval and real deployment |
| Perception contracts | Implemented | Source + test | Concrete speech/vision/video/sensor providers |
| Model integration | Missing in audited main tree | Tree/source inspection | Model provider API, inference runtime, prompt/context, tool adapters |
| RAG / embeddings / knowledge graph | Missing as production subsystem | Tree/source inspection | Ingestion, embeddings, retrieval, provenance, external stores |
| Voice conversation | Missing | Tree/source inspection | ASR, TTS, streaming, interruption, wake word, privacy |
| Vision/video/spatial sensing | Missing | Tree/source inspection | Real perception providers, tracking, depth, sensor fusion |
| Browser/computer use | Missing | Tree/source inspection | Isolated browser/desktop tool runtime and prompt-injection controls |
| IoT/home/building/vehicle integration | Missing | Tree/source inspection | Device identity, protocols, vendor adapters and safety interlocks |
| Robotics / physical autonomy | Missing | Tree/source inspection | Robot platform, control, perception, simulation, teleoperation and safety case |
| Production UI and deployment | Missing in audited tree | Tree/source inspection | User-facing apps, cloud/local deployment, observability and support |

## D6. What this means against MCU and industry benchmarks

MethaneX already has a meaningful foundational cognitive substrate: persistent event memory, symbolic world state, association and heuristic causal models, bounded reasoning, planning/decision abstractions, prediction feedback, parameter adaptation, capability authorization and a sandbox/agent scaffold.

It does **not** yet have the model layer, real multimodal perception, live voice interface, real external tool ecosystem, device integrations, physical embodiment, production application, or foundation-model training/inference infrastructure that would make it a working JARVIS assistant.

The gap is not a criticism of the current foundational work. It is the factual distinction between a cognitive substrate and a complete assistant product. The next engineering decisions should be made only after the broad research and independent review, not inferred from fictional capability names or from the existence of an interface class.

## D7. Repository source map (pinned to the audited main commit)

- Main commit: https://github.com/methaneex-oss/MethaneX/commit/4f07d772beae03c99a8dd58b174201a3aa3074b2
- README: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/README.md
- Architecture overview: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/docs/ARCHITECTURE.md
- Master blueprint: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/docs/JARVIS_BRAIN_MASTER_BLUEPRINT.md
- Memory: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/core/cpp/src/memory.cpp
- World model: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/core/cpp/src/world_model.cpp
- Causal model: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/core/cpp/src/causal_model.cpp
- Reasoning: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/core/cpp/src/reasoning.cpp
- Cognitive cycle: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/core/cpp/src/cognitive_cycle.cpp
- Perception pipeline: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/core/cpp/src/perception_pipeline.cpp
- Capability execution: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/core/cpp/src/capability_execution.cpp
- Action authorization: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/core/cpp/src/action_authorization.cpp
- Process isolation: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/core/cpp/src/process_isolation.cpp
- Engineering coordinator: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/engineering/cpp/src/coordinator.cpp
- Rust runtime: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/runtime/rust/src/lib.rs
- TypeScript brain contract: https://github.com/methaneex-oss/MethaneX/blob/4f07d772beae03c99a8dd58b174201a3aa3074b2/interfaces/typescript/src/brain.ts



---

# Research Addendum E — How non-text AI models are built

A JARVIS-class assistant is multimodal. The industry’s model-making process is not limited to next-token language modelling. Speech, vision, image/video generation, spatial perception, and robotics use different data representations, objectives, architectures, and evaluation methods.

## E1. Computer vision and visual foundation models

### E1.1 Main training paradigms

- **Supervised classification/detection:** images paired with labels, boxes, masks or keypoints; optimise cross-entropy, localisation or segmentation losses.
- **Contrastive vision-language learning:** align image and text embeddings so matching pairs are close and non-matching pairs are separated. CLIP is a foundational example.
- **Self-supervised representation learning:** create learning signals from the image itself through augmentation, teacher/student distillation, masked prediction or feature consistency. DINO-style models are important examples.
- **Masked image modelling:** hide image patches and train the model to reconstruct or predict missing content.
- **Segmentation foundation models:** train on large collections of masks, points, boxes and interactive prompts to generalise across object categories.
- **Video understanding:** add temporal sampling, frame/clip encoders, temporal attention, action labels, narration and event-level supervision.
- **Spatial perception:** use depth, pose, stereo, point clouds, LiDAR, IMU and camera calibration to ground visual features in geometry.

### E1.2 What these models can and cannot do

A vision-language model may answer “what is in this image?” without being reliable at:
- metric distance estimation;
- persistent identity tracking across occlusion;
- 3D geometry and coordinate transforms;
- precise object pose;
- safe grasp-point selection;
- causal understanding of physical interactions;
- real-time state estimation under changing illumination and motion.

For JARVIS, vision should be split into perception services with explicit outputs and uncertainty: OCR, object detection, segmentation, tracking, pose/depth, scene graphs, and high-level image/video interpretation. The assistant should not treat a fluent image description as a calibrated sensor reading.

## E2. Image generation models

Modern image generation commonly uses diffusion or flow-based generative modelling, often in a compressed latent space.

1. An image encoder/autoencoder compresses pixels into a latent representation.
2. Training samples a clean latent and progressively corrupts it with noise or another stochastic process.
3. A neural denoiser learns to predict noise, a score, velocity or another target that allows the reverse process to recover a plausible latent.
4. A text encoder or multimodal conditioning pathway represents the prompt and optional reference images.
5. The denoising network—often a U-Net or Diffusion Transformer—generates the latent over multiple steps.
6. A decoder converts the latent back to pixels.
7. Post-training may add preference tuning, aesthetic/quality reward models, prompt adherence, safety filtering and distillation for faster sampling.

Flow matching and rectified-flow approaches learn vector fields that transform a simple noise distribution into the target data distribution. They can reduce sampling steps and provide different training/inference trade-offs. Consistency and distillation methods aim to generate high-quality images in fewer steps.

Image models are trained on image-text pairs and curated visual corpora. Data provenance, copyright, consent, duplicate leakage, synthetic-data contamination, watermarking, memorisation and safety filtering are important issues. A model that generates a visually plausible image is not necessarily a model of physical truth.

## E3. Video generation and understanding

Video models add a temporal dimension and are harder than image models because they must maintain:
- object identity across frames;
- consistent scene geometry;
- coherent motion and physical interactions;
- temporal causality;
- camera movement and viewpoint continuity;
- long-range story and event consistency.

Common techniques include spatiotemporal latent compression, video tokenisation, diffusion/flow models over space-time patches, autoregressive next-frame or next-video-token prediction, temporal attention, and hybrid systems. Training data may include video-text pairs, captions, action labels, camera metadata, synthetic sequences and human preference feedback.

Video generation quality is not evidence that the model can infer an accurate world state. A generated clip can look plausible while violating object permanence, conservation laws, contact mechanics or causal order. For JARVIS, video generation is less important than video understanding, tracking and event detection; both require separate validation.

## E4. Speech and audio model families

### E4.1 Automatic speech recognition (ASR)

ASR models convert audio into text. Training approaches include:
- supervised audio/transcript pairs;
- self-supervised pretraining on unlabelled audio;
- CTC objectives, encoder-decoder sequence prediction, transducer models, or decoder-only audio-token prediction;
- multilingual and domain adaptation;
- diarisation and speaker-attribution objectives;
- noise, accent, far-field, overlap and code-switch augmentation.

Whisper is a large-scale multilingual supervised ASR example; wav2vec 2.0 and HuBERT are influential self-supervised speech representation methods.

### E4.2 Text-to-speech (TTS)

TTS converts text into speech. Pipelines may include:
- text normalisation and phoneme/grapheme processing;
- speaker/style embeddings;
- acoustic token or mel-spectrogram prediction;
- neural vocoder or codec decoder;
- prosody, emotion, duration and pronunciation control.

Newer systems may generate discrete neural audio codec tokens with an autoregressive or diffusion/flow-based model. Voice cloning and speaker similarity introduce consent, impersonation, biometric privacy and provenance risks.

### E4.3 Speech-to-speech and native audio models

A speech-to-speech model can take audio input and generate audio output without forcing every internal representation through a text transcript. It may preserve timing, prosody, interruption cues and non-verbal information better than a strict ASR→LLM→TTS cascade, but may be harder to inspect, transcribe and constrain.

A production voice assistant needs:
- streaming input and output;
- voice activity detection;
- echo cancellation and noise suppression;
- speaker diarisation;
- interruption and barge-in;
- turn-taking and endpointing;
- transcript/audio alignment;
- latency and jitter management;
- local mute and visible recording state;
- explicit retention and deletion controls.

Speech generation is not identity verification. Voice biometrics can be spoofed and must not be the only authorisation factor for consequential actions.

## E5. Robotics and vision-language-action (VLA) models

A VLA model receives visual observations and language instructions, often with proprioception or other sensors, and outputs actions or action chunks. It usually combines a pretrained vision-language backbone with an action-generation head or policy.

### E5.1 Training sources

- teleoperation demonstrations from human operators;
- robot trajectories with images, language instructions and proprioceptive state;
- simulation-generated trajectories;
- human videos mapped to inferred actions;
- synthetic demonstrations and scripted task environments;
- offline reinforcement-learning datasets;
- online reinforcement learning and reward-based refinement.

### E5.2 Training objectives

- **Behavioural cloning / imitation learning:** predict the demonstrated action given observation and instruction.
- **Action-token prediction:** quantise actions into tokens and train a sequence model to predict them.
- **Continuous action regression:** predict joint targets, end-effector pose, velocities or control signals.
- **Diffusion/flow action policies:** model a distribution of possible action sequences and sample an action chunk.
- **Offline RL:** learn from a fixed dataset of actions and outcomes.
- **Online RL:** collect new environment experience and optimise a reward or success signal.
- **Model-based RL:** learn environment dynamics and plan using predicted consequences.
- **Sim-to-real transfer:** use domain randomisation, system identification, calibration and real-world fine-tuning to reduce the simulation gap.

### E5.3 The action interface matters

The same VLA model can behave very differently depending on whether it outputs:
- symbolic actions;
- discrete action tokens;
- joint positions;
- joint velocities;
- end-effector poses;
- gripper commands;
- torque or low-level motor commands;
- action chunks over a fixed horizon.

A high-level assistant should not directly generate raw actuator commands. A safer stack uses a model to propose a task/action, a deterministic planner and controller to execute bounded commands, independent safety monitors to enforce force/speed/workspace constraints, and feedback to verify outcomes.

### E5.4 Real-world limitations

The 2026 VLA survey literature identifies persistent problems with visual grounding, action degeneration, embodiment mismatch, long-horizon breakdown, contact-rich manipulation, data diversity and sim-to-real transfer. Current generalist VLA models should be considered research-to-early-deployment technology, not human-equivalent domestic autonomy.

## E6. World models and interactive environment learning

World models learn predictive representations of how an environment changes. They may predict future latent states, observations, rewards, or action consequences. Some are trained from video without action labels and infer latent actions; others use trajectories from agents or robots.

Google DeepMind’s Genie line illustrates the idea of generative interactive environments: a spatiotemporal tokenizer, autoregressive dynamics model and latent action model learn controllable virtual environments from video. A world model can be used for planning, simulation, synthetic data generation and policy training.

However:
- video prediction is not necessarily action-conditioned causal prediction;
- a latent action may not map to a real motor command;
- simulator fidelity is not proof of real-world transfer;
- errors compound over long horizons;
- uncertainty calibration is essential before planning with predicted futures.

## E7. Multimodal model evaluation

Use different measures for different modalities:
- **Vision:** detection/segmentation mAP, IoU, calibration, tracking IDF1/HOTA, pose error, depth error and robustness.
- **Video:** temporal consistency, object permanence, event localisation, action recognition, tracking and causal/physical consistency.
- **ASR:** word error rate, character error rate, diarisation error, latency, accent/noise robustness and multilingual performance.
- **TTS:** intelligibility, naturalness, speaker similarity, prosody, pronunciation, latency and safety/consent.
- **Speech dialogue:** interruption recovery, turn-taking, false activation, tool-call correctness and end-to-end task completion.
- **Robotics:** task success, contact/force violations, collision rate, recovery, action latency, generalisation across embodiments and real-vs-sim performance.
- **World models:** multi-step prediction error, uncertainty, action-conditioned counterfactual validity and planning success.

A single aggregate “multimodal score” conceals important failure modes. Evaluation must be task-specific and include safety and cost.

### Additional sources for Addendum E

123. Ho et al., “Denoising Diffusion Probabilistic Models” (2020): https://arxiv.org/abs/2006.11239
124. Rombach et al., “High-Resolution Image Synthesis with Latent Diffusion Models” (2022): https://arxiv.org/abs/2112.10752
125. Peebles and Xie, “Scalable Diffusion Models with Transformers” (2022): https://arxiv.org/abs/2212.09748
126. Lipman et al., “Flow Matching for Generative Modeling” (2023): https://arxiv.org/abs/2210.02747
127. Radford et al., “Learning Transferable Visual Models From Natural Language Supervision” (CLIP, 2021): https://arxiv.org/abs/2103.00020
128. Oquab et al., “DINOv2: Learning Robust Visual Features without Supervision” (2023): https://arxiv.org/abs/2304.07193
129. Meta, DINOv3 research and model release: https://ai.meta.com/research/publications/dinov3/
130. Meta, Segment Anything Model 3 (SAM 3) research: https://ai.meta.com/research/sam3/
131. Radford et al., “Robust Speech Recognition via Large-Scale Weak Supervision” (Whisper, 2022): https://arxiv.org/abs/2212.04356
132. Baevski et al., “wav2vec 2.0: A Framework for Self-Supervised Learning of Speech Representations” (2020): https://arxiv.org/abs/2006.11477
133. Hsu et al., “HuBERT: Self-Supervised Speech Representation Learning by Masked Prediction of Hidden Units” (2021): https://arxiv.org/abs/2106.07447
134. Zeghidour et al., “SoundStream: An End-to-End Neural Audio Codec” (2021): https://arxiv.org/abs/2107.03312
135. Défossez et al., “High Fidelity Neural Audio Compression” (EnCodec, 2022): https://arxiv.org/abs/2210.13438
136. Bruce et al., “Genie: Generative Interactive Environments” (2024): https://deepmind.google/research/publications/60474/
137. Google DeepMind, “Gemini Robotics 2.5 accelerates real-world general dexterity” (10 November 2026): https://deepmind.google/blog/gemini-robotics-2-5-accelerates-real-world-physical-intelligence/
138. “Vision-Language-Action Models for Embodied Artificial Intelligence: A Comprehensive Survey” (26 August 2026): https://onlinelibrary.wiley.com/doi/10.1002/rob.70340
139. Wang et al., “Vision-Language-Action in Robotics: A Survey of Datasets, Benchmarks, and Data Engines” (24 April 2026): https://arxiv.org/abs/2604.23001
140. “A Survey of Learning-Based Robot Policy Generation: Imitation Learning, Generative Action Policies, and Reinforcement Learning” (14 November 2026): https://doi.org/10.1016/j.neucom.2026.135684
141. “Large language model agent evaluation and benchmarking: a systematic survey, meta-taxonomy, and critical research roadmap” (15 September 2026): https://link.springer.com/article/10.1007/s10462-026-11678-4
142. “A Survey on Evaluation of LLM-based Agents” (Findings of ACL 2026): https://aclanthology.org/2026.findings-acl.1330/
