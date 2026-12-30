# DEVELOPMENT PROGRESS — VODKA PORT 0.1

Last updated: 2026-12-30

## 2026-12-30 continuation — repository audit and CI repair

### Repository inventory
- Added `ALL_FILES_INVENTORY.md`.
- Snapshot records 125 Git tree entries: 99 files and 26 directories.
- The inventory records path and byte-size metadata only; it does not claim that every file body or binary payload has been audited.
- No Rockstar GTA VI installation, proprietary game archives, original executable, source code, or licensed original asset bundle appears in the repository tree snapshot.

### Source-level findings
- `app/src/main/java/com/vodkaport/launcher/MissionGame.kt` is a Compose top-down, hand-authored stage/state simulation with abstract map geometry and manually scripted objectives. It is not an original GTA VI mission implementation and has no demonstrated connection to Rockstar mission scripts or assets.
- `VodkaAndroidBridge.kt` and `vodka_android_bridge.cpp` perform a JNI/Vulkan capability probe. The native response explicitly reports `runtime: not_ported`; it does not execute the Vodka Continued runtime or game code.
- `godot/virtual_stick.gd` emits a normalized touch vector. This is input plumbing only; it is not wired to original GTA VI player/camera/vehicle logic.
- `app/build.gradle.kts` targets Android API 35, minSdk 29, Java 17, NDK 27.2.12479018, and includes Godot 4.8.0 plus Media3. Build dependencies alone do not establish a working game port.
- `app/src/main/res/raw/intro.mp4` exists in the repository (2,689,483 bytes per Git metadata). Playback still requires a successful built APK and device/runtime test.

### CI diagnosis and correction
- Run `52735104373` failed during Android SDK setup while the action attempted automatic license acceptance.
- The next attempt, `52736866030`, successfully exported the Godot Android AAR, but its APK-build job failed in `android-actions/setup-android@v3`: the action's SDK manager requested the removed Google SDK package `tools` ("Failed to find package 'tools'").
- Updated `.github/workflows/android.yml` to use `android-actions/setup-android@v4`, explicitly request only `platform-tools`, disable automatic license acceptance, and keep the explicit license step before installing NDK/CMake.
- CI fix commit: `ae798e14a5e20b7184f7a06af55517934b08c075`.
- Validation run: `52737476684` was queued/in progress at the time of this note. APK build is not yet verified; do not treat the AAR artifact as an installable APK.

### Current truthful status
- Original GTA VI files researched: unavailable in this repository; no proprietary content was inspected.
- Repository tree inventory: completed at metadata level.
- Several project source files: inspected as listed above.
- Android runtime port: not implemented.
- Original-game touch controls: not implemented.
- APK build/test: pending CI result; previous run failed before Gradle build.
- Physical Android device test: not available in this environment.

### Exact continuation point
1. Check run `52737476684` and its job logs/artifacts.
2. If the SDK setup now passes, fix the next concrete build failure and rerun.
3. Audit remaining source files and update `ALL_FILES_INVENTORY.md` with per-file content-audit evidence; do not mark absent Rockstar assets as inspected.
4. Keep the original-game runtime blocker explicit until lawful original runtime/source access and a viable Android ARM64 porting path exist.

## 2026-12-30 continuation — real Android play path

- Added a dedicated **GTA VI • XBOX REMOTE PLAY** entry to the Android launcher. It opens Microsoft's official `https://www.xbox.com/remoteplay` flow in the user's browser.
- Updated the About screen to state the exact limitation: this streams the game from the user's own Xbox Series X|S; it is not a native Android GTA VI port.
- Requirements: an Xbox Series X|S with GTA VI installed, Microsoft account, Remote Features enabled on the console, compatible Android browser/device, supported controller, and stable network. Microsoft's current guidance lists Android compatibility and recommends 5 GHz Wi-Fi or mobile data; its remote-play page describes console streaming to phones/tablets. See https://www.xbox.com/en-GB/consoles/remote-play and https://www.xbox.com/en-GB/xbox-on-mobile/.
- Launcher code commit: `c637c533590ec79c0aaf49146a9b595201f288e0`.
- About-screen clarification commit: `3d7d6a33c3551bc3244b866607291597bbddfaae`.
- This is the only currently evidenced practical route to playing the original game on Android without pretending that the unported community runtime is a native mobile port. If the user has no Xbox Series console/game, this route cannot provide access to GTA VI.
- Android CI runs `52737522123` and `52737476684` were still in the Godot AAR export job's SDK installation step at the last check. No APK artifact is confirmed. The new launcher commits trigger fresh CI runs; inspect them before offering an APK.

