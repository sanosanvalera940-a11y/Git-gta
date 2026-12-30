#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VPObjectiveHUDWidget.generated.h"

class UTextBlock;
class UButton;

UCLASS()
class VODKAPORT_API UVPObjectiveHUDWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;

private:
    UPROPERTY()
    TObjectPtr<UTextBlock> ObjectiveText;

    UPROPERTY()
    TObjectPtr<UButton> InteractButton;

    UFUNCTION()
    void HandleObjectiveChanged(FName ObjectiveId, FText Description);

    void RefreshObjective();

    UFUNCTION()
    void OnInteractClicked();
};