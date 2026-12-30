# Technical porting research

Updated: 2026-12-30  
Status: **BLOCKED pending licensed source and rights-holder access.**

## Verified platform target

Rockstar Support lists Grand Theft Auto VI for PlayStation 5 and Xbox Series X|S. The Rockstar launch announcement is dated 19 November 2026. No native Android release is listed in the official platform article reviewed.

Sources:
- https://support.rockstargames.com/articles/4QfG4FmZCf5W1gS8jy4UVT/grand-theft-auto-vi-platform-editions-and-versions
- https://www.rockstargames.com/newswire/article/39akk424a9oo53/grand-theft-auto-vi-now-available

## Engine identification

The official public pages reviewed for this project do not identify a publicly available engine source package, Android port SDK, or licensed source release. This research therefore does not assert a specific engine for GTA VI.

In particular:
- The presence of `Unreal/VODKAPort/VODKAPort.uproject` does not mean GTA VI is built on Unreal Engine.
- The UE 5.9 C++ module is independently authored prototype code.
- The Godot 4.8 project is also independent prototype code.
- No source-level compatibility with Rockstar's internal engine has been demonstrated.

## Why an actual port requires more than an APK wrapper

A console game cannot be turned into a native Android game by embedding its retail package in an APK. A lawful native port needs rights-holder-approved source/build access and platform adaptation, including:
- platform abstraction for rendering, input, audio, filesystem, threading and networking/services;
- Android ARM64 compiler/toolchain and approved dependencies;
- graphics API and shader permutation support;
- memory, storage, asset streaming and decompression adaptation;
- Android activity lifecycle, suspend/resume and permission integration;
- controller/touch input and UI adaptation;
- QA, profiling, crash handling and release signing.

The precise work depends on the actual licensed engine architecture, which is not available to inspect in this repository.

## Rights and asset constraints

A retail purchase does not provide source code or permission to redistribute game assets in a separate Android package. No DRM circumvention, decryption bypass, console package extraction, or redistribution of proprietary files is part of this project. Obtain explicit authorization and licensed development materials before porting.

## Feasibility decision

- **Native Android port from current repository:** not feasible; original code/assets/SDK/authorization are absent.
- **Port using private Rockstar/Take-Two developer materials:** technically assessable only if the rights holder grants access; currently unknown.
- **Remote play / cloud streaming:** potentially lets an Android device display a game running on a supported console/cloud service, but it is not a native Android port and does not produce an Android APK containing the game.
- **Independent adaptation:** possible as a separate project, but explicitly not the original game and not the user's requested port.

## Required evidence to reopen the port

1. Written licence/authorization that covers porting and Android distribution.
2. Official source/SDK package and build documentation.
3. Asset and middleware licences.
4. Target-device support requirements from the rights holder.
5. A reproducible, authorized build that can be tested on ARM64 Android hardware.
