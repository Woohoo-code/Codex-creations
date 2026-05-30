#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

DOWNLOAD_ZIP="ascii_racer_gba.zip"
ROM_PATH="gba/ascii_racer.gba"
MAX_GBA_ROM_BYTES=$((32 * 1024 * 1024))

./gba/build_gba.sh

rom_size=$(wc -c < "$ROM_PATH")
if (( rom_size > MAX_GBA_ROM_BYTES )); then
  echo "error: ${ROM_PATH} is ${rom_size} bytes; GBA ROMs must be at most ${MAX_GBA_ROM_BYTES} bytes (32 MiB)" >&2
  exit 1
fi

rm -f "$DOWNLOAD_ZIP"
python3 - <<'PY'
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile

zip_path = Path("ascii_racer_gba.zip")
rom_path = Path("gba/ascii_racer.gba")
with ZipFile(zip_path, "w", compression=ZIP_DEFLATED) as archive:
    archive.write(rom_path, arcname=rom_path.name)
PY

zip_size=$(wc -c < "$DOWNLOAD_ZIP")
printf 'download ready: %s (%s bytes) contains %s (%s bytes)\n' "$DOWNLOAD_ZIP" "$zip_size" "$ROM_PATH" "$rom_size"
printf 'In Codex Cloud, download %s from the file browser or artifacts panel.\n' "$DOWNLOAD_ZIP"
