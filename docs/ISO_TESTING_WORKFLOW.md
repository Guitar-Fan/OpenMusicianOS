# ISO Testing Workflow

This is the canonical OS test loop.

## 1. Build kernel artifacts

```bash
bash scripts/build-kernel-arm.sh
```

## 2. Build ISO image

```bash
bash scripts/build-iso-arm.sh
```

## 3. Boot ISO in a VM

Choose one:

- QEMU
- VirtualBox
- VMware

## QEMU quick run

```bash
bash scripts/run-iso-arm-qemu.sh
```

The script auto-detects common AArch64 UEFI firmware paths.

## Expected first milestone

- VM boots from ISO.
- Serial log shows hello-world boot messages.

## Iteration loop

1. Edit kernel/drivers.
2. Rebuild kernel.
3. Rebuild ISO.
4. Reboot VM.
5. Capture logs and repeat.
