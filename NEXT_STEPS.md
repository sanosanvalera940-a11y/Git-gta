# Next steps

Updated: 2026-12-30

## Immediate
- Validate the new Unreal C++ module and ProceduralMeshComponent world generator against Unreal Engine 5.9.
- Confirm Android staging and runtime loading of Content/LeonidaData/leonida_vector_map.json.
- Add terrain elevation and regional topography only after a source with documented georeferencing is found.
- Create a persistent boot level and set it as the default map.
- Add UMG touch controls (left movement stick, right camera region, action buttons) and Enhanced Input mappings.
- Extend the vector-derived Leonida base with local roads, detailed water, bridges and original modular city buildings; the current land/major-road mesh is only the first geographic layer.
- Keep current Kotlin MP4 intro as the launch sequence until UE integration is stable.

## After the first UE build
- Add mission data assets and a deterministic objective state machine.
- Implement the first original Lucia-focused chapter using only verified broad beats from public sources.
- Add Jason as a second playable character only after the character-switch/save-state architecture is tested.
- Add a drivable vehicle using Chaos Vehicles and a small test track.
- Add NPC AI with NavMesh and a small population budget.
- Add Sequencer scenes with seamless possession/camera handoff.
- Profile ARM64 Android builds on target hardware; tune Low/Medium/High profiles from measurements.

## Continuation rule
Read DEVELOPMENT_STATUS.md, BUILD_STATUS.md, KNOWN_ISSUES.md and AUTONOMOUS_TASK_QUEUE.md before starting a new development session. Continue from the first unfinished task; do not restart from zero.
