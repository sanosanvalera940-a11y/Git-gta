# Android adaptation

## Platform facts
Rockstar's official GTA VI page lists PlayStation 5 and Xbox Series X|S. This project is a separate original Android adaptation and is not an official Rockstar Android port.

## UE 5.9 toolchain reference
Epic's UE 5.9 release notes list Android SDK 36 recommended, minimum compile SDK 34, NDK r27c, Build Tools 36.0.0, CMake 3.22.1 and OpenJDK 21.0.3. Confirm exact versions with the installed UE 5.9 Turnkey setup before packaging.

## Rendering decision
Start with Mobile Forward for broad baseline compatibility, then benchmark Mobile Deferred on target devices. Do not enable the experimental desktop renderer as the default shipping path. Vulkan should be enabled only on supported devices, with fallback profiles considered.

## Device constraints
The user's device must be measured for GPU, RAM, thermal limits, Vulkan driver, Android API level and sustained frame rate before selecting a final quality preset. No physical device benchmark has been performed in this session.
