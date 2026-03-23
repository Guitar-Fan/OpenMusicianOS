# Music Kernel Optimization Notes

This kernel path is designed to show low-level resource thinking, not just feature checkboxes.

## Core optimization ideas implemented

- Fixed-point synthesis: no floating point in the kernel audio mixer.
- Static memory only: voice state and sequencer pattern use fixed arrays.
- Voice stealing policy: if all voices are busy, replace the quietest voice.
- Adaptive polyphony: dynamically lowers or raises voice limit based on measured cycle cost.
- Chunked rendering: sequencer renders contiguous chunks to reduce per-sample control overhead.

## Why this matters

In a hobby OS, CPU and memory budgets are tight and debuggability is limited.
These choices reduce jitter risk and keep timing predictable.

## Current runtime telemetry

Kernel UART logs periodically print:

- current sequencer step
- active voice count
- current dynamic voice limit
- cycles consumed by last mixed block

This gives immediate feedback for tuning synthesis quality versus CPU budget.
