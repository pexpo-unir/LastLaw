// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Projectile/LLProjectileBase.h"
#include "LLProjectileInstant.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API ALLProjectileInstant : public ALLProjectileBase
{
    GENERATED_BODY()

    public:

    void SetHitLocation(const FVector& HitLocation) const;
};