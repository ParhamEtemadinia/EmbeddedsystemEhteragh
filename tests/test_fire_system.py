import unittest

from src.fire_system import FireSystem, Sample, State


class FireSystemTests(unittest.TestCase):
    def test_normal_sample_keeps_monitoring(self):
        system = FireSystem()
        self.assertEqual(system.process(Sample(valid=True)), State.MONITORING)

    def test_first_abnormal_sample_marks_suspected(self):
        system = FireSystem()
        self.assertEqual(system.process(Sample(True, True)), State.SUSPECTED)

    def test_two_abnormal_samples_raise_software_alarm(self):
        system = FireSystem()
        system.process(Sample(True, True))
        self.assertEqual(system.process(Sample(True, True)), State.ALARM)
        self.assertEqual(system.event_count, 1)

    def test_normal_sample_clears_suspected_state(self):
        system = FireSystem()
        system.process(Sample(True, True))
        self.assertEqual(system.process(Sample(True, False)), State.MONITORING)
        self.assertEqual(system.confirmation_count, 0)

    def test_invalid_sample_enters_fault(self):
        system = FireSystem()
        self.assertEqual(system.process(Sample(False)), State.FAULT)

    def test_alarm_is_latched_until_test_reset(self):
        system = FireSystem()
        system.process(Sample(True, True))
        system.process(Sample(True, True))
        self.assertEqual(system.process(Sample(True, False)), State.ALARM)
        system.reset_for_test()
        self.assertEqual(system.state, State.MONITORING)


if __name__ == "__main__":
    unittest.main()
