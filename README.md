# VODKA PORT 0.1

Android launcher prototype (Kotlin, Jetpack Compose, AndroidX Media3/ExoPlayer).

## Startup video
The launcher plays a bundled local MP4 at startup from `app/src/main/assets/startup.mp4`. It starts on black, uses Media3 ExoPlayer, fits the original video aspect ratio, fades in/out, and then opens the launcher menu. Playback does not require internet access.

**Asset required for a successful APK build:** upload the provided `1000146519.mp4` to `app/src/main/assets/startup.mp4`. The supplied source ZIP contains the identical video at `app/src/main/res/raw/intro.mp4`; copy it to the assets path and rename it `startup.mp4`.

## Build
GitHub Actions builds a debug APK on each push. Open **Actions** and download the `vodka-port-debug-apk` artifact from a successful run. The workflow checks that the MP4 exists before building.

Local requirements: Android SDK Platform 35, JDK 17, Gradle 8.9+. Run `gradle assembleDebug`.

APK: `app/build/outputs/apk/debug/app-debug.apk`.

## Notes
The Play action launches a separately installed compatible Android application by package name. This project does not contain GTA VI or Rockstar game assets. The on-screen controller is a local input demo; a separate game must integrate the input interface to receive its events.
