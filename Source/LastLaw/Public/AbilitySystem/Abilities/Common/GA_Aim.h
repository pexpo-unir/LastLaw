// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "../LLGameplayAbility.h"

#include "GA_Aim.generated.h"

class UAT_AimTick;

/**
 * 
 */
UCLASS()
class LASTLAW_API UGA_Aim : public ULLGameplayAbility
{
    GENERATED_BODY()

public:
    UGA_Aim();

    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                 const FGameplayAbilityActorInfo* ActorInfo,
                                 const FGameplayAbilityActivationInfo ActivationInfo,
                                 const FGameplayEventData* TriggerEventData) override;

    virtual void CancelAbility(const FGameplayAbilitySpecHandle Handle,
                               const FGameplayAbilityActorInfo* ActorInfo,
                               const FGameplayAbilityActivationInfo ActivationInfo,
                               bool bReplicateCancelAbility) override;

    virtual void EndAbility(const FGameplayAbilitySpecHandle Handle,
                            const FGameplayAbilityActorInfo* ActorInfo,
                            const FGameplayAbilityActivationInfo ActivationInfo,
                            bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
    UPROPERTY()
    TObjectPtr<UAT_AimTick> AimTask;

    UFUNCTION()
    void OnAimTick(float DeltaTime);

    UFUNCTION()
    void OnInputReleased(float TimeHeld);

    UFUNCTION()
    void OnWaitDelayFinished();

    UPROPERTY(EditDefaultsOnly, Category="Aim")
    TSubclassOf<UGameplayEffect> MovementSpeedEffect;

    FActiveGameplayEffectHandle MovementEffectHandle;
};