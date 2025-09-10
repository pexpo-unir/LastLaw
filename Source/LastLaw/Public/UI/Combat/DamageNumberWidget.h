// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "DamageNumberWidget.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UDamageNumberWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintImplementableEvent, Category = "Combat | Damage")
    void Setup(float DamageAmount, bool bIsCritical);
};