#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
KERNEL_DIR="${ROOT_DIR}/kernel"

if [[ ! -f "${KERNEL_DIR}/src/main.cpp" ]]; then
  echo "ARM kernel starter files are missing in kernel/."
  echo "Restore repository files, then run this script again."
  exit 1
fi

echo "ARM kernel starter is already present in kernel/."
echo "Next steps:"
echo "  bash scripts/build-kernel-arm.sh"
echo "  bash scripts/run-kernel-arm-qemu.sh"
