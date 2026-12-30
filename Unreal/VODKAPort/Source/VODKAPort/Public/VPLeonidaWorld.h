#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VPLeonidaWorld.generated.h"

class FJsonValue;
class USceneComponent;
class UProceduralMeshComponent;
class UStaticMeshComponent;
class UMaterialInterface;
class UTextRenderComponent;
class UBoxComponent;
class UPrimitiveComponent;
class AActor;

UCLASS()
class VODKAPORT_API AVPLeonidaWorld : public AActor
{
    GENERATED_BODY()

public:
    AVPLeonidaWorld();

    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category="Leonida")
    FVector GetViceCityStartLocation() const;

    UFUNCTION(BlueprintCallable, Category="Leonida|Missions")
    void TryInteract();

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UProceduralMeshComponent> LandMesh;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UProceduralMeshComponent> RoadMesh;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UProceduralMeshComponent> RailwayMesh;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UProceduralMeshComponent> ShallowWaterMesh;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> OceanPlane;

    UPROPERTY()
    TObjectPtr<UMaterialInterface> BaseMaterial;

    // Replaced from the Vice City district centre in the loaded source dataset.
    FVector ViceCityStartLocation = FVector(0.0f, 0.0f, 350.0f);

    UPROPERTY()
    TObjectPtr<UBoxComponent> CurrentObjectiveTrigger;

    UPROPERTY()
    TArray<TObjectPtr<UBoxComponent>> ObjectiveTriggers;

    bool LoadAndBuildVectorWorld();
    bool BuildLand(const TArray<TSharedPtr<FJsonValue>>& Polygons, float MinX, float MinY, float MaxX, float MaxY);
    void BuildRoadNetwork(const TArray<TSharedPtr<FJsonValue>>& Roads, float MinX, float MinY, float MaxX, float MaxY);
    void BuildRailways(const TArray<TSharedPtr<FJsonValue>>& Rails, float MinX, float MinY, float MaxX, float MaxY);
    void BuildShallowWater(const TArray<TSharedPtr<FJsonValue>>& Polygons, float MinX, float MinY, float MaxX, float MaxY);
    void AddDistrictLabels(const TArray<TSharedPtr<FJsonValue>>& Districts, float MinX, float MinY, float MaxX, float MaxY);
    void BuildPrologueRoute();
    void AddObjectiveTrigger(FName ObjectiveId, const FVector& WorldLocation);

    UFUNCTION()
    void HandleObjectiveOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void HandleObjectiveEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
    FVector MapToWorld(float MapX, float MapY, float MinX, float MinY, float MaxX, float MaxY, float Z) const;
};
