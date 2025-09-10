// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Inventory/InventoryItemInstance.h"
#include "UObject/Object.h"
#include "InventorySlotViewModel.generated.h"

class UInventorySlotConfiguration;
class UInventoryItemData;

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnItemChangedSignature,
                                    const FGameplayTagContainer& /*TagContainer*/,
                                    const FInventoryItemInstance& /*ItemInstance*/);

/**
 * 
 */
UCLASS()
class LASTLAW_API UInventorySlotViewModel : public UObject
{
    GENERATED_BODY()

public:
    FOnItemChangedSignature OnItemChanged;

    // Slot
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Slot")
    FGameplayTagContainer AllowedItemTags;

    // Data
    UPROPERTY(BlueprintReadWrite, Category="Slot | Data")
    FInventoryItemInstance ItemInstance;

    void SetData(const FInventoryItemInstance& InItemInstance);

    UFUNCTION(BlueprintPure, Category="Slot")
    bool IsEmpty() const;

    UFUNCTION(BlueprintCallable, Category="Slot")
    bool CanSwapWith(const UInventorySlotViewModel* OtherSlotViewModel) const;

    UFUNCTION(BlueprintCallable, Category="Slot")
    void SwapWith(UInventorySlotViewModel* OtherSlotViewModel);

private:
    bool HasAnyTag(const FGameplayTagContainer& Tags) const;
};