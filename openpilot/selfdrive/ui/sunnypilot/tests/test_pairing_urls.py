from unittest import mock

from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.ui.lib import prime_state
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.connect_phone import ConnectPhoneLayout
from openpilot.selfdrive.ui.widgets import pairing_dialog


class TestPairingUrls(OpenpilotTestCase):
  def test_account_qr_uses_configured_host(self):
    state = prime_state.PrimeState()
    state._params.put("DongleId", "test-device")
    with mock.patch.object(prime_state, "CONNECT_HOST", "https://connect.example"), mock.patch.object(prime_state, "Api") as api:
      api.return_value.get_token.return_value = "test-token"
      assert state.get_pairing_url() == "https://connect.example/?pair=test-token"
      api.assert_called_once_with("test-device")
      api.return_value.get_token.assert_called_once_with({"pair": True})

  def test_phone_qr_uses_bluetooth_window(self):
    dialog = object.__new__(ConnectPhoneLayout)
    dialog.qr_texture = None
    dialog._qr_source = ""
    dialog._window = {"state": "open", "qr": "bluetooth-payload"}
    with mock.patch.object(pairing_dialog, "make_texture", return_value=None) as make_texture, mock.patch.object(pairing_dialog, "ui_state") as ui:
      dialog._check_qr_refresh()
      make_texture.assert_called_once_with("bluetooth-payload")
      ui.prime_state.get_pairing_url.assert_not_called()
