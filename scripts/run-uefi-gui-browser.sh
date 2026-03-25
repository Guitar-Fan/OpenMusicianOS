#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
NOVNC_DIR="/usr/share/novnc"
VNC_PORT="5901"
WEB_PORT="6080"
RUNTIME_DIR="${ROOT_DIR}/build/runtime"
UEFI_DIR="${ROOT_DIR}/build/uefi-disk"
ESP_IMG="${UEFI_DIR}/esp.img"
QEMU_LOG="${RUNTIME_DIR}/qemu-uefi-gui.log"
QEMU_PID_FILE="${RUNTIME_DIR}/qemu.pid"
WS_PID_FILE="${RUNTIME_DIR}/websockify.pid"

mkdir -p "${RUNTIME_DIR}" "${UEFI_DIR}"

for cmd in qemu-system-aarch64 websockify mformat mmd mcopy dd; do
  if ! command -v "${cmd}" >/dev/null 2>&1; then
    echo "Missing required tool: ${cmd}"
    echo "Run: bash scripts/install-deps-ubuntu.sh"
    exit 1
  fi
done

if [[ ! -d "${NOVNC_DIR}" ]]; then
  echo "Missing noVNC static files at ${NOVNC_DIR}"
  echo "Run: sudo apt install -y novnc"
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

# Build BOOTAA64.EFI artifact using current project UEFI source.
bash "${ROOT_DIR}/scripts/build-iso-arm.sh"

if [[ ! -f "${ROOT_DIR}/build/iso-arm/BOOTAA64.EFI" ]]; then
  echo "Missing generated EFI app: build/iso-arm/BOOTAA64.EFI"
  exit 1
fi

# Create a FAT EFI system partition image and copy boot app.
dd if=/dev/zero of="${ESP_IMG}" bs=1M count=64 status=none
mformat -i "${ESP_IMG}" -F ::
mmd -i "${ESP_IMG}" ::/EFI
mmd -i "${ESP_IMG}" ::/EFI/BOOT
mcopy -i "${ESP_IMG}" "${ROOT_DIR}/build/iso-arm/BOOTAA64.EFI" ::/EFI/BOOT/BOOTAA64.EFI

if [[ -f "${QEMU_PID_FILE}" ]] && kill -0 "$(cat "${QEMU_PID_FILE}")" 2>/dev/null; then
  echo "QEMU already running with PID $(cat "${QEMU_PID_FILE}")"
else
  qemu-system-aarch64 \
    -M virt \
    -cpu cortex-a57 \
    -m 1024 \
    -boot order=c,menu=on \
    -display vnc=:1 \
    -serial mon:stdio \
    -device virtio-gpu-pci \
    -device qemu-xhci \
    -device usb-kbd \
    -device usb-mouse \
    -bios "${FIRMWARE}" \
    -drive if=none,file="${ESP_IMG}",format=raw,id=esp \
    -device virtio-blk-pci,drive=esp >"${QEMU_LOG}" 2>&1 &
  echo $! >"${QEMU_PID_FILE}"
fi

if [[ -f "${WS_PID_FILE}" ]] && kill -0 "$(cat "${WS_PID_FILE}")" 2>/dev/null; then
  echo "websockify already running with PID $(cat "${WS_PID_FILE}")"
else
  websockify --web "${NOVNC_DIR}" "${WEB_PORT}" "127.0.0.1:${VNC_PORT}" >/dev/null 2>&1 &
  echo $! >"${WS_PID_FILE}"
fi

echo "UEFI GUI session is available via noVNC on port ${WEB_PORT}."
echo "Open http://localhost:${WEB_PORT}/vnc_lite.html?autoconnect=1&path=websockify"
echo "QEMU log file: ${QEMU_LOG}"
