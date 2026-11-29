"""Exercise Athena's actual retry functions without compiled device dependencies."""
import ast
from collections.abc import Callable
from pathlib import Path
import math
import multiprocessing
import random
import sys
import threading
from types import SimpleNamespace
from unittest.mock import Mock, patch

import pytest


ATHENA = Path(__file__).resolve().parents[1] / "athenad.py"


class FakeClock:
  def __init__(self):
    self.mono = 100.0
    self.wall = 1000.0

  def monotonic(self):
    return self.mono

  def time(self):
    return self.wall

  def advance(self, seconds):
    self.mono += seconds
    self.wall += seconds

  @property
  def offset(self):
    return self.wall - self.mono


class FakeEvent:
  def __init__(self, clock, on_wait=None):
    self.clock = clock
    self.on_wait = on_wait
    self.waits = []
    self.stopped = False

  def is_set(self):
    return self.stopped

  def set(self):
    self.stopped = True

  def wait(self, seconds):
    if not self.stopped:
      self.waits.append(seconds)
      self.clock.advance(seconds)
      if self.on_wait is not None:
        self.on_wait(self)
    return self.stopped


class WebSocketFailure(Exception):
  status_code = 401


class FakeSubMaster:
  def __init__(self):
    self.updated = {"deviceState": False}
    self.valid = {"deviceState": False}
    self.pending = None
    self.state = None

  def publish(self, network_type, *, valid=True, strength=0, metered=False):
    self.pending = (SimpleNamespace(networkType=SimpleNamespace(raw=network_type), networkStrength=strength, networkMetered=metered), valid)

  def update(self, timeout):
    assert timeout == 0
    self.updated["deviceState"] = self.pending is not None
    if self.pending is not None:
      self.state, self.valid["deviceState"] = self.pending
      self.pending = None

  def __getitem__(self, service):
    assert service == "deviceState"
    return self.state


@pytest.fixture
def retry_code():
  tree = ast.parse(ATHENA.read_text())
  names = {"backoff", "RetryNetworkMonitor", "wait_for_retry", "run_session", "run_vehicle_telemetry", "main"}
  functions = [node for node in tree.body if isinstance(node, (ast.FunctionDef, ast.ClassDef)) and node.name in names]
  clock = FakeClock()
  namespace = {"time": clock, "threading": threading, "random": random, "Callable": Callable, "math": math, "sys": sys,
               "NetworkType": SimpleNamespace(none=0), "messaging": SimpleNamespace(SubMaster=Mock(return_value=FakeSubMaster()))}
  exec(compile(ast.Module(body=functions, type_ignores=[]), str(ATHENA), "exec"), namespace)
  return namespace, clock


@pytest.mark.parametrize("wall_shift", [0.0, 4.0, -4.0])
def test_startup_preserves_delay_without_material_clock_step(retry_code, wall_shift):
  namespace, clock = retry_code
  offset = clock.offset
  clock.wall += wall_shift
  event = FakeEvent(clock)
  namespace["wait_for_retry"](6.25, event, offset)
  assert clock.mono == 106.25
  assert event.waits == [1.0] * 6 + [0.25]


@pytest.mark.parametrize("wall_shift", [5.0, -5.0, 5_210_405.0, -5_210_405.0])
def test_clock_step_during_connection_skips_remaining_startup_backoff(retry_code, wall_shift):
  namespace, clock = retry_code
  offset = clock.offset
  clock.advance(2.0)
  clock.wall += wall_shift
  event = FakeEvent(clock)
  namespace["wait_for_retry"](63.0, event, offset)
  assert event.waits == []
  assert clock.mono == 102.0


@pytest.mark.parametrize("wall_shift", [10.0, -10.0])
def test_clock_step_during_wait_wakes_at_next_poll(retry_code, wall_shift):
  namespace, clock = retry_code

  def correct_clock(event):
    if len(event.waits) == 3:
      clock.wall += wall_shift

  event = FakeEvent(clock, correct_clock)
  namespace["wait_for_retry"](63.0, event, clock.offset)
  assert event.waits == [1.0, 1.0, 1.0]
  assert clock.mono == 103.0


def test_shutdown_interrupts_startup_wait(retry_code):
  namespace, clock = retry_code
  event = FakeEvent(clock, lambda event: event.set())
  namespace["wait_for_retry"](63.0, event, clock.offset)
  assert event.waits == [1.0]
  namespace["wait_for_retry"](63.0, event, clock.offset)
  assert event.waits == [1.0]


def test_post_connect_wait_ignores_clock_changes_and_stays_interruptible(retry_code):
  namespace, clock = retry_code
  event = FakeEvent(clock, lambda event: setattr(clock, "wall", clock.wall + 100_000.0))
  namespace["wait_for_retry"](63.0, event)
  assert event.waits == [63.0]
  assert clock.mono == 163.0
  event.set()
  namespace["wait_for_retry"](63.0, event)
  assert event.waits == [63.0]


def test_zero_backoff_does_not_wait(retry_code):
  namespace, clock = retry_code
  event = FakeEvent(clock)
  namespace["wait_for_retry"](0, event, clock.offset)
  assert event.waits == []


@pytest.mark.parametrize("first_type, expected_change", [(0, False), (1, True)])
def test_network_first_valid_report_and_consumed_updates(retry_code, first_type, expected_change):
  namespace, _ = retry_code
  monitor = namespace["RetryNetworkMonitor"]()
  namespace["messaging"].SubMaster.assert_called_once_with(["deviceState"])
  assert not monitor.changed()
  monitor.sm.publish(first_type, valid=False)
  assert not monitor.changed()
  assert monitor.network_type is None
  monitor.sm.publish(first_type)
  assert monitor.changed() is expected_change
  assert not monitor.changed()
  monitor.sm.publish(first_type)
  assert not monitor.changed()


@pytest.mark.parametrize("before, after", [(0, 1), (1, 4), (4, 6), (6, 0)])
def test_network_type_changes_wake_retry_wait(retry_code, before, after):
  namespace, clock = retry_code
  monitor = namespace["RetryNetworkMonitor"]()
  monitor.sm.publish(before)
  monitor.changed()

  def change_network(event):
    if len(event.waits) == 3:
      monitor.sm.publish(after)

  event = FakeEvent(clock, change_network)
  namespace["wait_for_retry"](63, event, network_changed=monitor.changed)
  assert event.waits == [1.0] * 3
  assert clock.mono == 103.0
  assert not monitor.changed()


def test_same_network_and_invalid_reports_preserve_entire_backoff(retry_code):
  namespace, clock = retry_code
  monitor = namespace["RetryNetworkMonitor"]()
  monitor.sm.publish(1)
  monitor.changed()

  def publish_status(event):
    if len(event.waits) == 2:
      monitor.sm.publish(4, valid=False)
    else:
      monitor.sm.publish(1, strength=len(event.waits) % 5, metered=bool(len(event.waits) % 2))

  event = FakeEvent(clock, publish_status)
  namespace["wait_for_retry"](6.25, event, network_changed=monitor.changed)
  assert event.waits == [1.0] * 6 + [0.25]
  assert clock.mono == 106.25
  assert monitor.network_type == 1


def test_shutdown_interrupts_network_retry_wait(retry_code):
  namespace, clock = retry_code
  monitor = namespace["RetryNetworkMonitor"]()
  event = FakeEvent(clock, lambda event: event.set())
  namespace["wait_for_retry"](63, event, network_changed=monitor.changed)
  assert event.waits == [1.0]
  namespace["wait_for_retry"](63, event, network_changed=monitor.changed)
  assert event.waits == [1.0]



class FakeProcess:
  def __init__(self, *, alive=True, exitcode=0):
    self.alive = alive
    self.exitcode = exitcode
    self.killed = False
    self.joins = []

  def is_alive(self):
    return self.alive

  def kill(self):
    self.killed = True
    self.alive = False

  def join(self, timeout=None):
    self.joins.append(timeout)


def supervisor(namespace, clock, on_session, on_wait=None):
  event = FakeEvent(clock, on_wait)
  shared = [threading.Event() for _ in range(3)]
  context = SimpleNamespace(Event=Mock(side_effect=shared))
  sessions, workers = [], []
  params = Mock()
  params.get.return_value = "test-dongle"
  clip = Mock()

  def fork(target, *args):
    if target is namespace["run_session"]:
      process = on_session(len(sessions), args, event)
      sessions.append(process)
    else:
      process = FakeProcess()
      if target is namespace["run_vehicle_telemetry"]:
        # A graceful worker exits after the shared stop signal.
        process.is_alive = lambda: not shared[1].is_set()
      workers.append((target, args, process))
    return process

  namespace.update(register_ui_lock_methods=Mock(), set_core_affinity=Mock(), Params=lambda: params,
                   ATHENA_HOST="wss://test.invalid", cloudlog=Mock(), fork=fork, video_clips=SimpleNamespace(worker=clip),
                   get_route_source=Mock(return_value="192.0.2.1"), multiprocessing=SimpleNamespace(get_context=lambda _: context),
                   backoff=Mock(return_value=31))
  return event, shared, sessions, workers, params


@pytest.mark.parametrize("wall_shift", [5.0, -5.0, 5_210_405.0])
def test_supervisor_retries_after_startup_clock_correction(retry_code, wall_shift):
  namespace, clock = retry_code
  attempts = []

  def session(index, args, event):
    attempts.append((clock.mono, args[2]))
    if index == 0:
      clock.wall += wall_shift
    else:
      event.set()
    return FakeProcess(alive=False, exitcode=1)

  event, _, _, workers, params = supervisor(namespace, clock, session)
  namespace["main"](event)
  assert [retry for _, retry in attempts] == [0, 1]
  assert attempts[1][0] == pytest.approx(100.1)
  assert len(workers) == 2  # clip and telemetry persist across connection attempts
  params.remove.assert_called_once_with("LastAthenaPingTime")


def test_supervisor_preserves_backoff_after_first_connection(retry_code):
  namespace, clock = retry_code
  attempts = []

  def session(index, args, event):
    attempts.append(clock.mono)
    if index == 0:
      args[3].set()  # successful connection occurred before the clock correction
      clock.wall += 100_000
    else:
      event.set()
    return FakeProcess(alive=False, exitcode=1)

  event, _, _, _, _ = supervisor(namespace, clock, session)
  namespace["main"](event)
  assert attempts[1] - attempts[0] == pytest.approx(31.1, abs=0.11)


def test_supervisor_network_change_replaces_only_session(retry_code):
  namespace, clock = retry_code
  route = ["192.0.2.1"]
  attempts = []

  def on_wait(event):
    if len(event.waits) == 3:
      route[0] = "192.0.2.2"

  def session(index, args, event):
    attempts.append(args[2])
    if index:
      event.set()
    return FakeProcess()

  event, shared, sessions, workers, _ = supervisor(namespace, clock, session, on_wait)
  namespace["get_route_source"] = lambda: route[0]
  namespace["main"](event)
  assert attempts == [0, 0]
  assert all(process.killed and process.joins for process in sessions)
  assert len(workers) == 2
  assert workers[1][1] == (shared[1], shared[2])
  assert shared[1].is_set()
  assert not workers[1][2].killed  # telemetry gets graceful shutdown before forced termination


def test_supervisor_shutdown_interrupts_failed_session_backoff(retry_code):
  namespace, clock = retry_code

  def on_wait(event):
    if len(event.waits) == 4:
      event.set()

  event, shared, sessions, workers, _ = supervisor(namespace, clock, lambda *_: FakeProcess(alive=False, exitcode=1), on_wait)
  namespace["main"](event)
  assert len(sessions) == 1
  assert len(event.waits) == 4
  assert shared[1].is_set()
  assert all(process.joins for _, _, process in workers)


def test_supervisor_restarts_failed_telemetry_without_reconnecting(retry_code):
  namespace, clock = retry_code

  def on_wait(event):
    if len(event.waits) == 1:
      workers[1][2].is_alive = lambda: False
    else:
      event.set()

  event, _, sessions, workers, _ = supervisor(namespace, clock, lambda *_: FakeProcess(), on_wait)
  namespace["main"](event)
  assert len(sessions) == 1
  assert len(workers) == 3
  assert workers[1][0] is workers[2][0] is namespace["run_vehicle_telemetry"]
  assert workers[1][1] == workers[2][1]
  assert workers[1][2].joins == [None]


@pytest.mark.parametrize("status,expected", [(401, 401), ("private body", None), (True, None)])
def test_session_failure_metadata_is_sanitized(retry_code, status, expected):
  namespace, _ = retry_code
  failure = WebSocketFailure("secret response body and cookie")
  failure.status_code = status
  namespace.update(die_with_parent=Mock(), cloudlog=Mock(), Api=lambda _: SimpleNamespace(get_token=lambda: "private-token"),
                   create_connection=Mock(side_effect=failure), WebSocketException=WebSocketFailure)
  with pytest.raises(SystemExit) as result:
    namespace["run_session"]("wss://test.invalid/ws/v2/test-dongle", "test-dongle", 2)
  assert result.value.code == 1
  namespace["cloudlog"].event.assert_any_call("athenad.main.connection_failed", error_type="WebSocketFailure", retries=3, http_status=expected)
  assert "secret" not in str(namespace["cloudlog"].mock_calls)
  assert "private" not in str(namespace["cloudlog"].mock_calls)


def test_session_refreshes_token_and_signals_shared_events_after_connection(retry_code):
  namespace, clock = retry_code
  event = threading.Event()
  event.set()
  connected, recovered = threading.Event(), threading.Event()
  connect = Mock(return_value=Mock())
  namespace.update(die_with_parent=Mock(), cloudlog=Mock(), Api=lambda _: SimpleNamespace(get_token=lambda: str(clock.wall)),
                   create_connection=connect, WebSocketException=WebSocketFailure, UploadQueueCache=Mock(), upload_queue=Mock(),
                   HANDLER_THREADS=1, threading=SimpleNamespace(Event=lambda: event, Thread=Mock()))
  for name in ("ws_manage", "ws_recv", "ws_send", "upload_handler", "log_handler", "stat_handler", "jsonrpc_handler"):
    namespace[name] = Mock()
  namespace["run_session"]("wss://test.invalid", "test", 0, connected, recovered)
  clock.wall += 100_000
  namespace["run_session"]("wss://test.invalid", "test", 1, connected, recovered)
  assert [item.kwargs["cookie"] for item in connect.call_args_list] == ["jwt=1000.0", "jwt=101000.0"]
  assert connected.is_set() and recovered.is_set()


def test_telemetry_child_starts_threads_and_joins_them_after_stop(retry_code):
  namespace, _ = retry_code
  stopped, recovered = Mock(), Mock()
  workers = [Mock(), Mock()]
  start = Mock(return_value=workers)
  namespace["die_with_parent"] = Mock()
  with patch.dict(sys.modules, {"openpilot.system.vehicle_telemetry.collector": SimpleNamespace(start_workers=start)}):
    namespace["run_vehicle_telemetry"](stopped, recovered)
  start.assert_called_once_with(stopped, recovered)
  stopped.wait.assert_called_once_with()
  for worker in workers:
    worker.join.assert_called_once_with(timeout=5)


def test_session_reconnect_wakes_uploader_across_process_boundary(retry_code):
  from openpilot.system.vehicle_telemetry import uploader

  namespace, _ = retry_code
  context = multiprocessing.get_context("fork")
  connected, recovered = context.Event(), context.Event()
  finished = threading.Event()
  finished.set()
  namespace.update(die_with_parent=Mock(), cloudlog=Mock(), Api=lambda _: SimpleNamespace(get_token=lambda: "token"),
                   create_connection=Mock(), WebSocketException=WebSocketFailure, UploadQueueCache=Mock(), upload_queue=Mock(),
                   HANDLER_THREADS=1, threading=SimpleNamespace(Event=lambda: finished, Thread=Mock()))
  for name in ("ws_manage", "ws_recv", "ws_send", "upload_handler", "log_handler", "stat_handler", "jsonrpc_handler"):
    namespace[name] = Mock()
  process = context.Process(target=namespace["run_session"], args=("wss://test.invalid", "test", 0, connected, recovered))
  process.start()
  try:
    assert connected.wait(3)
    assert recovered.wait(3)
    process.join(timeout=3)
    assert process.exitcode == 0
  finally:
    if process.is_alive():
      process.kill()
      process.join()

  stopped = threading.Event()
  store, ordering, delivery = Mock(), Mock(), Mock()
  delivery.step.side_effect = lambda: stopped.set() or True
  with (patch.object(uploader, "Outbox", return_value=store), patch.object(uploader, "OrderingSync", return_value=ordering),
        patch.object(uploader, "Uploader", return_value=delivery),
        patch.dict(sys.modules, {"openpilot.common.swaglog": SimpleNamespace(cloudlog=Mock())})):
    uploader.upload_loop("unused.sqlite3", "boot", stopped, recovered)
  assert not recovered.is_set()
  store.db.execute.assert_called_once_with("UPDATE records SET retry_at=0,attempts=0 WHERE state='pending'")
  ordering.reconnect.assert_called_once_with()
  store.close.assert_called_once_with()
