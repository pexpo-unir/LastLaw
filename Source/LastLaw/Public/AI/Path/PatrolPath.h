// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "PatrolPath.generated.h"

class USplineComponent;

UCLASS(Blueprintable)
class LASTLAW_API APatrolPath : public AActor
{
    GENERATED_BODY()

public:
    APatrolPath();

    UFUNCTION(BlueprintCallable, Category="Patrol")
    int32 GetNumPoints() const;

    UFUNCTION(BlueprintCallable, Category="Patrol")
    FVector GetPointWorldLocation(int32 Index) const;

    UFUNCTION(BlueprintCallable, Category="Patrol")
    bool IsClosedLoop() const
    {
        return bClosedLoop;
    }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Patrol")
    TObjectPtr<USplineComponent> Spline;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Patrol")
    bool bClosedLoop = false;

#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};