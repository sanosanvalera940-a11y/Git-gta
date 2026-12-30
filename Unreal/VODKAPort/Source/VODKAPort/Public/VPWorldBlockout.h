#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Actor.h"
#include "VPWorldBlockout.generated.h"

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
    void BuildDistrict();
};
