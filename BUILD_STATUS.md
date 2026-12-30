# Build Status

## Combined Android APK
- Workflow: Android APK
- Run ID: 52714192554
- Result: SUCCESS
- Jobs: `export-godot-aar` — success; `build` — success.
- Build command: `gradle testDebugUnitTest assembleDebug --stacktrace`.
- Validation: bundled `intro.mp4`, mission activity and embedded Godot AAR found.
- Artifact: `vodka-port-debug-apk`.
- Run: https://github.com/sanosanvalera940-a11y/Git-gta/actions/runs/52714192554

## Standalone Godot APK
- Run ID: 52714192484
- Result: SUCCESS (previous CI check).
- Artifact: `vodka-port-3d-debug-apk`.
- Run: https://github.com/sanosanvalera940-a11y/Git-gta/actions/runs/52714192484

CI success confirms compilation and artifact upload only. No physical-device gameplay, frame-rate, thermal or battery test is recorded. These APKs contain the Android launcher and Godot prototype, not the original GTA VI runtime/assets.
