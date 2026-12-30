# Unreal migration status

Updated: 2026-12-30

## Target
Unreal Engine 5.9, Android ARM64, original game adaptation using independently created assets and licensed reference data.

## Source implemented
- UE project descriptor, C++ module and targets.
- Third-person character/controller, camera, input mappings, GameMode.
- Story/Free menu, objective HUD, Prologue/Gone Fishing mission-state source, save/load source.
- Timed startup and Lucia Prologue camera/subtitle source.
- ProceduralMeshComponent plugin and JSON module enabled.
- `AVPLeonidaWorld` loads the attributed vector dataset and creates land/major-road meshes at runtime.
- Legacy Godot/Kotlin launcher and local MP4 remain intact as fallback.

## Not verified
- UE project generation, UHT, C++ compilation, editor launch, shader compilation, cooking and Android packaging.
- Procedural mesh runtime performance/collision.
- Android file staging and runtime JSON access.
- World Partition, editor-authored maps, asset bundles, production Blueprints and complete game systems.

## Blocker
Unreal Engine 5.9 binaries/UnrealBuildTool are not installed in the current execution environment. Source validation cannot replace an engine build.
