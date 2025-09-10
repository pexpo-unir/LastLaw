// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/AbilityInputID.h"
#include "UObject/Object.h"

#include "AbilitySlotViewModel.generated.h"

USTRUCT(BlueprintType)
struct FAbilitySlotViewData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EAbilityInputID Slot = EAbilityInputID::None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UTexture2D* Icon = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Cooldown = 0.0f;
};

USTRUCT(BlueprintType)
struct FAbilityCooldownMessage
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    EAbilityInputID Slot;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    float TimeRemaining;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    float Duration;
};

DECLARE_MULTICAST_DELEGATE_OneParam(FOnAbilitySlotChangedSignature, const FAbilitySlotViewData& /*SlotData*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnAbilitySlotCooldownChangedSignature,
                                    const FAbilityCooldownMessage& /*CooldownMessage*/);

/**
 * 
 */
UCLASS()
class LASTLAW_API UAbilitySlotViewModel : public UObject
{
    GENERATED_BODY()

public:
    // Used for slot info.
    FOnAbilitySlotChangedSignature OnAbilitySlotChanged;

    // Used for cooldown.
    FOnAbilitySlotCooldownChangedSignature OnAbilitySlotCooldownChanged;

    void SetData(const FAbilitySlotViewData& InData);

    void SetCooldown(const float InCooldown);

private:
    UPROPERTY(BlueprintReadOnly, Category="Data", Meta=(AllowPrivateAccess=true))
    FAbilitySlotViewData Data;
};