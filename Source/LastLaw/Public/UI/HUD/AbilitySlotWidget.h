// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "AbilitySlotWidget.generated.h"

struct FAbilitySlotViewData;
class UAbilitySlotViewModel;

/**
 * 
 */
UCLASS()
class LASTLAW_API UAbilitySlotWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    void SetViewModel(UAbilitySlotViewModel* InViewModel);

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
    TObjectPtr<class UImage> Image;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
    TObjectPtr<class URichTextBlock> Cooldown;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ViewModel")
    TObjectPtr<UAbilitySlotViewModel> ViewModel;

    void SetAbilitySlot(const FAbilitySlotViewData& Data);
};