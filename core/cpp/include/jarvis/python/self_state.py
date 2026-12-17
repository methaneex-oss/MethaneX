"""
L1 Self-State and Self-Model
Blueprint §1 / Layer 1: current activity, active goals, beliefs/uncertainty,
available/degraded capabilities, resource state, internal health, cognitive workload.
State reconstructed from persistent cognitive event journal (event-sourced continuity).
No hardcoded phrase→behavior.
"""
from typing import Any
from dataclasses import dataclass, field
from enum import Enum
import time
import os


class HealthState(Enum):
    HEALTHY = "healthy"
    DEGRADED = "degraded"
    UNHEALTHY = "unhealthy"


@dataclass
class CapabilityState:
    capability_ref: str
    health: HealthState = HealthState.HEALTHY
    reliability_estimate: float = 0.5
    reliability_measured: float = 0.5
    workload_pressure: float = 0.0
    last_verified_ms: int = 0
    version: int = 1


@dataclass
class ActiveGoal:
    goal_id: str
    description: str
    priority: float = 0.5
    status: str = "active"  # active | completed | abandoned | deferred
    created_at_ms: int = 0


@dataclass
class CurrentActivity:
    activity_id: str
    description: str
    started_at_ms: int = 0
    status: str = "active"  # active | completed | abandoned


class SelfModel:
    """L1 Self-state and self-model. Reconstructable from event journal."""

    def __init__(self, journal_path: str | None = None):
        self.current_activity: CurrentActivity | None = None
        self.active_goals: dict[str, ActiveGoal] = {}
        self.capability_states: dict[str, CapabilityState] = {}
        self.health: HealthState = HealthState.HEALTHY
        self.workload_pressure: float = 0.0
        self.reliability_estimate: dict[str, float] = {}
        self.reliability_measured: dict[str, float] = {}
        self.journal_path = journal_path
        self._load_from_journal_if_present()

    def _load_from_journal_if_present(self):
        if not self.journal_path or not os.path.exists(self.journal_path):
            return
        try:
            import json
            with open(self.journal_path, "r") as f:
                for line in f:
                    line = line.strip()
                    if not line:
                        continue
                    try:
                        entry = json.loads(line)
                    except Exception:
                        continue
                    payload = entry.get("payload", {})
                    if entry.get("event_type") == "capability_registered":
                        ref = payload.get("capability_ref")
                        if ref:
                            self.capability_states[ref] = CapabilityState(
                                capability_ref=ref,
                                health=HealthState(payload.get("health", "healthy")),
                                reliability_estimate=payload.get("reliability_estimate", 0.5),
                            )
                    elif entry.get("event_type") == "goal_created":
                        gid = payload.get("goal_id")
                        if gid:
                            self.active_goals[gid] = ActiveGoal(
                                goal_id=gid,
                                description=payload.get("description", ""),
                                priority=payload.get("priority", 0.5),
                                status=payload.get("status", "active"),
                            )
                    elif entry.get("event_type") == "activity_started":
                        self.current_activity = CurrentActivity(
                            activity_id=payload.get("activity_id", ""),
                            description=payload.get("description", ""),
                            started_at_ms=payload.get("started_at_ms", 0),
                        )
        except Exception:
            pass

    def set_current_activity(self, activity_id: str, description: str) -> None:
        self.current_activity = CurrentActivity(
            activity_id=activity_id,
            description=description,
            started_at_ms=int(time.time() * 1000),
            status="active",
        )

    def complete_activity(self) -> None:
        if self.current_activity:
            self.current_activity.status = "completed"

    def add_goal(self, goal_id: str, description: str, priority: float = 0.5) -> None:
        self.active_goals[goal_id] = ActiveGoal(
            goal_id=goal_id,
            description=description,
            priority=priority,
            status="active",
            created_at_ms=int(time.time() * 1000),
        )

    def update_capability_state(self, ref: str, health: HealthState = None,
                                reliability_estimate: float = None,
                                reliability_measured: float = None,
                                workload_pressure: float = None) -> None:
        cs = self.capability_states.get(ref)
        if cs is None:
            cs = CapabilityState(capability_ref=ref)
            self.capability_states[ref] = cs
        if health is not None:
            cs.health = health
        if reliability_estimate is not None:
            cs.reliability_estimate = reliability_estimate
            self.reliability_estimate[ref] = reliability_estimate
        if reliability_measured is not None:
            cs.reliability_measured = reliability_measured
            self.reliability_measured[ref] = reliability_measured
        if workload_pressure is not None:
            cs.workload_pressure = workload_pressure
        cs.last_verified_ms = int(time.time() * 1000)

    def set_health(self, health: HealthState) -> None:
        self.health = health

    def set_workload_pressure(self, pressure: float) -> None:
        self.workload_pressure = max(0.0, min(1.0, pressure))

    def get_calibration_report(self) -> dict:
        return {
            "health": self.health.value,
            "workload_pressure": self.workload_pressure,
            "capability_count": len(self.capability_states),
            "active_goal_count": len([g for g in self.active_goals.values() if g.status == "active"]),
            "capability_states": {
                ref: {
                    "health": cs.health.value,
                    "reliability_estimate": cs.reliability_estimate,
                    "reliability_measured": cs.reliability_measured,
                    "workload_pressure": cs.workload_pressure,
                }
                for ref, cs in self.capability_states.items()
            },
        }

    def get_state(self) -> dict:
        return {
            "current_activity": (
                {
                    "activity_id": self.current_activity.activity_id,
                    "description": self.current_activity.description,
                    "status": self.current_activity.status,
                }
                if self.current_activity else None
            ),
            "active_goals": [
                {"goal_id": g.goal_id, "description": g.description, "priority": g.priority, "status": g.status}
                for g in self.active_goals.values()
            ],
            "health": self.health.value,
            "workload_pressure": self.workload_pressure,
        }
