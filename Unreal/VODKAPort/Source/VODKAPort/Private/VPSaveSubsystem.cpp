#include "VPSaveSubsystem.h"
#include "VPProgressSave.h"
#include "VPMissionSubsystem.h"
#include "Engine/GameInstance.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

bool UVPSaveSubsystem::SaveCurrentGame(const FString& SlotName, int32 UserIndex)
{
    UVPProgressSave* SaveData = Cast<UVPProgressSave>(
        UGameplayStatics::CreateSaveGameObject(UVPProgressSave::StaticClass()));
    if (!SaveData) return false;

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPMissionSubsystem* Missions = GI->GetSubsystem<UVPMissionSubsystem>())
        {
            SaveData->CurrentMission = Missions->GetCurrentMission();
            SaveData->CompletedMissions = Missions->GetCompletedMissions();
            SaveData->ActiveObjectiveIndex = Missions->GetActiveObjectiveIndex();
        }
    }

    if (UWorld* World = GetWorld())
    {
        if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(World, 0))
        {
            SaveData->PlayerLocation = PlayerPawn->GetActorLocation();
            SaveData->PlayerRotation = PlayerPawn->GetActorRotation();
        }
    }

    return UGameplayStatics::SaveGameToSlot(SaveData, SlotName, UserIndex);
}

bool UVPSaveSubsystem::LoadCurrentGame(const FString& SlotName, int32 UserIndex)
{
    USaveGame* LoadedObject = UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex);
    UVPProgressSave* SaveData = Cast<UVPProgressSave>(LoadedObject);
    if (!SaveData) return false;

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPMissionSubsystem* Missions = GI->GetSubsystem<UVPMissionSubsystem>())
        {
            Missions->RestoreProgress(
                SaveData->CurrentMission,
                SaveData->CompletedMissions,
                SaveData->ActiveObjectiveIndex);
        }
    }

    if (UWorld* World = GetWorld())
    {
        if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(World, 0))
        {
            PlayerPawn->SetActorLocationAndRotation(
                SaveData->PlayerLocation,
                SaveData->PlayerRotation,
                false,
                nullptr,
                ETeleportType::TeleportPhysics);
        }
    }
    return true;
}