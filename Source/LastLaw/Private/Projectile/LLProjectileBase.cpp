// Copyright Pablo Exposito Palomo.


#include "Projectile/LLProjectileBase.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "LastLawGameplayTags.h"
#include "NiagaraComponent.h"
#include "AbilitySystem/LLGameplayEffectContext.h"
#include "Combat/WeaponProjectileParams.h"

ALLProjectileBase::ALLProjectileBase()
{
    PrimaryActorTick.bCanEverTick = false;

    TrailComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("TrailComponent"));
    TrailComponent->SetAutoActivate(false);

    RootComponent = TrailComponent;
}

float ALLProjectileBase::GetDistance() const
{
    return Distance;
}

float ALLProjectileBase::GetDamage() const
{
    return Damage;
}

const FGameplayTag& ALLProjectileBase::GetDamageTypeTag() const
{
    return DamageTypeTag;
}

TObjectPtr<UNiagaraSystem> ALLProjectileBase::GetMuzzleEffectOverride() const
{
    return MuzzleEffectOverride;
}

void ALLProjectileBase::ApplyGameplayEffect(FWeaponProjectileParams& Params) const
{
    check(DamageGameplayEffectClass);

    // Create Effect Context Handle
    FGameplayEffectContextHandle Context = Params.AbilitySystemSource->MakeEffectContext();

    // Cast to my custom Effect Context Handle
    if (FLLGameplayEffectContext* LLContext = static_cast<FLLGameplayEffectContext*>(Context.Get()))
    {
        // Reset result values before damage is computed in ULLDamageExecution
        LLContext->SetResult(0.0f, false);
    }

    const FGameplayEffectSpecHandle SpecHandle = Params.AbilitySystemSource->MakeOutgoingSpec(
        DamageGameplayEffectClass, 1.0f, Context);

    if (SpecHandle.IsValid())
    {
        SpecHandle.Data->SetSetByCallerMagnitude(FLastLawGameplayTags::Get().Combat_Damage_BaseAmount,
                                                 Params.DamageAmount + Damage);

        SpecHandle.Data->SetSetByCallerMagnitude(FLastLawGameplayTags::Get().Combat_Critical_Chance,
                                                 Params.CriticalChance);

        SpecHandle.Data->SetSetByCallerMagnitude(FLastLawGameplayTags::Get().Combat_Critical_Multiplier,
                                                 Params.CriticalMultiplier);

        Params.AbilitySystemTarget->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
    }
}

void ALLProjectileBase::EquipToCharacter_Implementation(ALLCharacterBase* Character, const FGameplayTag& SlotTag)
{
    IEquippableItemInterface::EquipToCharacter_Implementation(Character, SlotTag);
}

void ALLProjectileBase::UnequipFromCharacter_Implementation()
{
    IEquippableItemInterface::UnequipFromCharacter_Implementation();
}

void ALLProjectileBase::BeginPlay()
{
    Super::BeginPlay();

    if (TrailComponent && TrailEffect)
    {
        TrailComponent->SetAsset(TrailEffect, false);
    }
}