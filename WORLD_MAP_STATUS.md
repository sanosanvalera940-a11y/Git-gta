# Leonida world map status

Updated: 2026-12-30

## Data source and licence
- Source: Open GTA 6 Map, fbritoferreira and contributors.
- Repository: https://github.com/fbritoferreira/gta6
- Licence: CC BY 4.0 for the source project's own map data.
- Attribution and changes: `Unreal/VODKAPort/Content/LeonidaData/ATTRIBUTION.md`.
- Rockstar-owned game map artwork, logos, screenshots and game assets are excluded from that licence and are not copied into the project.

## Imported vector data
- 762 coastline polygons.
- 2,116 coastline rings.
- 30,285 simplified coastline points.
- 6,337 road features across highway, main, minor and street classes.
- 19,128 simplified road points.
- 304 railway features / 757 simplified points.
- 3,496 shallow-water polygons / 53,784 simplified points.
- 10 community district outlines/centres: Vice City, Vice Beach, Gloriana Key, Hamlet, Capri, Key Lento, Watson Bay, Port Gellhorn, Ambrosia and Waning Sands.
- File: `Unreal/VODKAPort/Content/LeonidaData/leonida_vector_map.json`.

## UE implementation
- `AVPLeonidaWorld` reads JSON and rasterizes the coast into a collision-enabled flat land mesh at 50 m grid spacing.
- All four road classes become 3D ribbon meshes; railways have their own mesh layer.
- Shallow-water polygons are rasterized into a separate water mesh; ocean plane and district labels are generated.
- GameMode spawns this actor instead of the old cube blockout.
- World scale: 25 metres per source map unit; source coordinates preserved in the data file.

## Confidence and gaps
- The dataset is a community-produced fan map; it is not Rockstar source geometry and its positional accuracy is not Rockstar-certified.
- The current mesh is flat: no DEM/heightmap or verified elevation data.
- No full 3D FBX/OBJ/GLB/Unreal map was verified as legally reusable.
- Not yet generated: detailed bridges, buildings, interiors, foliage, navmesh, World Partition cells or region-specific landscape assets.
- Grassrivers and Mount Kalaga are confirmed Rockstar region names, but the imported 10-district outline dataset does not establish their separate exact boundaries.
- No Unreal Editor render, compile, Android cook or device test has been performed.

## Next
1. Compile and render the current vector world in UE 5.9.
2. Validate land collision and player movement.
3. Validate all road/rail/shallow-water mesh layers in the UE runtime.
4. Find a correctly georeferenced, redistributable elevation source before building terrain relief.
5. Split the world into tested streaming cells and add original modular environment assets.
