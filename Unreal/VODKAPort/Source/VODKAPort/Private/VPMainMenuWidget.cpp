#include "VPMainMenuWidget.h"
#include "VPMissionSubsystem.h"
#include "VPObjectiveHUDWidget.h"
#include "VPCinematicDirector.h"
#include "VPSaveSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Border.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"

void UVPMainMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();
    if (!WidgetTree || WidgetTree->RootWidget) return;

    UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
    WidgetTree->RootWidget = Canvas;

    UBorder* Backdrop = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("Backdrop"));
    Backdrop->SetBrushColor(FLinearColor(0.018f, 0.035f, 0.052f, 1.0f));
    UCanvasPanelSlot* BackdropSlot = Canvas->AddChildToCanvas(Backdrop);
    BackdropSlot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
    BackdropSlot->SetOffsets(FMargin(0.0f));

    UVerticalBox* Menu = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Menu"));
    UCanvasPanelSlot* MenuSlot = Canvas->AddChildToCanvas(Menu);
    MenuSlot->SetAnchors(FAnchors(0.5f, 0.5f));
    MenuSlot->SetAlignment(FVector2D(0.5f, 0.5f));
    MenuSlot->SetAutoSize(true);

    UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Title"));
    Title->SetText(FText::FromString(TEXT("VODKA PORT 0.1")));
    FSlateFontInfo TitleFont = Title->GetFont();
    TitleFont.Size = 34;
    Title->SetFont(TitleFont);
    Title->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.28f, 0.52f)));
    Menu->AddChildToVerticalBox(Title);

    UTextBlock* Subtitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Subtitle"));
    Subtitle->SetText(FText::FromString(TEXT("VICE CITY  /  LEONIDA")));
    FSlateFontInfo SubtitleFont = Subtitle->GetFont();
    SubtitleFont.Size = 13;
    Subtitle->SetFont(SubtitleFont);
    Subtitle->SetColorAndOpacity(FSlateColor(FLinearColor(0.72f, 0.82f, 0.88f)));
    Menu->AddChildToVerticalBox(Subtitle);

    UButton* StoryButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("StoryModeButton"));
    UTextBlock* StoryLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StoryModeLabel"));
    StoryLabel->SetText(FText::FromString(TEXT("STORY MODE")));
    StoryButton->AddChild(StoryLabel);
    UVerticalBoxSlot* StorySlot = Menu->AddChildToVerticalBox(StoryButton);
    StorySlot->SetPadding(FMargin(0.0f, 22.0f, 0.0f, 0.0f));
    StoryButton->OnClicked.AddDynamic(this, &UVPMainMenuWidget::OnStoryModeClicked);

    UButton* ContinueButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("ContinueButton"));
    UTextBlock* ContinueLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ContinueLabel"));
    ContinueLabel->SetText(FText::FromString(TEXT("CONTINUE")));
    ContinueButton->AddChild(ContinueLabel);
    UVerticalBoxSlot* ContinueSlot = Menu->AddChildToVerticalBox(ContinueButton);
    ContinueSlot->SetPadding(FMargin(0.0f, 10.0f, 0.0f, 0.0f));
    ContinueButton->SetIsEnabled(UGameplayStatics::DoesSaveGameExist(TEXT("VODKA_PORT_SAVE"), 0));
    ContinueButton->OnClicked.AddDynamic(this, &UVPMainMenuWidget::OnContinueClicked);

    UButton* FreeButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("FreeModeButton"));
    UTextBlock* FreeLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("FREE MODE"));
    FreeLabel->SetText(FText::FromString(TEXT("FREE MODE")));
    FreeButton->AddChild(FreeLabel);
    UVerticalBoxSlot* FreeSlot = Menu->AddChildToVerticalBox(FreeButton);
    FreeSlot->SetPadding(FMargin(0.0f, 10.0f, 0.0f, 0.0f));
    FreeButton->OnClicked.AddDynamic(this, &UVPMainMenuWidget::OnFreeModeClicked);
}

void UVPMainMenuWidget::OnStoryModeClicked()
{
    StartSelectedMode(false);
}

void UVPMainMenuWidget::OnFreeModeClicked()
{
    StartSelectedMode(true);
}

void UVPMainMenuWidget::OnContinueClicked()
{
    APlayerController* PC = GetOwningPlayer();
    if (!PC) return;

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPSaveSubsystem* Save = GI->GetSubsystem<UVPSaveSubsystem>())
        {
            if (!Save->LoadCurrentGame()) return;
        }
        else
        {
            return;
        }
    }

    RemoveFromParent();
    PC->SetInputMode(FInputModeGameOnly());
    PC->SetShowMouseCursor(false);
    PC->SetIgnoreMoveInput(false);
    PC->SetIgnoreLookInput(false);

    if (UVPObjectiveHUDWidget* ObjectiveHUD = CreateWidget<UVPObjectiveHUDWidget>(PC, UVPObjectiveHUDWidget::StaticClass()))
    {
        ObjectiveHUD->AddToViewport(50);
    }
}

void UVPMainMenuWidget::StartSelectedMode(bool bFreeMode)
{
    APlayerController* PC = GetOwningPlayer();
    if (!PC) return;

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPMissionSubsystem* Missions = GI->GetSubsystem<UVPMissionSubsystem>())
        {
            Missions->SelectMode(bFreeMode ? EVPGameMode::Free : EVPGameMode::Story);
            if (bFreeMode)
            {
                Missions->StartMission(FName(TEXT("FREE_ROAM")));
            }
        }
    }

    PC->SetInputMode(FInputModeGameOnly());
    PC->SetShowMouseCursor(false);
    PC->SetIgnoreMoveInput(false);
    PC->SetIgnoreLookInput(false);
    RemoveFromParent();

    if (!bFreeMode)
    {
        // Story Mode always plays Lucia's prison scene before Prologue control begins.
        if (UWorld* World = GetWorld())
        {
            if (AVPCinematicDirector* Director = World->SpawnActor<AVPCinematicDirector>())
            {
                Director->BeginPrologue(PC);
                return;
            }
        }
    }

    if (UVPObjectiveHUDWidget* ObjectiveHUD = CreateWidget<UVPObjectiveHUDWidget>(PC, UVPObjectiveHUDWidget::StaticClass()))
    {
        ObjectiveHUD->AddToViewport(50);
    }
}