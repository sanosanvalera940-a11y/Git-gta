#include "VPMissionSubsystem.h"

void UVPMissionSubsystem::SelectMode(EVPGameMode NewMode)
{
    SelectedMode = NewMode;
}

void UVPMissionSubsystem::StartMission(FName MissionId)
{
    if (MissionId.IsNone()) return;
    CurrentMission = MissionId;
}

void UVPMissionSubsystem::CompleteCurrentMission()
{
    if (CurrentMission.IsNone()) return;
    CompletedMissions.AddUnique(CurrentMission);
    CurrentMission = NAME_None;
}
