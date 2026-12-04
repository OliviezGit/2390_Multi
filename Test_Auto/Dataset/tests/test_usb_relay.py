"""Offline contract checks for Walfront USBRelay2 and Fast K15 sequencing."""
import unittest
from unittest.mock import Mock, patch

import RunDatasetTests as runner
from UsbRelay import BenchPower, feature_command


class UsbRelayTest(unittest.TestCase):
    def test_feature_commands(self):
        self.assertEqual(feature_command(1, True), bytes((0, 0xff, 1, 0, 0, 0, 0, 0, 0)))
        self.assertEqual(feature_command(2, False), bytes((0, 0xfd, 2, 0, 0, 0, 0, 0, 0)))
        with self.assertRaises(ValueError):
            feature_command(3, True)

    def test_board_identity_and_normally_open_wiring(self):
        device = Mock()
        states = {"K30": True, "K15": True}
        device.inventory.return_value = [("pathA", "A1234", states),
                                         ("pathB", "B1234", states)]
        device.set.return_value = {"K30": True, "K15": False}
        relay = BenchPower("B1234", device)
        device.set.assert_not_called()
        evidence = {}
        relay.set("K15", False, evidence)
        device.set.assert_called_once_with("pathB", "B1234", "K15", False)
        entry = evidence["relay"][0]
        self.assertEqual((entry["channel"], entry["contact"], entry["requested_on"]), (2, "NO", False))
        self.assertEqual(entry["relay_readback"], {"K30": True, "K15": False})

    def test_ambiguous_board_is_never_actuated(self):
        device = Mock()
        device.inventory.return_value = [("A", "A1234", {}), ("B", "A1234", {})]
        with self.assertRaises(ValueError):
            BenchPower("A1234", device)
        device.set.assert_not_called()

    def test_fast_k15_restores_on_measured_shutdown(self):
        dbg, relay = Mock(), Mock()
        record = {"phases": []}
        phases = [{"power": True, "apps": {"App01": {"phase": phase}, "App02": {"phase": phase}}}
                  for phase in (8, 9)]
        with patch.object(runner, "phase_sample", side_effect=phases), patch.object(runner.time, "sleep"):
            runner.observe_fast_cycle(dbg, {}, record, relay=relay)
        self.assertEqual([call.args[:2] for call in relay.set.call_args_list],
                         [("K15", False), ("K15", True)])
        self.assertEqual(record["on_prompt"]["reason"], "shutdown")
        self.assertTrue(record["operator_confirmed"])


    def test_power_selection_excludes_experimental_cases(self):
        names = runner.select_final_cases("power", {}, [])
        self.assertEqual(len(names), 10)
        self.assertEqual(set(names), {"vehicle_mode_restart", "kl15_shutdown_restart",
                                     "fast_kl15_restart", "battery_cut_restart",
                                     "restart_App01_crc", "restart_App02_crc",
                                     "blank_FDS0", "blank_FDS1", "blank_FDS0_FDS1",
                                     "interrupted_DST_between_sectors"})
        self.assertFalse(set(names) & runner.EXPERIMENTAL_CASES)

    def test_fast_recovery_samples_init_before_can_wait(self):
        def sample(phase, ready):
            return {"power": True, "reset": {"value": "FALSE"},
                    "apps": {a: {"phase": phase, "ready": ready} for a in runner.APPS}}
        record = {"phases": [sample(8, 1), sample(9, 0)],
                  "operator_confirmed": True, "on_prompt": {"reason": "shutdown"}}
        with patch.object(runner, "phase_sample", side_effect=[sample(10, 0), sample(4, 0), sample(8, 1)]), patch.object(runner.time, "sleep"):
            runner.observe_fast_recovery(Mock(), {}, record)
        self.assertEqual(record["post_on_observation"], "RUN_READY")
        self.assertEqual(runner.fast_phase_verdict(record), "PASS")

    def test_fast_recovery_does_not_hide_power_loss(self):
        record = {"phases": []}
        with patch.object(runner, "phase_sample", return_value={"power": False, "apps": {}}):
            runner.observe_fast_recovery(Mock(), {}, record)
        self.assertEqual(record["post_on_observation"], "POWER_LOST")
        self.assertEqual(runner.fast_phase_verdict(record), "REVIEW")
