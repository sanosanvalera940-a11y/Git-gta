#include "VPWorldBlockout.h"
#include "VPPlayerCharacter.h"
#include "VPMissionSubsystem.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/GameInstance.h"
#include "UObject/ConstructorHelpers.h"

AVPWorldBlockout::AVPWorldBlockout()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded())
    {
        CubeMesh = CubeAsset.Object;
    }
}

void AVPWorldBlockout::BeginPlay()
{
    Super::BeginPlay();
    BuildDistrict();
}

void AVPWorldBlockout::AddBlock(const FVector& Location, const FVector& Scale)
{
    if (!CubeMesh) return;
    UStaticMeshComponent* Block = NewObject<UStaticMeshComponent>(this);
    if (!Block) return;
    Block->SetStaticMesh(CubeMesh);
    Block->SetMobility(EComponentMobility::Static);
    Block->SetCollisionProfileName(TEXT("BlockAll"));
    Block->SetupAttachment(SceneRoot);
    AddInstanceComponent(Block);
    Block->RegisterComponent();
    Block->SetRelativeLocation(Location);
    Block->SetRelativeScale3D(Scale);
}

void AVPWorldBlockout::AddObjectiveTrigger(FName ObjectiveId, const FVector& Location)
{
    UBoxComponent* Trigger = NewObject<UBoxComponent>(this);
    if (!Trigger) return;
    Trigger->SetupAttachment(SceneRoot);
    Trigger->SetBoxExtent(FVector(135.0f, 135.0f, 140.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionObjectType(ECC_WorldDynamic);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Trigger->SetGenerateOverlapEvents(true);
    Trigger->ComponentTags.Add(ObjectiveId);
    Trigger->SetRelativeLocation(Location);
    AddInstanceComponent(Trigger);
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &AVPWorldBlockout::HandleObjectiveOverlap);
    Trigger->OnComponentEndOverlap.AddDynamic(this, &AVPWorldBlockout::HandleObjectiveEndOverlap);
    Trigger->RegisterComponent();

    // Visible placeholder waypoint. It is deliberately marked as test geometry.
    AddBlock(Location + FVector(0.0f, 0.0f, 85.0f), FVector(0.45f, 0.45f, 0.85f));
}

void AVPWorldBlockout::HandleObjectiveOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!OverlappedComponent || !OtherActor || !OtherActor->IsA(AVPPlayerCharacter::StaticClass())
        || OverlappedComponent->ComponentTags.IsEmpty())
    {
        return;
    }

    const FName ObjectiveId = OverlappedComponent->ComponentTags[0];
    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPMissionSubsystem* Missions = GI->GetSubsystem<UVPMissionSubsystem>())
        {
            if (Missions->GetActiveObjectiveId() == ObjectiveId)
            {
                CurrentObjectiveTrigger = Cast<UBoxComponent>(OverlappedComponent);
                UE_LOG(LogTemp, Log, TEXT("VODKA PORT: press E / square to interact with %s"), *ObjectiveId.ToString());
            }
        }
    }
}

void AVPWorldBlockout::HandleObjectiveEndOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex)
{
    if (CurrentObjectiveTrigger == OverlappedComponent)
    {
        CurrentObjectiveTrigger = nullptr;
    }
}

void AVPWorldBlockout::TryInteract()
{
    if (!CurrentObjectiveTrigger || CurrentObjectiveTrigger->ComponentTags.IsEmpty()) return;
    const FName ObjectiveId = CurrentObjectiveTrigger->ComponentTags[0];

    if (UGameInstance* GI = GetGameInstance())
    {
        if (UVPMissionSubsystem* Missions = GI->GetSubsystem<UVPMissionSubsystem>())
        {
            if (Missions->CompleteObjective(ObjectiveId))
            {
                CurrentObjectiveTrigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                UE_LOG(LogTemp, Log, TEXT("VODKA PORT: objective completed by interaction: %s"), *ObjectiveId.ToString());
                CurrentObjectiveTrigger = nullptr;
            }
        }
    }
}

void AVPWorldBlockout::BuildDistrict()
{
    // Original placeholder district: street grid, low-rise retail, and coastal skyline.
    AddBlock(FVector(0, 0, -30), FVector(70, 70, 0.6f));
    AddBlock(FVector(0, 1200, 180), FVector(8, 90, 3.6f));
    AddBlock(FVector(1200, 1200, 260), FVector(10, 12, 5.2f));
    AddBlock(FVector(-1250, 1200, 210), FVector(9, 14, 4.2f));
    AddBlock(FVector(0, -1200, 140), FVector(7, 18, 2.8f));
    AddBlock(FVector(1800, 0, 220), FVector(12, 8, 4.4f));
    AddBlock(FVector(-1800, 0, 170), FVector(10, 9, 3.4f));
    AddBlock(FVector(0, 2300, 100), FVector(22, 7, 2.0f));
    AddBlock(FVector(0, -2300, 90), FVector(18, 7, 1.8f));

    for (int32 Index = 0; Index < 8; ++Index)
    {
        const float X = -2100.0f + Index * 600.0f;
        AddBlock(FVector(X, 2800, 230), FVector(0.18f, 0.18f, 4.6f));
        AddBlock(FVector(X, 2800, 690), FVector(2.2f, 0.22f, 0.16f));
        AddBlock(FVector(X, 2800, 580), FVector(0.22f, 2.0f, 0.16f));
    }

    // Test route markers are generic blockout checkpoints, not reconstructed GTA VI locations.
    AddObjectiveTrigger(TEXT("CELL_INTERACTION"), FVector(500, 0, 80));
    AddObjectiveTrigger(TEXT("PRISON_ESCORT"), FVector(1000, 700, 80));
    AddObjectiveTrigger(TEXT("COUNSELOR"), FVector(1500, 1400, 80));
    AddObjectiveTrigger(TEXT("ROBBERY_THREAT"), FVector(2200, 1000, 80));
    AddObjectiveTrigger(TEXT("CASH_PICKUP"), FVector(2400, 0, 80));
    AddObjectiveTrigger(TEXT("POLICE_ESCAPE"), FVector(1500, -1000, 80));
    AddObjectiveTrigger(TEXT("COFFEE_SHOP_RETURN"), FVector(500, -1800, 80));

    AddObjectiveTrigger(TEXT("FOLLOW_PLANE"), FVector(-500, 0, 80));
    AddObjectiveTrigger(TEXT("SEARCH_CAMP"), FVector(-1000, -700, 80));
    AddObjectiveTrigger(TEXT("RESCUE_DONNIE"), FVector(-1600, -1300, 80));
    AddObjectiveTrigger(TEXT("BOARD_SEAPLANE"), FVector(-2200, -700, 80));
    AddObjectiveTrigger(TEXT("RETURN_MARINA"), FVector(-2600, 0, 80));
}
