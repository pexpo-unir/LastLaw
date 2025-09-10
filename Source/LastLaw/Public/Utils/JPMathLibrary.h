// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "JPMathLibrary.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UJPMathLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    /**
     * Calculates the intersection between a ray and a horizontal plane defined at a specific Z coordinate.
     * 
     * @param RayOrigin Origin point of the ray in 3D space.
     * @param RayDirection Normalized direction of the ray in 3D space.
     * @param PlaneZ Z height of the horizontal plane with which we want to compute the intersection.
     * @return Intersection point between the ray and the plane, or FVector::ZeroVector if the ray is parallel to the plane.
     */
    UFUNCTION(BlueprintPure, Category = "Math | Intersection")
    static FVector IntersectRayWithPlaneZ(const FVector& RayOrigin, const FVector& RayDirection, const float PlaneZ);

    /**
     * 
     * @param PlayerController 
     * @param MaxDistance 
     * @return 
     */
    UFUNCTION(BlueprintPure, Category = "Math | Input")
    static FVector GetCursorPointInWorld(const APlayerController* PlayerController, const float MaxDistance = 3000.0f);
};