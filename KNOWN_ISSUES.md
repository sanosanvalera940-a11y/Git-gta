# Known issues

Updated: 2026-12-30

1. UE C++ scaffold has not been compiled because Unreal Engine is not installed in this execution environment.
2. No UE Android APK exists yet.
3. No physical Android test device is available to this session.
4. The UE runtime district and player mannequin use engine primitive meshes and are placeholders.
5. No authored .umap/.uasset content exists yet; GameMode uses the engine Entry map and spawns a primitive blockout at runtime.
6. The Story/Free menu selects a mode and mission ID, but Free Mode world systems are not implemented.
7. Prologue/Gone Fishing objective sequences, HUD and generic overlap checkpoint triggers are implemented as source. The route is a graybox test circuit, not a faithful mission environment; dialogue, contextual interaction, combat, stealth and cutscenes remain incomplete.
8. Custom touch control UI is not implemented; engine virtual joystick is only a temporary baseline.
9. Intro and Lucia Prologue cinematics are now wired as timed camera/subtitle sequences with primitive placeholder characters; no authentic character model, facial animation, voice or physical-device test exists.
10. Autosave, Continue and explicit objective interaction are wired in source but remain untested in a compiled UE runtime; the save slot is created only after the first objective checkpoint.
11. The current mobile movement still relies on Unreal's built-in virtual joystick; only the interaction action has a custom square touch button.
11. Vehicle physics, NPC AI, police behavior, animation blueprints, Sequencer scenes, streaming world and full campaign systems are incomplete.
11. The existing Godot prototype remains placeholder-quality and has not been replaced by a tested UE build.
12. Full YouTube walkthrough playback was not available; research uses metadata and written guide cross-checks, with limitations recorded in Research/GTA_VI/video_review_log.md.
13. UE 5.9 Android toolchain must be verified using the exact installed engine's Turnkey setup before packaging.

14. Leonida runtime generator is new source code and is not UE-compiled. Verify UHT/compiler compatibility, procedural mesh rendering and Android file staging.
15. Current Leonida terrain is a flat 50 m cell grid derived from community coastline vectors; it is not an elevation-accurate landscape or a complete 3D city.
16. The first road layer contains only highway/main lines. Local streets, minor roads, railway geometry, detailed bridges and water-surface polygons are not yet generated.
17. The 10 district outlines/centres are community dataset labels; official region boundaries for Grassrivers and Mount Kalaga have not been verified from the vector file.
18. Runtime data loading depends on Content/LeonidaData being staged as non-UFS on Android; packaged-path behaviour is not tested.
19. No licensed full 3D reconstruction/FBX/OBJ/GLB of the complete GTA VI world was verified. The imported CC BY dataset is 2D vector geometry only.
