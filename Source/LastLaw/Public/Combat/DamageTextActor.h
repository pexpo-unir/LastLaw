// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageTextActor.generated.h"

class UWidgetComponent;

UCLASS()
class LASTLAW_API ADamageTextActor : public AActor
{
    GENERATED_BODY()

public:
    ADamageTextActor();

    void Init(float DamageAmount, bool bIsCritical, AActor* Target);

protected:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UWidgetComponent> WidgetComp;

    virtual void BeginPlay() override;
};