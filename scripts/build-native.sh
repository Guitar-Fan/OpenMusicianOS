#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build/native"

GENERATOR="Unix Makefiles"
if command -v ninja >/dev/null 2>&1; then
	GENERATOR="Ninja"
fi

if [[ -f "${BUILD_DIR}/CMakeCache.txt" ]]; then
	if ! grep -q "CMAKE_GENERATOR:INTERNAL=${GENERATOR}" "${BUILD_DIR}/CMakeCache.txt"; then
		rm -rf "${BUILD_DIR}"
	fi
fi

cmake -S "${ROOT_DIR}" -B "${BUILD_DIR}" -G "${GENERATOR}"
cmake --build "${BUILD_DIR}" -j

echo "Native build complete. Binary: ${BUILD_DIR}/openmusician_cli"
