# VODKA PORT 0.1 — Original GTA VI porting roadmap

Updated: 2026-12-30  
Overall status: **BLOCKED at Gate 0 — original-game rights and source access not established.**

## Gate 0 — rights and materials (current)

- [x] Audit repository for original Rockstar source, game assets and porting SDK.
- [x] Check Rockstar's current official platform listing.
- [x] Record that the existing projects are independent prototypes, not the original game.
- [ ] Obtain written Rockstar/Take-Two authorization for an Android port and distribution.
- [ ] Obtain the licensed original source/build environment, assets and platform dependencies.
- [ ] Confirm scope of licence: derivative builds, Android distribution, updates, testing and asset handling.

**Exit condition:** all required materials are lawfully supplied and their licence scope is documented. Without this, do not start a purported original-engine port.

## Gate 1 — source and engine audit (only after Gate 0)

- Identify the actual engine and exact source revision from supplied official materials.
- Inventory build tools, third-party dependencies, platform-specific modules and middleware.
- Identify systems that depend on PS5/Xbox platform SDKs.
- Establish an approved Android rendering, input, audio, storage and lifecycle architecture.
- Build an untouched reference target first; preserve a reproducible baseline.

Do not assume GTA VI uses Unreal Engine. The UE 5.9 project currently in this repository is not evidence of the original game's engine.

## Gate 2 — minimal Android technical proof

- Compile an authorized minimal target for ARM64.
- Verify Vulkan/device feature support and fallback behavior.
- Validate memory budgets, shader formats, streaming, audio decode and thermal performance.
- Implement Android lifecycle, suspend/resume, storage and controller handling.
- Verify a clean install, launch, save/load and shutdown on physical devices.

**Exit condition:** a repeatable signed test build produced from authorized original-game source.

## Gate 3 — original content and campaign integration

Only use assets and scripts covered by the licence:
- original world and streaming data;
- Jason, Lucia and supporting characters;
- animation and facial systems;
- mission scripts, objectives, checkpoints and save data;
- cinematics, dialogue, sound and music;
- vehicles, physics, NPC and police systems.

Track each system with source provenance and an actual test result. A placeholder or community map is not an original asset.

## Gate 4 — mobile adaptation and optimization

- Touch controls and contextual HUD.
- Android Gamepad API mapping and DualSense compatibility where supported.
- Quality tiers, dynamic resolution, LOD, streaming and memory limits.
- Performance, thermal, battery and stability profiling.
- Device matrix and regression tests.

## Gate 5 — release and distribution

- Rights-holder approval for the Android build and all included content.
- Reproducible release build, signing, crash reporting and QA.
- Store policy, age rating, privacy and support documentation.
- Publish only when the actual APK has been built and tested.

## Current project boundaries

| Component | Current state | Is this original GTA VI? |
|---|---|---|
| Kotlin launcher | Existing Android source | No |
| `intro.mp4` | Bundled local video | No; user-provided project media |
| Godot 4.8 mission prototype | Original blockout adaptation | No |
| UE 5.9 scaffold | Uncompiled C++ prototype | No |
| Leonida vectors | CC BY 4.0 community dataset | No |
| Rockstar source / assets / mission scripts | Not supplied | N/A |

## Working rule

If Gate 0 remains blocked, continue only research, audit, preservation and lawful integration planning. Do not create more placeholder content and label it a GTA VI port. Any independently authored game work must be explicitly called an adaptation, which is a different project from the user's stated goal.
