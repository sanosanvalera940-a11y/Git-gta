# Autonomous task queue

Updated: 2026-12-30

## Active priority order
1. UE foundation: project descriptor, C++ module, game mode, player, camera, input, mission/save subsystems.
2. Verify C++ compilation with the exact Unreal Engine 5.9 toolchain.
3. Add a boot map and playable procedural district; configure Android touch controls and controller support.
4. Integrate existing MP4 launcher flow with UE runtime without breaking the current Godot fallback.
5. Implement mission framework and first independently authored Lucia/Jason-inspired story chapter.
6. Add vehicle framework and one fully controllable original vehicle.
7. Add NPC navigation/behavior and police response loop.
8. Add cinematic framework and Sequencer-authored scenes.
9. Add streaming district chunks, LOD/HLOD and Android device profiles.
10. Add save/load, Story Mode/Free Mode selection, settings and packaging.
11. Device profiling, thermal/memory testing, bug fixing, repeat.

## Next immediate task
Compile the new UE C++ project using UE 5.9. This requires an Unreal Engine 5.9 installation (or a properly licensed source/build environment). The current GitHub workflow runners do not have UE installed and cannot compile this project merely by installing Android SDK packages.

## Queue rules
- Never remove the existing Kotlin/Godot app until UE APK is built and device-tested.
- Do not create fake binary .uasset files or claim source scaffolding is a packaged game.
- Record blockers and continue on tasks that do not depend on them.
