# Android Porting Status — Vodka Continued

Updated: 2026-12-30

## Decision

**No Android port has been produced. The upstream project has no Android/ARM64 target.** The current APK is still the Kotlin VODKA launcher plus the separate Godot prototype; it does not run Vodka Continued or the original GTA VI runtime.

## Upstream release verification

The official Vodka Continued project identifies its release targets as:
- Windows 10/11 x64, with AVX2 CPU support;
- Linux x86_64 (experimental; through Proton/umu or Wine + vkd3d-proton).

The 1.1.4 release provides Windows x64 ZIP and Linux x86_64 TAR.GZ packages. No Android APK, Android NDK target, ARM64 binary, or Android Vulkan backend is listed.

The upstream source build instructions require Rust, Visual Studio Build Tools with the C++ workload, Windows SDK, DirectX Shader Compiler, Node.js 24 and pnpm 11. The source repository is predominantly Rust and HLSL, with some C++ and TypeScript/JavaScript. These are desktop build instructions, not an Android build recipe.

Official project/release:
- https://git.gtahub.st/ClemEsBot1/vodka-continued
- https://git.gtahub.st/ClemEsBot1/vodka-continued/releases

## Platform gap

| Layer | Upstream desktop target | Android requirement | Work remaining |
|---|---|---|---|
| CPU | x86_64 / AVX2 | ARM64 | Port or replace x86-specific code and dependencies |
| OS | Windows; experimental Linux compatibility | Android/Bionic + Android lifecycle | Android platform layer, filesystem, threads, input and lifecycle |
| Graphics | Desktop renderer and PC shader toolchain | Vulkan/OpenGL ES device path | New mobile graphics backend; shader translation/validation |
| Build | Windows SDK, DXC, Visual Studio; Linux x86_64 package | Android NDK/CMake/Gradle | New ARM64 build graph and dependency ports |
| Input | Desktop/gamepad assumptions | Touch + Android Gamepad API | Android input and overlay integration |
| Runtime | Own Xbox Series title files | Same authorized title data plus compatible ARM64 runtime | Core compatibility/runtime port, not a launcher change |
| Performance | Desktop GPU and memory budgets | Phone thermal, RAM and mobile GPU budgets | Streaming, memory residency, thermal and battery engineering |

## Existing Android repository

| Component | Verified state | Is it Vodka Continued Android? |
|---|---|---|
| Kotlin launcher | Existing Android source | No |
| intro.mp4 | Bundled local resource | No |
| Godot 4.8 prototype | Independent blockout; Android AAR export in CI | No |
| UE 5.9 scaffold | Source-only; not compiled/rendered in UE | No |
| Vodka Continued source | Not imported into this repository | No |
| Vodka Continued Android ARM64 runtime | No source port or binary | **Not implemented** |
| Original Rockstar runtime/assets | Not supplied | No |

## Current CI evidence

The Android workflow has previously built and uploaded `vodka-port-debug-apk`. That artifact is the launcher plus embedded Godot prototype. CI success is not evidence of Vodka Continued compatibility or physical-phone gameplay.

## Required engineering sequence

1. Obtain and verify the official upstream source archive and its published checksum. Do not use repacked third-party installers.
2. Audit the source and every dependency for Android/ARM64 support and GPL-3.0-or-later obligations.
3. Create an Android ARM64 cross-build for the non-rendering/core components first; record every unsupported Windows/x86 dependency.
4. Port the platform layer and implement a Vulkan-capable mobile rendering path. A desktop renderer cannot be assumed to work on Android.
5. Integrate Android touch/gamepad input, audio, storage, suspend/resume and permission handling.
6. Build a minimal ARM64 test APK and test on physical devices before integrating into the VODKA launcher.
7. Only after the runtime starts reliably, profile memory, shader compilation, streaming, thermals and battery.

## Security note

The official upstream project warns that `vodkacontinued.com` is a fake site distributing credential-stealing malware. Use only the official GTA Hub or CodeFloe project pages and verify downloads against the publisher's SHA256SUMS.txt. Do not run unknown packages.

## Honest status

This is a source/platform feasibility assessment, not a completed port. No Android runtime binary, successful ARM64 build, GTA VI gameplay, or phone test is claimed.