#include "VPGameMode.h"
#include "VPPlayerCharacter.h"
#include "VPWorldBlockout.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

AVPGameMode::AVPGameMode()
{
    DefaultPawnClass = AVPPlayerCharacter::StaticClass();
    PlayerControllerClass = APlayerController::StaticClass();
}

void AVPGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (GetWorld() && !UGameplayStatics::GetActorOfClass(GetWorld(), AVPWorldBlockout::StaticClass()))
    {
        GetWorld()->SpawnActor<AVPWorldBlockout>(AVPWorldBlockout::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
    }
}
