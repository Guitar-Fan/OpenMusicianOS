# OpenMusicianOS

OpenMusicianOS is a beginner-friendly project scaffold for building:

- a custom OS that boots and can print Hello World
- a C++ music engine that parses your custom notation
- multi-track synthesis and WAV rendering

Target architecture: ARM (AArch64).

Project rule: the OS path is from scratch (kernel, drivers, and low-level components written in this repo).

## Why this repo is structured this way

Building everything directly inside a kernel is slow and hard to debug.

This workspace uses a practical split:

- `engine/` for fast iteration in C++ (native + web)
- `kernel/` for the bootable OS path
- `docs/` for roadmap, architecture, and notation format
- `scripts/` for one-command setup/build flows

## Current project structure

```text
.
├── CMakeLists.txt
├── docs/
├── engine/
│   ├── include/openmusician/
│   ├── src/
│   ├── web/
│   └── examples.song
├── kernel/
├── scripts/
└── README.md
```

## 0) Install dependencies

```bash
bash scripts/install-deps-ubuntu.sh
```

## 1) Build and run native engine prototype

```bash
bash scripts/build-native.sh
./build/native/openmusician_cli engine/examples.song build/native/example.wav
```

This generates `build/native/example.wav` from your custom notation.

## 2) Build ARM kernel

```bash
bash scripts/build-kernel-arm.sh
```

## 3) Build ISO (canonical OS test artifact)

```bash
bash scripts/build-iso-arm.sh
```

## 4) Boot ISO in VM

Your required workflow:

1. Download/create ISO
2. Set up VM (VirtualBox, VMware, or QEMU)
3. Boot the ISO in VM

QEMU helper script:

```bash
bash scripts/run-iso-arm-qemu.sh
```

For direct kernel bring-up debugging (without ISO), use:

```bash
bash scripts/run-kernel-arm-qemu.sh
```

## Minimal requirement checklist (your stated goals)

From-scratch OS minimums:

- [ ] Boots
- [ ] Original project design
- [ ] Prints `Hello World`

Music/GUI goals:

- [x] Custom notation parser starter
- [x] Synth + multi-track mixer starter
- [x] WAV rendering starter
- [x] Full colored GUI (UEFI GOP stage)
- [x] Big custom font Hello World (scaled bitmap font)
- [x] Keyboard input loop (UEFI ConIn)
- [x] Mouse input loop (UEFI Simple Pointer)
- [x] Kernel audio driver/mixer subsystem scaffold
- [ ] Real hardware audio playback driver on ARM virt

## Recommended execution order for beginners

1. Get native audio engine working first.
2. Build bootable ARM kernel hello-world.
3. Produce bootable ISO artifacts for VM testing.
4. Add drivers and low-level components from scratch.

## ARM kernel quick facts

- CPU target: AArch64
- Machine target: QEMU `virt`
- Console output: PL011 UART at `0x09000000`
- Minimal boot milestone: prints Hello World over serial
- GUI stage: UEFI GOP framebuffer renderer with custom font and color palette
- Input stage: keyboard and mouse through UEFI protocols in ISO boot stage

## Key docs

- `docs/BEGINNER_ROADMAP.md`
- `docs/FROM_SCRATCH_SCOPE.md`
- `docs/ISO_TESTING_WORKFLOW.md`
- `docs/DRIVER_STATUS.md`
- `docs/MUSIC_KERNEL_OPTIMIZATION.md`
- `docs/NOTATION_FORMAT.md`
- `docs/LIBRARIES_AND_IDEAS.md`

## Internet references worth studying

- OSDev Bare Bones: https://wiki.osdev.org/Bare_Bones
- QEMU ARM docs: https://www.qemu.org/docs/master/system/target-arm.html
- Faust DSP toolkit: https://github.com/grame-cncm/faust

## Notes

- Network fetch commands are restricted in this execution environment, so references are included directly above.
- Use this as a practical baseline and iterate in small milestones.


