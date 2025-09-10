// Copyright Pablo Exposito Palomo.


#include "Projectile/LLProjectileInstant.h"

#include "NiagaraComponent.h"

void ALLProjectileInstant::SetHitLocation(const FVector& HitLocation) const
{
    TrailComponent->SetFloatParameter(TEXT("User.RibbonLifeTime"), 2.5f);
    TrailComponent->SetVectorParameter(TEXT("User.Hit"), HitLocation);

    TrailComponent->Activate();
}