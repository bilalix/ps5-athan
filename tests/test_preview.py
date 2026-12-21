"""Exercise the local preview without sending anything to a console."""
from datetime import UTC, date, datetime, timedelta
from contextlib import contextmanager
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
    "prayer_preview", Path(__file__).resolve().parents[1] / "tools/development/server.py"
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

    def test_search_variants_and_typo_limits(self):
        expected = {"g2653941", "g5913695", "g4931972", "g6240770", "g4350175", "g5149007", "g5020068"}
        for term in ["cambridge", "cambrdge", "\u0643\u0627\u0645\u0628\u0631\u062f\u062c",
                     "\u0643\u0645\u0628\u0631\u062f\u062c", "\u0643\u064a\u0645\u0628\u0631\u064a\u062f\u062c",
                     "\u0643\u064e\u0627\u0645\u0628\u0631\u064a\u062c"]:
            hits = preview.search_cities(term)
            self.assertTrue(expected.issubset({r.split("\t")[0] for r in hits[:8]}), term)
        self.assertEqual(preview.search_cities("cambridge ohio")[0].split("\t")[0], "g5149007")
        self.assertFalse(preview.search_cities("zzzxqww"))
        self.assertTrue(preview.near_city("lndon", "london"))
        self.assertFalse(preview.near_city("lndn", "london"))
        self.assertFalse(preview.near_city("bondon", "london"))

    def test_cambridge_namesakes(self):
        matches = [row.split("\t") for row in preview.search_cities("cambridge")]
        us = [r for r in matches if r[6] == "United States" and r[4].startswith("Cambridge, ")]
        self.assertEqual({r[4].split(", ")[1] for r in us},
                         {"Massachusetts", "Maryland", "Minnesota", "Ohio"})
        self.assertEqual(len({r[5] for r in us}), 4)
        self.assertTrue(preview.search_cities("cambridge ohio")[0].startswith("g5149007\t"))

    def test_extended_city_search_and_restart(self):
        self.assertEqual(len(preview.CITIES), 50000)
        self.assertLessEqual(len(preview.search_cities("a")), 9)
        for term in ["cambridge", "cambridge uk", "\u0643\u0627\u0645\u0628\u0631\u064a\u062f\u062c"]:
            self.assertTrue(preview.search_cities(term)[0].startswith("g2653941\t"))
        self.config.update(mode="automatic", timezone="UTC",
                           calculation={"city": "g2653941", "method": "mwl", "asr": 1})
        now = datetime(2026, 12, 5, 0, 0, tzinfo=UTC)
        self.schedule.save(self.config, now)
        view = preview.Schedule(self.path).view(now)
        self.assertEqual(view["timezone"], "Europe/London")
        self.assertEqual(view["calculation"]["city"], "g2653941")
        self.assertEqual(len(view["today"]), 5)

    def test_legacy_location_and_geo_ids(self):
        self.assertEqual(len(preview.CITIES), 50000)
        for key, name in (("g360630", "Cairo"), ("g292223", "Dubai")):
            self.assertIn(key, preview.CITY_OPTIONS)
            self.assertNotIn(key, preview.EXTRA_CITIES)
            label = preview.CITIES[key][0]
            self.assertEqual(sum(r[0] == label for r in preview.CITIES.values()), 1)
            self.assertFalse(any(row.split("\t")[4].split(",")[0] == name and
                                 row.split("\t")[6] == label.split(", ")[1]
                                 for _, row in preview.EXTRA_CITIES.values()))
        now = datetime(2026, 12, 5, 0, 0, tzinfo=UTC)
        self.config.update(mode="automatic", calculation={"city": "g292223", "method": "mwl", "asr": 1})
        self.schedule.save(self.config, now)
        old = self.schedule.state
        old["calculation"].update(city="dubai", latitude=35.125, longitude=12.375)
        self.schedule.persist(old)
        other = preview.Schedule(self.path)
        original = other.view(now)
        edit = other.view(now)
        edit["calculation"] = dict(edit["calculation"], latitude=0, longitude=0)
        edit["calculation"]["asr"] = 2
        self.assertEqual(other.view(now, edit)["calculation"]["latitude"], 35.125)
        other.save(edit, now)
        result = preview.Schedule(self.path).view(now)
        self.assertEqual(result["calculation"], dict(original["calculation"], asr=2))
        result["calculation"] = dict(result["calculation"], city="g292223")
        other.save(result, now)
        self.assertEqual(other.view(now)["calculation"]["latitude"], 25.07725)

    def test_automatic_city_overrides_timezone_and_survives_restart(self):
        self.config.update(mode="automatic", timezone="UTC",
                           calculation={"city": "london", "method": "mwl", "asr": 1})
        self.config["prayers"]["fajr"]["time"] = ""
        now = datetime(2026, 12, 5, 0, 0, tzinfo=UTC)
        self.schedule.save(self.config, now)
        other = preview.Schedule(self.path)
        view = other.view(now)
        self.assertEqual(view["timezone"], "Europe/London")
        self.assertEqual(len(view["today"]), 5)
        times = list(view["today"].values())
        self.assertEqual(times, sorted(times))
        due = min(event for event in other.events(now) if event[0] > now)[0]
        self.assertEqual(other.tick(due), "Fajr")
        self.assertIsNone(preview.Schedule(self.path).tick(due))

    def test_automatic_location_and_summer_twilight(self):
        zone = ZoneInfo("Europe/London")
        london = {"latitude": 51.5074, "longitude": -0.1278, "method": "mwl", "asr": 1}
        edinburgh = {**london, "latitude": 55.9533, "longitude": -3.1883}
        summer = preview.calculated_times(date(2026, 6, 21), zone, london)
        self.assertIsNone(summer["fajr"])
        self.assertIsNone(summer["isha"])
        self.assertIsNotNone(summer["maghrib"])
        winter = preview.calculated_times(date(2026, 12, 5), zone, london)
        # NOAA and Port of London winter reference values for central London.
        for prayer, hour, minute in (("dhuhr", 11, 51), ("maghrib", 15, 53)):
            reference = datetime(2026, 12, 5, hour, minute, tzinfo=UTC)
            self.assertLessEqual(abs(winter[prayer] - reference), timedelta(minutes=2))
        north = preview.calculated_times(date(2026, 12, 5), zone, edinburgh)
        self.assertNotEqual(winter["maghrib"], north["maghrib"])
        hanafi = preview.calculated_times(date(2026, 12, 5), zone, {**london, "asr": 2})
        self.assertGreater(hanafi["asr"], winter["asr"])

    def test_angle_based_summer_rule_and_reference_times(self):
        zone = ZoneInfo("Europe/London")
        london = {"latitude": 51.5074, "longitude": -0.1278, "method": "mwl",
                  "asr": 1, "high_latitude": "angle"}
        fixtures = {
            date(2026, 12, 5): ("05:47", "11:51", "13:36", "15:53", "17:49"),
            date(2026, 6, 21): ("02:31", "13:02", "17:25", "21:22", "23:27"),
        }
        for day, expected in fixtures.items():
            computed = preview.calculated_times(day, zone, london)
            for name, reference in zip(preview.PRAYERS, expected):
                with self.subTest(day=day, prayer=name):
                    target = datetime.combine(day, datetime.strptime(reference, "%H:%M").time(), zone)
                    self.assertLessEqual(abs(computed[name] - target), timedelta(minutes=3))
        polar = preview.calculated_times(date(2026, 6, 21), zone, {**london, "latitude": 89})
        self.assertIsNone(polar["fajr"])
        self.assertIsNone(polar["isha"])

    @contextmanager
    def running_preview(self, schedule, pairing):
        with preview.Preview(0, schedule, pairing) as server:
            thread = threading.Thread(target=server.serve_forever)
            thread.start()
            try:
                yield server.server_port
            finally:
                server.shutdown()
                thread.join()

    def test_paired_browser_and_settings_survive_restart(self):
        sessions = self.path.with_name("browsers.json")
        pairing = preview.Pairing(sessions)
        code = pairing.open()

        def request(port, method, endpoint, headers=None, body=None):
            connection = HTTPConnection("127.0.0.1", port, timeout=2)
            try:
                connection.request(method, "/api/v1/" + endpoint, body, headers or {})
                response = connection.getresponse()
                return response.status, response.getheader("Set-Cookie"), json.loads(response.read())
            finally:
                connection.close()

        with self.running_preview(self.schedule, pairing) as port:
            origin = {"Origin": f"http://127.0.0.1:{port}"}
            self.assertEqual(request(port, "GET", "config")[0], 401)
            self.assertEqual(request(port, "POST", "test/notification", origin)[0], 401)
            self.assertEqual(request(port, "POST", "pair", {"X-Adhan-Code": code})[0], 403)
            headers = {**origin, "X-Adhan-Code": code}
            status, cookie, _ = request(port, "POST", "pair", headers)
            self.assertEqual(status, 200)
            self.assertIn("HttpOnly", cookie)
            self.assertIn("SameSite=Strict", cookie)
            credential, *_ = cookie.split(";")
            self.assertNotIn(credential.split("=")[1], sessions.read_text())
            self.assertEqual(request(port, "POST", "pair", headers)[0], 403)
            self.assertEqual(request(port, "PUT", "config", {**origin, "Cookie": credential},
                                     json.dumps(self.config))[0], 200)

        with self.running_preview(preview.Schedule(self.path), preview.Pairing(sessions)) as port:
            headers = {"Cookie": credential, "Origin": f"http://127.0.0.1:{port}"}
            status, _, config = request(port, "GET", "config", headers)
            self.assertEqual(status, 200)
            self.assertEqual(config["prayers"]["fajr"], {"time": "06:15", "enabled": True})
            self.assertEqual(request(port, "GET", "config")[0], 401)
            self.assertEqual(request(port, "POST", "pair/forget", headers)[0], 200)
            self.assertEqual(request(port, "GET", "config", headers)[0], 401)

    def test_pairing_attempt_limit_and_expiry(self):
        pairing = preview.Pairing(self.path)
        with patch.object(preview, "monotonic", return_value=1):
            code = pairing.open()
            for _ in range(5):
                self.assertIsNone(pairing.exchange("invalid!", 10))
            self.assertIsNone(pairing.exchange(code, 10))
            code = pairing.open()
        with patch.object(preview, "monotonic", return_value=181):
            self.assertIsNone(pairing.exchange(code, 10))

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
