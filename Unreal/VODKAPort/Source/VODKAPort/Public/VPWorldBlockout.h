#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Actor.h"
#include "VPWorldBlockout.generated.h"

class USceneComponent;
class UBoxComponent;
class UPrimitiveComponent;

UCLASS()
class VODKAPORT_API AVPWorldBlockout : public AActor
{
    GENERATED_BODY()

public:
    AVPWorldBlockout();
    virtual void BeginPlay() override;
    void TryInteract();

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY()
    TObjectPtr<UBoxComponent> CurrentObjectiveTrigger;

    void AddBlock(const FVector& Location, const FVector& Scale);
    void AddObjectiveTrigger(FName ObjectiveId, const FVector& Location);
    void BuildDistrict();

    UFUNCTION()
    void HandleObjectiveEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

    UFUNCTION()
    void HandleObjectiveOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);
};