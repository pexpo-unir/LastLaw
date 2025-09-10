// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FloatingHealthBarWidget.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UFloatingHealthBarWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable)
    void SetHealth(const float InHealth);

    UFUNCTION(BlueprintCallable)
    void SetMaxHealth(const float InMaxHealth);

protected:
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<class UProgressBar> HealthProgressBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<class URichTextBlock> HealthRichText;

private:
    UPROPERTY()
    float Health;

    UPROPERTY()
    float MaxHealth;

    void UpdateHealthBar() const;
};