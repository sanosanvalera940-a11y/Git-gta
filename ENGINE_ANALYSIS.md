# Engine Analysis

## Findings

### VODKA PORT 0.1 (this repository)
- Engine: Godot 4.8.
- Project entry: `godot/project.godot`, main scene `res://Main.tscn`.
- Renderer configuration: Godot mobile renderer.
- Gameplay: GDScript in `godot/main.gd`, procedural meshes and placeholder NPCs.
- Android integration: Godot project exported as an Android AAR, embedded in a Kotlin launcher app.
- Build: GitHub Actions workflow `.github/workflows/android.yml`.

### Upstream Vodka Continued 1.1.4
- Target package is Windows x64, with a separate Linux x86_64 package.
- Release notes describe a Native renderer and a Legacy renderer, Windows graphics-driver dependencies, DLSS/FSR/XeSS and PC GPU support.
- The release notes do not disclose a complete engine architecture or establish that the game engine source is included in the 37 MiB archive.
- Engine identity and internals remain **unverified** until the archive/source code is actually retrieved and inspected.

## Android port implications

A Windows x64 executable cannot run natively as an Android ARM64 application. A compatibility layer/emulator is not a real native port and does not solve proprietary console game data, graphics APIs, input, memory or licensing. The credible route is an authorized source-level engine port or an authorized Android runtime from the rights holder.

## Required evidence to proceed
1. Retrieved archive and verified SHA-256.
2. Static file inventory and PE/ELF metadata.
3. Source tree and build manifests, if source is provided.
4. Dependency inventory and licenses.
5. Confirmation of rights to port/distribute runtime and game data.
