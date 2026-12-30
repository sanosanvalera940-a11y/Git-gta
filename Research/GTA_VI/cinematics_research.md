# Cinematics research

## Official reference
Rockstar says Trailer 2 was captured entirely in-game on PS5 and consists of gameplay and cutscenes. Official page: https://www.rockstargames.com/videos/cpys7u21

## Design implications
- Keep cinematic camera work in-engine.
- Use Sequencer for authored shots, camera cuts and animation tracks.
- Preserve actor references and level streaming across transitions.
- Fade through a rendered scene, not a full-screen black state that hides initialization failures.
- Restore player possession, input mode, HUD and camera explicitly after every cinematic.

## Unverified
Exact GTA VI shot lists, camera focal lengths, timing, facial performance and dialogue have not been exhaustively reviewed.
