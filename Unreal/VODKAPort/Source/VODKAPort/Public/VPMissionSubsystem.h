#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VPMissionSubsystem.generated.h"

UENUM(BlueprintType)
enum class EVPGameMode : uint8
{
    Story UMETA(DisplayName="Story Mode"),
    Free UMETA(DisplayName="Free Mode")
};

UCLASS()
class VODKAPORT_API UVPMissionSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="VODKA|Progression")
    void SelectMode(EVPGameMode NewMode);

    UFUNCTION(BlueprintCallable, Category="VODKA|Progression")
    void StartMission(FName MissionId);

    UFUNCTION(BlueprintCallable, Category="VODKA|Progression")
    void CompleteCurrentMission();

    UFUNCTION(BlueprintPure, Category="VODKA|Progression")
    FName GetCurrentMission() const { return CurrentMission; }

    UFUNCTION(BlueprintPure, Category="VODKA|Progression")
    EVPGameMode GetSelectedMode() const { return SelectedMode; }

private:
    UPROPERTY(VisibleAnywhere, Category="Progress")
    EVPGameMode SelectedMode = EVPGameMode::Story;

    UPROPERTY(VisibleAnywhere, Category="Progress")
    FName CurrentMission = NAME_None;

    UPROPERTY(VisibleAnywhere, Category="Progress")
    TArray<FName> CompletedMissions;
};