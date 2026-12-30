# Autonomous task queue

Updated: 2026-12-30

## Completed source milestones (not engine-verified)
- [x] Audit existing Kotlin/Godot repository and preserve the local MP4 launcher.
- [x] Create UE 5.9 project descriptor, C++ module and game/editor targets.
- [x] Add third-person player/controller/camera and baseline keyboard/gamepad input.
- [x] Add Story/Free menu, mission state, HUD, save/load source and cinematic timing source.
- [x] Preserve legacy primitive blockout source but stop spawning it from GameMode.
- [x] Find and import Open GTA 6 Map vector data under CC BY 4.0 with attribution.
- [x] Generate runtime 3D land, all road classes, railway and shallow-water mesh source.
- [x] Add dataset/source validation script and GitHub Actions step.

## Active priority order
1. [ ] Resolve the original-game access gate: obtain written Rockstar/Take-Two authorization and licensed engine/source/build materials. Until this exists, do not invest in UE blockout features under the label of an original GTA VI port.
2. [ ] Continue public-source research and maintain an evidence ledger; distinguish confirmed facts from guide claims and unverified details.
3. [ ] Preserve the existing Kotlin launcher, local MP4 and Godot adaptation; do not overwrite or delete them.
4. [ ] If authorization/materials are granted, audit the supplied engine, source, assets and build pipeline before selecting Android port architecture.
5. [ ] If authorization/materials are not granted, stop claiming a native original port is technically actionable; keep any independently authored adaptation clearly labelled as such.

## Deferred prototype-only tasks (not original port work)
- [ ] Compile the Unreal C++ module with UE 5.9; fix UHT/compiler errors.
2. [ ] Open the project and render the Leonida world; verify land/water mesh orientation, roads, labels and collision.
3. [ ] Verify Android packaging stages and loads the JSON data; profile geometry and memory on ARM64.
4. [ ] Add a documented elevation source and terrain relief with georeferencing/confidence metadata.
5. [ ] Build bridges, coast transitions, detailed water and the missing region-specific environment layers.
6. [ ] Convert runtime-generated world into editor-authored World Partition/streaming cells and test region loading.
7. [ ] Create original modular buildings and interiors; start with the prison and mission-critical locations.
8. [ ] Create original Lucia/Jason production models, skeletons, facial rigs and Animation Blueprints.
9. [ ] Add locomotion, interaction, vehicle, combat and cinematic animation assets.
10. [ ] Add licensed/original dialogue, ambience, footsteps, vehicles, radio and music.
11. [ ] Build mission-authentic prison/Keys environments and complete the Prologue gameplay loop.
12. [ ] Add one working Chaos vehicle, then expand vehicle classes.
13. [ ] Add NPC navigation/behavior and a tested police/wanted-level loop.
14. [ ] Implement custom mobile controls and DualSense/Android gamepad mapping.
15. [ ] Integrate the existing MP4 intro into packaged UE runtime without breaking Kotlin/Godot fallback.
16. [ ] Add quality profiles, LOD/HLOD, texture budgets and Android profiling.
17. [ ] Produce and test an Unreal Android APK on a physical device.

## Hard blockers
- Unreal Engine 5.9/UnrealBuildTool is not installed in this execution environment; UE compilation, cooking and APK packaging cannot be performed here.
- No physical Android device is attached to this execution environment.
- The vector dataset is community-produced and licensed CC BY 4.0; it is not Rockstar source geometry and does not provide elevation/building meshes.
- No independently verified, legally reusable full 3D FBX/OBJ/GLB/Unreal map was found.

## Queue rules
- Never remove Kotlin/Godot or the MP4 until the UE APK is built and device-tested.
- Do not mark runtime systems complete based on source presence alone.
- Do not create fake .uasset files or claim an uncompiled source project is playable.
- Record blockers and continue with source/research work that does not depend on them.
