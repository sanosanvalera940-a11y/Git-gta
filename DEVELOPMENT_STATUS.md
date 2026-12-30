# VODKA PORT 0.1 — Development status

Last updated: 2026-12-30

## Current repository reality
- Android host app: Kotlin/Jetpack Compose.
- Existing 3D prototype: Godot 4.8 in `godot/`.
- Startup video: committed local file `app/src/main/res/raw/intro.mp4`.
- Existing Android CI builds a Godot Android AAR and embeds it in the Kotlin APK.
- A separate Unreal Engine 5.9 source project now exists under `Unreal/VODKAPort/`.

## Migration decision
- UE 5.9 is the target based on current Epic documentation.
- Kotlin launcher and Godot prototype remain intact as a fallback until UE builds and is device-tested.
- The first UE source milestone is a C++ foundation with runtime primitive blockout, not a complete open world or GTA VI port.

## Implemented source in UE
- .uproject, game/editor targets and C++ module.
- Third-person ACharacter with spring-arm follow camera, keyboard/gamepad axis mapping and jump.
- Visible primitive mannequin assembled from engine cube/sphere/cylinder meshes; placeholder only.
- PlayerController with touch-event flags.
- GameMode with player-start fallback and Story/Free menu launch.
- Runtime primitive district blockout actor.
- Runtime UMG main menu with Story Mode / Free Mode buttons.
- GameInstance mission subsystem with ordered Prologue and Gone Fishing objective data.
- Objective HUD widget that displays the current objective.
- Intro cinematic now runs automatically on player login before the main menu; a separate Lucia prison Prologue cinematic runs after Story Mode selection and before Prologue objectives start.
- Main menu now exposes Continue when a save slot exists; mission objective completion autosaves mission ID, completed objective index, and player transform.
- Objective markers now require explicit interaction instead of auto-completing on overlap; an on-screen square button works for touch and E / gamepad face-left is bound for keyboard/controller.
- Cinematic subtitle widget and three-shot camera sequences are wired in C++ using original placeholder geometry.
- Runtime overlap triggers for both objective routes; entering the currently active checkpoint advances the mission state and updates the HUD.
- SaveGame data container plus GameInstance save/load subsystem for mission ID, completed missions, objective index and player transform.
- Character movement actions for sprint, crouch, jump and aim-camera zoom.
- Android ARM64 settings and Mobile Forward baseline configuration.
- Source-layout validation workflow and Python checker.

## Research additions
- Created `Research/GTA_VI/` database with sources, story, mission index, characters, world, mechanics, vehicles, animation, cinematics, controls, visual direction, Android adaptation and UE architecture.
- Added video review log with actual access limitations.
- Cross-checked VGC's chapter guide index and PowerPyx Prologue/Gone Fishing guides.
- Full YouTube walkthrough pages were not playable end-to-end; no claim of complete video viewing is made.

## Not yet implemented / verified
- Unreal Editor build or C++ compilation: not run; UE binaries/toolchain are not installed in this execution environment.
- Android UE package/APK: not built.
- Physical Android runtime test: not performed.
- Prologue/Gone Fishing route checkpoints now advance objectives by overlap in a generic test district; this is not yet a faithful prison/Keys mission environment.
- HUD/menu source has not been compiled or device-tested.
- Custom touch HUD, production character meshes/rigs, animation, vehicles, NPC AI, police, Sequencer assets, world streaming, full campaign and Free Mode systems are incomplete.
- No Rockstar source code or proprietary game assets are included.

## Verification policy
A task is complete only with a source commit and, where applicable, a successful engine build/test artifact. The new GitHub workflow validates file structure only; it is not an Unreal compile.
