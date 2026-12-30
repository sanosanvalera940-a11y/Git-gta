#include "VPPlayerController.h"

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