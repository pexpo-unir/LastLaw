// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "Inventory/EquippableItemInterface.h"

#include "LLProjectileBase.generated.h"

struct FWeaponProjectileParams;
class UGameplayEffect;
class UAbilitySystemComponent;
class UNiagaraComponent;
class UNiagaraSystem;

UCLASS(Abstract)
class LASTLAW_API ALLProjectileBase : public AActor, public IEquippableItemInterface
{
    GENERATED_BODY()

public:
    ALLProjectileBase();

    float GetDistance() const;

    float GetDamage() const;

    const FGameplayTag& GetDamageTypeTag() const;

    TObjectPtr<UNiagaraSystem> GetMuzzleEffectOverride() const;

    UFUNCTION(BlueprintCallable)
    void ApplyGameplayEffect(FWeaponProjectileParams& Params) const;

    // IEquippableItemInterface
    virtual void EquipToCharacter_Implementation(ALLCharacterBase* Character, const FGameplayTag& SlotTag) override;
    virtual void UnequipFromCharacter_Implementation() override;
    // ~ IEquippableItemInterface

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, Category = "Projectile Base | Stats", meta=(ClampMin="0", UIMin="0", Units="cm"))
    float Distance = 3000.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Projectile Base | Stats")
    float Damage = 1.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile Base | Stats")
    FGameplayTag DamageTypeTag;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile Base | Gameplay")
    FGameplayTagContainer GameplayTags;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile Base | VFX")
    TObjectPtr<UNiagaraSystem> TrailEffect;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile Base | VFX")
    TObjectPtr<UNiagaraSystem> HitEffect;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile Base | VFX")
    TObjectPtr<UNiagaraSystem> MuzzleEffectOverride;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile Base | VFX")
    TObjectPtr<UNiagaraComponent> TrailComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile Base | Damage")
    TSubclassOf<UGameplayEffect> DamageGameplayEffectClass;
};