// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotify_Static.h"
#include "GCNS_FloatingDamage.generated.h"

class ADamageTextActor;
/**
 * 
 */
UCLASS()
class LASTLAW_API UGCNS_FloatingDamage : public UGameplayCueNotify_Static
{
    GENERATED_BODY()

public:
    UGCNS_FloatingDamage();

    virtual void HandleGameplayCue(AActor* Target, EGameplayCueEvent::Type EventType,
                                   const FGameplayCueParameters& Parameters) override;

protected:
    UPROPERTY(EditDefaultsOnly)
    TSubclassOf<ADamageTextActor> DamageTextActorClass;
};