// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"

#include "HUDViewModel.generated.h"

enum class EAbilityInputID : uint8;
struct FAbilitySlotViewData;
class UAbilitySlotWidget;
class UAbilitySlotViewModel;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnHealthChangedSignature, const float /* NewHealth */);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnMaxHealthChangedSignature, const float /* NewMaxHealth */);

/**
 * 
 */
UCLASS()
class LASTLAW_API UHUDViewModel : public UObject
{
    GENERATED_BODY()

public:
    UHUDViewModel();

    FOnHealthChangedSignature OnHealthChanged;
    FOnMaxHealthChangedSignature OnMaxHealthChanged;

    UPROPERTY(EditDefaultsOnly, Category="AbilitySlot | ViewModel")
    TSubclassOf<UAbilitySlotViewModel> AbilitySlotViewModelClass;

    void SetHealth(const float InHealth);

    void SetMaxHealth(const float InMaxHealth);

    void InitializeAbilitySlots(int32 NumSlots);

    void SetAbilitySlotData(const FAbilitySlotViewData& Data);

    UAbilitySlotViewModel* GetAbilitySlotViewModel(EAbilityInputID Slot) const;

private:
    TArray<TObjectPtr<UAbilitySlotViewModel>> SlotsViewModels;

    static int32 SlotToIndex(EAbilityInputID Slot);
};