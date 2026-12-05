"""Stage project-owned probe inputs; preserve the pinned template checkout."""
import json
import math
from pathlib import Path
import shutil
import struct
import sys
import zlib

root = Path(__file__).resolve().parents[1]
template = root / '.local/src/native-app-template'
stage = template / 'probe_inputs'
if stage.is_symlink(): raise SystemExit('Refusing symlinked input directory')
files = {
    'src/main.cpp': root / 'probes/native-audio/main.cpp',
    'src/probes/native-audio/audio_probe.c': root / 'probes/native-audio/audio_probe.c',
    'src/probes/native-audio/audio_probe.h': root / 'probes/native-audio/audio_probe.h',
    'src/probes/audio-diagnostic/audio_diagnostic_api.h': root / 'probes/audio-diagnostic/audio_diagnostic_api.h',
    'src/probes/audio-tone/audio_api.h': root / 'probes/audio-tone/audio_api.h',
}
for name in ('demo_renderer.cpp', 'demo_renderer.hpp', 'frame_submission.hpp'):
    files['src/' + name] = template / 'src' / name
expected = set(files) | {'sce_sys/param.json', 'sce_sys/icon0.png'}
if stage.exists():
    unexpected = {str(p.relative_to(stage)) for p in stage.rglob('*') if p.is_file()} - expected
    if unexpected: raise SystemExit('Unexpected staged inputs; inspect before rebuilding')
for destination, source in files.items():
    target = stage / destination
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source, target)
param = json.loads((template / 'sce_sys/param.json').read_text())
param.update(titleId='PPSA97941', conceptId='97941',
             contentId='UP9000-PPSA97941_00-ATHANAUDIOPROBE1',
             applicationCategoryType=65536, contentBadgeType=2)
param.pop('gameIntent', None)
param['localizedParameters'] = {'defaultLanguage':'en-US', 'en-US':{'titleName':'Athan Audio Probe'}}
param['pubtools']['creationDate'] = '2026-12-04 00:00:00'
assets = stage / 'sce_sys'
assets.mkdir(parents=True, exist_ok=True)
(assets / 'param.json').write_text(json.dumps(param, indent=2) + '\n')
# Own procedural waveform icon. No copied selection audio/backgrounds.
def chunk(kind, data):
    return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
rows = bytearray()
for y in range(512):
    rows.append(0)
    for x in range(512):
        line = 256 + round(85 * math.sin((x - 64) * 2 * math.pi / 128))
        color = (90,210,255,255) if 64 <= x <= 448 and abs(y-line) <= 5 else (14,24,42,255)
        rows.extend(color)
png = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB',512,512,8,6,0,0,0)) + chunk(b'IDAT',zlib.compress(rows,9)) + chunk(b'IEND',b'')
(assets / 'icon0.png').write_bytes(png)
print('Staged native audio app: PPSA97941 (local provisional identity only).')
