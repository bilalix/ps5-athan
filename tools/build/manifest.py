"""Record application source and tool identities without connection details."""
import hashlib
import json
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[2]
name, artifact, *sources = sys.argv[1:]
artifact = Path(artifact).resolve()


def run(*args):
    return subprocess.check_output(args, cwd=root, text=True).strip()


inputs = [Path(p).resolve() for p in sources]
inputs += [root / p for p in ("tools/toolchain.lock", "tools/llvm-packages.sha256",
                              "tools/env.sh", "tools/build/manifest.py")]
data = {
    "component": name,
    "sdk_commit": run("git", "-C", str(root / ".local/src/sdk"), "rev-parse", "HEAD"),
    "project_base_commit": run("git", "rev-parse", "HEAD"),
    "project_has_local_changes": bool(run("git", "status", "--porcelain")),
    "compiler": run(str(root / ".local/llvm/usr/lib/llvm-18/bin/clang"), "--version").splitlines()[0],
    "artifact": str(artifact.relative_to(root)),
    "artifact_size_bytes": artifact.stat().st_size,
    "artifact_sha256": hashlib.sha256(artifact.read_bytes()).hexdigest(),
    "inputs_sha256": {str(p.relative_to(root)): hashlib.sha256(p.read_bytes()).hexdigest() for p in inputs},
}
(artifact.parent / "build-manifest.json").write_text(json.dumps(data, indent=2) + "\n")
