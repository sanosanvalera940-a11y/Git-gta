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


## Leonida vector world milestone — 2026-12-30
- Located the public Open GTA 6 Map dataset by fbritoferreira and verified its repository licence: CC BY 4.0 applies to the project's own data; Rockstar artwork/screenshots are explicitly excluded.
- Imported a derived, attributed vector dataset to `Unreal/VODKAPort/Content/LeonidaData/leonida_vector_map.json`: 762 coastline polygons, 30,285 simplified coastline points, 6,337 road features across all four classes, 19,128 simplified road points, 304 railways, 3,496 shallow-water polygons and 10 community district outlines/centres.
- Added `AVPLeonidaWorld`, a C++ runtime actor using ProceduralMeshComponent and JSON parsing. It rasterizes the coastline vectors into a collision-enabled land mesh and builds all road classes as 3D ribbons, railway ribbons and shallow-water mesh geometry; ocean plane and district labels are added.
- GameMode now spawns the vector-derived Leonida actor instead of the old cube district. The old blockout source is retained but no longer spawned.
- Added Android staging configuration for the vector JSON and a CC BY 4.0 attribution file.
- Added `tools/validate_leonida_map.py` and CI invocation to check source data integrity and map wiring.

## Map accuracy and remaining work
- The imported vectors are community map data, not Rockstar's source world geometry. They are not an FBX/OBJ/GLB 3D map.
- The current runtime output is a flat-shaded 3D coastline/land surface, four-class road network, railway ribbons and shallow-water polygons. It has no measured elevation, buildings, bridges as separate meshes, detailed water bodies, foliage, collision-ready building interiors, World Partition cells or navmesh.
- Rockstar's official printable Leonida map is a useful reference, but it is copyrighted map artwork and is not copied into this repository.
- UE compilation, runtime visualization, packaged Android staging and device performance remain unverified because Unreal Engine 5.9 is not installed in this environment.


## Follow-up source fixes — 2026-12-30
- Vice City player spawn is now derived at runtime from the Vice City district centre in the imported vector dataset; the duplicated hardcoded world-space spawn constant was removed from GameMode.
- The retained legacy objective blockout's overlap callback is now marked with UFUNCTION() so Unreal's dynamic delegate reflection can bind it. This is a source-level correction only; the UE compiler is still required to confirm it.
- Static validation scripts were strengthened to check the district-derived spawn and overlap callback reflection declaration.
- GitHub Actions confirmed the earlier Leonida dataset/map-wiring run succeeded. A newer validation run for these latest source fixes has not yet been confirmed.


## Original-game access gate — 2026-12-30
- Rockstar announced GTA VI released on 2026-11-19 for PlayStation 5 and Xbox Series X|S. Rockstar's current platform support article lists those console platforms only; it does not list Android or PC.
- No Rockstar-published Android porting SDK, public game-engine source release, or public source/assets package granting redistribution or porting rights was identified in the official sources reviewed. This is a bounded public-source finding, not proof that private/licensed developer materials do not exist.
- The repository has no Rockstar source code, engine binaries, original game assets, mission scripts, or official porting authorization. Its Godot and UE projects are separate source prototypes; they are not the original game engine.
- Result: a genuine native Android port is BLOCKED pending explicit Rockstar/Take-Two authorization and access to the necessary source, build systems, platform SDKs and licensed assets. Do not represent the existing prototype as an original port.
- The existing Kotlin + MP4 + Godot project is preserved. The UE source scaffold is not an official Rockstar engine port and remains uncompiled/unverified.
- Full decision record: `ORIGINAL_GAME_ACCESS.md`; technical route: `PORTING_ROADMAP.md`.
