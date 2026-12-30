# Mobile Optimization Plan

The current project is a Godot 4.8 prototype, not the original Rockstar runtime. These settings and profiling tasks apply to the prototype only until an authorized original engine source becomes available.

## Existing baseline
- Godot mobile renderer is selected in `godot/project.godot`.
- Android AAR export and combined APK build are automated.
- Gameplay geometry and characters are primarily procedural placeholders.

## Profiles
- LOW: 0.75 render scale, short shadow distance, reduced effects, capped NPC count, lower texture budgets.
- MEDIUM: 0.9 render scale, medium shadows and effects, moderate NPC count.
- HIGH: native render scale, higher shadow quality and effects, full prototype NPC budget.

These are proposed targets, not implemented or benchmarked performance guarantees.

## Required implementation and measurement
1. Add a runtime device-capability probe and user-selectable LOW/MEDIUM/HIGH profiles.
2. Measure frame time, memory, thermal state and battery use on physical ARM64 devices.
3. Use texture compression supported by target Android GPUs (ASTC where available, ETC2 fallback).
4. Apply visibility culling, LOD and reduced shadow cascades.
5. Avoid loading the whole world at once; stream independently authored scene chunks.
6. Profile CPU/GPU frame time and allocation spikes before adding complexity.
7. Verify Vulkan and OpenGL compatibility on the supported device matrix; do not assume Vulkan availability from API level alone.

## Original GTA VI
No original world, character, vehicle or texture assets are present. No original streaming or LOD system can be adapted without lawful access to the actual source and asset formats.
