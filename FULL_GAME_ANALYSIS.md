# VODKA PORT 0.1 — Vodka Continued / Android Port Feasibility

Audit date: 2026-12-30. Upstream target reviewed: Vodka Continued 1.1.4 stable.

## Executive conclusion

Vodka Continued is a desktop compatibility project for running a user-supplied Xbox Series game installation on Windows x64 and, experimentally, Linux x86_64. It is not itself the complete GTA VI game package. The 1.1.4 release provides Windows x64 and Linux x86_64 archives; no Android APK, Android NDK target, ARM64 release or Android renderer is documented.

The current Android repository contains a Kotlin launcher and a separate Godot 4.8 blockout prototype. It does not contain the upstream Vodka Continued runtime or original Rockstar runtime/assets.

## Upstream source and platform evidence

The official project page states:
- Windows 10/11 64-bit with AVX2;
- experimental Linux x86_64 workflow using Proton/umu or Wine + vkd3d-proton;
- a user-supplied copy of the Xbox Series title; no game files included;
- source build requirements: Rust, Visual Studio Build Tools with C++ workload, Windows SDK, DirectX Shader Compiler, Node.js 24 and pnpm 11;
- source composition shown by the repository: primarily Rust and HLSL, with C++ and TypeScript/JavaScript components;
- GPL-3.0-or-later project licence.

The official 1.1.4 release provides `vodka-continued-win64.zip`, `vodka-continued-linux-x86_64.tar.gz`, checksums and source archives. It documents desktop renderers and desktop GPU testing, not Android support.

Official pages:
- https://git.gtahub.st/ClemEsBot1/vodka-continued
- https://git.gtahub.st/ClemEsBot1/vodka-continued/releases

## Android platform gap

An Android ARM64 port is a major platform port, not a repackaging task:
- CPU: desktop x86_64/AVX2 code must be ported or replaced for ARM64.
- OS: Windows APIs and desktop Linux assumptions must be replaced with Android/Bionic lifecycle, storage, threading and input.
- Graphics: the desktop renderer/shader stack needs a mobile Vulkan-capable implementation and compatible shader/pipeline handling.
- Build: Windows SDK, Visual Studio and DXC-based build assumptions need an Android NDK/CMake/Gradle cross-build path.
- Runtime: Android touch/gamepad, audio focus, suspend/resume and mobile storage must be integrated.
- Performance: phone memory, bandwidth, GPU feature set and thermal envelope are materially different from a desktop RTX GPU.

The release's own PC testing uses a Ryzen 9 7900X3D, 32 GB RAM and RTX 4070 SUPER. Those results cannot be translated into phone performance estimates.

## Archive retrieval status

The upstream release page was reviewed and lists the official archives and SHA256SUMS.txt. A direct source/binary archive retrieval attempt from this execution environment failed. The Windows ZIP has not been downloaded, hashed, extracted or inventoried here. No archive contents are invented or claimed inspected.

## Existing Android project

- Kotlin/Jetpack Compose launcher.
- Bundled local startup video `app/src/main/res/raw/intro.mp4`.
- Godot 4.8 blockout prototype exported to Android AAR in CI.
- Separate Unreal Engine 5.9 source scaffold; not verified as the upstream game's engine and not compiled/rendered in UE.
- Community vector map data is not the original GTA VI world.

The previously built `vodka-port-debug-apk` is the launcher plus embedded Godot prototype. It is not Vodka Continued Android and not original GTA VI.

## Porting decision and next gate

Do not copy the Windows EXE/DLL or Linux x86_64 files into the APK. First retrieve and checksum the official source archive, audit all dependencies and determine which core components can cross-compile for Android ARM64. Then port the platform and graphics layers, build a minimal ARM64 target and test on physical phones.

The project licence is GPL-3.0-or-later for the upstream source, but this does not grant rights to redistribute Rockstar game files. Keep game-data licensing and runtime-code licensing separate.

## Security warning

The official upstream project warns that `vodkacontinued.com` is fake and distributes credential-stealing malware. Download only from the official GTA Hub or CodeFloe project pages and verify each release with its published checksum.

## Honest status

This document records a source/platform feasibility review. It does not claim that Vodka Continued has been ported, compiled for Android, launched on a phone or made to run GTA VI gameplay.