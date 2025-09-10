// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotify_Actor.h"

#include "GCNA_PPComponentBlend.generated.h"

class UPostProcessComponent;

/**
 * 
 */
UCLASS()
class LASTLAW_API AGCNA_PPComponentBlend : public AGameplayCueNotify_Actor
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, Category="PostProcess | Blend")
    float TargetBlendWeight = 1.0f;

    UPROPERTY(EditAnywhere, Category="PostProcess | Blend")
    float FadeInTime = 0.333f;

    UPROPERTY(EditAnywhere, Category="PostProcess | Blend")
    float FadeOutTime = 0.333f;

    // GCN interface
    virtual bool OnActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) override;
    virtual bool WhileActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) override;
    virtual bool OnRemove_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) override;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<UPostProcessComponent> PostProcessComponent;

    // Original state of instanced BP
    float OriginalBlendWeight = 0.0f;

    // Fade (real time)
    bool bFading = false;
    float FadeFrom = 0.0f;
    float FadeTo = 0.0f;
    float FadeDur = 0.0f;
    double FadeStartRealTime = 0.0;
    FTSTicker::FDelegateHandle TickerHandle;

    void ApplyBlendWeight(const float BlendWeight) const;

    void StartFade(const float From, const float To, const float Duration);

    bool TickFade(float DeltaRealSeconds);

    void StopFade();

    void RestorePostProcessComponentState() const;
};