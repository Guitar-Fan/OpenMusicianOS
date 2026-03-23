#!/usr/bin/env bash
set -euo pipefail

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
  grub-efi-arm64-bin \
  gnu-efi \
  qemu-efi-aarch64 \
  grub-common \
  xorriso \
  mtools

echo "System dependencies installed (ARM/AArch64 toolchain + VM/ISO tooling)."
