#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SafeFire.generated.h"

class UBoxComponent;
class UNavModifierComponent;

UCLASS()
class HSEUNREALCOURSE_API ASafeFire : public AActor
{
    GENERATED_BODY()

public:
    ASafeFire();
    bool ContainsPoint(const FVector& Point) const;

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UBoxComponent> Zone;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UNavModifierComponent> NavModifier;
};
