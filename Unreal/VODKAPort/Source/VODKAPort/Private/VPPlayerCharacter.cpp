#include "VPPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Controller.h"

AVPPlayerCharacter::AVPPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 92.0f);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->bCanCrouch = true;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;

    // Temporary visible mannequin assembled from engine primitives.
    // It is not the official Lucia/Jason model and will be replaced by original art assets.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));

    auto AddPart = [this](FName PartName, UStaticMesh* Mesh, const FVector& Location, const FVector& Scale)
    {
        if (!Mesh) return;
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(PartName);
        Part->SetupAttachment(GetCapsuleComponent());
        Part->SetStaticMesh(Mesh);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->CastShadow = true;
    };

    if (CylinderAsset.Succeeded())
    {
        AddPart(TEXT("TorsoBlockout"), CylinderAsset.Object, FVector(0, 0, 0), FVector(0.34f, 0.27f, 0.58f));
        AddPart(TEXT("LeftArmBlockout"), CylinderAsset.Object, FVector(0, -38, 4), FVector(0.14f, 0.14f, 0.46f));
        AddPart(TEXT("RightArmBlockout"), CylinderAsset.Object, FVector(0, 38, 4), FVector(0.14f, 0.14f, 0.46f));
        AddPart(TEXT("LeftLegBlockout"), CylinderAsset.Object, FVector(0, -14, -58), FVector(0.16f, 0.16f, 0.58f));
        AddPart(TEXT("RightLegBlockout"), CylinderAsset.Object, FVector(0, 14, -58), FVector(0.16f, 0.16f, 0.58f));
    }
    if (SphereAsset.Succeeded())
    {
        AddPart(TEXT("HeadBlockout"), SphereAsset.Object, FVector(0, 0, 59), FVector(0.32f, 0.32f, 0.34f));
        AddPart(TEXT("HairBlockout"), SphereAsset.Object, FVector(-4, 0, 69), FVector(0.33f, 0.33f, 0.20f));
    }
    if (CubeAsset.Succeeded())
    {
        AddPart(TEXT("HipBlockout"), CubeAsset.Object, FVector(0, 0, -34), FVector(0.30f, 0.27f, 0.20f));
    }

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = DefaultCameraArmLength;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 10.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AVPPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void AVPPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AVPPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AVPPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AVPPlayerCharacter::TurnCamera);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AVPPlayerCharacter::LookCamera);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AVPPlayerCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AVPPlayerCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("Crouch"), IE_Pressed, this, &ACharacter::Crouch);
    PlayerInputComponent->BindAction(TEXT("Crouch"), IE_Released, this, &ACharacter::UnCrouch);
    PlayerInputComponent->BindAction(TEXT("Aim"), IE_Pressed, this, &AVPPlayerCharacter::StartAim);
    PlayerInputComponent->BindAction(TEXT("Aim"), IE_Released, this, &AVPPlayerCharacter::StopAim);
}

void AVPPlayerCharacter::MoveForward(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
}

void AVPPlayerCharacter::MoveRight(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
}

void AVPPlayerCharacter::TurnCamera(float Value)
{
    AddControllerYawInput(Value);
}

void AVPPlayerCharacter::LookCamera(float Value)
{
    AddControllerPitchInput(Value);
}

void AVPPlayerCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AVPPlayerCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AVPPlayerCharacter::StartAim()
{
    if (CameraBoom)
    {
        CameraBoom->TargetArmLength = 220.0f;
    }
}

void AVPPlayerCharacter::StopAim()
{
    if (CameraBoom)
    {
        CameraBoom->TargetArmLength = DefaultCameraArmLength;
    }
}
