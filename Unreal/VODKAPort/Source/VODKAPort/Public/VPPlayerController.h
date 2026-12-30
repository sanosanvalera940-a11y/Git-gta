#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "VPPlayerController.generated.h"

UCLASS()
class VODKAPORT_API AVPPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AVPPlayerController();

private:
    void Interact();
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
};