// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystem/LLAbilitySystemComponent.h"
#include "LLAttributeSet.generated.h"

struct FGameplayEffectSpec;

/**
 * This macro defines a set of helper functions for accessing and initializing attributes.
 *
 * The following example of the macro:
 *		ATTRIBUTE_ACCESSORS(ULyraHealthSet, Health)
 * will create the following functions:
 *		static FGameplayAttribute GetHealthAttribute();
 *		float GetHealth() const;
 *		void SetHealth(float NewVal);
 *		void InitHealth(float NewVal);
 */
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

DECLARE_MULTICAST_DELEGATE_SixParams(FLLAttributeEvent, AActor* /*Instigator*/, AActor* /*Causer*/,
                                     const FGameplayEffectSpec* /*EffectSpec*/, float /*Magnitude*/,
                                     float /*OldValue*/, float /*NewValue*/);

/**
 * 
 */
UCLASS()
class LASTLAW_API ULLAttributeSet : public UAttributeSet
{
    GENERATED_BODY()

public:
    ULLAbilitySystemComponent* GetLastLawAbilitySystemComponent() const;
};