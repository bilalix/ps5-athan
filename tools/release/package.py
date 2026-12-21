"""Assemble the private beta only when a fresh source build matches the installer."""
from hashlib import sha256
from pathlib import Path, PurePosixPath
import json
import re
import sys
import tarfile
import tempfile
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

version = Path("VERSION").read_text().strip()
if version != "0.9.0-beta":
    raise ValueError("Review release inputs before changing version")
name = "Adhan-" + version
dist = Path("dist")
source = dist / (name + "-source.tar.gz")
rebuilt = Path(sys.argv[1])
installer = (dist / "Adhan.elf").read_bytes()
if installer != rebuilt.read_bytes():
    raise ValueError("Source rebuild differs from installer")

def checksums(files):
    return "".join(f"{sha256(data).hexdigest()}  {file}\n"
                   for file, data in sorted(files.items())).encode()

private = Path(".local/private/console.json")
host = json.loads(private.read_text())["host"].encode() if private.exists() else None
sensitive = re.compile(rb"-----BEGIN [A-Z ]*PRIVATE KEY|github_pat_|gh[pousr]_[A-Za-z0-9]{28}|/home/[^/\s]+/git/|\\\\wsl.localhost|PPSA97946")
def screen(path, data):
    if (host and host in data) or sensitive.search(data):
        raise ValueError(f"Review private material in {path}")
    if {".local", ".git", ".env", "console.json", "settings.v1", "reminders.v1",
        "__pycache__", "build.log"} & set(PurePosixPath(path).parts):
        raise ValueError(f"Unexpected file {path}")

with tarfile.open(source) as archive:
    seen = set()
    for member in archive:
        path = PurePosixPath(member.name)
        if path.parts[0] != name + "-source" or ".." in path.parts or path in seen:
            raise ValueError(member.name)
        seen.add(path)
        tarfile.data_filter(member, str(dist.resolve()))
        if member.isfile():
            screen(member.name, archive.extractfile(member).read())
    header_notices = archive.extractfile(name + "-source/tools/release/licenses/SDK-headers.txt").read()
    notices = archive.extractfile(name + "-source/THIRD_PARTY_NOTICES.md").read()

files = {"licenses/SDK-headers.txt": header_notices, "Adhan.elf": installer, source.name: source.read_bytes(),
         "LICENSE": Path("LICENSE").read_bytes(), "THIRD_PARTY_NOTICES.md": notices,
         "README.md": Path("tools/release/README.md").read_bytes()}
for licence in ("CC-BY-4.0", "Unicode", "LLVM", "tzdata", "zlib", "miniz"):
    path = f"licenses/{licence}.txt"
    files[path] = (Path("tools/release") / path).read_bytes()
for path, data in files.items():
    if path != source.name:
        screen(path, data)
files["SHA256SUMS"] = checksums(files)
target = dist / (name + ".zip")
with tempfile.TemporaryDirectory(dir=dist) as temp:
    candidate = Path(temp) / target.name
    with ZipFile(candidate, "w") as archive:
        for path, data in sorted(files.items()):
            entry = ZipInfo(name + "/" + path, (2026, 12, 21, 0, 0, 0))
            entry.external_attr = 0o100644 << 16
            archive.writestr(entry, data, compress_type=ZIP_DEFLATED)
    with ZipFile(candidate) as archive:
        if archive.testzip() or any(archive.read(name + "/" + k) != v for k, v in files.items()):
            raise ValueError("ZIP verification failed")
    candidate.replace(target)
manifest = checksums({p.name: p.read_bytes() for p in (target, source)})
(dist / (name + "-SHA256SUMS")).write_bytes(manifest)
print(manifest.decode(), end="")
