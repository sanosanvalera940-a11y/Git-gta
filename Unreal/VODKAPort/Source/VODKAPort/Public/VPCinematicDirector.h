#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VPCinematicDirector.generated.h"

class APlayerController;
class AActor;
class ACameraActor;
class UVPCinematicSubtitleWidget;
class UStaticMesh;
class USceneComponent;

UCLASS()
class VODKAPORT_API AVPCinematicDirector : public AActor
{
    GENERATED_BODY()

public:
    AVPCinematicDirector();
    void BeginIntro(APlayerController* InPlayer);
    void BeginPrologue(APlayerController* InPlayer);

private:
    UPROPERTY()
    TObjectPtr<APlayerController> Player;

    UPROPERTY()
    TObjectPtr<AActor> PreviousViewTarget;

    UPROPERTY()
    TObjectPtr<ACameraActor> CinematicCamera;

    UPROPERTY()
    TObjectPtr<UVPCinematicSubtitleWidget> SubtitleWidget;

    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> SphereMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CylinderMesh;

    bool bShowingIntro = false;

    void BuildPrisonSet();
    void BuildLuciaPlaceholder();
    void AddSetPiece(const FVector& Location, const FVector& Scale, UStaticMesh* Mesh);
    void SetShot(const FVector& Location, const FRotator& Rotation, float BlendSeconds = 0.8f);
    void SetSubtitle(const FString& Text);
    void IntroShotTwo();
    void IntroShotThree();
    void FinishIntro();
    void PrologueShotTwo();
    void PrologueShotThree();
    void FinishPrologue();
    void RestorePlayerView();
};