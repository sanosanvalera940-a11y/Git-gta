# Android compatibility assessment

Updated: 2026-12-30  
Status: **No official native Android release verified.**

## Official availability

Rockstar Support's current platform article lists PlayStation 5 and Xbox Series X|S. Android is not listed. Rockstar's launch announcement confirms the console launch on 19 November 2026.

Sources:
- https://support.rockstargames.com/articles/4QfG4FmZCf5W1gS8jy4UVT/grand-theft-auto-vi-platform-editions-and-versions
- https://www.rockstargames.com/newswire/article/39akk424a9oo53/grand-theft-auto-vi-now-available

## Native port requirements

A real Android build would require authorized source/build access and validation of:
- ARM64 ABI and native dependencies;
- Android SDK/NDK/JDK versions supported by the actual engine;
- Vulkan/OpenGL ES feature requirements and shader pipeline;
- CPU/GPU performance, RAM and thermal budgets;
- asset installation, compression, streaming and storage;
- audio decode, video playback and audio focus;
- Activity lifecycle, suspend/resume and permissions;
- touch controls, Android Gamepad API and controller hot-plug;
- save data, crash handling, analytics/privacy and release signing.

No valid device requirements or performance targets can be inferred from the current prototype's settings. The actual original engine and its Android support are unknown.

## Existing Android app audit

- Kotlin/Jetpack Compose launcher exists.
- The local intro file exists at `app/src/main/res/raw/intro.mp4`.
- The Android workflow exports Godot 4.8 to an AAR and embeds it into the launcher APK.
- This pipeline builds the existing independent Godot adaptation, not the original GTA VI.
- The UE 5.9 source project is not connected to the Android APK pipeline and has not been compiled or packaged.

## Remote play distinction

Console remote play or cloud streaming, where supported by the relevant service and account, can display a game that runs elsewhere. It does not execute the original game natively on Android and does not create an Android port APK.

## Decision

Do not advertise this project as Android-compatible original GTA VI. Reassess only after the rights holder provides an authorized Android SDK/source route and the resulting build is tested on physical ARM64 devices.
