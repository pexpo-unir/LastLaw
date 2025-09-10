// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemGlobals.h"

#include "LLAbilitySystemGlobals.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API ULLAbilitySystemGlobals : public UAbilitySystemGlobals
{
    GENERATED_BODY()

private:
    virtual FGameplayEffectContext* AllocGameplayEffectContext() const override;
};