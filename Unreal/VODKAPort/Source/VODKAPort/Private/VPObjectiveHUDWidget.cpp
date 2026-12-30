#include "VPObjectiveHUDWidget.h"
#include "VPMissionSubsystem.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Engine/GameInstance.h"

void UVPObjectiveHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (WidgetTree && !WidgetTree->RootWidget)
    {
        UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("HUDCanvas"));
        WidgetTree->RootWidget = Canvas;

        UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("ObjectivePanel"));
        Panel->SetBrushColor(FLinearColor(0.015f, 0.025f, 0.035f, 0.78f));
        UCanvasPanelSlot* PanelSlot = Canvas->AddChildToCanvas(Panel);
        PanelSlot->SetAnchors(FAnchors(0.03f, 0.04f));
        PanelSlot->SetAlignment(FVector2D(0.0f, 0.0f));
        PanelSlot->SetAutoSize(true);
        Panel->SetPadding(FMargin(16.0f, 10.0f));

        ObjectiveText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ObjectiveText"));
        ObjectiveText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.92f, 0.82f)));
        FSlateFontInfo Font = ObjectiveText->GetFont();
        Font.Size = 18;
        ObjectiveText->SetFont(Font);
        Panel->SetContent(ObjectiveText);
    }

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPMissionSubsystem* Missions = GI->GetSubsystem<UVPMissionSubsystem>())
        {
            Missions->OnObjectiveChanged.AddDynamic(this, &UVPObjectiveHUDWidget::HandleObjectiveChanged);
        }
    }
    RefreshObjective();
}

void UVPObjectiveHUDWidget::NativeDestruct()
{
    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPMissionSubsystem* Missions = GI->GetSubsystem<UVPMissionSubsystem>())
        {
            Missions->OnObjectiveChanged.RemoveDynamic(this, &UVPObjectiveHUDWidget::HandleObjectiveChanged);
        }
    }
    Super::NativeDestruct();
}

void UVPObjectiveHUDWidget::HandleObjectiveChanged(FName ObjectiveId, FText Description)
{
    if (!ObjectiveText) return;
    ObjectiveText->SetText(ObjectiveId.IsNone()
        ? FText::FromString(TEXT("MISSION COMPLETE"))
        : FText::Format(NSLOCTEXT("VODKA", "ObjectiveFormat", "OBJECTIVE  /  {0}"), Description));
}

void UVPObjectiveHUDWidget::RefreshObjective()
{
    if (!ObjectiveText) return;
    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPMissionSubsystem* Missions = GI->GetSubsystem<UVPMissionSubsystem>())
        {
            HandleObjectiveChanged(Missions->GetActiveObjectiveId(), Missions->GetActiveObjectiveText());
        }
    }
}