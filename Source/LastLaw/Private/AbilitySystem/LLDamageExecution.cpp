// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/LLDamageExecution.h"

#include "LastLawGameplayTags.h"
#include "AbilitySystem/LLGameplayEffectContext.h"
#include "AbilitySystem/Attributes/CharacterAttributeSet.h"
#include "AbilitySystem/Attributes/CombatAttributeSet.h"

struct FDamageStatics
{
    FGameplayEffectAttributeCaptureDefinition BaseDamageDef;

    FDamageStatics()
    {
        BaseDamageDef = FGameplayEffectAttributeCaptureDefinition(UCombatAttributeSet::GetBaseDamageAttribute(),
                                                                  EGameplayEffectAttributeCaptureSource::Source,
                                                                  true);
    }
};

static FDamageStatics& DamageStatics()
{
    static FDamageStatics Statics;
    return Statics;
}

ULLDamageExecution::ULLDamageExecution()
{
    RelevantAttributesToCapture.Add(DamageStatics().BaseDamageDef);
}

void ULLDamageExecution::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                                                FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
    Super::Execute_Implementation(ExecutionParams, OutExecutionOutput);

    const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

    const float BaseDamage = Spec.GetSetByCallerMagnitude(
        FLastLawGameplayTags::Get().Combat_Damage_BaseAmount, false, 0.0f);

    const float CriticalChance = Spec.GetSetByCallerMagnitude(
        FLastLawGameplayTags::Get().Combat_Critical_Chance, false, 0.0f);

    const float CriticalMultiplier = Spec.GetSetByCallerMagnitude(
        FLastLawGameplayTags::Get().Combat_Critical_Multiplier, false, 1.0f);

    float FinalDamage = BaseDamage;

    bool bIsCriticalHit = false;
    if (FMath::RandRange(0.0f, 100.0f) <= CriticalChance)
    {
        bIsCriticalHit = true;
        FinalDamage = BaseDamage * CriticalMultiplier;
    }

    float DamageReduction = 0.0f;
    if (FinalDamage > 0.0f)
    {
        bool bAttributeFound = false;
        DamageReduction = ExecutionParams.GetTargetAbilitySystemComponent()->GetGameplayAttributeValue(
            UCharacterAttributeSet::GetDamageReductionAttribute(), bAttributeFound);

        if (bAttributeFound)
        {
            DamageReduction = FMath::Clamp(DamageReduction, 0.0f, 1.0f);
            FinalDamage *= (1.0f - DamageReduction);
        }
    }

    if (FinalDamage > 0.0f)
    {
        OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
            UCharacterAttributeSet::GetDamageAttribute(), EGameplayModOp::Additive, FinalDamage));
    }

    // Store the result in the Effect Context for later use (e.g. GameplayCue, logs, etc.)
    if (FLLGameplayEffectContext* LLContext = static_cast<FLLGameplayEffectContext*>(Spec.GetContext().Get()))
    {
        LLContext->SetResult(FinalDamage, bIsCriticalHit);
    }

    UE_LOG(LogTemp, Warning,
           TEXT("Damage Execution: BaseDamage = %f, Critical = %s, DamageReduction = %f, FinalDamage = %f"),
           BaseDamage, bIsCriticalHit ? TEXT("TRUE") : TEXT("FALSE"), DamageReduction, FinalDamage);
}