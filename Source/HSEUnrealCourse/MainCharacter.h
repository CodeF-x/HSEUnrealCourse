
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MainCharacter.generated.h"

class UInputAction;
class UPointLightComponent;
class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FHWInteractionDelegate);

UCLASS()
class HSEUNREALCOURSE_API AMainCharacter : public ACharacter
{
    GENERATED_BODY()

public:

    AMainCharacter();

    virtual void Tick(float DeltaTime) override;

    virtual void SetupPlayerInputComponent(
        UInputComponent* PlayerInputComponent
    ) override;

    UPROPERTY(BlueprintAssignable, Category = "Interaction")
    FHWInteractionDelegate OnInteraction;

    UPROPERTY(BlueprintReadOnly, Category = "Sprint")
    bool bIsSprinting = false;

    UPROPERTY(BlueprintReadOnly, Category = "Stamina")
    float Stamina = 100.0f;

    UFUNCTION(BlueprintPure, Category = "Torch")
    bool IsTorchLightingPoint(const FVector& Point) const;

    UFUNCTION(BlueprintPure, Category = "Torch")
    bool IsInSafeFireZone() const;

protected:

    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> SprintAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> InteractAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> TorchAction;

    UPROPERTY(VisibleAnywhere, Category = "Torch")
    TObjectPtr<UStaticMeshComponent> TorchMesh;

    UPROPERTY(VisibleAnywhere, Category = "Torch")
    TObjectPtr<UStaticMeshComponent> TorchFlame;

    UPROPERTY(VisibleAnywhere, Category = "Torch")
    TObjectPtr<UPointLightComponent> TorchLight;

    UPROPERTY(EditDefaultsOnly, Category = "Sprint")
    float WalkSpeed = 500.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Sprint")
    float SprintSpeed = 850.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Stamina")
    float MaxStamina = 100.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Stamina")
    float StaminaDrainRate = 25.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Stamina")
    float StaminaRecoveryRate = 15.0f;

private:

    void StartSprint();

    void StopSprint();

    void Interact();

    void ToggleTorch();
    void UpdateTorchLight();

    UFUNCTION()
    void RefillTorch();

    static constexpr float MaxFuel = 30.0f;
    float Fuel = MaxFuel;
    bool bHasTorch = false;
    bool bTorchOn = false;
};
