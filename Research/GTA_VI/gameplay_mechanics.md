# Gameplay mechanics research

## Verified at broad level
- Rockstar's official trailer 2 confirms the Jason/Lucia partnership and a crime story spanning Leonida.
- VGC's Prologue walkthrough describes contextual dialogue, focus/aim, threat/collect interactions, a struggle and branching police escape outcomes.
- PowerPyx's Gone Fishing walkthrough describes a boat-based package pickup, binocular observation, stealth infiltration, crouching, takedowns, combat, a seaplane return and an optional cash pickup.
- These are third-party walkthrough observations, not official engine documentation.

## Mechanics to adapt as actual systems
1. Third-person locomotion, camera-relative movement and contextual interaction.
2. Dialogue/focus target selection with contextual choices.
3. Mission objective state machine and objective HUD.
4. Aiming and threat interaction for mission-specific scripted sequences.
5. QTE/struggle interaction.
6. Police search area and escape branch.
7. Boat and seaplane mission traversal.
8. Stealth: crouch, awareness, takedown and alert state.
9. Binoculars/observation mode.
10. Optional objective tracking and reputation/mission outcome state (only after independently verified).

## Implementation priority
- First milestone: locomotion, interaction, objective state machine, camera control and pause.
- Next: combat/aiming only after touch and gamepad input are tested.
- Police response, reputation, animal observation and NPC schedules remain future work.
