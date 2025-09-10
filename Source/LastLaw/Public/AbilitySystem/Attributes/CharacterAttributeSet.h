// Copyright Pablo Exposito Palomo.

#pragma once

#include "AbilitySystemComponent.h"
#include "CoreMinimal.h"
#include "AbilitySystem/Attributes/LLAttributeSet.h"
#include "CharacterAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UCharacterAttributeSet : public ULLAttributeSet
{
    GENERATED_BODY()

public:
    UCharacterAttributeSet();

    ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, Health);
    ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, MaxHealth);
    ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, MovementSpeed);
    ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, MaxMovementSpeed);
    ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, DamageReduction);

    // Stateless
    ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, Healing);
    ATTRIBUTE_ACCESSORS(UCharacterAttributeSet, Damage);

    mutable FLLAttributeEvent OnHealthChanged;

    mutable FLLAttributeEvent OnOutOfHealth;

    mutable FLLAttributeEvent OnMovementSpeedChanged;

protected:
    // 
    virtual bool PreGameplayEffectExecute(FGameplayEffectModCallbackData& Data) override;
    virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

    //
    virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;

    //
    virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
    virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

    //
    void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const;

private:
    // The current health attribute. The health will be capped by the max health attribute. Health is hidden from modifiers so only executions can modify it.
    UPROPERTY(BlueprintReadOnly, Category = "Character Common Attributes",
        Meta = (HideFromModifiers, AllowPrivateAccess = true))
    FGameplayAttributeData Health;

    // The current max health attribute.
    UPROPERTY(BlueprintReadOnly, Category = "Character Common Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData MaxHealth;

    // Used to track when the health reaches 0.
    bool bOutOfHealth;

    // Store the health before any changes 
    float MaxHealthBeforeAttributeChange;
    float HealthBeforeAttributeChange;

    UPROPERTY(BlueprintReadOnly, Category="Character Common Attributes | Movement", Meta=(AllowPrivateAccess=true))
    FGameplayAttributeData MovementSpeed;

    UPROPERTY(BlueprintReadOnly, Category="Character Common Attributes | Movement", Meta=(AllowPrivateAccess=true))
    FGameplayAttributeData MaxMovementSpeed;

    // Store the movement speed before any changes 
    float MovementSpeedBeforeAttributeChange;

    UPROPERTY(BlueprintReadOnly, Category="Character Common Attributes", Meta=(AllowPrivateAccess=true))
    FGameplayAttributeData DamageReduction;

    // --------------------------------------------------------------------
    // Meta Attribute - please keep attributes that aren't 'stateful' below.
    // --------------------------------------------------------------------

    // Incoming healing. This is mapped directly to +Health
    UPROPERTY(BlueprintReadOnly, Category="Character Common Attributes", Meta=(AllowPrivateAccess=true))
    FGameplayAttributeData Healing;

    // Incoming damage. This is mapped directly to -Health
    UPROPERTY(BlueprintReadOnly, Category="Character Common Attributes",
        Meta=(HideFromModifiers, AllowPrivateAccess=true))
    FGameplayAttributeData Damage;
};