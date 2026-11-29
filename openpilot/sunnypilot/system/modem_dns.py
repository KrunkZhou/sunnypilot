"""Keep public cellular DNS while AGNOS owns the modem process.

The runtime service override and script disappear on reboot. The copied script
also survives switching to a branch that does not contain this module.
"""
from __future__ import annotations

import argparse
import inspect
import logging
import os
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile


PUBLIC_DNS = ("8.8.8.8", "1.1.1.1")
OS_MODEM = Path("/usr/comma/modem.py")
RUNTIME_SCRIPT = Path("/run/sunnypilot/modem_dns.py")
DROP_IN = Path("/run/systemd/system/modem.service.d/90-sunnypilot-public-dns.conf")
SERVICE_OVERRIDE = f"[Service]\nExecStart=\nExecStart=/usr/bin/python3 -u {RUNTIME_SCRIPT}\n".encode()


def load_modem(path: Path = OS_MODEM) -> dict:
  # AGNOS 20.6 owns PPP and its resolver setup. Inspect the installed API before
  # changing the service; never run another modem manager alongside it.
  modem = runpy.run_path(str(path), run_name="sunnypilot_agnos_modem")
  command, cls, main = modem.get("PPPD_CMD"), modem.get("Modem"), modem.get("main")
  dns_reader = getattr(cls, "_read_cellular_dns", None)
  if (not isinstance(command, list) or not all(isinstance(arg, str) for arg in command) or "pppd" not in command or
      not callable(dns_reader) or list(inspect.signature(dns_reader).parameters) != ["self"] or
      not callable(main) or inspect.signature(main).parameters):
    raise RuntimeError("installed AGNOS modem does not support the public-DNS override")
  return modem


def configure_public_dns(modem: dict) -> None:
  # Mutate the command in place: functions loaded by runpy retain its globals.
  modem["PPPD_CMD"][:] = [arg for arg in modem["PPPD_CMD"] if arg != "usepeerdns"]
  modem["Modem"]._read_cellular_dns = lambda self: list(PUBLIC_DNS)


def run_modem() -> None:
  try:
    modem = load_modem()
    configure_public_dns(modem)
  except Exception:
    logging.exception("Public cellular DNS unavailable; starting the unchanged AGNOS modem")
    os.execv(sys.executable, [sys.executable, "-u", str(OS_MODEM)])
    return
  modem["main"]()


def write_file(path: Path, content: bytes | None) -> None:
  if content is None:
    subprocess.run(["sudo", "rm", "-f", str(path)], check=True)
    return
  with tempfile.NamedTemporaryFile() as source:
    source.write(content)
    source.flush()
    subprocess.run(["sudo", "install", "-D", "-m", "644", source.name, str(path)], check=True)


def restart_service() -> None:
  subprocess.run(["sudo", "systemctl", "daemon-reload"], check=True)
  subprocess.run(["sudo", "systemctl", "restart", "modem.service"], check=True)


def install() -> bool:
  try:
    load_modem()
    script = Path(__file__).read_bytes()
    previous = {path: path.read_bytes() if path.exists() else None for path in (RUNTIME_SCRIPT, DROP_IN)}
  except Exception:
    logging.exception("Public cellular DNS unavailable; leaving the existing modem service unchanged")
    return False

  if previous[RUNTIME_SCRIPT] == script and previous[DROP_IN] == SERVICE_OVERRIDE:
    return True

  try:
    write_file(RUNTIME_SCRIPT, script)
    write_file(DROP_IN, SERVICE_OVERRIDE)
    restart_service()
    return True
  except Exception:
    logging.exception("Public cellular DNS activation failed; restoring the previous modem service")
    try:
      for path, content in previous.items():
        write_file(path, content)
      restart_service()
    except Exception:
      logging.exception("Could not restore the previous modem service")
    return False


if __name__ == "__main__":
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument("--install", action="store_true")
  args = parser.parse_args()
  logging.basicConfig(level=logging.INFO, format="public-cellular-dns: %(message)s")
  if args.install:
    sys.exit(0 if install() else 1)
  run_modem()
