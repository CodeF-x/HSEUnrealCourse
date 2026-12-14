#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "TimerManager.h"
#include "GuardAIController.generated.h"

class UBehaviorTree;
class UMaterialInterface;
class UMaterialInstanceDynamic;

UCLASS()
class HSEUNREALCOURSE_API AGuardAIController : public AAIController
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "AI")
    void RequestFlee(AActor* Threat);

    UFUNCTION(BlueprintCallable, Category = "Ghost")
    void ApplyTorchExposure(bool bInTorchLight, float DeltaSeconds);

protected:
    virtual void OnPossess(APawn* InPawn) override;
    virtual void OnUnPossess() override;

    UPROPERTY(EditDefaultsOnly, Category = "AI")
    TObjectPtr<UBehaviorTree> GuardTree;

    UPROPERTY(EditDefaultsOnly, Category = "Ghost")
    TObjectPtr<UMaterialInterface> GhostMaterial;

    UPROPERTY(EditDefaultsOnly, Category = "Ghost")
    TObjectPtr<UMaterialInterface> DissolveMaterial;

private:
    void EndFlee();
    void SetGhostMaterial(UMaterialInterface* Material);
    void StartDissolve();
    void UpdateDissolve();

    FTimerHandle FleeTimer;
    FTimerHandle DissolveTimer;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UMaterialInstanceDynamic>> GhostMaterials;

    static constexpr float MaxGhostHealth = 100.0f;
    float GhostHealth = MaxGhostHealth;
    double DissolveStartTime = 0.0;
    bool bIsGhost = false;
    bool bDissolving = false;
};
