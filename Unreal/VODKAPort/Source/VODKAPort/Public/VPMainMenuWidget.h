#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VPMainMenuWidget.generated.h"

UCLASS()
class VODKAPORT_API UVPMainMenuWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;

private:
    UFUNCTION()
    void OnStoryModeClicked();

    UFUNCTION()
    void OnFreeModeClicked();

    UFUNCTION()
    void OnContinueClicked();

    void StartSelectedMode(bool bFreeMode);
};