#include "VPPlayerController.h"
#include "VPWorldBlockout.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

AVPPlayerController::AVPPlayerController()
{
    bEnableTouchEvents = true;
    bEnableTouchOverEvents = true;
    bShowMouseCursor = false;
}

void AVPPlayerController::BeginPlay()
{
    Super::BeginPlay();
}
void AVPPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (!InputComponent) return;
    InputComponent->BindKey(EKeys::E, IE_Pressed, this, &AVPPlayerController::Interact);
    InputComponent->BindKey(EKeys::Gamepad_FaceButton_Left, IE_Pressed, this, &AVPPlayerController::Interact);
}

void AVPPlayerController::Interact()
{
    if (!GetWorld()) return;
    if (AVPWorldBlockout* World = Cast<AVPWorldBlockout>(
        UGameplayStatics::GetActorOfClass(GetWorld(), AVPWorldBlockout::StaticClass())))
    {
        World->TryInteract();
    }
}
