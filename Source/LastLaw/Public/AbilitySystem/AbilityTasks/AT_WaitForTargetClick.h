// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"

#include "AT_WaitForTargetClick.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetClickedSignature, const FHitResult&, Hit);

/**
* Waits for a left click on an actor that implements UDamageableInterface.
*/
UCLASS()
class LASTLAW_API UAT_WaitForTargetClick : public UAbilityTask
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable)
    FOnTargetClickedSignature OnClicked;

    static UAT_WaitForTargetClick* WaitForTargetClick(UGameplayAbility* OwningAbility,
                                                      TEnumAsByte<ECollisionChannel> InChannel = ECC_Pawn,
                                                      float InMaxDistance = 50000.f,
                                                      bool bInIgnoreSelf = true,
                                                      bool bInTraceComplex = true);

    virtual void Activate() override;

    virtual void TickTask(float DeltaTime) override;

    virtual void OnDestroy(bool bInOwnerFinished) override;

private:
    TWeakObjectPtr<APlayerController> PlayerController;

    // Task configuration.
    ECollisionChannel Channel = ECC_Pawn;

    float MaxDistance = 50000.f;

    bool bIgnoreSelf = true;

    bool bTraceComplex = true;
};