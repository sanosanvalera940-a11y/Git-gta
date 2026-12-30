#include "VPMissionSubsystem.h"
#include "VPSaveSubsystem.h"
#include "Engine/GameInstance.h"

void UVPMissionSubsystem::SelectMode(EVPGameMode NewMode)
{
    SelectedMode = NewMode;
}

void UVPMissionSubsystem::StartMission(FName MissionId)
{
    if (MissionId.IsNone()) return;
    CurrentMission = MissionId;
    ActiveObjectiveIndex = 0;
    BuildObjectiveList(MissionId);
    BroadcastActiveObjective();
}

void UVPMissionSubsystem::BuildObjectiveList(FName MissionId)
{
    CurrentObjectives.Reset();

    auto AddStep = [this](const TCHAR* Id, const TCHAR* Description)
    {
        FVPObjectiveStep Step;
        Step.Id = FName(Id);
        Step.Description = FText::FromString(Description);
        CurrentObjectives.Add(Step);
    };

    if (MissionId == FName(TEXT("PROLOGUE")))
    {
        AddStep(TEXT("CELL_INTERACTION"), TEXT("Talk to a cellmate"));
        AddStep(TEXT("PRISON_ESCORT"), TEXT("Follow the prison guard"));
        AddStep(TEXT("COUNSELOR"), TEXT("Meet the prison counselor"));
        AddStep(TEXT("ROBBERY_THREAT"), TEXT("Aim at the cashier and threaten them"));
        AddStep(TEXT("CASH_PICKUP"), TEXT("Collect the cash from the counter"));
        AddStep(TEXT("POLICE_ESCAPE"), TEXT("Escape the police search area"));
        AddStep(TEXT("COFFEE_SHOP_RETURN"), TEXT("Return to the coffee shop"));
    }
    else if (MissionId == FName(TEXT("GONE_FISHING")))
    {
        AddStep(TEXT("FOLLOW_PLANE"), TEXT("Follow the plane and collect the packages"));
        AddStep(TEXT("SEARCH_CAMP"), TEXT("Search the camp for Donnie"));
        AddStep(TEXT("RESCUE_DONNIE"), TEXT("Find a way into the shack and untie Donnie"));
        AddStep(TEXT("BOARD_SEAPLANE"), TEXT("Get into the seaplane"));
        AddStep(TEXT("RETURN_MARINA"), TEXT("Fly back to Brian's Marina"));
    }
}

bool UVPMissionSubsystem::CompleteObjective(FName ObjectiveId)
{
    if (ObjectiveId.IsNone() || !CurrentObjectives.IsValidIndex(ActiveObjectiveIndex))
    {
        return false;
    }

    FVPObjectiveStep& ActiveStep = CurrentObjectives[ActiveObjectiveIndex];
    if (ActiveStep.Id != ObjectiveId)
    {
        return false;
    }

    ActiveStep.bCompleted = true;
    ++ActiveObjectiveIndex;

    if (ActiveObjectiveIndex >= CurrentObjectives.Num())
    {
        CompletedMissions.AddUnique(CurrentMission);
    }

    BroadcastActiveObjective();

    // Autosave after every completed objective so Continue resumes from the last checkpoint.
    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPSaveSubsystem* Save = GI->GetSubsystem<UVPSaveSubsystem>())
        {
            Save->SaveCurrentGame();
        }
    }
    return true;
}

void UVPMissionSubsystem::CompleteCurrentMission()
{
    if (CurrentMission.IsNone()) return;
    CompletedMissions.AddUnique(CurrentMission);
    CurrentMission = NAME_None;
    CurrentObjectives.Reset();
    ActiveObjectiveIndex = 0;
    BroadcastActiveObjective();
}

FName UVPMissionSubsystem::GetActiveObjectiveId() const
{
    return CurrentObjectives.IsValidIndex(ActiveObjectiveIndex)
        ? CurrentObjectives[ActiveObjectiveIndex].Id
        : NAME_None;
}

FText UVPMissionSubsystem::GetActiveObjectiveText() const
{
    return CurrentObjectives.IsValidIndex(ActiveObjectiveIndex)
        ? CurrentObjectives[ActiveObjectiveIndex].Description
        : FText::GetEmpty();
}

bool UVPMissionSubsystem::IsMissionComplete() const
{
    return !CurrentMission.IsNone() && !CurrentObjectives.IsEmpty()
        && ActiveObjectiveIndex >= CurrentObjectives.Num();
}

void UVPMissionSubsystem::RestoreProgress(FName MissionId, const TArray<FName>& Completed, int32 ObjectiveIndex)
{
    CompletedMissions = Completed;
    CurrentMission = MissionId;
    BuildObjectiveList(MissionId);
    ActiveObjectiveIndex = FMath::Clamp(ObjectiveIndex, 0, CurrentObjectives.Num());
    for (int32 Index = 0; Index < ActiveObjectiveIndex; ++Index)
    {
        CurrentObjectives[Index].bCompleted = true;
    }
    BroadcastActiveObjective();
}

void UVPMissionSubsystem::BroadcastActiveObjective()
{
    OnObjectiveChanged.Broadcast(GetActiveObjectiveId(), GetActiveObjectiveText());
}
