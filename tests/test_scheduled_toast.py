"""Run the scheduled probe loop with a fake clock and notification backend."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class ScheduledToastTests(unittest.TestCase):
    def test_deadline_grace_window_cancellation_and_errors(self):
        with tempfile.TemporaryDirectory() as directory:
            binary = Path(directory) / "scheduled-toast-test"
            subprocess.run(
                ["cc", "-std=c11", "-D_DEFAULT_SOURCE", "-D_POSIX_C_SOURCE=200809L",
                 "-Wall", "-Wextra", "-Werror",
                 str(ROOT / "tests/scheduled-toast-fake.c"), "-o", str(binary)],
                check=True,
            )
            subprocess.run([str(binary)], check=True)
