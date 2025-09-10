// Copyright Pablo Exposito Palomo.


#include "UI/Inventory/InventorySlotViewModel.h"
#include "Inventory/InventoryItemData.h"

void UInventorySlotViewModel::SetData(const FInventoryItemInstance& InItemInstance)
{
    ItemInstance = InItemInstance;

    OnItemChanged.Broadcast(AllowedItemTags, ItemInstance);
}

bool UInventorySlotViewModel::IsEmpty() const
{
    return ItemInstance.IsEmpty();
}

bool UInventorySlotViewModel::CanSwapWith(const UInventorySlotViewModel* OtherSlotViewModel) const
{
    if (!OtherSlotViewModel)
    {
        return false;
    }

    const FGameplayTag& OtherTag = OtherSlotViewModel->ItemInstance.GetItemTag();
    const FGameplayTag& MyTag = ItemInstance.GetItemTag();

    const bool bCanReceive = OtherTag.MatchesAny(AllowedItemTags) || OtherSlotViewModel->ItemInstance.IsEmpty();
    const bool bOtherCanReceive = MyTag.MatchesAny(OtherSlotViewModel->AllowedItemTags) || ItemInstance.IsEmpty();

    return bCanReceive && bOtherCanReceive;
}

void UInventorySlotViewModel::SwapWith(UInventorySlotViewModel* OtherSlotViewModel)
{
    if (!OtherSlotViewModel || OtherSlotViewModel == this)
    {
        return;
    }

    const FInventoryItemInstance TempItemInstance = ItemInstance;
    ItemInstance = OtherSlotViewModel->ItemInstance;
    OtherSlotViewModel->ItemInstance = TempItemInstance;

    OnItemChanged.Broadcast(AllowedItemTags, ItemInstance);
    OtherSlotViewModel->OnItemChanged.Broadcast(OtherSlotViewModel->AllowedItemTags, OtherSlotViewModel->ItemInstance);
}

bool UInventorySlotViewModel::HasAnyTag(const FGameplayTagContainer& Tags) const
{
    // https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/GameplayTags/FGameplayTagQuery
    const FGameplayTagQuery Query = FGameplayTagQuery::BuildQuery(
        FGameplayTagQueryExpression().AnyTagsMatch().AddTags(Tags));

    return AllowedItemTags.MatchesQuery(Query);
}