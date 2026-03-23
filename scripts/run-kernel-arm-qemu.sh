#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
KERNEL_ELF="${ROOT_DIR}/build/kernel-arm/kernel.elf"

if ! command -v qemu-system-aarch64 >/dev/null 2>&1; then
  echo "Missing required tool: qemu-system-aarch64"
  echo "Run: bash scripts/install-deps-ubuntu.sh"
  exit 1
fi

if [[ ! -f "${KERNEL_ELF}" ]]; then
  echo "Kernel ELF not found: ${KERNEL_ELF}"
  echo "Run: bash scripts/build-kernel-arm.sh"
  exit 1
fi

qemu-system-aarch64 \
  -M virt \
  -cpu cortex-a57 \
  -nographic \
  -serial mon:stdio \
  -kernel "${KERNEL_ELF}"
