// Copyright Pablo Exposito Palomo.


#include "Projectile/LLProjectileBullet.h"

#include "NiagaraComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

void ALLProjectileBullet::BeginPlay()
{
    Super::BeginPlay();

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    if (ProjectileMovement)
    {
        ProjectileMovement->InitialSpeed = Speed;
    }

    if (TrailComponent)
    {
        TrailComponent->SetFloatParameter("ProjSpeed", Speed);
    }
}