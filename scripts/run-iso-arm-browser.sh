#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ISO_PATH="${ROOT_DIR}/build/openmusician-arm.iso"
NOVNC_DIR="/usr/share/novnc"
VNC_PORT="5901"
WEB_PORT="6080"
RUNTIME_DIR="${ROOT_DIR}/build/runtime"
QEMU_LOG="${RUNTIME_DIR}/qemu-iso.log"
QEMU_PID_FILE="${RUNTIME_DIR}/qemu.pid"
WS_PID_FILE="${RUNTIME_DIR}/websockify.pid"

mkdir -p "${RUNTIME_DIR}"

for cmd in qemu-system-aarch64 websockify; do
  if ! command -v "${cmd}" >/dev/null 2>&1; then
    echo "Missing required tool: ${cmd}"
    echo "Run: bash scripts/install-deps-ubuntu.sh"
    exit 1
  fi
done

if [[ ! -f "${ISO_PATH}" ]]; then
  echo "Missing ISO: ${ISO_PATH}"
  echo "Run: bash scripts/build-iso-arm.sh"
  exit 1
fi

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

if [[ -f "${QEMU_PID_FILE}" ]] && kill -0 "$(cat "${QEMU_PID_FILE}")" 2>/dev/null; then
  echo "QEMU already running with PID $(cat "${QEMU_PID_FILE}")"
else
  qemu-system-aarch64 \
    -M virt \
    -cpu cortex-a57 \
    -m 1024 \
    -boot order=d,menu=on \
    -display vnc=:1 \
    -serial mon:stdio \
    -device virtio-gpu-pci \
    -device qemu-xhci \
    -device usb-kbd \
    -device usb-mouse \
    -device virtio-sound-pci \
    -bios "${FIRMWARE}" \
    -cdrom "${ISO_PATH}" >"${QEMU_LOG}" 2>&1 &
  echo $! >"${QEMU_PID_FILE}"
fi

if [[ -f "${WS_PID_FILE}" ]] && kill -0 "$(cat "${WS_PID_FILE}")" 2>/dev/null; then
  echo "websockify already running with PID $(cat "${WS_PID_FILE}")"
else
  websockify --web "${NOVNC_DIR}" "${WEB_PORT}" "127.0.0.1:${VNC_PORT}" >/dev/null 2>&1 &
  echo $! >"${WS_PID_FILE}"
fi

echo "QEMU UEFI ISO GUI is available via noVNC on port ${WEB_PORT}."
echo "Open http://localhost:${WEB_PORT}/vnc_lite.html?autoconnect=1&path=websockify"
echo "QEMU log file: ${QEMU_LOG}"
