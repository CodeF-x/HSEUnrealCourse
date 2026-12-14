
#include "MainCharacter.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/Engine.h"
#include "SafeFire.h"
#include "UObject/ConstructorHelpers.h"

AMainCharacter::AMainCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    TorchMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TorchMesh"));
    TorchMesh->SetupAttachment(GetRootComponent());
    TorchMesh->SetRelativeLocation(FVector(44, 35, 0));
    TorchMesh->SetRelativeScale3D(FVector(0.06, 0.06, 0.45));
    TorchMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    TorchMesh->SetVisibility(false);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Handle(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    TorchMesh->SetStaticMesh(Handle.Object);

    TorchFlame = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TorchFlame"));
    TorchFlame->SetupAttachment(GetRootComponent());
    TorchFlame->SetRelativeLocation(FVector(44, 35, 26));
    TorchFlame->SetRelativeScale3D(FVector(0.10, 0.10, 0.18));
    TorchFlame->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    TorchFlame->SetVisibility(false);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> FlameMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    TorchFlame->SetStaticMesh(FlameMesh.Object);

    TorchLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("TorchLight"));
    TorchLight->SetupAttachment(GetRootComponent());
    TorchLight->SetRelativeLocation(FVector(55, 48, 34));
    TorchLight->SetIntensityUnits(ELightUnits::Lumens);
    TorchLight->SetLightColor(FLinearColor(1.0f, 0.58f, 0.32f));
    TorchLight->SetVisibility(false);
}

void AMainCharacter::BeginPlay()
{
    Super::BeginPlay();

    Stamina = MaxStamina;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    bHasTorch = static_cast<bool>(TActorIterator<ASafeFire>(GetWorld()));
    TorchMesh->SetVisibility(bHasTorch);
    OnInteraction.AddDynamic(this, &AMainCharacter::RefillTorch);
}

void AMainCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (bTorchOn)
    {
        Fuel = FMath::Max(0.0f, Fuel - DeltaTime);
        bTorchOn = Fuel > 0.0f;
        UpdateTorchLight();
    }


    if (bIsSprinting)
    {
        Stamina -= StaminaDrainRate * DeltaTime;

        Stamina = FMath::Max(Stamina, 0.0f);

        if (Stamina <= 0.0f)
        {
            StopSprint();
        }
    }
    else
    {
        Stamina += StaminaRecoveryRate * DeltaTime;

        Stamina = FMath::Min(Stamina, MaxStamina);
    }

    if (IsLocallyControlled() && GEngine)
    {
        FString StaminaText = FString::Printf(
            TEXT("Stamina: %.0f / %.0f"),
            Stamina,
            MaxStamina
        );
        if (bHasTorch)
        {
            StaminaText += FString::Printf(TEXT(" | Torch: %.0f%%"), 100.0f * Fuel / MaxFuel);
        }

        GEngine->AddOnScreenDebugMessage(
            12345,
            0.0f,
            FColor::Cyan,
            StaminaText
        );
    }
}

void AMainCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent
)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UEnhancedInputComponent* EnhancedInput =
        Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!EnhancedInput)
    {
        return;
    }

    if (TorchAction)
    {
        EnhancedInput->BindAction(TorchAction.Get(), ETriggerEvent::Started, this, &AMainCharacter::ToggleTorch);
    }

    if (SprintAction)
    {
        EnhancedInput->BindAction(
            SprintAction.Get(),
            ETriggerEvent::Started,
            this,
            &AMainCharacter::StartSprint
        );

        EnhancedInput->BindAction(
            SprintAction.Get(),
            ETriggerEvent::Completed,
            this,
            &AMainCharacter::StopSprint
        );

        EnhancedInput->BindAction(
            SprintAction.Get(),
            ETriggerEvent::Canceled,
            this,
            &AMainCharacter::StopSprint
        );
    }

    if (InteractAction)
    {
        EnhancedInput->BindAction(
            InteractAction.Get(),
            ETriggerEvent::Started,
            this,
            &AMainCharacter::Interact
        );
    }
}

void AMainCharacter::StartSprint()
{
    if (Stamina > 0.0f && !bIsSprinting)
    {
        bIsSprinting = true;

        GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
    }
}

void AMainCharacter::StopSprint()
{
    bIsSprinting = false;

    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AMainCharacter::Interact()
{
    OnInteraction.Broadcast();
}

void AMainCharacter::ToggleTorch()
{
    if (bHasTorch && Fuel > 0.0f)
    {
        bTorchOn = !bTorchOn;
        UpdateTorchLight();
    }
}

void AMainCharacter::UpdateTorchLight()
{
    const float Fraction = Fuel / MaxFuel;
    TorchLight->SetVisibility(bTorchOn);
    TorchFlame->SetVisibility(bTorchOn);
    TorchLight->SetAttenuationRadius(FMath::Lerp(180.0f, 650.0f, Fraction));
    TorchLight->SetIntensity(FMath::Lerp(100.0f, 2000.0f, Fraction));
}

bool AMainCharacter::IsTorchLightingPoint(const FVector& Point) const
{
    return bTorchOn &&
        FVector::DistSquared(TorchLight->GetComponentLocation(), Point) <=
        FMath::Square(TorchLight->AttenuationRadius);
}

bool AMainCharacter::IsInSafeFireZone() const
{
    for (TActorIterator<ASafeFire> Fire(GetWorld()); Fire; ++Fire)
    {
        if (Fire->ContainsPoint(GetActorLocation()))
        {
            return true;
        }
    }

    return false;
}

void AMainCharacter::RefillTorch()
{
    if (bHasTorch && IsInSafeFireZone())
    {
        Fuel = MaxFuel;
        UpdateTorchLight();
    }
}
