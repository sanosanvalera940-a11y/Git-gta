# VODKA PORT 0.1 — Development status

Last updated: 2026-12-30

## Current repository reality
- Android host app: Kotlin/Jetpack Compose.
- Existing 3D prototype: Godot 4.8 in `godot/`.
- Startup video: committed local file `app/src/main/res/raw/intro.mp4` (2,689,483 bytes in the inspected Git tree).
- Existing CI builds a Godot Android AAR and embeds it in the Kotlin APK.
- There was no Unreal project in the repository at the start of this migration.

## Migration decision
- Add a separate Unreal Engine 5.9 project under `Unreal/VODKAPort/`.
- Keep the Kotlin launcher and Godot prototype intact until the UE project has a verified Android package and device test.
- Engine version selection is based on the currently available Epic UE 5.9 documentation. Android toolchain versions must be taken from the exact installed engine's Turnkey/SetupAndroid output, not guessed from another UE release.
- The first UE milestone is a compilable C++ foundation and a procedural original blockout, not a claim of a complete open world or GTA VI port.

## Implemented in this migration commit
- Added UE project descriptor and C++ module/targets.
- Added third-person character/camera and basic keyboard/gamepad axis input.
- Added runtime procedural Leonida/Vice City-inspired blockout actor.
- Added mission progression subsystem and save-game data class.
- Added UE mobile renderer/input configuration starter.
- Added research database and autonomous development status documents.

## Not yet implemented / not verified
- Unreal Editor build or C++ compilation: not run in this environment; Unreal Engine binaries/toolchain are not installed here.
- Android UE package/APK: not built.
- Physical Android runtime test: not performed.
- Real character meshes, skeletal animations, facial rigs, voice, vehicle assets/physics tuning, AI behavior trees, Sequencer assets, streaming world, and complete story campaign: not implemented.
- The UE C++ foundation is source code, not a finished playable game. The procedural blockout is deliberately low-detail.
- GTA VI is proprietary. No Rockstar source code, extracted game assets, maps, voices, or models are included.

## Verification policy
A task is marked complete only with a source commit and, where applicable, a successful build/test artifact. Engine packaging and device tests remain pending until the required licensed Unreal Engine installation and Android toolchain are available.
