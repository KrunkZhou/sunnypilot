"""Run the actual custom RPC registrations with only native boundaries isolated."""
import ast
import json
import re
from pathlib import Path
from urllib.parse import urlsplit
from unittest.mock import Mock, patch

import pytest

from openpilot.system.athena import rpc
from openpilot.sunnypilot.system import remote_maps, remote_models, remote_settings, ui_lock


SOURCE = Path(__file__).resolve().parents[1] / "athenad.py"
METHODS = {"getVehicleState", "getDeviceSettings", "setDeviceSetting", "getDeviceModels", "manageDeviceModels",
           "getDeviceMaps", "manageDeviceMaps", "getDeviceUiLock", "applyDeviceUiLock", "register_ui_lock_methods",
           "setNavDestination", "clearNavDestination", "primary_proxy_uri", "startLocalProxy"}
CONSTANTS = {"SETTING_VALUE", "MODEL_REF", "MODEL_COMMAND", "MAP_REGION", "MAP_COMMAND", "COMMA_PROXY_URI"}


def load_custom_rpc():
  nodes = [node for node in ast.parse(SOURCE.read_text()).body
           if (isinstance(node, ast.FunctionDef) and node.name in METHODS) or
           (isinstance(node, ast.Assign) and any(isinstance(target, ast.Name) and target.id in CONSTANTS for target in node.targets))]
  params = Mock()
  params.get.return_value = "0123456789abcdef"
  namespace = vars(rpc).copy() | {"dispatcher": rpc.Dispatcher(), "Params": lambda: params, "re": re, "urlsplit": urlsplit,
                                 "ATHENA_HOST": "wss://rtzs.example.test/base", "LOCAL_PORT_WHITELIST": {22}}
  exec(compile(ast.Module(body=nodes, type_ignores=[]), str(SOURCE), "exec"), namespace)
  return namespace, params


def call(namespace, method, arguments=None):
  return json.loads(rpc.handle({"jsonrpc": "2.0", "id": 1, "method": method, "params": arguments}, namespace["dispatcher"]))


@pytest.mark.parametrize("value", [True, 3, 2.5, "custom", ""])
def test_setting_dispatch_preserves_values_and_optional_confirmation(value):
  namespace, _ = load_custom_rpc()
  with patch.object(remote_settings, "set_device_setting", return_value={"status": "saved"}) as write:
    assert call(namespace, "setDeviceSetting", {"key": "TorqueControlTune", "value": value, "expected_value": None})["result"] == {"status": "saved"}
    write.assert_called_once_with("TorqueControlTune", value, None, False)


@pytest.mark.parametrize("arguments", [
  {"action": "select", "source": "chestnut", "ref": "bundle", "expected_ref": None, "expected_operation_id": None},
  {"action": "reset", "source": "qcom", "expected_ref": "bundle", "expected_operation_id": None},
  {"action": "refresh", "expected_operation_id": "observed"},
  {"action": "clear_cache", "expected_operation_id": None, "confirmed": True},
  {"action": "cancel", "operation_id": "observed"},
  {"action": "set_favorite", "ref": "bundle", "enabled": True, "expected_membership": False},
])
def test_model_dispatch_preserves_all_command_shapes(arguments):
  namespace, _ = load_custom_rpc()
  with patch.object(remote_models, "manage_device_models", return_value={"status": "accepted"}) as write:
    assert call(namespace, "manageDeviceModels", arguments)["result"] == {"status": "accepted"}
    write.assert_called_once_with(arguments["action"], **{key: value for key, value in arguments.items() if key != "action"})


@pytest.mark.parametrize("arguments", [
  {"action": "download", "country": "CA", "state": None, "country_title": "Canada", "state_title": None,
   "expected_selection": {"country": None, "state": None}, "expected_operation_id": None},
  {"action": "download", "country": "US", "state": "NY", "country_title": "United States", "state_title": "New York",
   "expected_selection": {"country": "US", "state": "All"}, "expected_operation_id": "observed"},
  {"action": "check_updates", "expected_selection": {"country": "CA", "state": None}, "expected_operation_id": None},
  {"action": "delete", "expected_selection": {"country": None, "state": None}, "expected_operation_id": None, "confirmed": True},
])
def test_map_dispatch_preserves_all_command_shapes(arguments):
  namespace, _ = load_custom_rpc()
  with patch.object(remote_maps, "manage_device_maps", return_value={"status": "accepted"}) as write:
    assert call(namespace, "manageDeviceMaps", arguments)["result"] == {"status": "accepted"}
    write.assert_called_once_with(arguments["action"], **{key: value for key, value in arguments.items() if key != "action"})


@pytest.mark.parametrize("method,arguments,module,function", [
  ("setDeviceSetting", {"key": "Foo", "value": [], "expected_value": None}, remote_settings, "set_device_setting"),
  ("setDeviceSetting", {"key": "Foo", "value": float("nan"), "expected_value": None}, remote_settings, "set_device_setting"),
  ("setDeviceSetting", {"key": "Foo", "value": True, "expected_value": False, "confirmed": 1}, remote_settings, "set_device_setting"),
  ("manageDeviceModels", {"action": "refresh", "expected_operation_id": None, "extra": True}, remote_models, "manage_device_models"),
  ("manageDeviceModels", {"action": "set_favorite", "ref": "a;b", "enabled": True, "expected_membership": False}, remote_models, "manage_device_models"),
  ("manageDeviceModels", {"action": "clear_cache", "expected_operation_id": None, "confirmed": "yes"}, remote_models, "manage_device_models"),
  ("manageDeviceMaps", {"action": "delete", "expected_selection": {}, "expected_operation_id": None, "confirmed": True}, remote_maps, "manage_device_maps"),
  ("manageDeviceMaps", {"action": "delete", "expected_selection": {"country": None, "state": None, "extra": 1},
                        "expected_operation_id": None, "confirmed": True}, remote_maps, "manage_device_maps"),
])
def test_invalid_rpc_arguments_never_reach_service(method, arguments, module, function):
  namespace, _ = load_custom_rpc()
  with patch.object(module, function) as write:
    assert call(namespace, method, arguments)["error"]["code"] == rpc.INVALID_PARAMS
    write.assert_not_called()


def test_ui_lock_registration_dispatch_and_persistence(tmp_path):
  namespace, _ = load_custom_rpc()
  assert call(namespace, "getDeviceUiLock")["error"]["code"] == rpc.METHOD_NOT_FOUND
  namespace["register_ui_lock_methods"]()
  store = ui_lock.UiLockStore(tmp_path / "lock")
  command = {"sequence": "1", "command_id": "c350560e-1b15-4f5e-b3dc-d60bba84dc8b", "action": "lock",
             "message": "Return to owner", "salt": "12" * 16, "verifier": "34" * 32}
  with patch.object(ui_lock, "get_store", return_value=store):
    assert call(namespace, "applyDeviceUiLock", command)["result"]["status"] == "applied"
    before = store.path.read_bytes()
    assert call(namespace, "applyDeviceUiLock", command)["result"]["status"] == "duplicate"
    assert call(namespace, "getDeviceUiLock")["result"]["locked"]
    for replacement in ({"sequence": 2}, {"salt": "bad"}, {"message": "control\x00"}, {"command_id": "bad"}):
      assert call(namespace, "applyDeviceUiLock", command | replacement)["error"]["code"] == rpc.INVALID_PARAMS
      assert store.path.read_bytes() == before
    assert call(namespace, "applyDeviceUiLock", {"sequence": "2", "command_id": "0c43436a-b0eb-4c47-ad5d-4b16a7b84c03",
                                                  "action": "unlock"})["result"]["status"] == "applied"
    assert not ui_lock.UiLockStore(store.root).snapshot()["locked"]


@pytest.mark.parametrize("uri,allowed", [
  ("wss://ssh.comma.ai/0123456789abcdef", True),
  ("wss://rtzs.example.test/base/ws/v2/0123456789abcdef/ssh/c350560e-1b15-4f5e-b3dc-d60bba84dc8b", True),
  ("wss://evil.example/base/ws/v2/0123456789abcdef/ssh/c350560e-1b15-4f5e-b3dc-d60bba84dc8b", False),
  ("wss://rtzs.example.test/base/ws/v2/1111111111111111/ssh/c350560e-1b15-4f5e-b3dc-d60bba84dc8b", False),
  ("wss://rtzs.example.test/base/ws/v2/0123456789abcdef/ssh/c350560e-1b15-4f5e-b3dc-d60bba84dc8b?redirect=evil", False),
  ("wss://rtzs.example.test@evil.example/base/ws/v2/0123456789abcdef/ssh/c350560e-1b15-4f5e-b3dc-d60bba84dc8b", False),
  ("ws://rtzs.example.test/base/ws/v2/0123456789abcdef/ssh/c350560e-1b15-4f5e-b3dc-d60bba84dc8b", False),
  ("wss://rtzs.example.test:444/base/ws/v2/0123456789abcdef/ssh/c350560e-1b15-4f5e-b3dc-d60bba84dc8b", False),
])
def test_proxy_dispatch_restricts_origin_route_and_device(uri, allowed):
  namespace, _ = load_custom_rpc()
  connection = Mock()
  namespace.update(cloudlog=Mock(), Api=Mock(return_value=Mock(get_token=lambda: "token")), create_connection=connection,
                   start_local_proxy_shim=Mock(return_value={"success": 1}))
  response = call(namespace, "startLocalProxy", {"remote_ws_uri": uri, "local_port": 8022})
  if allowed:
    assert response["result"] == {"success": 1}
    connection.assert_called_once_with(uri, cookie="jwt=token", redirect_limit=0, enable_multithread=True)
  else:
    assert response["error"]["code"] == rpc.INVALID_PARAMS
    connection.assert_not_called()
