# Android Porting Status

| Component | Current evidence | Android status | Work required |
|---|---|---|---|
| Original GTA VI executable/runtime | Not present in project; archive not downloaded | Not portable from current materials | Authorized source/runtime required |
| Vodka Continued Windows x64 client | Release metadata only | Not directly compatible with Android | ARM64 port, Android platform layer, graphics backend and dependencies; source access required |
| Original game assets | Not present | Unknown | Authorized asset package and asset-pipeline documentation |
| Godot prototype | Godot 4.8 project in repo | Android export supported and built | Device QA and optimization |
| Kotlin launcher | Android app in repo | Android debug APK builds | Device QA |
| Startup intro.mp4 | Bundled in Android resources per README/workflow | Integrated in APK build | Verify playback on physical devices |
| Touch/gamepad input | Implemented in prototype source | Not fully device-verified | Touch mapping, Bluetooth and DualSense QA |

## Verified build

GitHub Actions run 52714192554 completed successfully. Both jobs succeeded:
- export-godot-aar
- build

The build job verified the local MP4 and embedded AAR, then ran `gradle testDebugUnitTest assembleDebug` and uploaded `vodka-port-debug-apk`.

This proves a debug APK was produced by CI. It does not prove original GTA VI was ported or that the APK was tested on a physical phone.
