// Copyright Pablo Exposito Palomo.


#include "AI/Path/PatrolPath.h"

#include "Components/SplineComponent.h"


APatrolPath::APatrolPath()
{
    PrimaryActorTick.bCanEverTick = false;

    Spline = CreateDefaultSubobject<USplineComponent>(TEXT("Spline"));
    SetRootComponent(Spline);

    Spline->SetDrawDebug(true);
}

int32 APatrolPath::GetNumPoints() const
{
    return Spline ? Spline->GetNumberOfSplinePoints() : 0;
}

FVector APatrolPath::GetPointWorldLocation(int32 Index) const
{
    if (!Spline)
    {
        return GetActorLocation();
    }

    Index = FMath::Clamp(Index, 0, Spline->GetNumberOfSplinePoints() - 1);
    return Spline->GetLocationAtSplinePoint(Index, ESplineCoordinateSpace::World);
}

#if WITH_EDITOR
void APatrolPath::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);
    if (Spline)
    {
        Spline->SetClosedLoop(bClosedLoop);
    }
}
#endif