// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/Abilities/LLGameplayAbility.h"

#include "LastLawGameplayTags.h"
#include "AbilitySystem/LLAbilitySystemComponent.h"
#include "Character/LLPlayerCharacter.h"

DEFINE_LOG_CATEGORY(LogLLGameplayAbility);

ULLGameplayAbility::ULLGameplayAbility()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

float ULLGameplayAbility::GetCooldownDuration() const
{
    return CooldownDuration.Value;
}

ALLCharacterBase* ULLGameplayAbility::GetLLCharacter() const
{
    return Cast<ALLCharacterBase>(GetAvatarActorFromActorInfo());
}

ULLAbilitySystemComponent* ULLGameplayAbility::GetLLAbilitySystem() const
{
    return Cast<ULLAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo());
}

bool ULLGameplayAbility::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                            const FGameplayAbilityActorInfo* ActorInfo,
                                            const FGameplayTagContainer* SourceTags,
                                            const FGameplayTagContainer* TargetTags,
                                            FGameplayTagContainer* OptionalRelevantTags) const
{
    if (ActorInfo->AbilitySystemComponent->HasMatchingGameplayTag(FLastLawGameplayTags::Get().State_Dead))
    {
        return false;
    }

    return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

void ULLGameplayAbility::ApplyCooldown(const FGameplayAbilitySpecHandle Handle,
                                       const FGameplayAbilityActorInfo* ActorInfo,
                                       const FGameplayAbilityActivationInfo ActivationInfo) const
{
    UGameplayEffect* CooldownGE = GetCooldownGameplayEffect();
    if (CooldownGE)
    {
        const FGameplayEffectSpecHandle SpecHandle =
            MakeOutgoingGameplayEffectSpec(CooldownGE->GetClass(), GetAbilityLevel());
        SpecHandle.Data.Get()->DynamicGrantedTags.AppendTags(CooldownTags);
        SpecHandle.Data.Get()->SetSetByCallerMagnitude(FLastLawGameplayTags::Get().Cooldown_Duration,
                                                       CooldownDuration.GetValueAtLevel(GetAbilityLevel()));

        FActiveGameplayEffectHandle _ = ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, SpecHandle);
    }
}

// https://github.com/tranek/GASDocumentation/blob/master/README.md#4515-cooldown-gameplay-effect
const FGameplayTagContainer* ULLGameplayAbility::GetCooldownTags() const
{
    FGameplayTagContainer* MutableTags = const_cast<FGameplayTagContainer*>(&TempCooldownTags);

    // MutableTags writes to the TempCooldownTags on the CDO so clear it in case the ability cooldown tags change (moved to a different slot)
    MutableTags->Reset();

    const FGameplayTagContainer* ParentTags = Super::GetCooldownTags();
    if (ParentTags)
    {
        MutableTags->AppendTags(*ParentTags);
    }

    MutableTags->AppendTags(CooldownTags);
    return MutableTags;
}

float ULLGameplayAbility::GetCooldownTimeRemaining(const FGameplayAbilityActorInfo* ActorInfo) const
{
    return Super::GetCooldownTimeRemaining(ActorInfo);
}