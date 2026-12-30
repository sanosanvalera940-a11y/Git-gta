# Research progress

Updated: 2026-12-30

## Status and evidence labels
- **Official**: Rockstar/Epic first-party pages.
- **Walkthrough cross-check**: independent written mission guides, recorded in the existing `godot/RESEARCH.md`.
- **Unverified**: details not directly inspected in playable footage or not independently corroborated.

## Official GTA VI facts reviewed
- Rockstar's official page states GTA VI is available on PlayStation 5 and Xbox Series X|S (not Android/PC in the reviewed official platform listing).
- Rockstar describes the setting as Vice City and the wider state of Leonida, and describes Jason and Lucia's story as a partnership in a criminal conspiracy.
- Rockstar's official character pages provide biographies for Jason Duval and Lucia Caminos.
- Rockstar's official credits page lists the principal cast.
- Rockstar's Trailer 2 page says the trailer footage was captured entirely in-game from PlayStation 5 and comprised gameplay and cutscenes.

## Video review limitations
- Official Rockstar trailer pages and YouTube metadata were located.
- The browser did not provide full end-to-end playback of all referenced YouTube walkthrough videos. No claim of frame-by-frame viewing is made.
- The existing `godot/RESEARCH.md` contains the Prologue walkthrough cross-check and records its own video access limitations.
- IGN's official guide is referenced by Rockstar's November 2026 announcement, but its walkthrough content was not accessible through the current research browser. No unseen guide content is asserted.

## First chapter
The existing project research identifies Prologue as the first playable story mission and Gone Fishing as the next mission. See `godot/RESEARCH.md` for the reported objective sequence, controls, source conflicts, and confidence limits. This is walkthrough-based research, not direct capture analysis.

## Open research gaps
- Complete mission list and order: not independently verified here.
- Exact dialogue, branching, timing, animation, camera shots and all optional objectives: not frame-reviewed.
- Full map boundaries, coordinates, interiors and district traversal: requires official map/guide access and direct game research.
- Detailed vehicle catalog, physics, police behavior and AI schedules: not yet exhaustively documented.
- Android target is an original adaptation, not an unofficial distribution of Rockstar game content.


## Leonida map dataset research — 2026-12-30
- Found the public `fbritoferreira/gta6` Open GTA 6 Map repository. Its README publishes raw JSON vector datasets for land/coastline, surface polygons, roads, railways, districts, categories and named locations.
- The repository's own LICENSE says its data and original material are CC BY 4.0 and gives the required attribution; it explicitly excludes Rockstar-owned names/logos/game map artwork/screenshots from that licence.
- Inspected the raw data directly: land is 762 polygon features / 2,116 rings / about 31k points; roads are 6,337 LineStrings across street/minor/highway/main; district dataset contains 10 labelled areas.
- For the first mobile runtime pass, retained coastline polygons and only highway/main road classes, simplified with Ramer–Douglas–Peucker (coastline tolerance 0.12 source map units, road tolerance 0.35, district tolerance 0.2). Derived data retains original map coordinates and includes attribution and transformation notes.
- No public, independently verified, licensed FBX/OBJ/GLB/Unreal project containing the full Rockstar 3D world was established in this search. The usable result is vector source data, not a ready-made 3D environment.
- Rockstar's official Leonida printable map is reported available from its GTA VI downloads page, but it is copyrighted artwork; use as visual/geographic reference only, not redistribute or convert into an in-game texture without permission.
- The vector source supplies no elevation/DEM, buildings, interior meshes, collision or authored streaming cells. Current UE generator creates flat land and major-road meshes only. Community positions should be treated as a fan-map reconstruction, not Rockstar-certified coordinates.

### Data sources
- Open GTA 6 Map repository and CC BY 4.0 licence: https://github.com/fbritoferreira/gta6
- Dataset files: https://gta6.fbritoferreira.com/data/land.json ; https://gta6.fbritoferreira.com/data/roads.json ; https://gta6.fbritoferreira.com/data/rails.json ; https://gta6.fbritoferreira.com/data/districts.json
- Official Rockstar GTA VI downloads/media: https://www.rockstargames.com/VI/media
- Independent description of community map and official map references: https://gtadb.gg/map/


## Native Android port access audit — 2026-12-30
- Confirmed against Rockstar's 2026-11-19 launch announcement and its 2026-11-18 platform support article: the officially listed GTA VI platforms are PlayStation 5 and Xbox Series X|S; no Android or PC version is listed in the reviewed platform source.
- Audited the Git-gta repository: no Rockstar source code, original engine build environment, official Android SDK, proprietary game asset package, mission scripts, or porting authorization is present.
- The repository's Kotlin launcher, local MP4, Godot 4.8 adaptation and UE 5.9 scaffold are separate project components; neither engine scaffold is verified as the original game's engine.
- Decision: a genuine native Android port is blocked pending written rights-holder authorization and licensed source/build/assets. This is a public-source audit, not proof that private developer materials cannot exist.
- Added `ORIGINAL_GAME_ACCESS.md`, `PORTING_ROADMAP.md`, `MISSION_PORT_STATUS.md`, and technical research files under `Research/GTA_VI/`.
- Corrected the Unreal structural validator: its previous newline check searched for the literal characters `\\n` instead of matching whitespace. The corrected validator run passed on commit `d4e728839068eccfeed46f526b00d55df424c3c4`.
