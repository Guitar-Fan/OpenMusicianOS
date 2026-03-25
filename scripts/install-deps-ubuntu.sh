#!/usr/bin/env bash
set -euo pipefail

optional_pkg_args=()
if apt-cache show grub-efi-arm64-bin >/dev/null 2>&1; then
  optional_pkg_args+=(grub-efi-arm64-bin)
fi

sudo apt update
sudo apt install -y \
  build-essential \
  cmake \
  ninja-build \
  git \
  qemu-system-arm \
  gcc-aarch64-linux-gnu \
  g++-aarch64-linux-gnu \
  binutils-aarch64-linux-gnu \
  gnu-efi \
  qemu-efi-aarch64 \
  grub-common \
  xorriso \
  mtools \
  novnc \
  websockify \
  "${optional_pkg_args[@]}"

echo "System dependencies installed (ARM/AArch64 toolchain + VM/ISO tooling)."
