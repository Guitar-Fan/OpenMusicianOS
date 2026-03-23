# Libraries and Cool Ideas

These are practical choices for your goals.

## Boot and Kernel

- ARM-first recommendation: target AArch64 on QEMU `virt` first, then real hardware later.
- Use cross toolchain `aarch64-linux-gnu-*` for early kernel milestones.
- OSDev wiki guides: reliable low-level references for interrupts, paging, and hardware setup.

## Audio Synthesis

- Faust: DSP language that can generate C++ code. Great for cool synth modules fast.
- JUCE DSP module: useful if you later build advanced host-side tools.
- FluidSynth: useful when you want realistic SoundFont playback quickly.

## Notation and MIDI

- Midifile (Craigsapp): light C++ MIDI reading/writing.
- mxml / custom parser approach: practical for your own notation language.

## Web Version

- Emscripten + WebAudio: compile C++ engine to wasm and call from JS.
- Dear ImGui + Emscripten (optional): fast path for GUI prototypes on web.

## Architecture recommendation

Keep one shared C++ core library for:
- notation parsing
- scheduling note events
- synthesis and mixing

Then expose it to:
- native CLI tool
- browser build via Emscripten
- future OS userland app
