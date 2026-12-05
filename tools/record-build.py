"""Record actual local build inputs; no target execution or console access."""
import hashlib
import json
from pathlib import Path
import subprocess
import sys

root = Path(sys.argv[1]).resolve()
out = root / "build/probes/hello_world"

def run(*args):
    return subprocess.check_output(args, cwd=root, text=True).strip()

manifest = {
    "schema_version": 1,
    "sdk_commit": run("git", "-C", str(root / ".local/src/sdk"), "rev-parse", "HEAD"),
    "loader_reference_commit": run("git", "-C", str(root / ".local/src/elfldr"), "rev-parse", "HEAD"),
    "project_base_commit": run("git", "rev-parse", "HEAD"),
    "project_has_local_changes": bool(run("git", "status", "--porcelain")),
    "compiler": run(str(root / ".local/llvm/usr/lib/llvm-18/bin/clang"), "--version").splitlines()[0],
    "linker": run(str(root / ".local/llvm/usr/lib/llvm-18/bin/ld.lld"), "--version"),
    "command": "make sample",
    "source_origin": "sdk/samples/hello_world/main.c (unmodified)",
    "artifact": "build/probes/hello_world/hello_world.elf",
    "artifact_size_bytes": (out / "hello_world.elf").stat().st_size,
    "artifact_sha256": hashlib.sha256((out / "hello_world.elf").read_bytes()).hexdigest(),
    "inputs_sha256": {
        name: hashlib.sha256((root / name).read_bytes()).hexdigest()
        for name in ("tools/toolchain.lock", "tools/llvm-packages.sha256", "tools/env.sh",
                     "tools/bootstrap-toolchain.sh", "tools/build-sample.sh", "tools/record-build.py", "Makefile")
    },
    "console_tested": False,
}
(out / "build-manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
