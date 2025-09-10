// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AimData.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct LASTLAW_API FAimData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Aim")
    FVector StartPoint = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category = "Aim")
    FVector EndPoint = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category = "Aim")
    FVector HitPoint = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category = "Aim")
    bool bHasHitPoint = false;

    UPROPERTY(BlueprintReadOnly, Category = "Aim")
    FVector Direction = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category = "Aim")
    TObjectPtr<AActor> TargetActor = nullptr;

    UPROPERTY(BlueprintReadOnly, Category = "Aim")
    TObjectPtr<AActor> LastTargetActor = nullptr;

    FAimData() = default;

    FAimData(const FVector& InStart, const FVector& InEnd, const FVector& InHit, bool bHit, AActor* InTarget)
        : StartPoint(InStart)
          , EndPoint(InEnd)
          , HitPoint(InHit)
          , bHasHitPoint(bHit)
          , TargetActor(InTarget)
    {
    }
};