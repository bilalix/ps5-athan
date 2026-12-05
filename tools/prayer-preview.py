"""Local-only prayer settings prototype with simulated delivery."""
import argparse
from datetime import UTC, datetime, time, timedelta
from http.server import BaseHTTPRequestHandler, HTTPServer
import json
import os
from pathlib import Path
import re
import tempfile
from time import monotonic
from zoneinfo import ZoneInfo, ZoneInfoNotFoundError

PRAYERS = ("fajr", "dhuhr", "asr", "maghrib", "isha")
GRACE = timedelta(minutes=2)
PAGE = Path(__file__).with_name("prayer-preview.html")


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
        self.path.parent.mkdir(parents=True, exist_ok=True)
        with tempfile.NamedTemporaryFile(mode="w", dir=self.path.parent, delete=False) as stream:
            temporary = Path(stream.name)
            try:
                json.dump(candidate, stream)
                stream.flush()
                os.fsync(stream.fileno())
                stream.close()
                temporary.replace(self.path)
            finally:
                temporary.unlink(missing_ok=True)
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
    def __init__(self, port, schedule):
        super().__init__(("127.0.0.1", port), Handler)
        self.schedule = schedule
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

    def reply(self, status, payload, content_type="application/json"):
        data = json.dumps(payload).encode() if content_type == "application/json" else payload
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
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

    def do_GET(self):
        if not self.allowed():
            return
        if self.path == "/":
            self.reply(200, PAGE.read_bytes(), "text/html; charset=utf-8")
        elif self.path == "/api/v1/config":
            self.reply(200, self.server.schedule.view(datetime.now(UTC)))
        elif self.path == "/api/v1/status":
            self.reply(200, {"message": self.server.status})
        else:
            self.reply(404, {"error": "Page unavailable."})

    def do_PUT(self):
        if not self.allowed(write=True):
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
    args = parser.parse_args()
    path = Path(__file__).resolve().parents[1] / ".local" / "prayer-preview" / "state.json"
    with Preview(args.port, Schedule(path)) as server:
        print(f"Open http://127.0.0.1:{server.server_port}", flush=True)
        server.serve_forever()


if __name__ == "__main__":
    main()
