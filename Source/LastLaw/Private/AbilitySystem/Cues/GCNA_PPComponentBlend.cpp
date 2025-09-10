// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/Cues/GCNA_PPComponentBlend.h"

#include "Components/PostProcessComponent.h"

static FTSTicker& GetTicker()
{
    return FTSTicker::GetCoreTicker();
}

bool AGCNA_PPComponentBlend::OnActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& /*Parameters*/)
{
    // State from BPO class
    OriginalBlendWeight = PostProcessComponent->BlendWeight;

    // Ensure enabled and unbound
    PostProcessComponent->bEnabled = true;
    PostProcessComponent->bUnbound = true;

    return true;
}

bool AGCNA_PPComponentBlend::WhileActive_Implementation(AActor* /*MyTarget*/,
                                                        const FGameplayCueParameters& /*Parameters*/)
{
    StartFade(PostProcessComponent->BlendWeight, TargetBlendWeight, FadeInTime);
    return true;
}

bool AGCNA_PPComponentBlend::OnRemove_Implementation(AActor* /*MyTarget*/, const FGameplayCueParameters& /*Parameters*/)
{
    StartFade(PostProcessComponent->BlendWeight, OriginalBlendWeight, FadeOutTime);

    // Wait for fade out and restore.
    const float Delay = FMath::Max(FadeOutTime, 0.01f);
    FTimerHandle Tmp;
    GetWorld()->GetTimerManager().SetTimer(
        Tmp,
        FTimerDelegate::CreateWeakLambda(this, [this]() {
            RestorePostProcessComponentState();
        }),
        Delay,
        false
        );

    return true;
}

void AGCNA_PPComponentBlend::BeginPlay()
{
    Super::BeginPlay();

    PostProcessComponent = FindComponentByClass<UPostProcessComponent>();
    check(PostProcessComponent)
}

void AGCNA_PPComponentBlend::ApplyBlendWeight(const float BlendWeight) const
{
    PostProcessComponent->BlendWeight = FMath::Clamp(BlendWeight, 0.f, 1.f);
}

void AGCNA_PPComponentBlend::StartFade(const float From, const float To, const float Duration)
{
    StopFade();

    FadeFrom = From;
    FadeTo = To;
    FadeDur = FMath::Max(Duration, 0.f);
    FadeStartRealTime = FPlatformTime::Seconds();
    bFading = true;

    if (FadeDur <= KINDA_SMALL_NUMBER)
    {
        ApplyBlendWeight(To);
        bFading = false;
        return;
    }

    TickerHandle = GetTicker().AddTicker(
        FTickerDelegate::CreateWeakLambda(this, [this](float DeltaSeconds) {
            return this->TickFade(DeltaSeconds);
        })
        );
}

bool AGCNA_PPComponentBlend::TickFade(float /*DeltaRealSeconds*/)
{
    const double Now = FPlatformTime::Seconds();
    const double Elapsed = Now - FadeStartRealTime;
    const float Alpha = (FadeDur > 0.f) ? FMath::Clamp(static_cast<float>(Elapsed / FadeDur), 0.f, 1.f) : 1.f;
    const float W = FMath::Lerp(FadeFrom, FadeTo, Alpha);
    ApplyBlendWeight(W);

    if (Alpha >= 1.f - KINDA_SMALL_NUMBER)
    {
        StopFade();
        return false; // Detener ticker
    }

    return true; // Continuar ticker
}

void AGCNA_PPComponentBlend::StopFade()
{
    if (TickerHandle.IsValid())
    {
        GetTicker().RemoveTicker(TickerHandle);
        TickerHandle.Reset();
    }

    bFading = false;
}

void AGCNA_PPComponentBlend::RestorePostProcessComponentState() const
{
    PostProcessComponent->bEnabled = false;
    ApplyBlendWeight(OriginalBlendWeight);
}