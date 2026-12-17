"""
Jarvis Core Types - MethaneX Blueprint Layers 0-19
Minimal cognitive assistant types following correct architecture.
No hardcoded phrase→behavior mappings.
"""

from dataclasses import dataclass, field
from enum import Enum
from typing import Any, Optional
from uuid import uuid4
import time


class Modality(Enum):
    TEXT = "text"
    VOICE = "voice"
    VISION = "vision"
    SENSOR = "sensor"


class Sensitivity(Enum):
    PUBLIC = 0
    INTERNAL = 1
    RESTRICTED = 2
    CONFIDENTIAL = 3
    SECRET = 4


class RiskClass(Enum):
    R0_READ_ONLY = 0
    R1_LOCAL_STATE = 1
    R2_EXTERNAL_READ = 2
    R3_EXTERNAL_WRITE = 3
    R4_IRREVERSIBLE = 4
    R5_SYSTEM_CRITICAL = 5


class AuthorityState(Enum):
    UNKNOWN = "unknown"
    DISCOVERED = "discovered"
    ACCESSED = "accessed"
    PERMITTED = "permitted"
    CONSENTED = "consented"
    AUTHORIZED = "authorized"
    EXECUTED = "executed"


class PredictionStatus(Enum):
    OPEN = "open"
    EVALUATED = "evaluated"
    CANCELLED = "cancelled"


class LearningType(Enum):
    EPISODIC_ACQUISITION = "episodic_acquisition"
    BELIEF_REVISION = "belief_revision"
    CAPABILITY_LEARNING = "capability_learning"
    STRATEGY_LEARNING = "strategy_learning"
    MODEL_TRAINING = "model_training"
    ARCHITECTURE_EVOLUTION = "architecture_evolution"


@dataclass
class Observation:
    """L1: Sourced report, not ground truth"""
    observation_id: str = field(default_factory=lambda: str(uuid4()))
    source: str = ""
    modality: Modality = Modality.TEXT
    reliability: float = 1.0
    raw_ref: str = ""
    timestamp_ms: int = field(default_factory=lambda: int(time.time() * 1000))
    content: dict = field(default_factory=dict)
    sensitivity: Sensitivity = Sensitivity.PUBLIC


@dataclass
class Representation:
    """L2: Interpretation of observation, linked to source IRI"""
    representation_id: str = field(default_factory=lambda: str(uuid4()))
    observation_id: str = ""
    entities: list = field(default_factory=list)
    relations: list = field(default_factory=list)
    confidence: float = 0.5
    provenance: str = ""
    revision: int = 1
    alternatives: list = field(default_factory=list)


@dataclass
class Belief:
    """L5: Revisable claim with confidence+provenance, not fact DB row"""
    belief_id: str = field(default_factory=lambda: str(uuid4()))
    proposition: str = ""
    confidence: float = 0.5
    support_evidence: list = field(default_factory=list)
    contradict_evidence: list = field(default_factory=list)
    revision_history: list = field(default_factory=list)
    provenance: str = ""
    status: str = "active"
    context: dict = field(default_factory=dict)
    created_at: int = field(default_factory=lambda: int(time.time() * 1000))


@dataclass
class Prediction:
    """L6: Prospective immutable forecast, stored before outcome"""
    prediction_id: str = field(default_factory=lambda: str(uuid4()))
    subject_ref: str = ""
    forecast: dict = field(default_factory=dict)
    criteria: dict = field(default_factory=dict)
    horizon_ms: int = 0
    status: PredictionStatus = PredictionStatus.OPEN
    created_at: int = field(default_factory=lambda: int(time.time() * 1000))
    evaluated_at: Optional[int] = None
    outcome_binding: Optional[str] = None


@dataclass
class CapabilityDescriptor:
    """L12: Contextual affordance hypothesis with preconditions/effects/authority"""
    capability_ref: str = field(default_factory=lambda: str(uuid4()))
    description: str = ""
    executor_ref: str = ""
    execution_kind: str = "local"
    privacy_scope: str = "any"
    minimum_evidence: int = 0
    preconditions: list = field(default_factory=list)
    expected_effects: list = field(default_factory=list)
    authority_req: RiskClass = RiskClass.R0_READ_ONLY
    risk_class: RiskClass = RiskClass.R0_READ_ONLY
    reversibility: str = "reversible"
    verification_method: str = "observation"
    active: bool = True
    provenance: str = ""
    created_at_ms: int = field(default_factory=lambda: int(time.time() * 1000))
    version: int = 1


@dataclass
class Authorization:
    """L13: Exact-op binding, deny-by-default, independent of model"""
    auth_id: str = field(default_factory=lambda: str(uuid4()))
    actor: str = ""
    target: str = ""
    params: dict = field(default_factory=dict)
    effects: list = field(default_factory=list)
    scope: str = ""
    risk_class: RiskClass = RiskClass.R0_READ_ONLY
    reversibility: str = "reversible"
    deadline_ms: int = 0
    budget: dict = field(default_factory=dict)
    one_use: bool = True
    replay_protected: bool = True
    approved: bool = False
    expires_at: int = 0
    created_at: int = field(default_factory=lambda: int(time.time() * 1000))


@dataclass
class EventJournalEntry:
    """L0: Append-only durable event for continuity"""
    event_id: str = field(default_factory=lambda: str(uuid4()))
    layer: int = 0
    event_type: str = ""
    payload: dict = field(default_factory=dict)
    timestamp_ms: int = field(default_factory=lambda: int(time.time() * 1000))
    correlation_id: Optional[str] = None
    revision: int = 1


@dataclass
class ExecutionReceipt:
    """L14: Execution receipt with observed effect"""
    execution_id: str = field(default_factory=lambda: str(uuid4()))
    capability_ref: str = ""
    executor_ref: str = ""
    params: dict = field(default_factory=dict)
    receipt: dict = field(default_factory=dict)
    observed_effect: Optional[dict] = None
    uncertainty: bool = False
    status: str = "pending"
    idempotency_key: str = ""
    timestamp_ms: int = 0