#include "VPLeonidaWorld.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    constexpr float MapUnitsToCentimeters = 2500.0f; // 25 metres per community-map unit.
    constexpr float LandGridStep = 2.0f;             // 50 m world-space base terrain grid.

    bool ReadRing(const TArray<TSharedPtr<FJsonValue>>& RingJson, TArray<FVector2D>& OutRing)
    {
        OutRing.Reset();
        for (const TSharedPtr<FJsonValue>& PointValue : RingJson)
        {
            if (!PointValue.IsValid() || PointValue->Type != EJson::Array) continue;
            const TArray<TSharedPtr<FJsonValue>>& Pair = PointValue->AsArray();
            if (Pair.Num() < 2 || !Pair[0].IsValid() || !Pair[1].IsValid()) continue;
            OutRing.Add(FVector2D(Pair[0]->AsNumber(), Pair[1]->AsNumber()));
        }
        return OutRing.Num() >= 3;
    }

    void ScanlineIntersections(const TArray<FVector2D>& Ring, float Y, TArray<float>& OutXs)
    {
        OutXs.Reset();
        if (Ring.Num() < 3) return;
        for (int32 I = 0; I < Ring.Num(); ++I)
        {
            const FVector2D& A = Ring[I];
            const FVector2D& B = Ring[(I + 1) % Ring.Num()];
            if ((A.Y <= Y && B.Y > Y) || (B.Y <= Y && A.Y > Y))
            {
                const float T = (Y - A.Y) / (B.Y - A.Y);
                OutXs.Add(A.X + T * (B.X - A.X));
            }
        }
        OutXs.Sort();
    }

    void ApplyIntervals(TArray<uint8>& Mask, int32 Width, int32 Height, int32 Row,
        float MinX, float Step, const TArray<float>& Xs, bool bSet)
    {
        if (Row < 0 || Row >= Height) return;
        for (int32 I = 0; I + 1 < Xs.Num(); I += 2)
        {
            const int32 First = FMath::Clamp(FMath::CeilToInt((Xs[I] - MinX) / Step - 0.5f), 0, Width - 1);
            const int32 Last = FMath::Clamp(FMath::FloorToInt((Xs[I + 1] - MinX) / Step - 0.5f), 0, Width - 1);
            for (int32 X = First; X <= Last; ++X)
            {
                Mask[Row * Width + X] = bSet ? 1 : 0;
            }
        }
    }
}

AVPLeonidaWorld::AVPLeonidaWorld()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    LandMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("LeonidaLand"));
    LandMesh->SetupAttachment(SceneRoot);
    LandMesh->bUseAsyncCooking = true;
    LandMesh->SetCollisionProfileName(TEXT("BlockAll"));

    RoadMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("LeonidaMajorRoads"));
    RoadMesh->SetupAttachment(SceneRoot);
    RoadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    RailwayMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("LeonidaRailways"));
    RailwayMesh->SetupAttachment(SceneRoot);
    RailwayMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    ShallowWaterMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("LeonidaShallowWater"));
    ShallowWaterMesh->SetupAttachment(SceneRoot);
    ShallowWaterMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    OceanPlane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeonidaOcean"));
    OceanPlane->SetupAttachment(SceneRoot);
    OceanPlane->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    OceanPlane->SetRelativeLocation(FVector(0.0f, 0.0f, -75.0f));
    OceanPlane->SetRelativeScale3D(FVector(32000.0f, 32000.0f, 1.0f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneAsset(TEXT("/Engine/BasicShapes/Plane.Plane"));
    if (PlaneAsset.Succeeded()) OceanPlane->SetStaticMesh(PlaneAsset.Object);

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialAsset(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (MaterialAsset.Succeeded())
    {
        BaseMaterial = MaterialAsset.Object;
        LandMesh->SetMaterial(0, BaseMaterial);
        RoadMesh->SetMaterial(0, BaseMaterial);
        RailwayMesh->SetMaterial(0, BaseMaterial);
        ShallowWaterMesh->SetMaterial(0, BaseMaterial);
        OceanPlane->SetMaterial(0, BaseMaterial);
        if (UMaterialInstanceDynamic* OceanMID = UMaterialInstanceDynamic::Create(BaseMaterial, this))
        {
            OceanMID->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.025f, 0.16f, 0.22f, 1.0f));
            OceanPlane->SetMaterial(0, OceanMID);
        }
    }
}

void AVPLeonidaWorld::BeginPlay()
{
    Super::BeginPlay();
    if (!LoadAndBuildVectorWorld())
    {
        UE_LOG(LogTemp, Error, TEXT("VODKA PORT: failed to load CC BY 4.0 Leonida vector data. Check Content/LeonidaData staging."));
    }
}

FVector AVPLeonidaWorld::MapToWorld(float MapX, float MapY, float MinX, float MinY, float MaxX, float MaxY, float Z) const
{
    const float CenterX = (MinX + MaxX) * 0.5f;
    const float CenterY = (MinY + MaxY) * 0.5f;
    return FVector((MapX - CenterX) * MapUnitsToCentimeters, -(MapY - CenterY) * MapUnitsToCentimeters, Z);
}

FVector AVPLeonidaWorld::GetViceCityStartLocation() const
{
    return ViceCityStartLocation;
}

bool AVPLeonidaWorld::LoadAndBuildVectorWorld()
{
    const FString DataPath = FPaths::ProjectContentDir() / TEXT("LeonidaData/leonida_vector_map.json");
    FString JsonText;
    if (!FFileHelper::LoadFileToString(JsonText, *DataPath)) return false;

    TSharedPtr<FJsonObject> Root;
    const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonText);
    if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid()) return false;

    const TSharedPtr<FJsonObject>* BoundsObject = nullptr;
    const TArray<TSharedPtr<FJsonValue>>* LandArray = nullptr;
    const TArray<TSharedPtr<FJsonValue>>* RoadsArray = nullptr;
    const TArray<TSharedPtr<FJsonValue>>* RailsArray = nullptr;
    const TArray<TSharedPtr<FJsonValue>>* SurfaceArray = nullptr;
    const TArray<TSharedPtr<FJsonValue>>* DistrictArray = nullptr;
    if (!Root->TryGetObjectField(TEXT("bounds"), BoundsObject) || !BoundsObject
        || !Root->TryGetArrayField(TEXT("land"), LandArray)
        || !Root->TryGetArrayField(TEXT("roads"), RoadsArray)
        || !Root->TryGetArrayField(TEXT("rails"), RailsArray)
        || !Root->TryGetArrayField(TEXT("surface"), SurfaceArray)
        || !Root->TryGetArrayField(TEXT("districts"), DistrictArray))
    {
        return false;
    }

    const float MinX = static_cast<float>((*BoundsObject)->GetNumberField(TEXT("minX")));
    const float MinY = static_cast<float>((*BoundsObject)->GetNumberField(TEXT("minY")));
    const float MaxX = static_cast<float>((*BoundsObject)->GetNumberField(TEXT("maxX")));
    const float MaxY = static_cast<float>((*BoundsObject)->GetNumberField(TEXT("maxY")));

    const bool bLandBuilt = BuildLand(*LandArray, MinX, MinY, MaxX, MaxY);
    BuildRoadNetwork(*RoadsArray, MinX, MinY, MaxX, MaxY);
    BuildRailways(*RailsArray, MinX, MinY, MaxX, MaxY);
    BuildShallowWater(*SurfaceArray, MinX, MinY, MaxX, MaxY);
    AddDistrictLabels(*DistrictArray, MinX, MinY, MaxX, MaxY);

    UE_LOG(LogTemp, Log, TEXT("VODKA PORT: loaded Leonida vectors (%d land polygons, %d road features, %d railway features, %d shallow-water polygons, %d districts)."),
        LandArray->Num(), RoadsArray->Num(), RailsArray->Num(), SurfaceArray->Num(), DistrictArray->Num());
    return bLandBuilt;
}

bool AVPLeonidaWorld::BuildLand(const TArray<TSharedPtr<FJsonValue>>& Polygons, float MinX, float MinY, float MaxX, float MaxY)
{
    const int32 Width = FMath::CeilToInt((MaxX - MinX) / LandGridStep);
    const int32 Height = FMath::CeilToInt((MaxY - MinY) / LandGridStep);
    if (Width <= 0 || Height <= 0 || Width * Height > 250000) return false;

    TArray<uint8> LandMask;
    LandMask.Init(0, Width * Height);

    for (const TSharedPtr<FJsonValue>& PolygonValue : Polygons)
    {
        if (!PolygonValue.IsValid() || PolygonValue->Type != EJson::Array) continue;
        const TArray<TSharedPtr<FJsonValue>>& RingValues = PolygonValue->AsArray();
        if (RingValues.Num() == 0) continue;

        TArray<TArray<FVector2D>> Rings;
        Rings.SetNum(RingValues.Num());
        bool bValidOuter = false;
        for (int32 RingIndex = 0; RingIndex < RingValues.Num(); ++RingIndex)
        {
            if (!RingValues[RingIndex].IsValid() || RingValues[RingIndex]->Type != EJson::Array) continue;
            bValidOuter |= (RingIndex == 0) && ReadRing(RingValues[RingIndex]->AsArray(), Rings[RingIndex]);
            if (RingIndex > 0) ReadRing(RingValues[RingIndex]->AsArray(), Rings[RingIndex]);
        }
        if (!bValidOuter) continue;

        for (int32 Row = 0; Row < Height; ++Row)
        {
            const float SampleY = MinY + (Row + 0.5f) * LandGridStep;
            TArray<float> Crossings;
            ScanlineIntersections(Rings[0], SampleY, Crossings);
            ApplyIntervals(LandMask, Width, Height, Row, MinX, LandGridStep, Crossings, true);

            for (int32 HoleIndex = 1; HoleIndex < Rings.Num(); ++HoleIndex)
            {
                if (Rings[HoleIndex].Num() < 3) continue;
                ScanlineIntersections(Rings[HoleIndex], SampleY, Crossings);
                ApplyIntervals(LandMask, Width, Height, Row, MinX, LandGridStep, Crossings, false);
            }
        }
    }

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;
    Vertices.Reserve((Width + 1) * (Height + 1));
    Normals.Reserve((Width + 1) * (Height + 1));
    UVs.Reserve((Width + 1) * (Height + 1));
    Colors.Reserve((Width + 1) * (Height + 1));

    for (int32 Row = 0; Row <= Height; ++Row)
    {
        for (int32 Col = 0; Col <= Width; ++Col)
        {
            const float MapX = MinX + Col * LandGridStep;
            const float MapY = MinY + Row * LandGridStep;
            Vertices.Add(MapToWorld(MapX, MapY, MinX, MinY, MaxX, MaxY, 0.0f));
            Normals.Add(FVector::UpVector);
            UVs.Add(FVector2D(static_cast<float>(Col) / Width, static_cast<float>(Row) / Height));
            Colors.Add(FLinearColor(0.18f, 0.31f, 0.19f, 1.0f));
        }
    }

    for (int32 Row = 0; Row < Height; ++Row)
    {
        for (int32 Col = 0; Col < Width; ++Col)
        {
            if (!LandMask[Row * Width + Col]) continue;
            const int32 A = Row * (Width + 1) + Col;
            const int32 B = A + 1;
            const int32 C = A + Width + 1;
            const int32 D = C + 1;
            // Reverse winding because map Y grows south while Unreal Y grows north.
            Triangles.Add(A); Triangles.Add(C); Triangles.Add(B); Triangles.Add(B); Triangles.Add(C); Triangles.Add(D);
        }
    }

    if (Triangles.Num() == 0) return false;
    LandMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, true);
    LandMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    LandMesh->SetCollisionProfileName(TEXT("BlockAll"));

    if (UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(BaseMaterial, this))
    {
        MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.16f, 0.30f, 0.17f, 1.0f));
        LandMesh->SetMaterial(0, MID);
    }
    return true;
}

void AVPLeonidaWorld::BuildRoadNetwork(const TArray<TSharedPtr<FJsonValue>>& Roads, float MinX, float MinY, float MaxX, float MaxY)
{
    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;

    for (const TSharedPtr<FJsonValue>& RoadValue : Roads)
    {
        if (!RoadValue.IsValid() || RoadValue->Type != EJson::Object) continue;
        const TSharedPtr<FJsonObject> RoadObject = RoadValue->AsObject();
        const FString Kind = RoadObject->GetStringField(TEXT("k"));
        const TArray<TSharedPtr<FJsonValue>>* Points = nullptr;
        if (!RoadObject->TryGetArrayField(TEXT("p"), Points) || !Points || Points->Num() < 2) continue;
        const float HalfWidth = (Kind == TEXT("highway") ? 0.36f : Kind == TEXT("main") ? 0.22f : Kind == TEXT("minor") ? 0.16f : 0.12f) * MapUnitsToCentimeters;

        for (int32 I = 0; I + 1 < Points->Num(); ++I)
        {
            const TArray<TSharedPtr<FJsonValue>>& A = (*Points)[I]->AsArray();
            const TArray<TSharedPtr<FJsonValue>>& B = (*Points)[I + 1]->AsArray();
            if (A.Num() < 2 || B.Num() < 2) continue;

            const FVector P0 = MapToWorld(A[0]->AsNumber(), A[1]->AsNumber(), MinX, MinY, MaxX, MaxY, 12.0f);
            const FVector P1 = MapToWorld(B[0]->AsNumber(), B[1]->AsNumber(), MinX, MinY, MaxX, MaxY, 12.0f);
            const FVector2D Direction = FVector2D(P1.X - P0.X, P1.Y - P0.Y).GetSafeNormal();
            if (Direction.IsNearlyZero()) continue;
            const FVector2D Side(-Direction.Y, Direction.X);
            const FVector Offset(Side.X * HalfWidth, Side.Y * HalfWidth, 0.0f);
            const int32 Base = Vertices.Num();
            Vertices.Add(P0 - Offset); Vertices.Add(P0 + Offset); Vertices.Add(P1 - Offset); Vertices.Add(P1 + Offset);
            Normals.Add(FVector::UpVector); Normals.Add(FVector::UpVector); Normals.Add(FVector::UpVector); Normals.Add(FVector::UpVector);
            UVs.Add(FVector2D(0,0)); UVs.Add(FVector2D(1,0)); UVs.Add(FVector2D(0,1)); UVs.Add(FVector2D(1,1));
            Colors.Add(FLinearColor(0.10f,0.10f,0.11f,1)); Colors.Add(FLinearColor(0.10f,0.10f,0.11f,1)); Colors.Add(FLinearColor(0.10f,0.10f,0.11f,1)); Colors.Add(FLinearColor(0.10f,0.10f,0.11f,1));
            Triangles.Add(Base); Triangles.Add(Base + 2); Triangles.Add(Base + 1); Triangles.Add(Base + 1); Triangles.Add(Base + 2); Triangles.Add(Base + 3);
        }
    }

    if (Triangles.Num() > 0)
    {
        RoadMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, false);
        if (UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(BaseMaterial, this))
        {
            MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.11f, 0.11f, 0.12f, 1.0f));
            RoadMesh->SetMaterial(0, MID);
        }
    }
}


void AVPLeonidaWorld::BuildRailways(const TArray<TSharedPtr<FJsonValue>>& Rails, float MinX, float MinY, float MaxX, float MaxY)
{
    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;

    for (const TSharedPtr<FJsonValue>& RailValue : Rails)
    {
        if (!RailValue.IsValid() || RailValue->Type != EJson::Object) continue;
        const TArray<TSharedPtr<FJsonValue>>* Points = nullptr;
        if (!RailValue->AsObject()->TryGetArrayField(TEXT("p"), Points) || !Points || Points->Num() < 2) continue;

        for (int32 I = 0; I + 1 < Points->Num(); ++I)
        {
            const TArray<TSharedPtr<FJsonValue>>& A = (*Points)[I]->AsArray();
            const TArray<TSharedPtr<FJsonValue>>& B = (*Points)[I + 1]->AsArray();
            if (A.Num() < 2 || B.Num() < 2) continue;
            const FVector P0 = MapToWorld(A[0]->AsNumber(), A[1]->AsNumber(), MinX, MinY, MaxX, MaxY, 18.0f);
            const FVector P1 = MapToWorld(B[0]->AsNumber(), B[1]->AsNumber(), MinX, MinY, MaxX, MaxY, 18.0f);
            const FVector2D Direction = FVector2D(P1.X - P0.X, P1.Y - P0.Y).GetSafeNormal();
            if (Direction.IsNearlyZero()) continue;
            const FVector2D Side(-Direction.Y, Direction.X);
            const FVector Offset(Side.X * 95.0f, Side.Y * 95.0f, 0.0f);
            const int32 Base = Vertices.Num();
            Vertices.Add(P0 - Offset); Vertices.Add(P0 + Offset); Vertices.Add(P1 - Offset); Vertices.Add(P1 + Offset);
            for (int32 N = 0; N < 4; ++N) { Normals.Add(FVector::UpVector); Colors.Add(FLinearColor(0.24f,0.23f,0.21f,1)); }
            UVs.Add(FVector2D(0,0)); UVs.Add(FVector2D(1,0)); UVs.Add(FVector2D(0,1)); UVs.Add(FVector2D(1,1));
            Triangles.Add(Base); Triangles.Add(Base + 2); Triangles.Add(Base + 1);
            Triangles.Add(Base + 1); Triangles.Add(Base + 2); Triangles.Add(Base + 3);
        }
    }

    if (Triangles.Num() > 0)
    {
        RailwayMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, false);
        if (UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(BaseMaterial, this))
        {
            MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.28f, 0.26f, 0.23f, 1.0f));
            RailwayMesh->SetMaterial(0, MID);
        }
    }
}

void AVPLeonidaWorld::BuildShallowWater(const TArray<TSharedPtr<FJsonValue>>& Polygons, float MinX, float MinY, float MaxX, float MaxY)
{
    const int32 Width = FMath::CeilToInt((MaxX - MinX) / LandGridStep);
    const int32 Height = FMath::CeilToInt((MaxY - MinY) / LandGridStep);
    if (Width <= 0 || Height <= 0 || Width * Height > 250000) return;

    TArray<uint8> WaterMask;
    WaterMask.Init(0, Width * Height);

    for (const TSharedPtr<FJsonValue>& PolygonValue : Polygons)
    {
        if (!PolygonValue.IsValid() || PolygonValue->Type != EJson::Array) continue;
        const TArray<TSharedPtr<FJsonValue>>& RingValues = PolygonValue->AsArray();
        if (RingValues.Num() == 0) continue;
        TArray<TArray<FVector2D>> Rings;
        Rings.SetNum(RingValues.Num());
        bool bValidOuter = false;
        for (int32 RingIndex = 0; RingIndex < RingValues.Num(); ++RingIndex)
        {
            if (!RingValues[RingIndex].IsValid() || RingValues[RingIndex]->Type != EJson::Array) continue;
            bValidOuter |= (RingIndex == 0) && ReadRing(RingValues[RingIndex]->AsArray(), Rings[RingIndex]);
            if (RingIndex > 0) ReadRing(RingValues[RingIndex]->AsArray(), Rings[RingIndex]);
        }
        if (!bValidOuter) continue;

        for (int32 Row = 0; Row < Height; ++Row)
        {
            const float SampleY = MinY + (Row + 0.5f) * LandGridStep;
            TArray<float> Crossings;
            ScanlineIntersections(Rings[0], SampleY, Crossings);
            ApplyIntervals(WaterMask, Width, Height, Row, MinX, LandGridStep, Crossings, true);
            for (int32 HoleIndex = 1; HoleIndex < Rings.Num(); ++HoleIndex)
            {
                if (Rings[HoleIndex].Num() < 3) continue;
                ScanlineIntersections(Rings[HoleIndex], SampleY, Crossings);
                ApplyIntervals(WaterMask, Width, Height, Row, MinX, LandGridStep, Crossings, false);
            }
        }
    }

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;
    for (int32 Row = 0; Row <= Height; ++Row)
    {
        for (int32 Col = 0; Col <= Width; ++Col)
        {
            Vertices.Add(MapToWorld(MinX + Col * LandGridStep, MinY + Row * LandGridStep, MinX, MinY, MaxX, MaxY, -18.0f));
            Normals.Add(FVector::UpVector);
            UVs.Add(FVector2D(static_cast<float>(Col) / Width, static_cast<float>(Row) / Height));
            Colors.Add(FLinearColor(0.05f, 0.30f, 0.38f, 1.0f));
        }
    }
    for (int32 Row = 0; Row < Height; ++Row)
    {
        for (int32 Col = 0; Col < Width; ++Col)
        {
            if (!WaterMask[Row * Width + Col]) continue;
            const int32 A = Row * (Width + 1) + Col;
            const int32 B = A + 1;
            const int32 C = A + Width + 1;
            const int32 D = C + 1;
            Triangles.Add(A); Triangles.Add(C); Triangles.Add(B);
            Triangles.Add(B); Triangles.Add(C); Triangles.Add(D);
        }
    }
    if (Triangles.Num() > 0)
    {
        ShallowWaterMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, false);
        if (UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(BaseMaterial, this))
        {
            MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.04f, 0.30f, 0.39f, 1.0f));
            ShallowWaterMesh->SetMaterial(0, MID);
        }
    }
}

void AVPLeonidaWorld::AddDistrictLabels(const TArray<TSharedPtr<FJsonValue>>& Districts, float MinX, float MinY, float MaxX, float MaxY)
{
    for (const TSharedPtr<FJsonValue>& DistrictValue : Districts)
    {
        if (!DistrictValue.IsValid() || DistrictValue->Type != EJson::Object) continue;
        const TSharedPtr<FJsonObject> District = DistrictValue->AsObject();
        const FString Name = District->GetStringField(TEXT("n"));
        const float X = static_cast<float>(District->GetNumberField(TEXT("x")));
        const float Y = static_cast<float>(District->GetNumberField(TEXT("y")));

        // Spawn from the actual Vice City centre in the loaded map dataset,
        // rather than relying on a copied world-space constant.
        if (Name.Equals(TEXT("Vice City"), ESearchCase::IgnoreCase))
        {
            ViceCityStartLocation = MapToWorld(X, Y, MinX, MinY, MaxX, MaxY, 350.0f);
        }

        UTextRenderComponent* Label = NewObject<UTextRenderComponent>(this);
        if (!Label) continue;
        Label->SetupAttachment(SceneRoot);
        Label->SetText(FText::FromString(Name));
        Label->SetWorldSize(650.0f);
        Label->SetTextRenderColor(FColor(255, 245, 220));
        Label->SetRelativeLocation(MapToWorld(X, Y, MinX, MinY, MaxX, MaxY, 500.0f));
        Label->RegisterComponent();
    }
}
