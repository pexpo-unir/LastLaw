// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "LLAbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API ULLAbilitySystemComponent : public UAbilitySystemComponent
{
    GENERATED_BODY()

public:
    // https://github.com/tranek/GASDocumentation/blob/master/README.md#45151-get-the-cooldown-gameplay-effects-remaining-time
    bool GetCooldownRemainingForTag(const FGameplayTagContainer& CooldownTags, float& TimeRemaining,
                                    float& CooldownDuration);
};