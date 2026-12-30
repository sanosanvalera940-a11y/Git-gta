# Known issues

Updated: 2026-12-30

1. UE C++ scaffold has not been compiled because Unreal Engine is not installed in the current execution environment.
2. No UE Android APK exists yet.
3. No physical Android test device is available to this session.
4. The new UE procedural city actor is a blockout made from primitive meshes, not a detailed city.
5. The UE project has no authored .umap/.uasset content yet; runtime C++ creates the initial blockout when the game mode runs.
6. Touch UI is not yet authored; the current input configuration is a foundation and needs on-device verification.
7. Existing Godot prototype uses placeholder geometry/characters and is not a production recreation.
8. The full GTA VI story, exact dialogue, map and asset data are not reproduced; proprietary Rockstar material is excluded.
9. Full YouTube walkthrough playback was not available in the research browser; see RESEARCH_PROGRESS.md and godot/RESEARCH.md.
10. UE 5.9 is the selected target based on current Epic docs, but Android packaging must confirm the installed engine's exact toolchain and target SDK configuration.
