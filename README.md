# VODKA PORT 0.1

Independent Android launcher and original playable 2D mission adaptation inspired by the broad structure of an opening crime-game prologue. This project is not affiliated with Rockstar Games and does not contain GTA VI.

## Startup video
The launcher plays the bundled local MP4 from `app/src/main/res/raw/intro.mp4` using Media3 ExoPlayer. It starts on black, preserves the video's aspect ratio, fades in/out and then opens the launcher menu. Playback does not require internet access.

## First mission — playable adaptation
Open **ПЕРВАЯ МИССИЯ** from the launcher. The current Android build contains an original top-down 2D mission sequence with:
- prison cell interaction and a prison corridor objective;
- an original pawn/loan-store robbery sequence (aim, threaten, collect);
- a quick-time escape interaction;
- a police-chase route and return-to-coffee-shop objective;
- a scripted story ending and mission-complete state.

Movement uses the on-screen directional pad. Use **L2** to aim, **УГРОЖАТЬ** to intimidate the cashier, **ВЗАИМОДЕЙСТВИЕ** to talk/collect/advance, and **□** for the quick-time sequence. Move close to the highlighted objective before using an action.

This is a compact 2D playable adaptation, not a 3D recreation of GTA VI, its original map, character models, dialogue, animation, or proprietary mission assets. The mission logic and artwork in this repository are original.

## Controller test
The separate **CONTROLLER TEST** screen checks the virtual DualSense-style buttons and analog sticks. It is an input demonstration, not a system-wide gamepad mapper. The mission currently uses its own touch directional controls.

## Build
GitHub Actions builds a debug APK on each push. Open **Actions** and download the `vodka-port-debug-apk` artifact from a successful run.

Local requirements: Android SDK Platform 35, JDK 17, Gradle 8.9+. Run:

```bash
gradle testDebugUnitTest assembleDebug --stacktrace
```

APK: `app/build/outputs/apk/debug/app-debug.apk`.

## Important
The Play action launches a separately installed compatible Android application by package name. It does not launch GTA VI. An official or technically compatible Android game build would be required to run the original GTA VI on Android.


## Godot 3D mission work-in-progress

A separate Godot 4.8 project is being developed in `godot/`. It contains an original third-person 3D scene foundation, generated placeholder geometry/NPCs, a touch movement stick, right-side camera look, sprint/interact/jump/context actions, and Android gamepad input mappings. The first implementation models the Prologue's broad playable beats with original resources.

The Godot build is currently a **separate game APK** (`com.vodkaport.game3d`), while the Kotlin launcher remains the app that plays `intro.mp4`. Install both APKs to use the launcher's Play action to open the 3D game. This is an interim architecture; it is not yet a single combined APK. The Godot project still requires a successful CI export and on-device gameplay validation before it can be called playable/complete.

Research notes and source limitations: [`godot/RESEARCH.md`](godot/RESEARCH.md).
