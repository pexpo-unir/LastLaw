// Copyright Pablo Exposito Palomo.


#include "UI/Combat/FloatingHealthBarWidget.h"

#include "Components/ProgressBar.h"
#include "Components/RichTextBlock.h"

void UFloatingHealthBarWidget::SetHealth(const float InHealth)
{
    Health = InHealth;
    UpdateHealthBar();
}

void UFloatingHealthBarWidget::SetMaxHealth(const float InMaxHealth)
{
    MaxHealth = InMaxHealth;
    UpdateHealthBar();
}

void UFloatingHealthBarWidget::UpdateHealthBar() const
{
    const float Percent = MaxHealth > 0.f ? Health / MaxHealth : 0.f;
    HealthProgressBar->SetPercent(FMath::Clamp(Percent, 0.0f, 1.0f));

    // https://unreal-garden.com/tutorials/ui-localization/
    FNumberFormattingOptions NoFraction;
    NoFraction.MinimumFractionalDigits = 0;
    NoFraction.MaximumFractionalDigits = 0;

    const FText HealthNum = FText::AsNumber(Health, &NoFraction);

    const FText Rich = FText::Format(NSLOCTEXT("UI", "HealthFmt", "<Default_12>{0}</>"), HealthNum);
    HealthRichText->SetText(Rich);
}