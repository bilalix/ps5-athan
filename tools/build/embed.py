"""Describe the six title files embedded by the installer."""
from pathlib import Path
import sys

app = Path(sys.argv[2])
files = {
    "launcher": "eboot.bin", "service": "athan-service.elf", "catalog": "cities.tsv",
    "runtime": "sce_module/libc.prx", "icon": "sce_sys/icon0.png",
    "metadata": "sce_sys/param.json",
}
lines = [".section .rodata"]
for symbol, path in files.items():
    lines.extend((
        f".global {symbol}_start, {symbol}_end",
        f"{symbol}_start:",
        f'.incbin "{app / path}"',
        f"{symbol}_end:",
    ))
lines.append('.section .note.GNU-stack,"",@progbits')
Path(sys.argv[1]).write_text("\n".join(lines) + "\n")
