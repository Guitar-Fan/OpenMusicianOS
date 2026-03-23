# Beginner Roadmap

This project is best done in 3 parallel tracks instead of trying to build everything in the kernel immediately.

## Track 1: Bootable OS Milestones

1. Boot on AArch64 QEMU `virt` and print Hello World over UART.
2. Add keyboard input.
3. Add timer interrupt for stable audio timing.
4. Add memory allocator and simple process/task scheduler.
5. Add basic GUI frame buffer drawing.

## Track 2: Audio Engine Milestones

1. Parse your custom notation format.
2. Convert notation to a note event timeline.
3. Synthesize note events into PCM buffers.
4. Mix multiple tracks and export WAV.
5. Add instrument plugins (FM, subtractive, sample-based).

## Track 3: Web + GUI Milestones

1. Compile engine to WebAssembly with Emscripten.
2. Build browser UI for notation editing and playback controls.
3. Use WebAudio output for fast feedback loops.
4. Reuse the same notation parser and synth core as native builds.

## Why this works

You can iterate quickly in user space and browser first, then port stable modules to the OS side where debugging is slower.
