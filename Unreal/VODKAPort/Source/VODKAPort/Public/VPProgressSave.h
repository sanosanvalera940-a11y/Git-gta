#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "VPProgressSave.generated.h"

UCLASS()
class VODKAPORT_API UVPProgressSave : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    FName CurrentMission = NAME_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    TArray<FName> CompletedMissions;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    FVector PlayerLocation = FVector::ZeroVector;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    FRotator PlayerRotation = FRotator::ZeroRotator;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    int32 ActiveObjectiveIndex = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    int32 SaveVersion = 1;
};