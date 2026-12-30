# Known issues

Updated: 2026-12-30

1. Unreal C++ source has not been compiled; Unreal Engine 5.9/UnrealBuildTool is unavailable in this environment.
2. No Unreal Android APK exists.
3. No physical Android device test has been performed.
4. The player character remains a primitive mannequin; no production Lucia/Jason character model, rig, skinning or facial system exists.
5. No authored .umap/.uasset world exists; GameMode uses the engine Entry map and spawns the vector world actor at runtime.
6. The vector world is a community-data-derived flat 3D base layer, not Rockstar source geometry or a full 3D GTA VI map.
7. Land is generated on a 50 m grid; there is no elevation/DEM or terrain relief.
8. Roads, railway and shallow-water layers are newly added source code and have not been rendered or compiled in Unreal.
9. Buildings, bridges as detailed meshes, interiors, vegetation, navmesh and World Partition streaming cells are incomplete.
10. The current imported district dataset has 10 labels; it does not provide verified separate boundaries for Grassrivers and Mount Kalaga.
11. Android non-UFS staging of Content/LeonidaData is configured but packaged file access has not been verified.
12. The existing MP4 is in the Kotlin launcher at app/src/main/res/raw/intro.mp4; it is not integrated into the Unreal runtime.
13. Intro/Prologue cinematic source uses placeholder geometry and timed camera/subtitle events, not authored Sequencer scenes with production character animation or voice.
14. Autosave, Continue and contextual interaction are source-wired but not tested in compiled Unreal.
15. Custom PS5-style HUD, full touch movement/camera controls and DualSense mapping are incomplete.
16. Vehicle physics, civilian AI, police AI, wanted-level logic, full Story Mode and Free Mode remain incomplete.
17. No full 3D FBX/OBJ/GLB reconstruction was verified as legally reusable; the CC BY dataset is vector data only.
18. Full YouTube walkthrough playback was not available; research limitations are recorded in Research/GTA_VI/video_review_log.md.
