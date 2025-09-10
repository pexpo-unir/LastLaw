// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GrantsAbilitiesInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class UGrantsAbilitiesInterface : public UInterface
{
    GENERATED_BODY()
};

/**
 * 
 */
class LASTLAW_API IGrantsAbilitiesInterface
{
    GENERATED_BODY()

    // Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "GAS")
    void GetGrantedAbilities(TArray<TSubclassOf<class UGameplayAbility>>& OutAbilities) const;
};