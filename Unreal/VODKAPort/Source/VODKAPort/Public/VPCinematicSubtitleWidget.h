#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VPCinematicSubtitleWidget.generated.h"

class UTextBlock;

UCLASS()
class VODKAPORT_API UVPCinematicSubtitleWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    void SetLine(const FText& Line);

protected:
    virtual void NativeConstruct() override;

private:
    UPROPERTY()
    TObjectPtr<UTextBlock> SubtitleText;
};