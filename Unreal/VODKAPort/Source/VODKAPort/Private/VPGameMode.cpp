#include "VPGameMode.h"
#include "VPPlayerCharacter.h"
#include "VPWorldBlockout.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

AVPGameMode::AVPGameMode()
{
    DefaultPawnClass = AVPPlayerCharacter::StaticClass();
    PlayerControllerClass = APlayerController::StaticClass();
}

AActor* AVPGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    if (AActor* ExistingStart = Super::ChoosePlayerStart_Implementation(Player))
    {
        return ExistingStart;
    }

    // The starter project intentionally has no binary .umap yet.
    // Supply a deterministic spawn point until an authored level is added.
    if (GetWorld())
    {
        return GetWorld()->SpawnActor<APlayerStart>(
            APlayerStart::StaticClass(),
            FVector(0.0f, 0.0f, 200.0f),
            FRotator::ZeroRotator);
    }
    return nullptr;
}

void AVPGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (GetWorld() && !UGameplayStatics::GetActorOfClass(GetWorld(), AVPWorldBlockout::StaticClass()))
    {
        GetWorld()->SpawnActor<AVPWorldBlockout>(
            AVPWorldBlockout::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator);
    }
}
