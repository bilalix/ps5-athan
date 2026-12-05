"""Host tests for actual tone generation/cleanup, not console compatibility."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]

class AudioToneTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        directory = Path(cls.temp.name)
        obj = directory / 'tone.o'
        cls.binary = directory / 'tone-test'
        common = ['gcc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-fsanitize=address,undefined', '-g']
        subprocess.run(common + ['-Dmain=audio_probe_main', '-Dclose=probe_test_close', '-Dwrite=probe_test_write', '-Dgetpid=probe_test_getpid', '-c', str(ROOT / 'probes/audio-tone/main.c'), '-o', str(obj)], check=True)
        subprocess.run(common + [str(ROOT / 'tests/audio-tone-fake.c'), str(obj), '-o', str(cls.binary)], check=True)

    def scenario(self, mode):
        subprocess.run([str(self.binary), str(mode)], check=True)

    def test_samples_bounded_stereo_faded_and_silence_drained(self): self.scenario(0)
    def test_init_failure_does_not_open(self): self.scenario(1)
    def test_open_failure_does_not_output_or_close_invalid_handle(self): self.scenario(2)
    def test_output_failure_stops_and_closes_handle(self): self.scenario(3)
    def test_close_failure_reported(self): self.scenario(4)

if __name__ == '__main__': unittest.main()
