"""Generate the external Adhan city rows from GeoNames cities1000 and countryInfo."""
from collections import Counter
import json
import re
import sys
import unicodedata
import zipfile
from pathlib import Path
from zoneinfo import available_timezones

ROOT = Path(__file__).resolve().parents[2] / "data"

def normalize(text):
    text = unicodedata.normalize("NFD", text).lower()
    return re.sub(r"[\W_]+", " ", re.sub(r"[\u0300-\u036f\u064b-\u065f\u0640]", "", text)).strip()

def search_key(text):
    # Keep display spelling and the original deduplication rule unchanged.
    return normalize(text).translate(str.maketrans("\u0649\u0629", "\u064a\u0647"))


def distinguish(rows, base, regions, divisions):
    """Label same-country namesakes without changing their saved IDs."""
    def counts():
        return Counter([(r["city"], r["country"]) for r in base] +
                       [(r[4], r[6]) for r in rows])

    def arabic_counts():
        return Counter([(r.get("city_ar", r["city"]), r["country_ar"]) for r in base] +
                       [(r[5] or r[4], r[7]) for r in rows])

    arabic = {
        "Massachusetts": "\u0645\u0627\u0633\u0627\u062a\u0634\u0648\u0633\u062a\u0633",
        "Maryland": "\u0645\u0627\u0631\u064a\u0644\u0627\u0646\u062f",
        "Ohio": "\u0623\u0648\u0647\u0627\u064a\u0648",
        "Minnesota": "\u0645\u064a\u0646\u064a\u0633\u0648\u062a\u0627",
    }
    for level in range(3):
        labels = counts()
        localized = arabic_counts()
        for r in rows:
            if labels[r[4], r[6]] < 2 and localized[r[5] or r[4], r[7]] < 2:
                continue
            if level < 2:
                region = regions.get(divisions[r[0]][level])
                if not region:
                    continue
            else:
                region = f"{r[1]} / {r[2]}"
            translated = arabic.get(region, region)
            r[5] = (r[5] or r[4]) + "\u060c " + translated
            r[4] += ", " + region
            r[8] += " " + search_key(region + " " + translated)
    if max(counts().values()) > 1 or max(arabic_counts().values()) > 1:
        raise ValueError("Ambiguous city labels")


def generate(archive, countries, admin1, admin2):
    regions = {}
    for path in (admin1, admin2):
        for line in Path(path).read_text(encoding="utf-8").splitlines():
            code, name, *_ = line.split("\t")
            regions[code] = name
    divisions = {}
    base = json.loads((ROOT / "adhan-cities.json").read_text())
    names = {r["country"]: r["country_ar"] for r in base}
    codes = {r[0]: r[4] for line in Path(countries).read_text().splitlines()
             if line and not line.startswith("#") for r in [line.split("\t")]}
    seen = {r["id"] for r in base}
    labels = {(normalize(r["city"]), r["country"], round(r["latitude"], 1), round(r["longitude"], 1)) for r in base}
    zones = available_timezones()
    rows = []
    with zipfile.ZipFile(archive).open("cities1000.txt") as stream:
        for line in stream:
            r = line.decode().rstrip("\r\n").split("\t")
            if r[7] in ("PPLX", "PPLH", "PPLQ", "PPLW") or r[17] not in zones:
                continue
            country = codes.get(r[8])
            if country not in names or "g" + r[0] in seen:
                continue
            city = r[2] or r[1]
            arabic = next((a for a in r[3].split(",") if re.fullmatch(r"[\u0621-\u064a\u066e-\u06d3 -]+", a)), "")
            alias = ""
            if r[8] == "GB":
                alias = "uk britain \u0628\u0631\u064a\u0637\u0627\u0646\u064a\u0627"
            variants = [city, arabic, r[1]]
            variants.extend(a for a in r[3].split(",")
                            if re.fullmatch(r"[\u0621-\u064a\u066e-\u06d3 -]+", a))
            if city == "Cambridge":
                arabic = "\u0643\u0627\u0645\u0628\u0631\u064a\u062f\u062c"
                variants = [city, arabic, "\u0643\u0627\u0645\u0628\u0631\u062f\u062c",
                            "\u0643\u0645\u0628\u0631\u062f\u062c", "\u0643\u064a\u0645\u0628\u0631\u064a\u062f\u062c"]
            label = (normalize(city), country, round(float(r[4]), 1), round(float(r[5]), 1))
            if label in labels:
                continue
            labels.add(label)
            # Pipe-separated city names, then a separate country/region field.
            keys = list(dict.fromkeys(filter(None, map(search_key, variants))))[:5]
            fields = ["g"+r[0], r[4], r[5], r[17], city, arabic, country, names[country],
                      "|".join(keys) + "|" + search_key(" ".join([country, names[country], alias]))]
            divisions[fields[0]] = (r[8]+"."+r[10], r[8]+"."+r[10]+"."+r[11])
            rows.append((int(r[14]), fields))
    rows.sort(key=lambda item: -item[0])
    selected = [fields for _, fields in rows[:50000-len(base)]]
    assert len(selected)+len(base) == 50000 and any(r[0]=="g2653941" for r in selected)
    distinguish(selected, base, regions, divisions)
    (ROOT / "cities.tsv").write_text("".join("\t".join(r)+"\n" for r in selected), encoding="utf-8")

if __name__ == "__main__":
    generate(*sys.argv[1:])
