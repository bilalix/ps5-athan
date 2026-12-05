"""Routing-only association tests with a fake backend, no console/network."""
from pathlib import Path
import subprocess
import tempfile
import unittest
ROOT = Path(__file__).resolve().parents[1]
class FocusTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        cls.binary = directory / 'focus-test'
        obj = directory / 'focus.o'
        common = ['gcc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-fsanitize=address,undefined', '-g']
        subprocess.run(common + ['-Dmain=focus_probe_main', '-Dclose=probe_test_close', '-Dwrite=probe_test_write', '-Dgetpid=probe_test_getpid', '-c', str(ROOT / 'probes/audio-focus/main.c'), '-o', str(obj)], check=True)
        subprocess.run(common + [str(ROOT / 'tests/audio-focus-fake.c'), str(obj), '-o', str(cls.binary)], check=True)
    def scenario(self, mode): subprocess.run([str(self.binary), str(mode)], check=True)
    def test_owned_port_association_only(self): self.scenario(0)
    def test_init_failure(self): self.scenario(1)
    def test_no_focus_pid(self): self.scenario(2)
    def test_focus_query_failure(self): self.scenario(3)
    def test_open_failure(self): self.scenario(4)
    def test_gain_failure(self): self.scenario(5)
    def test_state_failure(self): self.scenario(6)
    def test_attach_failure_still_closes_port(self): self.scenario(7)
if __name__ == '__main__': unittest.main()
