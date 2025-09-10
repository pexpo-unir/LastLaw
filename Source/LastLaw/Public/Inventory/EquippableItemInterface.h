// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "EquippableItemInterface.generated.h"

struct FGameplayTag;

// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class UEquippableItemInterface : public UInterface
{
    GENERATED_BODY()
};

/**
 * 
 */
class LASTLAW_API IEquippableItemInterface
{
    GENERATED_BODY()

    // Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Equippable")
    void EquipToCharacter(class ALLCharacterBase* Character, const FGameplayTag& SlotTag);

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Equippable")
    void UnequipFromCharacter();

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Equippable")
    void SetCustomDepth(bool bEnabled, int32 StencilValue);
};