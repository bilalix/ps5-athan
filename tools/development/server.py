"""Local-only prayer settings prototype with simulated delivery."""
import argparse
from datetime import UTC, datetime, time, timedelta
from hashlib import sha256
from http.cookies import CookieError, SimpleCookie
from http.server import BaseHTTPRequestHandler, HTTPServer
import json
import math
import os
from pathlib import Path
import re
import secrets
import tempfile
import unicodedata
from time import monotonic
from zoneinfo import ZoneInfo, ZoneInfoNotFoundError

PRAYERS = ("fajr", "dhuhr", "asr", "maghrib", "isha")
GRACE = timedelta(minutes=2)
ROOT = Path(__file__).resolve().parents[2]
PAGE = ROOT / "build/web/index.html"
SESSION_SECONDS = 30 * 24 * 60 * 60
COOKIE = "adhan_browser"
METHODS = {"mwl": (18.0, 17.0), "isna": (15.0, 15.0), "karachi": (18.0, 18.0)}
CITY_CATALOG = json.loads((ROOT / "data/adhan-cities.json").read_text(encoding="utf-8"))
CITY_OPTIONS = {
    row["id"]: {
        "name": f"{row['city']}, {row['country']}",
        "nameAr": f"{row.get('city_ar', row['city'])}، {row['country_ar']}",
        "timezone": row["timezone"],
        **({"legacy": row["legacy"]} if "legacy" in row else {}),
    }
    for row in CITY_CATALOG
}
CITIES = {
    row["id"]: (CITY_OPTIONS[row["id"]]["name"], row["latitude"], row["longitude"], row["timezone"])
    for row in CITY_CATALOG
}


LEGACY = {row["legacy"]: row["id"] for row in CITY_CATALOG if "legacy" in row}
EXTRA_CITIES = {}
for line in (ROOT / "data/cities.tsv").read_text(encoding="utf-8").splitlines():
    key, lat, lon, zone, name, _, country, _, keywords = line.split("\t")
    CITIES[key] = (f"{name}, {country}", float(lat), float(lon), zone)
    EXTRA_CITIES[key] = (keywords, line)


def near_city(query, label):
    if not label or query[0] != label[0] or abs(len(query) - len(label)) > 1:
        return False
    i = next((i for i, (a, b) in enumerate(zip(query, label)) if a != b), min(len(query), len(label)))
    return query[i + (len(query) >= len(label)):] == label[i + (len(label) >= len(query)):]


def search_cities(query):
    query = unicodedata.normalize("NFD", query.lower()).translate(str.maketrans("\u0649\u0629", "\u064a\u0647"))
    terms = re.findall(r"[^\W_]+", re.sub(r"[\u0300-\u036f\u064b-\u065f\u0640]", "", query))
    if not terms or len(terms) > 16:
        return []
    phrase = " ".join(terms)
    matches = []
    for key, row in EXTRA_CITIES.values():
        labels = key.split("|")[:-1]
        if all(term in key for term in terms):
            rank = 0 if phrase in labels else 1 if any(s.startswith(phrase) for s in labels) else 2
        elif len(terms) == 1 and len(phrase) >= 5 and any(near_city(phrase, s) for s in labels):
            rank = 3
        else:
            continue
        matches.append((rank, row))
    return [row for _, row in sorted(matches, key=lambda match: match[0])[:9]]


def solar_position(instant):
    """Approximate solar declination and equation of time from USNO."""
    days = (instant - datetime(2000, 1, 1, 12, tzinfo=UTC)).total_seconds() / 86400
    anomaly = math.radians((357.529 + 0.98560028 * days) % 360)
    mean_longitude = (280.459 + 0.98564736 * days) % 360
    longitude = math.radians((mean_longitude + 1.915 * math.sin(anomaly)
                              + 0.020 * math.sin(2 * anomaly)) % 360)
    tilt = math.radians(23.439 - 0.00000036 * days)
    right_ascension = math.degrees(math.atan2(math.cos(tilt) * math.sin(longitude),
                                              math.cos(longitude))) % 360
    equation = ((mean_longitude - right_ascension + 180) % 360 - 180) * 4
    return math.asin(math.sin(tilt) * math.sin(longitude)), equation


def calculated_times(day, zone, calculation):
    latitude = math.radians(calculation["latitude"])
    longitude = calculation["longitude"]
    fajr, isha = METHODS[calculation["method"]]
    anchor = datetime.combine(day, time(12), zone).astimezone(UTC)

    def event(altitude, direction, civil_day=day):
        estimate = datetime.combine(civil_day, time(12), zone).astimezone(UTC)
        # Pick the solar noon nearest the requested local civil date.
        approx_noon = datetime.combine(civil_day, time(), UTC) + timedelta(minutes=720 - 4 * longitude)
        noon_day = round((estimate - approx_noon).total_seconds() / 86400)
        for _ in range(4):
            declination, equation = solar_position(estimate)
            noon = approx_noon + timedelta(days=noon_day, minutes=-equation)
            if direction == 0:
                estimate = noon
                continue
            degrees = altitude(declination) if callable(altitude) else altitude
            denominator = math.cos(latitude) * math.cos(declination)
            if abs(denominator) < 1e-12:
                return None
            angle = (math.sin(math.radians(degrees)) -
                     math.sin(latitude) * math.sin(declination)) / denominator
            if not -1 <= angle <= 1:
                return None
            estimate = noon + timedelta(minutes=direction * 4 * math.degrees(math.acos(angle)))
        return estimate

    def asr_altitude(declination):
        return math.degrees(math.atan(1 / (calculation["asr"] + math.tan(abs(latitude - declination)))))

    noon_declination, _ = solar_position(anchor)
    asr = event(asr_altitude, 1) if abs(latitude - noon_declination) < math.pi / 2 else None
    prayers = {
        "fajr": event(-fajr, -1), "dhuhr": event(0, 0), "asr": asr,
        "maghrib": event(-0.833, 1), "isha": event(-isha, 1),
    }
    if calculation.get("high_latitude") == "angle":
        sunrise = event(-0.833, -1)
        previous_sunset = event(-0.833, 1, day - timedelta(days=1))
        sunset = prayers["maghrib"]
        next_sunrise = event(-0.833, -1, day + timedelta(days=1))
        if previous_sunset and sunrise and previous_sunset < sunrise:
            floor = sunrise - (sunrise - previous_sunset) * (fajr / 60)
            prayers["fajr"] = max(prayers["fajr"] or floor, floor)
        if sunset and next_sunrise and sunset < next_sunrise:
            ceiling = sunset + (next_sunrise - sunset) * (isha / 60)
            prayers["isha"] = min(prayers["isha"] or ceiling, ceiling)
    return {name: (instant + timedelta(seconds=30)).replace(second=0, microsecond=0)
            if instant else None for name, instant in prayers.items()}


def validate_calculation(update, saved=None):
    mode = update.get("mode", "manual")
    if mode == "manual":
        return mode, None
    if mode != "automatic" or not isinstance(update.get("calculation"), dict):
        raise ValueError("Choose manual or automatic prayer times.")
    spec = update["calculation"]
    method, asr = spec.get("method"), spec.get("asr")
    if not isinstance(method, str) or method not in METHODS or type(asr) is not int or asr not in (1, 2):
        raise ValueError("Choose a calculation method and Asr convention.")
    high_latitude = spec.get("high_latitude", "none")
    if high_latitude not in ("none", "angle"):
        raise ValueError("Choose a summer twilight rule.")
    city = spec.get("city")
    preserve = isinstance(city, str) and city in LEGACY and saved and saved.get("city") == city
    if preserve:
        latitude, longitude, zone = saved["latitude"], saved["longitude"], saved["timezone"]
    elif isinstance(city, str) and (city in LEGACY or city in CITIES):
        city = LEGACY.get(city, city)
        _, latitude, longitude, zone = CITIES[city]
    elif city == "custom":
        latitude, longitude, zone = spec.get("latitude"), spec.get("longitude"), update.get("timezone")
        if (type(latitude) not in (int, float) or not -90 <= latitude <= 90 or
                type(longitude) not in (int, float) or not -180 <= longitude <= 180):
            raise ValueError("Enter valid latitude and longitude.")
    else:
        raise ValueError("Choose a city or enter a custom location.")
    return mode, {"city": city, "latitude": latitude, "longitude": longitude,
                  "method": method, "asr": asr, "timezone": zone, "high_latitude": high_latitude}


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


def validated_config(update, saved=None):
    if not isinstance(update, dict):
        raise ValueError("Settings must be an object.")
    mode, calculation = validate_calculation(update, saved)
    zone = calculation["timezone"] if calculation else update.get("timezone")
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
        if mode == "manual" and row["enabled"] and not value:
            raise ValueError(f"Set a time before enabling {name.title()}.")
    return {"timezone": zone, "prayers": prayers, "mode": mode, "calculation": calculation}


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
        config = validated_config(update, self.state.get("calculation"))
        if type(update.get("revision")) is not int or update["revision"] != self.state["revision"]:
            raise RevisionConflict
        if all(self.state.get(key, "manual" if key == "mode" else None) == value
               for key, value in config.items()):
            return
        self.persist({**self.state, **config, "revision": self.state["revision"] + 1,
                      "effective_at": now.isoformat()})

    def reset(self, revision):
        if revision != str(self.state["revision"]):
            raise RevisionConflict
        self.persist({
            "revision": self.state["revision"] + 1, "timezone": "",
            "effective_at": None, "claims": self.state["claims"],
            "prayers": {name: {"time": "", "enabled": False} for name in PRAYERS},
        })

    def events(self, now, state=None):
        state = self.state if state is None else state
        if not state["timezone"]:
            return
        zone = ZoneInfo(state["timezone"])
        today = now.astimezone(zone).date()
        for offset in (-1, 0, 1):
            day = today + timedelta(days=offset)
            calculation = state.get("calculation")
            automatic = calculated_times(day, zone, calculation) if calculation else None
            for name in PRAYERS:
                row = state["prayers"][name]
                if row["enabled"] and day.isoformat() > state["claims"].get(name, ""):
                    due = automatic[name] if automatic is not None else local_due(day, row["time"], zone)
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

    def view(self, now, update=None):
        state = self.state if update is None else {**self.state, **validated_config(update, self.state.get("calculation"))}
        result = {key: state[key] for key in ("revision", "timezone", "prayers")}
        result.update(mode=state.get("mode", "manual"), calculation=state.get("calculation"))
        if result["calculation"]:
            zone = ZoneInfo(result["timezone"])
            times = calculated_times(now.astimezone(zone).date(), zone, result["calculation"])
            result["today"] = {name: due.astimezone(zone).strftime("%H:%M") if due else None
                               for name, due in times.items()}
        upcoming = min((event for event in self.events(now, state) if event[0] > now), default=None)
        result["next"] = None
        if upcoming:
            due, name, _ = upcoming
            local = due.astimezone(ZoneInfo(state["timezone"]))
            result["nextSeconds"] = int((due - now).total_seconds())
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
            self.reply(200, {"authenticated": self.authenticated(), "pairing": self.server.pairing is not None,
                             "preview": True, "cities": CITY_OPTIONS, "citySearch": True})
        elif not self.require_pairing():
            return
        elif self.path == "/api/v1/cities":
            key = self.headers.get("X-City-ID")
            if key:
                row = EXTRA_CITIES.get(key, ("", ""))[1]
                self.reply(200 if row else 404, row.encode(), "text/plain; charset=utf-8")
                return
            try:
                query = bytes.fromhex(self.headers.get("X-City-Search", "")[:512]).decode()
            except ValueError:
                self.reply(400, {"error": "Invalid search"})
                return
            self.reply(200, "\n".join(search_cities(query)).encode(), "text/plain; charset=utf-8")
        elif self.path == "/api/v1/config":
            self.reply(200, self.server.schedule.view(datetime.now(UTC)))
        elif self.path == "/api/v1/status":
            self.reply(200, {"message": self.server.status})
        else:
            self.reply(404, {"error": "Page unavailable."})

    def do_PUT(self):
        if not self.allowed(write=True) or not self.require_pairing():
            return
        if self.path not in ("/api/v1/config", "/api/v1/preview"):
            self.reply(404, {"error": "Page unavailable."})
            return
        try:
            size = int(self.headers.get("Content-Length", "0"))
            if not 0 < size <= 4096:
                raise ValueError("Invalid settings size.")
            update = json.loads(self.rfile.read(size))
            now = datetime.now(UTC)
            if self.path == "/api/v1/preview":
                result = self.server.schedule.view(now, update)
            else:
                self.server.schedule.save(update, now)
                result = self.server.schedule.view(now)
        except ValueError as exc:
            self.reply(400, {"error": str(exc)})
        except RevisionConflict:
            self.reply(409, {"error": "Settings changed in another tab. Reload the page before saving."})
        except OSError:
            self.reply(503, {"error": "Could not save. Your previous settings are still active."})
        else:
            self.reply(200, result)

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
        if self.path == "/api/v1/config/reset":
            try:
                self.server.schedule.reset(self.headers.get("X-Adhan-Revision"))
            except RevisionConflict:
                self.reply(409, {"error": "Settings changed. Reload the page before saving."})
            except OSError:
                self.reply(503, {"error": "Could not reset settings."})
            else:
                self.reply(200, self.server.schedule.view(datetime.now(UTC)))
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
    directory = ROOT / ".local" / "prayer-preview"
    pairing = Pairing(directory / "browsers.json") if args.pairing else None
    with Preview(args.port, Schedule(directory / "state.json"), pairing) as server:
        if args.open_pairing:
            print(f"Local pairing code (valid for three minutes): {pairing.open()}", flush=True)
        print(f"Open http://127.0.0.1:{server.server_port}", flush=True)
        server.serve_forever()


if __name__ == "__main__":
    main()
