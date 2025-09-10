// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/Attributes/LLAttributeSet.h"

#include "AbilitySystem/LLAbilitySystemComponent.h"

ULLAbilitySystemComponent* ULLAttributeSet::GetLastLawAbilitySystemComponent() const
{
    return Cast<ULLAbilitySystemComponent>(GetOwningAbilitySystemComponent());
}