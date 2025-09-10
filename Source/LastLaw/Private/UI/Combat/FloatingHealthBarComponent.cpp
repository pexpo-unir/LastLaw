// Copyright Pablo Exposito Palomo.


#include "UI/Combat/FloatingHealthBarComponent.h"

#include "UI/Combat/FloatingHealthBarWidget.h"


UFloatingHealthBarComponent::UFloatingHealthBarComponent()
{
    PrimaryComponentTick.bCanEverTick = true;

    SetWidgetSpace(EWidgetSpace::Screen);
    SetDrawAtDesiredSize(true);
    SetTwoSided(true);
    SetRelativeLocation(FVector(0.f, 0.f, 120.f));
    SetDrawSize(FVector2D(32.f, 32.f));
    SetVisibility(true);
    SetCastShadow(false);
    bCastDynamicShadow = false;
    bCastStaticShadow = false;
}

void UFloatingHealthBarComponent::BeginPlay()
{
    Super::BeginPlay();

    CachedHealthBarWidget = Cast<UFloatingHealthBarWidget>(GetWidget());
}

void UFloatingHealthBarComponent::ConfigureHealthBar(const float CurrentHealth, const float MaxHealth) const
{
    if (CachedHealthBarWidget)
    {
        CachedHealthBarWidget->SetMaxHealth(MaxHealth);
        CachedHealthBarWidget->SetHealth(CurrentHealth);
    }
}

void UFloatingHealthBarComponent::UpdateHealthBar(const float CurrentHealth) const
{
    if (CachedHealthBarWidget)
    {
        CachedHealthBarWidget->SetHealth(CurrentHealth);
    }
}