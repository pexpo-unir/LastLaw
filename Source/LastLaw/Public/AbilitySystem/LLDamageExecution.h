// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "LLDamageExecution.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API ULLDamageExecution : public UGameplayEffectExecutionCalculation
{
    GENERATED_BODY()

public:
    ULLDamageExecution();

protected:
    virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                                        FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

    static FGameplayEffectAttributeCaptureDefinition BaseDamageCaptureDef;
};