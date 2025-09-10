// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AimData.h"
#include "Components/ActorComponent.h"
#include "AimSystemComponent.generated.h"

UENUM(BlueprintType)
enum class EAimType : uint8
{
    Line UMETA(DisplayName = "Line"),
    Cone UMETA(DisplayName = "Cone"),
    Arc UMETA(DisplayName = "Arc")
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LASTLAW_API UAimSystemComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UAimSystemComponent();

    UFUNCTION(BlueprintCallable, Category = "Aim")
    virtual void StartAim() PURE_VIRTUAL(UAimSystemComponent::StartAim,);

    UFUNCTION(BlueprintCallable, Category = "Aim")
    virtual void UpdateAim(const FVector& TraceStart, const FVector& TraceEnd, const float Distance) PURE_VIRTUAL(
        UAimSystemComponent::UpdateAim,);

    UFUNCTION(BlueprintCallable, Category = "Aim")
    virtual void StopAim() PURE_VIRTUAL(UAimSystemComponent::StopAim,);

    UFUNCTION(BlueprintCallable, Category = "Aim")
    virtual const FAimData& GetAimData() const PURE_VIRTUAL(UAimSystemComponent::GetAimData, return EmptyData;);

protected:
    FAimData EmptyData;
    TArray<FVector> Empty;
};