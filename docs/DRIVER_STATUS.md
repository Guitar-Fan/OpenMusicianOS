# Driver Status (ARM)

## Implemented now

- UART (PL011): serial output for kernel logs.
- Timer (generic ARM system counter): frequency + tick read helpers.
- Keyboard: kernel event queue subsystem scaffold.
- Mouse: kernel state subsystem scaffold.
- Audio: kernel software mixer subsystem (PCM sample generation).
- Audio: fixed-point voice mixer with adaptive polyphony and cycle-budget telemetry.
- GUI: ISO boot stage uses UEFI GOP to draw a full-screen GUI.

## GUI features now

- gradient background and panel rendering
- big custom bitmap font rendering
- colored `HELLO WORLD` title
- keyboard event handling (ESC to exit, R/G/B to recolor cursor)
- mouse cursor movement using UEFI pointer protocol

## Audio note

ARM `virt` in this setup does not expose a standard UEFI audio output protocol.
The project now has an audio mixer subsystem from scratch, but hardware sink
integration (for real playback) needs a dedicated device driver phase
(e.g., virtio-snd ring/queue implementation in kernel mode).

## Music optimization status

- no floating point in kernel audio path
- static voice pool (no dynamic allocations)
- quietest-voice replacement policy
- adaptive voice limit based on cycle budget
- step sequencer driving notes in fixed-size blocks
