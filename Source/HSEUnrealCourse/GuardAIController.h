#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "TimerManager.h"
#include "GuardAIController.generated.h"

class UBehaviorTree;

UCLASS()
class HSEUNREALCOURSE_API AGuardAIController : public AAIController
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "AI")
    void RequestFlee(AActor* Threat);

protected:
    virtual void OnPossess(APawn* InPawn) override;
    virtual void OnUnPossess() override;

    UPROPERTY(EditDefaultsOnly, Category = "AI")
    TObjectPtr<UBehaviorTree> GuardTree;

private:
    void EndFlee();

    FTimerHandle FleeTimer;
};