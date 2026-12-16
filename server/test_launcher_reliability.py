"""Regression tests for the four launcher reliability bugs.

Each test pins a defect that was reproducible on a mock TV while the suite was
green:

1. ``/api/status`` reported ``mqtt.connected: true`` with no session, because
   ``TVBridge.connected`` is a ``threading.Event`` and an Event is always
   truthy.
2. Renaming an app in ``config.json`` (the shipped
   ``"tv channels\u25b6" -> "Live TV"``) made the tile launch by the renamed
   display name, which the TV does not know.
3. ``launch_home()`` matched the server port before the launcher identity, so
   an old server on the same port could win.
4. The settings page reported automatic return as active while the shipped
   ``config.json`` has ``watcher.enabled: false``.
"""

import json
import tempfile
import threading
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

from server import vidaa_server
from server.vidaa_server import TVBridge


class ConnectedFlagTests(unittest.TestCase):
    def test_unset_event_is_not_connected(self):
        bridge = Mock()
        bridge.connected = threading.Event()
        self.assertFalse(vidaa_server.mqtt_connected(bridge))

    def test_set_event_is_connected_and_clears_on_drop(self):
        event = threading.Event()
        bridge = object.__new__(TVBridge)
        bridge.connected = event

        event.set()
        self.assertTrue(vidaa_server.mqtt_connected(bridge))

        # an _on_disconnect must fall back immediately
        TVBridge._on_disconnect(bridge, None, None, 7, None)
        self.assertFalse(vidaa_server.mqtt_connected(bridge))

    def test_missing_or_plain_bool_values(self):
        self.assertFalse(vidaa_server.mqtt_connected(object()))
        self.assertFalse(vidaa_server.mqtt_connected(None))

        bridge = object.__new__(TVBridge)
        bridge.connected = True
        self.assertTrue(vidaa_server.mqtt_connected(bridge))

    def test_status_payload_does_not_report_a_false_connection(self):
        bridge = Mock()
        bridge.connected = threading.Event()
        bridge.host = ""
        bridge.state = None

        with patch.object(vidaa_server, "load_config", return_value={}), \
                patch.object(vidaa_server, "load_homebrew_catalog", return_value={}), \
                patch.object(vidaa_server, "TOKENS_FILE", "/nonexistent/tokens.json"):
            payload = vidaa_server.build_status_payload(bridge)

        self.assertFalse(payload["mqtt"]["connected"])


class RenamedAppLaunchTests(unittest.TestCase):
    """The tile ships a display name *and* the stable id it must launch."""

    def setUp(self):
        self.bridge = object.__new__(TVBridge)
        self.bridge.apps_list = Mock(return_value=[
            {"appId": "5", "name": "TV Channels\u25b6",
             "url": "tvchannels", "urlType": "1", "storeType": "custom"},
        ])
        self.bridge.call = Mock()

    def test_visible_apps_carries_the_id_next_to_the_renamed_label(self):
        config = {"rename": {"tv channels\u25b6": "Live TV"}}
        with patch.object(vidaa_server, "load_config", return_value=config), \
                patch.object(vidaa_server, "icon_url", return_value=None):
            apps = self.bridge.visible_apps()

        self.assertEqual(apps, [{"appId": "5", "name": "Live TV"}])

    def test_renamed_label_alone_still_fails_and_the_id_is_the_fix(self):
        # the defect: the TV only knows the original name
        self.assertFalse(self.bridge.launch("Live TV")["ok"])

        # the fix: launch by the stable id carried alongside the rename
        result = self.bridge.launch_by_id("5")
        self.assertTrue(result["ok"])
        self.bridge.call.assert_called_once_with(
            "ui_service", "launchapp",
            {"appId": "5", "name": "TV Channels\u25b6", "url": "tvchannels",
             "urlType": "1", "storeType": "custom"})


class LaunchHomeIdentityTests(unittest.TestCase):
    def setUp(self):
        self.bridge = object.__new__(TVBridge)
        self.bridge.call = Mock()

    def _launch_home(self, apps):
        self.bridge.apps_list = Mock(return_value=apps)
        self.bridge.call.reset_mock()
        with patch.object(vidaa_server, "load_config", return_value={}):
            return self.bridge.launch_home()

    def test_launcher_identity_beats_a_stranger_on_the_same_port(self):
        mine = f":{vidaa_server.PORT}/"
        apps = [
            {"appId": "99", "name": "Old Alvidaa", "url": f"http://192.168.0.99{mine}"},
            {"appId": "vidaa-home", "name": "Alvidaa", "url": f"http://192.168.0.5{mine}"},
        ]
        result = self._launch_home(apps)

        self.assertTrue(result["ok"])
        self.assertEqual(result["launched"], "Alvidaa")

    def test_port_match_is_still_used_when_no_launcher_id_exists(self):
        mine = f":{vidaa_server.PORT}/"
        apps = [{"appId": "7", "name": "Home", "url": f"http://192.168.0.5{mine}"}]
        result = self._launch_home(apps)

        self.assertTrue(result["ok"])
        self.assertEqual(result["launched"], "Home")

    def test_stale_home_duplicate_never_wins_over_the_port_match(self):
        mine = f":{vidaa_server.PORT}/"
        apps = [
            {"appId": "3", "name": "Home", "url": "http://192.168.0.99/stale"},
            {"appId": "7", "name": "Alvidaa", "url": f"http://192.168.0.5{mine}"},
        ]
        result = self._launch_home(apps)

        self.assertTrue(result["ok"])
        self.assertEqual(result["launched"], "Alvidaa")


class WatcherEnabledReportingTests(unittest.TestCase):
    def setUp(self):
        self.temp_dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp_dir.cleanup)
        self.config_path = Path(self.temp_dir.name) / "config.json"
        self.patch = patch.object(vidaa_server, "CONFIG_FILE", str(self.config_path))
        self.patch.start()
        self.addCleanup(self.patch.stop)

    def _write(self, watcher):
        self.config_path.write_text(json.dumps({"watcher": watcher}))

    def test_shipped_default_reports_off_not_active(self):
        # exactly what server/config.json ships today
        self._write({"enabled": False, "app": "Home", "interval": 3,
                     "cooldown": 6})
        state = vidaa_server.watcher_settings()

        self.assertFalse(state["enabled"])
        self.assertFalse(state["paused"])

    def test_enabled_survives_a_delay_update(self):
        self._write({"enabled": False, "homeDelay": 0, "paused": False})
        state = vidaa_server.update_watcher_settings("set_delay", 5)

        self.assertEqual(state, {"delay": 5, "paused": False, "enabled": False})
        saved = json.loads(self.config_path.read_text())
        self.assertFalse(saved["watcher"]["enabled"])

    def test_non_boolean_enabled_is_rejected(self):
        self._write({"enabled": "yes", "homeDelay": 0, "paused": False})
        with self.assertRaises(ValueError):
            vidaa_server.watcher_settings()


if __name__ == "__main__":
    unittest.main()
