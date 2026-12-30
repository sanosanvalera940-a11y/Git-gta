# Unreal architecture

## Target
Unreal Engine 5.9, Android ARM64.

## C++ foundation
- GameMode: selects pawn/controller and initializes runtime world blockout.
- Character: third-person movement and follow camera.
- PlayerController: input routing and mobile touch configuration.
- GameInstanceSubsystem: mission progression and persistence coordination.
- SaveGame: serializable campaign state.
- Runtime blockout actor: original primitive geometry used only as a placeholder district.

## Planned systems
- Story/Mission data assets and objective state machine.
- World/streaming manager with compact streamed district cells.
- Vehicle subsystem and Chaos Vehicle pawn.
- NPC AI controllers, behavior trees/StateTree, NavMesh and population budget.
- Sequencer cinematic director and safe possession/input handoff.
- UMG menu and touch controls.
- Save slots and settings/scalability profiles.

## Build boundary
A .uproject and C++ source tree do not prove a successful UE build. The installed engine, project generation and Android toolchain are required to compile/package. No Unreal binaries are vendored in this repository.
