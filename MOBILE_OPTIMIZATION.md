# Mobile Optimization

Scope: the existing Godot 4.8 prototype only. These are engineering targets, not claims about the proprietary Rockstar runtime.

## Existing baseline
- Godot mobile renderer configured in `godot/project.godot`.
- Android AAR export and combined APK CI workflow exist.
- Scene uses original procedural blockout geometry and placeholder NPCs.

## Proposed profiles (not yet implemented/benchmarked)
- LOW: reduced render scale, short shadow distance, fewer effects/NPCs, strict texture budget.
- MEDIUM: balanced render scale, medium shadows/effects and moderate NPC count.
- HIGH: native render scale and higher effect/shadow budgets.

## Required work
1. Add device capability detection and explicit LOW/MEDIUM/HIGH selection.
2. Measure frame time, memory, thermal state and battery on physical ARM64 devices.
3. Use ASTC where supported and ETC2 fallback; verify import settings on target GPUs.
4. Add visibility culling, LOD and conservative shadow cascades.
5. Stream independently authored scene chunks rather than loading a whole world.
6. Profile CPU/GPU frame time and allocation spikes before increasing scene complexity.
7. Test Vulkan and OpenGL paths on an explicit device matrix; do not infer support solely from Android API level.

No original map, asset or streaming system is available to optimize.
