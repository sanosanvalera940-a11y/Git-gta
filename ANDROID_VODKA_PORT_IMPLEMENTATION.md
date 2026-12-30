# VODKA PORT 0.1 — Android native port work

## Implemented in this commit

- Adds an Android NDK/CMake shared library.
- Adds a Kotlin JNI boundary that reports the native ABI and probes Vulkan instance creation and physical-device enumeration.
- Exposes a structured Probe result for launcher preflight and diagnostics.
- Keeps runtime state explicitly set to not_ported. This is infrastructure, not a playable port.

## Upstream findings (Vodka Continued 1.1.4)

The upstream repository is a Rust workspace with crates/* and apps/*. Its workspace includes Windows API dependencies (windows, windows-sys and windows-core). Its optional Native runtime documentation describes an x86-64 Windows program using Hustler Windows services, input/audio and a direct D3D12 renderer. That path lists Windows 10 22H2+, Shader Model 6.6, binding tier 3, tiled resources tier 2, mesh shaders, enhanced barriers and DXR 1.1 as requirements.

The Windows runtime cannot be made into an Android runtime by changing the Gradle ABI or repackaging its release. Android needs a distinct platform backend and graphics implementation. This bridge is the initial Android boundary for device and graphics capability detection; it does not translate D3D12 to Vulkan and does not execute the x86-64 title.

## Required engineering work before a playable Android build

1. Obtain and verify the complete upstream source at a pinned commit; preserve GPL-3.0-or-later notices and third-party licenses.
2. Produce a crate-by-crate target/dependency matrix for aarch64-linux-android; isolate Windows-only modules behind platform features and replace OS services.
3. Port memory, file mapping, threading, input, audio, window/surface and lifecycle services to Android.
4. Implement a Vulkan renderer compatible with Android drivers, including shader translation/compilation, resource binding, synchronization, barriers, formats and presentation.
5. Establish a legally usable ARM64 execution strategy where applicable. Do not bypass platform protections or distribute game files.
6. Add touch/gamepad mapping, thermal and memory budgets, background/resume handling, shader cache management and device-specific validation.
7. Build and test on real ARM64 Android devices. A successful APK build alone does not prove game compatibility.

## Current status

- Android JNI/Vulkan capability bridge: implemented in this repository.
- Android ARM64 Rust runtime: not implemented.
- Vulkan game renderer: not implemented.
- Original game execution: not implemented or verified.
- Playable Android APK: not available yet.
