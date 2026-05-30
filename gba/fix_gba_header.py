#!/usr/bin/env python3
"""Patch the GBA header checksum and pad the ROM to a friendly size."""
from pathlib import Path
import sys

rom_path = Path(sys.argv[1])
data = bytearray(rom_path.read_bytes())
if len(data) < 0xC0:
    raise SystemExit("ROM is too small to contain a GBA header")
checksum = 0
for value in data[0xA0:0xBD]:
    checksum = (checksum - value) & 0xFF
data[0xBD] = (checksum - 0x19) & 0xFF
while len(data) % 4:
    data.append(0)
rom_path.write_bytes(data)
print(f"wrote {rom_path} ({len(data)} bytes), header checksum=0x{data[0xBD]:02x}")
