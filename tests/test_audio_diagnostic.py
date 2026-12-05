"""Bounded route/gain comparison tests with fake PS5 APIs and sanitizers."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
class DiagnosticTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        obj = directory / 'diagnostic.o'
        cls.binary = directory / 'diagnostic-test'
        common = ['gcc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-fsanitize=address,undefined', '-g']
        subprocess.run(common + ['-Dmain=diagnostic_main', '-Dclose=probe_test_close', '-Dwrite=probe_test_write', '-Dgetpid=probe_test_getpid', '-c', str(ROOT / 'probes/audio-diagnostic/main.c'), '-o', str(obj)], check=True)
        subprocess.run(common + [str(ROOT / 'tests/audio-diagnostic-fake.c'), str(obj), '-o', str(cls.binary)], check=True)
    def scenario(self, mode): subprocess.run([str(self.binary), str(mode)], check=True)
    def test_three_routed_cases_keep_samples_quiet(self): self.scenario(0)
    def test_init_failure_opens_nothing(self): self.scenario(1)
    def test_open_failure_does_not_touch_invalid_handle(self): self.scenario(2)
    def test_output_failure_closes_each_owned_handle(self): self.scenario(3)
    def test_close_failure_prevents_next_open(self): self.scenario(4)
    def test_gain_failure_never_plays(self): self.scenario(5)
    def test_state_failure_never_plays(self): self.scenario(6)
    def test_unrouted_ports_never_play(self): self.scenario(7)
    def test_only_routed_bgm_port_plays(self): self.scenario(8)
    def test_user_lookup_failure_skips_user_case(self): self.scenario(9)
    def test_route_appearing_after_gain_allows_playback(self): self.scenario(10)
if __name__ == '__main__': unittest.main()
