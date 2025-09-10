// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Character/LLPlayerCharacter.h"

#include "LLGameplayAbility.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogLLGameplayAbility, Log, All);

/**
 * 
 */
UCLASS()
class LASTLAW_API ULLGameplayAbility : public UGameplayAbility
{
    GENERATED_BODY()

public:
    ULLGameplayAbility();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="UI")
    FText AbilityName;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="UI")
    UTexture2D* AbilityIcon = nullptr;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="UI")
    FText AbilityDescription;

    UFUNCTION(BlueprintCallable, Category="Cooldown")
    float GetCooldownDuration() const;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Cooldown")
    FScalableFloat CooldownDuration = 1.0f;

    // https://github.com/tranek/GASDocumentation/blob/master/README.md#4515-cooldown-gameplay-effect
    UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Cooldown")
    FGameplayTagContainer CooldownTags;

    // Temp container that we will return the pointer to in GetCooldownTags().
    // This will be a union of our CooldownTags and the Cooldown GE's cooldown tags.
    UPROPERTY(Transient)
    FGameplayTagContainer TempCooldownTags;

    UFUNCTION(BlueprintCallable, Category = "LastLaw | Ability")
    ALLCharacterBase* GetLLCharacter() const;

    UFUNCTION(BlueprintCallable, Category = "LastLaw | Ability")
    ULLAbilitySystemComponent* GetLLAbilitySystem() const;

    virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                    const FGameplayTagContainer* SourceTags = nullptr,
                                    const FGameplayTagContainer* TargetTags = nullptr,
                                    OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

    virtual void ApplyCooldown(const FGameplayAbilitySpecHandle Handle,
                               const FGameplayAbilityActorInfo* ActorInfo,
                               const FGameplayAbilityActivationInfo ActivationInfo) const override;

    virtual const FGameplayTagContainer* GetCooldownTags() const override;

    virtual float GetCooldownTimeRemaining(const FGameplayAbilityActorInfo* ActorInfo) const override;
};