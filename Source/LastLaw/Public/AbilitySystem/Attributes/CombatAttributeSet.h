// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/Attributes/LLAttributeSet.h"
#include "CombatAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UCombatAttributeSet : public ULLAttributeSet
{
    GENERATED_BODY()

public:
    UCombatAttributeSet();

    ATTRIBUTE_ACCESSORS(UCombatAttributeSet, BaseDamage);
    ATTRIBUTE_ACCESSORS(UCombatAttributeSet, BaseHeal);

private:
    // The base amount of damage to apply in the damage execution.
    UPROPERTY(BlueprintReadOnly, Category = "Combat Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData BaseDamage;

    // The base amount of healing to apply in the heal execution.
    UPROPERTY(BlueprintReadOnly, Category = "Combat Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData BaseHeal;
};