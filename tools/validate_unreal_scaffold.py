#!/usr/bin/env python3
"""Structural validation only; this does not compile Unreal C++ or package an APK."""
from pathlib import Path
import json
import sys
import re

root = Path(__file__).resolve().parents[1]
project = root / "Unreal" / "VODKAPort"
uproject = project / "VODKAPort.uproject"

def fail(message: str) -> None:
    print(f"ERROR: {message}", file=sys.stderr)
    raise SystemExit(1)

if not uproject.is_file():
    fail("VODKAPort.uproject is missing")

try:
    data = json.loads(uproject.read_text(encoding="utf-8"))
except Exception as exc:
    fail(f"Invalid .uproject JSON: {exc}")

if data.get("EngineAssociation") != "5.9":
    fail("Expected EngineAssociation 5.9")
if not any(m.get("Name") == "VODKAPort" for m in data.get("Modules", [])):
    fail("VODKAPort runtime module is not declared")

required = [
    "Config/DefaultEngine.ini",
    "Config/DefaultInput.ini",
    "Source/VODKAPort.Target.cs",
    "Source/VODKAPortEditor.Target.cs",
    "Source/VODKAPort/VODKAPort.Build.cs",
    "Source/VODKAPort/VODKAPort.cpp",
    "Source/VODKAPort/Public/VPGameMode.h",
    "Source/VODKAPort/Private/VPGameMode.cpp",
    "Source/VODKAPort/Public/VPPlayerCharacter.h",
    "Source/VODKAPort/Private/VPPlayerCharacter.cpp",
    "Source/VODKAPort/Public/VPWorldBlockout.h",
    "Source/VODKAPort/Private/VPWorldBlockout.cpp",
    "Source/VODKAPort/Public/VPLeonidaWorld.h",
    "Source/VODKAPort/Private/VPLeonidaWorld.cpp",
    "Content/LeonidaData/leonida_vector_map.json",
    "Content/LeonidaData/ATTRIBUTION.md",
    "Source/VODKAPort/Public/VPMissionSubsystem.h",
    "Source/VODKAPort/Private/VPMissionSubsystem.cpp",
    "Source/VODKAPort/Public/VPProgressSave.h",
    "Source/VODKAPort/Public/VPSaveSubsystem.h",
    "Source/VODKAPort/Private/VPSaveSubsystem.cpp",
    "Source/VODKAPort/Public/VPPlayerController.h",
    "Source/VODKAPort/Private/VPPlayerController.cpp",
    "Source/VODKAPort/Public/VPMainMenuWidget.h",
    "Source/VODKAPort/Private/VPMainMenuWidget.cpp",
    "Source/VODKAPort/Public/VPObjectiveHUDWidget.h",
    "Source/VODKAPort/Private/VPObjectiveHUDWidget.cpp",
    "Source/VODKAPort/Public/VPCinematicSubtitleWidget.h",
    "Source/VODKAPort/Private/VPCinematicSubtitleWidget.cpp",
    "Source/VODKAPort/Public/VPCinematicDirector.h",
    "Source/VODKAPort/Private/VPCinematicDirector.cpp",
    "Source/VODKAPort/Public/VPMainMenuWidget.h",
    "Source/VODKAPort/Private/VPMainMenuWidget.cpp",
]
missing = [path for path in required if not (project / path).is_file()]
if missing:
    fail("Missing UE source files: " + ", ".join(missing))

engine_ini = (project / "Config/DefaultEngine.ini").read_text(encoding="utf-8")
input_ini = (project / "Config/DefaultInput.ini").read_text(encoding="utf-8")
if "bBuildForArm64=True" not in engine_ini:
    fail("Android ARM64 packaging is not enabled")
cinematic_cpp = (project / "Source/VODKAPort/Private/VPCinematicDirector.cpp").read_text(encoding="utf-8")
game_mode_cpp = (project / "Source/VODKAPort/Private/VPGameMode.cpp").read_text(encoding="utf-8")
menu_cpp = (project / "Source/VODKAPort/Private/VPMainMenuWidget.cpp").read_text(encoding="utf-8")
if "BeginIntro(NewPlayer)" not in game_mode_cpp or "ShowMainMenu(Player)" not in cinematic_cpp:
    fail("Launch intro cinematic is not wired to the main menu")
if "BeginPrologue(PC)" not in menu_cpp or "StartMission(FName(TEXT(\"PROLOGUE\")))" not in cinematic_cpp:
    fail("Lucia Prologue cinematic is not wired before mission start")
if "IntroShotTwo" not in cinematic_cpp or "PrologueShotThree" not in cinematic_cpp:
    fail("Expected cinematic camera shot sequence is missing")

mission_cpp = (project / "Source/VODKAPort/Private/VPMissionSubsystem.cpp").read_text(encoding="utf-8")
if "SaveCurrentGame()" not in mission_cpp or "OnContinueClicked" not in menu_cpp:
    fail("Objective autosave / Continue flow is missing")
world_cpp = (project / "Source/VODKAPort/Private/VPWorldBlockout.cpp").read_text(encoding="utf-8")
world_header = (project / "Source/VODKAPort/Public/VPWorldBlockout.h").read_text(encoding="utf-8")
if not re.search(r"UFUNCTION\(\)\s+void HandleObjectiveOverlap\s*\(", world_header):
    fail("Objective overlap callback is missing its Unreal reflection declaration")
hud_cpp = (project / "Source/VODKAPort/Private/VPObjectiveHUDWidget.cpp").read_text(encoding="utf-8")
controller_cpp = (project / "Source/VODKAPort/Private/VPPlayerController.cpp").read_text(encoding="utf-8")
if "TryInteract()" not in world_cpp or "OnInteractClicked" not in hud_cpp or "EKeys::Gamepad_FaceButton_Left" not in controller_cpp:
    fail("Contextual touch/gamepad interaction path is missing")
leonida_cpp = (project / "Source/VODKAPort/Private/VPLeonidaWorld.cpp").read_text(encoding="utf-8")
if "AVPLeonidaWorld" not in game_mode_cpp or "AVPWorldBlockout" in game_mode_cpp:
    fail("GameMode is not using the data-driven Leonida map")
if "ProceduralMeshComponent" not in (project / "Source/VODKAPort/VODKAPort.Build.cs").read_text(encoding="utf-8"):
    fail("ProceduralMeshComponent dependency is missing")
if "leonida_vector_map.json" not in leonida_cpp or "CreateMeshSection_LinearColor" not in leonida_cpp:
    fail("Runtime Leonida vector geometry is not wired")
if 'DirectoriesToAlwaysStageAsNonUFS=(Path="Content/LeonidaData")' not in engine_ini:
    fail("Leonida vector data is not staged for Android packaging")

if "bAlwaysShowTouchInterface=True" not in input_ini:
    fail("Android touch interface is not configured to remain visible")

if 'AxisName="MoveForward"' not in input_ini or 'AxisName="Turn"' not in input_ini:
    fail("Basic movement/camera input mappings are missing")

print("UE scaffold structural checks passed.")
print("NOTE: UnrealBuildTool compilation, cooking, Android packaging and device tests are NOT performed by this check.")
