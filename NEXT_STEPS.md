# Next Steps

## Archive audit blocker
1. Provide the Vodka Continued 1.1.4 ZIP or an accessible official download path.
2. Obtain publisher SHA256SUMS.txt and verify the ZIP hash before extraction.
3. Extract to an isolated directory and generate a recursive file inventory without executing binaries.
4. Inspect PE/ELF headers, imports, manifests, signatures, strings and package metadata statically.
5. Retrieve source archive/repository and review dependency licenses.
6. Confirm rights to use and port the underlying game data/runtime.

## Android work
1. Continue the existing Kotlin/Godot Android prototype, accurately labelled as a prototype.
2. Implement device profiles, render scaling, LOD and profiling instrumentation.
3. Test the combined APK on physical ARM64 phones and Bluetooth/DualSense controllers.
4. Attempt original-runtime porting only if authorized source, dependencies, build tooling and rights are available.

## Acceptance gates
- Publisher checksum matches the archive.
- Static extraction report inventories all files and hashes.
- Engine/runtime identification is supported by source/binary evidence.
- Licenses and platform constraints are documented.
- ARM64 Android build and physical-device launch/gameplay tests pass.
- Performance and thermal claims are supported by reproducible measurements.
