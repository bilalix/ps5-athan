"""Assemble the same offline page for the PS5 and local preview."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
WEB = ROOT / "web"


def bundle(path):
    def include(match):
        if match[1] == "version":
            from html import escape
            return escape((ROOT / "VERSION").read_text().strip())
        asset = (WEB / match[1]).resolve()
        if not asset.is_relative_to(WEB) or asset.suffix not in (".css", ".js", ".json"):
            raise ValueError(f"Invalid page input {asset}")
        return asset.read_text(encoding="utf-8").rstrip("\n")
    return re.sub(r"\{\{([\w./-]+)\}\}", include, path.read_text(encoding="utf-8"))


if __name__ == "__main__":
    html = bundle(WEB / "index.html")
    out = ROOT / "build/web"
    out.mkdir(exist_ok=True, parents=True)
    (out / "index.html").write_text(html, encoding="utf-8")
    data = html.encode("utf-8")
    lines = [", ".join(map(str, data[i:i+24])) for i in range(0, len(data), 24)]
    (out / "adhan-page.h").write_text("static const char page[] = {\n" + ",\n".join(lines) + ",\n0\n};\n")
