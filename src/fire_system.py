"""Educational software-only model for the RTES fire-detection project.

This module simulates input samples and state transitions. It does not interface
with sensors, alarms, pumps, valves, relays, or any physical safety equipment.
"""
from dataclasses import dataclass
from enum import Enum, auto


class State(Enum):
    MONITORING = auto()
    SUSPECTED = auto()
    ALARM = auto()
    FAULT = auto()


@dataclass(frozen=True)
class Sample:
    valid: bool
    abnormal: bool = False


@dataclass
class FireSystem:
    confirmation_required: int = 2
    state: State = State.MONITORING
    confirmation_count: int = 0
    event_count: int = 0

    def process(self, sample: Sample) -> State:
        if not sample.valid:
            self.state = State.FAULT
            self.confirmation_count = 0
            return self.state

        if self.state in (State.ALARM, State.FAULT):
            return self.state

        if self.state is State.MONITORING:
            if sample.abnormal:
                self.state = State.SUSPECTED
                self.confirmation_count = 1
            return self.state

        if self.state is State.SUSPECTED:
            if sample.abnormal:
                self.confirmation_count += 1
                if self.confirmation_count >= self.confirmation_required:
                    self.state = State.ALARM
                    self.event_count += 1
            else:
                self.confirmation_count = 0
                self.state = State.MONITORING

        return self.state

    def reset_for_test(self) -> None:
        """Reset a latched state in a controlled software test scenario."""
        self.state = State.MONITORING
        self.confirmation_count = 0
