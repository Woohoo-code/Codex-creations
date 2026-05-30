#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

MAX_GBA_ROM_BYTES=$((32 * 1024 * 1024))

cleanup() {
  rm -f startup.o gba_ascii_racer.o ascii_racer.elf
}
trap cleanup EXIT

clang -target arm-none-eabi -mcpu=arm7tdmi -marm -ffreestanding -fno-builtin -fno-pic -O2 -c startup.S -o startup.o
clang -target arm-none-eabi -mcpu=arm7tdmi -marm -ffreestanding -fno-builtin -fno-pic -O2 -c gba_ascii_racer.c -o gba_ascii_racer.o
ld.lld -T linker.ld -nostdlib startup.o gba_ascii_racer.o -o ascii_racer.elf
llvm-objcopy -O binary --only-section=.text ascii_racer.elf ascii_racer.gba
python3 fix_gba_header.py ascii_racer.gba

rom_size=$(wc -c < ascii_racer.gba)
if (( rom_size > MAX_GBA_ROM_BYTES )); then
  echo "error: ascii_racer.gba is ${rom_size} bytes; GBA ROMs must be at most ${MAX_GBA_ROM_BYTES} bytes (32 MiB)" >&2
  exit 1
fi
printf 'size check passed: ascii_racer.gba is %s bytes (max %s bytes / 32 MiB)\n' "$rom_size" "$MAX_GBA_ROM_BYTES"
