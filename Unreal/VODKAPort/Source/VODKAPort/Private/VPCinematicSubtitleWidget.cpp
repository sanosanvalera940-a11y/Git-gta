#include "VPCinematicSubtitleWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"

void UVPCinematicSubtitleWidget::NativeConstruct()
{
    Super::NativeConstruct();
    if (!WidgetTree || WidgetTree->RootWidget) return;

    UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("SubtitleCanvas"));
    WidgetTree->RootWidget = Canvas;

    SubtitleText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SubtitleText"));
    SubtitleText->SetText(FText::GetEmpty());
    SubtitleText->SetJustification(ETextJustify::Center);
    SubtitleText->SetAutoWrapText(true);
    FSlateFontInfo Font = SubtitleText->GetFont();
    Font.Size = 23;
    SubtitleText->SetFont(Font);
    SubtitleText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    UCanvasPanelSlot* Slot = Canvas->AddChildToCanvas(SubtitleText);
    Slot->SetAnchors(FAnchors(0.08f, 0.78f, 0.92f, 0.94f));
    Slot->SetOffsets(FMargin(12.0f));
    Slot->SetAlignment(FVector2D(0.0f, 0.0f));
}

void UVPCinematicSubtitleWidget::SetLine(const FText& Line)
{
    if (SubtitleText) SubtitleText->SetText(Line);
}