#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
KERNEL_ELF="${ROOT_DIR}/build/kernel-arm/kernel.elf"
NOVNC_DIR="/usr/share/novnc"
VNC_PORT="5901"
WEB_PORT="6080"
RUNTIME_DIR="${ROOT_DIR}/build/runtime"
QEMU_LOG="${RUNTIME_DIR}/qemu.log"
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

if [[ ! -d "${NOVNC_DIR}" ]]; then
  echo "Missing noVNC static files at ${NOVNC_DIR}"
  echo "Run: sudo apt install -y novnc"
  exit 1
fi

if [[ ! -f "${KERNEL_ELF}" ]]; then
  echo "Kernel ELF not found: ${KERNEL_ELF}"
  echo "Run: bash scripts/build-kernel-arm.sh"
  exit 1
fi

if [[ -f "${QEMU_PID_FILE}" ]] && kill -0 "$(cat "${QEMU_PID_FILE}")" 2>/dev/null; then
  echo "QEMU already running with PID $(cat "${QEMU_PID_FILE}")"
else
  qemu-system-aarch64 \
    -M virt \
    -cpu cortex-a57 \
    -m 1024 \
    -display vnc=:1 \
    -serial mon:stdio \
    -kernel "${KERNEL_ELF}" >"${QEMU_LOG}" 2>&1 &
  echo $! >"${QEMU_PID_FILE}"
fi

if [[ -f "${WS_PID_FILE}" ]] && kill -0 "$(cat "${WS_PID_FILE}")" 2>/dev/null; then
  echo "websockify already running with PID $(cat "${WS_PID_FILE}")"
else
  websockify --web "${NOVNC_DIR}" "${WEB_PORT}" "127.0.0.1:${VNC_PORT}" >/dev/null 2>&1 &
  echo $! >"${WS_PID_FILE}"
fi

echo "QEMU GUI is available via noVNC on port ${WEB_PORT}."
echo "Open http://localhost:${WEB_PORT}/vnc.html in the forwarded browser tab."
echo "Kernel log file: ${QEMU_LOG}"
