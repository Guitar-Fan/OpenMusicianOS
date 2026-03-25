#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ISO_PATH="${ROOT_DIR}/build/openmusician-arm.iso"

if [[ ! -f "${ISO_PATH}" ]]; then
  echo "Missing ISO: ${ISO_PATH}"
  echo "Run: bash scripts/build-iso-arm.sh"
  exit 1
fi

if ! command -v qemu-system-aarch64 >/dev/null 2>&1; then
  echo "Missing required tool: qemu-system-aarch64"
  echo "Run: bash scripts/install-deps-ubuntu.sh"
  exit 1
fi

FIRMWARE=""
for candidate in \
  /usr/share/AAVMF/AAVMF_CODE.fd \
  /usr/share/AAVMF/AAVMF_CODE.ms.fd \
  /usr/share/qemu-efi-aarch64/QEMU_EFI.fd; do
  if [[ -f "${candidate}" ]]; then
    FIRMWARE="${candidate}"
    break
  fi
done

if [[ -z "${FIRMWARE}" ]]; then
  echo "Could not find AArch64 UEFI firmware file."
  echo "Install package: qemu-efi-aarch64"
  exit 1
fi

qemu-system-aarch64 \
  -M virt \
  -cpu cortex-a57 \
  -m 1024 \
  -boot order=d,menu=on \
  -serial stdio \
  -display gtk,gl=off \
  -device virtio-gpu-pci \
  -device qemu-xhci \
  -device usb-kbd \
  -device usb-mouse \
  -device virtio-sound-pci \
  -bios "${FIRMWARE}" \
  -cdrom "${ISO_PATH}"
