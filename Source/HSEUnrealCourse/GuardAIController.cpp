#include "GuardAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BrainComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Pawn.h"
#include "Materials/MaterialInstanceDynamic.h"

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
        bIsGhost = InPawn->ActorHasTag(TEXT("Ghost"));
        bDissolving = false;
        GhostHealth = MaxGhostHealth;
        if (bIsGhost)
        {
            SetGhostMaterial(GhostMaterial);
        }
        BlackboardComp->SetValueAsVector(TEXT("HomeLocation"), InPawn->GetActorLocation());
        RunBehaviorTree(GuardTree);
    }
}

void AGuardAIController::OnUnPossess()
{
    GetWorldTimerManager().ClearTimer(FleeTimer);
    GetWorldTimerManager().ClearTimer(DissolveTimer);
    EndFlee();
    GhostMaterials.Reset();
    Super::OnUnPossess();
}

void AGuardAIController::RequestFlee(AActor* Threat)
{
    APawn* Guard = GetPawn();
    UBlackboardComponent* BlackboardComp = GetBlackboardComponent();

    if (bDissolving || !Guard || !IsValid(Threat) || !BlackboardComp || Guard->GetDistanceTo(Threat) > 1000.f)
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

void AGuardAIController::ApplyTorchExposure(bool bInTorchLight, float DeltaSeconds)
{
    if (!bIsGhost || bDissolving || !GetPawn())
    {
        return;
    }

    if (bInTorchLight)
    {
        GhostHealth = FMath::Max(0.0f, GhostHealth - 25.0f * DeltaSeconds);
    }
    for (UMaterialInstanceDynamic* Material : GhostMaterials)
    {
        Material->SetScalarParameterValue(TEXT("TorchLit"), bInTorchLight ? 1.0f : 0.0f);
        Material->SetScalarParameterValue(TEXT("DamageAmount"), 1.0f - GhostHealth / MaxGhostHealth);
    }
    if (GhostHealth <= 0.0f)
    {
        StartDissolve();
    }
}

void AGuardAIController::SetGhostMaterial(UMaterialInterface* Material)
{
    GhostMaterials.Reset();
    const ACharacter* Guard = Cast<ACharacter>(GetPawn());
    if (!Guard || !Material)
    {
        return;
    }

    USkeletalMeshComponent* Mesh = Guard->GetMesh();
    for (int32 Index = 0; Index < Mesh->GetNumMaterials(); ++Index)
    {
        if (auto* Instance = Mesh->CreateDynamicMaterialInstance(Index, Material))
        {
            GhostMaterials.Add(Instance);
        }
    }
}

void AGuardAIController::StartDissolve()
{
    bDissolving = true;
    StopMovement();
    if (UBrainComponent* Brain = GetBrainComponent())
    {
        Brain->StopLogic(TEXT("Ghost dissolved"));
    }

    if (ACharacter* Guard = Cast<ACharacter>(GetPawn()))
    {
        Guard->GetCharacterMovement()->DisableMovement();
        Guard->SetActorEnableCollision(false);
    }

    SetGhostMaterial(DissolveMaterial);
    DissolveStartTime = GetWorld()->GetTimeSeconds();
    GetWorldTimerManager().SetTimer(DissolveTimer, this, &AGuardAIController::UpdateDissolve, 0.03f, true);
}

void AGuardAIController::UpdateDissolve()
{
    const float Progress = FMath::Clamp(static_cast<float>(GetWorld()->GetTimeSeconds() - DissolveStartTime), 0.0f, 1.0f);
    for (UMaterialInstanceDynamic* Material : GhostMaterials)
    {
        Material->SetScalarParameterValue(TEXT("Dissolve"), FMath::Lerp(-0.01f, 1.01f, Progress));
    }

    if (Progress >= 1.0f)
    {
        GetWorldTimerManager().ClearTimer(DissolveTimer);
        if (APawn* Guard = GetPawn())
        {
            Guard->Destroy();
        }
        Destroy();
    }
}
