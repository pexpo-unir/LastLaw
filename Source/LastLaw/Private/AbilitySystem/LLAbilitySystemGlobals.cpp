// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/LLAbilitySystemGlobals.h"

#include "AbilitySystem/LLGameplayEffectContext.h"

FGameplayEffectContext* ULLAbilitySystemGlobals::AllocGameplayEffectContext() const
{
    return new FLLGameplayEffectContext();
}