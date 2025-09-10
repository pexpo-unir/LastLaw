// Copyright Pablo Exposito Palomo.


#include "UI/HUD/HUDViewModel.h"

#include "UI/HUD/AbilitySlotViewModel.h"


UHUDViewModel::UHUDViewModel()
{
}

void UHUDViewModel::SetHealth(const float InHealth)
{
    OnHealthChanged.Broadcast(InHealth);
}

void UHUDViewModel::SetMaxHealth(const float InMaxHealth)
{
    OnMaxHealthChanged.Broadcast(InMaxHealth);
}

void UHUDViewModel::InitializeAbilitySlots(int32 NumSlots)
{
    NumSlots = FMath::Max(0, NumSlots);

    if (const int32 OldNum = SlotsViewModels.Num(); OldNum == NumSlots)
    {
        return;
    }

    SlotsViewModels.SetNum(NumSlots);

    const UClass* VMClass = AbilitySlotViewModelClass
                                ? AbilitySlotViewModelClass.Get()
                                : UAbilitySlotViewModel::StaticClass();
    for (int32 i = 0; i < NumSlots; ++i)
    {
        if (!SlotsViewModels[i])
        {
            SlotsViewModels[i] = NewObject<UAbilitySlotViewModel>(this, VMClass);
        }
    }
}

void UHUDViewModel::SetAbilitySlotData(const FAbilitySlotViewData& Data)
{
    const int32 Index = SlotToIndex(Data.Slot);
    if (!SlotsViewModels.IsValidIndex(Index))
    {
        return;
    }

    if (UAbilitySlotViewModel* SlotVM = SlotsViewModels[Index])
    {
        SlotVM->SetData(Data);
    }
}

UAbilitySlotViewModel* UHUDViewModel::GetAbilitySlotViewModel(EAbilityInputID Slot) const
{
    const int32 Index = SlotToIndex(Slot);
    if (!SlotsViewModels.IsValidIndex(Index))
    {
        return nullptr;
    }
    return SlotsViewModels[Index];
}

int32 UHUDViewModel::SlotToIndex(EAbilityInputID Slot)
{
    // Start from EAbilityInputID::AbilitySlot1
    constexpr int32 Base = static_cast<int32>(EAbilityInputID::AbilitySlot1);
    return static_cast<int32>(Slot) - Base;
}