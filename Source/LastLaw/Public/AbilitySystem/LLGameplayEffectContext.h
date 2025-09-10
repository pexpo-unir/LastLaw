// Copyright Pablo Exposito Palomo.

#pragma once

#include "GameplayEffectTypes.h"

#include "LLGameplayEffectContext.generated.h"

/**
 * 
 */
USTRUCT()
struct LASTLAW_API FLLGameplayEffectContext : public FGameplayEffectContext
{
    GENERATED_BODY()

    // Setters
    void SetResult(float InFinalDamage, bool bInWasCriticalHit)
    {
        FinalDamage = InFinalDamage;
        bWasCriticalHit = bInWasCriticalHit;
    }

    // Getters
    float GetFinalDamage() const
    {
        return FinalDamage;
    }

    bool WasCriticalHit() const
    {
        return bWasCriticalHit;
    }

    /** Returns the actual struct used for serialization, subclasses must override this! */
    virtual UScriptStruct* GetScriptStruct() const override
    {
        return StaticStruct();
    }

    /** Creates a copy of this context, used to duplicate for later modifications */
    virtual FGameplayEffectContext* Duplicate() const override
    {
        FLLGameplayEffectContext* NewContext = new FLLGameplayEffectContext();
        *NewContext = *this;
        if (GetHitResult())
        {
            // Does a deep copy of the hit result
            NewContext->AddHitResult(*GetHitResult(), true);
        }
        return NewContext;
    }

protected:
    UPROPERTY()
    float FinalDamage = 0.0f;

    UPROPERTY()
    bool bWasCriticalHit = false;
};