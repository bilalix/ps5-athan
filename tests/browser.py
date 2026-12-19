"""Check the production page in an isolated Chrome profile without a PS5."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile

page = Path("build/web/index.html").read_text()
script = Path("tests/dashboard.js").read_text()
fixture = Path("build/dashboard-test.html").resolve()
fixture.write_text(page.replace("</title>", "</title><script>" + script + "</script>"))
if "--fixture-only" not in sys.argv:
    with tempfile.TemporaryDirectory() as profile:
        result = subprocess.run(["google-chrome", "--headless=new", "--disable-gpu",
                                 "--no-first-run", "--user-data-dir=" + profile,
                                 "--virtual-time-budget=2500", "--dump-dom", fixture.as_uri()],
                                capture_output=True, text=True, timeout=30, check=True)
        match = re.search(r'<body[^>]*data-check="([^"]+)"', result.stdout)
        if not match or match[1] != "passed":
            sys.exit("Dashboard check failed: " + (match[1] if match else "no result"))
        print("Dashboard check passed")
