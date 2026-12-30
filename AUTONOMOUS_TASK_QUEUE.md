# Autonomous task queue

Updated: 2026-12-30

## Completed source milestones (not engine-verified)
- [x] Audit existing Kotlin/Godot repository and preserve working MP4 launcher.
- [x] Create UE 5.9 project descriptor, module and game/editor targets.
- [x] Add third-person character/camera, basic movement/look/jump mappings and placeholder mannequin.
- [x] Add runtime primitive district blockout and player start fallback.
- [x] Add Story Mode / Free Mode UMG selection source.
- [x] Add Prologue and Gone Fishing objective sequence data, HUD, and overlap checkpoint triggers (generic test route).
- [x] Add save-game data structure and save/load subsystem source.
- [x] Add sprint, crouch, jump and aim-camera zoom input actions.
- [x] Add research database and source/access log.
- [x] Add structural CI validation workflow.

## Active priority order
1. Compile UE C++ source using an installed Unreal Engine 5.9 build; fix all UHT/compiler errors.
2. Verify the vector world loads and its mesh collision works; profile the generated geometry on Android.
3. Add real height/elevation data with documented alignment and confidence; the current coastline mesh is flat.
4. Add contextual prompt visibility and interaction range tests; verify touch/gamepad interaction and autosave in a compiled UE runtime.
5. Replace cinematic blockout with rigged original Lucia/Jason models, facial/body animation, audio, lighting and authored camera tracks.
6. Replace generic checkpoint route with mission-specific prison/Keys/loan-store environments and contextual interaction actors.
3. Create a persistent boot map and replace primitive city blocks with original modular environment assets.
4. Add custom UMG mobile controls (left stick, right camera drag, action buttons) and Bluetooth controller validation.
5. Integrate the existing MP4 launch flow with a packaged UE runtime without breaking the current Godot fallback.
6. Add Sequencer opening scene and safe possession/camera/input handoff.
7. Add one fully drivable original vehicle and handling test area.
8. Add NPC navigation/behavior and a small police response loop.
9. Add streamed district chunks, LOD/HLOD and Android device profiles.
10. Add save/load, settings, quality tiers and final Android packaging.
11. Profile on physical Android hardware; fix crashes, thermal throttling and memory pressure.

## Hard blockers
- UE 5.9 is not installed in the current execution environment, so UnrealBuildTool, shader cooking and APK packaging cannot be executed here.
- A physical Android device is not attached to this execution environment.
- Epic Engine access/source binaries and platform licensing cannot be bypassed.

## Queue rules
- Never remove Kotlin/Godot until UE APK is built and device-tested.
- Do not create fake .uasset files or claim a source scaffold is a packaged game.
- Record blockers and continue with source/research tasks that do not depend on them.


## Leonida world expansion queue
- [ ] Verify imported map geometry in Unreal Editor and Android runtime.
- [ ] Add detailed elevation/heightmap source with georeferencing and confidence metadata.
- [ ] Add the remaining road classes and railways as separately optimized mesh layers.
- [ ] Build road junctions, bridges, shore transitions and detailed water bodies.
- [ ] Add region-specific terrain and vegetation layers for Vice City, Keys, Grassrivers, Port Gellhorn, Ambrosia and Mount Kalaga; only add boundaries/coordinates where sources support them.
- [ ] Create modular original buildings and interiors, beginning with the prison and mission-critical locations.
- [ ] Convert the runtime world to editor-authored World Partition/streaming cells after a successful UE editor build.
