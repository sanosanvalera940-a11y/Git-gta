# Original GTA VI access audit

Updated: 2026-12-30  
Decision: **BLOCKED — no verified lawful source package or porting authorization in this repository.**

## Official platform facts

- Rockstar announced that Grand Theft Auto VI launched worldwide on **19 November 2026** for **PlayStation 5 and Xbox Series X|S**.
- Rockstar Support's platform article, last updated 18 November 2026, lists PS5 and Xbox Series X|S. It does not list Android or PC.
- Rockstar's official story description identifies Jason and Lucia and the state of Leonida.
- Rockstar's official release material points players to the official guide for walkthrough coverage of the first two chapters.

Primary sources:
- Rockstar launch announcement: https://www.rockstargames.com/newswire/article/39akk424a9oo53/grand-theft-auto-vi-now-available
- Rockstar platform support: https://support.rockstargames.com/articles/4QfG4FmZCf5W1gS8jy4UVT/grand-theft-auto-vi-platform-editions-and-versions
- Official game page: https://www.rockstargames.com/VI
- Take-Two launch announcement: https://www.take2games.com/ir/news/grand-theft-auto-vi-now-available

## Access audit

| Required item | Repository / public official-source finding | Status |
|---|---|---|
| Original game source code | Not present in this repository; no public Rockstar source release identified in the official sources reviewed | BLOCKED |
| Original engine source/build system | Not supplied; no verified official Android engine SDK or source package identified | BLOCKED |
| Original game assets | No licensed Rockstar asset package is present | BLOCKED |
| Mission scripts and internal data | No original mission script/data package is present | BLOCKED |
| Android platform release | Official platform list currently names PS5 and Xbox Series X|S, not Android | BLOCKED |
| Permission to port/distribute | No written Rockstar/Take-Two authorization is recorded in the repository | BLOCKED |
| Public story and walkthrough research | Official pages and independent written guides are available; evidence and uncertainty are recorded in Research/GTA_VI and godot/RESEARCH.md | RESEARCH AVAILABLE |
| Community vector map | Open GTA 6 Map data is present under its CC BY 4.0 terms, with attribution; it is not Rockstar's 3D world | LIMITED DATA AVAILABLE |

This is a bounded public-source and repository audit. It does **not** prove that private developer materials cannot exist or that Rockstar would never grant a licence. It means no such materials or permission have been provided to this project or verified in the reviewed official public sources.

## Existing repository reality

- Kotlin/Jetpack Compose Android launcher.
- Bundled local video: `app/src/main/res/raw/intro.mp4`.
- Godot 4.8 original blockout adaptation, exported as an Android AAR by CI and embedded in the launcher.
- Separate Unreal Engine 5.9 C++ source scaffold and community-derived Leonida vector generator.
- Neither Godot nor UE is established as the original GTA VI engine. Neither contains Rockstar source code or proprietary game assets.
- The Godot mission is an independently authored blockout adaptation. The UE project is source-only and has not been compiled or rendered in UE.

## Technical conclusion

A **genuine native Android port of the original GTA VI is not currently actionable** from the materials in this repository. A port would require, at minimum:

1. Written authorization and a licence covering the proposed Android port and distribution.
2. Access to the original engine source or an officially supported porting SDK/build environment.
3. Licensed original game assets, mission logic, audio and other required content.
4. Platform-specific dependencies and build tools supplied or approved by the rights holder.
5. A reproducible build pipeline, QA access and approval for distribution.

Do not extract assets from a retail console installation, bypass DRM, defeat encryption, circumvent platform protections, or redistribute copyrighted game files. Do not describe the current UE/Godot prototypes as an original port.

## What can continue without misrepresentation

- Maintain the Android launcher and its local MP4 intro.
- Maintain public-source research with explicit confidence labels.
- Preserve the CC BY 4.0 map dataset and attribution, while describing it as community data.
- Keep prototype code only if it is clearly labelled as an independent adaptation and does not claim to be the original GTA VI.
- Prepare a formal rights-holder request for a licence / developer materials if the user obtains a contact or authorization route.

## Reassessment trigger

Change the BLOCKED status only after the project owner supplies verifiable written authorization and a licensed source/asset/SDK package, or Rockstar/Take-Two publishes an official Android porting programme. A retail game purchase alone is not evidence of a right to port or redistribute the game.
