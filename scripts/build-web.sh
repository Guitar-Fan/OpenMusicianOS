#!/usr/bin/env bash
set -euo pipefail

echo "Emscripten OS workflow is disabled for this project."
echo "Use ISO-based VM testing for OS work instead:"
echo "  1) Build kernel"
echo "  2) Build ISO"
echo "  3) Boot ISO in QEMU/VirtualBox/VMware"
exit 1
