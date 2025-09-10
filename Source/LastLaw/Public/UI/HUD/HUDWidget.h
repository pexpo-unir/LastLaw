// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "HUDViewModel.h"
#include "Blueprint/UserWidget.h"

#include "HUDWidget.generated.h"

class UHUDViewModel;

/**
 * 
 */
UCLASS()
class LASTLAW_API UHUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    void SetViewModel(UHUDViewModel* InViewModel);

    void SetHealth(float InHealth);

    void SetMaxHealth(float InMaxHealth);

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<class UProgressBar> HealthBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<class URichTextBlock> HealthText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UPanelWidget> AbilitySlotContainer;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ViewModel")
    TObjectPtr<UHUDViewModel> ViewModel;

    void UpdateHealthBar() const;

private:
    UPROPERTY()
    float Health;

    UPROPERTY()
    float MaxHealth;

    UPROPERTY()
    TArray<TObjectPtr<UAbilitySlotWidget>> AbilitySlotWidgets;

    void RebindAbilitySlots();

    static EAbilityInputID IndexToSlot(int32 Index);
};