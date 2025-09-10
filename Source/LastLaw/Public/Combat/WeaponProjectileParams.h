// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "WeaponProjectileParams.generated.h"


/**
 * @brief Temporary data container used to initialize a projectile with gameplay parameters.
 * 
 * This struct is used exclusively to pass relevant gameplay data from a Weapon to a Projectile.
 * It is not used by the Gameplay Ability System (GAS) directly. Once the projectile is spawned,
 * it is responsible for translating this data into a proper GameplayEffectContextHandle
 * and SetByCaller magnitudes to apply damage using GAS.
 *
 * This struct ensures a clean separation between weapon logic and GAS logic, while keeping
 * projectile instantiation flexible and readable.
 */
USTRUCT(BlueprintType)
struct LASTLAW_API FWeaponProjectileParams
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UAbilitySystemComponent> AbilitySystemSource = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<UAbilitySystemComponent> AbilitySystemTarget = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float DamageAmount = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float CriticalChance = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float CriticalMultiplier = 1.0f;
};