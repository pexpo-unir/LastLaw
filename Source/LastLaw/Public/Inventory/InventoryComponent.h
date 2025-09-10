// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "InventoryItemInstance.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"


struct FGameplayTag;
class UInventoryItemData;

DECLARE_MULTICAST_DELEGATE(FOnInventoryChangedSignature);

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnItemEquippedSignature,
                                     const FGameplayTag& /*SlotTag*/,
                                     const FInventoryItemInstance& /*ItemInstance*/);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LASTLAW_API UInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UInventoryComponent();

    FOnInventoryChangedSignature OnInventoryChanged;

    FOnItemEquippedSignature OnItemEquipped;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory | Items")
    TArray<FInventoryItemInstance> InventoryItems;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory | Equipment")
    TMap<FGameplayTag, FInventoryItemInstance> EquippedItems;

    UFUNCTION(BlueprintCallable)
    void AddItemToInventory(const FInventoryItemInstance& ItemInstance);

    UFUNCTION(BlueprintCallable)
    void RemoveItemFromInventory(const int32 ItemIndex);

    UFUNCTION(BlueprintCallable)
    void RemoveQuantityItemFromInventory(const int32 ItemIndex, const int32 Quantity);

    UFUNCTION(BlueprintCallable)
    bool EquipItem(const FGameplayTag SlotTag, const FInventoryItemInstance& ItemInstance);

    UFUNCTION(BlueprintCallable)
    bool UnEquipItem(const FGameplayTag SlotTag);

    UFUNCTION(BlueprintCallable)
    bool ConsumeEquippedItem(const FGameplayTag SlotTag, const int32 Quantity);

    UFUNCTION(BlueprintCallable)
    int32 FindFirstFreeInventorySlot() const;

    UFUNCTION(BlueprintCallable)
    const TArray<FInventoryItemInstance>& GetInventory() const;

    UFUNCTION(BlueprintCallable)
    const TMap<FGameplayTag, FInventoryItemInstance>& GetEquippedItems() const;

    int32 GetMaxItems() const;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere, Category = "Inventory | Items")
    int32 MaxInventoryItems = 20;
};