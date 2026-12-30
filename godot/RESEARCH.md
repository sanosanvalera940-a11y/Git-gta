# GTA VI — Prologue research notes

Research target: identify the first playable story mission and reconstruct its functional sequence for an original Android adaptation.

## Mission identification

The opening playable story mission is **Prologue** (Mission 01, Chapter 1), with Lucia as the playable protagonist. The next story mission is **Gone Fishing**. This identification is cross-checked against the walkthroughs listed below.

## Reconstructed playable sequence

1. **Opening cinematic / backstory.** The opening establishes the relationship between Jason and Lucia, then transitions to Lucia in Hamlet Correctional.
2. **Prison cell.** Player control begins as Lucia. Turn toward a cellmate, focus/aim at the person with L2, then interact with Cross (X on Xbox). Optional conversations with other inmates are available; guides say only one is required to advance.
3. **Escort through prison.** CO Wilson opens the cell and escorts Lucia through the common area. He pauses for a phone call. The player follows him down the corridor to the counselor's office.
4. **Counselor scene.** Lucia meets counselor Stefanie Gates. The interview triggers a playable flashback.
5. **Coffee-shop / robbery flashback.** Lucia leaves a coffee shop and enters a payday-loan store. In the store, hold L2 to aim at the teller, press Square to threaten, and press Triangle to collect the cash from the counter.
6. **Struggle QTE.** A bystander grabs Lucia. A quick-time struggle follows; the guides describe a button prompt, but the exact full input timing and animation sequence have not been independently frame-reviewed here.
7. **Police pursuit.** Lucia runs from police through the adjoining area/rooftops and a car-mechanics space. X is used for jumping/climbing obstacles in the walkthrough guide. A search-zone indicator is described on the minimap.
8. **Return to coffee shop / scripted arrest.** The mission directs Lucia back toward the coffee shop. The arrest is scripted; one walkthrough explicitly states evasion does not prevent the story outcome. The return is motivated by the child left at the coffee shop, revealed in the closing scene.
9. **Ending.** The counselor framing resumes and the prologue concludes, transitioning to Gone Fishing.

## Control mapping supported by walkthrough sources

| Action | PS5 control reported |
| --- | --- |
| Focus on person / aim | Hold L2 |
| Talk / interact | Cross (×) |
| Threaten teller | Square (□) |
| Collect cash | Triangle (△) |
| Jump / climb | Cross (×) in the pursuit section (contextual prompt) |

Note: contextual controls can differ by interaction and on-screen prompt. Do not treat this table as a complete universal GTA VI control scheme.

## What was and was not directly reviewed

- The YouTube result found is **GTA 6 - Prologue [Full Walkthrough - PS5 4K]** by verified channel GTA Series Videos. Search metadata exposes the title, description, platform, and chapter markers at 0:16, 5:42, 6:40, 10:42, and 16:28.
- The YouTube watch page could not be opened by the research browser, so this work does **not** claim a verified full playback or frame-by-frame viewing of the entire video.
- The event sequence and controls were cross-checked against VGC, PowerPyx, GTABase, GTAnswers, and Push Square walkthrough material.
- Details that require direct footage review (exact dialogue, shot framing, animation timing, precise movement paths, optional dialogue branches, QTE timing, and any route variations) remain unverified and should not be invented.

## Original adaptation scope

The Godot project in this repository uses original primitive 3D geometry, a simplified third-person character, original placeholder NPCs, touch controls, and gamepad actions. It is an independently authored adaptation of the mission's broad functional structure, not a recreation of Rockstar's proprietary assets, exact map, character likenesses, dialogue, cinematics, or source code.

## Sources

- YouTube full walkthrough metadata and chapter markers: https://www.youtube.com/watch?v=Zh6VrJuW_i8
- VGC walkthrough: https://www.videogameschronicle.com/guide/gta-6-prologue-mission-walkthrough/
- PowerPyx walkthrough: https://www.powerpyx.com/gta-6-prologue-walkthrough
- GTABase mission guide: https://www.gtabase.com/missions/gta-6/prologue
- GTAnswers mission walkthrough: https://gtanswers.com/walkthrough/mission-01/
- Push Square walkthrough: https://www.pushsquare.com/guides/gta-6-prologue-walkthrough

## Engine and Android feasibility

Godot 4.8 is selected for the first 3D implementation because the official Android documentation supports Android export, and the engine supports mobile controller input. The official Godot Android library can also be embedded in an existing Kotlin application, but that route requires host-Activity lifecycle integration and an AAR exported from a Godot project. This first iteration is built as a separate Android game package so the existing Kotlin launcher and its local MP4 playback remain intact while the 3D scene is validated.

Relevant official docs:
- Android embedding: https://docs.godotengine.org/en/latest/tutorials/platform/android/embedding_in_android_projects.html
- Gamepad input: https://docs.godotengine.org/en/stable/tutorials/inputs/controllers_gamepads_joysticks.html
- Android export: https://docs.godotengine.org/en/4.5/tutorials/export/exporting_for_android.html
- CLI export: https://docs.godotengine.org/en/4.5/tutorials/editor/command_line_tutorial.html


## Repository implementation status (2026-12-30)

- Added a Godot 4.8 source project under `godot/` with generated 3D prison/store/street blockouts, a third-person CharacterBody3D, camera orbit input, virtual left stick, right-side touch camera look, sprint, jump, contextual interaction, and gamepad action mappings.
- The Prologue flow is represented as eight scene states: prison cell, escort/counselor, robbery, cash pickup, struggle QTE, alley chase, coffee-shop return, and ending. The arrest is scripted on reaching the coffee-shop marker.
- The existing Kotlin launcher remains responsible for playing the committed local `app/src/main/res/raw/intro.mp4`. Its Play and First Mission actions now open `GodotGameActivity`, which hosts the Godot 4.8 project exported as an AAR inside the same Android application.
- The first Godot Android export attempt passed the project initialization/editor validation step but failed because Android SDK package `build-tools/36.1.0` was missing in the CI image. The workflow was updated to install Android platforms 35/36 and build-tools 36.1.0 before exporting.
- The Godot 4.8 AAR export has now succeeded in GitHub Actions and the AAR artifact was inspected: it contains the exported project assets and scene data. The combined Kotlin+Godot APK build was still running at the last status check. No Android device playtest has been performed. The current character/NPCs are capsule placeholders and the environments are blockout geometry, not production art or final animation. The final coffee-shop trigger was moved outside the building collision volume after code inspection to keep the end objective reachable.


## Source discrepancy: police escape segment

The walkthroughs do not describe the escape beat identically. VGC says the chase can branch: being caught ends the playable section, while evading police leads to another playable return-to-coffee-shop segment. PowerPyx describes escape as impossible and says the game transitions back to the counselor framing before the player is sent to the coffee shop. The adaptation therefore separates the alley pursuit, a short counselor interlude, and the final coffee-shop return/arrest. This is an original implementation choice to preserve both reported beats, not a claim that the original uses exactly this state machine.

- The Android workflow now exports a Godot AAR first, then downloads it into the Kotlin app and builds one combined debug APK. This new combined pipeline is awaiting its first successful CI confirmation.


## Additional YouTube and objective verification

Two full-playthrough references were located:
- GTA Series Videos, “GTA 6 - Prologue [Full Walkthrough - PS5 4K]”: https://www.youtube.com/watch?v=Zh6VrJuW_i8
- GosuNoob, “Prologue full walkthrough” (GTAnswers identifies this as an embeddable start-to-finish recording): https://www.youtube.com/watch?v=w52NOPT5FoA

The YouTube watch pages themselves were not playable in the research browser, so I have not claimed to watch either recording end-to-end. GTAnswers exposes timestamped references to GTA Series Videos footage at 7:12 (prison cell), 11:48 (cash pickup), and 12:29 (police search area), and says its GosuNoob recording covers the full Prologue from start to finish. These references were cross-checked against the written VGC and PowerPyx walkthroughs.

## Verified detailed mission flow

1. Opening cinematic establishes Jason and Lucia's history; playable control begins with Lucia at Hamlet Prison.
2. In the cell, turn from the window, focus on a cellmate with L2, and complete one conversation prompt. Optional prisoner interactions may be available.
3. CO Wilson unlocks the cell and escorts Lucia. He pauses in the common area for a phone call; follow him again to the counselor's office.
4. The counselor scene triggers the flashback. The playable location changes to the Payday Loan store, reached from a coffee shop.
5. Aim/focus on the teller with L2, threaten with Square, wait for the cash to be placed within reach, then collect with Triangle.
6. A bystander grabs Lucia; the reported PS5 prompt is Square to break free.
7. Police chase begins. The minimap shows a highlighted search area; use side routes, adjoining roofs, and climbable obstacles. Cross is used for contextual jump/climb.
8. Published guides differ on the chase outcome. VGC describes an optional escape branch, including finding a vehicle; PowerPyx says the chase cannot be escaped and transitions back to the counselor scene. GTAnswers notes published playthroughs can transition at different points.
9. If control returns with a coffee-shop marker, follow it. The dye-pack/arrest event is scripted and cannot be avoided.
10. Closing scenes explain that Lucia left her child Tommy at the coffee shop; police take Lucia into custody and the child is taken into care. The next story mission is Gone Fishing.

Vehicle branch: VGC mentions that a player who evades police may do so on foot or by finding a vehicle. Other consulted guides focus on the on-foot route. The current Godot prototype now includes an optional original low-poly escape car with basic steering, throttle (R2), brake/reverse (L2), and Cross to exit. This is a simplified original mechanic based on the reported optional vehicle branch, not a reproduction of Rockstar's handling.

- The Prologue blockout now includes placeholder NPCs for the cellmate, CO Wilson, counselor, teller, pursuing officer, final officer, and Tommy, plus a simple optional drivable escape car. All remain primitive placeholder models.

## Visual rebuild — 2026-12-30

The initial blockout's flat unlit materials caused the level to render extremely dark and visually empty. This was an implementation defect, not an intentional art direction. The scene now has a procedural sky, ambient fill, a warm directional sun, distance fog, and localized lights. The Prologue locations have been rebuilt as separate visual sets:
- Hamlet cell: concrete enclosure, barred window, two bunks, mattress surfaces, table, cell door, warm overhead light.
- Prison escort corridor/counselor area: barred cell doors, fluorescent ceiling panels, corridor walls, counselor door and desk.
- Payday Loan interior: cashier window, counter, cash-service signage, wall posters, waiting bench and ceiling lights.
- Vice City chase block: asphalt roadway, sidewalks, lane markings, pastel building facades, illuminated windows, palm silhouettes, dumpster, fire escape and area lighting.
- Coffee shop return: street frontage, glazed windows, door, awning, sign and outdoor café furniture.
A live compact radar/minimap HUD now marks the player and current objective and shows approximate distance.

These are newly authored procedural 3D assets and a readable blockout, not Rockstar's original art, exact map geometry, or a finished photorealistic recreation. The current mission logic is still the Prologue adaptation described above. No Android device visual test has yet confirmed the new lighting or touch layout. CI builds were triggered for commits 4c9cd16239b865451a0f481c6c36430797ecbc3a and 25f574cad48470046464b01fe6d6c18fba2e022b; do not treat them as successful until the corresponding workflow runs complete.
