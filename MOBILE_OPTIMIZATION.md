# Mobile Optimization and Vodka Continued Android Port

Updated: 2026-12-30.

## Scope distinction

There are two separate workstreams:
1. The existing Godot 4.8 blockout prototype, which already has an Android AAR export path.
2. A genuine Android/ARM64 port of the upstream Vodka Continued compatibility runtime. This second workstream is **not implemented** and is not achieved by optimizing the Godot prototype.

Do not present Godot optimization as a mobile port of Vodka Continued or GTA VI.

## Upstream platform facts

Vodka Continued 1.1.4 publishes Windows x64 and Linux x86_64 packages. Its build instructions name Rust, Visual Studio C++ Build Tools, Windows SDK, DirectX Shader Compiler, Node.js 24 and pnpm 11. The project source is primarily Rust and HLSL. The official project page does not document an Android/ARM64 target or an Android renderer.

Official source and releases:
- https://git.gtahub.st/ClemEsBot1/vodka-continued
- https://git.gtahub.st/ClemEsBot1/vodka-continued/releases

## Vodka Continued Android port — engineering work required

### 1. Source and dependency audit
- Retrieve the official source archive and verify it against the publisher's release/checksum.
- Inventory all crates, native libraries, shader compilers, platform APIs and build scripts.
- Classify each dependency: Android/ARM64-ready, portable with patches, replaceable, or Windows/x86-only.
- Preserve GPL-3.0-or-later notices and all third-party licence obligations.

### 2. CPU and operating-system layer
- Add an Android ARM64 target and NDK toolchain integration.
- Remove or port x86_64/AVX2-specific code; do not emulate AVX2 and assume acceptable phone performance.
- Replace Win32-specific services with Android/Bionic equivalents where required.
- Implement app lifecycle, background/foreground transitions, storage access, threads, timers and crash reporting.

### 3. Graphics
- Audit every HLSL shader and graphics API dependency.
- Implement or port a Vulkan-capable Android renderer and resource model.
- Define shader translation/compilation, pipeline caching, texture formats and synchronization for mobile GPUs.
- Do not assume desktop Direct3D 12, desktop ray tracing, DLSS or NVIDIA-specific features exist on Android phones.

### 4. Mobile runtime and controls
- Map touch controls and Android Gamepad API input.
- Integrate pause/resume, audio focus, controller reconnect and safe save handling.
- Add scalable UI and aspect-ratio handling.
- Preserve existing launcher startup video and Play flow; the launcher must start the Android runtime only after the runtime is genuinely built.

### 5. Performance and validation
- Establish a minimal boot target before attempting full gameplay.
- Add device capability detection and conservative graphics tiers.
- Measure CPU/GPU frame time, peak RAM, shader cache, storage streaming, thermal throttling and battery drain.
- Test multiple ARM64 SoCs and Vulkan drivers; do not claim compatibility from emulator or CI compilation alone.

## Existing Godot prototype — separate track

For the independently authored Godot blockout only:
- LOW: reduced render scale, short shadow distance, fewer effects/NPCs, strict texture budget.
- MEDIUM: balanced render scale, medium shadows/effects and moderate NPC count.
- HIGH: native render scale and higher effect/shadow budgets.

These profiles are proposed, not implemented or benchmarked. Required work includes device capability detection, ASTC/ETC2 validation, visibility culling, LOD, scene chunk streaming and physical-device profiling.

## Acceptance gates

A real Vodka Continued Android port can be called successful only after:
- verified source and dependency audit;
- reproducible ARM64 Android build;
- successful launch of the ported runtime on a physical phone;
- evidence that the authorized game runtime reaches actual gameplay;
- touch/gamepad, save/load, suspend/resume and stability tests;
- measured performance and thermal results.

Until then, the Android runtime status remains **NOT PORTED**.