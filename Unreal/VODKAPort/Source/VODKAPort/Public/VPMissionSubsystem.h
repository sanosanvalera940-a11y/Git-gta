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

USTRUCT(BlueprintType)
struct FVPObjectiveStep
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Objective")
    FName Id = NAME_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Objective")
    FText Description;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Objective")
    bool bCompleted = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FVPObjectiveChanged, FName, ObjectiveId, FText, Description);

UCLASS()
class VODKAPORT_API UVPMissionSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable, Category="VODKA|Progression")
    FVPObjectiveChanged OnObjectiveChanged;

    UFUNCTION(BlueprintCallable, Category="VODKA|Progression")
    void SelectMode(EVPGameMode NewMode);

    UFUNCTION(BlueprintCallable, Category="VODKA|Progression")
    void StartMission(FName MissionId);

    UFUNCTION(BlueprintCallable, Category="VODKA|Progression")
    bool CompleteObjective(FName ObjectiveId);

    UFUNCTION(BlueprintCallable, Category="VODKA|Progression")
    void CompleteCurrentMission();

    UFUNCTION(BlueprintPure, Category="VODKA|Progression")
    FName GetCurrentMission() const { return CurrentMission; }

    UFUNCTION(BlueprintPure, Category="VODKA|Progression")
    FName GetActiveObjectiveId() const;

    UFUNCTION(BlueprintPure, Category="VODKA|Progression")
    FText GetActiveObjectiveText() const;

    UFUNCTION(BlueprintPure, Category="VODKA|Progression")
    EVPGameMode GetSelectedMode() const { return SelectedMode; }

    UFUNCTION(BlueprintPure, Category="VODKA|Progression")
    bool IsMissionComplete() const;

    int32 GetActiveObjectiveIndex() const { return ActiveObjectiveIndex; }
    const TArray<FName>& GetCompletedMissions() const { return CompletedMissions; }
    void RestoreProgress(FName MissionId, const TArray<FName>& Completed, int32 ObjectiveIndex);

private:
    UPROPERTY(VisibleAnywhere, Category="Progress")
    EVPGameMode SelectedMode = EVPGameMode::Story;

    UPROPERTY(VisibleAnywhere, Category="Progress")
    FName CurrentMission = NAME_None;

    UPROPERTY(VisibleAnywhere, Category="Progress")
    TArray<FName> CompletedMissions;

    UPROPERTY(VisibleAnywhere, Category="Progress")
    TArray<FVPObjectiveStep> CurrentObjectives;

    UPROPERTY(VisibleAnywhere, Category="Progress")
    int32 ActiveObjectiveIndex = 0;

    void BuildObjectiveList(FName MissionId);
    void BroadcastActiveObjective();
};