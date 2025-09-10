// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DamageableInterface.generated.h"

class UAbilitySystemComponent;

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UDamageableInterface : public UInterface
{
    GENERATED_BODY()
};

/**
 * 
 */
class LASTLAW_API IDamageableInterface
{
    GENERATED_BODY()

    // Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const = 0;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damageable")
    void OnHealthChanged(float OldHealth, float NewHealth, float Delta, AActor* InInstigator, AActor* InCauser);

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damageable")
    void OnOutOfHealth();


    /*
     * Used by actors without Ability System Component.
     */
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damageable")
    void ReceiveDamage(float DamageAmount, AActor* InInstigator, AActor* InCauser);
};