// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "LastLawGameplayTags.h"
#include "../LLGameplayAbility.h"
#include "GA_Shoot.generated.h"

struct FLastLawGameplayTags;
/**
 * 
 */
UCLASS()
class LASTLAW_API UGA_Shoot : public ULLGameplayAbility
{
    GENERATED_BODY()

public:
    UGA_Shoot();

protected:
    // TODO: 
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shoot")
    FGameplayTag ProjectileType;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shoot")
    int32 ProjectileCost = 1;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shoot")
    FGameplayTag ProjectileSlot = FLastLawGameplayTags::Get().Item_Projectile;

    virtual bool CheckCost(const FGameplayAbilitySpecHandle Handle,
                           const FGameplayAbilityActorInfo* ActorInfo,
                           FGameplayTagContainer* OptionalRelevantTags) const override;

    virtual void ApplyCost(const FGameplayAbilitySpecHandle Handle,
                           const FGameplayAbilityActorInfo* ActorInfo,
                           const FGameplayAbilityActivationInfo ActivationInfo) const override;

    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                 const FGameplayAbilityActorInfo* ActorInfo,
                                 const FGameplayAbilityActivationInfo ActivationInfo,
                                 const FGameplayEventData* TriggerEventData) override;

    UFUNCTION(BlueprintImplementableEvent, Category = "Shoot")
    void OnShoot(AActor* ProjectileClass);
};