// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "FloatingHealthBarComponent.generated.h"


UCLASS(ClassGroup=(UI), meta=(BlueprintSpawnableComponent))
class LASTLAW_API UFloatingHealthBarComponent : public UWidgetComponent
{
    GENERATED_BODY()

public:
    UFloatingHealthBarComponent();

    void ConfigureHealthBar(const float CurrentHealth, const float MaxHealth) const;

    void UpdateHealthBar(const float CurrentHealth) const;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<class UFloatingHealthBarWidget> CachedHealthBarWidget = nullptr;
};