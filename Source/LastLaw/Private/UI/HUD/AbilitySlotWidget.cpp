// Copyright Pablo Exposito Palomo.


#include "UI/HUD/AbilitySlotWidget.h"

#include "Components/Image.h"
#include "Components/RichTextBlock.h"
#include "UI/HUD/AbilitySlotViewModel.h"

void UAbilitySlotWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (ViewModel)
    {
        ViewModel->OnAbilitySlotChanged.AddUObject(this, &UAbilitySlotWidget::SetAbilitySlot);
    }
}

void UAbilitySlotWidget::SetViewModel(UAbilitySlotViewModel* InViewModel)
{
    if (ViewModel)
    {
        ViewModel->OnAbilitySlotChanged.RemoveAll(this);
    }

    ViewModel = InViewModel;

    if (ViewModel)
    {
        ViewModel->OnAbilitySlotChanged.AddUObject(this, &UAbilitySlotWidget::SetAbilitySlot);
    }
}

void UAbilitySlotWidget::SetAbilitySlot(const FAbilitySlotViewData& Data)
{
    if (Data.Icon)
    {
        Image->SetBrushFromTexture(Data.Icon);
        Image->SetVisibility(ESlateVisibility::Visible);
    }

    if (Data.Cooldown > 0.0f)
    {
        const FText CooldownNum = FText::AsNumber(Data.Cooldown);
        const FText Rich = FText::Format(NSLOCTEXT("UI", "CooldownFmt", "<Default.Size16>{0} sec</>"), CooldownNum);
        Cooldown->SetText(Rich);
        Cooldown->SetVisibility(ESlateVisibility::Visible);
    }
}