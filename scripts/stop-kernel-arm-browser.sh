#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
RUNTIME_DIR="${ROOT_DIR}/build/runtime"

for name in qemu websockify; do
  pid_file="${RUNTIME_DIR}/${name}.pid"
  if [[ -f "${pid_file}" ]]; then
    pid="$(cat "${pid_file}")"
    if kill -0 "${pid}" 2>/dev/null; then
      kill "${pid}" || true
      echo "Stopped ${name} (PID ${pid})"
    fi
    rm -f "${pid_file}"
  fi
done

echo "Browser GUI session stopped."
