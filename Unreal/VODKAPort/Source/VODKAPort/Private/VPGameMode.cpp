#include "VPGameMode.h"
#include "VPPlayerCharacter.h"
#include "VPPlayerController.h"
#include "VPLeonidaWorld.h"
#include "VPMainMenuWidget.h"
#include "VPCinematicDirector.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

AVPGameMode::AVPGameMode()
{
    DefaultPawnClass = AVPPlayerCharacter::StaticClass();
    PlayerControllerClass = AVPPlayerController::StaticClass();
}

AActor* AVPGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    if (AActor* ExistingStart = Super::ChoosePlayerStart_Implementation(Player))
    {
        return ExistingStart;
    }

    // The starter project intentionally has no binary .umap yet.
    if (GetWorld())
    {
        FVector StartLocation(259125.0f, -3462.5f, 350.0f);
        if (AVPLeonidaWorld* Leonida = Cast<AVPLeonidaWorld>(
            UGameplayStatics::GetActorOfClass(GetWorld(), AVPLeonidaWorld::StaticClass())))
        {
            StartLocation = Leonida->GetViceCityStartLocation();
        }
        return GetWorld()->SpawnActor<APlayerStart>(
            APlayerStart::StaticClass(),
            StartLocation,
            FRotator::ZeroRotator);
    }
    return nullptr;
}

void AVPGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (GetWorld() && !UGameplayStatics::GetActorOfClass(GetWorld(), AVPLeonidaWorld::StaticClass()))
    {
        GetWorld()->SpawnActor<AVPLeonidaWorld>(
            AVPLeonidaWorld::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator);
    }
}

void AVPGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);
    if (!NewPlayer || !GetWorld()) return;

    // Every fresh app launch plays the intro before the main menu.
    AVPCinematicDirector* Director = GetWorld()->SpawnActor<AVPCinematicDirector>();
    if (Director)
    {
        Director->BeginIntro(NewPlayer);
    }
    else
    {
        ShowMainMenu(NewPlayer);
    }
}

void AVPGameMode::ShowMainMenu(APlayerController* NewPlayer)
{
    if (!NewPlayer) return;
    UVPMainMenuWidget* Menu = CreateWidget<UVPMainMenuWidget>(NewPlayer, UVPMainMenuWidget::StaticClass());
    if (!Menu) return;

    Menu->AddToViewport(100);
    FInputModeUIOnly InputMode;
    InputMode.SetWidgetToFocus(Menu->TakeWidget());
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    NewPlayer->SetInputMode(InputMode);
    NewPlayer->SetShowMouseCursor(true);
}
