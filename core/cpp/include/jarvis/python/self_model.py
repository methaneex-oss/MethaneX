"""
L1/L17 Self-State and Self-Model - Current activity, goals, capabilities, resources, health, workload
plus Calibrated capability/confidence/resource estimates vs measured outcomes
Cannot self-authorize; estimates ≠ authority.
"""

import json
import logging
import os
import sqlite3
from datetime import datetime
from typing import Any, Optional
from dataclasses import dataclass, field
from jarvis.core.types import CapabilityDescriptor, RiskClass

logger = logging.getLogger("jarvis.l17")


@dataclass
class CapabilityEstimate:
    capability_ref: str
    estimated_reliability: float
    measured_reliability: float
    confidence_in_estimate: float
    sample_size: int
    last_calibrated: int


@dataclass
class ResourceEstimate:
    operation: str
    estimated_tokens: int
    estimated_time_ms: int
    estimated_cost: float
    measured_tokens: int = 0
    measured_time_ms: int = 0
    measured_cost: float = 0.0


@dataclass
class ActivityState:
    """L1: Current cognitive state"""
    state: str  # IDLE, PROCESSING, DEGRADED, RECOVERING, ERROR
    timestamp: int  # Unix epoch ms
    detail: str = ""  # Free text detail
    initiator: str = ""  # Which subsystem triggered


@dataclass
class ActiveGoal:
    """L1: Active goal with priorities, dependencies, constraints"""
    goal_id: str
    description: str
    priority: float  # 0.0 - 1.0
    deadline_ms: int = 0  # 0 = no deadline
    dependencies: list[str] = field(default_factory=list)  # goal_ids this depends on
    constraints: list[str] = field(default_factory=list)  # Constraint descriptions
    completed: bool = False
    abandoned: bool = False


@dataclass
class HealthComponent:
    """L1: Health of a cognitive subsystem component"""
    component: str  # e.g. "perception", "memory", "reasoning"
    status: str  # HEALTHY, DEGRADED, FAILING, OFFLINE
    last_verified_ms: int
    error_count: int = 0
    warning_count: int = 0


@dataclass
class CognitiveWorkload:
    """L1: Cognitive workload pressure indicators"""
    total_pressure: float  # 0.0 - 1.0
    active_goals: int
    pending_tasks: int
    resourcePressure: float  # 0.0 - 1.0 on subsystems
    lastUpdatedMs: int


class SelfModel:
    """L1/L17: Self-State and calibrated estimates vs measured outcomes"""

    def __init__(self, path: str = "data/memory.db"):
        self.path = path
        os.makedirs(os.path.dirname(path) or ".", exist_ok=True)
        self._init_db()
        self.capability_estimates: dict[str, CapabilityEstimate] = {}
        self.resource_estimates: dict[str, ResourceEstimate] = {}
        self.confidence_calibration: dict[str, float] = {}
        # L1 Self-State fields (Blueprint §1 Layer 1)
        self.current_activity: Optional[ActivityState] = None
        self.active_goals: dict[str, ActiveGoal] = {}
        self.capability_health: dict[str, HealthComponent] = {}
        self.cognitive_workload: Optional[CognitiveWorkload] = None
        self._load_state()

    def _init_db(self):
        conn = sqlite3.connect(self.path)
        conn.execute("PRAGMA user_version = 17")
        conn.execute("""
            CREATE TABLE IF NOT EXISTS self_model_estimates (
                capability_ref TEXT PRIMARY KEY,
                estimated_reliability REAL,
                measured_reliability REAL,
                confidence_in_estimate REAL,
                sample_size INTEGER,
                last_calibrated INTEGER
            )
        """)
        conn.execute("""
            CREATE TABLE IF NOT EXISTS self_model_resources (
                operation TEXT PRIMARY KEY,
                estimated_tokens INTEGER,
                estimated_time_ms INTEGER,
                estimated_cost REAL,
                measured_tokens INTEGER,
                measured_time_ms INTEGER,
                measured_cost REAL
            )
        """)
        conn.execute("""
            CREATE TABLE IF NOT EXISTS self_model_activity (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                state TEXT NOT NULL,
                timestamp INTEGER NOT NULL,
                detail TEXT DEFAULT '',
                initiator TEXT DEFAULT ''
            )
        """)
        conn.execute("""
            CREATE TABLE IF NOT EXISTS self_model_goals (
                goal_id TEXT PRIMARY KEY,
                description TEXT NOT NULL,
                priority REAL NOT NULL,
                deadline_ms INTEGER DEFAULT 0,
                dependencies TEXT DEFAULT '[]',
                constraints TEXT DEFAULT '[]',
                completed INTEGER DEFAULT 0,
                abandoned INTEGER DEFAULT 0
            )
        """)
        conn.execute("""
            CREATE TABLE IF NOT EXISTS self_model_health (
                component TEXT PRIMARY KEY,
                status TEXT NOT NULL DEFAULT 'HEALTHY',
                last_verified_ms INTEGER NOT NULL,
                error_count INTEGER DEFAULT 0,
                warning_count INTEGER DEFAULT 0
            )
        """)
        conn.commit()
        conn.close()

    def _load_estimates(self):
        """Load capability estimates from SQLite"""
        conn = sqlite3.connect(self.path)
        rows = conn.execute(
            "SELECT capability_ref, estimated_reliability, measured_reliability, confidence_in_estimate, sample_size, last_calibrated FROM self_model_estimates"
        ).fetchall()
        for row in rows:
            cap_ref, est_rel, meas_rel, conf, samples, last_cal = row
            self.capability_estimates[cap_ref] = CapabilityEstimate(
                capability_ref=cap_ref,
                estimated_reliability=est_rel,
                measured_reliability=meas_rel,
                confidence_in_estimate=conf,
                sample_size=samples,
                last_calibrated=last_cal,
            )
        conn.close()
        logger.info(f"Loaded {len(self.capability_estimates)} capability estimates from DB")

    def _load_state(self):
        """Load L1 self-state from SQLite"""
        conn = sqlite3.connect(self.path)

        # Load activity state
        row = conn.execute(
            "SELECT state, timestamp, detail, initiator FROM self_model_activity ORDER BY id DESC LIMIT 1"
        ).fetchone()
        if row:
            self.current_activity = ActivityState(
                state=row[0],
                timestamp=row[1],
                detail=row[2],
                initiator=row[3],
            )

        # Load active goals
        rows = conn.execute(
            "SELECT goal_id, description, priority, deadline_ms, dependencies, constraints, completed, abandoned FROM self_model_goals WHERE completed = 0 AND abandoned = 0"
        ).fetchall()
        for row in rows:
            import json as _json
            self.active_goals[row[0]] = ActiveGoal(
                goal_id=row[0],
                description=row[1],
                priority=row[2],
                deadline_ms=row[3],
                dependencies=_json.loads(row[4]),
                constraints=_json.loads(row[5]),
                completed=bool(row[6]),
                abandoned=bool(row[7]),
            )

        # Load health components
        rows = conn.execute(
            "SELECT component, status, last_verified_ms, error_count, warning_count FROM self_model_health"
        ).fetchall()
        for row in rows:
            self.capability_health[row[0]] = HealthComponent(
                component=row[0],
                status=row[1],
                last_verified_ms=row[2],
                error_count=row[3],
                warning_count=row[4],
            )
        conn.close()
        logger.info(
            f"Loaded L1 state: {len(self.active_goals)} goals, {len(self.capability_health)} health components"
        )

    def _save_activity(self, activity: ActivityState):
        """Persist activity state to SQLite"""
        conn = sqlite3.connect(self.path)
        conn.execute(
            "INSERT INTO self_model_activity (state, timestamp, detail, initiator) VALUES (?, ?, ?, ?)",
            (activity.state, activity.timestamp, activity.detail, activity.initiator),
        )
        conn.commit()
        conn.close()

    def _save_goal(self, goal: ActiveGoal):
        """Persist goal state to SQLite"""
        import json as _json
        conn = sqlite3.connect(self.path)
        conn.execute(
            """INSERT OR REPLACE INTO self_model_goals
               (goal_id, description, priority, deadline_ms, dependencies, constraints, completed, abandoned)
               VALUES (?, ?, ?, ?, ?, ?, ?, ?)""",
            (
                goal.goal_id,
                goal.description,
                goal.priority,
                goal.deadline_ms,
                _json.dumps(goal.dependencies),
                _json.dumps(goal.constraints),
                int(goal.completed),
                int(goal.abandoned),
            ),
        )
        conn.commit()
        conn.close()

    def _save_health(self, health: HealthComponent):
        """Persist health component to SQLite"""
        conn = sqlite3.connect(self.path)
        conn.execute(
            """INSERT OR REPLACE INTO self_model_health
               (component, status, last_verified_ms, error_count, warning_count)
               VALUES (?, ?, ?, ?, ?)""",
            (
                health.component,
                health.status,
                health.last_verified_ms,
                health.error_count,
                health.warning_count,
            ),
        )
        conn.commit()
        conn.close()

    def _save_estimate(self, est: CapabilityEstimate):
        """Persist capability estimate to SQLite"""
        conn = sqlite3.connect(self.path)
        conn.execute(
            """INSERT OR REPLACE INTO self_model_estimates
               (capability_ref, estimated_reliability, measured_reliability, confidence_in_estimate, sample_size, last_calibrated)
               VALUES (?, ?, ?, ?, ?, ?)""",
            (est.capability_ref, est.estimated_reliability, est.measured_reliability,
             est.confidence_in_estimate, est.sample_size, est.last_calibrated),
        )
        conn.commit()
        conn.close()

    def set_generalizer(self, generalizer: "CrossContextGeneralizer"):
        """Set the cross-context generalizer"""
        self.generalizer = generalizer
        generalizer.self_model = self

    def estimate_capability(self, capability_ref: str) -> CapabilityEstimate:
        """Get or create capability estimate"""
        if capability_ref not in self.capability_estimates:
            self.capability_estimates[capability_ref] = CapabilityEstimate(
                capability_ref=capability_ref,
                estimated_reliability=0.5,
                measured_reliability=0.0,
                confidence_in_estimate=0.1,
                sample_size=0,
                last_calibrated=int(datetime.now().timestamp() * 1000),
            )
        return self.capability_estimates[capability_ref]

    def update_measured(self, capability_ref: str, success: bool):
        """Update measured reliability from verified outcomes only"""
        est = self.estimate_capability(capability_ref)
        est.sample_size += 1
        if success:
            est.measured_reliability = (
                est.measured_reliability * (est.sample_size - 1) + 1.0
            ) / est.sample_size
        else:
            est.measured_reliability = (
                est.measured_reliability * (est.sample_size - 1) + 0.0
            ) / est.sample_size
        est.last_calibrated = int(datetime.now().timestamp() * 1000)
        # Calibrate estimated reliability toward measured
        if est.sample_size >= 5:
            est.estimated_reliability = (
                est.estimated_reliability * 0.3 + est.measured_reliability * 0.7
            )
            est.confidence_in_estimate = min(1.0, est.sample_size / 20)
        # Persist updated estimate
        self._save_estimate(est)

    def set_activity(self, state: str, detail: str = "", initiator: str = ""):
        """Set current cognitive activity state"""
        self.current_activity = ActivityState(
            state=state,
            timestamp=int(datetime.now().timestamp() * 1000),
            detail=detail,
            initiator=initiator,
        )
        self._save_activity(self.current_activity)

    def add_goal(self, goal_id: str, description: str, priority: float,
                 deadline_ms: int = 0, dependencies: list[str] = None,
                 constraints: list[str] = None):
        """Add a new active goal"""
        if dependencies is None:
            dependencies = []
        if constraints is None:
            constraints = []
        self.active_goals[goal_id] = ActiveGoal(
            goal_id=goal_id,
            description=description,
            priority=priority,
            deadline_ms=deadline_ms,
            dependencies=dependencies,
            constraints=constraints,
        )
        self._save_goal(self.active_goals[goal_id])

    def complete_goal(self, goal_id: str):
        """Mark a goal as completed"""
        if goal_id in self.active_goals:
            self.active_goals[goal_id].completed = True
            self.active_goals[goal_id].abandoned = False
            self._save_goal(self.active_goals[goal_id])

    def abandon_goal(self, goal_id: str):
        """Mark a goal as abandoned"""
        if goal_id in self.active_goals:
            self.active_goals[goal_id].completed = False
            self.active_goals[goal_id].abandoned = True
            self._save_goal(self.active_goals[goal_id])

    def set_health(self, component: str, status: str, error_count: int = 0,
                   warning_count: int = 0):
        """Set cognitive subsystem health status"""
        self.capability_health[component] = HealthComponent(
            component=component,
            status=status,
            last_verified_ms=int(datetime.now().timestamp() * 1000),
            error_count=error_count,
            warning_count=warning_count,
        )
        self._save_health(self.capability_health[component])

    def set_workload(self, total_pressure: float, active_goals: int,
                     pending_tasks: int, resource_pressure: float):
        """Set cognitive workload indicators"""
        self.cognitive_workload = CognitiveWorkload(
            total_pressure=total_pressure,
            active_goals=active_goals,
            pending_tasks=pending_tasks,
            resourcePressure=resource_pressure,
            lastUpdatedMs=int(datetime.now().timestamp() * 1000),
        )

    def get_state(self) -> dict:
        """Get full L1 self-state snapshot"""
        from dataclasses import asdict
        return {
            "current_activity": asdict(self.current_activity) if self.current_activity else None,
            "active_goals": {gid: asdict(goal) for gid, goal in self.active_goals.items()},
            "capability_health": {c: asdict(h) for c, h in self.capability_health.items()},
            "cognitive_workload": asdict(self.cognitive_workload) if self.cognitive_workload else None,
            "capability_estimates": {cid: asdict(est) for cid, est in self.capability_estimates.items()},
            "resource_estimates": {oid: asdict(est) for oid, est in self.resource_estimates.items()},
        }

    def estimate_resources(self, operation: str) -> ResourceEstimate:
        """Get or create resource estimate"""
        if operation not in self.resource_estimates:
            self.resource_estimates[operation] = ResourceEstimate(
                operation=operation,
                estimated_tokens=1000,
                estimated_time_ms=5000,
                estimated_cost=0.01,
            )
        return self.resource_estimates[operation]

    def record_actual_resources(self, operation: str, tokens: int,
                                time_ms: int, cost: float):
        """Record measured resources for calibration"""
        est = self.estimate_resources(operation)
        est.measured_tokens = tokens
        est.measured_time_ms = time_ms
        est.measured_cost = cost
        # Update estimates
        if est.measured_tokens > 0:
            est.estimated_tokens = int(est.estimated_tokens * 0.5 + est.measured_tokens * 0.5)
        if est.measured_time_ms > 0:
            est.estimated_time_ms = int(est.estimated_time_ms * 0.5 + est.measured_time_ms * 0.5)

    def get_calibration_report(self) -> dict:
        """Report: estimates vs measured - cannot self-authorize"""
        report = {
            "capabilities": {},
            "resources": {},
            "overall_calibration": 0.0,
        }

        total_error = 0.0
        count = 0

        for cap_ref, est in self.capability_estimates.items():
            error = abs(est.estimated_reliability - est.measured_reliability)
            report["capabilities"][cap_ref] = {
                "estimated": est.estimated_reliability,
                "measured": est.measured_reliability,
                "error": error,
                "confidence": est.confidence_in_estimate,
                "sample_size": est.sample_size,
            }
            total_error += error
            count += 1

        for op, est in self.resource_estimates.items():
            if est.measured_tokens > 0:
                token_error = abs(est.estimated_tokens - est.measured_tokens) / max(1, est.measured_tokens)
                report["resources"][op] = {
                    "estimated_tokens": est.estimated_tokens,
                    "measured_tokens": est.measured_tokens,
                    "token_error": token_error,
                    "estimated_time_ms": est.estimated_time_ms,
                    "measured_time_ms": est.measured_time_ms,
                }
                total_error += token_error
                count += 1

        if count > 0:
            report["overall_calibration"] = 1.0 - (total_error / count)

        return report