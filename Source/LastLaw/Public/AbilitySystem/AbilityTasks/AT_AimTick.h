// Copyright Pablo Exposito Palomo.

#pragma once

#include "Abilities/Tasks/AbilityTask.h"
#include "CoreMinimal.h"
#include "UObject/Object.h"

#include "AT_AimTick.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAimTickSignature, float, DeltaTime);

/**
 * 
 */
UCLASS()
class LASTLAW_API UAT_AimTick : public UAbilityTask
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable)
    FOnAimTickSignature OnAimTick;

    UFUNCTION(BlueprintCallable, Category = "Ability|Tasks",
        meta = (DisplayName = "AimTick", HidePin = "OwningAbility", DefaultToSelf = "OwningAbility"))
    static UAT_AimTick* AimTick(UGameplayAbility* OwningAbility);

protected:
    virtual void Activate() override;

    virtual void TickTask(float DeltaTime) override;

    virtual void OnDestroy(bool AbilityEnded) override;
};