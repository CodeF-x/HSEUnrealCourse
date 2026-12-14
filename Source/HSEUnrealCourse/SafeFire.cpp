#include "SafeFire.h"

#include "Components/BoxComponent.h"
#include "NavAreas/NavArea_Null.h"
#include "NavModifierComponent.h"

ASafeFire::ASafeFire()
{
    Zone = CreateDefaultSubobject<UBoxComponent>(TEXT("Zone"));
    SetRootComponent(Zone);
    Zone->InitBoxExtent(FVector(195, 195, 180));
    Zone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Zone->SetCollisionResponseToAllChannels(ECR_Ignore);
    Zone->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Zone->SetGenerateOverlapEvents(true);
    Zone->SetCanEverAffectNavigation(true);

    NavModifier = CreateDefaultSubobject<UNavModifierComponent>(TEXT("NavModifier"));
    NavModifier->SetAreaClass(UNavArea_Null::StaticClass());
}

bool ASafeFire::ContainsPoint(const FVector& Point) const
{
    const FVector LocalPoint = Zone->GetComponentTransform().InverseTransformPosition(Point);
    const FVector Extent = Zone->GetUnscaledBoxExtent();
    return FMath::Abs(LocalPoint.X) <= Extent.X &&
        FMath::Abs(LocalPoint.Y) <= Extent.Y &&
        FMath::Abs(LocalPoint.Z) <= Extent.Z;
}
