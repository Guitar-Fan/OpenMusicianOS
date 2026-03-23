#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build/iso-arm"
ISO_ROOT="${BUILD_DIR}/iso_root"
EFI_IMG="${ISO_ROOT}/EFI/BOOT/efiboot.img"
OUT_ISO="${ROOT_DIR}/build/openmusician-arm.iso"

CC="${CC:-aarch64-linux-gnu-gcc}"
LD="${LD:-aarch64-linux-gnu-ld}"
OBJCOPY="${OBJCOPY:-aarch64-linux-gnu-objcopy}"

for cmd in "${CC}" "${LD}" "${OBJCOPY}" xorriso mformat mmd mcopy dd; do
	if ! command -v "${cmd}" >/dev/null 2>&1; then
		echo "Missing required tool: ${cmd}"
		echo "Run: bash scripts/install-deps-ubuntu.sh"
		exit 1
	fi
done

if [[ ! -f /usr/include/efi/efi.h ]]; then
	echo "Missing gnu-efi headers. Install package: gnu-efi"
	exit 1
fi

mkdir -p "${BUILD_DIR}" "${ISO_ROOT}/EFI/BOOT"

CRT0="/usr/lib/crt0-efi-aarch64.o"
LDS="/usr/lib/elf_aarch64_efi.lds"
if [[ ! -f "${CRT0}" || ! -f "${LDS}" ]]; then
	echo "Missing GNU-EFI ARM64 objects."
	echo "Expected: ${CRT0} and ${LDS}"
	echo "Install package: gnu-efi"
	exit 1
fi

"${CC}" \
	-I/usr/include/efi \
	-I/usr/include/efi/aarch64 \
	-fpic \
	-ffreestanding \
	-fshort-wchar \
	-Wall -Wextra -O2 \
	-c "${ROOT_DIR}/kernel/src/efi_main.c" \
	-o "${BUILD_DIR}/efi_main.o"

"${LD}" \
	-nostdlib \
	-znocombreloc \
	-T "${LDS}" \
	"${CRT0}" \
	"${BUILD_DIR}/efi_main.o" \
	-o "${BUILD_DIR}/bootaa64.so" \
	-lgnuefi -lefi

"${OBJCOPY}" \
	-j .text -j .sdata -j .data -j .dynamic -j .dynsym \
	-j .rel -j .rela -j .reloc \
	--target=efi-app-aarch64 \
	"${BUILD_DIR}/bootaa64.so" \
	"${BUILD_DIR}/BOOTAA64.EFI"

dd if=/dev/zero of="${EFI_IMG}" bs=1M count=16 status=none
mformat -i "${EFI_IMG}" -F ::
mmd -i "${EFI_IMG}" ::/EFI
mmd -i "${EFI_IMG}" ::/EFI/BOOT
mcopy -i "${EFI_IMG}" "${BUILD_DIR}/BOOTAA64.EFI" ::/EFI/BOOT/BOOTAA64.EFI

xorriso -as mkisofs \
	-R -J \
	-e EFI/BOOT/efiboot.img \
	-no-emul-boot \
	-o "${OUT_ISO}" \
	"${ISO_ROOT}" >/dev/null

echo "Built ISO: ${OUT_ISO}"
