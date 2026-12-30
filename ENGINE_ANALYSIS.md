# Engine Analysis

## Current repository
- Engine: Godot 4.8.
- Project: `godot/project.godot`, main scene `res://Main.tscn`.
- Renderer: Godot mobile renderer.
- Logic: GDScript in `godot/main.gd`.
- Android packaging: Godot exported as Android AAR, embedded in Kotlin launcher.
- Build workflow: `.github/workflows/android.yml`.

## Upstream Vodka Continued 1.1.4
- Release targets Windows x64 and Linux x86_64.
- Release notes describe Native and Legacy renderers, PC GPU features DLSS/FSR/XeSS and Windows driver requirements.
- Public release metadata does not prove which engine source/runtime is included or disclose its architecture.
- Engine identity, executable imports, resource formats, loader, physics, animation, AI, audio and threading internals remain unverified until the package/source is retrieved and inspected.

## Android implications
Windows x64 PE binaries are not Android ARM64 native libraries. A compatibility wrapper is not a native port and does not solve renderer/API, dependency, memory, input, asset licensing or platform integration. Viable source-level porting requires authorized source code, build system, dependency licenses and a mobile backend.

Do not assume Unreal Engine or claim engine-specific porting work without binary/source evidence.
