# From-Scratch Scope

This project follows a from-scratch OS approach.

## What must be written by this project

- kernel entry, memory layout, and execution flow
- low-level hardware access code
- core drivers (serial first, then timer, keyboard, storage)
- interrupt and exception handling
- scheduling and memory management primitives

## What is explicitly not the OS workflow

- running or simulating the OS in Emscripten/WebAssembly
- browser-based OS runtime testing

## Allowed external tools

Using external tools for boot and testing is fine:

- cross-compilers
- ISO creation tooling
- VM/hypervisor software (QEMU, VirtualBox, VMware)

These tools are part of the build/test pipeline, not the OS implementation itself.
