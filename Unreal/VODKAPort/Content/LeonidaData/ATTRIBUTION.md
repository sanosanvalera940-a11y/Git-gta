# Leonida vector data attribution

The runtime vector dataset in this directory is derived from **Open GTA 6 Map** by fbritoferreira and contributors:

- Source repository: https://github.com/fbritoferreira/gta6
- Map data: https://gta6.fbritoferreira.com/
- Licence: Creative Commons Attribution 4.0 International (CC BY 4.0)
- Licence text: https://creativecommons.org/licenses/by/4.0/

Required attribution:

> Map data from Open GTA 6 Map (fbritoferreira), CC BY 4.0 — https://github.com/fbritoferreira/gta6

Changes made for VODKA PORT 0.1:
- Retained the source map coordinate system and map bounds.
- Simplified coastline, district and water rings plus road/rail linework to reduce runtime geometry cost.
- Included all four source road classes (`highway`, `main`, `minor`, `street`) with simplified geometry; included railways and shallow-water polygons.
- Converted the source vectors into runtime Unreal Engine procedural land, shallow-water, road and railway meshes.
- Added no Rockstar game files, models, map artwork, screenshots, textures or audio.

The upstream repository explicitly states that its CC BY 4.0 licence does not cover Rockstar Games' names, logos, game map artwork or in-game screenshots. Those assets are not included here.

Important accuracy note: the vectors are community-produced map data. They are not Rockstar's source world geometry, do not provide terrain elevation, building meshes or interior data, and their exact in-game positional accuracy is not independently guaranteed. The current UE generator creates a flat-shaded 3D coastline and major-road layer, not a finished open-world environment.
