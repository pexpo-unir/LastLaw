// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AimSystem/AimSystemComponent.h"
#include "LinearAimComponent.generated.h"

class UWidgetComponent;
class USplineMeshComponent;
class USplineComponent;
/**
 * 
 */
UCLASS()
class LASTLAW_API ULinearAimComponent : public UAimSystemComponent
{
    GENERATED_BODY()

public:
    ULinearAimComponent();

    virtual void BeginPlay() override;

    virtual void StartAim() override;

    virtual void UpdateAim(const FVector& TraceStart, const FVector& TraceEnd, const float Distance) override;

    virtual void StopAim() override;

    virtual const FAimData& GetAimData() const override;

protected:
    UPROPERTY(EditAnywhere, Category = "Aiming")
    float MaxAimDistance = 2000.0f;

    UPROPERTY(EditAnywhere, Category = "Aiming")
    TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

    FAimData AimData;

    void PerformLineTrace(const FVector& Start, const FVector& End);

private:
    UPROPERTY(EditAnywhere, Category = "Aiming")
    TObjectPtr<UStaticMesh> LineMesh;

    UPROPERTY(EditAnywhere, Category = "Aiming")
    TObjectPtr<UMaterialInterface> AimMaterialNoHit;

    UPROPERTY(EditAnywhere, Category = "Aiming")
    TObjectPtr<UMaterialInterface> AimMaterialHit;

    UPROPERTY(VisibleAnywhere, Category = "Aiming")
    TObjectPtr<USplineComponent> AimSpline;

    UPROPERTY(VisibleAnywhere, Category = "Aiming")
    TObjectPtr<USplineMeshComponent> AimSplineMeshNoHit;

    UPROPERTY(VisibleAnywhere, Category = "Aiming")
    TObjectPtr<USplineMeshComponent> AimSplineMeshHit;

    UPROPERTY(EditAnywhere, Category = "Aiming")
    TSubclassOf<UUserWidget> AimCrosshairWidgetBlueprint;
    
    UPROPERTY(VisibleAnywhere, Category = "Aiming")
    TObjectPtr<UWidgetComponent> AimCrosshairWidgetComponent;

    void InitializeAimSpline();

    void UpdateAimSpline() const;
};