# Android Porting Status

| Component | Evidence | Status |
|---|---|---|
| Original GTA VI runtime | Not present in current repo; upstream ZIP not retrieved | Blocked |
| Vodka Continued Windows x64 client | Release metadata only | Not Android-compatible as-is |
| Original Rockstar assets | Not present in current repo | Unavailable |
| Godot prototype | Godot 4.8 project | Android export succeeds in CI |
| Kotlin launcher | Android app in repo | Combined debug APK builds |
| intro.mp4 | Bundled resource checked by CI | Included in combined APK build |
| Touch/gamepad input | Prototype source contains touch/gamepad actions | Real-device validation pending |

## Verified CI
Workflow run 52714192554 completed successfully. Both `export-godot-aar` and `build` jobs succeeded. The build verified the intro MP4 and embedded AAR, then ran `gradle testDebugUnitTest assembleDebug` and uploaded artifact `vodka-port-debug-apk`.

This proves a debug APK was built, not that original GTA VI was ported or that gameplay has been tested on a physical phone.
