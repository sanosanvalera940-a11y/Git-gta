#include "VPCinematicDirector.h"
#include "VPCinematicSubtitleWidget.h"
#include "VPMissionSubsystem.h"
#include "VPObjectiveHUDWidget.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AVPCinematicDirector::AVPCinematicDirector()
{
    PrimaryActorTick.bCanEverTick = false;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (Cube.Succeeded()) CubeMesh = Cube.Object;
    if (Sphere.Succeeded()) SphereMesh = Sphere.Object;
    if (Cylinder.Succeeded()) CylinderMesh = Cylinder.Object;
}

void AVPCinematicDirector::BeginIntro(APlayerController* InPlayer)
{
    if (!InPlayer || !GetWorld()) return;
    Player = InPlayer;
    PreviousViewTarget = InPlayer->GetViewTarget();
    bShowingIntro = true;
    Player->SetIgnoreMoveInput(true);
    Player->SetIgnoreLookInput(true);
    Player->SetInputMode(FInputModeGameOnly());

    BuildPrisonSet();
    BuildLuciaPlaceholder();

    CinematicCamera = GetWorld()->SpawnActor<ACameraActor>(
        ACameraActor::StaticClass(), FVector(-480.0f, -620.0f, 190.0f), FRotator(-4.0f, 28.0f, 0.0f));
    if (CinematicCamera) Player->SetViewTargetWithBlend(CinematicCamera, 0.8f);

    SubtitleWidget = CreateWidget<UVPCinematicSubtitleWidget>(Player, UVPCinematicSubtitleWidget::StaticClass());
    if (SubtitleWidget) SubtitleWidget->AddToViewport(200);

    SetSubtitle(TEXT("VODKA PORT 0.1  —  LEONIDA"));
    GetWorldTimerManager().SetTimerForNextTick([this]()
    {
        GetWorldTimerManager().SetTimer(FTimerHandle(), this, &AVPCinematicDirector::IntroShotTwo, 3.0f, false);
    });
    FTimerHandle ShotThreeTimer;
    GetWorldTimerManager().SetTimer(ShotThreeTimer, this, &AVPCinematicDirector::IntroShotThree, 6.0f, false);
    FTimerHandle FinishTimer;
    GetWorldTimerManager().SetTimer(FinishTimer, this, &AVPCinematicDirector::FinishIntro, 9.0f, false);
}

void AVPCinematicDirector::BeginPrologue(APlayerController* InPlayer)
{
    if (!InPlayer || !GetWorld()) return;
    Player = InPlayer;
    PreviousViewTarget = InPlayer->GetViewTarget();
    bShowingIntro = false;
    Player->SetIgnoreMoveInput(true);
    Player->SetIgnoreLookInput(true);
    Player->SetInputMode(FInputModeGameOnly());

    BuildPrisonSet();
    BuildLuciaPlaceholder();

    CinematicCamera = GetWorld()->SpawnActor<ACameraActor>(
        ACameraActor::StaticClass(), FVector(-250.0f, -360.0f, 170.0f), FRotator(-2.0f, 45.0f, 0.0f));
    if (CinematicCamera) Player->SetViewTargetWithBlend(CinematicCamera, 0.7f);

    SubtitleWidget = CreateWidget<UVPCinematicSubtitleWidget>(Player, UVPCinematicSubtitleWidget::StaticClass());
    if (SubtitleWidget) SubtitleWidget->AddToViewport(200);

    SetSubtitle(TEXT("LEONIDA PENITENTIARY"));
    FTimerHandle ShotTwoTimer;
    GetWorldTimerManager().SetTimer(ShotTwoTimer, this, &AVPCinematicDirector::PrologueShotTwo, 2.8f, false);
    FTimerHandle ShotThreeTimer;
    GetWorldTimerManager().SetTimer(ShotThreeTimer, this, &AVPCinematicDirector::PrologueShotThree, 5.6f, false);
    FTimerHandle FinishTimer;
    GetWorldTimerManager().SetTimer(FinishTimer, this, &AVPCinematicDirector::FinishPrologue, 8.5f, false);
}

void AVPCinematicDirector::BuildPrisonSet()
{
    AddSetPiece(FVector(0, 0, -25), FVector(12, 12, 0.5f), CubeMesh);
    AddSetPiece(FVector(0, 620, 190), FVector(12, 0.35f, 4.0f), CubeMesh);
    AddSetPiece(FVector(0, -620, 190), FVector(12, 0.35f, 4.0f), CubeMesh);
    AddSetPiece(FVector(-620, 0, 190), FVector(0.35f, 12, 4.0f), CubeMesh);
    AddSetPiece(FVector(620, 0, 190), FVector(0.35f, 12, 4.0f), CubeMesh);
    for (int32 Index = -4; Index <= 4; ++Index)
    {
        AddSetPiece(FVector(-240.0f + Index * 60.0f, 120.0f, 150.0f), FVector(0.07f, 0.07f, 3.0f), CylinderMesh);
    }
    AddSetPiece(FVector(-120, 260, 45), FVector(2.2f, 0.75f, 0.12f), CubeMesh);
}

void AVPCinematicDirector::BuildLuciaPlaceholder()
{
    // Original low-detail placeholder silhouette; no Rockstar mesh, rig, voice or likeness is used.
    AddSetPiece(FVector(100, 100, 70), FVector(0.55f, 0.35f, 0.9f), CylinderMesh);
    AddSetPiece(FVector(100, 100, 145), FVector(0.34f, 0.34f, 0.34f), SphereMesh);
    AddSetPiece(FVector(92, 100, 176), FVector(0.35f, 0.35f, 0.18f), SphereMesh);
    AddSetPiece(FVector(100, 65, 20), FVector(0.17f, 0.17f, 0.65f), CylinderMesh);
    AddSetPiece(FVector(100, 135, 20), FVector(0.17f, 0.17f, 0.65f), CylinderMesh);
}

void AVPCinematicDirector::AddSetPiece(const FVector& Location, const FVector& Scale, UStaticMesh* Mesh)
{
    if (!Mesh) return;
    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
    if (!Part) return;
    Part->SetStaticMesh(Mesh);
    Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Part->SetupAttachment(GetRootComponent());
    if (!GetRootComponent())
    {
        USceneComponent* Root = NewObject<USceneComponent>(this, TEXT("CinematicRoot"));
        SetRootComponent(Root);
        Root->RegisterComponent();
        Part->SetupAttachment(Root);
    }
    AddInstanceComponent(Part);
    Part->RegisterComponent();
    Part->SetWorldLocation(GetActorLocation() + Location);
    Part->SetWorldScale3D(Scale);
}

void AVPCinematicDirector::SetShot(const FVector& Location, const FRotator& Rotation, float BlendSeconds)
{
    if (CinematicCamera)
    {
        CinematicCamera->SetActorLocationAndRotation(Location, Rotation);
        if (Player) Player->SetViewTargetWithBlend(CinematicCamera, BlendSeconds);
    }
}

void AVPCinematicDirector::SetSubtitle(const FString& Text)
{
    if (SubtitleWidget) SubtitleWidget->SetLine(FText::FromString(Text));
}

void AVPCinematicDirector::IntroShotTwo()
{
    SetShot(FVector(-120.0f, -380.0f, 140.0f), FRotator(-1.0f, 16.0f, 0.0f));
    SetSubtitle(TEXT("A NEW STORY BEGINS IN LEONIDA"));
}

void AVPCinematicDirector::IntroShotThree()
{
    SetShot(FVector(360.0f, -260.0f, 230.0f), FRotator(-8.0f, 155.0f, 0.0f));
    SetSubtitle(TEXT("LUCIA CAMINOS  •  STORY MODE"));
}

void AVPCinematicDirector::FinishIntro()
{
    RestorePlayerView();
    if (UWorld* World = GetWorld())
    {
        if (AVPGameMode* Mode = Cast<AVPGameMode>(UGameplayStatics::GetGameMode(World)))
        {
            Mode->ShowMainMenu(Player);
        }
    }
    SetLifeSpan(1.0f);
}

void AVPCinematicDirector::PrologueShotTwo()
{
    SetShot(FVector(80.0f, -250.0f, 145.0f), FRotator(-4.0f, 30.0f, 0.0f));
    SetSubtitle(TEXT("LUCIA: I NEED TO GET OUT OF HERE."));
}

void AVPCinematicDirector::PrologueShotThree()
{
    SetShot(FVector(260.0f, 40.0f, 180.0f), FRotator(-5.0f, 175.0f, 0.0f));
    SetSubtitle(TEXT("CO WILSON: MOVE ALONG."));
}

void AVPCinematicDirector::FinishPrologue()
{
    RestorePlayerView();
    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPMissionSubsystem* Missions = GI->GetSubsystem<UVPMissionSubsystem>())
        {
            Missions->StartMission(FName(TEXT("PROLOGUE")));
        }
    }
    if (Player)
    {
        Player->SetIgnoreMoveInput(false);
        Player->SetIgnoreLookInput(false);
        if (UVPObjectiveHUDWidget* HUD = CreateWidget<UVPObjectiveHUDWidget>(Player, UVPObjectiveHUDWidget::StaticClass()))
        {
            HUD->AddToViewport(50);
        }
    }
    SetLifeSpan(1.0f);
}

void AVPCinematicDirector::RestorePlayerView()
{
    if (SubtitleWidget) SubtitleWidget->RemoveFromParent();
    if (Player && PreviousViewTarget)
    {
        Player->SetViewTargetWithBlend(PreviousViewTarget, 0.7f);
    }
    if (Player)
    {
        Player->SetIgnoreMoveInput(false);
        Player->SetIgnoreLookInput(false);
    }
    if (CinematicCamera) CinematicCamera->Destroy();
}