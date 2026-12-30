#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Actor.h"
#include "VPWorldBlockout.generated.h"

class UBoxComponent;
class UPrimitiveComponent;

UCLASS()
class VODKAPORT_API AVPWorldBlockout : public AActor
{
    GENERATED_BODY()

public:
    AVPWorldBlockout();
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    void AddBlock(const FVector& Location, const FVector& Scale);
    void AddObjectiveTrigger(FName ObjectiveId, const FVector& Location);
    void BuildDistrict();

    UFUNCTION()
    void HandleObjectiveOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);
};