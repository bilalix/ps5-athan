"""Local-only prayer settings prototype with simulated delivery."""
import argparse
from datetime import UTC, datetime, time, timedelta
from hashlib import sha256
from http.cookies import CookieError, SimpleCookie
from http.server import BaseHTTPRequestHandler, HTTPServer
import json
import os
from pathlib import Path
import re
import secrets
import tempfile
from time import monotonic
from zoneinfo import ZoneInfo, ZoneInfoNotFoundError

PRAYERS = ("fajr", "dhuhr", "asr", "maghrib", "isha")
GRACE = timedelta(minutes=2)
PAGE = Path(__file__).with_name("prayer-preview.html")
SESSION_SECONDS = 30 * 24 * 60 * 60
COOKIE = "adhan_browser"


def save_json(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(mode="w", dir=path.parent, delete=False) as stream:
        temporary = Path(stream.name)
        try:
            json.dump(data, stream)
            stream.flush()
            os.fsync(stream.fileno())
            stream.close()
            temporary.replace(path)
        finally:
            temporary.unlink(missing_ok=True)


class Pairing:
    def __init__(self, path):
        self.path = path
        self.sessions = json.loads(path.read_text()) if path.exists() else {}
        self.code = None
        self.deadline = 0
        self.attempts = 0

    def open(self):
        self.code = secrets.token_hex(4)
        self.deadline = monotonic() + 180
        self.attempts = 5
        return self.code

    def exchange(self, candidate, now):
        if not self.code or not self.attempts or monotonic() >= self.deadline:
            return None
        self.attempts -= 1
        if not re.fullmatch("[0-9a-f]{8}", candidate) or not secrets.compare_digest(candidate, self.code):
            return None
        token = secrets.token_hex(32)
        sessions = {key: expiry for key, expiry in self.sessions.items() if expiry > now}
        if len(sessions) >= 8:
            del sessions[min(sessions, key=sessions.get)]
        sessions[self.key(token)] = now + SESSION_SECONDS
        save_json(self.path, sessions)
        self.sessions = sessions
        self.code = None
        return token

    @staticmethod
    def key(token):
        return sha256(token.encode("ascii")).hexdigest()

    def accepts(self, token, now):
        return bool(re.fullmatch("[0-9a-f]{64}", token) and self.sessions.get(self.key(token), 0) > now)

    def forget_all(self):
        save_json(self.path, {})
        self.sessions = {}


def local_due(day, prayer_time, zone):
    local = datetime.combine(day, time.fromisoformat(prayer_time))
    due = local.replace(tzinfo=zone, fold=0).astimezone(UTC)
    if due.astimezone(zone).replace(tzinfo=None) == local:
        return due
    return None


def validated_config(update):
    if not isinstance(update, dict):
        raise ValueError("Settings must be an object.")
    zone = update.get("timezone")
    try:
        ZoneInfo(zone)
    except (TypeError, ValueError, ZoneInfoNotFoundError):
        raise ValueError("Enter a timezone such as Europe/London.") from None
    prayers = update.get("prayers")
    if not isinstance(prayers, dict) or set(prayers) != set(PRAYERS):
        raise ValueError("Include all five prayers.")
    for name, row in prayers.items():
        if not isinstance(row, dict) or set(row) != {"enabled", "time"} or type(row["enabled"]) is not bool:
            raise ValueError(f"Invalid settings for {name.title()}.")
        value = row["time"]
        if not isinstance(value, str) or (value and not re.fullmatch(r"(?:[01]\d|2[0-3]):[0-5]\d", value, re.ASCII)):
            raise ValueError(f"Enter a valid time for {name.title()}.")
        if row["enabled"] and not value:
            raise ValueError(f"Set a time before enabling {name.title()}.")
    return {"timezone": zone, "prayers": prayers}


class Schedule:
    def __init__(self, path):
        self.path = path
        self.state = json.loads(path.read_text()) if path.exists() else {
            "revision": 0, "timezone": "", "effective_at": None, "claims": {},
            "prayers": {name: {"time": "", "enabled": False} for name in PRAYERS},
        }

    def persist(self, candidate):
        save_json(self.path, candidate)
        self.state = candidate

    def save(self, update, now):
        config = validated_config(update)
        if type(update.get("revision")) is not int or update["revision"] != self.state["revision"]:
            raise RevisionConflict
        if all(self.state[key] == value for key, value in config.items()):
            return
        self.persist({**self.state, **config, "revision": self.state["revision"] + 1,
                      "effective_at": now.isoformat()})

    def events(self, now):
        if not self.state["timezone"]:
            return
        zone = ZoneInfo(self.state["timezone"])
        today = now.astimezone(zone).date()
        for offset in (-1, 0, 1):
            day = today + timedelta(days=offset)
            for name in PRAYERS:
                row = self.state["prayers"][name]
                if row["enabled"] and day.isoformat() > self.state["claims"].get(name, ""):
                    due = local_due(day, row["time"], zone)
                    if due is not None:
                        yield due, name, day.isoformat()

    def tick(self, now):
        if self.state["effective_at"] is None:
            return None
        effective = datetime.fromisoformat(self.state["effective_at"])
        due = sorted(event for event in self.events(now) if effective < event[0] <= now)
        if not due:
            return None
        claims = {**self.state["claims"], **{name: day for _, name, day in due}}
        self.persist({**self.state, "claims": claims})
        latest, name, _ = due[-1]
        return name.title() if now - latest <= GRACE else None

    def view(self, now):
        result = {key: self.state[key] for key in ("revision", "timezone", "prayers")}
        upcoming = min((event for event in self.events(now) if event[0] > now), default=None)
        result["next"] = None
        if upcoming:
            due, name, _ = upcoming
            local = due.astimezone(ZoneInfo(self.state["timezone"]))
            result["next"] = f"{name.title()} · {local:%a %d %b at %H:%M %Z}"
        return result


class RevisionConflict(Exception):
    pass


class Preview(HTTPServer):
    def __init__(self, port, schedule, pairing=None):
        super().__init__(("127.0.0.1", port), Handler)
        self.schedule = schedule
        self.pairing = pairing
        self.last_test = -float("inf")
        self.status = "Waiting for a reminder."

    def service_actions(self):
        try:
            prayer = self.schedule.tick(datetime.now(UTC))
        except OSError:
            self.status = "Could not save the reminder record."
        else:
            if prayer:
                self.status = f"Simulated notification: {prayer}"
                print(self.status, flush=True)


class Handler(BaseHTTPRequestHandler):
    def setup(self):
        super().setup()
        self.connection.settimeout(2)

    def reply(self, status, payload, content_type="application/json", cookie=None):
        data = json.dumps(payload).encode() if content_type == "application/json" else payload
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("X-Frame-Options", "DENY")
        if cookie is not None:
            self.send_header("Set-Cookie", cookie)
        self.end_headers()
        self.wfile.write(data)

    @property
    def expected_host(self):
        return f"127.0.0.1:{self.server.server_port}"

    def allowed(self, write=False):
        if (self.headers.get("Host") == self.expected_host and
                (not write or self.headers.get("Origin") == f"http://{self.expected_host}")):
            return True
        self.reply(403, {"error": "Open the preview at its local address."})
        return False

    def authenticated(self):
        if self.server.pairing is None:
            return True
        cookies = SimpleCookie()
        try:
            cookies.load(self.headers.get("Cookie", ""))
        except CookieError:
            return False
        browser = cookies.get(COOKIE)
        return bool(browser and self.server.pairing.accepts(browser.value, self.now()))

    @staticmethod
    def now():
        return int(datetime.now(UTC).timestamp())

    def require_pairing(self):
        if self.authenticated():
            return True
        self.reply(401, {"error": "Pair this browser first."})
        return False

    @staticmethod
    def session_cookie(token, max_age):
        return f"{COOKIE}={token}; Path=/; HttpOnly; SameSite=Strict; Max-Age={max_age}"

    def do_GET(self):
        if not self.allowed():
            return
        if self.path == "/":
            self.reply(200, PAGE.read_bytes(), "text/html; charset=utf-8")
        elif self.path == "/api/v1/browser":
            self.reply(200, {"authenticated": self.authenticated(), "pairing": self.server.pairing is not None})
        elif not self.require_pairing():
            return
        elif self.path == "/api/v1/config":
            self.reply(200, self.server.schedule.view(datetime.now(UTC)))
        elif self.path == "/api/v1/status":
            self.reply(200, {"message": self.server.status})
        else:
            self.reply(404, {"error": "Page unavailable."})

    def do_PUT(self):
        if not self.allowed(write=True) or not self.require_pairing():
            return
        if self.path != "/api/v1/config":
            self.reply(404, {"error": "Page unavailable."})
            return
        try:
            size = int(self.headers.get("Content-Length", "0"))
            if not 0 < size <= 4096:
                raise ValueError("Invalid settings size.")
            update = json.loads(self.rfile.read(size))
            now = datetime.now(UTC)
            self.server.schedule.save(update, now)
        except ValueError as exc:
            self.reply(400, {"error": str(exc)})
        except RevisionConflict:
            self.reply(409, {"error": "Settings changed in another tab. Reload the page before saving."})
        except OSError:
            self.reply(503, {"error": "Could not save. Your previous settings are still active."})
        else:
            self.reply(200, self.server.schedule.view(now))

    def do_POST(self):
        if not self.allowed(write=True):
            return
        pairing = self.server.pairing
        if self.path == "/api/v1/pair" and pairing is not None:
            try:
                token = pairing.exchange(self.headers.get("X-Adhan-Code", ""), self.now())
            except OSError:
                self.reply(503, {"error": "Could not remember this browser."})
                return
            if token is None:
                self.reply(403, {"error": "The code is wrong or the pairing window has closed."})
            else:
                self.reply(200, {"message": "Browser paired."}, cookie=self.session_cookie(token, SESSION_SECONDS))
            return
        if not self.require_pairing():
            return
        if self.path == "/api/v1/pair/forget" and pairing is not None:
            try:
                pairing.forget_all()
            except OSError:
                self.reply(503, {"error": "Could not forget paired browsers."})
            else:
                self.reply(200, {"message": "Browsers forgotten."}, cookie=self.session_cookie("", 0))
            return
        if self.path != "/api/v1/test/notification":
            self.reply(404, {"error": "Page unavailable."})
            return
        now = monotonic()
        if now - self.server.last_test < 3:
            self.reply(429, {"error": "Wait a few seconds before testing again."})
            return
        self.server.last_test = now
        print("Simulated notification: Athan test", flush=True)
        self.reply(200, {"message": "Test notification shown in this preview.", "simulated": True})


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8080)
    parser.add_argument("--pairing", action="store_true", help="Test remembered browser pairing locally")
    parser.add_argument("--open-pairing", action="store_true", help="Show a fresh local pairing code")
    args = parser.parse_args()
    if args.open_pairing and not args.pairing:
        parser.error("--open-pairing requires --pairing")
    directory = Path(__file__).resolve().parents[1] / ".local" / "prayer-preview"
    pairing = Pairing(directory / "browsers.json") if args.pairing else None
    with Preview(args.port, Schedule(directory / "state.json"), pairing) as server:
        if args.open_pairing:
            print(f"Local pairing code (valid for three minutes): {pairing.open()}", flush=True)
        print(f"Open http://127.0.0.1:{server.server_port}", flush=True)
        server.serve_forever()


if __name__ == "__main__":
    main()
