# Known issues

Updated: 2026-12-30

1. UE C++ scaffold has not been compiled because Unreal Engine is not installed in this execution environment.
2. No UE Android APK exists yet.
3. No physical Android test device is available to this session.
4. The UE runtime district and player mannequin use engine primitive meshes and are placeholders.
5. No authored .umap/.uasset content exists yet; GameMode uses the engine Entry map and spawns a primitive blockout at runtime.
6. The Story/Free menu selects a mode and mission ID, but Free Mode world systems are not implemented.
7. Prologue/Gone Fishing objective sequences and HUD are implemented as source; objective triggers and interactions are not yet wired, so the missions are not yet playable end-to-end in UE.
8. Custom touch control UI is not implemented; engine virtual joystick is only a temporary baseline.
9. Vehicle physics, NPC AI, police behavior, animation blueprints, Sequencer scenes, streaming world and campaign save/load are incomplete.
10. The existing Godot prototype remains placeholder-quality and has not been replaced by a tested UE build.
11. Full YouTube walkthrough playback was not available; research uses metadata and written guide cross-checks, with limitations recorded in Research/GTA_VI/video_review_log.md.
12. UE 5.9 Android toolchain must be verified using the exact installed engine's Turnkey setup before packaging.
