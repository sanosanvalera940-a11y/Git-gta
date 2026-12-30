#include "VPWorldBlockout.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"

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

void AVPWorldBlockout::BuildDistrict()
{
    // Original placeholder district: street grid, low-rise retail, and coastal skyline.
    AddBlock(FVector(0, 0, -30), FVector(70, 70, 0.6f)); // ground plane
    AddBlock(FVector(0, 1200, 180), FVector(8, 90, 3.6f)); // road-side block
    AddBlock(FVector(1200, 1200, 260), FVector(10, 12, 5.2f));
    AddBlock(FVector(-1250, 1200, 210), FVector(9, 14, 4.2f));
    AddBlock(FVector(0, -1200, 140), FVector(7, 18, 2.8f));
    AddBlock(FVector(1800, 0, 220), FVector(12, 8, 4.4f));
    AddBlock(FVector(-1800, 0, 170), FVector(10, 9, 3.4f));
    AddBlock(FVector(0, 2300, 100), FVector(22, 7, 2.0f));
    AddBlock(FVector(0, -2300, 90), FVector(18, 7, 1.8f));
    // Simple palm-like silhouettes, intentionally temporary art placeholders.
    for (int32 Index = 0; Index < 8; ++Index)
    {
        const float X = -2100.0f + Index * 600.0f;
        AddBlock(FVector(X, 2800, 230), FVector(0.18f, 0.18f, 4.6f));
        AddBlock(FVector(X, 2800, 690), FVector(2.2f, 0.22f, 0.16f));
        AddBlock(FVector(X, 2800, 580), FVector(0.22f, 2.0f, 0.16f));
    }
}
