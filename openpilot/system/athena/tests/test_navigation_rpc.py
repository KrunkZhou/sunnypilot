"""Exercise the navigation RPCs without compiled device dependencies."""
import json

import pytest

from openpilot.system.athena.rpc import handle
from openpilot.system.athena.tests.test_custom_rpc import load_custom_rpc


@pytest.fixture
def navigation_rpc():
  namespace, params = load_custom_rpc()

  def call(method, arguments=None):
    return json.loads(handle({"jsonrpc": "2.0", "id": 1, "method": method, "params": arguments}, namespace["dispatcher"]))

  return call, params


@pytest.mark.parametrize("metadata", [{}, {"place_name": "Home", "place_details": "Toronto"},
                                      {"place_name": "", "place_details": ""},
                                      {"place_name": None, "place_details": None}])
def test_set_destination_accepts_current_and_legacy_clients(navigation_rpc, metadata):
  call, params = navigation_rpc
  coordinates = {"latitude": 43.65, "longitude": -79.38}
  response = call("setNavDestination", coordinates | metadata)
  assert response == {"jsonrpc": "2.0", "id": 1, "result": {"success": 1}}
  expected = coordinates | {key: value for key, value in metadata.items() if value is not None}
  params.put.assert_called_once_with("NavDestination", expected, block=True)


@pytest.mark.parametrize("latitude,longitude", [(91, 0), (0, -181), (float("nan"), 0), (0, float("inf")), (True, 0), ("43", 0)])
def test_invalid_legacy_destination_does_not_overwrite_route(navigation_rpc, latitude, longitude):
  call, params = navigation_rpc
  response = call("setNavDestination", {"latitude": latitude, "longitude": longitude, "place_name": "Home", "place_details": "Toronto"})
  assert response["error"]["code"] == -32602
  params.put.assert_not_called()


def test_clear_destination_remains_registered(navigation_rpc):
  call, params = navigation_rpc
  assert call("clearNavDestination")["result"] == {"success": 1}
  params.remove.assert_called_once_with("NavDestination")
