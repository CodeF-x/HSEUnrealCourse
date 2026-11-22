#include "GuardAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Pawn.h"

void AGuardAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (!InPawn || !GuardTree || !GuardTree->GetBlackboardAsset())
    {
        return;
    }

    UBlackboardComponent* BlackboardComp = nullptr;
    if (UseBlackboard(GuardTree->GetBlackboardAsset(), BlackboardComp))
    {
        BlackboardComp->SetValueAsVector(TEXT("HomeLocation"), InPawn->GetActorLocation());
        RunBehaviorTree(GuardTree);
    }
}

void AGuardAIController::OnUnPossess()
{
    GetWorldTimerManager().ClearTimer(FleeTimer);
    EndFlee();
    Super::OnUnPossess();
}

void AGuardAIController::RequestFlee(AActor* Threat)
{
    APawn* Guard = GetPawn();
    UBlackboardComponent* BlackboardComp = GetBlackboardComponent();

    if (!Guard || !IsValid(Threat) || !BlackboardComp || Guard->GetDistanceTo(Threat) > 1000.f)
    {
        return;
    }

    BlackboardComp->SetValueAsObject(TEXT("ThreatActor"), Threat);
    BlackboardComp->SetValueAsBool(TEXT("IsFleeing"), true);
    GetWorldTimerManager().SetTimer(FleeTimer, this, &AGuardAIController::EndFlee, 4.f);
}

void AGuardAIController::EndFlee()
{
    if (UBlackboardComponent* BlackboardComp = GetBlackboardComponent())
    {
        BlackboardComp->SetValueAsBool(TEXT("IsFleeing"), false);
        BlackboardComp->ClearValue(TEXT("ThreatActor"));
    }
}