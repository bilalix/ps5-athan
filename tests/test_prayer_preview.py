"""Exercise the local preview without sending anything to a console."""
from datetime import UTC, date, datetime, timedelta
from http.client import HTTPConnection
import importlib.util
import json
from pathlib import Path
import tempfile
import threading
import unittest
from unittest.mock import patch
from zoneinfo import ZoneInfo

spec = importlib.util.spec_from_file_location(
    "prayer_preview", Path(__file__).resolve().parents[1] / "tools/prayer-preview.py"
)
preview = importlib.util.module_from_spec(spec)
spec.loader.exec_module(preview)


class PrayerPreviewTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.path = Path(directory.name) / "state.json"
        self.schedule = preview.Schedule(self.path)
        self.config = self.schedule.view(datetime.now(UTC))
        self.config["timezone"] = "Europe/London"
        self.config["prayers"]["fajr"] = {"time": "06:15", "enabled": True}
        self.due = datetime(2026, 12, 5, 6, 15, tzinfo=UTC)

    def test_restart_claim_prevents_duplicate(self):
        self.schedule.save(self.config, self.due - timedelta(hours=1))
        restarted = preview.Schedule(self.path)
        self.assertEqual(restarted.tick(self.due + timedelta(seconds=30)), "Fajr")
        self.assertIsNone(preview.Schedule(self.path).tick(self.due + timedelta(seconds=31)))

    def test_expired_reminder_stays_skipped_after_clock_moves_back(self):
        self.schedule.save(self.config, self.due - timedelta(hours=1))
        self.assertIsNone(self.schedule.tick(self.due + timedelta(minutes=3)))
        self.assertIsNone(self.schedule.tick(self.due + timedelta(seconds=30)))

    def test_first_save_does_not_replay_earlier_prayer(self):
        now = self.due + timedelta(seconds=15)
        self.schedule.save(self.config, now)
        self.assertIsNone(self.schedule.tick(now))

    def test_failed_save_preserves_configuration(self):
        with patch.object(preview.Path, "replace", side_effect=OSError):
            with self.assertRaises(OSError):
                self.schedule.save(self.config, self.due)
        self.assertEqual(self.schedule.state["revision"], 0)

    def test_daylight_saving_gap_and_repeated_time(self):
        zone = ZoneInfo("Europe/London")
        self.assertIsNone(preview.local_due(date(2026, 3, 29), "01:30", zone))
        self.assertEqual(preview.local_due(date(2026, 10, 25), "01:30", zone),
                         datetime(2026, 10, 25, 0, 30, tzinfo=UTC))

    def test_http_settings_and_simulated_test_button(self):
        with preview.Preview(0, self.schedule) as server:
            thread = threading.Thread(target=server.serve_forever)
            thread.start()
            try:
                connection = HTTPConnection("127.0.0.1", server.server_port, timeout=2)
                self.addCleanup(connection.close)
                origin = {"Origin": f"http://127.0.0.1:{server.server_port}"}

                def request(method, path, body=None, headers=None):
                    connection.request(method, path, body, headers or {})
                    response = connection.getresponse()
                    return response.status, response.read()

                status, page = request("GET", "/")
                self.assertEqual(status, 200)
                self.assertIn(b"Test notification", page)
                self.assertEqual(request("PUT", "/api/v1/config", json.dumps(self.config), origin)[0], 200)
                self.assertEqual(request("PUT", "/api/v1/config", json.dumps(self.config), origin)[0], 409)
                self.assertEqual(request("POST", "/api/v1/test/notification")[0], 403)
                status, response = request("POST", "/api/v1/test/notification", headers=origin)
                self.assertEqual(status, 200)
                self.assertTrue(json.loads(response)["simulated"])
                self.assertEqual(request("POST", "/api/v1/test/notification", headers=origin)[0], 429)
                self.assertEqual(self.schedule.state["claims"], {})
            finally:
                server.shutdown()
                thread.join()
