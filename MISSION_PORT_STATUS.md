# Mission port status

Updated: 2026-12-30  
Target: original GTA VI campaign  
Overall original mission-port status: **BLOCKED — no licensed original mission scripts or game source supplied.**

## Publicly documented opening sequence

Independent walkthrough sources identify:
1. **Prologue** — opening playable story mission; playable protagonist Lucia.
2. **Gone Fishing** — next mission; playable protagonist Jason.

This is guide-based research, not access to Rockstar's internal mission database. The detailed Prologue sequence, controls, source disagreements and video-review limitations are recorded in `godot/RESEARCH.md` and `Research/GTA_VI/missions_database.md`.

## Existing implementation audit

### Godot 4.8
- Contains an independently authored playable blockout for the broad Prologue beats.
- Includes a prison-cell start, escort/counselor sequence, payday-loan robbery, cash pickup, struggle QTE, alley/police chase, optional simple escape car, coffee-shop return and scripted ending.
- Includes a procedural capsule player/NPCs, generated blockout environment, virtual movement stick, touch camera look and gamepad action mappings.
- The scene does not use Rockstar's mission scripts, models, animations, dialogue, audio, exact level geometry or internal save format.
- The mission is not verified as a faithful one-to-one recreation. Published guides disagree on the police escape branch; this discrepancy is documented in `godot/RESEARCH.md`.
- Android AAR export has succeeded in a previous workflow run; the combined APK/device playtest is not confirmed by this audit.

### Unreal Engine 5.9
- Contains a source-only mission subsystem and cinematic placeholders.
- No Unreal compile, cooked level, Android package or device playtest has been completed.
- The current Leonida vector map is community-derived flat geometry, not the Rockstar world.
- Do not treat the UE code as a transferred original mission.

## Mission evidence rules

Every mission record must include:
- source URL and date checked;
- evidence type: Official, walkthrough cross-check, direct gameplay observation, or unverified;
- playable character;
- objective order and branches;
- start/end/checkpoint conditions;
- control mapping and platform;
- details not independently verified;
- implementation status separate from research status.

Do not invent exact dialogue, cinematic timing, coordinates, or optional objectives where source evidence is unavailable. Do not mark a mission TESTED without a completed in-game test.

## Next lawful step

The original campaign port cannot proceed until Gate 0 in `ORIGINAL_GAME_ACCESS.md` is cleared. If it remains blocked, the current Godot mission must stay labelled as an independent adaptation rather than being promoted as an original GTA VI port.
