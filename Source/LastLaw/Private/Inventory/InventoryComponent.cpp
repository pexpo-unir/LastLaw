// Copyright Pablo Exposito Palomo.


#include "Inventory/InventoryComponent.h"
#include "GameplayTagContainer.h"
#include "LastLawGameplayTags.h"

UInventoryComponent::UInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;

    InventoryItems.SetNum(MaxInventoryItems);

    EquippedItems.Add(FLastLawGameplayTags::Get().Item_Weapon_Rifle, FInventoryItemInstance());
    EquippedItems.Add(FLastLawGameplayTags::Get().Item_Projectile, FInventoryItemInstance());
    EquippedItems.Add(FLastLawGameplayTags::Get().Item_Equipment_Head, FInventoryItemInstance());
}

void UInventoryComponent::AddItemToInventory(const FInventoryItemInstance& ItemInstance)
{
    if (ItemInstance.IsEmpty())
    {
        UE_LOG(LogTemp, Log, TEXT("ItemInstance Is Empty"));
        return;
    }

    // TODO: Stackable items?

    const FInventoryItemInstance NewInstance = ItemInstance;
    InventoryItems.Add(NewInstance);

    OnInventoryChanged.Broadcast();
}

void UInventoryComponent::RemoveItemFromInventory(const int32 ItemIndex)
{
    if (!InventoryItems.IsValidIndex(ItemIndex))
    {
        UE_LOG(LogTemp, Error, TEXT("ItemIndex is invalid"));
        return;
    }

    // TODO: Stackable items?

    InventoryItems.RemoveAt(ItemIndex);

    OnInventoryChanged.Broadcast();
}

void UInventoryComponent::RemoveQuantityItemFromInventory(const int32 ItemIndex, const int32 Quantity)
{
    if (!InventoryItems.IsValidIndex(ItemIndex))
    {
        UE_LOG(LogTemp, Error, TEXT("ItemIndex is invalid"));
        return;
    }

    InventoryItems[ItemIndex].Quantity -= Quantity;

    OnInventoryChanged.Broadcast();
}

bool UInventoryComponent::EquipItem(const FGameplayTag SlotTag, const FInventoryItemInstance& ItemInstance)
{
    if (!SlotTag.IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("SlotTag is invalid"));
        return false;
    }

    if (!EquippedItems.Contains(SlotTag))
    {
        UE_LOG(LogTemp, Error, TEXT("SlotTag Not Found"));
        return false;
    }

    if (ItemInstance.IsEmpty())
    {
        UE_LOG(LogTemp, Error, TEXT("ItemInstance Is Empty"));
        return false;
    }

    EquippedItems[SlotTag] = ItemInstance;

    OnItemEquipped.Broadcast(SlotTag, EquippedItems[SlotTag]);

    return true;
}

bool UInventoryComponent::UnEquipItem(const FGameplayTag SlotTag)
{
    if (!SlotTag.IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("SlotTag is invalid"));
        return false;
    }

    if (!EquippedItems.Contains(SlotTag))
    {
        UE_LOG(LogTemp, Error, TEXT("SlotTag Not Found"));
        return false;
    }

    EquippedItems[SlotTag] = FInventoryItemInstance();

    OnItemEquipped.Broadcast(SlotTag, EquippedItems[SlotTag]);

    return true;
}

bool UInventoryComponent::ConsumeEquippedItem(const FGameplayTag SlotTag, const int32 Quantity)
{
    if (!EquippedItems.Contains(SlotTag))
    {
        UE_LOG(LogTemp, Error, TEXT("SlotTag is invalid"));
        return false;
    }

    EquippedItems[SlotTag].Quantity -= Quantity;

    OnItemEquipped.Broadcast(SlotTag, EquippedItems[SlotTag]);
    return true;
}

int32 UInventoryComponent::FindFirstFreeInventorySlot() const
{
    for (int32 i = 0; i < InventoryItems.Num(); i++)
    {
        if (InventoryItems[i].IsEmpty())
        {
            return i;
        }
    }

    return INDEX_NONE;
}

const TArray<FInventoryItemInstance>& UInventoryComponent::GetInventory() const
{
    return InventoryItems;
}

const TMap<FGameplayTag, FInventoryItemInstance>& UInventoryComponent::GetEquippedItems() const
{
    return EquippedItems;
}

int32 UInventoryComponent::GetMaxItems() const
{
    return MaxInventoryItems;
}

void UInventoryComponent::BeginPlay()
{
    Super::BeginPlay();

    // Designer can initialize equipped items from editor.
    for (auto EquippedItem : EquippedItems)
    {
        if (!EquippedItem.Value.IsEmpty())
        {
            EquipItem(EquippedItem.Key, EquippedItem.Value);
        }
    }
}