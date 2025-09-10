// Copyright Pablo Exposito Palomo.


#include "AimSystem/LinearAimComponent.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Interaction/EnemyInterface.h"

ULinearAimComponent::ULinearAimComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void ULinearAimComponent::BeginPlay()
{
    Super::BeginPlay();

    InitializeAimSpline();
}

void ULinearAimComponent::StartAim()
{
    AimSplineMeshNoHit->SetVisibility(true);
    AimSplineMeshHit->SetVisibility(true);
    AimCrosshairWidgetComponent->SetVisibility(true);
}

void ULinearAimComponent::UpdateAim(const FVector& TraceStart, const FVector& TraceEnd, const float Distance)
{
    const FVector Direction = (TraceEnd - TraceStart).GetSafeNormal();
    const FVector LineTraceEnd = TraceStart + Direction * Distance;

    PerformLineTrace(TraceStart, LineTraceEnd);
    AimData.Direction = Direction;
    UpdateAimSpline();
}

void ULinearAimComponent::StopAim()
{
    AimSplineMeshNoHit->SetVisibility(false);
    AimSplineMeshHit->SetVisibility(false);
    AimCrosshairWidgetComponent->SetVisibility(false);
}

void ULinearAimComponent::PerformLineTrace(const FVector& Start, const FVector& End)
{
    FCollisionQueryParams TraceParams;
    TraceParams.AddIgnoredActor(GetOwner());

    FHitResult HitResult;
    const bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, TraceChannel, TraceParams);

    FAimData NewAimData;
    NewAimData.StartPoint = Start;
    NewAimData.EndPoint = End;

    if (bHit)
    {
        NewAimData.bHasHitPoint = true;
        NewAimData.HitPoint = HitResult.ImpactPoint;
        NewAimData.TargetActor = HitResult.GetActor();
    }
    else
    {
        NewAimData.TargetActor = nullptr;
    }

    NewAimData.LastTargetActor = AimData.TargetActor;

    AimData = NewAimData;
}

void ULinearAimComponent::InitializeAimSpline()
{
    AActor* Owner = GetOwner();
    if (!Owner)
    {
        UE_LOG(LogTemp, Error, TEXT("ULinearAimComponent::InitializeAimSpline :: GetOwner returns nullptr."))
        return;
    }

    // Spline base
    AimSpline = NewObject<USplineComponent>(Owner, TEXT("AimSpline"));
    AimSpline->SetMobility(EComponentMobility::Movable);
    AimSpline->AttachToComponent(Owner->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
    AimSpline->SetUsingAbsoluteRotation(true);
    AimSpline->RegisterComponent();

    // SplineMesh NoHit
    AimSplineMeshNoHit = NewObject<USplineMeshComponent>(Owner, TEXT("AimSplineMeshNoHit"));
    AimSplineMeshNoHit->SetMobility(EComponentMobility::Movable);
    AimSplineMeshNoHit->AttachToComponent(AimSpline, FAttachmentTransformRules::KeepRelativeTransform);
    AimSplineMeshNoHit->SetVisibility(false);
    AimSplineMeshNoHit->RegisterComponent();

    // SplineMesh Hit
    AimSplineMeshHit = NewObject<USplineMeshComponent>(Owner, TEXT("AimSplineMeshHit"));
    AimSplineMeshHit->SetMobility(EComponentMobility::Movable);
    AimSplineMeshHit->AttachToComponent(AimSpline, FAttachmentTransformRules::KeepRelativeTransform);
    AimSplineMeshHit->SetVisibility(false);
    AimSplineMeshHit->RegisterComponent();

    if (LineMesh)
    {
        if (AimMaterialNoHit)
        {
            AimSplineMeshNoHit->SetStaticMesh(LineMesh);
            AimSplineMeshNoHit->SetMaterial(0, AimMaterialNoHit);
        }

        if (AimMaterialHit)
        {
            AimSplineMeshHit->SetStaticMesh(LineMesh);
            AimSplineMeshHit->SetMaterial(0, AimMaterialHit);
        }
    }

    AimCrosshairWidgetComponent = NewObject<UWidgetComponent>(GetOwner(), UWidgetComponent::StaticClass(),
                                                              TEXT("AimCrosshairWidget"));

    AimCrosshairWidgetComponent->RegisterComponent();
    AimCrosshairWidgetComponent->AttachToComponent(GetOwner()->GetRootComponent(),
                                                   FAttachmentTransformRules::KeepRelativeTransform);

    AimCrosshairWidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    AimCrosshairWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
    AimCrosshairWidgetComponent->SetDrawAtDesiredSize(true);
    AimCrosshairWidgetComponent->SetTwoSided(true);
    AimCrosshairWidgetComponent->SetDrawSize(FVector2D(256, 256));
    AimCrosshairWidgetComponent->SetCastShadow(false);
    AimCrosshairWidgetComponent->bCastDynamicShadow = false;
    AimCrosshairWidgetComponent->bCastStaticShadow = false;
    AimCrosshairWidgetComponent->SetVisibility(false);

    if (AimCrosshairWidgetBlueprint)
    {
        AimCrosshairWidgetComponent->SetWidgetClass(AimCrosshairWidgetBlueprint);
    }
}

void ULinearAimComponent::UpdateAimSpline() const
{
    AimSpline->ClearSplinePoints();

    AimSpline->AddSplinePoint(AimData.StartPoint, ESplineCoordinateSpace::World, false);
    AimSpline->AddSplinePoint(AimData.bHasHitPoint ? AimData.HitPoint : AimData.StartPoint,
                              ESplineCoordinateSpace::World, false);
    AimSpline->AddSplinePoint(AimData.EndPoint, ESplineCoordinateSpace::World, false);

    for (int i = 0; i < AimSpline->GetSplineLength(); i++)
    {
        AimSpline->SetSplinePointType(i, ESplinePointType::Linear);
    }

    AimSpline->UpdateSpline();

    FVector StartPos = AimSpline->GetLocationAtSplinePoint(0, ESplineCoordinateSpace::Local);
    FVector EndPos = AimSpline->GetLocationAtSplinePoint(1, ESplineCoordinateSpace::Local);
    FVector Tangent = (EndPos - StartPos) * 0.5f;

    AimSplineMeshHit->SetStartAndEnd(StartPos, Tangent, EndPos, Tangent);

    StartPos = AimSpline->GetLocationAtSplinePoint(1, ESplineCoordinateSpace::Local);
    EndPos = AimSpline->GetLocationAtSplinePoint(2, ESplineCoordinateSpace::Local);
    Tangent = (EndPos - StartPos) * 0.5f;

    AimSplineMeshNoHit->SetStartAndEnd(StartPos, Tangent, EndPos, Tangent);

    if (const TScriptInterface<IEnemyInterface> LastTargetActor = AimData.LastTargetActor)
    {
        LastTargetActor->UnHighlightActor();
    }

    if (AimData.bHasHitPoint)
    {
        if (const TScriptInterface<IEnemyInterface> TargetActor = AimData.TargetActor)
        {
            TargetActor->HighlightActor();
        }

        if (AimCrosshairWidgetComponent)
        {
            AimCrosshairWidgetComponent->SetWorldLocation(AimData.HitPoint);
            AimCrosshairWidgetComponent->SetVisibility(true);
        }
    }
}

const FAimData& ULinearAimComponent::GetAimData() const
{
    return AimData;
}