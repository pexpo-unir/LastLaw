// Copyright Pablo Exposito Palomo.


#include "UI/HUD/AbilitySlotViewModel.h"

void UAbilitySlotViewModel::SetData(const FAbilitySlotViewData& InData)
{
    Data = InData;
    OnAbilitySlotChanged.Broadcast(InData);
}

void UAbilitySlotViewModel::SetCooldown(const float InCooldown)
{
    FAbilityCooldownMessage Message;
    Message.Slot = Data.Slot;
    Message.Duration = Data.Cooldown;
    Message.TimeRemaining = InCooldown;

    OnAbilitySlotCooldownChanged.Broadcast(Message);
}