"""Validate a locally built native title without any console connection."""
import hashlib
import json
from pathlib import Path
import struct
import zipfile

root=Path(__file__).resolve().parents[1]
out=root/'build/native-app'
manifest=json.loads((out/'build-manifest.json').read_text())
title=manifest['title_id']
assert title=='PPSA97941' and manifest['installed'] is False and manifest['console_tested'] is False
assert manifest['title_id_collision_checked'] is False
app=out/title
expected={'eboot.bin','sce_module/libc.prx','sce_sys/param.json','sce_sys/icon0.png'}
assert set(manifest['app_files'])==expected
assert {str(p.relative_to(app)) for p in app.rglob('*') if p.is_file()}==expected
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
for name,data in manifest['app_files'].items():
    assert sha(app/name)==data['sha256'] and (app/name).stat().st_size==data['size']
for name,digest in manifest['input_sha256'].items():assert sha(root/name)==digest
param=json.loads((app/'sce_sys/param.json').read_text())
assert param['titleId']==title and param['conceptId']==title[4:]
assert param['contentId']=='UP9000-PPSA97941_00-ATHANAUDIOPROBE1'
assert param['applicationCategoryType']==65536 and param['contentBadgeType']==2
assert 'gameIntent' not in param and param.get('versionFileUri','')==''
assert param['localizedParameters']['en-US']['titleName']=='Athan Audio Probe'
assert struct.unpack('<I',(app/'eboot.bin').read_bytes()[:4])[0]==0x1D3D154F
assert sha(app/'sce_module/libc.prx')=='e6ff45d16adf687855cc3b33b0c8a4132b6504360b221e0a34c7e99fb3ba0036'
icon=(app/'sce_sys/icon0.png').read_bytes()
assert icon[:8]==b'\x89PNG\r\n\x1a\n' and struct.unpack('>II',icon[16:24])==(512,512)
archive=out/(title+'.zip')
assert sha(archive)==manifest['zip_sha256']
with zipfile.ZipFile(archive) as z:
    assert z.testzip() is None
    for item in z.infolist():
        path=Path(item.filename)
        assert not path.is_absolute() and '..' not in path.parts and path.parts[0]==title
        assert (item.external_attr>>16)&0o777==0o777
        assert (item.external_attr>>16)&0o170000 in (0o040000,0o100000)
        if not item.is_dir():
            name=str(Path(*path.parts[1:]))
            assert name in expected and z.read(item.filename)==(app/name).read_bytes()
private=root/'.local/private/console.json'
if private.exists():
    address=json.loads(private.read_text())['host'].encode('ascii')
    assert all(address not in (app/name).read_bytes() for name in expected)
print('PASS: native title identity, inputs, file hashes, FSELF magic, runtime, icon, ZIP CRC/permissions/contents and private-address exclusion.')
print('NOT VERIFIED: title-ID collision, installation, runtime on firmware 13.60, audible output or gameplay coexistence.')
