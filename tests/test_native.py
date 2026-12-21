"""Run the application C sources on loopback with disposable state."""
from contextlib import contextmanager
from http.client import HTTPConnection
import json
from pathlib import Path
import re
import select
import subprocess
import sys
from tempfile import TemporaryDirectory
import unittest

ROOT = Path(__file__).resolve().parents[1]
CC = ["cc", "-std=c11", "-D_GNU_SOURCE", "-O1", "-Wall", "-Wextra", "-Werror",
      "-Isrc", "-Ibuild/generated", "-Ibuild/web"]
CORE = ["src/service/settings.c", *sorted(Path("src/prayer").glob("*.c")), "src/location/city_search.c"]


def run(*args):
    subprocess.run(args, cwd=ROOT, check=True, timeout=40)


class NativeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        tmp = TemporaryDirectory()
        cls.addClassCleanup(tmp.cleanup)
        cls.folder = Path(tmp.name)
        cls.service = cls.folder / "service"
        run(*CC, "-DATHAN_HTTP_PORT=0", '-DADHAN_SETTINGS_PATH="records"',
            '-DADHAN_CITY_PATH="cities.tsv"', *CORE, "src/service/main.c", "src/service/http.c",
            "tests/native/notification.c", "-lm", "-o", cls.service)

    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.home = Path(tmp.name)
        (self.home / "cities.tsv").write_bytes((ROOT / "data/cities.tsv").read_bytes())

    @contextmanager
    def running(self):
        with subprocess.Popen([self.service], cwd=self.home, stdout=subprocess.PIPE, text=True) as proc:
            try:
                self.assertTrue(select.select([proc.stdout], [], [], 5)[0], "startup timeout")
                line = proc.stdout.readline()
                if "database unavailable" in line:
                    line = proc.stdout.readline()
                self.assertIn("READY", line)
                self.port = int(re.search(r"port=(\d+)", line)[1])
                yield
            finally:
                if proc.poll() is None:
                    proc.terminate()

    def api(self, path, method="GET", expected=200, **headers):
        client = HTTPConnection("127.0.0.1", self.port, timeout=4)
        headers.setdefault("Origin", f"http://127.0.0.1:{self.port}")
        try:
            client.request(method, "/api/v1/" + path, headers=headers)
            response = client.getresponse()
            data = response.read()
            self.assertEqual(response.status, expected, data[:100])
            return json.loads(data) if response.getheader("Content-Type").startswith("application/json") else data
        finally:
            client.close()

    def test_scheduler(self):
        program = self.home / "scheduler"
        run(*CC, *CORE, "tests/native/scheduler.c", "-lm", "-o", program)
        run(program)

    def test_catalog_and_aliases(self):
        with self.running():
            self.assertEqual(len(self.api("browser")["cities"]), 921)
            for term in ["cambridge", "cambrdge", "\u0643\u0627\u0645\u0628\u0631\u062f\u062c"]:
                rows = self.api("cities", **{"X-City-Search": term.encode().hex()}).splitlines()
                self.assertLessEqual(len(rows), 9)
                self.assertEqual(sum(row.split(b"\t")[4].split(b",")[0] == b"Cambridge" for row in rows[:8]), 7)
            self.api("cities", expected=400, **{"X-City-Search": "xx"})

    def test_damaged_catalog_fallback(self):
        (self.home / "cities.tsv").write_bytes(b"incomplete")
        with self.running():
            self.assertEqual(self.api("browser")["cities"]["g2643743"]["legacy"], "london")
            self.api("cities", expected=503, **{"X-City-ID": "g2653941"})

    def test_saved_city_coordinates_survive_until_reselection(self):
        presets = json.loads((ROOT / "data/adhan-cities.json").read_text())
        old = {r["legacy"]: r for r in presets if "legacy" in r}
        self.assertEqual(set(old), {"london", "birmingham", "edinburgh", "cairo",
                                    "riyadh", "dubai", "casablanca"})
        folder = self.home / "records"
        folder.mkdir(mode=0o700)
        record = folder / "settings.v1"
        ledger = folder / "reminders.v1"
        for name, row in old.items():
            with self.subTest(city=name):
                # Synthetic coordinates differ from the catalog. Keep real user data out of tests.
                wire = f"5|{row['timezone']}|31||||||{name}|35.125|12.375|isna|2|angle"
                record.write_text(wire)
                record.chmod(0o600)
                # Future effective time prevents real-time events during this test.
                history = "5 2208988800 19990 19991 19992 19993 19994"
                ledger.write_text(history)
                ledger.chmod(0o600)
                with self.running():
                    state = self.api("config")
                    calc = state["calculation"]
                    self.assertEqual((calc["city"], calc["latitude"], calc["longitude"]),
                                     (name, 35.125, 12.375))
                    self.assertEqual(record.read_text(), wire)
                    self.assertEqual(ledger.read_text(), history)
                    edit = wire.replace("|31|", "|30|").replace("35.125|12.375", "0|0")
                    for route in ("preview", "config"):
                        result = self.api(route, "PUT", **{"X-Adhan-Settings": edit})
                        self.assertEqual(result["calculation"], calc)
                        self.assertEqual(result["today"], state["today"])
                with self.running():
                    state = self.api("config")
                    self.assertEqual(state["calculation"], calc)
                    self.assertFalse(state["prayers"]["fajr"]["enabled"])
                    change = edit.replace("5|", "6|", 1).replace(f"|{name}|", "|" + row["id"] + "|")
                    preview = self.api("preview", "PUT", **{"X-Adhan-Settings": change})
                    self.assertEqual(self.api("config")["calculation"], calc)
                    saved = self.api("config", "PUT", **{"X-Adhan-Settings": change})
                    self.assertEqual(preview["calculation"], saved["calculation"])
                    for key in ("latitude", "longitude"):
                        self.assertEqual(saved["calculation"][key], row[key])
                    self.assertEqual(saved["calculation"]["city"], row["id"])

    def test_former_external_ids_resolve_without_external_catalog(self):
        (self.home / "cities.tsv").write_bytes(b"incomplete")
        with self.running():
            for key, zone in [("g360630", "Africa/Cairo"), ("g292223", "Asia/Dubai")]:
                wire = f"0|UTC|31||||||{key}|0|0|mwl|1|angle"
                state = self.api("preview", "PUT", **{"X-Adhan-Settings": wire})
                self.assertEqual(state["timezone"], zone)
                self.assertEqual(state["calculation"]["city"], key)

    def test_preview_save_restart_reset(self):
        with self.running():
            revision = self.api("config")["revision"]
            wire = {"X-Adhan-Settings": f"{revision}|UTC|31||||||g2653941|0|0|mwl|1|angle"}
            preview = self.api("preview", "PUT", **wire)
            self.assertEqual(preview["timezone"], "Europe/London")
            self.assertEqual(len(preview["today"]), 5)
            self.assertEqual(self.api("config")["revision"], revision)
            self.api("config", "PUT", 403, Origin="http://example.invalid", **wire)
            saved = self.api("config", "PUT", **wire)
            self.api("config", "PUT", 409, **wire)
        with self.running():
            state = self.api("config")
            self.assertEqual(state["calculation"], saved["calculation"])
            self.assertEqual(state["calculation"]["city"], "g2653941")
            reset = self.api("config/reset", "POST", **{"X-Adhan-Revision": str(state["revision"])})
            self.assertFalse(reset["timezone"])

    def test_install_repeat_and_collision(self):
        source = self.home / "fixture"
        files = ["eboot.bin", "athan-service.elf", "cities.tsv", "sce_module/libc.prx",
                 "sce_sys/icon0.png", "sce_sys/param.json"]
        for name in files:
            path = source / name
            path.parent.mkdir(exist_ok=True, parents=True)
            path.write_bytes(name.encode())
        asm = self.home / "files.S"
        run(sys.executable, "tools/build/embed.py", asm, source)
        installer = self.home / "installer"
        run(*CC, f'-DADHAN_HOME="{self.home}"', "src/installer/main.c",
            "tests/native/notification.c", asm, "-o", installer)
        run(installer)
        target = self.home / "PPSA97943"
        for name in files:
            self.assertEqual((target / name).read_bytes(), name.encode())
        run(installer)
        existing = target / "eboot.bin"
        existing.write_bytes(b"other")
        self.assertEqual(subprocess.run([installer], timeout=5).returncode, 1)
        self.assertEqual(existing.read_bytes(), b"other")
