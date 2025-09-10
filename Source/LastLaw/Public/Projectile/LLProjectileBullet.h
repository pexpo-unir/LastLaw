// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Projectile/LLProjectileBase.h"
#include "LLProjectileBullet.generated.h"

class UProjectileMovementComponent;
/**
 * 
 */
UCLASS()
class LASTLAW_API ALLProjectileBullet : public ALLProjectileBase
{
    GENERATED_BODY()

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, Category = "Projectile Bullet | Stats",
        meta=(ClampMin="0", UIMin="0", ForceUnits="cm/s"))
    float Speed = 1.0f;

private:
    UPROPERTY(Category = "Projectile Bullet", VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
};