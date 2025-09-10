// Copyright Pablo Exposito Palomo.


#include "UI/HUD/HUDWidget.h"

#include "AbilitySystem/AbilityInputID.h"
#include "Components/PanelWidget.h"
#include "Components/ProgressBar.h"
#include "Components/RichTextBlock.h"
#include "UI/HUD/AbilitySlotWidget.h"
#include "UI/HUD/HUDViewModel.h"

void UHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (ViewModel)
    {
        ViewModel->OnHealthChanged.AddUObject(this, &UHUDWidget::SetHealth);
        ViewModel->OnMaxHealthChanged.AddUObject(this, &UHUDWidget::SetMaxHealth);
    }

    RebindAbilitySlots();
}

void UHUDWidget::SetViewModel(UHUDViewModel* InViewModel)
{
    if (ViewModel == InViewModel)
    {
        return;
    }

    if (ViewModel)
    {
        ViewModel->OnHealthChanged.RemoveAll(this);
        ViewModel->OnMaxHealthChanged.RemoveAll(this);
    }

    ViewModel = InViewModel;

    if (ViewModel)
    {
        ViewModel->OnHealthChanged.AddUObject(this, &UHUDWidget::SetHealth);
        ViewModel->OnMaxHealthChanged.AddUObject(this, &UHUDWidget::SetMaxHealth);
    }

    RebindAbilitySlots();
}

void UHUDWidget::SetHealth(const float InHealth)
{
    Health = InHealth;
    UpdateHealthBar();
}

void UHUDWidget::SetMaxHealth(const float InMaxHealth)
{
    MaxHealth = InMaxHealth;
    UpdateHealthBar();
}

void UHUDWidget::UpdateHealthBar() const
{
    const float Percent = MaxHealth > 0.f ? Health / MaxHealth : 0.f;
    HealthBar->SetPercent(FMath::Clamp(Percent, 0.0f, 1.0f));

    // https://unreal-garden.com/tutorials/ui-localization/
    FNumberFormattingOptions NoFraction;
    NoFraction.MinimumFractionalDigits = 0;
    NoFraction.MaximumFractionalDigits = 0;

    const FText HealthNum = FText::AsNumber(Health, &NoFraction);

    const FText Rich = FText::Format(NSLOCTEXT("UI", "HealthFmt", "<Default_12>{0}</>"), HealthNum);
    HealthText->SetText(Rich);
}

void UHUDWidget::RebindAbilitySlots()
{
    AbilitySlotWidgets.Reset();

    // Feed from container
    const int32 Count = AbilitySlotContainer->GetChildrenCount();
    AbilitySlotWidgets.Reserve(Count);
    for (int32 i = 0; i < Count; ++i)
    {
        if (UAbilitySlotWidget* AbilitySlotWidget = Cast<UAbilitySlotWidget>(AbilitySlotContainer->GetChildAt(i)))
        {
            AbilitySlotWidgets.Add(AbilitySlotWidget);
        }
    }

    if (AbilitySlotWidgets.Num() == 0)
    {
        UE_LOG(LogTemp, Error, TEXT("Designers must place ability slot widgets."));
        return;
    }

    if (ViewModel)
    {
        ViewModel->InitializeAbilitySlots(AbilitySlotWidgets.Num());
    }

    for (int32 Index = 0; Index < AbilitySlotWidgets.Num(); Index++)
    {
        if (UAbilitySlotWidget* SlotWidget = AbilitySlotWidgets[Index])
        {
            if (ViewModel)
            {
                const EAbilityInputID SlotId = IndexToSlot(Index);
                SlotWidget->SetViewModel(ViewModel->GetAbilitySlotViewModel(SlotId));
            }
            else
            {
                SlotWidget->SetViewModel(nullptr);
            }
        }
    }
}

EAbilityInputID UHUDWidget::IndexToSlot(int32 Index)
{
    // Start from EAbilityInputID::AbilitySlot1
    constexpr int32 Base = static_cast<int32>(EAbilityInputID::AbilitySlot1);
    return static_cast<EAbilityInputID>(Base + Index);
}