#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build/kernel-arm"
KERNEL_DIR="${ROOT_DIR}/kernel"

CC="${CC:-aarch64-linux-gnu-gcc}"
CXX="${CXX:-aarch64-linux-gnu-g++}"
LD="${LD:-aarch64-linux-gnu-ld}"

for cmd in "${CC}" "${CXX}" "${LD}"; do
  if ! command -v "${cmd}" >/dev/null 2>&1; then
    echo "Missing required tool: ${cmd}"
    echo "Run: bash scripts/install-deps-ubuntu.sh"
    exit 1
  fi
done

mkdir -p "${BUILD_DIR}"

COMMON_FLAGS=(
  -ffreestanding
  -fno-exceptions
  -fno-rtti
  -fno-stack-protector
  -nostdlib
  -nostartfiles
  -Wall
  -Wextra
  -O2
)

"${CC}" "${COMMON_FLAGS[@]}" -c "${KERNEL_DIR}/src/boot.S" -o "${BUILD_DIR}/boot.o"
"${CXX}" "${COMMON_FLAGS[@]}" -std=c++20 -c "${KERNEL_DIR}/src/main.cpp" -o "${BUILD_DIR}/main.o"
"${CXX}" "${COMMON_FLAGS[@]}" -std=c++20 -c "${KERNEL_DIR}/src/uart.cpp" -o "${BUILD_DIR}/uart.o"
"${CXX}" "${COMMON_FLAGS[@]}" -std=c++20 -I"${KERNEL_DIR}/src" -c "${KERNEL_DIR}/src/drivers/timer.cpp" -o "${BUILD_DIR}/timer.o"
"${CXX}" "${COMMON_FLAGS[@]}" -std=c++20 -I"${KERNEL_DIR}/src" -c "${KERNEL_DIR}/src/drivers/keyboard.cpp" -o "${BUILD_DIR}/keyboard.o"
"${CXX}" "${COMMON_FLAGS[@]}" -std=c++20 -I"${KERNEL_DIR}/src" -c "${KERNEL_DIR}/src/drivers/mouse.cpp" -o "${BUILD_DIR}/mouse.o"
"${CXX}" "${COMMON_FLAGS[@]}" -std=c++20 -I"${KERNEL_DIR}/src" -c "${KERNEL_DIR}/src/drivers/audio.cpp" -o "${BUILD_DIR}/audio.o"
"${CXX}" "${COMMON_FLAGS[@]}" -std=c++20 -I"${KERNEL_DIR}/src" -c "${KERNEL_DIR}/src/music/sequencer.cpp" -o "${BUILD_DIR}/sequencer.o"

"${LD}" -T "${KERNEL_DIR}/linker.ld" -o "${BUILD_DIR}/kernel.elf" \
  "${BUILD_DIR}/boot.o" "${BUILD_DIR}/main.o" "${BUILD_DIR}/uart.o" \
  "${BUILD_DIR}/timer.o" "${BUILD_DIR}/keyboard.o" "${BUILD_DIR}/mouse.o" "${BUILD_DIR}/audio.o" "${BUILD_DIR}/sequencer.o"

echo "Built ${BUILD_DIR}/kernel.elf"
