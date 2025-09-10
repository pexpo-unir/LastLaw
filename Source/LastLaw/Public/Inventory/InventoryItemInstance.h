// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "InventoryItemData.h"
#include "InventoryItemInstance.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct LASTLAW_API FInventoryItemInstance
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UInventoryItemData> ItemData;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Quantity = 0;

    FInventoryItemInstance() : ItemData(nullptr), Quantity(0)
    {
    }

    FInventoryItemInstance(UInventoryItemData* ItemData, int32 Quantity) : ItemData(ItemData), Quantity(Quantity)
    {
    }

    bool IsEmpty() const
    {
        return ItemData == nullptr || Quantity <= 0;
    }

    FGameplayTag GetItemTag() const
    {
        return !IsEmpty() ? ItemData->ItemTag : FGameplayTag();
    }
};