# Build status

Updated: 2026-12-30

## Existing Android/Godot pipeline
- Workflow: `.github/workflows/android.yml`.
- Exports Godot 4.8 as Android AAR, then embeds it into the Kotlin launcher APK.
- CI checks the committed MP4 at `app/src/main/res/raw/intro.mp4`.
- This workflow does not build Unreal Engine.

## Unreal Engine project
- Source project: `Unreal/VODKAPort/VODKAPort.uproject`.
- Target: Unreal Engine 5.9, Android ARM64.
- Source-only structural check: `.github/workflows/unreal-source-check.yml`.
- UnrealBuildTool compilation: NOT RUN.
- Intro and Prologue cinematic source, autosave/Continue and touch/gamepad interaction source added; structural validator checks launch/menu, cutscene and interaction wiring. C++ compile still NOT RUN.
- Save/load subsystem and sprint/crouch/aim code are source-only and uncompiled.
- GitHub source-layout workflow: failed once because the validator searched for a literal backslash-n sequence instead of a newline; the validator was corrected to use a whitespace-aware regular expression. The corrected Unreal source scaffold run passed on commit d4e728839068eccfeed46f526b00d55df424c3c4. This remains structural validation only, not a C++ compile.
- Shader cooking: NOT RUN.
- Unreal Android APK: NOT BUILT.
- Android device test: NOT RUN.

## UE 5.9 Android toolchain reference
Epic UE 5.9 release notes list Android SDK 36 recommended, minimum compile SDK 34, NDK r27c, Build Tools 36.0.0, CMake 3.22.1 and OpenJDK 21.0.3. Confirm the exact values with UE 5.9 Turnkey before packaging. Project config currently sets ARM64 and target API 35; this must be validated against the installed engine and target store requirements.

## Next verification
1. Open/generate project files with UE 5.9.
2. Build Development Editor target.
3. Fix all UHT/compiler errors.
4. Configure Android SDK/NDK with Turnkey.
5. Package ARM64 Development APK.
6. Install and test on a real Android device.

- Leonida vector dataset imported: 762 coastline polygons, 6,337 roads across all classes, 304 railways, 3,496 shallow-water polygons and 10 district labels; source data and attribution are under Unreal/VODKAPort/Content/LeonidaData.
- Runtime ProceduralMeshComponent generator now creates land, roads, railways and shallow-water mesh layers. Source validation checks vector data and map wiring; this is NOT an Unreal compile or rendered-world test.
- Android non-UFS staging path for Content/LeonidaData configured in DefaultEngine.ini; packaging behaviour NOT VERIFIED.


## Latest Android CI observation — 2026-12-30
- Workflow run 52722113812 exported the Godot 4.8 Android AAR successfully.
- The combined Gradle testDebugUnitTest assembleDebug step was still in progress at the last poll; no final APK artifact or successful build conclusion was available at that time.
- This run targets commit 13bd7b8676b470435f5cd4fe991d7296dffc2652, not the latest documentation-only audit commits.
- No physical Android device test has been performed.
