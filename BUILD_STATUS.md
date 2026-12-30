# Build status

Updated: 2026-12-30

## Existing Android/Godot pipeline
- Workflow: `.github/workflows/android.yml`.
- It exports Godot 4.8 as an Android AAR, then embeds that AAR into the Kotlin launcher APK.
- The local MP4 is checked by CI at `app/src/main/res/raw/intro.mp4`.
- Do not confuse a successful Godot-only APK with the combined launcher APK.

## Unreal Engine pipeline
- UE project source scaffold added under `Unreal/VODKAPort/`.
- UE 5.9 Android SDK/NDK/JDK setup is not yet executed.
- Unreal C++ compilation: NOT RUN.
- Unreal Android package/APK: NOT BUILT.
- Android device test: NOT RUN.

## Toolchain notes
Epic's UE 5.9 Android release notes list Android SDK 36 recommended, NDK r27c, Build Tools 36.0.0, CMake 3.22.1 and OpenJDK 21.0.3. The exact project settings must be validated against the installed UE 5.9 build and Turnkey; do not copy Godot's Android NDK settings into Unreal.

## Required next verification
1. Open/generate project files with UE 5.9.
2. Build Development Editor target.
3. Fix all compiler errors.
4. Configure Android SDK/NDK through Turnkey or Epic's UE 5.9 SetupAndroid scripts.
5. Package ARM64 Development APK.
6. Install and test on a real Android device.
