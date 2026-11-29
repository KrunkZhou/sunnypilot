"""Optional passive vehicle readings. These parsers never participate in controls."""
import math

from opendbc.can import CANParser
from opendbc.car import Bus
from opendbc.car.tesla.values import CANBUS, CAR as TESLA
from opendbc.car.volkswagen.values import CanBus, DBC

FRAME_MAX_AGE = 10.0


def fresh_packets(parser, packets, monotonic_now):
  # CANParser accepts short packets; do not let truncated frames manufacture zero.
  return [(nanos, [(addr, data, src) for addr, data, src in frames
                   if addr in parser.addresses and len(data) == parser.message_states[addr].size])
          for nanos, frames in packets if 0 <= monotonic_now - nanos / 1e9 <= FRAME_MAX_AGE]


class VolkswagenMQBAdapter:
  def __init__(self, CP):
    self.parser = CANParser("vw_mqb", [("Kombi_02", 0), ("Kombi_03", 0)], CanBus(CP).pt)
    self.candidates = {}
    self.last_frame = None

  def update(self, packets, monotonic_now: float, wall_now: float) -> dict:
    updated = self.parser.update(fresh_packets(self.parser, packets, monotonic_now))
    for message, signal, maximum in (
      ("Kombi_02", "KBI_Kilometerstand", 1048573),
      ("Kombi_02", "KBI_Inhalt_Tank", 125),
      ("Kombi_03", "KBI_Tankinhalt_hochaufl", 163.81),
      ("Kombi_03", "KBI_Tankfuellstand_Prozent", 100),
    ):
      address = self.parser.dbc.name_to_msg[message].address
      if address not in updated:
        continue
      value = self.parser.vl[message][signal]
      source = f"vw_mqb:{message}.{signal}"
      tank_fault = signal == "KBI_Inhalt_Tank" and self.parser.vl[message]["KBI_FStatus_Tank"] != 0
      if not tank_fault and math.isfinite(value) and 0 <= value <= maximum:
        received = self.parser.ts_nanos[message][signal] / 1e9
        self.candidates[signal] = (value, wall_now - (monotonic_now - received), source, received)
        self.last_frame = received if self.last_frame is None else max(self.last_frame, received)
      else:
        self.candidates.pop(signal, None)

    result = {}
    for metric, signals in (
      ("odometer_km", ("KBI_Kilometerstand",)),
      ("fuel_percent", ("KBI_Tankfuellstand_Prozent",)),
      ("fuel_liters", ("KBI_Tankinhalt_hochaufl", "KBI_Inhalt_Tank")),
    ):
      for signal in signals:
        sample = self.candidates.get(signal)
        if sample is not None and 0 <= monotonic_now - sample[3] <= FRAME_MAX_AGE:
          result[metric] = sample[:3]
          break
    return result


class TeslaModel3Adapter:
  def __init__(self):
    # Only the Vehicle bus carries these mappings. Party-only harnesses may not
    # expose them; leave those readings unavailable rather than guessing a bus.
    self.parser = CANParser("tesla_model3_vehicle", [("BMS_socStatus", 0), ("UI_odo", 0)], CANBUS.vehicle)
    self.candidates = {}

  def update(self, packets, monotonic_now: float, wall_now: float) -> dict:
    updated = self.parser.update(fresh_packets(self.parser, packets, monotonic_now))
    for metric, message, signal, maximum in (
      ("battery_percent", "BMS_socStatus", "BMS_socUI", 100),
      ("odometer_km", "UI_odo", "UI_odometer", 0xFFFFFE * 0.1),
    ):
      if self.parser.dbc.name_to_msg[message].address not in updated:
        continue
      value = self.parser.vl[message][signal]
      received = self.parser.ts_nanos[message][signal] / 1e9
      previous = self.candidates.get(metric)
      if previous is not None and received < previous[3]:
        continue
      if math.isfinite(value) and 0 <= value <= maximum:
        self.candidates[metric] = (value, wall_now - (monotonic_now - received), f"tesla_model3_vehicle:{message}.{signal}", received)
      else:
        self.candidates.pop(metric, None)
    return {metric: sample[:3] for metric, sample in self.candidates.items()
            if 0 <= monotonic_now - sample[3] <= FRAME_MAX_AGE}


def adapter_for(CP):
  # A DBC match limits this to MQB (not PQ, MLB, MEB or MQB Evo), and requires
  # a real identified car. In particular this includes AUDI_A3_MK3 / 8V.
  if not CP.notCar and CP.brand == "volkswagen" and DBC.get(CP.carFingerprint, {}).get(Bus.pt) == "vw_mqb":
    return VolkswagenMQBAdapter(CP)
  if not CP.notCar and CP.brand == "tesla" and CP.carFingerprint == TESLA.TESLA_MODEL_3:
    return TeslaModel3Adapter()
  return None
