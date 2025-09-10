// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/Cues/GCNS_FloatingDamage.h"

#include "LastLawGameplayTags.h"
#include "AbilitySystem/LLGameplayEffectContext.h"
#include "Combat/DamageTextActor.h"

UGCNS_FloatingDamage::UGCNS_FloatingDamage()
{
    GameplayCueTag = FLastLawGameplayTags::Get().GameplayCue_FloatingDamage;
}

void UGCNS_FloatingDamage::HandleGameplayCue(AActor* Target, EGameplayCueEvent::Type EventType,
                                             const FGameplayCueParameters& Parameters)
{
    Super::HandleGameplayCue(Target, EventType, Parameters);

    if (!Target || EventType != EGameplayCueEvent::Executed)
    {
        return;
    }

    const FLLGameplayEffectContext* LLContext =
        static_cast<const FLLGameplayEffectContext*>(Parameters.EffectContext.Get());

    if (!LLContext)
    {
        return;
    }

    if (DamageTextActorClass)
    {
        if (UWorld* World = Target->GetWorld())
        {
            ADamageTextActor* TextActor =
                World->SpawnActor<ADamageTextActor>(DamageTextActorClass,
                                                    Target->GetActorLocation() + FVector(0, 0, 120),
                                                    FRotator::ZeroRotator);

            if (TextActor)
            {
                const float DamageAmount = LLContext->GetFinalDamage();
                const bool bIsCritical = LLContext->WasCriticalHit();
                TextActor->Init(DamageAmount, bIsCritical, Target);
            }
        }
    }
}