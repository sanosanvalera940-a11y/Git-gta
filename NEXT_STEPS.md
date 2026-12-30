# Next Steps — VODKA PORT 0.1

Updated: 2026-12-30.

## Vodka Continued Android port

The official upstream 1.1.4 release is Windows x64 and Linux x86_64. The published build requirements are desktop-oriented (Rust, Visual Studio C++ Build Tools, Windows SDK, DirectX Shader Compiler, Node.js 24 and pnpm 11). No Android/ARM64 target or Android renderer is documented.

1. Retrieve the source archive from the official GTA Hub or CodeFloe project only.
2. Verify its published SHA256 checksum before extraction.
3. Audit source, build scripts, Rust crates, native libraries, shader code and all licences.
4. Produce a dependency compatibility matrix for Android ARM64.
5. Create an NDK cross-build for portable core components; record exact first failing Windows/x86-only dependency.
6. Port the platform and graphics layers to Android/Vulkan; do not treat an x86 Windows executable as an Android binary.
7. Build and boot a minimal ARM64 test APK.
8. Integrate the verified runtime into the Kotlin launcher and add touch/gamepad UI.
9. Test on real ARM64 phones before claiming gameplay or performance.

## Existing launcher

- Preserve `app/src/main/res/raw/intro.mp4` and its current startup flow.
- Keep the launcher separate from the game runtime: Play should invoke the Android runtime only when a valid Android build exists.
- Do not package Windows .exe/.dll files as if Android could execute them natively.

## Existing Godot prototype (separate project)

Continue only as an explicitly labelled independent blockout prototype. Do not label its Android APK as Vodka Continued or original GTA VI.

## Archive audit blocker

The previous direct binary download attempt failed. The Windows ZIP has not been downloaded, hashed, extracted or inventoried in this environment. Do not claim otherwise. The official source page and release metadata have been reviewed, but the source archive itself still needs retrieval and local audit.

## Security

The upstream maintainer warns that `vodkacontinued.com` is fake and distributes credential-stealing malware. Use only:
- https://git.gtahub.st/ClemEsBot1/vodka-continued
- https://codefloe.com/ClemEsBot1/vodka-continued

Verify every release with its publisher-provided SHA256SUMS.txt. Never run unknown repackaged installers.

## Acceptance gates

- Official source archive retrieved and checksum verified.
- Source and dependency audit complete.
- Android ARM64 cross-build succeeds.
- Runtime starts on a physical ARM64 phone.
- Authorized game data reaches actual gameplay.
- Touch/gamepad, suspend/resume, save/load and stability checks pass.
- Performance and thermal claims are supported by reproducible measurements.

Current status: **source-level feasibility established; Android runtime port not yet built.**