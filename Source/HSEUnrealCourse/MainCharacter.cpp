
#include "MainCharacter.h"

#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/Engine.h"

AMainCharacter::AMainCharacter()
{
    PrimaryActorTick.bCanEverTick = true; 
}

void AMainCharacter::BeginPlay()
{
    Super::BeginPlay();

    Stamina = MaxStamina;

    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AMainCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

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
