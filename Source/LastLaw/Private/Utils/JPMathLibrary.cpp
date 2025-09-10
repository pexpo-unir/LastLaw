// Copyright Pablo Exposito Palomo.


#include "Utils/JPMathLibrary.h"

FVector UJPMathLibrary::IntersectRayWithPlaneZ(const FVector& RayOrigin, const FVector& RayDirection,
                                               const float PlaneZ)
{
    if (FMath::Abs(RayDirection.Z) <= KINDA_SMALL_NUMBER)
    {
        return FVector::ZeroVector;
    }

    // Parametric equation: https://en.wikipedia.org/wiki/Line_(geometry)#Parametric_equation
    const float t = (PlaneZ - RayOrigin.Z) / RayDirection.Z;
    return RayOrigin + RayDirection * t;
}

FVector UJPMathLibrary::GetCursorPointInWorld(const APlayerController* PlayerController, const float MaxDistance)
{
    if (!PlayerController) return FVector::ZeroVector;

    FHitResult CursorHit;
    if (PlayerController->GetHitResultUnderCursor(ECC_Visibility, false, CursorHit))
    {
        return CursorHit.ImpactPoint;
    }

    float MouseX, MouseY;
    if (PlayerController->GetMousePosition(MouseX, MouseY))
    {
        FVector WorldLocation, WorldDirection;
        if (PlayerController->DeprojectScreenPositionToWorld(MouseX, MouseY, WorldLocation, WorldDirection))
        {
            return WorldLocation + WorldDirection * MaxDistance;
        }
    }

    return FVector::ZeroVector;
}