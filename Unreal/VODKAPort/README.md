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
- GameMode spawns an original procedural primitive district at runtime.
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
