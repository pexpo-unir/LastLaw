// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/LLGameplayAbility.h"

#include "GA_DeadEye.generated.h"

class UWidgetComponent;
class ALLProjectileInstant;

/**
 * 
 */
UCLASS()
class LASTLAW_API UGA_DeadEye : public ULLGameplayAbility
{
    GENERATED_BODY()

public:
    UGA_DeadEye();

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
    UPROPERTY(EditDefaultsOnly, Category = "DeadEye")
    float TargetingDuration = 5.0f;

    UPROPERTY(EditDefaultsOnly, Category = "DeadEye")
    int32 MaxTargets = 3;

    UPROPERTY(EditDefaultsOnly, Category = "DeadEye",
        meta = (ClampMin = "0.01", ClampMax = "1.0", UIMin = "0.01", UIMax = "1.0"))
    float AbilityGlobalTimeDilation = 0.25f;

    UPROPERTY(EditDefaultsOnly, Category = "DeadEye")
    TSubclassOf<ALLProjectileInstant> ProjectileInstantClass;

    UPROPERTY(EditDefaultsOnly, Category = "DeadEye")
    float DamageBase = 3.0f;

    UPROPERTY(EditDefaultsOnly, Category = "DeadEye",
        meta=(ClampMin = "0.0", ClampMax = "100.0", UIMin = "0.0", UIMax = "100.0", Units = "Percent"))
    float CriticalChance = 0.0f;

    UPROPERTY(EditDefaultsOnly, Category = "DeadEye")
    float CriticalMultiplier = 0.0f;

    UPROPERTY(EditDefaultsOnly, Category = "DeadEye")
    TSubclassOf<UUserWidget> DeadEyeCrosshairWidgetBlueprint;

    UPROPERTY(EditDefaultsOnly, Category="DeadEye")
    TSubclassOf<UGameplayEffect> DeadEyeStateEffect;

private:
    UPROPERTY()
    FTimerHandle TimerHandle;

    UPROPERTY()
    float CurrentGlobalTimeDilation;

    UPROPERTY()
    TObjectPtr<class UAT_WaitForTargetClick> ClickTask;

    UPROPERTY()
    TArray<TWeakObjectPtr<AActor>> MarkedTargets;

    UPROPERTY()
    TArray<TWeakObjectPtr<UWidgetComponent>> DeadEyeCrosshairWidgetComponents;

    FActiveGameplayEffectHandle DeadEyeAGEHandle;

    void OnTargetMarked(AActor* TargetActor);

    void OnTimerExpired();

    UFUNCTION()
    void HandleClick(const FHitResult& Hit);

    void PerformHitscan(const FVector& TraceStart, const FVector& TraceEnd) const;

    void SetMarker(AActor* TargetActor);
};