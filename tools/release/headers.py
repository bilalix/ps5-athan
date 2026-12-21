"""Collect attribution blocks from headers used by both PS5 toolchains."""
from pathlib import Path
import re
import subprocess
import sys

template = Path('.local/src/native-app-template')
sdk = Path('.local/ps5-payload-sdk')
headers = {}

def include(path, label):
    path = Path(path)
    if path.is_file() and path.suffix == '.h':
        headers[path.resolve()] = label

def dependencies(compiler, flags, sources):
    result = subprocess.check_output([compiler, *flags, '-M', *sources], text=True)
    for token in result.replace('\\\n', ' ').split():
        if '/include/' in token:
            include(token, 'SDK / ' + token.split('/include/', 1)[1])

cc = sdk / 'bin/prospero-clang'
for directory in ['installer', 'service']:
    flags = ['-std=c11', '-D_POSIX_C_SOURCE=200809L', '-O2']
    sources = list(Path('src/installer').glob('*.c'))
    if directory == 'service':
        flags += ['-O1', '-D__BSD_VISIBLE=1', '-DATHAN_PS5', '-Ibuild/web', '-Ibuild/generated']
        sources = [p for d in ('service', 'prayer', 'location') for p in (Path('src') / d).glob('*.c')]
    dependencies(cc, flags, sources)
sdk_source = Path('.local/src/sdk')
dependencies('.local/llvm/usr/lib/llvm-18/bin/clang',
             ['-target', 'x86_64-sie-ps5', '-fPIC', '-O1', '-nobuiltininc',
              '-isystem', sdk_source / 'include/freebsd'],
             [sdk_source / 'libc' / name for name in ('syscalls.c', 'gmtime.c')])
deps = subprocess.check_output(['.local/native-host/usr/bin/ninja', '-f',
                                template / 'build/app.ninja', '-t', 'deps'], text=True)
for line in deps.splitlines():
    if '/target/include/' in line and '/c++/' not in line:
        include(line.strip(), 'Launcher SDK / ' + line.split('/target/include/')[1])
if not all(any(name.startswith(prefix) for name in headers.values()) for prefix in ('SDK', 'Launcher SDK')):
    raise ValueError('Missing target header dependencies')
blocks = {}
for path, name in sorted(headers.items(), key=lambda pair: pair[1]):
    text = path.read_text(encoding='utf-8', errors='surrogateescape')
    for comment in re.findall(r'/\*.*?\*/|(?:(?:^|\n)[ \t]*//[^\n]*)+', text, re.S):
        if re.search(r'copyright|redistribution and use|SPDX-License-Identifier|permission is hereby granted|THIS SOFTWARE IS PROVIDED', comment, re.I):
            blocks.setdefault(comment.strip(), set()).add(name)
out = ['Adhan — target header notices', 'See LLVM.txt for libc++ and the source archive for the complete headers.']
for comment, names in blocks.items():
    out += ['', ', '.join(sorted(names)), comment]
Path(sys.argv[1]).write_text('\n'.join(out) + '\n')
print(f'{len(headers)} SDK headers, {len(blocks)} distinct notice blocks')
