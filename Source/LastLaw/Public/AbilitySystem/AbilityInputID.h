// Copyright Pablo Exposito Palomo.

#pragma once

#include "AbilityInputID.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EAbilityInputID : uint8
{
    None UMETA(DisplayName = "None"),
    Confirm UMETA(DisplayName = "Confirm"),
    Cancel UMETA(DisplayName = "Cancel"),
    Aim UMETA(DisplayName = "Aim"),
    Shoot UMETA(DisplayName = "Shoot"),
    AbilitySlot1 UMETA(DisplayName="Ability Slot 1"),
    AbilitySlot2 UMETA(DisplayName="Ability Slot 2"),
    AbilitySlot3 UMETA(DisplayName="Ability Slot 3"),
    AbilitySlot4 UMETA(DisplayName="Ability Slot 4"),
};

FORCEINLINE bool IsAbilitySlot(const EAbilityInputID ID)
{
    return ID >= EAbilityInputID::AbilitySlot1 && ID <= EAbilityInputID::AbilitySlot4;
}