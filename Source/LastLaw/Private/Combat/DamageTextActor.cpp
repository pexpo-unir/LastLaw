// Copyright Pablo Exposito Palomo.


#include "Combat/DamageTextActor.h"

#include "Components/WidgetComponent.h"
#include "UI/Combat/DamageNumberWidget.h"

ADamageTextActor::ADamageTextActor()
{
    PrimaryActorTick.bCanEverTick = false;
    WidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
    WidgetComp->SetupAttachment(RootComponent);
    WidgetComp->SetWidgetSpace(EWidgetSpace::Screen);
    WidgetComp->SetDrawSize(FVector2D(200, 100));
}

void ADamageTextActor::Init(float DamageAmount, bool bIsCritical, AActor* Target)
{
    if (UUserWidget* Widget = WidgetComp->GetUserWidgetObject())
    {
        if (UDamageNumberWidget* DamageWidget = Cast<UDamageNumberWidget>(Widget))
        {
            DamageWidget->Setup(DamageAmount, bIsCritical);
        }
    }

    // Place above the target
    SetActorLocation(Target->GetActorLocation() + FVector(0, 0, 120));

    // Auto-destroy after fade-out
    SetLifeSpan(1.5f);
}

void ADamageTextActor::BeginPlay()
{
    Super::BeginPlay();
}