# AI system status

Updated: 2026-12-30

## Current state
- AIModule and NavigationSystem dependencies are enabled in the UE module.
- No production NPC AIController, Behavior Tree, Blackboard, EQS, perception setup, civilian schedules, police response or wanted-level system has been implemented.
- No navigation mesh or populated AI test area has been validated.

## Next
- Build a small prison guard/civilian AI test area.
- Add NavMesh bounds, AIController and Perception.
- Add simple state-driven patrol/investigate/flee behaviour.
- Add police search/pursuit/lose-sight/return-to-patrol loop and wanted-level manager.
- Profile AI population and perception cost on Android.
