# VODKA PORT 0.1

Android launcher with an original, independently authored 3D mission adaptation inspired by the broad structure of the first GTA VI story mission. This project is not affiliated with Rockstar Games and does not contain Rockstar's proprietary assets or source code.

## Startup video

The launcher plays the bundled local MP4 from app/src/main/res/raw/intro.mp4 using Media3 ExoPlayer. Startup is black → local 16:9 video → fade-out → launcher menu. Playback does not require an internet connection.

## 3D Prologue adaptation

The Godot 4.8 project lives in the godot/ folder. It uses original procedural blockout geometry and placeholder NPCs, not GTA VI models, maps, textures, dialogue, or animations.

Implemented in the current source:
- third-person 3D CharacterBody movement and follow camera;
- left virtual movement stick and right-side touch camera look;
- sprint, jump, focus/aim, contextual Square/Triangle/Cross actions;
- Bluetooth/gamepad input actions for left stick, right stick, face buttons, L2 and R2 triggers;
- prison cell and escort/counselor sequence;
- original loan-store robbery, cash pickup and struggle QTE;
- police pursuit through an alley, optional low-poly escape car, basic steering/throttle/brake;
- return-to-coffee-shop segment and scripted arrest ending;
- placeholder NPCs for the cellmate, guard, counselor, teller, police and Tommy.

This is an early playable blockout, not a finished production-quality 3D game. The character is a capsule placeholder; environments are primitive meshes; dialogue, facial/body animation, detailed cinematics, audio, polished AI, and accurate vehicle physics are not complete. DualSense Bluetooth mapping and touch controls still need device testing.

## Single-APK startup flow

The Kotlin launcher plays intro.mp4. **PLAY GTA VI** opens Microsoft's official Xbox Remote Play browser flow so the user can stream a copy installed on their own Xbox Series X|S. **PLAY GTA VI • PS5 REMOTE PLAY** opens Sony's official PS Remote Play setup page for Android so the user can stream a copy installed on their own PS5. Both are console streaming, not a native Android port. The separately labelled **PROLOGUE BLOCKOUT** opens the independently authored Godot prototype; it is not Rockstar's original mission or assets. The **3D PROTOTYPE DEMO** is a controller-input test scene. The combined GitHub Actions workflow:
1. exports the Godot project as an AAR;
2. downloads that AAR into the Android app;
3. builds the launcher and embedded 3D game into one debug APK.

The AAR export and final combined APK must pass CI before the integrated build can be called verified. No physical-device gameplay test has been completed yet.

## Research

See godot/RESEARCH.md for mission identification, cross-checked objective order, PS5 controls, YouTube walkthrough references, source conflicts, and explicit limits on what footage could be reviewed. The identified first story mission is Prologue (Mission 01, Chapter 1); the next mission is Gone Fishing.

## Build

Open GitHub Actions and download the vodka-port-debug-apk artifact from a successful Android APK workflow run.

The combined build requires Godot 4.8 export templates, Android SDK 35/36, build-tools 36.1.0, NDK 29.0.14206865, CMake 3.22.1, JDK 17 and Gradle 8.9. The local Gradle build also needs the Godot project AAR in app/libs/godot/.


## Full port feasibility audit (2026-12-30)

The current archive and Android-port findings are documented in:
- [Full game analysis](FULL_GAME_ANALYSIS.md)
- [Extraction report](EXTRACTION_REPORT.md)
- [Engine analysis](ENGINE_ANALYSIS.md)
- [Android porting status](ANDROID_PORTING_STATUS.md)
- [Mobile optimization plan](MOBILE_OPTIMIZATION.md)
- [Asset compatibility](ASSET_COMPATIBILITY.md)
- [Build status](BUILD_STATUS.md)
- [Known issues](KNOWN_ISSUES.md)
- [Next steps](NEXT_STEPS.md)

Important: the Vodka Continued 1.1.4 Windows ZIP could not be retrieved from this execution environment, so it has not been hashed or extracted. The upstream release package is not evidence of a complete GTA VI game dump. The current Android APK is the Kotlin launcher plus the Godot prototype, not the original Rockstar runtime or assets.
