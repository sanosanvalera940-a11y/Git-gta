#!/usr/bin/env python3
"""Validate the imported CC BY 4.0 Leonida vectors and UE runtime map wiring."""
from pathlib import Path
import json
import sys

ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT / "Unreal" / "VODKAPort"
DATA_PATH = PROJECT / "Content" / "LeonidaData" / "leonida_vector_map.json"

def fail(message: str) -> None:
    print(f"ERROR: {message}", file=sys.stderr)
    raise SystemExit(1)

if not DATA_PATH.is_file():
    fail("Leonida vector dataset is missing")

try:
    data = json.loads(DATA_PATH.read_text(encoding="utf-8"))
except Exception as exc:
    fail(f"Invalid Leonida vector JSON: {exc}")

if data.get("license") != "CC BY 4.0" or "fbritoferreira" not in data.get("attribution", ""):
    fail("CC BY 4.0 attribution is missing")
if data.get("sourceRepository") != "https://github.com/fbritoferreira/gta6":
    fail("Original map-data source URL is missing")

bounds = data.get("bounds", {})
if not all(k in bounds for k in ("minX", "minY", "maxX", "maxY")):
    fail("Map bounds are incomplete")
if not (bounds["minX"] < bounds["maxX"] and bounds["minY"] < bounds["maxY"]):
    fail("Map bounds are invalid")

land = data.get("land", [])
roads = data.get("roads", [])
districts = data.get("districts", [])
if len(land) < 700:
    fail(f"Expected at least 700 coastline polygons, found {len(land)}")
if len(roads) < 6000:
    fail(f"Expected the full community road layer, found {len(roads)}")
rails = data.get("rails", [])
surface = data.get("surface", [])
if len(rails) < 300:
    fail(f"Expected railway features, found {len(rails)}")
if len(surface) < 3000:
    fail(f"Expected shallow-water polygons, found {len(surface)}")
if len(districts) < 10:
    fail(f"Expected district outlines/labels, found {len(districts)}")

point_count = 0
for polygon_index, polygon in enumerate(land):
    if not polygon or len(polygon[0]) < 3:
        fail(f"Invalid outer coastline ring in polygon {polygon_index}")
    for ring in polygon:
        if len(ring) < 3:
            fail(f"Invalid coastline ring in polygon {polygon_index}")
        for point in ring:
            if len(point) != 2 or not all(isinstance(v, (int, float)) for v in point):
                fail("Invalid coastline coordinate")
            x, y = point
            if not (bounds["minX"] - 1 <= x <= bounds["maxX"] + 1 and bounds["minY"] - 1 <= y <= bounds["maxY"] + 1):
                fail("Coastline coordinate lies outside map bounds")
            point_count += 1

for polygon_index, polygon in enumerate(surface):
    if not polygon or len(polygon[0]) < 3:
        fail(f"Invalid shallow-water polygon {polygon_index}")
    for ring in polygon:
        if len(ring) < 3:
            fail(f"Invalid shallow-water ring in polygon {polygon_index}")

rail_points = 0
for rail in rails:
    if len(rail.get("p", [])) < 2:
        fail("Railway feature has fewer than two points")
    rail_points += len(rail["p"])

road_points = 0
for road in roads:
    if road.get("k") not in ("highway", "main", "minor", "street"):
        fail("Unexpected road class in mobile dataset")
    if len(road.get("p", [])) < 2:
        fail("Road feature has fewer than two points")
    road_points += len(road["p"])

required_regions = {"Vice City", "Vice Beach", "Gloriana Key", "Hamlet", "Capri", "Key Lento", "Watson Bay", "Port Gellhorn", "Ambrosia", "Waning Sands"}
if not required_regions.issubset({d.get("n") for d in districts}):
    fail("One or more source district labels are missing")

uproject = json.loads((PROJECT / "VODKAPort.uproject").read_text(encoding="utf-8"))
if not any(p.get("Name") == "ProceduralMeshComponent" and p.get("Enabled") for p in uproject.get("Plugins", [])):
    fail("ProceduralMeshComponent plugin is not enabled")

build_cs = (PROJECT / "Source/VODKAPort/VODKAPort.Build.cs").read_text(encoding="utf-8")
if "ProceduralMeshComponent" not in build_cs or '"Json"' not in build_cs:
    fail("Procedural mesh / JSON modules are not linked")

game_mode = (PROJECT / "Source/VODKAPort/Private/VPGameMode.cpp").read_text(encoding="utf-8")
world_cpp = (PROJECT / "Source/VODKAPort/Private/VPLeonidaWorld.cpp").read_text(encoding="utf-8")
engine_ini = (PROJECT / "Config/DefaultEngine.ini").read_text(encoding="utf-8")
if "AVPLeonidaWorld" not in game_mode or "AVPWorldBlockout" in game_mode:
    fail("GameMode is not spawning the vector Leonida world")
if "ViceCityStartLocation = MapToWorld(X, Y" not in world_cpp:
    fail("Vice City spawn is not derived from the loaded district centre")
if "259125.0f" in game_mode or "259125.0f" in world_cpp:
    fail("A hardcoded Vice City world-space spawn coordinate remains")
for token in ("leonida_vector_map.json", "BuildLand(", "BuildRoadNetwork(", "BuildRailways(", "BuildShallowWater(", "CreateMeshSection_LinearColor"):
    if token not in world_cpp:
        fail(f"Runtime 3D world generator missing: {token}")
if 'DirectoriesToAlwaysStageAsNonUFS=(Path="Content/LeonidaData")' not in engine_ini:
    fail("Leonida vector data is not staged for packaged builds")

print(f"Leonida data validation passed: {len(land)} land polygons / {point_count} points, {len(roads)} road features / {road_points} points, {len(rails)} railways / {rail_points} points, {len(surface)} shallow-water polygons, {len(districts)} districts.")
print("This validates vector data and source wiring only; it does NOT compile Unreal, generate heightmaps, cook assets or test Android.")
