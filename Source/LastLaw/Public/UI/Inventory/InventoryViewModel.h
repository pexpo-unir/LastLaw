// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Inventory/InventoryItemInstance.h"
#include "UObject/Object.h"
#include "InventoryViewModel.generated.h"

class UInventorySlotViewModel;
class UInventoryComponent;

USTRUCT(BlueprintType)
struct FEquippedItemEntry
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FGameplayTag SlotTag;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FInventoryItemInstance ItemInstance;
};

/**
 * 
 */
UCLASS()
class LASTLAW_API UInventoryViewModel : public UObject
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category="Inventory")
    TArray<UInventorySlotViewModel*> Slots;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory | Equipment")
    TMap<FGameplayTag, UInventorySlotViewModel*> EquippedSlots;

    UFUNCTION(BlueprintCallable, Category="Inventory")
    void Initialize(UInventoryComponent* Inventory);

    UFUNCTION(BlueprintPure, Category="Inventory")
    int32 GetMaxItems() const;

private:
    UPROPERTY()
    TObjectPtr<UInventoryComponent> InventoryComponent;

    void RebuildInventorySlots();

    void RebuildEquippedSlots(const FGameplayTag& SlotTag, const FInventoryItemInstance& ItemInstance);

    void OnEquipSlotItemChanged(const FGameplayTagContainer& Tags, const FInventoryItemInstance& InventoryItemInstance);
};