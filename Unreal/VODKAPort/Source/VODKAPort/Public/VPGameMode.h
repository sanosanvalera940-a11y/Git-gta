#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VPGameMode.generated.h"

UCLASS()
class VODKAPORT_API AVPGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AVPGameMode();
    virtual void BeginPlay() override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
    virtual void PostLogin(APlayerController* NewPlayer) override;
    void ShowMainMenu(APlayerController* NewPlayer);
};