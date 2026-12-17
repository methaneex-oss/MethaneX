"""
L0 Continuity - EventJournal
Append-only durable events; replay rebuilds state.
State survives restart; event IDs stable; corrupted lines skipped+logged, not fatal-silent.
"""

import json
import os
import logging
from typing import Any
from datetime import datetime
from jarvis.core.types import EventJournalEntry

logger = logging.getLogger("jarvis.l0")


class EventJournal:
    def __init__(self, path: str = "data/event_journal.jsonl"):
        self.path = path
        os.makedirs(os.path.dirname(path) or ".", exist_ok=True)
        self._seq = 0
        self._load_existing()

    def _load_existing(self):
        if not os.path.exists(self.path):
            return
        with open(self.path, "r") as f:
            for line in f:
                line = line.strip()
                if not line:
                    continue
                try:
                    json.loads(line)
                    self._seq += 1
                except json.JSONDecodeError:
                    logger.warning(f"Skipping corrupted journal line (not fatal-silent): {line[:80]}")

    def append(self, layer: int, event_type: str, payload: dict,
               correlation_id: str | None = None,
               revision: int = 1) -> str:
        entry = EventJournalEntry(
            layer=layer,
            event_type=event_type,
            payload=payload,
            timestamp_ms=int(datetime.now().timestamp() * 1000),
            correlation_id=correlation_id,
            revision=revision,
        )
        line = json.dumps(entry.__dict__, separators=(",", ":")) + "\n"
        with open(self.path, "a") as f:
            f.write(line)
            f.flush()
            os.fsync(f.fileno())
        self._seq += 1
        return entry.event_id

    def replay(self, since_event_id: str | None = None) -> list[dict]:
        """Replay all events to rebuild state. Corrupted lines skipped+logged."""
        events = []
        if not os.path.exists(self.path):
            return events
        with open(self.path, "r") as f:
            for line in f:
                line = line.strip()
                if not line:
                    continue
                try:
                    entry = json.loads(line)
                    events.append(entry)
                except json.JSONDecodeError:
                    logger.warning(f"Skipping corrupted journal line during replay: {line[:80]}")
        if since_event_id:
            events = [e for e in events if e.get("event_id") != since_event_id]
        return events

    def count(self) -> int:
        return self._seq

    def last_event_id(self) -> str | None:
        events = self.replay()
        return events[-1]["event_id"] if events else None