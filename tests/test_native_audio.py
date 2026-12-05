"""Host checks of the native app core and one-shot UI; no console/audio."""
from pathlib import Path
import subprocess
import tempfile
import unittest
ROOT=Path(__file__).resolve().parents[1]
class NativeAudioTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp=tempfile.TemporaryDirectory();cls.addClassCleanup(cls.temp.cleanup)
        d=Path(cls.temp.name);cls.audio=d/'audio';cls.ui=d/'ui'
        flags=['-Wall','-Wextra','-Werror','-g','-fsanitize=address,undefined']
        subprocess.run(['gcc','-std=c11',*flags,str(ROOT/'probes/native-audio/audio_probe.c'),str(ROOT/'tests/native-audio-fake.c'),'-o',str(cls.audio)],check=True)
        obj=d/'ui.o'
        subprocess.run(['g++','-std=c++20',*flags,'-Dmain=app_probe_main','-Dclock_gettime=probe_test_clock_gettime','-I'+str(ROOT/'tests/native-ui-mock'),'-I'+str(ROOT),'-c',str(ROOT/'probes/native-audio/main.cpp'),'-o',str(obj)],check=True)
        subprocess.run(['g++','-std=c++20',*flags,str(ROOT/'tests/native-ui-fake.cpp'),str(obj),'-o',str(cls.ui)],check=True)
    def audio_case(self,mode):subprocess.run([str(self.audio),str(mode)],check=True)
    def test_quiet_stereo_fades_and_exact_frames(self):self.audio_case(0)
    def test_init_failure(self):self.audio_case(1)
    def test_failed_user_and_system_open(self):self.audio_case(2)
    def test_output_failure_closes(self):self.audio_case(3)
    def test_close_error_retained(self):self.audio_case(4)
    def test_gain_error_skips_samples(self):self.audio_case(5)
    def test_state_error_skips_samples(self):self.audio_case(6)
    def test_system_user_fallback(self):self.audio_case(7)
    def test_no_route_skips_samples(self):self.audio_case(8)
    def test_user_lookup_failure_fallback(self):self.audio_case(9)
    def test_ui_attempts_only_once_across_redraw_and_clock_jump(self):subprocess.run([str(self.ui),'0'],check=True)
    def test_ui_clock_fault_never_starts_audio(self):subprocess.run([str(self.ui),'1'],check=True)
if __name__=='__main__':unittest.main()
