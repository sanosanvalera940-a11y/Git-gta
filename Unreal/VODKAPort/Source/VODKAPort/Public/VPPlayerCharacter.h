#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VPPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class VODKAPORT_API AVPPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AVPPlayerCharacter();

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void TurnCamera(float Value);
    void LookCamera(float Value);
    void StartSprint();
    void StopSprint();
    void StartAim();
    void StopAim();
    float WalkSpeed = 420.0f;
    float SprintSpeed = 650.0f;
    float DefaultCameraArmLength = 360.0f;
};