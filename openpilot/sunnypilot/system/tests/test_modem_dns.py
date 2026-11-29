import tempfile
import unittest
from pathlib import Path
from unittest import mock

from openpilot.sunnypilot.system import modem_dns


class TestModemDns(unittest.TestCase):
  def test_policy_changes_os_modem_before_it_starts(self):
    with tempfile.TemporaryDirectory() as directory:
      path = Path(directory) / "modem.py"
      path.write_text('''
PPPD_CMD = ["sudo", "pppd", "/dev/modem_at1", "usepeerdns", "noauth"]
class Modem:
  def _read_cellular_dns(self):
    raise AssertionError("carrier DNS must not be queried")
def main():
  return PPPD_CMD, Modem()._read_cellular_dns()
''')
      modem = modem_dns.load_modem(path)
      modem_dns.configure_public_dns(modem)
      command, servers = modem["main"]()
      self.assertEqual(command, ["sudo", "pppd", "/dev/modem_at1", "noauth"])
      self.assertEqual(servers, ["8.8.8.8", "1.1.1.1"])
      servers.clear()
      self.assertEqual(modem["main"]()[1], ["8.8.8.8", "1.1.1.1"])

  def test_incompatible_os_modem_is_rejected(self):
    with tempfile.TemporaryDirectory() as directory:
      path = Path(directory) / "modem.py"
      path.write_text('PPPD_CMD = ["pppd"]\nclass Modem: pass\ndef main(): pass\n')
      with self.assertRaisesRegex(RuntimeError, "does not support"):
        modem_dns.load_modem(path)

  def test_runtime_incompatibility_falls_back_to_os_modem(self):
    with mock.patch.object(modem_dns, "load_modem", side_effect=RuntimeError("unsupported")), \
         mock.patch.object(modem_dns.os, "execv") as execute, self.assertLogs(level="ERROR"):
      modem_dns.run_modem()
    execute.assert_called_once_with(modem_dns.sys.executable, [modem_dns.sys.executable, "-u", str(modem_dns.OS_MODEM)])


class TestModemDnsInstall(unittest.TestCase):
  def setUp(self):
    self.directory = tempfile.TemporaryDirectory()
    self.addCleanup(self.directory.cleanup)
    root = Path(self.directory.name)
    self.script, self.drop_in = root / "run/modem_dns.py", root / "run/modem.service.d/override.conf"
    self.addCleanup(mock.patch.stopall)
    mock.patch.object(modem_dns, "RUNTIME_SCRIPT", self.script).start()
    mock.patch.object(modem_dns, "DROP_IN", self.drop_in).start()
    self.preflight = mock.patch.object(modem_dns, "load_modem").start()
    self.restart = mock.patch.object(modem_dns, "restart_service").start()
    self.write = mock.patch.object(modem_dns, "write_file", side_effect=self.write_file).start()

  @staticmethod
  def write_file(path, content):
    if content is None:
      path.unlink(missing_ok=True)
    else:
      path.parent.mkdir(parents=True, exist_ok=True)
      path.write_bytes(content)

  def test_install_is_idempotent_and_independent_of_checkout(self):
    self.assertTrue(modem_dns.install())
    self.assertEqual(self.script.read_bytes(), Path(modem_dns.__file__).read_bytes())
    self.assertEqual(self.drop_in.read_bytes(), modem_dns.SERVICE_OVERRIDE)
    self.assertIn(b"ExecStart=/usr/bin/python3 -u /run/sunnypilot/modem_dns.py", self.drop_in.read_bytes())
    self.assertTrue(modem_dns.install())
    self.restart.assert_called_once_with()
    self.assertEqual(self.write.call_count, 2)

  def test_preflight_failure_does_not_touch_existing_service(self):
    self.preflight.side_effect = RuntimeError("unsupported")
    with self.assertLogs(level="ERROR"):
      self.assertFalse(modem_dns.install())
    self.write.assert_not_called()
    self.restart.assert_not_called()

  def test_failed_activation_restores_previous_override(self):
    self.write_file(self.script, b"previous script")
    self.write_file(self.drop_in, b"previous override")
    self.restart.side_effect = [RuntimeError("restart failed"), None]
    with self.assertLogs(level="ERROR"):
      self.assertFalse(modem_dns.install())
    self.assertEqual(self.script.read_bytes(), b"previous script")
    self.assertEqual(self.drop_in.read_bytes(), b"previous override")
    self.assertEqual(self.restart.call_count, 2)

  def test_failed_first_activation_removes_override(self):
    self.restart.side_effect = [RuntimeError("restart failed"), None]
    with self.assertLogs(level="ERROR"):
      self.assertFalse(modem_dns.install())
    self.assertFalse(self.script.exists())
    self.assertFalse(self.drop_in.exists())
    self.assertEqual(self.restart.call_count, 2)


if __name__ == "__main__":
  unittest.main()
