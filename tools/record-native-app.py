"""Copy and identify a local native-title artifact; never deploy or publish."""
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import zipfile

root = Path(__file__).resolve().parents[1]
template = root / '.local/src/native-app-template'
source = template / 'dist/PPSA97941'
out = root / 'build/native-app'
app = out / 'PPSA97941'
expected = {str(p.relative_to(source)) for p in source.rglob('*') if p.is_file()}
if app.exists() and ({str(p.relative_to(app)) for p in app.rglob('*') if p.is_file()} - expected):
    raise SystemExit('Unexpected output files; inspect rather than deleting')
shutil.copytree(source, app, dirs_exist_ok=True)
with zipfile.ZipFile(out / 'PPSA97941.zip', 'w', compression=zipfile.ZIP_DEFLATED) as archive:
    entries = [app] + sorted(app.rglob('*'))
    for path in entries:
        name = str(path.relative_to(out)) + ('/' if path.is_dir() else '')
        info = zipfile.ZipInfo(name, date_time=(1980,1,1,0,0,0))
        info.create_system = 3
        info.external_attr = ((0o040777 if path.is_dir() else 0o100777) << 16) | (0x10 if path.is_dir() else 0)
        info.compress_type = zipfile.ZIP_DEFLATED
        archive.writestr(info, b'' if path.is_dir() else path.read_bytes())
run = lambda *args: subprocess.check_output(args, cwd=root, text=True).strip()
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
manifest = {
    'title_id': 'PPSA97941', 'title_id_collision_checked': False,
    'app_name': 'Athan Audio Probe', 'category': 'media',
    'template_commit': run('git','-C',str(template),'rev-parse','HEAD'),
    'project_base_commit': run('git','rev-parse','HEAD'),
    'project_has_local_changes': bool(run('git','status','--porcelain')),
    'compiler': run(str(root / '.local/llvm/usr/lib/llvm-18/bin/clang'),'--version').splitlines()[0],
    'console_tested': False, 'installed': False,
    'native_sdk_release': 'v0.42', 'zlib_version': '1.3.2',
    'compiler_binary_sha256': sha((root / '.local/llvm/usr/lib/llvm-18/bin/clang').resolve()),
    'ninja_binary_sha256': sha(root / '.local/native-host/usr/bin/ninja'),
    'app_files': {str(p.relative_to(app)): {'size':p.stat().st_size, 'sha256':sha(p)} for p in sorted(app.rglob('*')) if p.is_file()},
    'zip_sha256': sha(out / 'PPSA97941.zip'),
    'input_sha256': {},
}
inputs = [root / p for p in ('tools/native-app.lock','tools/stage-native-audio.py','tools/build-native-audio.sh','tools/record-native-app.py','tools/validate-native-app.py','probes/audio-diagnostic/audio_diagnostic_api.h','probes/audio-tone/audio_api.h')]
inputs += sorted((root / 'probes/native-audio').glob('*'))
manifest['input_sha256'] = {str(p.relative_to(root)):sha(p) for p in inputs if p.is_file()}
with zipfile.ZipFile(out / 'PPSA97941.zip') as archive:
    assert all(not p.filename.startswith('/') and '..' not in Path(p.filename).parts for p in archive.infolist())
(out / 'build-manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')
print('Local title folder:', app.relative_to(root))
print('ZIP SHA-256:', manifest['zip_sha256'])
print('Not installed or console-tested; identity collision check still required.')
