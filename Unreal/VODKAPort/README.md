# VODKA PORT 0.1 — Unreal Engine project

Target engine: Unreal Engine 5.9  
Target platform: Android ARM64

## Open
Open `VODKAPort.uproject` with an installed Unreal Engine 5.9 build. Generate IDE project files if prompted.

## Current source foundation
- C++ game module and game/editor targets.
- Third-person character with spring-arm camera.
- Keyboard/gamepad movement and look input mappings.
- Engine virtual joystick default touch interface enabled as a temporary input baseline.
- GameMode spawns a vector-derived Leonida world at runtime.
- Runtime UMG Story Mode / Free Mode selection screen (source implementation; not yet compiled or device-tested).\n- Mission progression GameInstanceSubsystem with ordered Prologue/Gone Fishing objective data.\n- Objective HUD widget that displays the active objective.
- Startup intro cinematic before the main menu and a Lucia prison cutscene before Prologue gameplay.
- Android touch interface is configured to keep the engine's built-in virtual joysticks visible; custom PS5-style on-screen controls are not implemented yet.
- Continue becomes enabled after the first completed objective checkpoint; each completed objective is autosaved automatically.
- Objective markers require an explicit interaction: on-screen square button, E key or gamepad face-left.\n- Runtime overlap checkpoint triggers for the Prologue and Gone Fishing objective IDs.
- SaveGame data container and GameInstance save/load subsystem for mission progress and player transform.
- Sprint, crouch, jump and camera-zoom aiming input actions.
- Mobile Forward rendering starter profile and Android ARM64 settings.

## Honest limitations
This is the initial C++ source scaffold and blockout, not a completed Unreal game. It has not yet been compiled by UnrealBuildTool, opened in the editor, packaged for Android, or tested on a phone. No authored UMG menus, Sequencer scenes, production character/vehicle assets, NPC behavior trees or full open world are present yet.

The default virtual joystick is a temporary baseline; the final layout requires a custom UMG touch controller and device validation. Objective checkpoints currently form a generic graybox route and are not mission-authentic environments or interaction scenes. Engine source and binaries are not included.


## Leonida vector world
- Runtime actor `AVPLeonidaWorld` loads the attributed community vector dataset from `Content/LeonidaData/leonida_vector_map.json`.
- It generates a collision-enabled flat land mesh from coastline polygons, road ribbons from all four road classes, railway ribbons, shallow-water polygons, an ocean plane and district labels.
- The dataset contains 762 coastline polygons, 6,337 road features, 304 railways, 3,496 shallow-water polygons and 10 district outlines/centres. Coordinates are the source map units; the first world scale is 25 metres per source unit.
- Attribution and licence: `Content/LeonidaData/ATTRIBUTION.md`. Data is CC BY 4.0 from Open GTA 6 Map (fbritoferreira); no Rockstar map artwork or game assets are included.
- The previous primitive blockout actor remains in source but is no longer spawned by GameMode.

## Important limitations
The generated world is a vector-derived flat 3D base layer, not the complete GTA VI 3D map. It has no heightmap/elevation, detailed bridges, buildings, vegetation, interiors, navmesh or World Partition cells yet. It has not been opened or rendered in Unreal Editor, compiled, cooked or tested on Android. The project is not yet a playable full open-world game.
