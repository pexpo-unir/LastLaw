// Copyright Pablo Exposito Palomo.


#include "UI/Inventory/InventoryViewModel.h"

#include "Inventory/InventoryComponent.h"
#include "UI/Inventory/InventorySlotViewModel.h"

void UInventoryViewModel::Initialize(UInventoryComponent* Inventory)
{
    InventoryComponent = Inventory;

    InventoryComponent->OnInventoryChanged.AddUObject(this, &UInventoryViewModel::RebuildInventorySlots);
    InventoryComponent->OnItemEquipped.AddUObject(this, &UInventoryViewModel::RebuildEquippedSlots);

    RebuildInventorySlots();
    RebuildEquippedSlots(FGameplayTag(), FInventoryItemInstance());
}

int32 UInventoryViewModel::GetMaxItems() const
{
    return InventoryComponent ? InventoryComponent->GetMaxItems() : 0;
}

void UInventoryViewModel::RebuildInventorySlots()
{
    Slots.Empty();

    for (const FInventoryItemInstance& ItemInstance : InventoryComponent->GetInventory())
    {
        UInventorySlotViewModel* SlotViewModel = NewObject<UInventorySlotViewModel>(this);
        SlotViewModel->SetData(ItemInstance);
        Slots.Add(SlotViewModel);
    }
}

void UInventoryViewModel::RebuildEquippedSlots(const FGameplayTag& SlotTag, const FInventoryItemInstance& ItemInstance)
{
    for (const TTuple<FGameplayTag, FInventoryItemInstance>& Pair : InventoryComponent->GetEquippedItems())
    {
        const FGameplayTag Tag = Pair.Key;
        const FInventoryItemInstance Item = Pair.Value;

        UInventorySlotViewModel* SlotViewModel = NewObject<UInventorySlotViewModel>(this);
        SlotViewModel->SetData(Item);

        // TODO: Slot changed
        SlotViewModel->OnItemChanged.AddUObject(this, &UInventoryViewModel::OnEquipSlotItemChanged);

        EquippedSlots.Add(Tag, SlotViewModel);
    }
}

void UInventoryViewModel::OnEquipSlotItemChanged(const FGameplayTagContainer& Tags, const FInventoryItemInstance& InventoryItemInstance)
{
    if (InventoryItemInstance.IsEmpty())
    {
        InventoryComponent->UnEquipItem(Tags.First());
    }
    else
    {
        InventoryComponent->EquipItem(InventoryItemInstance.ItemData->ItemTag, InventoryItemInstance);
    }
}