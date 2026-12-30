#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VPSaveSubsystem.generated.h"

UCLASS()
class VODKAPORT_API UVPSaveSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="VODKA|Save")
    bool SaveCurrentGame(const FString& SlotName = TEXT("VODKA_PORT_SAVE"), int32 UserIndex = 0);

    UFUNCTION(BlueprintCallable, Category="VODKA|Save")
    bool LoadCurrentGame(const FString& SlotName = TEXT("VODKA_PORT_SAVE"), int32 UserIndex = 0);
};