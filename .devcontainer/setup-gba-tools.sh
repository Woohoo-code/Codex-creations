#!/usr/bin/env bash
set -euo pipefail

if ! command -v apt-get >/dev/null 2>&1; then
  echo "This setup script expects an Ubuntu/Debian Codespaces image with apt-get." >&2
  exit 1
fi

SUDO=""
if [[ ${EUID} -ne 0 ]]; then
  SUDO="sudo"
fi

$SUDO apt-get update
$SUDO apt-get install -y --no-install-recommends \
  ca-certificates \
  clang \
  lld \
  llvm \
  python3
