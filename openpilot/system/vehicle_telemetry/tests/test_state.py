import copy
import unittest

from openpilot.system.vehicle_telemetry.state import valid_snapshot


class TestSnapshotMetrics(unittest.TestCase):
  def setUp(self):
    self.snapshot = {
      "version": 1, "collector_epoch": 1, "snapshot_seq": 1, "generated_at": "2026-11-29T12:00:01Z",
      "firmware_supported": True, "vehicle_supported": True, "vehicle_id": "vin:test",
      "vehicle_fingerprint": "TESLA_MODEL_3", "onroad": True,
      "metrics": {name: {"supported": False, "value": None} for name in ("fuel_percent", "fuel_liters", "odometer_km")},
    }
    self.battery = {"supported": True, "value": 75.5, "observed_at": "2026-11-29T12:00:00Z",
                    "source": "tesla_model3_vehicle:BMS_status.BMS_socUI"}

  def test_legacy_snapshot_remains_valid_without_battery(self):
    before = copy.deepcopy(self.snapshot)
    self.assertTrue(valid_snapshot(self.snapshot))
    self.assertEqual(self.snapshot, before)

  def test_battery_is_optional_and_zero_and_full_are_valid(self):
    for value in (0, 75.5, 100):
      with self.subTest(value=value):
        self.snapshot["metrics"]["battery_percent"] = self.battery | {"value": value}
        self.assertTrue(valid_snapshot(self.snapshot))
    self.snapshot["metrics"]["battery_percent"] = {"supported": False, "value": None}
    self.assertTrue(valid_snapshot(self.snapshot))

  def test_invalid_battery_is_rejected_without_weakening_other_metrics(self):
    for metric in (None, {}, {"supported": True}, self.battery | {"supported": False},
                   *(self.battery | {"value": value} for value in (-.1, 100.1, float("nan"), float("inf"), True, "75")),
                   self.battery | {"source": ""}, self.battery | {"observed_at": "2026-11-29T12:00:02Z"}):
      with self.subTest(metric=metric):
        self.snapshot["metrics"]["battery_percent"] = metric
        self.assertFalse(valid_snapshot(self.snapshot))
    self.snapshot["metrics"]["battery_percent"] = self.battery
    self.snapshot["vehicle_supported"] = False
    self.assertFalse(valid_snapshot(self.snapshot))

  def test_missing_legacy_or_unknown_metrics_are_rejected(self):
    for name in ("fuel_percent", "fuel_liters", "odometer_km"):
      snapshot = copy.deepcopy(self.snapshot)
      del snapshot["metrics"][name]
      self.assertFalse(valid_snapshot(snapshot))
    self.snapshot["metrics"]["estimated_range"] = {"supported": False, "value": None}
    self.assertFalse(valid_snapshot(self.snapshot))


if __name__ == "__main__":
  unittest.main()
