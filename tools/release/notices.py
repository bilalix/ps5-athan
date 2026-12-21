"""Generate recipient notices from the inventory without private review links."""
from pathlib import Path
import re
import sys

text = Path("THIRD_PARTY_NOTICES.md").read_text()
text = text[:text.index("## Archived experiments")] + text[text.index("## Media launcher"):]
text = text.replace("# Third-party inventory", "# Adhan 0.9.0-beta — third-party notices")
text = re.sub(r"^.*(?:elfldr|See the \[redistribution review\]).*\n", "", text, flags=re.M)
text = re.sub(r"\[([^]]+)\]\(docs/[^)]+\)", r"\1", text)
text = text.replace("See the asset review. ", "")
text = text.split("See tools/native-app.lock")[0] + "\n\n## Time zone transitions" + text.split("## Time zone transitions", 1)[1]
text = text.replace("Before distributing an ELF, verify all linked components and include applicable licence texts, notices and corresponding source. ", "")
text += """
## Source and licence files

The enclosed Adhan source includes the application, the launcher template build subset and both SDK source snapshots. See vendor/REVISIONS and the copyright and licence notices in individual files, including FreeBSD headers. SDK startup and system call code includes copyright (C) 2024–2026 John Törnblom, idlesauce and sleirsgoevy. The launcher SDK source revision is 4eb701204fc3f8d31e84cf8ca272974e2be9c867. Its libc++ headers are from LLVM 18.1.8 under Apache-2.0 WITH LLVM-exception. The runtime shim is generated from the template sources. No upstream template artwork or audio is included.

See LICENSE for GPLv3 and the licence files for LLVM, zlib, miniz, Unicode, tzdata and CC BY 4.0. They are in licenses in the installer ZIP and tools/release/licenses in the source archive. The MIT notice above covers gmtime. See BUILD.md in the source archive for the build instructions.
"""
Path(sys.argv[1]).write_text(text)
