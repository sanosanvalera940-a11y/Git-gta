# Android build status

Updated: 2026-12-30

## Existing launcher
- Kotlin Android launcher remains in the repository.
- Local MP4 exists at `app/src/main/res/raw/intro.mp4`.
- Existing Godot AAR/launcher CI is separate from Unreal and is not evidence of a UE APK.

## Unreal target
- UE 5.9 project descriptor targets Android ARM64.
- Vulkan enabled; mobile renderer configured with Mobile Forward baseline.
- Content/LeonidaData is configured for non-UFS staging.
- ProceduralMeshComponent and Json modules are referenced.

## Not completed
- UE Android SDK/NDK/JDK Turnkey validation.
- UnrealBuildTool compilation and shader cooking.
- Android package generation.
- APK installation or device testing.
- FPS, thermal, memory, GPU and CPU profiling.

## Toolchain reference
Validate with the exact UE 5.9 installation before packaging. Current target settings in the project are provisional until Turnkey and a physical-device build are run.
